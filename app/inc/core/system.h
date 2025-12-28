#ifndef SYSTEM_H
#define SYSTEM_H

#include "common_defines.h"


#define     CPU_FREQUENCY        (80000000)
#define     SYSTICK_FREQUENCY    (1000)

void        system_setup(void);
uint64_t    system_get_ticks(void);

#endif
