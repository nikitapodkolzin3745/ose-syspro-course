#include "lib/vga.h"
#include "lib/types.h"
#include "system/interrupts.h"
#include "lib/asm_utils.h"
#include <stddef.h>
#include <stdbool.h>
#include "system/pic.h"
#include "system/pit.h"

static volatile u32 timer_ticks = 0;

void timer_handler(context* ctx) {
    printf("Timer tick: %d\n", ++timer_ticks);
}

void kernel(void) {
    init_printer();
    vga_set_default_color(COLOR_GREEEN);
    init_interrupts(GATE_TYPE_INTERRUPT);
    init_pic8259(true);
    init_pit(100);
    pic8259_enable_device(TIMER, timer_handler);
    
    do_sti();
    infloop();
}
