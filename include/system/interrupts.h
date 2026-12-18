#pragma once

#include <stdbool.h>
#include "lib/types.h"
#include "system/x86.h"

extern void (*handlers[256])(context*);
void register_int(u32 vector, u8 dpl, void (*handler)(context*));
void int0x42(u32 value);

void init_interrupts(char);
void init_pic8259(bool);
void pic8259_enable_device(u8, void (*)(context*));
void pic8259_disable_device(u8);

#define GATE_TYPE_TRAP      1
#define GATE_TYPE_INTERRUPT 0

#define TIMER    0
#define KEYBOARD 1
#define SPURIOUS 7
