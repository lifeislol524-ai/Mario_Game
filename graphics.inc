
; ==========================================
; SIMPLE WORKING GRAPHICS
; ==========================================

ClearScreen:

    push ax
    push cx
    push di
    push es

    mov ax,0A000h
    mov es,ax
    xor di,di
    xor ax,ax
    mov cx,32000
    rep stosw

    pop es
    pop di
    pop cx
    pop ax
    ret


DrawMario:

    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es

    mov ax,0A000h
    mov es,ax

    mov si,[cs:hero_x]
    shr si,8

    mov bx,[cs:hero_y]
    shr bx,8

    mov ax,bx
    mov cx,320
    mul cx

    add ax,si
    mov di,ax

    mov dx,16

.draw_row:

    push dx

    mov cx,16
    mov al,4

.draw_pixel:

    stosb
    loop .draw_pixel

    add di,304

    pop dx
    dec dx
    jnz .draw_row

    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax

    ret
