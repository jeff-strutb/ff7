# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B0E20 EaseDeadSephirothProgress
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseDeadSephirothProgress, "ax", @progbits
.globl EaseDeadSephirothProgress
EaseDeadSephirothProgress:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s1, 0x24($sp)
    blez $s2, .L801B0E80
     sw $s0, 0x20($sp)
    sra $s1, $s2, 8
    blez $s1, .L801B0ED0
     addu $s0, $zero, $zero
.L801B0E50:
    bgez $a0, .L801B0E5C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0E5C:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0E50
     nop
    j .L801B0ED4
     andi $v0, $s2, 0xFF
.L801B0E80:
    bgez $s2, .L801B0EF8
     addu $v0, $a0, $zero
    subu $s2, $zero, $s2
    sra $s1, $s2, 8
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    blez $s1, .L801B0ECC
     addu $s0, $zero, $zero
.L801B0EA0:
    bgez $a0, .L801B0EAC
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0EAC:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0EA0
     nop
    ori $v0, $zero, 0x1000
.L801B0ECC:
    subu $a0, $v0, $a0
.L801B0ED0:
    andi $v0, $s2, 0xFF
.L801B0ED4:
    addiu $s1, $v0, 0x1
    mult $a0, $s1
    mflo $v0
    ori $v1, $zero, 0x100
    subu $v1, $v1, $s1
    mult $s3, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
.L801B0EF8:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
