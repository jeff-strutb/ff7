#!/bin/sh
# From repository root. The Vulkan loader is opened by the game.
set -eu
d=build/film-port
mkdir -p "$d"
p=native/platform
movies=build/native/data/psx/movies
unset FF7_FILM_AUTO FF7_FILM_GPU FF7_PLAIN_FILMS
clang -O3 -std=gnu11 -DFF7_FILM_COMPUTE -DFF7_FILM_EMBED -DFILM_TEST_REQUIRE_GPU -DFILM_TEST_TIMING \
    -I"$p/include" -I"$p/host" -I"${VULKAN_SDK:-/opt/homebrew}/include" \
    "$p/movie/str.c" "$p/movie/mdec.c" "$p/movie/xa.c" "$p/movie/mov.c" "$p/movie/sharp.c" "$p/movie/window.c" "$p/movie/motion.c" "$p/movie/dots.c" \
    "$p/movie/tests/vulkan_movie.c" "$p/host/posix/host_posix.c" "$p/render/vulkan/rdr_vulkan.c" \
    native/models/films.S -ldl -lpthread -lm -o "$d/vkplay"
"$d/vkplay" shutter "$movies/OPENINGE.MOV" "$movies/ENDING2E.MOV"
for net in 2 1 0; do
    "$d/vkplay" library "$movies" "$net" 2>"$d/vk-$net.log" || { tail "$d/vk-$net.log"; exit 1; }
done
