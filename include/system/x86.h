#pragma once

#include "lib/types.h"

typedef struct context {
    u32 edi, esi, ebp, esp, ebx, edx, ecx, eax;
    u32 gs, fs, es, ds;
    u32 vector, error_code;
    u32 eip, cs, eflags;
    u32 esp2, ss; // При прерывании со сменой уровня привилегий
} context;

_Static_assert(sizeof(context) == 76, "context must match static.asm");

void collect_context(context*);
void restore_context(context*);

#pragma pack(push, 1)
typedef struct {
    u16 offset_0_15         : 16;
    u16 segment_selector    : 16;
    u8  reserved            :  5;
    u8  fixed_123           :  3;
    u8  Type                :  3;
    u8  D                   :  1;
    u8  fixed_4             :  1;
    u8  DPL                 :  2;
    u8  P                   :  1;
    u16 offset_16_31        : 16;
} interrupt_descriptor;
#pragma pack(pop)
_Static_assert(sizeof(interrupt_descriptor) == 8, "interrupt_descriptor must be 8 bytes");

#pragma pack(push, 1)
typedef struct {
    u16 limit;
    u32 base;
} pseudo_descriptor;
#pragma pack(pop)
_Static_assert(sizeof(pseudo_descriptor) == 6, "pseudo_descriptor must be 6 bytes");

#pragma pack(push, 1)
typedef struct {
    u16 limit_0_15;
    u16 base_0_15;
    u8  base_16_23;
    u8  accessed    : 1;
    u8  rw          : 1;
    u8  dc          : 1;
    u8  executable  : 1;
    u8  S           : 1;
    u8  DPL         : 2;
    u8  P           : 1;
    u8  limit_16_19 : 4;
    u8  AVL         : 1;
    u8  L           : 1;
    u8  DB          : 1;
    u8  G           : 1;
    u8  base_24_31;
} segment_descriptor;
#pragma pack(pop)
_Static_assert(sizeof(segment_descriptor) == 8, "segment_descriptor must be 8 bytes");

extern volatile segment_descriptor gdt[];


typedef struct page_record {
    u32 P             : 1;
    u32 RW            : 1;
    u32 US            : 1;
    u32 avalible1     : 4;
    u32 PS            : 1;
    u32 avalible2     : 4;
    u32 frame_address : 20;
} page_record;
_Static_assert(sizeof(page_record) == 4, "Invalid page_record size");

typedef page_record PE[1024];