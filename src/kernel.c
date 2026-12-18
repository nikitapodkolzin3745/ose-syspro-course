#include "lib/vga.h"
#include "lib/types.h"
#include "system/interrupts.h"
#include "lib/asm_utils.h"
#include "system/pic.h"
#include "system/pit.h"
#include "system/ps2.h"
#include "lib/kernel_panic.h"
#include "lib/allocator.h"
#include "system/userspace.h"
#include "system/x86.h"

#include <stddef.h>
#include <stdbool.h>

u32 global = 0;

void main(void) {
    while (1)
        int0x42(global++);
}

void timer_handler(context* ctx) {
    global = 0;
}

void int_handler0x42(context* ctx) {
    printf("%d\n", ctx->eax);
}

void kernel(void) {
    init_printer();
    vga_set_default_color(COLOR_GREEEN);
    init_interrupts(GATE_TYPE_INTERRUPT);
    init_pic8259(true);
    init_pit(100);
    init_ps2_keyboard();

    register_int(0x42, 3, int_handler0x42);

    pic8259_enable_device(TIMER, timer_handler);

    u32 size = 4*1024;
    void* user_stack = malloc_immortal(size, 16);
    jump_to_userspace(user_stack + size - 4, main);


    do_sti();

    infloop();
}
