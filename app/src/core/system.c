#include "core/system.h"

#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>
#include <libopencm3/stm32/rcc.h>

static volatile uint64_t ticks = 0;

void sys_tick_handler(void) {
    ticks++;
}
 
static void rcc_setup(void) {
   rcc_clock_setup_pll(&rcc_hsi16_configs[RCC_CLOCK_VRANGE1_80MHZ]);
   rcc_periph_clock_enable(RCC_GPIOA); 
   rcc_periph_clock_enable(RCC_USART2);

}

static void systick_setup(void) {
    systick_set_frequency(SYSTICK_FREQUENCY, CPU_FREQUENCY);
    systick_counter_enable();
    systick_interrupt_enable();  
}

uint64_t system_get_ticks(void) {
    return ticks;
}

void system_setup(void) {
    rcc_setup();
    systick_setup();
}

