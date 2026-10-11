#!/usr/bin/env bash
# Build + run the feature test under QEMU: ./run.sh {m0|m3|m4}
# Exit status 0 only if the firmware reports RESULT: PASS.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
DEMO="$ROOT/examples/qemu/cortex"
VARIANT="${1:-m3}"

case "$VARIANT" in
    m3) CPU=cortex-m3; FLOAT="-mfloat-abi=soft";                   MACH=lm3s6965evb ;;
    m0) CPU=cortex-m0; FLOAT="-mfloat-abi=soft";                   MACH=microbit ;;
    m4) CPU=cortex-m4; FLOAT="-mfloat-abi=hard -mfpu=fpv4-sp-d16"; MACH=mps2-an386 ;;
    *)  echo "usage: $0 {m0|m3|m4}"; exit 2 ;;
esac

OUT="${TMPDIR:-/tmp}/scm_features_$VARIANT"
mkdir -p "$OUT"

ARCH="-mcpu=$CPU -mthumb $FLOAT"
INC="-I$ROOT/core -I$ROOT/port/cortex/mx-gcc -I$HERE/config"
CFLAGS="$ARCH -ffreestanding -Os -ffunction-sections -fdata-sections"
CXXFLAGS="$CFLAGS -std=c++20 -fno-exceptions -fno-rtti -fno-threadsafe-statics"

arm-none-eabi-gcc $CFLAGS $INC -c "$DEMO/startup.c" -o "$OUT/startup.o"
for s in "$ROOT/core/os_kernel.cpp" "$ROOT/core/os_services.cpp" "$ROOT/core/usrlib.cpp" \
         "$ROOT/port/cortex/mx-gcc/os_target.cpp" "$ROOT/port/cortex/mx-gcc/os_target_asm.S" "$HERE/main.cpp"; do
    arm-none-eabi-g++ $CXXFLAGS $INC -c "$s" -o "$OUT/$(basename "$s").o"
done
arm-none-eabi-g++ $ARCH -nostartfiles -T "$DEMO/lm3s6965.ld" -Wl,--gc-sections "$OUT"/*.o -o "$OUT/test.elf"

LOG="$OUT/run.log"
timeout 15 qemu-system-arm -M "$MACH" -nographic -semihosting -kernel "$OUT/test.elf" 2>&1 \
    | sed -u '/done -> exit/q' | tee "$LOG" || true
grep -q "RESULT: PASS" "$LOG"
