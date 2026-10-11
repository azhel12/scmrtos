//******************************************************************************
//*
//*     FULLNAME:  Single-Chip Microcontroller Real-Time Operating System
//*
//*     NICKNAME:  scmRTOS
//*
//*     PURPOSE:  OS Kernel Header. Declarations And Definitions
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
//*****************************************************************************

#ifndef OS_KERNEL_H
#define OS_KERNEL_H

#include <stddef.h>
#include <stdint.h>
#include <usrlib.h>

//------------------------------------------------------------------------------

//==============================================================================
extern "C" NORETURN void os_start(stack_item_t* sp);

#if scmRTOS_CONTEXT_SWITCH_SCHEME == 0
extern "C" void os_context_switcher(stack_item_t** Curr_SP, stack_item_t* Next_SP);
#else
extern "C" stack_item_t* os_context_switch_hook(stack_item_t* sp);
#endif

//==============================================================================

//------------------------------------------------------------------------------
//
//
//     NAME       :   OS
//
//     PURPOSE    :   Namespace for all OS stuff
//
//     DESCRIPTION:   Includes:  Kernel,
//                               Processes,
//                               Mutexes,
//                               Event Flags,
//                               Arbitrary-type Channels,
//                               Messages
//
namespace OS
{

    const stack_item_t STACK_DEFAULT_PATTERN = scmRTOS_STACK_PATTERN;

    class TBaseProcess;

    INLINE void set_prio_tag(volatile TProcessMap & pm, const TProcessMap PrioTag) { pm |=  PrioTag; }
    INLINE void clr_prio_tag(volatile TProcessMap & pm, const TProcessMap PrioTag) { pm &= ~static_cast<unsigned>(PrioTag); }
    INLINE void set_prio_tag(TProcessMap & pm, const TProcessMap PrioTag) { pm |=  PrioTag; }
    INLINE void clr_prio_tag(TProcessMap & pm, const TProcessMap PrioTag) { pm &= ~static_cast<unsigned>(PrioTag); }

    //--------------------------------------------------------------------------
    //
    //  BaseProcess
    //
    //  Implements the per-process runtime control block.
    //
    //      DESCRIPTION:
    //
    //  Unlike the classic scmRTOS, this type is created WITHOUT a working
    //  constructor: the kernel owns an array of them (indexed by priority, so
    //  the priority is not stored), and OS::run() builds each task's initial
    //  stack frame through Task<>::init().
    //
    //
    class TKernelAgent;
    class TService;
    class TKernel;

    class TBaseProcess
    {
        friend class TKernel;
        friend class TISRW;
        friend class TISRW_SS;
        friend class TKernelAgent;
        template<class, size_t, size_t> friend struct Task;

    public:
        TBaseProcess() = default;

    #if SEPARATE_RETURN_STACK == 0

        // Prime the control block + stack frame. Replaces the old constructor.
        void init( stack_item_t * StackPoolEnd
                 , void (*exec)()
             #if scmRTOS_DEBUG_ENABLE == 1
                 , stack_item_t * aStackPool
                 , const char   * name = 0
             #endif
                 );

    protected:
        INLINE void set_unready();
        void init_stack_frame( stack_item_t * StackPoolEnd
                             , void (*exec)()
        #if scmRTOS_DEBUG_ENABLE == 1
                             , stack_item_t * StackPool
        #endif
                             );
    public:

    #else  // SEPARATE_RETURN_STACK

        // Variant for ports with a separate return/data stack (e.g. avr/iar).
        void init( stack_item_t * StackPoolEnd
                 , stack_item_t * RStackPoolEnd
                 , void (*exec)()
             #if scmRTOS_DEBUG_ENABLE == 1
                 , stack_item_t * aStackPool
                 , stack_item_t * aRStackPool
                 , const char   * name = 0
             #endif
                 );

