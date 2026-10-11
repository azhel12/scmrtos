#!/usr/bin/env bash
# Build + run the scmRTOS AVR demo under QEMU (arduino-mega-2560 / ATmega2560).
#
# Needs an AVR toolchain on PATH (avr-g++, avr-libc). If it is not installed
# system-wide, point AVR_BIN at an extracted toolchain, e.g.:
#   AVR_BIN=/tmp/avrtc/root/usr/bin ./run.sh
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
[ -n "$AVR_BIN" ] && export PATH="$AVR_BIN:$PATH"

MCU=atmega2560
CXX=avr-g++
INC="-I$ROOT/core -I$ROOT/port/avr/gcc -I$HERE/config"
FLAGS="-mmcu=$MCU -std=c++20 -Os -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-threadsafe-statics"

OUT="${TMPDIR:-/tmp}/scm_qemu_avr"
mkdir -p "$OUT"
ELF="$OUT/firmware.elf"

set -x
$CXX $FLAGS $INC -c "$ROOT/core/os_kernel.cpp"               -o "$OUT/os_kernel.o"
$CXX $FLAGS $INC -c "$ROOT/core/os_services.cpp"             -o "$OUT/os_services.o"
$CXX $FLAGS $INC -c "$ROOT/core/usrlib.cpp"                  -o "$OUT/usrlib.o"
$CXX $FLAGS $INC -c "$ROOT/port/avr/gcc/os_target.cpp"       -o "$OUT/os_target.o"
$CXX $FLAGS $INC -c "$ROOT/port/avr/gcc/os_target_asm.S"     -o "$OUT/os_target_asm.o"
$CXX $FLAGS $INC -c "$HERE/main.cpp"                         -o "$OUT/main.o"
$CXX $FLAGS -Wl,--gc-sections "$OUT"/*.o -o "$ELF"
set +x
avr-size "$ELF"

echo "=== running arduino-mega-2560 (stops at marker, 15s safety timeout) ==="
timeout 15 qemu-system-avr -M mega2560 -nographic -bios "$ELF" 2>&1 | sed -u '/done -> exit/q' || true
