; Vectrex memory map: BIOS variables, hardware registers, BIOS routines.
;
; Names follow Bruce Tomlin's BIOS disassembly, which most Vectrex code uses.
; "DP=D0" means the routine needs the direct page register at $D0. Wait_Recal
; leaves it there. "DP=C8" routines need a jsr DP_to_C8 first, and a jsr DP_to_D0
; before you draw again. Unless a comment says otherwise, expect A, B and X to be
; changed by a call.

; ---------------------------------------------------------------------------
; BIOS variables, $C800-$C87F

Vec_Snd_Shadow  equ     $C800   ; copy of the sound chip registers, 15 bytes
Vec_Btn_State   equ     $C80F   ; buttons held now, see BTN_ below
Vec_Prev_Btns   equ     $C810   ; buttons held in the frame before
Vec_Buttons     equ     $C811   ; buttons that went down in this frame
Vec_Button_1_1  equ     $C812   ; same, one byte per button: stick 1, button 1
Vec_Button_1_2  equ     $C813
Vec_Button_1_3  equ     $C814
Vec_Button_1_4  equ     $C815
Vec_Button_2_1  equ     $C816   ; stick 2, button 1
Vec_Button_2_2  equ     $C817
Vec_Button_2_3  equ     $C818
Vec_Button_2_4  equ     $C819
Vec_Joy_Resltn  equ     $C81A   ; precision for Joy_Analog: $80 rough, $00 fine
Vec_Joy_1_X     equ     $C81B   ; stick position: left < 0 < right
Vec_Joy_1_Y     equ     $C81C   ; down < 0 < up
Vec_Joy_2_X     equ     $C81D
Vec_Joy_2_Y     equ     $C81E
Vec_Joy_Mux_1_X equ     $C81F   ; 1 = read this axis, 0 = skip it
Vec_Joy_Mux_1_Y equ     $C820   ; 3 = read, 0 = skip
Vec_Joy_Mux_2_X equ     $C821   ; 5 = read, 0 = skip
Vec_Joy_Mux_2_Y equ     $C822   ; 7 = read, 0 = skip
Vec_Misc_Count  equ     $C823   ; line counter of the vector list routines
Vec_0Ref_Enable equ     $C824   ; not 0: beam goes to the centre after a list
Vec_Loop_Count  equ     $C825   ; 16-bit frame counter, Wait_Recal adds 1
Vec_Brightness  equ     $C827   ; last brightness set
Vec_Dot_Dwell   equ     $C828   ; how long the beam stays on a dot
Vec_Pattern     equ     $C829   ; line pattern for Draw_Pat_VL, $FF = solid
Vec_Text_HW     equ     $C82A   ; text height and width, 2 bytes
Vec_Text_Height equ     $C82A   ; negative, $F8 is normal
Vec_Text_Width  equ     $C82B
Vec_Str_Ptr     equ     $C82C
Vec_Counters    equ     $C82E   ; six countdown bytes, see Dec_6_Counters
Vec_Angle       equ     $C836   ; angle for the rotate routines
Vec_Rfrsh       equ     $C83D   ; frame length in cycles, low byte first
Vec_Music_Work  equ     $C83F   ; sound registers for the next Do_Sound
Vec_Music_Flag  equ     $C856   ; 1 = start tune, $80 = playing, 0 = silent
Vec_Expl_Flag   equ     $C867   ; $80 starts Explosion_Snd
Vec_Num_Players equ     $C879   ; results of Select_Game
Vec_Num_Game    equ     $C87A
Vec_Seed_Ptr    equ     $C87B   ; address of the random seed
Vec_Random_Seed equ     $C87D   ; 3 bytes

; $C880-$CBEA is yours, see ram.inc

Vec_Default_Stk equ     $CBEA   ; the stack starts here and grows down
Vec_High_Score  equ     $CBEB   ; 7 bytes, kept on reset, lost at power-off
Vec_FIRQ_Vector equ     $CBF5
Vec_IRQ_Vector  equ     $CBF8
Vec_Cold_Flag   equ     $CBFE

; Button bits in Vec_Btn_State and Vec_Buttons
BTN_1_1         equ     $01
BTN_1_2         equ     $02
BTN_1_3         equ     $04
BTN_1_4         equ     $08
BTN_2_1         equ     $10
BTN_2_2         equ     $20
BTN_2_3         equ     $40
BTN_2_4         equ     $80

; ---------------------------------------------------------------------------
; 6522 VIA: drives the beam, the sound chip and the controllers

