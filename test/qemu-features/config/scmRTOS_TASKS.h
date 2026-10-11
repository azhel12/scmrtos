//******************************************************************************
//*  Feature test task set. Late is declared start_state = pssSuspended.
//******************************************************************************
#ifndef scmRTOS_TASKS_H
#define scmRTOS_TASKS_H

struct Controller;
struct Waiter;
struct Late;

namespace OS
{
    using AppTasks = TaskList<Controller, Waiter, Late>;
}

#endif // scmRTOS_TASKS_H
