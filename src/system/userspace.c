#include "system/paging.h"
#include "system/x86.h"
#include "system/userspace.h"
#include "system/interrupts.h"

void set_userspace_context(
    context* ctx, 
    void* user_stack, 
    void (*user_code)(void)
) {
    collect_context(ctx);
    ctx->eflags &=~ (0b11 << 12); // IOPL = 0
    ctx->eflags |=  (1    << 9);  // IF   = 1
    ctx->cs = (3 << 3) | 3;       // app code
    ctx->ss = (4 << 3) | 3;       // app data
    ctx->ds = ctx->es = ctx->fs = ctx->gs = ctx->ss;
    ctx->eip  = (u32) user_code;
    ctx->esp  = (u32) user_stack;
    ctx->esp2 = (u32) user_stack;
}

void jump_to_userspace(void (*user_code)(void)) {
    void* user_stack = (void*)(0x800000 - 4);

    context ctx = {0};
    set_userspace_context(&ctx, user_stack, user_code);

    init_vstack();

    restore_context(&ctx);
}