#include "libc_random.h"

u32 gRandomSeed SECTION(".data.iwram") = 1;

void srand(unsigned int seed)
{
    // Both entry points read the seed address from one Thumb literal pool.
    u32 *seed_slot;
    __asm__("ldr %0, .LRandomConstants" : "=l"(seed_slot));
    *seed_slot = seed;
}

int rand(void)
{
    // The Thumb block load reads the seed address and the two LCG constants.
    register u32 *seed_slot __asm__("r1");
    register u32 multiplier __asm__("r2");
    register u32 increment __asm__("r3");
    u32 state;

    __asm__("adr r0, .LRandomConstants\n\t"
        "ldmia r0!, {%0, %1, %2}"
        : "=l"(seed_slot), "=l"(multiplier), "=l"(increment)
        :
        : "r0");
    state = *seed_slot * multiplier + increment;
    *seed_slot = state;
    // The updated seed retains all 32 bits. rand returns its low 31 bits.
    return (state << 1) >> 1;
}

asm_unified(
    "    .text\n"
    "    .align 2, 0\n"
    ".LRandomConstants: .word gRandomSeed\n"
    "    .word 0x41C64E6D\n"
    "    .word 12345\n"
);
