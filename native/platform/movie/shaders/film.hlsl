// The film nets (film_gpu.h). Their 3 x 3 layers by Winograd's way, F(4 x 4, 3 x 3): a square of 6 x 6 points becomes 36
// numbers, each of which needs one product a weight where the plain sum needs four. All in 32 bits:
// with half of them the picture is off by whole levels (tests/compare.py says by how much two builds differ).
//
// A layer goes strip by strip, each in three passes: transform (points to numbers), multiply (each of
// the 36 with its own weights) and gather (back to 4 x 4 points, and the layer's end). Only a strip's
// numbers are kept, so they stay in the GPU's cache.
//
// The full net's stages at twice and at four times the picture's size go by pieces of a few rows, for whole they would
// need a gigabyte. Such a buffer holds a piece: from is the picture's row that lies first in src, and to in dst.
// point is a 1 x 1 layer, join what goes into a stage, and finish adds what a stage made to the soft picture.
// Channels come in fours. Points are NHWC, numbers [36][tile][channel], weights [36][out][in][4 of in].
#ifdef VULKAN
[[vk::push_constant]]
#endif
cbuffer Layer {
    uint width, height, inputs, outputs;    // channels in float4 units
    uint weightsAt, biasAt, how, first;     // first: the strip's first row of tiles; in the other passes, of points
    uint tiles, from, there, to;            // so many in this strip, or rows; src has so many rows
};
StructuredBuffer<float4> src : register(t0);
StructuredBuffer<float4> weights : register(t1);
StructuredBuffer<float4> residual : register(t2);
#ifdef VULKAN
[[vk::binding(3,0)]]
#endif
RWStructuredBuffer<float4> dst : register(u0);

static const float Q = 1.41421356237f;      // the points are 0, +-Q/2, +-Q and infinity: small numbers all along

void into(float4 d0, float4 d1, float4 d2, float4 d3, float4 d4, float4 d5, out float4 r[6]) {
    float4 e = d4-2*d2, o = (Q/2)*d3-Q*d1, f = d4-0.5f*d2, p = Q*d3-(Q/2)*d1;
    r[0] = d0-2.5f*d2+d4;
    r[1] = e+o;
    r[2] = e-o;
    r[3] = f+p;
    r[4] = f-p;
    r[5] = d1-2.5f*d3+d5;
}

void back(float4 u0, float4 u1, float4 u2, float4 u3, float4 u4, float4 u5, out float4 r[4]) {
    float4 a = u1+u2, b = u1-u2, c = u3+u4, d = u3-u4;
    r[0] = u0+a+c;
    r[1] = (Q/2)*b+Q*d;
    r[2] = 0.5f*a+2*c;
    r[3] = (Q/4)*b+(2*Q)*d+u5;
}

[numthreads(8,8,1)]
void transform(uint3 id : SV_DispatchThreadID) {
    if (id.x>=inputs || id.y>=tiles) return;
    uint across = width/4;
    uint left = id.y%across*4, top = (first+id.y/across)*4;
    float4 rows[6][6];
    [unroll] for (uint i=0;i<6;++i) {
        float4 d[6];
        [unroll] for (uint j=0;j<6;++j) {
            uint x = left+j-1, y = top+i-1;             // -1 is beyond any width
            d[j] = 0;
            if (x<width && y<height && y-from<there) d[j] = src[((y-from)*width+x)*inputs+id.x];
        }
        into(d[0],d[1],d[2],d[3],d[4],d[5],rows[i]);
    }
    [unroll] for (uint b=0;b<6;++b) {
        float4 r[6];
        into(rows[0][b],rows[1][b],rows[2][b],rows[3][b],rows[4][b],rows[5][b],r);
        [unroll] for (uint a=0;a<6;++a)
            dst[((a*6+b)*tiles+id.y)*inputs+id.x] = r[a];
    }
}

// One group makes 32 channels of 64 tiles. It reads 16 channels' numbers and weights at a time into its own memory,
// where every thread uses them for 8 tiles: far fewer reads than a thread by itself would need.
groupshared float4 points[256];
groupshared float4 kernels[128];

[numthreads(8,8,1)]
void multiply(uint3 group : SV_GroupID, uint3 tid : SV_GroupThreadID, uint lane : SV_GroupIndex) {
    uint start = group.x*64, channel = group.y*8+tid.x, f = group.z;
    float4 total[8];
    [unroll] for (uint n=0;n<8;++n) total[n] = 0;
    uint tile = start+lane/4, part = lane%4;
    uint at = (f*tiles+tile)*inputs+part;
    uint row = group.y*8+tid.x, w = weightsAt+(f*outputs+row)*inputs*4+tid.y;
    [loop] for (uint k=0;k<inputs;k+=4) {
        [unroll] for (uint t0=0;t0<4;++t0) {
            float4 v = 0;
            if (k+part<inputs && tile+16*t0<tiles) v = src[at+16*t0*inputs+k];
            points[lane+64*t0] = v;
        }
        [unroll] for (uint half0=0;half0<2;++half0) {
            float4 v = 0;                               // tid.y+8*half0: which of the 16 going in
            if (row<outputs && k*4+tid.y+8*half0<4*inputs) v = weights[w+k*4+8*half0];
            kernels[lane+64*half0] = v;
        }
        GroupMemoryBarrierWithGroupSync();
        [unroll] for (uint c=0;c<4;++c) {
            float4 w0 = kernels[(4*c)*8+tid.x], w1 = kernels[(4*c+1)*8+tid.x];
            float4 w2 = kernels[(4*c+2)*8+tid.x], w3 = kernels[(4*c+3)*8+tid.x];
            [unroll] for (uint j=0;j<8;++j) {
                float4 v = points[(tid.y+j*8)*4+c];
                total[j] = mad(v.w,w3,mad(v.z,w2,mad(v.y,w1,mad(v.x,w0,total[j]))));
            }
        }
        GroupMemoryBarrierWithGroupSync();
    }
    if (channel<outputs)
        [unroll] for (uint m=0;m<8;++m)
            if (start+tid.y+m*8<tiles) dst[(f*tiles+start+tid.y+m*8)*outputs+channel] = total[m];
}

