//******************************************************************************
//*  AVR target configuration: which interrupt vector drives the system timer.
//******************************************************************************
#ifndef scmRTOS_TARGET_CFG_H
#define scmRTOS_TARGET_CFG_H

#include <avr/io.h>
#include <avr/interrupt.h>

// scmRTOS uses this as the name of the system-timer ISR (see port os_target.cpp).
#define SYSTEM_TIMER_VECTOR  TIMER1_COMPA_vect

// Lock/unlock the system tick = mask/unmask the Timer1 compare-A interrupt.
#define LOCK_SYSTEM_TIMER()    (TIMSK1 &= ~(1 << OCIE1A))
#define UNLOCK_SYSTEM_TIMER()  (TIMSK1 |=  (1 << OCIE1A))

#endif // scmRTOS_TARGET_CFG_H
