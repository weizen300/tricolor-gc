#!/bin/sh
# Compiles gc.c and main.c, runs the resulting binary, then removes it.
set -e

cd "$(dirname "$0")"

OUT="gc_program"

cc -std=c11 -Wall -Wextra -g -o "$OUT" gc.c main.c

./"$OUT"

rm -f "$OUT"