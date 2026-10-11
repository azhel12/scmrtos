#!/usr/bin/env bash
# Compile-only verification of the new template kernel for Cortex-M4.
# No link (no startup/linker script here) — this checks the C++ refactor
# compiles for the real target toolchain.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
CXX=arm-none-eabi-g++
FLAGS="-std=c++20 -mcpu=cortex-m4 -mthumb -mfloat-abi=softfp -Wall -Wextra -O2
       -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti"
INC="-I$ROOT/core -I$ROOT/port/cortex/mx-gcc -I$HERE/config"

OUT="${TMPDIR:-/tmp}/scm_cm4"
mkdir -p "$OUT"

set -x
$CXX $FLAGS $INC -c "$ROOT/core/os_kernel.cpp"               -o "$OUT/os_kernel.o"
$CXX $FLAGS $INC -c "$ROOT/core/os_services.cpp"             -o "$OUT/os_services.o"
$CXX $FLAGS $INC -c "$ROOT/core/usrlib.cpp"                  -o "$OUT/usrlib.o"
$CXX $FLAGS $INC -c "$ROOT/port/cortex/mx-gcc/os_target.cpp" -o "$OUT/os_target.o"
$CXX $FLAGS $INC -c "$ROOT/port/cortex/mx-gcc/os_target_asm.S" -o "$OUT/os_target_asm.o"
$CXX $FLAGS $INC -c "$HERE/main.cpp"                         -o "$OUT/main.o"
set +x
echo "=== ALL OBJECTS COMPILED OK ==="
arm-none-eabi-size "$OUT"/*.o
