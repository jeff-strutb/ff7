# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_riva 801B00A4 EaseLeviathanProgress
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseLeviathanProgress, "ax", @progbits
.globl EaseLeviathanProgress
EaseLeviathanProgress:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s1, 0x24($sp)
    blez $s2, .L801B0104
     sw $s0, 0x20($sp)
    sra $s1, $s2, 8
    blez $s1, .L801B014C
     addu $s0, $zero, $zero
.L801B00D4:
    bgez $a0, .L801B00E0
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B00E0:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B00D4
     nop
    j .L801B0150
     andi $v0, $s2, 0xFF
.L801B0104:
    subu $s2, $zero, $s2
    sra $s1, $s2, 8
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    blez $s1, .L801B0148
     addu $s0, $zero, $zero
.L801B011C:
    bgez $a0, .L801B0128
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0128:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B011C
     nop
    ori $v0, $zero, 0x1000
.L801B0148:
    subu $a0, $v0, $a0
.L801B014C:
    andi $v0, $s2, 0xFF
.L801B0150:
    addiu $s1, $v0, 0x1
    mult $a0, $s1
    mflo $v0
    ori $v1, $zero, 0x100
    subu $v1, $v1, $s1
    mult $s3, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