    protected:
        INLINE void set_unready();
        void init_stack_frame( stack_item_t * Stack
                             , stack_item_t * RStack
                             , void (*exec)()
        #if scmRTOS_DEBUG_ENABLE == 1
                             , stack_item_t * StackPool
                             , stack_item_t * RStackPool
        #endif
                             );
    public:

    #endif // SEPARATE_RETURN_STACK

        INLINE TPriority priority() const;

        static void sleep(timeout_t timeout = 0);
        INLINE void wake_up()       { wake_up(priority()); }
        INLINE void force_wake_up() { force_wake_up(priority()); }
        INLINE void start()         { force_wake_up(); }

        INLINE bool is_sleeping() const  { return is_sleeping(priority()); }
        INLINE bool is_suspended() const { return is_suspended(priority()); }

        // By-priority forms: Task<> calls these with its constexpr priority.
        static void wake_up(TPriority pr);
        static void force_wake_up(TPriority pr);
        INLINE static bool is_sleeping(TPriority pr);
        INLINE static bool is_suspended(TPriority pr);

    #if scmRTOS_PROCESS_RESTART_ENABLE == 1
    protected:
        // Detach process `pr` from the kernel and from any service it waits
        // on (used by Task<>::terminate()).
        static void reset_controls(TPriority pr);
    public:
    #endif

    #if scmRTOS_DEBUG_ENABLE == 1
        INLINE TService * waiting_for() const { return WaitingFor; }

        // Byte offset of the name pointer, for debugger support (DebugInfo).
        static constexpr size_t name_offset();
    public:
               size_t       stack_size()  const { return StackSize; }
               size_t       stack_slack() const;
               const char * name()        const { return Name; }
    #endif // scmRTOS_DEBUG_ENABLE

    public:

        //-----------------------------------------------------
        //
        //    Data members
        //
    protected:
        stack_item_t *     StackPointer = nullptr;
        volatile timeout_t Timeout      = 0;
    #if scmRTOS_DEBUG_ENABLE == 1
        TService           * volatile WaitingFor = 0;
        const stack_item_t *          StackPool  = 0;
        size_t                        StackSize  = 0; // as number of stack_item_t items
        const char                  * Name       = 0;
        #if SEPARATE_RETURN_STACK == 1
        const stack_item_t *          RStackPool = 0;
        size_t                        RStackSize = 0;
        #endif
    #endif // scmRTOS_DEBUG_ENABLE

    #if scmRTOS_PROCESS_RESTART_ENABLE == 1
        volatile TProcessMap        * WaitingProcessMap = 0;
    #endif
    };
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    //
    //     NAME       :   TKernel
    //
    ///  Implements kernel-level operations such as
    ///  process management, process-level scheduling,
    ///  ISR-level scheduling, system timing.
    //
    //     DESCRIPTION:
    //
    //
    class TKernel
    {
        //-----------------------------------------------------------
        //
        //     Declarations
        //
        friend class TISRW;
        friend class TISRW_SS;
        friend class TBaseProcess;
        friend class TKernelAgent;
        template<class, size_t, size_t> friend struct Task;

        friend bool                 os_running();
        friend const TBaseProcess * get_proc(uint_fast8_t Prio);
    #if scmRTOS_SYSTEM_TICKS_ENABLE == 1
        friend inline tick_count_t  get_tick_count();
    #endif

        // All-static singleton: there is only ever one kernel, so it carries no
        // instances and no constructor — just static state and static methods.
        TKernel() = delete;

