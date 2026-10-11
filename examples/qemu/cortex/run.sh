#!/usr/bin/env bash
# Build + run the scmRTOS template-model demo under QEMU for a Cortex-M machine.
#
#   ./run.sh m3   -> lm3s6965evb  (Cortex-M3,  priority order 1, no FPU)
#   ./run.sh m0   -> microbit     (Cortex-M0,  priority order 0)
#   ./run.sh m4   -> mps2-an386   (Cortex-M4F, priority order 1, FPU)
#
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
VARIANT="${1:-m3}"

case "$VARIANT" in
    m3) CPU=cortex-m3;   FLOAT="-mfloat-abi=soft";              MACH=lm3s6965evb ;;
    m0) CPU=cortex-m0;   FLOAT="-mfloat-abi=soft";              MACH=microbit ;;
    m4) CPU=cortex-m4;   FLOAT="-mfloat-abi=hard -mfpu=fpv4-sp-d16"; MACH=mps2-an386 ;;
    *)  echo "usage: $0 {m0|m3|m4}"; exit 2 ;;
esac

OUT="${TMPDIR:-/tmp}/scm_qemu_$VARIANT"
mkdir -p "$OUT"
ELF="$OUT/firmware.elf"

CC=arm-none-eabi-gcc
CXX=arm-none-eabi-g++
ARCH="-mcpu=$CPU -mthumb $FLOAT"
INC="-I$ROOT/core -I$ROOT/port/cortex/mx-gcc -I$HERE/config"
CFLAGS="$ARCH -ffreestanding -Os -ffunction-sections -fdata-sections"
CXXFLAGS="$CFLAGS -std=c++20 -fno-exceptions -fno-rtti"

set -x
$CC  $CFLAGS  $INC -c "$HERE/startup.c"                         -o "$OUT/startup.o"
$CXX $CXXFLAGS $INC -c "$ROOT/core/os_kernel.cpp"              -o "$OUT/os_kernel.o"
$CXX $CXXFLAGS $INC -c "$ROOT/core/os_services.cpp"            -o "$OUT/os_services.o"
$CXX $CXXFLAGS $INC -c "$ROOT/core/usrlib.cpp"                 -o "$OUT/usrlib.o"
$CXX $CXXFLAGS $INC -c "$ROOT/port/cortex/mx-gcc/os_target.cpp" -o "$OUT/os_target.o"
$CXX $CXXFLAGS $INC -c "$ROOT/port/cortex/mx-gcc/os_target_asm.S" -o "$OUT/os_target_asm.o"
$CXX $CXXFLAGS $INC -c "$HERE/main.cpp"                        -o "$OUT/main.o"

$CXX $ARCH -nostartfiles -T "$HERE/lm3s6965.ld" -Wl,--gc-sections \
     "$OUT"/*.o -o "$ELF"
set +x

echo "=== running $MACH (stops at final marker, 15s safety timeout) ==="
# `sed q` quits at the marker, closing the pipe so QEMU dies (SIGPIPE) — works on
# every machine regardless of semihosting SYS_EXIT support.
timeout 15 qemu-system-arm -M "$MACH" -nographic -semihosting \
    -kernel "$ELF" 2>&1 | sed -u '/done -> exit/q' || true
