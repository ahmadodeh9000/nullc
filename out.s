# nullc rv32 code
.text
main:
li a0,42
addi sp, sp, -4
sw a0, 0(sp)
li a0,313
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