VIA_port_b      equ     $D000   ; switches for beam, sound and stick
VIA_port_a      equ     $D001   ; value for the D/A converter or sound chip
VIA_DDR_b       equ     $D002
VIA_DDR_a       equ     $D003
VIA_t1_cnt_lo   equ     $D004   ; scale: how long the beam moves per line
VIA_t1_cnt_hi   equ     $D005   ; writing here starts the move
VIA_t1_lch_lo   equ     $D006
VIA_t1_lch_hi   equ     $D007
VIA_t2_lo       equ     $D008   ; timer 2 measures the frame
VIA_t2_hi       equ     $D009
VIA_shift_reg   equ     $D00A   ; beam on and off, dashed lines
VIA_aux_cntl    equ     $D00B
VIA_cntl        equ     $D00C   ; zero and blank the beam
VIA_int_flags   equ     $D00D
VIA_int_enable  equ     $D00E
VIA_port_a_nohs equ     $D00F

; ---------------------------------------------------------------------------
; BIOS routines, $E000-$FFFF

; Start and frame
Cold_Start      equ     $F000
Warm_Start      equ     $F06C
Init_VIA        equ     $F14C
Init_OS_RAM     equ     $F164
Init_OS         equ     $F18B
Wait_Recal      equ     $F192   ; wait for the next frame, beam to centre, DP=D0
DP_to_D0        equ     $F1AA   ; DP = $D0 for drawing and input
DP_to_C8        equ     $F1AF   ; DP = $C8 for sound and music setup

; Controllers (DP=D0)
Read_Btns_Mask  equ     $F1B4
Read_Btns       equ     $F1BA   ; fills Vec_Btn_State and Vec_Buttons
Joy_Analog      equ     $F1F5   ; stick as a value, slower
Joy_Digital     equ     $F1F8   ; stick as negative, 0 or positive

; Sound
Sound_Byte      equ     $F256   ; A = sound register, B = value, DP=D0
Sound_Byte_x    equ     $F259
Sound_Byte_raw  equ     $F25B   ; same without the copy in Vec_Snd_Shadow
Clear_Sound     equ     $F272   ; silence, DP=D0
Sound_Bytes     equ     $F27D
Sound_Bytes_x   equ     $F284
Do_Sound        equ     $F289   ; send Vec_Music_Work to the chip, DP=D0
Do_Sound_x      equ     $F28C
Init_Music_Buf  equ     $F533
Init_Music_chk  equ     $F687   ; U = tune, once per frame, DP=C8
Init_Music      equ     $F68D
Init_Music_x    equ     $F692
Explosion_Snd   equ     $F92E   ; U = 4 bytes of settings, DP=C8

; Brightness (DP=D0)
Intensity_1F    equ     $F29D
Intensity_3F    equ     $F2A1
Intensity_5F    equ     $F2A5   ; normal
Intensity_7F    equ     $F2A9   ; brightest
Intensity_a     equ     $F2AB   ; A = 0 to $7F

; Dots (DP=D0)
Dot_ix_b        equ     $F2BE   ; X = y,x  B = dwell
Dot_ix          equ     $F2C1   ; X = y,x
Dot_d           equ     $F2C3   ; A = y, B = x
Dot_here        equ     $F2C5
Dot_List        equ     $F2D5
Dot_List_Reset  equ     $F2DE

; Beam to the centre. Do this before every object, or it drifts.
Recalibrate     equ     $F2E6
Reset0Ref_D0    equ     $F34A   ; also sets DP to $D0
Check0Ref       equ     $F34F   ; only if Vec_0Ref_Enable is not 0
Reset0Ref       equ     $F354   ; DP=D0
Reset_Pen       equ     $F35B
Reset0Int       equ     $F36B

; Move without drawing (DP=D0). Moves are relative to where the beam is.
Moveto_x_7F     equ     $F2F2
Moveto_d_7F     equ     $F2FC   ; A = y, B = x, scale $7F
Moveto_ix_FF    equ     $F308   ; X = y,x  scale $FF
Moveto_ix_7F    equ     $F30C
Moveto_ix_b     equ     $F30E   ; X = y,x  B = scale
Moveto_ix       equ     $F310   ; X = y,x  scale from VIA_t1_cnt_lo
Moveto_d        equ     $F312   ; A = y, B = x, scale from VIA_t1_cnt_lo

; Text (DP=D0). Capitals, digits and some signs. Strings end with $80.
Print_Str_hwyx  equ     $F373   ; U = height, width, y, x, text
Print_Str_yx    equ     $F378   ; U = y, x, text
Print_Str_d     equ     $F37A   ; A = y, B = x, U = text
Print_List_hw   equ     $F385   ; U = many of height, width, y, x, text; then 0
Print_List      equ     $F38A   ; U = many of y, x, text; then 0
Print_List_chk  equ     $F38C
Print_Ships_x   equ     $F391
Print_Ships     equ     $F393   ; A = character, B = count, X = y,x
Print_Str       equ     $F495   ; U = text, at the beam position

