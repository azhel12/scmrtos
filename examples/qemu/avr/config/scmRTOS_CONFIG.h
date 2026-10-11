//******************************************************************************
//*  AVR demo configuration: feature flags only.
//*
//*  The task set (and so the process count and priorities) is OS::AppTasks in
//*  scmRTOS_TASKS.h — there is no scmRTOS_PROCESS_COUNT.
//******************************************************************************
#ifndef scmRTOS_CONFIG_H
#define scmRTOS_CONFIG_H

#ifndef __ASSEMBLER__
#include <stdint.h>

namespace OS
{
    typedef uint16_t timeout_t;
    typedef uint32_t tick_count_t;
}
#endif

// AVR: cooperative direct context switch (no PendSV); configurable order — use
// descending here to exercise the order-1 priority path.
#define scmRTOS_CONTEXT_SWITCH_SCHEME            0
#define scmRTOS_PRIORITY_ORDER                   1
#define scmRTOS_ISRW_TYPE                        TISRW

#define scmRTOS_SYSTIMER_NEST_INTS_ENABLE        0
#define scmRTOS_SYSTEM_TICKS_ENABLE              1
#define scmRTOS_SYSTIMER_HOOK_ENABLE             0
#define scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE  0
#define scmRTOS_IDLE_HOOK_ENABLE                 0

#define scmRTOS_DEBUG_ENABLE                     0
#define scmRTOS_PROCESS_RESTART_ENABLE           0

#define scmRTOS_IDLE_PROCESS_STACK_SIZE          96

#endif // scmRTOS_CONFIG_H
