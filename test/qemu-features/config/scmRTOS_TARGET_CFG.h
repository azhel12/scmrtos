//******************************************************************************
//*  Demo target configuration for the Cortex-M GCC port.
//******************************************************************************
#ifndef scmRTOS_TARGET_CFG_H
#define scmRTOS_TARGET_CFG_H

// SysTick source clock and desired tick rate (demo values).
#define SYSTICKFREQ     16000000UL   // core clock feeding SysTick
#define SYSTICKINTRATE  1000         // system ticks per second

#endif // scmRTOS_TARGET_CFG_H
