//******************************************************************************
//*  scmRTOS new-model demo on AVR (QEMU arduino-mega-2560, ATmega2560).
//*
//*  Same three-task shape as the Cortex demo, proving the template model on an
//*  8-bit target with the direct (scheme-0) context switch and descending
//*  priority order. Output goes over USART0 (QEMU routes it to stdio).
//******************************************************************************
#include <scmRTOS.h>
#include <avr/io.h>
#include <avr/interrupt.h>

namespace
{
    void uart_init()
    {
        UBRR0H = 0;
        UBRR0L = 103;                       // 9600 baud @16 MHz (QEMU ignores timing)
        UCSR0B = (1 << TXEN0);
        UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);   // 8N1
    }

    void uart_putc(char c)
    {
        while (!(UCSR0A & (1 << UDRE0))) { }
        UDR0 = static_cast<uint8_t>(c);
    }

    void uart_puts(const char* s)
    {
        TCritSect cs;                       // keep a line atomic between tasks
        while (*s) uart_putc(*s++);
    }

    void timer1_init()                      // CTC, ~1 kHz system tick
    {
        TCCR1A = 0;
        TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);   // CTC, prescaler 64
        OCR1A  = 250 - 1;                   // 16 MHz / 64 / 250 = 1 kHz
        TIMSK1 = (1 << OCIE1A);
    }
}

constinit OS::TEventFlag work_ready;
volatile int   rounds = 0;

struct Ticker : OS::Task<Ticker, 192> { static OS_PROCESS void exec(); };
struct Worker : OS::Task<Worker, 192> { static OS_PROCESS void exec(); };
struct Blink  : OS::Task<Blink,  192> { static OS_PROCESS void exec(); };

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
            for (;;) { }                    // host (run.sh) stops QEMU at the marker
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

int main()
{
    uart_init();
    timer1_init();                          // interrupts stay off until the first
                                            // task starts (its frame re-enables them)
    uart_puts("scmRTOS template-model demo on QEMU (AVR)\r\n");
    OS::run();                          // task set: config/scmRTOS_TASKS.h
}
