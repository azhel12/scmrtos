//******************************************************************************
//*  Feature test configuration: debug + process restart enabled.
//*
//*  The task set (and so the process count and priorities) is OS::AppTasks in
//*  scmRTOS_TASKS.h — there is no scmRTOS_PROCESS_COUNT.
//******************************************************************************
#ifndef scmRTOS_CONFIG_H
#define scmRTOS_CONFIG_H

#include <stdint.h>

// Timeout / system-tick counter widths (project-defined, as in scmRTOS samples).
namespace OS
{
    typedef uint16_t timeout_t;
    typedef uint32_t tick_count_t;
}

#define scmRTOS_SYSTIMER_NEST_INTS_ENABLE        0
#define scmRTOS_SYSTEM_TICKS_ENABLE              1
#define scmRTOS_SYSTIMER_HOOK_ENABLE             0
#define scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE  0
#define scmRTOS_IDLE_HOOK_ENABLE                 0

#define scmRTOS_DEBUG_ENABLE                     1
#define scmRTOS_PROCESS_RESTART_ENABLE           1

#define scmRTOS_IDLE_PROCESS_STACK_SIZE          128

#endif // scmRTOS_CONFIG_H
