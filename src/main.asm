; A small starting point: text, a ship on the stick, and a button.

        include "vectrex.inc"
        include "ram.inc"

SPEED   equ     2               ; ship units per frame
LIMIT   equ     80              ; how far the ship may go from the centre

        org     $0000
        setdp   $D0             ; tell lwasm that DP is $D0 while we draw

; Cartridge header, read by the BIOS at power-on
        fcc     "g GCE 2026"    ; must start with "g GCE ", then any year
        fcb     $80             ; strings end with $80
        fdb     music1          ; title tune
        fcb     $F8,$50,$20,-$2A  ; title: height, width, y, x
        fcc     "MY GAME"       ; capital letters only
        fcb     $80
        fcb     0               ; end of header

; The BIOS jumps here, right after the header
start:
        clr     ship_y
        clr     ship_x
        clr     Vec_Joy_Mux_2_X ; do not read stick 2, saves time
        clr     Vec_Joy_Mux_2_Y

; One pass is one frame, 50 per second
loop:
        jsr     Wait_Recal      ; wait for the next frame, DP is $D0 from here on
        jsr     Read_Btns
        jsr     Joy_Digital
        bsr     move_ship
        bsr     draw_text
        bsr     draw_ship
        bra     loop

; Move the ship with the stick
move_ship:
        lda     ship_x
        ldb     Vec_Joy_1_X     ; negative left, 0 centre, positive right
        bsr     step
        sta     ship_x
        lda     ship_y
        ldb     Vec_Joy_1_Y     ; negative down, 0 centre, positive up
        bsr     step
        sta     ship_y
        rts

; A = position, B = stick direction. Returns the new position in A.
step:
        tstb
        beq     step_done
        bmi     step_down
        cmpa    #LIMIT
        bge     step_done
        adda    #SPEED
        rts
step_down:
        cmpa    #-LIMIT
        ble     step_done
        suba    #SPEED
step_done:
        rts

draw_text:
        jsr     Intensity_5F
        lda     #$70            ; y
        ldb     #-$4F           ; x
        ldu     #hello
        jsr     Print_Str_d
        rts

; Draw the ship, bright while button 4 is held
draw_ship:
        jsr     Reset0Ref       ; beam back to the centre
        lda     #$4F
        ldb     Vec_Btn_State
        bitb    #BTN_1_4
        beq     dim
        lda     #$7F
dim:
        jsr     Intensity_a
        lda     #$7F            ; scale for the move: the whole screen
        sta     VIA_t1_cnt_lo
        lda     ship_y
        ldb     ship_x
        jsr     Moveto_d
        lda     #$20            ; scale for the shape: its size
        sta     VIA_t1_cnt_lo
        ldx     #ship
        jsr     Mov_Draw_VLc_a
        rts

hello:
        fcc     "HELLO VECTREX"
        fcb     $80

; Vector list: number of lines, then y,x steps. The first step only moves.
ship:
        fcb     4
        fcb     60,0            ; from the centre to the nose
        fcb     -100,40         ; right wing
        fcb     30,-40          ; notch
        fcb     -30,-40         ; left wing
        fcb     100,40          ; back to the nose
