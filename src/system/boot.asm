[BITS 16]

cli

;STACK SETUP
xor ax, ax
mov ss, ax
mov sp, 0x7C00

;DATA SETUP
; mov ax, 0x7C0
xor ax, ax
mov ds, ax

; mov [boot_drive], dl

loop:
    mov di, 5
  retry:
    mov si, dap
    mov ah, 0x42
    ; mov dl, [boot_drive]

    int 0x13

    jnc succes
    dec di
    jnz retry
    jmp error
  succes:

    inc word [lba_address]
    add word [buffer_offset], 512

    jnc no_overflow
      add word [buffer_segment], 0x1000
    no_overflow:

    cmp word [lba_address], SECTORS
    jbe loop

CODE equ 0x08
DATA equ 0x10

mov ax, 0x2401
int 0x15

cld

lgdt [gdt_descriptor]

mov eax, cr0
or eax, 1
mov cr0, eax

jmp dword CODE:next
[BITS 32]
next:

cli

mov ax, DATA
mov ds, ax
mov ss, ax
mov es, ax 
mov fs, ax 
mov gs, ax

mov eax, tss
mov word [tss_descriptor_base_15_00], ax
shr eax, 16
mov byte [tss_descriptor_base_23_16], al
mov byte [tss_descriptor_base_31_24], ah

mov ax, 0x28
ltr ax

[EXTERN kernel]
call kernel

error:

[GLOBAL infloop]
infloop:
  jmp infloop

align 4
dap:
  db 0x10
  db 0
  dw 1
buffer_offset:
  dw 0
buffer_segment:
  dw 0x7E0
lba_address:
  dq 1

gdt_descriptor:
  dw 0x2F
  dd gdt

align 8
[GLOBAL gdt]
gdt:
; EMPTY SEGMENT
  dq 0
; CODE SEGMENT
  dw 0xFFFF   ; limit
  dw 0x0000   ; base ---------------------------------------
  db 0x00     ; base | P |   DPL   |  S  | E | DC | RW | A |
  db 0x9A     ;      | 1 |  0  | 0 |  1  | 1 | 0  | 1  | 0 |
  db 0xCF     ;      | 1 |  1  | 0 |  0  | 1 | 1  | 1  | 1 |
  db 0x00     ;      | G | B/D | L | AVL |     LIMIT       |
; DATA SEGMET ;      ---------------------------------------
  dw 0xFFFF   ; limit
  dw 0x0000   ; base ---------------------------------------
  db 0x00     ; base | P |   DPL   |  S  | E | DC | RW | A |
  db 0x92     ;      | 1 |  0  | 0 |  1  | 0 | 0  | 1  | 0 |
  db 0xCF     ;      | 1 |  1  | 0 |  0  | 1 | 1  | 1  | 1 |
  db 0x00     ;      | G | B/D | L | AVL |     LIMIT       |
; APP CODE SEGMENT   ---------------------------------------
  dw 0xFFFF   ; limit
  dw 0x0000   ; base ---------------------------------------
  db 0x00     ; base | P |   DPL   |  S  | E | DC | RW | A |
  db 0xFA     ;      | 1 |  1  | 1 |  1  | 1 | 0  | 1  | 0 |
  db 0xCF     ;      | 1 |  1  | 0 |  0  | 1 | 1  | 1  | 1 |
  db 0x00     ;      | G | B/D | L | AVL |     LIMIT       |
; APP DATA SEGMET ;  ---------------------------------------  
  dw 0xFFFF   ; limit
  dw 0x0000   ; base ---------------------------------------
  db 0x00     ; base | P |   DPL   |  S  | E | DC | RW | A |
  db 0xF2     ;      | 1 |  1  | 1 |  1  | 0 | 0  | 1  | 0 |
  db 0xCF     ;      | 1 |  1  | 0 |  0  | 1 | 1  | 1  | 1 |
  db 0x00     ;      | G | B/D | L | AVL |     LIMIT       |
              ;      ---------------------------------------   

tss_descriptor:
  dw 0x0067                ; limit
tss_descriptor_base_15_00:
  dw 0
tss_descriptor_base_23_16:;      ----------------------------------------
  db 0                    ;      | P |   DPL    |  S  |      TYPE       |
  db 0x89                 ;      | 1 |  0  | 0  |  0  | 1 | 0  | 0  | 1 |
  db 0x00                 ;      | 0 |  0  | 0  |  0  | 0 | 0  | 0  | 0 |
                          ;      | G | RESERVED | AVL |     LIMIT       |
tss_descriptor_base_31_24:;      ----------------------------------------
  db 0

tss:
  times 4 db 0 
  dd 0x7C00          ; ESP0
  dw DATA            ; SS0
  dw 0
  times 104-($-tss) db 0

times 510-($-$$) db 0
dw 0xAA55
