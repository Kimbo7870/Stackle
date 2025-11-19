#!/usr/bin/env bash

outfile="stackle_dump.txt"
: > "$outfile"   # create/empty the file

# 1) Specific files we care about
files=(
  "build.sh"
  "src/main.cpp"
  "CMakeLists.txt"
  "src/CMakeLists.txt"
  "src/saves/save.json"
  "src/resources/shaders/blur.fs"
  "src/levels/level_1.json"
  "src/levels/level_2.json"
  "src/core/board.cpp"
  "src/core/board.h"
  "src/core/level.cpp"
  "src/core/level.h"
  "src/core/playerData.cpp"
  "src/core/playerData.h"
  "src/core/tile.cpp"
  "src/core/tile.h"
  "src/core/types.h"
)

# Dump each specific file (if it exists)
for f in "${files[@]}"; do
  if [[ -f "$f" ]]; then
    echo "===== $f =====" >> "$outfile"
    cat "$f" >> "$outfile"
    printf "\n\n" >> "$outfile"
  else
    echo ">>> WARNING: $f not found" >&2
  fi
done

# 2) Everything in audio/, states/, components/
for dir in "src/app/audio" "src/app/states" "src/app/ui/components"; do
  if [[ -d "$dir" ]]; then
    find "$dir" -type f | while read -r file; do
      echo "===== $file =====" >> "$outfile"
      cat "$file" >> "$outfile"
      printf "\n\n" >> "$outfile"
    done
  else
    echo ">>> WARNING: dir $dir not found" >&2
  fi
done

echo "Wrote dump to $outfile"
