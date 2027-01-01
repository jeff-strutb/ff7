/* Isolated macOS RTSR benchmark, 320x224 opening only. See film_rtsr.py.
 * The first shuffle packs source pixels in row-major order; both output
 * shuffles use channels first, then subpixel row and column. */
#define ACCELERATE_NEW_LAPACK
#include <Accelerate/Accelerate.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sharp.h"

enum { W=320, H=224, P=W*H, Q=P/4, C=24, T=512 };
struct sharp {
    float weights[64000], *kernel[10], *bias[10];
    float patch[T*9*C], packed[P], first[Q*C], a[Q*C], b[Q*C], tmp[Q*C];
    float up[P*C], full[P*C], pred[P*16];
    float uv[2][Q], horizontal[2][2*P], y[P];
};

sharp *sharp_new(const char *film, int w, int h, int rate)
{
    const char *path=getenv("RTSR_BIN");
    if (!path || strcmp(film,"OPENINGE.MOV") || w!=W || h!=H) return NULL;
    FILE *f=fopen(path,"rb");
    if (!f) return NULL;
    sharp *s=calloc(1,sizeof *s);
    if (!s) { fclose(f); return NULL; }
    int n=0;
    for (int k=0;k<10;k++) {
        int size=k==8?96:k==9?16:C;
        s->kernel[k]=s->weights+n;
        n+=9*(k?C:4)*size;
        s->bias[k]=s->weights+n;
        n+=size;
    }
    if (fread(s->weights,sizeof(float),n,f)!=(size_t)n || fgetc(f)!=EOF) {
        free(s);
        s=NULL;
    }
    fclose(f);
    return s;
}

void sharp_free(sharp *s) { free(s); }

static void conv(sharp *s,int k,const float *in,float *out)
{
    int w=k==9?W:W/2, h=k==9?H:H/2, ci=k?C:4, co=k==8?96:k==9?16:C;
    for (int start=0;start<w*h;start+=T) {
        int n=w*h-start<T?w*h-start:T;
        float *to=s->patch;
        for (int p=start;p<start+n;p++) {
            int x=p%w, y=p/w;
            for (int r=y-1;r<=y+1;r++,to+=3*ci) {
                if (r<0 || r>=h) memset(to,0,3*ci*sizeof(float));
                else if (x && x+1<w) memcpy(to,in+(r*w+x-1)*ci,3*ci*sizeof(float));
                else {
                    memset(to,0,3*ci*sizeof(float));
                    memcpy(to+(x?0:ci),in+(r*w+(x?x-1:0))*ci,2*ci*sizeof(float));
                }
            }
        }
        cblas_sgemm(CblasRowMajor,CblasNoTrans,CblasTrans,n,co,9*ci,1,s->patch,9*ci,
                    s->kernel[k],9*ci,0,out+start*co,co);
        for (int p=start;p<start+n;p++)
            for (int c=0;c<co;c++) out[p*co+c]+=s->bias[k][c];
    }
}

static void cubic(const float *in,int stride,int n,float *out,int step)
{
    for (int i=0;i<8*n;i++) {
        int j=(i+4)/8-1;
        float t=(i+.5f)/8-.5f-j;
        float a=in[(j>0?j-1:0)*stride], b=in[(j<0?0:j)*stride];
        float c=in[(j+1<n?j+1:n-1)*stride], d=in[(j+2<n?j+2:n-1)*stride];
        out[i*step]=b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));
    }
}

static uint8_t level(float f) { return f<0?0:f>255?255:(uint8_t)(f+.5f); }

int sharp_ahead(const sharp *s) { (void)s; return 0; }

void sharp_picture(sharp *s,const sharp_seen *near,int64_t id,int number,uint8_t *out)
{
    const uint8_t *src=near->rgba;
    (void)id; (void)number;
    memset(s->uv,0,sizeof s->uv);
    for (int i=0;i<P;i++) {
        int x=i%W,y=i/W,q=(y/2)*(W/2)+x/2;
        float r=src[i*4],g=src[i*4+1],b=src[i*4+2],l=.299f*r+.587f*g+.114f*b;
        s->packed[q*4+2*(y%2)+x%2]=s->y[i]=l/255;
        s->uv[0][q]+=(r-l)*.25f;
        s->uv[1][q]+=(b-l)*.25f;
    }
    conv(s,0,s->packed,s->first);
    memcpy(s->a,s->first,sizeof s->a);
    for (int k=1;k<=5;k+=2) {
        conv(s,k,s->a,s->b);
        for (int i=0;i<Q*C;i++) s->b[i]=fmaxf(0,s->b[i]);
        conv(s,k+1,s->b,s->tmp);
        for (int i=0;i<Q*C;i++) s->a[i]+=2*s->tmp[i];
    }
    conv(s,7,s->a,s->b);
    for (int i=0;i<Q*C;i++) s->b[i]+=s->first[i];
    conv(s,8,s->b,s->up);
    for (int i=0;i<P;i++) {
        int x=i%W,y=i/W,q=(y/2)*(W/2)+x/2;
        for (int c=0;c<C;c++) s->full[i*C+c]=s->up[(q*C+c)*4+2*(y%2)+x%2];
    }
    conv(s,9,s->full,s->pred);
#ifdef RTSR_CHECK
    if (number == 988) {
        fwrite(s->y,sizeof(float),P,stdout);
        fwrite(s->pred,sizeof(float),P*16,stdout);
    }
#endif
    for (int k=0;k<2;k++)
        for (int y=0;y<H/2;y++)
            cubic(s->uv[k]+y*(W/2),1,W/2,s->horizontal[k]+y*4*W,1);
    for (int x=0;x<4*W;x++) {
        float u[4*H],v[4*H];
        cubic(s->horizontal[0]+x,4*W,H/2,u,1);
        cubic(s->horizontal[1]+x,4*W,H/2,v,1);
        for (int y=0;y<4*H;y++) {
            int p=y/4*W+x/4;
            float l=255*(s->y[p]+s->pred[p*16+y%4*4+x%4]);
            uint8_t *d=out+4*(y*4*W+x);
            d[0]=level(l+u[y]);
            d[1]=level(l-(.299f*u[y]+.114f*v[y])/.587f);
            d[2]=level(l+v[y]);
            d[3]=255;
        }
    }
}