        //-----------------------------------------------------------
        //
        //      Data
        //
        //  All mutable kernel state lives in one zero-initialized (.bss)
        //  object, so kernel code reaches every field from a single base
        //  address, as the classic `Kernel` object did. boot() fills the two
        //  non-zero starting values; a non-zero initializer here would move
        //  the whole object, control blocks included, into .data.
        //
        //  Control blocks are indexed by priority. The task set is fixed at
        //  compile time (OS::AppTasks), so this is a plain array of known
        //  size — no table of pointers, no registration.
        //
    private:
        struct TState
        {
            uint_fast8_t          CurProcPriority;
            volatile uint_fast8_t ISR_NestCount;
        #if scmRTOS_CONTEXT_SWITCH_SCHEME == 1
            volatile uint_fast8_t SchedProcPriority;
        #endif
            volatile TProcessMap  ReadyProcessMap;      // 0 until boot(): OS not running
        #if scmRTOS_SYSTEM_TICKS_ENABLE == 1
            volatile tick_count_t SysTickCount;
        #endif
            TBaseProcess          ProcessTable[PROCESS_COUNT];
        };
        static inline TState State{};

        // The classic names, bound to the fields at compile time.
        static constexpr auto& CurProcPriority   = State.CurProcPriority;
        static constexpr auto& ISR_NestCount     = State.ISR_NestCount;
    #if scmRTOS_CONTEXT_SWITCH_SCHEME == 1
        static constexpr auto& SchedProcPriority = State.SchedProcPriority;
    #endif
        static constexpr auto& ReadyProcessMap   = State.ReadyProcessMap;
    #if scmRTOS_SYSTEM_TICKS_ENABLE == 1
        static constexpr auto& SysTickCount      = State.SysTickCount;
    #endif
        static constexpr auto& ProcessTable      = State.ProcessTable;

    //-----------------------------------------------------------
    //
    //      Functions (all static)
    //
    public:
    // Start multitasking. The initial ready map (tasks declared with
    // start_state = pssSuspended are left out) and therefore the first process
    // to run are compile-time constants. Called once from OS::run().
    template<TProcessMap Ready>
    NORETURN INLINE static void boot()
    {
        constexpr uint_fast8_t first = (scmRTOS_PRIORITY_ORDER == 0) ? detail::lowest_bit(Ready)
                                                                     : detail::highest_bit(Ready);
        ReadyProcessMap = Ready;
        CurProcPriority = first;
        os_start(ProcessTable[first].StackPointer);
    }

    private:
        static        void sched();
        INLINE static void scheduler() { if(ISR_NestCount) return; else  sched(); }
        INLINE static void sched_isr();

    #if scmRTOS_CONTEXT_SWITCH_SCHEME == 1
        INLINE static bool is_context_switch_done();
        INLINE static void raise_context_switch() { OS::raise_context_switch(); }
    #endif

        INLINE static void set_process_ready  (const uint_fast8_t pr) { TProcessMap PrioTag = get_prio_tag(pr); set_prio_tag( ReadyProcessMap, PrioTag); }
        INLINE static void set_process_unready(const uint_fast8_t pr) { TProcessMap PrioTag = get_prio_tag(pr); clr_prio_tag( ReadyProcessMap, PrioTag); }

    public:
        INLINE static void system_timer();
    #if scmRTOS_CONTEXT_SWITCH_SCHEME == 1
        INLINE static stack_item_t* context_switch_hook(stack_item_t* sp);
    #endif
    };  // End of TKernel class definition

    // Refer to the kernel by scope: `Kernel::sched()`, `Kernel::ReadyProcessMap`…
    using Kernel = TKernel;

#if scmRTOS_DEBUG_ENABLE == 1
    constexpr size_t TBaseProcess::name_offset() { return offsetof(TBaseProcess, Name); }
#endif

    INLINE void      TBaseProcess::set_unready()    { Kernel::set_process_unready(priority()); }
    INLINE TPriority TBaseProcess::priority() const { return static_cast<TPriority>(this - Kernel::ProcessTable); }

