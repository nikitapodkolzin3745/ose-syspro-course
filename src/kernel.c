#include "lib/vga.h"
#include "lib/types.h"
#include "system/interrupts.h"
#include "lib/asm_utils.h"
#include <stddef.h>
#include <stdbool.h>

static volatile u32 counter;

static void delay(void) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 50000; j++)
            do_out(0x80, 0x80);
        printf("%d ", i);
    }
    printf("\n");
}

// ЭКСПЕРИМЕНТ 1.
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 1\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 2.
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 2\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, NULL);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 3.
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 3\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(KEYBOARD, NULL);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 4.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 4\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 5.
// static void timer_handler(context* ctx) {
//     counter = 0;
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 5\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     for (;;) printf("%d ", counter++);
// }

// ЭКСПЕРИМЕНТ 6.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 6\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     for (;;) printf("%d ", counter++);
// }

// ЭКСПЕРИМЕНТ 7.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 7\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 8.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     do_eoi();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 8\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 9.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     do_eoi();
//     do_sti();
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 9\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 10.
// #define N 50
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     if (counter < N) {
//         do_eoi();
//         do_sti();
//     }
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 10\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 11.
// #define N 50
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     if (counter < N)
//         do_eoi();
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 11\n");
//     init_interrupts(GATE_TYPE_TRAP);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 12.
// #define N 50
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     if (counter < N) 
//         do_sti();
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 12\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 13.
// static void keyboard_handler(context* ctx) {
//     printf("%d ", do_in(0x60));
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 13\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 14.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 14\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 15.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     infloop();
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 15\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 16.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 16\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 17.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
//     do_sti();
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 17\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 18.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     infloop();
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
//     do_eoi();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 18\n");
//     init_interrupts(GATE_TYPE_TRAP);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 19.
// static void timer_handler(context* ctx) {
//     printf("%d ", counter++);
//     do_eoi();
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 19\n");
//     init_interrupts(GATE_TYPE_TRAP);
//     init_pic8259(false);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
// }

// ЭКСПЕРИМЕНТ 20.
// static void timer_handler(context* ctx) {
//     pic8259_disable_device(TIMER);
//     delay();
//     do_sti();
//     delay();
// }
// static void keyboard_handler(context* ctx) {
//     printf("%d ", (unsigned char) do_in(0x60));
//     infloop();
// }
// void kernel(void) {
//     init_printer();
//     vga_set_default_color(COLOR_GREEEN);
//     printf("Experiment 20\n");
//     init_interrupts(GATE_TYPE_INTERRUPT);
//     init_pic8259(true);
//     pic8259_enable_device(TIMER, timer_handler);
//     pic8259_enable_device(KEYBOARD, keyboard_handler);
//     do_sti();
//     infloop();
}