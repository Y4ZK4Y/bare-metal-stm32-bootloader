#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#include "core/system.h"
#include "core/timer.h"

#define LED4_PORT            (GPIOB)
#define LED4_PIN             (GPIO13)

#define CPU_FREQUENCY        (80000000)
#define SYSTICK_FREQUENCY    (1000)


static void gpio_setup(void) {
    rcc_periph_clock_enable(RCC_GPIOB);
    gpio_mode_setup(LED4_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, LED4_PIN);
    gpio_set_af(LED4_PORT, GPIO_AF1, LED4_PIN);
}

int main(void) {
    system_setup();
    gpio_setup();
    timer_setup();

    uint64_t start_time = system_get_ticks();
    float duty_cycle = 0.0f;

    timer_pwm_set_duty_cycle(duty_cycle);

    while (1) {
        if (system_get_ticks() - start_time >= 10) {
            //gpio_toggle(LED4_PORT, LED4_PIN);
            duty_cycle += 1.0f;
            if (duty_cycle > 100.0f) {
                duty_cycle = 0.0f;
            }
            timer_pwm_set_duty_cycle(duty_cycle);
            start_time = system_get_ticks();
        }
    }
    return 0;
}