    //--------------------------------------------------------------------------
    //
    //   Task
    //
    //   A process expressed as a type (Zhele-style).
    //
    //      DESCRIPTION:
    //
    //   Owns its stack as static storage; the user supplies a
    //   `static OS_PROCESS void exec()` entry point in the derived type and lists
    //   the type in OS::AppTasks (scmRTOS_TASKS.h). The priority is the list
    //   position, known at compile time, so every control operation on the task
    //   addresses a fixed control block and a fixed map bit.
    //
    //      Usage:
    //          struct Blinker : OS::Task<Blinker, 256> {
    //              static OS_PROCESS void exec();
    //          };
    //
    template<class Derived, size_t stk_size, size_t rstk_size = 0>
    struct Task
    {
        static constexpr uint_fast8_t index = detail::index_of<Derived, AppTasks>::value;
        static_assert(index < AppTasks::size || detail::is_same<Derived, idle_process>::value,
                      "task is not listed in OS::AppTasks (scmRTOS_TASKS.h)");

        static constexpr TPriority prio        = detail::priority_of(index);
        static constexpr size_t    stack_words = stk_size / sizeof(stack_item_t);
        static_assert(stack_words >= 1, "task stack must hold at least one machine word");
        static_assert(stk_size >= scmRTOS_MIN_STACK_SIZE,
                      "task stack is smaller than the port's initial context frame");

        inline static stack_item_t stack[stack_words];

        // Overridable in the task type: `static constexpr OS::TProcessStartState
        // start_state = OS::pssSuspended;` keeps it out of the initial ready map.
        static constexpr TProcessStartState start_state = pssRunning;

        INLINE static TBaseProcess& tcb() { return Kernel::ProcessTable[prio]; }

    #if SEPARATE_RETURN_STACK == 0
        static_assert(rstk_size == 0, "this port has no separate return stack");

        // Builds the initial stack frame; called by OS::run().
        INLINE static void init()
        {
            tcb().init( &stack[stack_words], reinterpret_cast<void (*)()>(&Derived::exec)
                      #if scmRTOS_DEBUG_ENABLE == 1
                      , stack, 0
                      #endif
                      );
        }
    #else
        static constexpr size_t rstack_words = rstk_size / sizeof(stack_item_t);
        static_assert(rstack_words >= 1, "this port needs a non-zero return stack size");

        inline static stack_item_t rstack[rstack_words];

        INLINE static void init()
        {
            tcb().init( &stack[stack_words], &rstack[rstack_words]
                      , reinterpret_cast<void (*)()>(&Derived::exec)
                      #if scmRTOS_DEBUG_ENABLE == 1
                      , stack, rstack, 0
                      #endif
                      );
        }
    #endif

        static TBaseProcess* control_block() { return &tcb(); }

    #if scmRTOS_PROCESS_RESTART_ENABLE == 1
        // Stop the task and rebuild its initial stack frame; start() runs it
        // again from the top of exec().
        static void terminate()
        {
            TCritSect cs;

            TBaseProcess::reset_controls(prio);
            init();
        }
    #endif

        // Control operations with the priority folded in at compile time.
        INLINE static void wake_up()       { TBaseProcess::wake_up(prio); }
        INLINE static void force_wake_up() { TBaseProcess::force_wake_up(prio); }
        INLINE static void start()         { TBaseProcess::force_wake_up(prio); }
        INLINE static bool is_sleeping()   { return TBaseProcess::is_sleeping(prio); }
        INLINE static bool is_suspended()  { return TBaseProcess::is_suspended(prio); }
        static constexpr TPriority priority() { return prio; }
    };

    //--------------------------------------------------------------------------
    //   Built-in idle process (always the lowest-urgency slot).
    //
#if SEPARATE_RETURN_STACK == 0
    struct idle_process : Task<idle_process, scmRTOS_IDLE_PROCESS_STACK_SIZE>
#else
    struct idle_process : Task< idle_process
                              , scmRTOS_IDLE_PROCESS_DATA_STACK_SIZE
                              , scmRTOS_IDLE_PROCESS_RETURN_STACK_SIZE>
#endif
    {
        static OS_PROCESS void exec();
    };
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    //
    //   TKernelAgent
    //
    //   Grants access to some RTOS kernel internals for services implementation
    //
    //      DESCRIPTION:
    //
    //
    class TKernelAgent
    {
        INLINE static TBaseProcess * cur_proc()                        { return &Kernel::ProcessTable[cur_proc_priority()]; }

