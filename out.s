# nullc rv32 code
.text
_start:
jal ra, main
li a7, 10
ecall
fib:
addi sp, sp, -16
sw ra, 12(sp)
sw s0, 8(sp)
addi s0, sp, 16
sw a0, -12(s0)
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,1
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
seqz a0, a0
bnez a0, or_end_1
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,0
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
seqz a0, a0
or_end_1:
snez a0,a0
beqz a0, else_0
li a0,1
j ret_fib
j endif_0
else_0:
endif_0:
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,1
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
addi sp, sp, -4
sw a0, 0(sp)
lw a0, 0(sp)
addi sp, sp, 4
jal ra, fib
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,2
lw t1, 0(sp)
addi sp, sp, 4
sub a0, t1, a0
addi sp, sp, -4
sw a0, 0(sp)
lw a0, 0(sp)
addi sp, sp, 4
jal ra, fib
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
j ret_fib
ret_fib:
lw ra, -4(s0)
lw t0, -8(s0)
mv sp, s0
mv s0, t0
ret
main:
addi sp, sp, -16
sw ra, 12(sp)
sw s0, 8(sp)
addi s0, sp, 16
li a0,0
sw a0, -12(s0)
while_2:
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,5
lw t1, 0(sp)
addi sp, sp, 4
slt a0, t1, a0
beqz a0, endwhile_2
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, 0(sp)
addi sp, sp, 4
jal ra, fib
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
li a0,1
lw t1, 0(sp)
addi sp, sp, 4
add a0, t1, a0
sw a0, -12(s0)
j while_2
endwhile_2:
li a0,0
j ret_main
ret_main:
lw ra, -4(s0)
lw t0, -8(s0)
mv sp, s0
mv s0, t0
ret

