//******************************************************************************
//*  Application task set — fixed at compile time.
//*
//*  Priority == position in the list (first == highest); the idle process is
//*  appended automatically. Forward declarations are enough here.
//******************************************************************************
#ifndef scmRTOS_TASKS_H
#define scmRTOS_TASKS_H

struct Blinker;
struct Worker;

namespace OS
{
    using AppTasks = TaskList<Blinker, Worker>;
}

#endif // scmRTOS_TASKS_H
