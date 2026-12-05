#include "lib/types.h"
#include "lib/asm_utils.h"
#include "system/interrupts.h"
#include <stddef.h>

#define MASTER_COMMAND 0x20
#define MASTER_DATA 0x21
#define MASTER_VECTOR_BASE 0x20

#define SLAVE_COMMAND 0xA0
#define SLAVE_DATA 0xA1
#define SLAVE_VECTOR_BASE 0x28

void do_eoi();
void sleep();

extern void (*handlers[256])(context*);

void init_pic8259(bool aeoi) {

    u8 ICW1 = 0b00010001;
    // d0 = 1,  // вторичные флаги
    // d1 = 0,  // каскад
    // d3 = 0,  // Level/Edge triggered (edge)
    // d4 = 1.  // начинаем настройку Inyel 8259

    u8 ICW2_MASTER = MASTER_VECTOR_BASE;
    u8 ICW2_SLAVE  = SLAVE_VECTOR_BASE;

    u8 ICW3_MASTER = 0b00000100;
    u8 ICW3_SLAVE  = 0b00000010;

    u8 ICW4 = 0b00000001;
    // d0 = 1,  // Fully Nested Mode
    // d1 = 0,  // AEOI (non)
    // d2 = 0,  // Fully Nested Mode
    // d3 = 0,  // Fully Nested Mode
    // d4 = 1.  // Fully Nested Mode
    if (aeoi) ICW4 |= 1 << 1;

    do_out(MASTER_COMMAND,  ICW1);
    do_out(SLAVE_COMMAND,   ICW1);
    sleep();

    do_out(MASTER_DATA,     ICW2_MASTER);
    do_out(SLAVE_DATA,      ICW2_SLAVE);
    sleep();

    do_out(MASTER_DATA,     ICW3_MASTER);
    do_out(SLAVE_DATA,      ICW3_SLAVE);
    sleep();

    do_out(MASTER_DATA,     ICW4);
    do_out(SLAVE_DATA,      ICW4);
    sleep();

    do_out(SLAVE_DATA,  0xFF);
    do_out(MASTER_DATA, 0xFF);
}

void pic8259_enable_device(u8 irq, void (*handler)(context*)) {
    u16 port = irq < 8? MASTER_DATA : SLAVE_DATA ;
    u16 base = irq < 8? MASTER_VECTOR_BASE : SLAVE_VECTOR_BASE ;
    u8 bit   = irq < 8? irq : irq - 8 ;

    handlers[base + bit] = handler;

    u8 mask = do_in(port);
    mask &= ~ (1 << bit);
    do_out(port, mask);
}

void pic8259_disable_device(u8 irq) {
    u16 port = irq < 8? MASTER_DATA : SLAVE_DATA ;
    u16 base = irq < 8? MASTER_VECTOR_BASE : SLAVE_VECTOR_BASE ;
    u8 bit   = irq < 8? irq : irq - 8 ;

    handlers[base + bit] = NULL;

    u8 mask = do_in(port);
    mask |= 1 << bit;
    do_out(port, mask);
}