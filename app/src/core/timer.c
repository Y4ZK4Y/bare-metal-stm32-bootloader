#include "core/timer.h"
#include <libopencm3/stm32/timer.h>
#include <libopencm3/stm32/rcc.h>

// 80_000_000 freq that's coming to this periph - too high rn
// freq = system_freq / (prescaler + arr) - ? 
#define PRESCALER (80)
#define ARR_VALUE (1000)


void timer_setup(void) {
    // first thing alwayy enable the clock to the periph
    rcc_periph_clock_enable(RCC_TIM2); // why timer2? what pin can do which function - check data sheet

    // high level timer configuration
    timer_set_mode(TIM2, TIM_CR1_CKD_CK_INT, TIM_CR1_CMS_EDGE, TIM_CR1_DIR_UP ); // clock divider - alignment - direction(up or down)

    // setup pwm mode
    timer_set_oc_mode(TIM2, TIM_OC1, TIM_OCM_PWM1); // set pwm itself - by setting up output compare

    // enable the counter
    timer_enable_counter(TIM2);

    // setup output compare
    timer_enable_oc_output(TIM2, TIM_OC1); // we have ccr (defines pwm duty cycle) - output compare has multiple channels

    // set this up for freq - general clock divider
    timer_set_prescaler(TIM2, PRESCALER - 1); // prescaler?? - why -1?

    // set the period - auto reload register - resolution
    timer_set_period(TIM2, ARR_VALUE - 1);
}

void timer_pwm_set_duty_cycle(float duty_cylcle) {
    // duty cycle = (ccr / arr) * 100
    // ccr = arr * (dutycycle / 100) 

    const float raw_value = (float) ARR_VALUE * (duty_cylcle / 100.0f);
    timer_set_oc_value(TIM2, TIM_OC1, (uint32_t)raw_value);
}
