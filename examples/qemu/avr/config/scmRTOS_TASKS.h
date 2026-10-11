//******************************************************************************
//*  Application task set — fixed at compile time.
//*
//*  Priority == position in the list (first == highest); the idle process is
//*  appended automatically. Forward declarations are enough here.
//******************************************************************************
#ifndef scmRTOS_TASKS_H
#define scmRTOS_TASKS_H

struct Ticker;
struct Worker;
struct Blink;

namespace OS
{
    using AppTasks = TaskList<Ticker, Worker, Blink>;
}

#endif // scmRTOS_TASKS_H
