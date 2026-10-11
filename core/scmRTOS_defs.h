//******************************************************************************
//*
//*     FULLNAME:  Single-Chip Microcontroller Real-Time Operating System
//*
//*     NICKNAME:  scmRTOS
//*
//*     PURPOSE:  Macros And Common Definitions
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

#ifndef scmRTOS_DEFS_H
#define scmRTOS_DEFS_H

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
//    Check CONFIG Macro Definitions
//
//

//----------------- scmRTOS_USER_DEFINED_CRITSECT_ENABLE -------------
#ifndef scmRTOS_USER_DEFINED_CRITSECT_ENABLE
#define scmRTOS_USER_DEFINED_CRITSECT_ENABLE  0
#endif

#if (scmRTOS_USER_DEFINED_CRITSECT_ENABLE < 0) || (scmRTOS_USER_DEFINED_CRITSECT_ENABLE > 1)
#error "Error: scmRTOS_USER_DEFINED_CRITSECT_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_SYSTIMER_NEST_INTS_ENABLE --------------------------
#ifndef scmRTOS_SYSTIMER_NEST_INTS_ENABLE
#error "Error: Config macro scmRTOS_SYSTIMER_NEST_INTS_ENABLE must be defined!"
#endif

#if (scmRTOS_SYSTIMER_NEST_INTS_ENABLE < 0) || (scmRTOS_SYSTIMER_NEST_INTS_ENABLE > 1)
#error "Error: scmRTOS_SYSTIMER_NEST_INTS_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_SYSTEM_TICKS_ENABLE --------------------------------
#ifndef scmRTOS_SYSTEM_TICKS_ENABLE
#error "Error: Config macro scmRTOS_SYSTEM_TICKS_ENABLE must be defined!"
#endif

#if (scmRTOS_SYSTEM_TICKS_ENABLE < 0) || (scmRTOS_SYSTEM_TICKS_ENABLE > 1)
#error "Error: scmRTOS_SYSTEM_TICKS_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_SYSTEM_TICKS_ATOMIC --------------------------------
#ifndef scmRTOS_SYSTEM_TICKS_ATOMIC
#define scmRTOS_SYSTEM_TICKS_ATOMIC 0
#endif

#if (scmRTOS_SYSTEM_TICKS_ATOMIC < 0) || (scmRTOS_SYSTEM_TICKS_ATOMIC > 1)
#error "Error: scmRTOS_SYSTEM_TICKS_ATOMIC must have values 0 or 1 only!"
#endif


//----------------- scmRTOS_SYSTIMER_HOOK_ENABLE -------------------------------
#ifndef scmRTOS_SYSTIMER_HOOK_ENABLE
#error "Error: Config macro scmRTOS_SYSTIMER_HOOK_ENABLE must be defined!"
#endif

#if (scmRTOS_SYSTIMER_HOOK_ENABLE < 0) || (scmRTOS_SYSTIMER_HOOK_ENABLE > 1)
#error "Error: scmRTOS_SYSTIMER_HOOK_ENABLE must have values 0 or 1 only!"
#endif

//-------------- scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE -----------------------
#ifndef scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE
#error "Error: Config macro scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE must be defined!"
#endif

#if (scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE < 0) || (scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE > 1)
#error "Error: scmRTOS_CONTEXT_SWITCH_USER_HOOK_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_IDLE_HOOK_ENABLE -----------------------------------
#ifndef scmRTOS_IDLE_HOOK_ENABLE
#error "Error: Config macro scmRTOS_IDLE_HOOK_ENABLE must be defined!"
#endif

#if (scmRTOS_IDLE_HOOK_ENABLE < 0) || (scmRTOS_IDLE_HOOK_ENABLE > 1)
#error "Error: scmRTOS_IDLE_HOOK_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_TARGET_IDLE_HOOK_ENABLE ----------------------------
#ifndef scmRTOS_TARGET_IDLE_HOOK_ENABLE
#define scmRTOS_TARGET_IDLE_HOOK_ENABLE 0
#endif

