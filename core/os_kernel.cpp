//******************************************************************************
//*
//*     FULLNAME:  Single-Chip Microcontroller Real-Time Operating System
//*
//*     NICKNAME:  scmRTOS
//*
//*     PURPOSE:  OS Kernel Source
//*
//*     Version: v5.2.0
//*
//*
//*     Copyright (c) 2003-2021, scmRTOS Team
//*
//*     Permission is hereby granted, free of charge, to any person
//*     obtaining  a copy of this software and associated documentation
//*     files (the "Software"), to deal in the Software without restriction,
//*     including without limitation the rights to use, copy, modify, merge,
//*     publish, distribute, sublicense, and/or sell copies of the Software,
//*     and to permit persons to whom the Software is furnished to do so,
//*     subject to the following conditions:
//*
//*     The above copyright notice and this permission notice shall be included
//*     in all copies or substantial portions of the Software.
//*
//*     THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
//*     EXPRESS  OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
//*     MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
//*     IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
//*     CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
//*     TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH
//*     THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//*
//*     =================================================================
//*     Project sources: https://github.com/scmrtos/scmrtos
//*     Documentation:   https://github.com/scmrtos/scmrtos/wiki/Documentation
//*     Wiki:            https://github.com/scmrtos/scmrtos/wiki
//*     Sample projects: https://github.com/scmrtos/scmrtos-sample-projects
//*     =================================================================
//*
//******************************************************************************

#include "scmRTOS.h"

using namespace OS;

// TKernel is an all-static class: no global object, its state is the
// zero-initialized TKernel::State (see os_kernel.h).

//------------------------------------------------------------------------------
//
//    TKernel functions
//
#if scmRTOS_CONTEXT_SWITCH_SCHEME == 0
void TKernel::sched()
{
    uint_fast8_t NextPrty = highest_priority(ReadyProcessMap);
    if(NextPrty != CurProcPriority)
    {
    #if scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE == 1
        context_switch_user_hook();
    #endif

        stack_item_t*  Next_SP      = ProcessTable[NextPrty].StackPointer;
        stack_item_t** Curr_SP_addr = &(ProcessTable[CurProcPriority].StackPointer);
        CurProcPriority = NextPrty;
        os_context_switcher(Curr_SP_addr, Next_SP);
    }
}
#else
//------------------------------------------------------------------------------
void TKernel::sched()
{
    uint_fast8_t NextPrty = highest_priority(ReadyProcessMap);
    if(NextPrty != CurProcPriority)
    {
        SchedProcPriority = NextPrty;

        raise_context_switch();
        do
        {
            enable_context_switch();
            DUMMY_INSTR();
            disable_context_switch();
        }
        while(CurProcPriority != SchedProcPriority); // until context switch done
    }
}
//------------------------------------------------------------------------------
stack_item_t* os_context_switch_hook(stack_item_t* sp) { return Kernel::context_switch_hook(sp); }
//------------------------------------------------------------------------------
#endif // scmRTOS_CONTEXT_SWITCH_SCHEME

//------------------------------------------------------------------------------
//
//       OS Process control block initialization
//
//       Performs:
//           * initializing process data;
//           * initializing stack frame;
//
//       Called from OS::Task<>::init() via OS::run()'s fold expansion,
//       replacing the old per-object constructor + register_process().
//
#if SEPARATE_RETURN_STACK == 0

void TBaseProcess::init( stack_item_t * StackPoolEnd
                       , void (*exec)()
                   #if scmRTOS_DEBUG_ENABLE == 1
                       , stack_item_t * aStackPool
                       , const char   * name_str
                   #endif
                       )
{
#if scmRTOS_DEBUG_ENABLE == 1
    WaitingFor = 0;
    StackPool  = aStackPool;
    StackSize  = StackPoolEnd - aStackPool;
    Name       = name_str;
#endif

    init_stack_frame( StackPoolEnd
                    , exec
                #if scmRTOS_DEBUG_ENABLE == 1
                    , aStackPool
                #endif
                    );
}

#else  // SEPARATE_RETURN_STACK

void TBaseProcess::init( stack_item_t * StackPoolEnd
                       , stack_item_t * RStackPoolEnd
                       , void (*exec)()
                   #if scmRTOS_DEBUG_ENABLE == 1
                       , stack_item_t * aStackPool
                       , stack_item_t * aRStackPool
                       , const char   * name_str
                   #endif
                       )
{
#if scmRTOS_DEBUG_ENABLE == 1
    WaitingFor = 0;
    StackPool  = aStackPool;
    StackSize  = StackPoolEnd - aStackPool;
    Name       = name_str;
    RStackPool = aRStackPool;
    RStackSize = RStackPoolEnd - aRStackPool;
#endif

    init_stack_frame( StackPoolEnd
                    , RStackPoolEnd
                    , exec
                #if scmRTOS_DEBUG_ENABLE == 1
                    , aStackPool
                    , aRStackPool
                #endif
                    );
}

#endif // SEPARATE_RETURN_STACK
//------------------------------------------------------------------------------
void TBaseProcess::sleep(timeout_t timeout)
{
    TCritSect cs;

    Kernel::ProcessTable[Kernel::CurProcPriority].Timeout = timeout;
    Kernel::set_process_unready(Kernel::CurProcPriority);
    Kernel::scheduler();
}
//------------------------------------------------------------------------------
void OS::TBaseProcess::wake_up(TPriority pr)
{
    TCritSect cs;

    TBaseProcess& p = Kernel::ProcessTable[pr];
    if(p.Timeout)
    {
        p.Timeout = 0;
        Kernel::set_process_ready(pr);
        Kernel::scheduler();
    }
}
//------------------------------------------------------------------------------
void OS::TBaseProcess::force_wake_up(TPriority pr)
{
    TCritSect cs;

    Kernel::ProcessTable[pr].Timeout = 0;
    Kernel::set_process_ready(pr);
    Kernel::scheduler();
}
//------------------------------------------------------------------------------
#if scmRTOS_PROCESS_RESTART_ENABLE == 1
void TBaseProcess::reset_controls(TPriority pr)
{
    TBaseProcess& p = Kernel::ProcessTable[pr];

    Kernel::set_process_unready(pr);
    if(p.WaitingProcessMap)
    {
        clr_prio_tag( *p.WaitingProcessMap, get_prio_tag(pr) );  // remove process from service's process map
        p.WaitingProcessMap = 0;
    }
    p.Timeout = 0;
#if scmRTOS_DEBUG_ENABLE == 1
    p.WaitingFor = 0;
#endif
}
#endif  // scmRTOS_PROCESS_RESTART_ENABLE
//------------------------------------------------------------------------------
//
//
//   Idle Process
//
//
void OS::idle_process::exec()
{
    for(;;)
    {
    #if scmRTOS_IDLE_HOOK_ENABLE == 1
        idle_process_user_hook();
    #endif

    #if scmRTOS_TARGET_IDLE_HOOK_ENABLE == 1
        idle_process_target_hook();
    #endif
    }
}
//------------------------------------------------------------------------------
#if scmRTOS_DEBUG_ENABLE == 1
size_t TBaseProcess::stack_slack() const
{
     size_t slack = 0;
     const stack_item_t * Stack = StackPool;
     while (*Stack++ == scmRTOS_STACK_PATTERN)
         slack++;
     return slack;
}
#endif // scmRTOS_DEBUG_ENABLE
//------------------------------------------------------------------------------
