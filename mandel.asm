; Mandelbrot for Apple II
; hopefully sometime in the future
; I can port this to the C64 too

; Uses zwo bytes in zero page as 16-Bit accumulator
; for multiplication result

.segment "ZEROPAGE"

; Variables
z_real:     .res 1
z_imag:     .res 1
c_real:     .res 1 ; x iterator
c_imag:     .res 1 ; y iterator
; Temporary
t_real:     .res 1
t_imag:     .res 1
; Temporary
temp_a:     .res 1
temp_b:     .res 1

; Multiplication values
mult_res:   .res 2
mult_in_a:  .res 1
mult_in_b:  .res 1

; Program start
    .org $0800
start:
    rts

mandelbrot_iteration:
    JSR complex_power
    RTS

; z^2 (ComplexPower)
complex_power:
    ; a.i * a.i
    LDA z_imag
    STA mult_in_a
    STA mult_in_b
    JSR mult16
    LDA mult_res
    STA temp_a

    ; a.r * a.r
    LDA z_real
    STA mult_in_a
    STA mult_in_b
    JSR mult16
    LDA mult_res

    ; mult_res - temp_a
    SEC
    SBC temp_a
    ; bitshifts go here
    STA t_real

    ; a.r * a.i
    LDA z_real
    STA mult_in_a
    LDA z_imag
    STA mult_in_b
    JSR mult16
    ; bitshifts go here

    ; transfer to Z
    STA z_imag
    LDA t_real
    STA z_real
    ; return
    RTS

; 16-Bit Multiplication routine
; Multiplies in_a and in_b
mult16:
    LDA #0
    STA mult_res
    STA mult_res+1

    LDX mult_in_a
    BEQ mult16_end
mult16_loop:
    CLC ; clear carry
    LDA mult_res
    ADC mult_in_b
    STA mult_res
    LDA mult_res+1
    ADC #0
    STA mult_res+1
    DEX
    BNE mult16_loop
mult16_end:
    rts