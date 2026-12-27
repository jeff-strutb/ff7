#version 450
#extension GL_GOOGLE_include_directive : require
/* rdr.h's equations up to the blend, which the pipeline does. */
layout(location = 0) in vec2  v_uv;
layout(location = 1) in vec4  v_rgba;
layout(location = 2) in float v_fog;

layout(set = 0, binding = 0) uniform texture2D u_tex;      /* white when a draw has none */
layout(set = 1, binding = 0) uniform sampler   u_smp;

layout(push_constant) uniform P {
    vec4  fog;                  /* its colour; a: 1 when the draw has fog */
    float ref;                  /* the alpha test's reference, 0..1 */
    float film;                 /* how strong a film's grain is */
    vec2  film_size;            /* of a film's picture; 0: no film */
    vec4  film_at;
} p;

/* only a pipeline that tests alpha has the discard, so that the others test depth early */
layout(constant_id = 0) const bool ALPHA_TEST = false;

layout(location = 0) out vec4 o_rgba;

#define V2 vec2
#define V3 vec3
#define V4 vec4
#define I2 ivec2
#define MIX mix
#define FRACT fract
#define T_P
#define T_A
#define TEX(i) texelFetch(sampler2D(u_tex, u_smp), i, 0).rgb
#include "film.glsl"            /* build.sh writes it from ../../film_shader.h */

void main()
{
    vec2 apart = fwidth(v_uv);
    vec4 c;
    if (p.film_size.x > 0.0)
        c = vec4(film_colour(v_uv, apart, gl_FragCoord.xy, vec3(p.film, p.film_size), p.film_at), 1.0);
    else
        c = texture(sampler2D(u_tex, u_smp), v_uv) * v_rgba;
    if (ALPHA_TEST && c.a <= p.ref)
        discard;
    if (p.fog.a != 0.0)
        c.rgb = mix(p.fog.rgb, c.rgb, v_fog);
    o_rgba = c;
}