; Vector lists (DP=D0). X = list. Counts are the number of lines minus 1.
Draw_VLc        equ     $F3CE   ; list: count, then y,x steps
Draw_VL_b       equ     $F3D2   ; B = scale, count in Vec_Misc_Count
Draw_VLcs       equ     $F3D6   ; list: count, scale, then y,x steps
Draw_VL_ab      equ     $F3D8   ; A = count, B = scale
Draw_VL_a       equ     $F3DA   ; A = count
Draw_VL         equ     $F3DD   ; count in Vec_Misc_Count
Draw_Line_d     equ     $F3DF   ; A = y, B = x, count in Vec_Misc_Count

; The same, but the first step only moves. Counts are the number of lines.
Mov_Draw_VLc_a  equ     $F3AD   ; list: count, then y,x steps
Mov_Draw_VL_b   equ     $F3B1   ; B = scale, count in Vec_Misc_Count
Mov_Draw_VLcs   equ     $F3B5   ; list: count, scale, then y,x steps
Mov_Draw_VL_ab  equ     $F3B7   ; A = count, B = scale
Mov_Draw_VL_a   equ     $F3B9   ; A = count
Mov_Draw_VL     equ     $F3BC   ; count in Vec_Misc_Count
Mov_Draw_VL_d   equ     $F3BE   ; A = y, B = x of the first step

; Lists with a pattern byte per line: pattern,y,x. $FF draws, 0 moves, $01 ends.
Draw_VLp_FF     equ     $F404   ; scale $FF
Draw_VLp_7F     equ     $F408   ; scale $7F
Draw_VLp_scale  equ     $F40C   ; list starts with the scale
Draw_VLp_b      equ     $F40E   ; B = scale
Draw_VLp        equ     $F410   ; scale from VIA_t1_cnt_lo
Draw_Pat_VL_a   equ     $F434   ; y,x steps, all lines use Vec_Pattern
Draw_Pat_VL     equ     $F437
Draw_Pat_VL_d   equ     $F439
Draw_VL_mode    equ     $F46E
Draw_Grid_VL    equ     $FF9F

; Random numbers
Random_3        equ     $F511
Random          equ     $F517   ; A = random byte, keeps B and X

; Memory
Clear_x_b       equ     $F53F   ; clear B+1 bytes at X
Clear_C8_RAM    equ     $F542
Clear_x_256     equ     $F545
Clear_x_d       equ     $F548   ; clear D+1 bytes at X
Clear_x_b_80    equ     $F550
Clear_x_b_a     equ     $F552
Move_Mem_a_1    equ     $F67F   ; copy A+1 bytes from U to X
Move_Mem_a      equ     $F683   ; copy A bytes from U to X

; Counters and delays
Dec_3_Counters  equ     $F55A   ; count Vec_Counters down, they stop at 0, DP=C8
Dec_6_Counters  equ     $F55E
Dec_Counters    equ     $F563
Delay_3         equ     $F56D
Delay_2         equ     $F571
Delay_1         equ     $F575
Delay_0         equ     $F579
Delay_b         equ     $F57A
Delay_RTS       equ     $F57D

; Maths. A full circle is 64 steps.
Bitmask_a       equ     $F57E
Abs_a_b         equ     $F584
Abs_b           equ     $F58B
Rise_Run_Angle  equ     $F593
Get_Rise_Idx    equ     $F5D9
Get_Run_Idx     equ     $F5DB
Get_Rise_Run    equ     $F5EF
Rise_Run_X      equ     $F5FF
Rise_Run_Y      equ     $F601
Rise_Run_Len    equ     $F603
Rot_VL_ab       equ     $F610   ; A = angle, B = count, X = list, U = result
Rot_VL          equ     $F616   ; same, from Vec_Angle and Vec_Misc_Count
Rot_VL_Mode     equ     $F61F   ; A = angle, X = list for Draw_VLp, U = result
Xform_Run_a     equ     $F65B
Xform_Run       equ     $F65D
Xform_Rise_a    equ     $F661
Xform_Rise      equ     $F663

; Score, 7 bytes: six digits as text and $80
Clear_Score     equ     $F84F   ; X = score
Add_Score_a     equ     $F85E   ; A = points 0 to 255, X = score
Add_Score_d     equ     $F87C   ; D = points as 4 BCD digits, X = score
Strip_Zeros     equ     $F8B7
Compare_Score   equ     $F8C7   ; A = 0 same, 1 X higher, 2 U higher
New_High_Score  equ     $F8D8   ; X = score, U = high score, copied if higher

; Collision. X and Y hold the two positions as y,x. Carry is set on a hit.
Obj_Will_Hit_u  equ     $F8E5
Obj_Will_Hit    equ     $F8F3
Obj_Hit         equ     $F8FF   ; A = allowed distance in y, B = in x

Select_Game     equ     $F7A9   ; A = most players, B = most game variants

; Tunes in the ROM, for the header or Init_Music_chk
music1          equ     $FD0D
music2          equ     $FD1D
music3          equ     $FD81
music4          equ     $FDD3
music5          equ     $FE38
music6          equ     $FE76
music7          equ     $FEC6
music8          equ     $FEF8
music9          equ     $FF26
