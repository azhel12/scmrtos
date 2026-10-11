# QEMU examples — compile-time task model

Runnable end-to-end demos that prove the full-static kernel actually schedules
under emulation. Each demo runs the same three tasks — `Ticker` (highest
priority) wakes `Worker` through an `OS::TEventFlag`, while a lower-priority
`Blink` runs on a timeout — so the interleaved console output demonstrates real
preemptive context switching, the system tick, and a service.

The task set lives in each demo's `config/scmRTOS_TASKS.h`
(`OS::AppTasks = OS::TaskList<Ticker, Worker, Blink>`); `main()` just calls
`OS::run()`. See `REFACTORING.md` at the repo root for the model and a size
comparison with the original scmRTOS.

## Platform matrix

| Demo | Machine | Core | Priority order | Switch scheme | Status |
|------|---------|------|----------------|---------------|--------|
| `cortex/run.sh m0` | `microbit`     | Cortex-M0  | 0 (ascending, `__builtin_ctz`) | PendSV (1) | ✅ runs |
| `cortex/run.sh m3` | `lm3s6965evb`  | Cortex-M3  | 1 (descending, `clz`)          | PendSV (1) | ✅ runs |
| `cortex/run.sh m4` | `mps2-an386`   | Cortex-M4F | 1 (descending) + FPU context   | PendSV (1) | ✅ runs |
| `avr/run.sh`       | `mega2560`     | ATmega2560 | 1 (descending, loop)           | direct (0) | ✅ runs |

Between them the two ports cover **both priority orders**, **both context-switch
schemes**, and the **FPU stack-frame** path.

### Not emulatable in QEMU
`qemu-system-arm`/`-avr` are the only system emulators that fit these ports.
There is **no usable QEMU system target** for the other scmRTOS architectures, so
they stop at compile/inspection only:
- **MSP430**, **Blackfin**, **STM8** — no QEMU system model exists.
- **ARM7TDMI** (`port/arm7/gcc`) — QEMU has no LPC2xxx/AT91SAM7 board, and the port
  needs board-specific config headers that don't ship in this repo.

## Running

Cortex-M (needs `arm-none-eabi-g++` and `qemu-system-arm`):
```sh
examples/qemu/cortex/run.sh m3      # or m0 / m4
```

AVR (needs `avr-g++` + `avr-libc` and `qemu-system-avr`):
```sh
examples/qemu/avr/run.sh
# if the toolchain isn't installed system-wide, point AVR_BIN at it:
AVR_BIN=/path/to/avr/bin examples/qemu/avr/run.sh
```

Feature test (suspended start state, `terminate()`/restart, debug info) on the
same Cortex-M machines; exits non-zero unless the firmware reports `RESULT: PASS`:
```sh
test/qemu-features/run.sh m3      # or m0 / m4
```

Each script builds, then runs QEMU and stops it the moment the firmware prints
`done -> exit` (the host closes the pipe — works on every machine regardless of
semihosting `SYS_EXIT` support). A 15 s timeout is the safety net.

## How output / termination work
- **Cortex-M**: console via ARM **semihosting** `SYS_WRITE0` (machine-independent;
  no per-board UART address). Run QEMU with `-semihosting`.
- **AVR**: console via **USART0**, which QEMU routes to stdio.
