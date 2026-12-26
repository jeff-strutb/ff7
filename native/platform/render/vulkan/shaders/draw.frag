#version 450
/* rdr.h's equations up to the blend, which the pipeline does. */
layout(location = 0) in vec2  v_uv;
layout(location = 1) in vec4  v_rgba;
layout(location = 2) in float v_fog;

layout(set = 0, binding = 0) uniform texture2D u_tex;      /* white when a draw has none */
layout(set = 1, binding = 0) uniform sampler   u_smp;

layout(push_constant) uniform P {
    vec4  fog;                  /* its colour; a: 1 when the draw has fog */
    float ref;                  /* the alpha test's reference, 0..1 */
} p;

/* only a pipeline that tests alpha has the discard, so that the others test depth early */
layout(constant_id = 0) const bool ALPHA_TEST = false;

layout(location = 0) out vec4 o_rgba;

void main()
{
    vec4 c = texture(sampler2D(u_tex, u_smp), v_uv) * v_rgba;
    if (ALPHA_TEST && c.a <= p.ref)
        discard;
    if (p.fog.a != 0.0)
        c.rgb = mix(p.fog.rgb, c.rgb, v_fog);
    o_rgba = c;
}
