// The film net's 3 x 3 layers by Winograd's way, F(4 x 4, 3 x 3): a square of 6 x 6 points becomes 36
// numbers, each of which needs one product a weight where the plain sum needs four. All in 32 bits:
// with half of them the picture is off by whole levels (tests/compare.py says by how much two builds differ).
//
// A layer goes strip by strip, each in three passes: transform (points to numbers), multiply (each of
// the 36 with its own weights) and gather (back to 4 x 4 points, and the layer's end). Only a strip's
// numbers are kept, so they stay in the GPU's cache.
// Channels come in fours. Points are NHWC, numbers [36][tile][channel], weights [36][out][in][4 of in].
#ifdef VULKAN
[[vk::push_constant]]
#endif
cbuffer Layer {
    uint width, height, inputs, outputs;    // channels in float4 units
    uint weightsAt, biasAt, layer, first;   // first: the strip's first row of tiles
    uint tiles, pad0, pad1, pad2;           // so many in this strip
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
            if (x<width && y<height) d[j] = src[(y*width+x)*inputs+id.x];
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
    uint from = (f*tiles+tile)*inputs+part;
    uint row = group.y*8+tid.x, w = weightsAt+(f*outputs+row)*inputs*4+tid.y;
    [loop] for (uint k=0;k<inputs;k+=4) {
        [unroll] for (uint t0=0;t0<4;++t0) {
            float4 v = 0;
            if (k+part<inputs && tile+16*t0<tiles) v = src[from+16*t0*inputs+k];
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
            uint index = ((top+y)*width+left+x)*outputs+id.x;
            float4 z = r[y]+bias;
            if (layer>0 && layer<5) z = max(z,0);
            if (layer==5) z += residual[index];
            dst[index] = z;
        }
    }
}
