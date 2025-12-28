#include "common_defines.h"
#include <libopencm3/stm32/memorymap.h>

#define BOOTLOADER_SIZE (0x8000U) // 32kiB - the U is for unsigned num
#define MAIN_APP_START_ADDRESS (FLASH_BASE + BOOTLOADER_SIZE) // is the flash base address

// const because goes into flash - 32kiB long
//const uint8_t data[0x8000] = {0};
// typically it's gon be discarded bc we're nott doing anything with it - check memorymap file
// how to make it not be discarded? the for loop thingie in main

static void jump_to_main(void) {
    typedef void (*void_fn)(void); // syntax for a function pointer
    uint32_t *reset_vector_entry = (uint32_t *)(MAIN_APP_START_ADDRESS + 4U); // firts stack pointer - we ned the second entyr
    uint32_t *reset_vector = (uint32_t *)(*reset_vector_entry); // what we find at the reset_vector_entry address

    // set the program counter (the instruction pointer) to the address we got from above
    // we wanna say the thing you gonna find by dereferencing the reset_vector_entry is aktually a function pointer
    void_fn jump_fn =  (void_fn)reset_vector;
    jump_fn();
}

int main(void) {
    // volatile uint8_t x = 0; // volatile tells compiler not to optimize with this variable
    // for (uint32_t i = 0; i < 0x8000; i++) { 
    //     x += data[i];
    // } // i didnt get an error from compiler

    jump_to_main();
    return 0;
}
