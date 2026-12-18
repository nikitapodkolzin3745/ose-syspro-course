#include "system/paging.h"
#include "system/x86.h"
#include "system/page_allocator.h"
#include "system/userspace.h"
#include "main.h"


PE* pde;

void init_pde(void) {
    pde = calloc_page();

    PE* kernel_pte = calloc_page();
    (*pde)[0].P  = 1;
    (*pde)[0].RW = 1;
    (*pde)[0].US = 1;
    (*pde)[0].PS = 0;
    (*pde)[0].frame_address = (u32) kernel_pte >> 12;

    for (int i = 0; i < 1024; ++i) {
        (*kernel_pte)[i].P  = 1;
        (*kernel_pte)[i].RW = 1;
        (*kernel_pte)[i].US = 7 <= i && i < 128;
        (*kernel_pte)[i].frame_address = i;
    }
}

void init_vstack(void) {
    PE* stack_pte = calloc_page();
    (*pde)[1].P  = 1;
    (*pde)[1].RW = 1;
    (*pde)[1].US = 1;
    (*pde)[1].frame_address = (u32) stack_pte >> 12;

    for (int i = 0; i < 1024; ++i) {
        (*stack_pte)[i].P  = 1;
        (*stack_pte)[i].RW = 1;
        (*stack_pte)[i].US = 1;
        (*stack_pte)[i].frame_address = (u32) alloc_page() >> 12;
    }

    enable_paging(pde);
}

void exit_handler(context* ctx) {
    disable_paging();
    PE* pte = (PE*) ((u32)(*pde)[1].frame_address << 12);
    for (u32 j = 0; j < 1024; ++j)
        if((*pte)[j].P) {
            free_page((void*) ((u32) (*pte)[j].frame_address << 12));
            (*pte)[j] = (page_record){0};
        }
    free_page(pte);
    (*pde)[1] = (page_record){0};

    jump_to_userspace(main);
}