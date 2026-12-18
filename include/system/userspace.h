#pragma once

void jump_to_userspace(void* user_stack, void (*user_code)(void));