    protected:
        constexpr TKernelAgent() { }
        INLINE static uint_fast8_t const   & cur_proc_priority()       { return Kernel::CurProcPriority;  }
        INLINE static volatile TProcessMap & ready_process_map()       { return Kernel::ReadyProcessMap;  }
        INLINE static volatile timeout_t   & cur_proc_timeout()        { return cur_proc()->Timeout;     }
        INLINE static void reschedule()                                { Kernel::scheduler();             }

        INLINE static void set_process_ready   (const uint_fast8_t pr) { Kernel::set_process_ready(pr);   }
        INLINE static void set_process_unready (const uint_fast8_t pr) { Kernel::set_process_unready(pr); }

    #if scmRTOS_DEBUG_ENABLE == 1
        INLINE static TService * volatile & cur_proc_waiting_for()     { return cur_proc()->WaitingFor;  }
    #endif

    #if scmRTOS_PROCESS_RESTART_ENABLE == 1
        INLINE static volatile TProcessMap * & cur_proc_waiting_map()  { return cur_proc()->WaitingProcessMap; }
    #endif
    };

    //--------------------------------------------------------------------------
    //
    //       Miscellaneous
    //
    //
    INLINE bool os_running();
    INLINE void lock_system_timer()    { TCritSect cs; LOCK_SYSTEM_TIMER();   }
    INLINE void unlock_system_timer()  { TCritSect cs; UNLOCK_SYSTEM_TIMER(); }
    INLINE void sleep(timeout_t t = 0) { TBaseProcess::sleep(t); }
    INLINE const TBaseProcess * get_proc(uint_fast8_t Prio) { return &Kernel::ProcessTable[Prio]; }

    //--------------------------------------------------------------------------
    //
    //   run()
    //
    //   Builds every task's initial stack frame by unfolding OS::AppTasks and
    //   starts multitasking. Everything else (count, priorities, control
    //   blocks, ready map) is already fixed at compile time.
    //
    //   A template only to defer instantiation to the caller's TU, where the
    //   task types are complete.
    //
    namespace detail
    {
        template<class... Ts>
        INLINE void init_tasks(TaskList<Ts...>) { (Ts::init(), ...); }

        // Initial ready map: idle plus every task not declared suspended.
        template<class... Ts>
        constexpr TProcessMap initial_ready_map(TaskList<Ts...>)
        {
            return static_cast<TProcessMap>(
                ((TProcessMap(1) << idle_process::prio)
                 | ... | (Ts::start_state == pssRunning ? TProcessMap(1) << Ts::prio : 0)));
        }
    }

    template<class Tasks = AppTasks>
    NORETURN INLINE void run()
    {
        static_assert(detail::all_unique(Tasks{}), "a task is listed twice in OS::AppTasks");

        detail::init_tasks(Tasks{});
        idle_process::init();
        Kernel::boot<detail::initial_ready_map(Tasks{})>();
    }

    //--------------------------------------------------------------------------

#if scmRTOS_SYSTEM_TICKS_ENABLE == 1
#if scmRTOS_SYSTEM_TICKS_ATOMIC == 1
    INLINE tick_count_t get_tick_count() { return Kernel::SysTickCount; }
#else
    INLINE tick_count_t get_tick_count() { TCritSect cs; return Kernel::SysTickCount; }
#endif
#endif // scmRTOS_SYSTEM_TICKS_ENABLE

#if scmRTOS_TARGET_IDLE_HOOK_ENABLE == 1
    void idle_process_target_hook();
#endif // scmRTOS_TARGET_IDLE_HOOK_ENABLE

#if scmRTOS_SYSTIMER_HOOK_ENABLE == 1
    INLINE_SYS_TIMER_HOOK void system_timer_user_hook();
#endif // scmRTOS_SYSTIMER_HOOK_ENABLE

#if scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE == 1
    INLINE_CONTEXT_SWITCH_HOOK void context_switch_user_hook();
#endif // scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE

#if scmRTOS_IDLE_HOOK_ENABLE == 1
    void idle_process_user_hook();
#endif // scmRTOS_IDLE_HOOK_ENABLE

}   // namespace OS
//------------------------------------------------------------------------------

