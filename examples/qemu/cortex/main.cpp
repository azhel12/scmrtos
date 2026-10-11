//******************************************************************************
//*  scmRTOS new-model demo running under QEMU (Cortex-M, lm3s6965evb & friends).
//*
//*  Three tasks of decreasing priority. The highest-priority "ticker" wakes a
//*  worker through an event flag; everyone logs over the PL011 UART so the
//*  interleaving proves real preemptive context switching. After a few rounds
//*  the ticker asks QEMU to exit (semihosting) for a deterministic finish.
//******************************************************************************
#include <scmRTOS.h>

//--------------------------------------------------------------- semihosting IO
// Machine-independent console via ARM semihosting (works on lm3s, mps2, microbit
// alike) — no per-board UART address needed. Enable with `qemu ... -semihosting`.
namespace
{
    void sh_puts(const char* s)       // SYS_WRITE0: write null-terminated string
    {
        register int          r0 __asm__("r0") = 0x04;
        register const char*  r1 __asm__("r1") = s;
        __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");   // r0 is corrupted on return
    }

    // Termination is driven from the host (run.sh stops QEMU when it sees the
    // final marker line) — this stays machine-independent because not every
    // QEMU model implements semihosting SYS_EXIT (microbit/M0 does not).
    void done_park()
    {
        for (;;) __asm__ volatile ("wfi");
    }

    void uart_puts(const char* s) { sh_puts(s); }   // one atomic host call per line
}

//--------------------------------------------------------------- app objects
constinit OS::TEventFlag work_ready;
volatile int   rounds = 0;

//--------------------------------------------------------------- tasks
struct Ticker : OS::Task<Ticker, 512> { static OS_PROCESS void exec(); };
struct Worker : OS::Task<Worker, 512> { static OS_PROCESS void exec(); };
struct Blink  : OS::Task<Blink,  512> { static OS_PROCESS void exec(); };

void Ticker::exec()
{
    for (;;)
    {
        uart_puts("[ticker] tick, wake worker\r\n");
        work_ready.signal();
        rounds = rounds + 1;
        if (rounds >= 5)
        {
            uart_puts("[ticker] done -> exit\r\n");
            done_park();
        }
        OS::sleep(20);
    }
}

void Worker::exec()
{
    for (;;)
    {
        work_ready.wait();
        uart_puts("    [worker] got work\r\n");
    }
}

void Blink::exec()
{
    for (;;)
    {
        uart_puts("        [blink] .\r\n");
        OS::sleep(7);
    }
}

//--------------------------------------------------------------- entry
int main()
{
    uart_puts("scmRTOS template-model demo on QEMU\r\n");
    OS::run();                          // task set: config/scmRTOS_TASKS.h
}
