
; ==========================================
; MODULE 15 - GAME FLOW
; PERSON 2
; ==========================================

STATE_TITLE          equ 0
STATE_PLAYING        equ 1
STATE_PAUSED         equ 2
STATE_DYING          equ 3
STATE_LIFE_LOST      equ 4
STATE_WIN_SEQUENCE   equ 5
STATE_LEVEL_COMPLETE equ 6
STATE_GAME_OVER      equ 7
STATE_EXIT           equ 8

gf_state db STATE_TITLE
gf_lives db 3
gf_death_reason db 0
gf_state_timer dw 0


; ==========================================
; BEGIN DEATH
; ==========================================

BeginDeath:

    cmp byte [cs:gf_state],STATE_PLAYING
    jne .done

    mov byte [cs:gf_state],STATE_DYING
    mov word [cs:gf_state_timer],27

.done:
    ret


; ==========================================
; FINISH DEATH
; ==========================================

FinishDeath:

    cmp byte [cs:gf_lives],0
    je .game_over

    dec byte [cs:gf_lives]

    cmp byte [cs:gf_lives],0
    je .game_over

    mov byte [cs:gf_state],STATE_LIFE_LOST
    mov word [cs:gf_state_timer],36

    ret

.game_over:

    mov byte [cs:gf_state],STATE_GAME_OVER
    mov word [cs:gf_state_timer],0

    ret


; ==========================================
; BEGIN WIN
; ==========================================

BeginWin:

    cmp byte [cs:gf_state],STATE_PLAYING
    jne .done

    mov byte [cs:gf_state],STATE_WIN_SEQUENCE
    mov word [cs:gf_state_timer],27

.done:
    ret


; ==========================================
; FINISH WIN
; ==========================================

FinishWin:

    mov byte [cs:gf_state],STATE_LEVEL_COMPLETE
    mov word [cs:gf_state_timer],0

    ret


; ==========================================
; RESET LEVEL
; ==========================================

ResetLevel:

    mov word [cs:hero_x],2000h
    mov word [cs:hero_y],08000h

    mov word [cs:hero_vx],0
    mov word [cs:hero_vy],0

    mov byte [cs:hero_on_ground],1
    mov byte [cs:hero_facing],1
    mov byte [cs:hero_pose],0
    mov byte [cs:hero_form],0
    mov byte [cs:hero_hp],1

    mov word [cs:hero_invuln_timer],0

    mov byte [cs:hero_stomp_chain],0
    mov byte [cs:hero_space_prev],0

    mov byte [cs:gf_state],STATE_PLAYING
    mov word [cs:gf_state_timer],0

    ret


; ==========================================
; NEW GAME
; ==========================================

NewGame:

    mov byte [cs:gf_lives],3
    mov byte [cs:gf_death_reason],0

    call ResetLevel

    ret


; ==========================================
; UPDATE GAME FLOW
; CALL ONCE PER TIMER TICK
; ==========================================

UpdateGameFlow:

    cmp byte [cs:gf_state],STATE_DYING
    je .dying

    cmp byte [cs:gf_state],STATE_LIFE_LOST
    je .life_lost

    cmp byte [cs:gf_state],STATE_WIN_SEQUENCE
    je .winning

    ret


; ==========================================
; DEATH TIMER
; ==========================================

.dying:

    cmp word [cs:gf_state_timer],0
    je .finish_death

    dec word [cs:gf_state_timer]
    ret

.finish_death:

    call FinishDeath
    ret


; ==========================================
; LIFE LOST TIMER
; ==========================================

.life_lost:

    cmp word [cs:gf_state_timer],0
    je .restart_level

    dec word [cs:gf_state_timer]
    ret

.restart_level:

    call ResetLevel
    ret


; ==========================================
; WIN TIMER
; ==========================================

.winning:

    cmp word [cs:gf_state_timer],0
    je .finish_win

    dec word [cs:gf_state_timer]
    ret

.finish_win:

    call FinishWin
    ret


; ==========================================
; CLEANUP
; ==========================================

Cleanup:

    call RemoveKeyboard
    call RemoveTimer

    mov ax,0003h
    int 10h

    mov byte [cs:gf_state],STATE_EXIT

    ret
