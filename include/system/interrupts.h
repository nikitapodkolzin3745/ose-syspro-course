#include <stdbool.h>
#include "lib/types.h"

typedef struct context context;

void init_interrupts(char);
void init_pic8259(bool);
void pic8259_enable_device(u8, void (*)(context*));
void pic8259_disable_device(u8);

#define GATE_TYPE_TRAP      1
#define GATE_TYPE_INTERRUPT 0

#define TIMER    0
#define KEYBOARD 1
#define SPURIOUS 7
