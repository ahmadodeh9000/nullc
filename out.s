# nullC rv32 code
.data
.text
_start:
jal ra, main
li a7, 10
ecall
swap:
addi sp, sp, -16
sw ra, 12(sp)
sw s0, 8(sp)
addi s0, sp, 16
sw a0, -12(s0)
sw a1, -16(s0)
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -12(s0)
lw a0, 0(a0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -16(s0)
lw a0, 0(a0)
lw t1, 0(sp)
addi sp, sp, 4
xor a0, t1, a0
lw t1, 0(sp)
addi sp, sp, 4
sw a0, 0(t1)
lw a0, -16(s0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -16(s0)
lw a0, 0(a0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -12(s0)
lw a0, 0(a0)
lw t1, 0(sp)
addi sp, sp, 4
xor a0, t1, a0
lw t1, 0(sp)
addi sp, sp, 4
sw a0, 0(t1)
lw a0, -12(s0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -12(s0)
lw a0, 0(a0)
addi sp, sp, -4
sw a0, 0(sp)
lw a0, -16(s0)
lw a0, 0(a0)
lw t1, 0(sp)
addi sp, sp, 4
xor a0, t1, a0
lw t1, 0(sp)
addi sp, sp, 4
sw a0, 0(t1)
li a0,0
j ret_swap
ret_swap:
lw ra, -4(s0)
lw t0, -8(s0)
mv sp, s0
mv s0, t0
ret
main:
addi sp, sp, -32
sw ra, 28(sp)
sw s0, 24(sp)
addi s0, sp, 32
li a0,10
sw a0, -12(s0)
li a0,20
sw a0, -16(s0)
lw a0, -12(s0)
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
lw a0, -16(s0)
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
addi a0, s0, -12
addi sp, sp, -4
sw a0, 0(sp)
addi a0, s0, -16
addi sp, sp, -4
sw a0, 0(sp)
lw a1, 0(sp)
addi sp, sp, 4
lw a0, 0(sp)
addi sp, sp, 4
jal ra, swap
sw a0, -20(s0)
lw a0, -12(s0)
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
lw a0, -16(s0)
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

