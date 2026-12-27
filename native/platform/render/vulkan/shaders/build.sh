#!/bin/sh
# Compile the shaders to SPIR-V and write them into ../rdr_vk_spv.h, which is kept in the tree:
# building the game needs no shader compiler. Run after editing a shader here
# (glslangValidator, from glslang or the Vulkan SDK).
set -e
cd "$(dirname "$0")"
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
sed -n 's/^"\(.*\)\\n"[ \\]*$/\1/p' ../../film_shader.h > "$T/film.glsl"
for s in draw.vert draw.frag; do
  n=k_$(echo $s | tr . _)
  glslangValidator -I"$T" -V --target-env vulkan1.0 --vn $n -o "$T/$s.h" $s >/dev/null
  glslangValidator -I"$T" -V --target-env vulkan1.0 -o "$T/$s.spv" $s >/dev/null
  if command -v spirv-val >/dev/null; then
    spirv-val --target-env vulkan1.0 "$T/$s.spv"
  fi
done
{
  echo "/* rdr_vk_spv.h: SPIR-V of shaders/draw.vert and draw.frag, written by shaders/build.sh: do not"
  echo " * edit. */"
  for s in draw.vert draw.frag; do
    sed -n '/^const uint32_t/,$p' "$T/$s.h" | sed 's/^const/static const/'
  done
} > "$T/out.h"
mv "$T/out.h" ../rdr_vk_spv.h