[numthreads(8,8,1)]
void gather(uint3 id : SV_DispatchThreadID) {
    if (id.x>=outputs || id.y>=tiles) return;
    uint across = width/4;
    uint left = id.y%across*4, top = (first+id.y/across)*4;
    float4 rows[6][4];
    [unroll] for (uint a=0;a<6;++a) {
        float4 u[6];
        [unroll] for (uint b=0;b<6;++b)
            u[b] = src[((a*6+b)*tiles+id.y)*outputs+id.x];
        back(u[0],u[1],u[2],u[3],u[4],u[5],rows[a]);
    }
    float4 bias = weights[biasAt+id.x];
    [unroll] for (uint x=0;x<4;++x) {
        float4 r[4];
        back(rows[0][x],rows[1][x],rows[2][x],rows[3][x],rows[4][x],rows[5][x],r);
        [unroll] for (uint y=0;y<4;++y) {
            uint index = ((top+y-to)*width+left+x)*outputs+id.x;
            float4 z = r[y]+bias;
            if (how==1) z = max(z,0);
            if (how>=3) z = max(z,0.1f*z);
            if (how==2 || how==4) z += residual[index];
            dst[index] = z;
        }
    }
}

[numthreads(8,8,1)]
void point1(uint3 id : SV_DispatchThreadID) {
    if (id.x>=width || id.y>=tiles || id.z>=outputs) return;
    uint y = first+id.y, at = ((y-from)*width+id.x)*inputs, w = weightsAt+id.z*inputs*4;
    float4 total = weights[biasAt+id.z];
    [loop] for (uint i=0;i<inputs;++i) {
        float4 v = src[at+i];
        if (how==1) v = max(v,0.1f*v);
        total = mad(v.w,weights[w+4*i+3],mad(v.z,weights[w+4*i+2],mad(v.y,weights[w+4*i+1],mad(v.x,weights[w+4*i],total))));
    }
    dst[((y-to)*width+id.x)*outputs+id.z] = total;
}

// The four points round a dot of a picture twice as large, and what each counts for: 9, 3, 3 and 1 sixteenths.
void round_it(uint x, uint y, uint w, uint h, out uint4 at) {
    uint x0 = x/2, y0 = y/2;
    uint x1 = x%2 ? min(x0+1,w-1) : max(x0,1)-1, y1 = y%2 ? min(y0+1,h-1) : max(y0,1)-1;
    at = uint4(y0*w+x0,y0*w+x1,y1*w+x0,y1*w+x1);
}
static const float4 SHARE = float4(0.5625f,0.1875f,0.1875f,0.0625f);

// At twice the size: the disc's blue and red evenly enlarged, and the soft picture's part of them. Of five pictures'
// numbers a point has the first two of its own in front. weights is the net's input here, residual the soft picture.
float2 soft_colour(uint x, uint y) {
    uint4 at;
    round_it(x,y,width/2,height/2,at);
    float2 c = SHARE.x*weights[at.x*5].zw+SHARE.y*weights[at.y*5].zw+SHARE.z*weights[at.z*5].zw+SHARE.w*weights[at.w*5].zw;
    float4 more = residual[at.x*6+4+y%2];
    return c+(x%2 ? more.zw : more.xy);
}
// and its light at four times the size
float soft_light(uint x, uint y) {
    return residual[(y/4*(width/4)+x/4)*6+y%4][x%4];
}

[numthreads(8,8,1)]
void join(uint3 id : SV_DispatchThreadID) {
    if (id.x>=width || id.y>=tiles || id.z>=outputs) return;
    uint x = id.x, y = first+id.y;
    float4 v = 0;
    if (id.z<inputs) {
        uint4 at;
        round_it(x,y,width/2,height/2,at);
        v = SHARE.x*src[at.x*inputs+id.z]+SHARE.y*src[at.y*inputs+id.z]+SHARE.z*src[at.z*inputs+id.z]+SHARE.w*src[at.w*inputs+id.z];
    } else if (how==1) {
        v.x = soft_light(x,y);
    } else {
        uint dot0 = (y/2*(width/2)+x/2)*6+y%2*2;
        float4 both = residual[dot0]+residual[dot0+1];
        v = float4(0.25f*(x%2 ? both.z+both.w : both.x+both.y),soft_colour(x,y),0);
    }
    dst[((y-to)*width+x)*outputs+id.z] = v;
}

// dst is the picture: four dots' light to a number, and behind all light, from biasAt on, two dots' colour
[numthreads(8,8,1)]
void finish(uint3 id : SV_DispatchThreadID) {
    uint each = how==1 ? 4 : 2, x = id.x*each, y = first+id.y;
    if (x>=width || id.y>=tiles) return;
    uint at = (y-from)*width+x;
    float4 v;
    if (how==1) {
        v = float4(src[at].x,src[at+1].x,src[at+2].x,src[at+3].x)
          + float4(soft_light(x,y),soft_light(x+1,y),soft_light(x+2,y),soft_light(x+3,y));
    } else {
        v = float4(src[at].xy+soft_colour(x,y),src[at+1].xy+soft_colour(x+1,y));
    }
    dst[biasAt+(y*width+x)/each] = v;
}
