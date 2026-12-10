
; ==========================================
; MODULE 9 - PLAYER MOVEMENT AND PHYSICS
; PERSON 2
; 8.8 FIXED-POINT SYSTEM
; ==========================================

; Mario starts at X=32, Y=128

hero_x dw 2000h
hero_y dw 08000h

hero_vx dw 0
hero_vy dw 0

hero_on_ground db 1
hero_facing db 1
hero_pose db 0

hero_form db 0
hero_hp db 1

hero_invuln_timer dw 0
hero_stomp_chain db 0
hero_space_prev db 0


; ==========================================
; PHYSICS CONSTANTS
; ==========================================

HERO_ACCEL       equ 0020h
HERO_FRICTION    equ 0010h

HERO_WALK_SPEED  equ 0180h
HERO_RUN_SPEED   equ 0280h

HERO_GRAVITY     equ 0040h
HERO_JUMP_SPEED  equ 0FA80h
HERO_JUMP_CUTOFF equ 0FE00h

HERO_MAX_FALL    equ 00400h


; ==========================================
; UPDATE HERO
; ==========================================

UpdateHero:

    push ax
    push bx

    ; Select maximum speed

    mov bx,HERO_WALK_SPEED

    cmp byte [cs:kb_key_state+KB_SHIFT],1
    je .run_speed

    cmp byte [cs:kb_key_state+KB_RSHIFT],1
    je .run_speed

    jmp .direction

.run_speed:

    mov bx,HERO_RUN_SPEED


; ==========================================
; HORIZONTAL MOVEMENT
; ==========================================

.direction:

    ; Right key

    cmp byte [cs:kb_key_state+KB_RIGHT],1
    jne .left_check

    mov byte [cs:hero_facing],1

    add word [cs:hero_vx],HERO_ACCEL

    cmp word [cs:hero_vx],bx
    jle .jump_check

    mov word [cs:hero_vx],bx

    jmp .jump_check


.left_check:

    ; Left key

    cmp byte [cs:kb_key_state+KB_LEFT],1
    jne .friction

    mov byte [cs:hero_facing],0

    sub word [cs:hero_vx],HERO_ACCEL

    mov ax,bx
    neg ax

    cmp word [cs:hero_vx],ax
    jge .jump_check

    mov word [cs:hero_vx],ax

    jmp .jump_check


; ==========================================
; FRICTION
; ==========================================

.friction:

    cmp word [cs:hero_vx],0
    je .jump_check

    jg .slow_right

    ; Slow left movement

    add word [cs:hero_vx],HERO_FRICTION

    cmp word [cs:hero_vx],0
    jl .jump_check

    mov word [cs:hero_vx],0

    jmp .jump_check


.slow_right:

    ; Slow right movement

    sub word [cs:hero_vx],HERO_FRICTION

    cmp word [cs:hero_vx],0
    jg .jump_check

    mov word [cs:hero_vx],0


; ==========================================
; JUMP CONTROL
; ==========================================

.jump_check:

    cmp byte [cs:kb_key_state+KB_SPACE],0
    je .space_released

    ; Prevent repeated jumping while holding Space

    cmp byte [cs:hero_space_prev],1
    je .gravity

    ; Jump only while grounded

    cmp byte [cs:hero_on_ground],1
    jne .gravity

    mov word [cs:hero_vy],HERO_JUMP_SPEED

    mov byte [cs:hero_on_ground],0

    jmp .gravity


.space_released:

    ; Variable jump height

    cmp byte [cs:hero_on_ground],1
    je .gravity

    cmp word [cs:hero_vy],0
    jge .gravity

    cmp word [cs:hero_vy],HERO_JUMP_CUTOFF
    jge .gravity

    mov word [cs:hero_vy],HERO_JUMP_CUTOFF


; ==========================================
; SPACE KEY MEMORY
; ==========================================

.gravity:

    cmp byte [cs:kb_key_state+KB_SPACE],0
    jne .space_held

    mov byte [cs:hero_space_prev],0

    jmp .apply_gravity


.space_held:

    mov byte [cs:hero_space_prev],1


; ==========================================
; GRAVITY
; ==========================================

.apply_gravity:

    cmp byte [cs:hero_on_ground],1
    jne .airborne

    mov word [cs:hero_vy],0

    jmp .pose


.airborne:

    add word [cs:hero_vy],HERO_GRAVITY

    cmp word [cs:hero_vy],HERO_MAX_FALL
    jle .pose

    mov word [cs:hero_vy],HERO_MAX_FALL


; ==========================================
; PLAYER POSE
; ==========================================

.pose:

    cmp byte [cs:hero_on_ground],1
    jne .jump_pose

    cmp word [cs:hero_vx],0
    je .idle_pose

    mov byte [cs:hero_pose],1

    jmp .finish


.idle_pose:

    mov byte [cs:hero_pose],0

    jmp .finish


.jump_pose:

    mov byte [cs:hero_pose],2


; ==========================================
; FINISH
; ==========================================

.finish:

    pop bx
    pop ax

    ret