#if (scmRTOS_TARGET_IDLE_HOOK_ENABLE < 0) || (scmRTOS_TARGET_IDLE_HOOK_ENABLE > 1)
#error "Error: scmRTOS_TARGET_IDLE_HOOK_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_CONTEXT_SWITCH_SCHEME ------------------------------
#ifndef scmRTOS_CONTEXT_SWITCH_SCHEME
#error "Error: Config macro scmRTOS_CONTEXT_SWITCH_SCHEME must be defined!"
#endif

#if (scmRTOS_CONTEXT_SWITCH_SCHEME < 0) || (scmRTOS_CONTEXT_SWITCH_SCHEME > 1)
#error "Error: scmRTOS_CONTEXT_SWITCH_SCHEME must have values 0 or 1 only!"
#endif


//----------------- scmRTOS_PRIORITY_ORDER -------------------------------------
#ifndef scmRTOS_PRIORITY_ORDER
#error "Error: Config macro scmRTOS_PRIORITY_ORDER must be defined!"
#endif

#if (scmRTOS_PRIORITY_ORDER < 0) || (scmRTOS_PRIORITY_ORDER > 1)
#error "Error: scmRTOS_PRIORITY_ORDER must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_DEBUG ----------------------------------------------
#ifndef scmRTOS_DEBUG_ENABLE
#define scmRTOS_DEBUG_ENABLE  0
#endif

#if (scmRTOS_DEBUG_ENABLE < 0) || (scmRTOS_DEBUG_ENABLE > 1)
#error "Error: scmRTOS_DEBUG must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_PROCESS_RESTART_ENABLE -----------------------------
#ifndef scmRTOS_PROCESS_RESTART_ENABLE
#define scmRTOS_PROCESS_RESTART_ENABLE  0
#endif

#if (scmRTOS_PROCESS_RESTART_ENABLE < 0) || (scmRTOS_PROCESS_RESTART_ENABLE > 1)
#error "Error: scmRTOS_PROCESS_RESTART_ENABLE must have values 0 or 1 only!"
#endif

//----------------- scmRTOS_SUSPENDED_PROCESS_ENABLE ---------------------------
//  Obsolete: the start state is a compile-time property of each task
//  (`static constexpr OS::TProcessStartState start_state = OS::pssSuspended;`
//  in the task type), folded into the initial ready map at no cost.
#if defined(scmRTOS_SUSPENDED_PROCESS_ENABLE) && (scmRTOS_SUSPENDED_PROCESS_ENABLE != 0)
#error "scmRTOS_SUSPENDED_PROCESS_ENABLE is obsolete: declare `start_state = OS::pssSuspended` in the task type."
#endif

//----------------- scmRTOS_MIN_STACK_SIZE -------------------------------------
//  Port-defined lower bound for a process stack, in bytes (initial context
//  frame); checked against every task at compile time. 0 = no check.
#ifndef scmRTOS_MIN_STACK_SIZE
#define scmRTOS_MIN_STACK_SIZE 0
#endif

//----------------- User Hooks inlining ----------------------------------------
#ifndef INLINE_SYS_TIMER_HOOK
#define INLINE_SYS_TIMER_HOOK
#endif

#ifndef INLINE_CONTEXT_SWITCH_HOOK
#define INLINE_CONTEXT_SWITCH_HOOK
#endif

//----------------- NORETURN Macro ---------------------------------------------
#ifndef NORETURN
#define NORETURN
#endif

//------------------------------------------------------------------------------
//
///    Compile-time task set
//
//    The whole task set is fixed at compile time: the project lists its tasks in
//    scmRTOS_TASKS.h as `OS::AppTasks = OS::TaskList<A, B, C>` (forward
//    declarations are enough). Priority == position in the list (first ==
//    highest), the idle process is implicitly appended as the lowest. From this
//    list the kernel derives the process count, the process map width, the
//    control block array and every priority as constants.
//
namespace OS
{
    template<class... Tasks>
    struct TaskList
    {
        static constexpr uint_fast8_t size = sizeof...(Tasks);
    };

