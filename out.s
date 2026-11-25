# nullc rv32 code
.text
main:
mv s0, sp
addi sp, sp, -12
li a0,10
sw a0, -4(s0)
li a0,20
sw a0, -8(s0)
li a0,23
sw a0, -12(s0)
lw a0, -4(s0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -8(s0)
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -12(s0)
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
li a7, 10
ecall

