/* film_shader.h: how a film's picture is drawn, for the fragment shader of every renderer (rdr.h: film).
 *
 * The picture comes four times as large as the disc's, and is drawn in squares half as large as the disc's points, which
 * is between it and a backdrop's. They are made here, last of all and on the window's own pixels, so that nothing
 * softens them: each has one colour up to its edge. Where they are only a few pixels large their edges share the pixel
 * they meet in, or some would come out wider than others, and where they would be smaller than that there are none.
 * The grain of film is laid on a square as a whole.
 *
 * The three shading languages differ in a few words, which a renderer defines before it: V2 V3 V4 I2, MIX, FRACT,
 * and TEX(i), the colour of the texel at i. Where a texture is handed from function to function (Metal), T_P is the
 * parameter and T_A the argument, else they are nothing. shaders/build.sh takes the lines out for Vulkan, so a line here
 * is one string that ends in a line's end, and nothing else. */
#ifndef FF7_FILM_SHADER_H
#define FF7_FILM_SHADER_H

#define FILM_SHADER \
"V3 grain_texel(I2 i, I2 size T_P) { return TEX(I2(i.x & 511, size.y + (i.y & 511))); }\n" \
"V3 grain_at(V2 place, I2 size T_P)\n" \
"{\n" \
"    V2 a = floor(place), p = place - a;\n" \
"    I2 i = I2(a);\n" \
"    V3 above = MIX(grain_texel(i, size T_A), grain_texel(i + I2(1, 0), size T_A), p.x);\n" \
"    V3 below = MIX(grain_texel(i + I2(0, 1), size T_A), grain_texel(i + I2(1, 1), size T_A), p.x);\n" \
"    return MIX(above, below, p.y) - 128.0 / 255.0;\n" \
"}\n" \
"V3 with_grain(V3 c, V2 place, float strength, V4 at, I2 size T_P)\n" \
"{\n" \
"    V2 turned = V2(0.799 * place.x - 0.602 * place.y, 0.602 * place.x + 0.799 * place.y);\n" \
"    V3 g = (0.86 * grain_at(place + at.xy, size T_A) + 0.5 * grain_at(0.55 * turned + at.zw, size T_A)) * (255.0 / 40.0);\n" \
"    V3 tone = 0.25 * (c.g + 0.5 * (c.r + c.b)) + 0.5 * c;\n" \
"    float all_three = dot(g, V3(0.45, 0.65, 0.25));\n" \
"    g = 0.6 * all_three + 0.4 * g;\n" \
"    return c - strength * pow(max(4.0 * tone * (1.0 - tone), V3(0.0, 0.0, 0.0)), V3(0.75, 0.75, 0.75)) * g;\n" \
"}\n" \
"V3 film_texel(I2 i, I2 size T_P) { return TEX(clamp(i, I2(0, 0), size - I2(1, 1))); }\n" \
"V3 film_even(V2 place, I2 size T_P)\n" \
"{\n" \
"    V2 a = floor(place), p = place - a;\n" \
"    I2 i = I2(a);\n" \
"    V3 above = MIX(film_texel(i, size T_A), film_texel(i + I2(1, 0), size T_A), p.x);\n" \
"    V3 below = MIX(film_texel(i + I2(0, 1), size T_A), film_texel(i + I2(1, 1), size T_A), p.x);\n" \
"    return MIX(above, below, p.y);\n" \
"}\n" \
"V3 square(V2 i, V2 side, I2 size T_P)\n" \
"{\n" \
"    V3 c = film_even(i * side + 0.5, size T_A);\n" \
"    if (side.x > 2.0) c = 0.5 * (c + film_even(i * side + V2(2.5, 0.5), size T_A));\n" \
"    return c;\n" \
"}\n" \
"V3 film_colour(V2 uv, V2 apart, V2 pixel, V3 film, V4 at T_P)\n" \
"{\n" \
"    I2 size = I2(film.yz);\n" \
"    V2 step_ = apart * film.yz, side = V2(2.0, 2.0);\n" \
"    if (step_.x > 1.5 * step_.y) side.x = 4.0;\n" \
"    V2 place = uv * film.yz / side, part = step_ / side;\n" \
"    float most = max(part.x, part.y);\n" \
"    V3 c;\n" \
"    if (most > 0.67) {\n" \
"        V2 here = uv * film.yz - 0.5, q = 0.25 * step_;\n" \
"        c = 0.25 * (film_even(here - q, size T_A) + film_even(here + q, size T_A)\n" \
"                    + film_even(here + V2(q.x, -q.y), size T_A) + film_even(here + V2(-q.x, q.y), size T_A));\n" \
"    } else if (most > 0.25) {\n" \
"        V2 i = floor(place - 0.5), p = clamp((place - 1.0 - i) / part + 0.5, 0.0, 1.0);\n" \
"        c = MIX(MIX(square(i, side, size T_A), square(i + V2(1.0, 0.0), side, size T_A), p.x),\n" \
"                MIX(square(i + V2(0.0, 1.0), side, size T_A), square(i + V2(1.0, 1.0), side, size T_A), p.x), p.y);\n" \
"    } else\n" \
"        c = square(floor(place), side, size T_A);\n" \
"    if (film.x > 0.0) c = with_grain(c, most > 0.67 ? pixel : 2.0 * floor(place), film.x, at, size T_A);\n" \
"    return clamp(c, 0.0, 1.0);\n" \
"}\n"

#endif
