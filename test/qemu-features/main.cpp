//******************************************************************************
//*  Feature test under QEMU (Cortex-M): compile-time start state, process
//*  restart, debug info. Prints one line per check, then PASS/FAIL.
//******************************************************************************
#include <scmRTOS.h>

namespace
{
    void sh_puts(const char* s)                 // semihosting SYS_WRITE0
    {
        register int         r0 __asm__("r0") = 0x04;
        register const char* r1 __asm__("r1") = s;
        __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");   // r0 is corrupted on return
    }

    unsigned failures = 0;

    void check(bool ok, const char* what)
    {
        char line[64] = "  ok   ";
        if (!ok) { line[2] = 'F'; line[3] = 'A'; line[4] = 'I'; line[5] = 'L'; ++failures; }
        unsigned i = 7;
        while (*what && i < sizeof(line) - 3) line[i++] = *what++;
        line[i++] = '\r'; line[i++] = '\n'; line[i] = 0;
        sh_puts(line);
    }
}

constinit OS::TEventFlag flag;
volatile unsigned late_runs     = 0;
volatile unsigned waiter_enters = 0;
volatile unsigned waiter_got    = 0;

struct Controller : OS::Task<Controller, 512> { static OS_PROCESS void exec(); };
struct Waiter     : OS::Task<Waiter,     512> { static OS_PROCESS void exec(); };
struct Late       : OS::Task<Late,       512>
{
    static constexpr OS::TProcessStartState start_state = OS::pssSuspended;
    static OS_PROCESS void exec();
};

// Priorities and the start state are compile-time facts.
static_assert(Controller::index == 0 && Waiter::index == 1 && Late::index == 2);
static_assert(OS::PROCESS_COUNT == 4);
static_assert(sizeof(OS::TProcessMap) == sizeof(uint_fast8_t));
static_assert(OS::detail::initial_ready_map(OS::AppTasks{}) ==
              ((1u << Controller::prio) | (1u << Waiter::prio) | (1u << OS::idle_process::prio)));

void Controller::exec()
{
    check(OS::os_running(), "os_running() inside a task");
    check(Late::is_suspended() && late_runs == 0, "suspended-start task is not ready");

    OS::sleep(10);
    check(late_runs == 0, "suspended-start task did not run by itself");

    Late::start();
    OS::sleep(3);
    check(late_runs >= 1, "start() runs the suspended-start task");

    check(waiter_enters == 1 && Waiter::is_suspended(), "waiter blocked on the flag");
    Waiter::terminate();
    check(Waiter::is_suspended() && waiter_enters == 1, "terminate() stops the waiter");

    flag.signal();                      // waiter was detached: nobody must wake up
    OS::sleep(2);
    check(waiter_got == 0 && waiter_enters == 1, "terminated waiter left the flag's waiters map");
    flag.clear();

    Waiter::start();
    OS::sleep(2);
    check(waiter_enters == 2, "start() reruns exec() from the top");

    flag.signal();
    OS::sleep(2);
    check(waiter_got == 1, "restarted waiter receives the flag");

    const OS::TBaseProcess* w = OS::get_proc(Waiter::prio);
    check(w == Waiter::control_block() && w->priority() == Waiter::prio, "get_proc()/priority() agree");
    check(w->stack_size() == 512 / sizeof(stack_item_t), "debug: stack_size()");
    check(w->stack_slack() > 0 && w->stack_slack() < w->stack_size(), "debug: stack_slack()");

    sh_puts(failures ? "RESULT: FAIL\r\n" : "RESULT: PASS\r\n");
    sh_puts("done -> exit\r\n");
    for (;;) __asm__ volatile ("wfi");
}

void Waiter::exec()
{
    waiter_enters = waiter_enters + 1;
    for (;;)
    {
        flag.wait();
        waiter_got = waiter_got + 1;
    }
}

void Late::exec()
{
    for (;;)
    {
        late_runs = late_runs + 1;
        OS::sleep(1);
    }
}

int main()
{
    OS::run();
}
