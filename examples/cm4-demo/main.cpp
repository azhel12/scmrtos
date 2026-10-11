//******************************************************************************
//*  scmRTOS new-model demo (Cortex-M4).
//*
//*  Tasks are types — no objects, no working constructors. The task set, and
//*  therefore the priorities, is OS::AppTasks in config/scmRTOS_TASKS.h:
//*  first == highest priority.
//******************************************************************************
#include <scmRTOS.h>

// --- tasks ------------------------------------------------------------------
struct Blinker : OS::Task<Blinker, 256> { static OS_PROCESS void exec(); };
struct Worker  : OS::Task<Worker,  256> { static OS_PROCESS void exec(); };

// --- a service object (unchanged runtime API, constant-initialized) ---------
constinit OS::TEventFlag work_ready;

void Blinker::exec()
{
    for (;;)
    {
        work_ready.signal();
        OS::sleep(100);
    }
}

void Worker::exec()
{
    for (;;)
    {
        work_ready.wait();
        // ... do work ...
    }
}

int main()
{
    OS::run();   // builds the stack frames, starts the highest-priority task
}
