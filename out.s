# nullc rv32 code
.text
main:
li a0,2
addi sp, sp, -4
sw a0, 0(sp)
li a0,3
lw t1, 0(sp)
addi sp, sp, 4
mul a0, t1, a0
addi sp, sp, -4
sw a0, 0(sp)
li a0,4
addi sp, sp, -4
sw a0, 0(sp)
li a0,5
lw t1, 0(sp)
addi sp, sp, 4
mul a0, t1, a0
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
li a7, 1
ecall
li a7, 10
ecall

