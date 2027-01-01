/* film_shader.h: how a film's picture is drawn, for the fragment shader of every renderer (rdr.h: film).
 *
 * Each pixel is mixed from the twelve texels round it by a kernel that is turned and stretched along the edge that
 * runs there, so that an outline stays one line and does not come out in steps. It is kept between the four nearest
 * texels, so nothing rings, and is made a little sharper, by how far it is from the twelve evenly mixed. Then the grain
 * of film goes over it, where it has a strength. A picture without one, the full net's (movie/film_gpu.h), has its own
 * detail and is made less sharp here. It is what the FF6 port does with its movies. The method of the enlarging and its numbers are
 * the first pass (EASU) of AMD FidelityFX Super Resolution 1.0, written anew:
 *
 * Copyright (c) 2021 Advanced Micro Devices, Inc. All rights reserved. Permission is hereby granted, free of charge, to
 * any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the
 * Software without restriction, including without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to
 * do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE
 * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
 * OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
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
"float bright(V3 c) { return c.g + 0.5 * (c.r + c.b); }\n" \
"V3 look(float part, float above, float left, float here, float right, float below)\n" \
"{\n" \
"    V2 across = V2(right - left, below - above);\n" \
"    V2 most = max(max(abs(V2(right, below) - here), abs(here - V2(left, above))), V2(1.0 / 65536.0, 1.0 / 65536.0));\n" \
"    V2 even = clamp(abs(across) / most, 0.0, 1.0);\n" \
"    return V3(across, dot(even, even)) * part;\n" \
"}\n" \
"V4 share(V3 colour, V2 from, V2 way, V2 stretch, float lobe)\n" \
"{\n" \
"    V2 at = V2(dot(from, way), dot(from, V2(-way.y, way.x))) * stretch;\n" \
"    float d = min(dot(at, at), 1.0 / lobe), base = 0.4 * d - 1.0, window = lobe * d - 1.0;\n" \
"    return V4(colour, 1.0) * ((1.5625 * base * base - 0.5625) * window * window);\n" \
"}\n" \
"V3 along_edges(V2 place, float sharper, I2 size T_P)\n" \
"{\n" \
"    V2 p = FRACT(place);\n" \
"    I2 o = I2(floor(place));\n" \
"    V3 b = film_texel(o + I2(0, -1), size T_A), c = film_texel(o + I2(1, -1), size T_A);\n" \
"    V3 e = film_texel(o + I2(-1, 0), size T_A), f = film_texel(o, size T_A);\n" \
"    V3 g = film_texel(o + I2(1, 0), size T_A), h = film_texel(o + I2(2, 0), size T_A);\n" \
"    V3 i = film_texel(o + I2(-1, 1), size T_A), j = film_texel(o + I2(0, 1), size T_A);\n" \
"    V3 k = film_texel(o + I2(1, 1), size T_A), l = film_texel(o + I2(2, 1), size T_A);\n" \
"    V3 n = film_texel(o + I2(0, 2), size T_A), q = film_texel(o + I2(1, 2), size T_A);\n" \
"    float bf = bright(f), bg = bright(g), bj = bright(j), bk = bright(k);\n" \
"    V3 seen = look((1.0 - p.x) * (1.0 - p.y), bright(b), bright(e), bf, bg, bj)\n" \
"            + look(p.x * (1.0 - p.y), bright(c), bf, bg, bright(h), bk)\n" \
"            + look((1.0 - p.x) * p.y, bf, bright(i), bj, bk, bright(n))\n" \
"            + look(p.x * p.y, bg, bj, bk, bright(l), bright(q));\n" \
"    float steep = dot(seen.xy, seen.xy), edge = 0.25 * seen.z * seen.z, lobe = 0.5 - 0.29 * edge;\n" \
"    V2 way = V2(1.0, 0.0);\n" \
"    if (steep >= 1.0 / 32768.0) way = seen.xy / sqrt(steep);\n" \
"    V2 stretch = V2(1.0 + (1.0 / max(abs(way.x), abs(way.y)) - 1.0) * edge, 1.0 - 0.5 * edge);\n" \
"    V4 all = share(b, V2(0.0, -1.0) - p, way, stretch, lobe) + share(c, V2(1.0, -1.0) - p, way, stretch, lobe)\n" \
"           + share(e, V2(-1.0, 0.0) - p, way, stretch, lobe) + share(f, V2(0.0, 0.0) - p, way, stretch, lobe)\n" \
"           + share(g, V2(1.0, 0.0) - p, way, stretch, lobe) + share(h, V2(2.0, 0.0) - p, way, stretch, lobe)\n" \
"           + share(i, V2(-1.0, 1.0) - p, way, stretch, lobe) + share(j, V2(0.0, 1.0) - p, way, stretch, lobe)\n" \
"           + share(k, V2(1.0, 1.0) - p, way, stretch, lobe) + share(l, V2(2.0, 1.0) - p, way, stretch, lobe)\n" \
"           + share(n, V2(0.0, 2.0) - p, way, stretch, lobe) + share(q, V2(1.0, 2.0) - p, way, stretch, lobe);\n" \
"    V3 sum = all.rgb / all.a, even = 0.125 * (f + g + j + k) + 0.0625 * (b + c + e + h + i + l + n + q);\n" \
"    sum += sharper * (sum - even);\n" \
"    return clamp(sum, min(min(f, g), min(j, k)), max(max(f, g), max(j, k)));\n" \
"}\n" \
"V3 film_colour(V2 uv, V2 apart, V2 pixel, V3 film, V4 at T_P)\n" \
"{\n" \
"    I2 size = I2(film.yz);\n" \
"    V2 place = uv * film.yz - 0.5, step_ = apart * film.yz, q = 0.25 * step_;\n" \
"    V3 c;\n" \
"    if (max(step_.x, step_.y) > 1.0)\n" \
"        c = 0.25 * (film_even(place - q, size T_A) + film_even(place + q, size T_A)\n" \
"                    + film_even(place + V2(q.x, -q.y), size T_A) + film_even(place + V2(-q.x, q.y), size T_A));\n" \
"    else\n" \
"        c = along_edges(place, film.x > 0.0 ? 0.8 : 0.32, size T_A);\n" \
"    if (film.x > 0.0) c = with_grain(c, pixel * min(1.0, 2600.0 * apart.x), film.x, at, size T_A);\n" \
"    return clamp(c, 0.0, 1.0);\n" \
"}\n"

#endif
