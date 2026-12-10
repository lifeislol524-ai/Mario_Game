
; ==========================================
; MODULE 10 - COLLISION DETECTION
; PERSON 2 - FAST COAL PROJECT
; ==========================================

HERO_WIDTH  equ 16
HERO_HEIGHT equ 16
PIT_LIMIT   equ 192

collision_hit_wall db 0
collision_hit_head db 0
collision_landed db 0
collision_in_pit db 0
collision_at_flag db 0

overlap_width2 dw 16
overlap_height2 dw 16
overlap_x1 dw 0
overlap_y1 dw 0

collision_temp_x dw 0
collision_temp_y dw 0

enemy_x dw 0
enemy_y dw 0
enemy_width dw 16
enemy_height dw 16
enemy_active db 0

hero_prev_feet_y dw 0

collision_enemy_stomp db 0
collision_enemy_hurt db 0
collision_enemy_defeated db 0


; ==========================================
; CHECK SOLID TILE
; AX = PIXEL X, BX = PIXEL Y
; CF = 1 SOLID
; ==========================================

IsSolidAt:

    push ax
    push bx

    call GetTile

    cmp al,0
    je .not_solid

    cmp al,11
    je .not_solid

    cmp al,12
    je .not_solid

    pop bx
    pop ax
    stc
    ret

.not_solid:

    pop bx
    pop ax
    clc
    ret


; ==========================================
; HORIZONTAL MOVEMENT
; ==========================================

MoveHeroX:

    push ax
    push bx

    mov byte [cs:collision_hit_wall],0

    mov ax,[cs:hero_x]
    add ax,[cs:hero_vx]
    mov [cs:collision_temp_x],ax

    cmp ax,0
    jge .check_left

    mov word [cs:collision_temp_x],0
    mov word [cs:hero_vx],0
    mov byte [cs:collision_hit_wall],1
    jmp .done

.check_left:

    ; Upper-left

    mov ax,[cs:collision_temp_x]
    shr ax,8

    mov bx,[cs:hero_y]
    shr bx,8
    inc bx

    call IsSolidAt
    jc .left_wall

    ; Lower-left

    mov ax,[cs:collision_temp_x]
    shr ax,8

    mov bx,[cs:hero_y]
    shr bx,8
    add bx,HERO_HEIGHT-1

    call IsSolidAt
    jc .left_wall

    ; Upper-right

    mov ax,[cs:collision_temp_x]
    shr ax,8
    add ax,HERO_WIDTH-1

    mov bx,[cs:hero_y]
    shr bx,8
    inc bx

    call IsSolidAt
    jc .right_wall

    ; Lower-right

    mov ax,[cs:collision_temp_x]
    shr ax,8
    add ax,HERO_WIDTH-1

    mov bx,[cs:hero_y]
    shr bx,8
    add bx,HERO_HEIGHT-1

    call IsSolidAt
    jc .right_wall

    mov ax,[cs:collision_temp_x]
    mov [cs:hero_x],ax

    jmp .done

.left_wall:

    mov ax,[cs:collision_temp_x]
    shr ax,8
    shr ax,4
    inc ax
    shl ax,4
    shl ax,8

    mov [cs:hero_x],ax
    mov word [cs:hero_vx],0
    mov byte [cs:collision_hit_wall],1

    jmp .done

.right_wall:

    mov ax,[cs:collision_temp_x]
    shr ax,8
    add ax,HERO_WIDTH-1
    shr ax,4
    shl ax,4
    sub ax,HERO_WIDTH
    shl ax,8

    mov [cs:hero_x],ax
    mov word [cs:hero_vx],0
    mov byte [cs:collision_hit_wall],1

.done:

    pop bx
    pop ax
    ret


; ==========================================
; VERTICAL MOVEMENT
; ==========================================

MoveHeroY:

    push ax
    push bx

    mov byte [cs:collision_hit_head],0
    mov byte [cs:collision_landed],0
    mov byte [cs:collision_in_pit],0

    mov ax,[cs:hero_y]
    add ax,[cs:hero_vy]
    mov [cs:collision_temp_y],ax

    cmp word [cs:hero_vy],0
    jl .check_ceiling

    ; Bottom-left

    mov ax,[cs:hero_x]
    shr ax,8
    inc ax

    mov bx,[cs:collision_temp_y]
    shr bx,8
    add bx,HERO_HEIGHT

    call IsSolidAt
    jc .land

    ; Bottom-right

    mov ax,[cs:hero_x]
    shr ax,8
    add ax,HERO_WIDTH-1

    mov bx,[cs:collision_temp_y]
    shr bx,8
    add bx,HERO_HEIGHT

    call IsSolidAt
    jc .land

    jmp .save_y

.check_ceiling:

    ; Top-left

    mov ax,[cs:hero_x]
    shr ax,8
    inc ax

    mov bx,[cs:collision_temp_y]
    shr bx,8

    call IsSolidAt
    jc .hit_ceiling

    ; Top-right

    mov ax,[cs:hero_x]
    shr ax,8
    add ax,HERO_WIDTH-1

    mov bx,[cs:collision_temp_y]
    shr bx,8

    call IsSolidAt
    jc .hit_ceiling

    jmp .save_y

