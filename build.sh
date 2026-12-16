#!/bin/bash

FLAGS=$(cat compile_flags.txt)

mkdir -p build

# Compile graph.c to an object file
gcc $FLAGS -c src/main.c -o build/main.o

if [[ $1 == "clean" ]]; then
    echo "Cleaning build artifacts"
    rm -rf build/
elif [[ $1 == "leaks" ]]; then
  echo "Compiling and running tests with macOS leaks(1)"

  CC=${CC:-clang}
  $CC $FLAGS -g -c src/main.c -o build/main.o
  $CC $FLAGS -g build/main.o -o build/main

  # Run with leaks; report at program exit
  leaks --atExit -- ./build/main ../graphs
else
    # Compile graph.c and create the executable (e.g., build/graph)
    gcc $FLAGS src/main.c -o build/main
fi
