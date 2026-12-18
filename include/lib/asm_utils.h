#include "lib/types.h"

void infloop();
void do_cli();
void do_sti();
void do_eoi(void);
char do_in(u16);
void do_out(u16, u8);
void sleep();
void exit(int);