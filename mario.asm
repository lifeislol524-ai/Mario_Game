
; ==========================================
; SUPER MARIO - MAIN PROGRAM
; FAST COAL SEMESTER PROJECT
; PERSON 2
; ==========================================

org 100h

jmp start


; ==========================================
; MODULES
; ==========================================

%include "keyboard.inc"
%include "timer.inc"
%include "player.inc"
%include "map.inc"
%include "collis~1.inc"
%include "gameflow.inc"
%include "graphics.inc"


; ==========================================
; START PROGRAM
; ==========================================

start:

    call InstallKeyboard
    call InstallTimer

    ; Set VGA graphics mode

    mov ax,0013h
    int 10h

    call NewGame
    call ClearScreen
    call DrawMario


; ==========================================
; MAIN GAME LOOP
; ==========================================

game_loop:

    call WaitTick

    ; Exit with Escape

    cmp byte [cs:kb_key_state+KB_ESCAPE],1
    je exit_game

    ; Update game states

    call UpdateGameFlow

    ; Only move Mario during gameplay

    cmp byte [cs:gf_state],STATE_PLAYING
    jne draw_frame


; ==========================================
; PLAYER PHYSICS
; ==========================================

    ; Save previous feet position

    mov ax,[cs:hero_y]
    shr ax,8
    add ax,HERO_HEIGHT

    mov [cs:hero_prev_feet_y],ax

    ; Update player

    call UpdateHero
    call MoveHeroX
    call MoveHeroY


; ==========================================
; PIT COLLISION
; ==========================================

    cmp byte [cs:collision_in_pit],1
    je player_death


; ==========================================
; ENEMY COLLISION
; ==========================================

    call CheckEnemyCollision

    cmp byte [cs:collision_enemy_hurt],1
    je player_death


; ==========================================
; FLAG COLLISION
; ==========================================

    mov ax,[cs:hero_x]
    shr ax,8
    add ax,8

    mov bx,[cs:hero_y]
    shr bx,8
    add bx,8

    call CheckFlag

    cmp byte [cs:collision_at_flag],1
    je player_win


; ==========================================
; DRAW MARIO
; ==========================================

draw_frame:

    call ClearScreen

    cmp byte [cs:gf_state],STATE_PLAYING
    jne game_loop

    call DrawMario

    jmp game_loop


; ==========================================
; PLAYER DEATH
; ==========================================

player_death:

    call BeginDeath
    jmp game_loop


; ==========================================
; PLAYER WIN
; ==========================================

player_win:

    call BeginWin
    jmp game_loop


; ==========================================
; EXIT PROGRAM
; ==========================================

exit_game:

    call Cleanup

    mov ax,4C00h
    int 21h
