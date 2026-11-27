# nullc rv32 code
.text
main:
mv s0, sp
addi sp, sp, -4
li a0,0
sw a0, -4(s0)
while_0:
lw a0, -4(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,10
lw t1, 0(sp)
addi sp, sp, 4
slt a0, t1, a0
beqz a0, endwhile_0
lw a0, -4(s0)
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
lw a0, -4(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,1
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
sw a0, -4(s0)
j while_0
endwhile_0:
li a7, 10
ecall

