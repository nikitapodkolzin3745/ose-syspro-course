#pragma once

#include "system/x86.h"

void enable_paging(PE* pde);
void disable_paging(void);

void init_pde(void);
void init_vstack(void);
void exit_handler(context* ctx);
