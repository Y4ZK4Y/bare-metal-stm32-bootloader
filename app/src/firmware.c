#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>


#define LED4_PORT            (GPIOB)
#define LED4_PIN             (GPIO13)

#define CPU_FREQUENCY        (80000000)
#define SYSTICK_FREQUENCY    (1000)

volatile uint64_t ticks = 0;
void sys_tick_handler(void) {
    ticks++;
}

static uint64_t get_ticks(void) {
    return ticks;
}

// set cpu clock and frequency and the hardware that does this job 
static void clock_setup(void) {
    //rcc_clock_Setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]);
   rcc_clock_setup_pll(&rcc_hsi16_configs[RCC_CLOCK_VRANGE1_80MHZ]);
   //rcc_osc_on(RCC_HSI16); // ? not sure
} 

// we wanna configure the pin we wanna talk to - the LED pin
// gpio mode setup -- pass the port - mode - pull up pull down - gpio
// each pin can have a pull up/down resistance
static void gpio_setup(void) {
    rcc_periph_clock_enable(RCC_GPIOB);
    gpio_mode_setup(LED4_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED4_PIN); // use bitwise OR to add another pin
}

static void systick_setup(void) {
    systick_set_frequency(SYSTICK_FREQUENCY, CPU_FREQUENCY);
    systick_counter_enable();
    systick_interrupt_enable(); // we need a handler for systick  
}
//// takes in a num of clock cycles
// static void delay_cycles(uint32_t cycles) {
//     for (uint32_t i = 0; i < cycles; i++) { // if we dont put anything inside the cycle th ecompiler might not run it and optimize it entirely
//         __asm__("nop"); // no open instruction - takes on cycle to execute
//     }
// }

int main(void) {

    // before main loop we can run the setup functions
    clock_setup();
    gpio_setup();

    systick_setup();
    uint64_t start_time = get_ticks();
    while (1) {
        // turn LED on and off on a fixed frequency

        if (get_ticks() - start_time >= 1000) {
            gpio_toggle(LED4_PORT, LED4_PIN);
            start_time = get_ticks();
        }
        //gpio_toggle(LED4_PORT, LED4_PIN);
        //delay_cycles(666666666 / 4); // divide by four bc in ourcalling function we have 4 cycles happing(instructions)
        //delay_cycles(1000000);
    }
    // never return
    return 0;
}
