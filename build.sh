#!/usr/bin/env bash
# Usage: ./build.sh        -> compila e avvia
# Dipendenze: glad, glm e irrKlang sono in third_party/, invece GLFW, FreeType e Assimp vanno installate nel sistema.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
TP="$HERE/third_party"
mkdir -p "$HERE/build"
gcc -c "$TP/glad/src/glad.c" -I"$TP/glad/include" -o "$HERE/build/glad.o"
g++ -std=c++17 -O2 -g -Wall -Wno-unused-parameter \
  "$HERE/src/main.cpp" "$HERE/src/render/gl_utils.cpp" "$HERE/src/world/ambient.cpp" "$HERE/src/ui/text.cpp" \
  "$HERE/src/render/model.cpp" "$HERE/src/game/dialogue.cpp" "$HERE/src/render/lighting.cpp"\
  "$TP/stb/stb_image.cpp" "$HERE/build/glad.o" \
  -I"$HERE/src" -I"$TP/stb" -I"$TP/glad/include" -I"$TP/glm" -I"$TP/irrKlang/include" \
  $(pkg-config --cflags --libs glfw3 freetype2 assimp) -lGL -ldl -lpthread \
  -L"$TP/irrKlang/lib" -lIrrKlang -Wl,-rpath,'$ORIGIN' -o "$HERE/build/PlagueIsComing"
cp "$HERE/resources" "$HERE/build" -r
cp "$HERE/shaders" "$HERE/build" -r
cp "$TP/irrKlang/lib/libIrrKlang.so" "$HERE/build"

echo "--- running"
cd "$HERE" && exec "$HERE/build/PlagueIsComing"
