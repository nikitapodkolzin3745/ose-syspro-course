#include "system/page_allocator.h"
#include "lib/types.h"
#include <stddef.h>
#include "lib/allocator.h"
#include "lib/kernel_panic.h"
#include "lib/string.h"

#define PAGE_SIZE (1 << 12)
#define PAGE_BASE 0x400000
#define PAGE_NUM ((RAM_SIZE - PAGE_BASE) / PAGE_SIZE)

typedef struct node {
    void* page_address;
    struct node* prev_node;
} node;

node* current;

node* nodes_table;

void init_page_allocator() {
    node *prev_node = NULL;

    nodes_table = malloc_immortal(PAGE_NUM * sizeof(node), 1);

    for (u32 i = 0; i < PAGE_NUM; ++i) {
        current = &nodes_table[i];
        current->page_address = (void*) (PAGE_BASE + i * PAGE_SIZE);
        current->prev_node = prev_node;
        prev_node = current;
    }
}

void* alloc_page() {
    if (current == NULL)
        kernel_panic("Page allocator: out of physical memory");
    void* page_address = current->page_address;
    current = current-> prev_node;
    return page_address;
}

void* calloc_page() {
    return memzero(alloc_page(), PAGE_SIZE);
}

void free_page(void* page_address) {
    node* new_current = &nodes_table[((u32) page_address - PAGE_BASE) / PAGE_SIZE];
    new_current->prev_node = current;
    current = new_current;
}