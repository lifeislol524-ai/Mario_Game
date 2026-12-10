
; ==========================================
; MODULE 8 - TIMER AND GAME CLOCK
; PERSON 2
; NASM 16-BIT COM PROGRAM
; USES BIOS INT 1Ch
; ==========================================

timer_old_offset  dw 0
timer_old_segment dw 0
timer_installed   db 0

timer_ticks       dw 0
clock_subticks    dw 0
clock_seconds     dw 0


; ==========================================
; INSTALL TIMER HANDLER
; ==========================================

InstallTimer:

    push ax
    push bx
    push dx
    push ds
    push es

    cmp byte [cs:timer_installed],1
    je .install_done

    ; Save original INT 1Ch vector

    mov ax,351Ch
    int 21h

    mov [cs:timer_old_offset],bx
    mov [cs:timer_old_segment],es

    ; Reset timer variables

    mov word [cs:timer_ticks],0
    mov word [cs:clock_subticks],0
    mov word [cs:clock_seconds],0

    ; Install new interrupt

    push cs
    pop ds

    mov dx,TimerISR
    mov ax,251Ch
    int 21h

    mov byte [cs:timer_installed],1

.install_done:

    pop es
    pop ds
    pop dx
    pop bx
    pop ax

    ret


; ==========================================
; TIMER INTERRUPT HANDLER
; ==========================================

TimerISR:

    push ax
    push ds

    push cs
    pop ds

    ; Count timer ticks

    inc word [timer_ticks]

    ; BIOS timer approximately 18.2065 Hz
    ; Add 100 units per tick
    ; 1820 units approximately one second

    add word [clock_subticks],100

    cmp word [clock_subticks],1820
    jb .timer_done

    sub word [clock_subticks],1820

    inc word [clock_seconds]

.timer_done:

    pop ds
    pop ax

    ; Chain original BIOS handler

    pushf
    call far [cs:timer_old_offset]

    iret


; ==========================================
; WAIT FOR NEXT TIMER TICK
; ==========================================

WaitTick:

    push ax

    mov ax,[cs:timer_ticks]

.wait_loop:

    cmp ax,[cs:timer_ticks]
    je .wait_loop

    pop ax

    ret


; ==========================================
; READ GAME CLOCK
; RETURNS SECONDS IN AX
; ==========================================

CountClock:

    pushf
    cli

    mov ax,[cs:clock_seconds]

    popf

    ret


; ==========================================
; RESTORE ORIGINAL TIMER HANDLER
; ==========================================

RemoveTimer:

    push ax
    push dx
    push ds

    cmp byte [cs:timer_installed],1
    jne .remove_done

    ; Restore original INT 1Ch vector

    mov dx,[cs:timer_old_offset]
    mov ax,[cs:timer_old_segment]

    mov ds,ax

    mov ax,251Ch
    int 21h

    mov byte [cs:timer_installed],0

.remove_done:

    pop ds
    pop dx
    pop ax

    ret
