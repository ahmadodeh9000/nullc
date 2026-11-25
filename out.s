# nullc rv32 code
.text
main:
li a0,7
addi sp, sp, -4
sw a0, 0(sp)
li a0,3
lw t1, 0(sp)
addi sp, sp, 4
div a0, t1, a0
li a7, 1
ecall
li a7, 10
ecall

