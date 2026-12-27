/* rdr_hlsl.h: the shaders of both Direct3D renderers, compiled at start-up by the system's
 * d3dcompiler_47.dll. They are rdr.h's equations and nothing else. */
#ifndef FF7_RDR_HLSL_H
#define FF7_RDR_HLSL_H
#include "../film_shader.h"

/* one draw's constants: b0. Kept in step with the cbuffer below. */
typedef struct rdrd_const {
    float   fog_rgb[3];
    float   alpha_ref;       /* 0..255; below 0: no test */
    int32_t fog;
    float   film;            /* how strong a film's grain is */
    float   film_size[2];    /* of a film's picture; 0: no film */
    float   film_at[4];
} rdrd_const;                /* 48 bytes, 12 root constants in Direct3D 12 */

static const char k_rdr_hlsl[] =
    "cbuffer U : register(b0) { float3 fog_rgb; float alpha_ref; int fog; float film; float2 film_size; float4 film_at; };\n"
    "Texture2D    tex : register(t0);\n"
    "SamplerState smp : register(s0);\n"
    "struct VI { float4 pos : POSITION; float2 uv : TEXCOORD; float4 col : COLOR; float fog : FOG; };\n"
    "struct VO { float4 pos : SV_Position; float4 col : COLOR0; float2 uv : TEXCOORD0; float fog : TEXCOORD1; };\n"
    "VO vs_main(VI v)\n"
    "{\n"
    "    VO o;\n"
    "    o.pos = v.pos;\n"
    "    o.col = v.col;\n"
    "    o.uv = v.uv;\n"
    "    o.fog = v.fog;\n"
    "    return o;\n"
    "}\n"
    "#define V2 float2\n#define V3 float3\n#define V4 float4\n#define I2 int2\n#define MIX lerp\n#define FRACT frac\n"
    "#define T_P\n#define T_A\n#define TEX(i) tex.Load(int3(i, 0)).rgb\n"
    FILM_SHADER
    "float4 ps_main(VO i) : SV_Target\n"
    "{\n"
    "    float2 apart = fwidth(i.uv);\n"
    "    float4 c = tex.Sample(smp, i.uv) * i.col;\n"       /* no texture: a white one is bound */
    "    if (film_size.x > 0) c = float4(film_colour(i.uv, apart, i.pos.xy, float3(film, film_size), film_at), 1.0);\n"
    "    if (c.a * 255.0 <= alpha_ref + 0.00390625) discard;\n"
    "    if (fog) c.rgb = lerp(fog_rgb, c.rgb, i.fog);\n"
    "    return c;\n"
    "}\n";

#endif
