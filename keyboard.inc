
; ==========================================
; MODULE 7 - KEYBOARD INTERRUPT HANDLER
; PERSON 2 - NASM 16-BIT
; ==========================================

KB_LEFT     equ 04Bh
KB_RIGHT    equ 04Dh
KB_UP       equ 048h
KB_DOWN     equ 050h
KB_SHIFT    equ 02Ah
KB_RSHIFT   equ 036h
KB_SPACE    equ 039h
KB_ESCAPE   equ 001h
KB_ENTER    equ 01Ch

kb_old_offset  dw 0
kb_old_segment dw 0
kb_installed   db 0
kb_extended    db 0

kb_key_state   times 128 db 0


; ==========================================
; INSTALL KEYBOARD INTERRUPT
; ==========================================

InstallKeyboard:

    push ax
    push dx
    push ds
    push es

    cmp byte [cs:kb_installed],1
    je .done

    mov ax,3509h
    int 21h

    mov [cs:kb_old_offset],bx
    mov [cs:kb_old_segment],es

    push cs
    pop ds

    mov dx,KeyboardISR
    mov ax,2509h
    int 21h

    mov byte [cs:kb_installed],1

.done:

    pop es
    pop ds
    pop dx
    pop ax

    ret


; ==========================================
; KEYBOARD INTERRUPT SERVICE ROUTINE
; ==========================================

KeyboardISR:

    push ax
    push bx
    push ds

    push cs
    pop ds

    in al,60h

    ; Extended key prefix

    cmp al,0E0h
    jne .check_key

    mov byte [kb_extended],1
    jmp .ack

.check_key:

    ; Get scan code

    mov bl,al
    and bl,7Fh
    xor bh,bh

    ; Release or press

    test al,80h
    jnz .released

    mov byte [kb_key_state+bx],1
    jmp .clear_extended

.released:

    mov byte [kb_key_state+bx],0

.clear_extended:

    mov byte [kb_extended],0

.ack:

    ; Keyboard controller acknowledgement

    in al,61h
    mov ah,al

    or al,80h
    out 61h,al

    mov al,ah
    out 61h,al

    ; PIC end of interrupt

    mov al,20h
    out 20h,al

    pop ds
    pop bx
    pop ax

    iret


; ==========================================
; RESTORE ORIGINAL KEYBOARD INTERRUPT
; ==========================================

RemoveKeyboard:

    push ax
    push dx
    push ds

    cmp byte [cs:kb_installed],1
    jne .done

    mov dx,[cs:kb_old_offset]
    mov ax,[cs:kb_old_segment]

    mov ds,ax

    mov ax,2509h
    int 21h

    mov byte [cs:kb_installed],0
    mov byte [cs:kb_extended],0

.done:

    pop ds
    pop dx
    pop ax

    ret
