#include "main.h"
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
#include "system/page_allocator.h"
#include "system/paging.h"
#include <stddef.h>
#include <stdbool.h>

static volatile u32 timer_ticks;

void main(void) {
    for (int i = 0; i < 100; ++i)
        int0x42(i);

    u32 start = timer_ticks;
    while (timer_ticks - start < 100) {
        // Одна секунда в 100 Гц.
    }
    exit(0);
}

static void timer_handler(context* ctx) {
    ++timer_ticks;
}

static void int_handler0x42(context* ctx) {
    printf("%d ", ctx->eax);
}

void kernel(void) {
    init_printer();
    vga_set_default_color(COLOR_GREEEN);
    init_interrupts(GATE_TYPE_INTERRUPT);
    init_pic8259(true);
    init_pit(100);
    init_ps2_keyboard();
    init_page_allocator();
    init_pde();

    register_int(0x42, 3, int_handler0x42);
    register_int(0x43, 3, exit_handler);

    pic8259_enable_device(TIMER, timer_handler);

    jump_to_userspace(main);

    do_sti();
    infloop();
}