.land:

    mov ax,[cs:collision_temp_y]
    shr ax,8
    add ax,HERO_HEIGHT
    shr ax,4
    shl ax,4
    sub ax,HERO_HEIGHT
    shl ax,8

    mov [cs:hero_y],ax
    mov word [cs:hero_vy],0

    mov byte [cs:hero_on_ground],1
    mov byte [cs:hero_stomp_chain],0
    mov byte [cs:collision_landed],1

    jmp .check_pit

.hit_ceiling:

    mov ax,[cs:collision_temp_y]
    shr ax,8
    shr ax,4
    inc ax
    shl ax,4
    shl ax,8

    mov [cs:hero_y],ax
    mov word [cs:hero_vy],0

    mov byte [cs:hero_on_ground],0
    mov byte [cs:collision_hit_head],1

    jmp .check_pit

.save_y:

    mov ax,[cs:collision_temp_y]
    mov [cs:hero_y],ax
    mov byte [cs:hero_on_ground],0

.check_pit:

    mov ax,[cs:hero_y]
    shr ax,8

    cmp ax,PIT_LIMIT
    jb .done

    mov byte [cs:collision_in_pit],1

.done:

    pop bx
    pop ax
    ret


; ==========================================
; RECTANGLE OVERLAP
; ==========================================

OverLap:

    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov [cs:overlap_x1],ax
    mov [cs:overlap_y1],bx

    ; Rectangle 1 right

    add ax,cx
    cmp ax,si
    jbe .no_overlap

    ; Rectangle 2 right

    mov ax,si
    add ax,[cs:overlap_width2]
    cmp ax,[cs:overlap_x1]
    jbe .no_overlap

    ; Rectangle 1 bottom

    mov ax,bx
    add ax,dx
    cmp ax,di
    jbe .no_overlap

    ; Rectangle 2 bottom

    mov ax,di
    add ax,[cs:overlap_height2]
    cmp ax,[cs:overlap_y1]
    jbe .no_overlap

    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax

    stc
    ret

.no_overlap:

    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax

    clc
    ret


; ==========================================
; STOMP TEST
; ==========================================

StompTest:

    push bx
    push cx
    push dx

    cmp word [cs:hero_vy],0
    jle .not_stomp

    mov dx,bx
    add dx,4
    cmp ax,dx
    ja .not_stomp

    mov dx,[cs:hero_y]
    shr dx,8
    add dx,HERO_HEIGHT

    cmp dx,bx
    jb .not_stomp

    pop dx
    pop cx
    pop bx

    stc
    ret

.not_stomp:

    pop dx
    pop cx
    pop bx

    clc
    ret


; ==========================================
; ENEMY COLLISION CHECK
; ==========================================

CheckEnemyCollision:

    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov byte [cs:collision_enemy_stomp],0
    mov byte [cs:collision_enemy_hurt],0
    mov byte [cs:collision_enemy_defeated],0

    cmp word [cs:hero_invuln_timer],0
    je .check_active

    dec word [cs:hero_invuln_timer]

.check_active:

    cmp byte [cs:enemy_active],1
    je .enemy_active

    jmp .exit_check

.enemy_active:

    mov ax,[cs:enemy_width]
    mov [cs:overlap_width2],ax

    mov ax,[cs:enemy_height]
    mov [cs:overlap_height2],ax

    mov ax,[cs:hero_x]
    shr ax,8

    mov bx,[cs:hero_y]
    shr bx,8

    mov cx,HERO_WIDTH
    mov dx,HERO_HEIGHT

    mov si,[cs:enemy_x]
    mov di,[cs:enemy_y]

    call OverLap
    jc .overlapping

    jmp .exit_check

.overlapping:

    mov ax,[cs:hero_prev_feet_y]
    mov bx,[cs:enemy_y]
    mov cx,[cs:enemy_height]

    call StompTest
    jc .successful_stomp

    jmp .enemy_hurt

.successful_stomp:

    mov byte [cs:collision_enemy_stomp],1
    mov byte [cs:collision_enemy_defeated],1

    mov byte [cs:enemy_active],0

    mov word [cs:hero_vy],0FD00h
    mov byte [cs:hero_on_ground],0

    cmp byte [cs:hero_stomp_chain],255
    je .exit_check

    inc byte [cs:hero_stomp_chain]

    jmp .exit_check

.enemy_hurt:

    cmp word [cs:hero_invuln_timer],0
    jne .exit_check

    mov byte [cs:collision_enemy_hurt],1
    mov word [cs:hero_invuln_timer],90

.exit_check:

    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax

    ret


; ==========================================
; FLAG DETECTION
; ==========================================

CheckFlag:

    push bx

    mov byte [cs:collision_at_flag],0

    call GetTile

    cmp al,12
    jne .no_flag

    mov byte [cs:collision_at_flag],1

    pop bx
    stc
    ret

.no_flag:

    pop bx
    clc
    ret
