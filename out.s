# nullC rv32 code
.data
.text
_start:
jal ra, main
li a7, 10
ecall
main:
addi sp, sp, -16
sw ra, 12(sp)
sw s0, 8(sp)
addi s0, sp, 16
li a0,10
sw a0, -12(s0)
addi a0, s0, -12
sw a0, -16(s0)
li a0,20
sw a0, -12(s0)
lw a0, -16(s0)
lw a0, 0(a0)
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
ret_main:
lw ra, -4(s0)
lw t0, -8(s0)
mv sp, s0
mv s0, t0
ret

