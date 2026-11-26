# nullc rv32 code
.text
main:
mv s0, sp
addi sp, sp, -8
li a0,10
sw a0, -4(s0)
lw a0, -4(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,2
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
addi sp, sp, -4
sw a0, 0(sp)
li a0,10
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
sw a0, -8(s0)
lw a0, -8(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,2
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
seqz a0, a0
beqz a0, else_0
li a0,100
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
j endif_0
else_0:
li a0,100
sub a0, zero, a0
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
endif_0:
li a7, 10
ecall

