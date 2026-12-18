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
collect_context:; context* -> void
  push eax
  mov eax, esp      ; esp == &saved_eax

  mov esp, [eax+8]   ; esp = context*
  lea esp, [esp+76]  ; esp += sizeoff(context*) # стек растет в другую сторону

; заполняем структуру контекстом
  push ss
  push esp           ; пока не корректен
  pushfd
  push cs
  push dword [eax+4] ; context->eip = return address

  push dword 0       ; типа error code       
  push dword 0       ; типа vector

  push ds
  push es
  push fs
  push gs

  pusha

  xchg eax, esp

  lea edx, [esp+8]   ; исходный esp (до вызова collect_context)
  mov [eax+12], edx  ; context->esp  = исходный esp
  mov [eax+68], edx  ; context->esp2 = исходный esp

  mov edx, [esp]     ; исходный eax
  mov [eax+28], edx  ; context->eax = исходный eax

  pop eax
  ret

[GLOBAL restore_context]
restore_context:; context* -> !
  mov esp, [esp+4]
  popa      ; попа игнорирует esp
  pop gs
  pop fs
  pop es
  pop ds
  add esp, 8 ; игнорируем error code и vector
  iret

[GLOBAL int0x42]
int0x42:
  mov eax, [esp+4]
  int 0x42
  ret

[GLOBAL exit]
exit:; int -> !
  mov eax, [esp+4]
  int 0x43


[GLOBAL enable_paging]
enable_paging:; PE* -> void
  mov eax, [esp+4]
  mov cr3, eax ; CR3 = &PDE

  mov eax, cr4
  or eax, <?php echo (1 << 4) . "\n"; ?>
  mov cr4, eax

  mov eax, cr0
  or eax, <?php echo ((1 << 16) | (1 << 31)) . "\n"; ?>
  mov cr0, eax

  ret

[GLOBAL disable_paging]
disable_paging:; void -> void
  mov eax, cr0
  and eax, <?php echo ~(1 << 31) . "\n"; ?>
  mov cr0, eax
  ret


[GLOBAL collect_context_and_handle]
collect_context_and_handle:
  push dword [esp]
[GLOBAL collect_context_error_and_handle]
collect_context_error_and_handle:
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

