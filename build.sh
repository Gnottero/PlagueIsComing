#!/usr/bin/env bash
# Usage: ./build.sh        -> compila e avvia
# Dipendenze (glad, glm) in third_party/; GLFW di sistema.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
TP="$HERE/third_party"
mkdir -p "$HERE/build"
gcc -c "$TP/glad/src/glad.c" -I"$TP/glad/include" -o "$HERE/build/glad.o"
g++ -std=c++17 -g -Wall -Wno-unused-parameter \
  "$HERE/main.cpp" "$HERE/gl_utils.cpp" "$HERE/stb_image.cpp" "$HERE/build/glad.o" "$HERE/ambient.cpp" \
  -I"$HERE" -I"$TP/glad/include" -I"$TP/glm" \
  $(pkg-config --cflags --libs glfw3) -lGL -ldl -lpthread -o "$HERE/build/PlagueIsComing"
cp "$HERE/resources" "$HERE/build" -r
cp "$HERE/shaders" "$HERE/build" -r

echo "--- running"
cd "$HERE" && exec "$HERE/build/PlagueIsComing"
