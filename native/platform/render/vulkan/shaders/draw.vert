#version 450
/* A vertex is in clip space already (rdr.h): y is turned over, as Vulkan's points down. */
layout(location = 0) in vec4  a_pos;
layout(location = 1) in vec2  a_uv;
layout(location = 2) in vec4  a_rgba;
layout(location = 3) in float a_fog;

layout(location = 0) out vec2  v_uv;
layout(location = 1) out vec4  v_rgba;
layout(location = 2) out float v_fog;

invariant gl_Position;          /* the same vertex lands at the same depth in every pipeline */

void main()
{
    gl_Position = vec4(a_pos.x, -a_pos.y, a_pos.z, a_pos.w);
    gl_PointSize = 1.0;
    v_uv = a_uv;
    v_rgba = a_rgba;
    v_fog = a_fog;
}