#include <os_services.h>
#include "scmRTOS_extensions.h"

//------------------------------------------------------------------------------
//
//    System Timer Implementation
//
//    Performs process's timeouts checking and
//    moving processes to ready-to-run state
//
void OS::TKernel::system_timer()
{
    SYS_TIMER_CRIT_SECT();
#if scmRTOS_SYSTEM_TICKS_ENABLE == 1
    SysTickCount = SysTickCount + 1;
#endif

#if scmRTOS_PRIORITY_ORDER == 0
    const uint_fast8_t BaseIndex = 0;
#else
    const uint_fast8_t BaseIndex = 1;
#endif

    for(uint_fast8_t i = BaseIndex; i < (PROCESS_COUNT - 1 + BaseIndex); i++)
    {
        TBaseProcess& p = ProcessTable[i];

        timeout_t t = p.Timeout;
        if(t > 0)
        {
            t = t - 1;
            p.Timeout = t;
            if(t == 0)
            {
                set_process_ready(i);
            }
        }
    }
}
//------------------------------------------------------------------------------
//
//     ISR optimized scheduler
//
//     !!! IMPORTANT: This function must be called from ISR services only !!!
//
//
#if scmRTOS_CONTEXT_SWITCH_SCHEME == 0
void OS::TKernel::sched_isr()
{
    uint_fast8_t NextPrty = highest_priority(ReadyProcessMap);
    if(NextPrty != CurProcPriority)
    {
    #if scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE == 1
        context_switch_user_hook();
    #endif

        stack_item_t*  Next_SP = ProcessTable[NextPrty].StackPointer;
        stack_item_t** Curr_SP_addr = &(ProcessTable[CurProcPriority].StackPointer);
        CurProcPriority = NextPrty;
        os_context_switcher(Curr_SP_addr, Next_SP);
    }
}
#else
void OS::TKernel::sched_isr()
{
    uint_fast8_t NextPrty = highest_priority(ReadyProcessMap);
    SchedProcPriority = NextPrty;
    if(NextPrty != CurProcPriority)
        raise_context_switch();
}
//------------------------------------------------------------------------------
#ifndef CONTEXT_SWITCH_HOOK_CRIT_SECT
#define CONTEXT_SWITCH_HOOK_CRIT_SECT()
#endif

stack_item_t* OS::TKernel::context_switch_hook(stack_item_t* sp)
{
    CONTEXT_SWITCH_HOOK_CRIT_SECT();

    ProcessTable[CurProcPriority].StackPointer = sp;
    sp = ProcessTable[SchedProcPriority].StackPointer;

#if scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE == 1
    context_switch_user_hook();
#endif

    CurProcPriority = SchedProcPriority;
    return sp;
}
//------------------------------------------------------------------------------
#endif // scmRTOS_CONTEXT_SWITCH_SCHEME

//-----------------------------------------------------------------------------
bool OS::TBaseProcess::is_sleeping(TPriority pr)
{
    TCritSect cs;
    return Kernel::ProcessTable[pr].Timeout != 0;
}
//-----------------------------------------------------------------------------
bool OS::TBaseProcess::is_suspended(TPriority pr)
{
    TCritSect cs;
    return (Kernel::ReadyProcessMap & get_prio_tag(pr)) == 0;
}
//-----------------------------------------------------------------------------
INLINE bool OS::os_running()
{
    return Kernel::ReadyProcessMap != 0;     // idle is ready from boot() on
}
//-----------------------------------------------------------------------------

#endif // OS_KERNEL_H
