
; TEMPORARY MAP - PERSON 2
; 0 = Empty
; 1 = Solid ground
; 2 = Solid block
; 12 = Flag

MAP_WIDTH  equ 60
MAP_HEIGHT equ 12
TILE_SIZE  equ 16

game_map:

; Rows 0 to 6 - empty
times MAP_WIDTH * 7 db 0

; Row 7 - ceiling block at column 4
times 4 db 0
db 2
times 55 db 0

; Row 8 - wall at column 4
times 4 db 0
db 2
times 55 db 0

; Rows 9, 10 and 11 - ground
times MAP_WIDTH db 1
times MAP_WIDTH db 1
times MAP_WIDTH db 1

map_column_temp dw 0

; Input: AX = pixel X, BX = pixel Y
; Output: AL = tile number

GetTile:
    push bx
    push cx
    push dx
    push si

    mov cx,bx
    shr cx,4

    cmp cx,MAP_HEIGHT
    jae .empty

    mov dx,ax
    shr dx,4

    cmp dx,MAP_WIDTH
    jae .empty

    ; Temporary flag at row 8, column 10
    cmp cx,8
    jne .normal_map
    cmp dx,10
    jne .normal_map

    mov al,12
    jmp .done

.normal_map:
    mov [cs:map_column_temp],dx

    mov ax,cx
    mov si,MAP_WIDTH
    mul si

    add ax,[cs:map_column_temp]

    mov si,ax
    mov al,[cs:game_map+si]
    jmp .done

.empty:
    xor al,al

.done:
    pop si
    pop dx
    pop cx
    pop bx
    ret
