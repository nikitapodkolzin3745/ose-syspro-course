#include "lib/types.h"
#include "lib/asm_utils.h"
#include "system/interrupts.h"

#define PIT_CHANNEL_0 0x40
#define PIT_COMMAND   0x43
#define PIT_FREQUENCY 1193182

void sleep();

void init_pit(u32 frequency) {
    u16 divisor = PIT_FREQUENCY / frequency;

    do_out(PIT_COMMAND, 0b00110110);
    
    // 00 11 011 0
    // 00   -- канал 0
    // 11   -- двубайтовый делитель
    // 011  -- режим 3: "Square Wave Generator"
    // 0    -- обычные двоичные числа
    do_out(PIT_CHANNEL_0, divisor & 0xFF);
    sleep();
    do_out(PIT_CHANNEL_0, (divisor >> 8) & 0xFF);
}