    struct idle_process;

    namespace detail
    {
        template<class A, class B> struct is_same       { static constexpr bool value = false; };
        template<class A>          struct is_same<A, A> { static constexpr bool value = true;  };

        template<bool C, class A, class B> struct conditional              { typedef A type; };
        template<class A, class B>         struct conditional<false, A, B> { typedef B type; };

        // Position of T in the list, or the list size when T is absent.
        template<class T, class L> struct index_of;
        template<class T>
        struct index_of<T, TaskList<> >              { static constexpr uint_fast8_t value = 0; };
        template<class T, class... Ts>
        struct index_of<T, TaskList<T, Ts...> >      { static constexpr uint_fast8_t value = 0; };
        template<class T, class U, class... Ts>
        struct index_of<T, TaskList<U, Ts...> >      { static constexpr uint_fast8_t value = 1 + index_of<T, TaskList<Ts...> >::value; };

        template<class T, class... Ts>
        constexpr uint_fast8_t count_of() { return (0 + ... + (is_same<T, Ts>::value ? 1 : 0)); }

        template<class... Ts>
        constexpr bool all_unique(TaskList<Ts...>) { return ((count_of<Ts, Ts...>() == 1) && ...); }

        // Index of the lowest / highest set bit (map != 0).
        constexpr uint_fast8_t lowest_bit(unsigned long long m)  { uint_fast8_t i = 0;  while(!(m & 1)) { m >>= 1; ++i; } return i; }
        constexpr uint_fast8_t highest_bit(unsigned long long m) { uint_fast8_t i = 0;  while(m >>= 1) ++i; return i; }
    }
}

#include "scmRTOS_TASKS.h"

namespace OS
{
    const uint_fast8_t MAX_PROCESS_COUNT = 32;

    // User tasks + idle.
    const uint_fast8_t PROCESS_COUNT = AppTasks::size + 1;

    static_assert(AppTasks::size >= 1, "OS::AppTasks must list at least one task");
    static_assert(PROCESS_COUNT <= MAX_PROCESS_COUNT, "too many tasks: at most 31 + idle");

    // Narrowest bitmap that holds every process, as classic scmRTOS did.
    typedef detail::conditional< (PROCESS_COUNT <= 8),  uint_fast8_t,
            typename detail::conditional< (PROCESS_COUNT <= 16), uint_fast16_t,
                                          uint_fast32_t >::type >::type TProcessMap;

    typedef uint_fast8_t TPriority;   // priority == control block index == map bit

    namespace detail
    {
        // List position (idle == AppTasks::size) -> priority, honouring the
        // port's priority order.
        constexpr TPriority priority_of(uint_fast8_t idx)
        {
            return (scmRTOS_PRIORITY_ORDER == 0)
                       ? static_cast<TPriority>(idx)                         // first == 0 (highest)
                       : static_cast<TPriority>(PROCESS_COUNT - 1 - idx);    // idle == 0 (lowest)
        }

        // Direct process map -> priority table for ports without a fast bit
        // scan (order 0): v[map] = index of the lowest set bit.
        template<unsigned Bits>
        struct prio_lut_t { uint8_t v[1u << Bits]; };

        template<unsigned Bits>
        consteval prio_lut_t<Bits> make_prio_lut()
        {
            prio_lut_t<Bits> t{};
            for (unsigned m = 0; m < (1u << Bits); ++m)
            {
                uint8_t p = 0xFF;                   // m == 0 never happens: idle is always ready
                for (unsigned b = 0; b < Bits; ++b)
                    if (m & (1u << b)) { p = static_cast<uint8_t>(b); break; }
                t.v[m] = p;
            }
            return t;
        }
    }
}

//-----------------------------------------------------------------------------
//
//   Initial process state.
//
namespace OS
{
    enum TProcessStartState
    {
        pssRunning,
        pssSuspended
    };
}
//-----------------------------------------------------------------------------

#endif // scmRTOS_DEFS_H
