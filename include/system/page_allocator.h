#pragma once

void init_page_allocator(void);
void* alloc_page(void);
void* calloc_page(void);
void free_page(void* page_address);
