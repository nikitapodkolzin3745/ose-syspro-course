[GLOBAL do_cli]
do_cli:
  cli
  ret

[GLOBAL do_sti]
do_sti:
  sti
  ret

[GLOBAL do_lidt]
do_lidt:
  mov eax, dword [esp+4]
  lidt [eax]
  ret

MASTER_COMMAND  equ 0x20
MASTER_DATA     equ 0x21
SLAVE_COMMAND   equ 0xA0
SLAVE_DATA      equ 0xA1

[GLOBAL do_eoi]
do_eoi:
  mov al, 0x20
  mov dx, MASTER_COMMAND
  out dx, al
  ret

[GLOBAL do_eoi_slave]
do_eoi_slave:
  mov al, 0x20
  mov dx, MASTER_COMMAND
  out dx, al
  mov dx, SLAVE_COMMAND
  out dx, al
  ret

[GLOBAL do_in] ; u16 -> char
do_in:
  mov dx, word [esp+4]
  in al, dx
  ret

[GLOBAL do_out] ; (u16, u8) -> IO ()
do_out:
  mov dx, word [esp+4]
  mov al, byte [esp+8]
  out dx, al
  ret

[GLOBAL sleep] ; () -> ()
sleep:
  mov dx, 0x80
  mov al, 0
  mov ecx, 100000
  .loop:
    out dx, al
    dec ecx
    jnz .loop
  ret

CODE equ 0x08
DATA equ 0x10

; static_flags:
  ;<;?php 
  ;   for ($i = 0; $i < 256; $i++) { 
  ;     if (
  ;       $i == 8                 ||
  ;       (10 <= $i && $i <= 14)  ||
  ;       $i == 17                ||
  ;       $i == 21                ||
  ;       $i == 29                ||
  ;       $i == 30
  ;     )     print "db 1\n";
  ;     else  print "db 0\n";
  ;   }
  ; ?>

[GLOBAL collect_context]
collect_context:
  push dword [esp]
[GLOBAL collect_context_error]
collect_context_error:
  push ds
  push es
  push fs
  push gs
  pusha

  mov ebx, esp
  and esp, -16
  sub esp, 12
  push ebx

  cld
  mov ax, DATA
  mov ds, ax
  mov ss, ax
  mov es, ax
  mov fs, ax
  mov gs, ax

  [EXTERN universal_handler]
  call universal_handler

  pop ebx
  mov esp, ebx
  popa
  pop gs
  pop fs
  pop es
  pop ds
  add esp, 8
  iret

