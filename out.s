# nullc rv32 code
.text
main:
li a0,3
sub a0, zero, a0
addi sp, sp, -4
sw a0, 0(sp)
li a0,3
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
li a7, 1
ecall
li a7, 10
ecall

