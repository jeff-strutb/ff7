# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma2 801B008C TakeMagma2Drop
# WHAT IT DOES: Finds a free place for a drop and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
.section .text.TakeMagma2Drop, "ax", @progbits
.globl TakeMagma2Drop
TakeMagma2Drop:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(magma2_drops)
    addiu $a1, $a1, %lo(magma2_drops)
    sll $v0, $a0, 16
.L801B00A0:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(magma2_drops)
    addiu $at, $at, %lo(magma2_drops)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B00F4
     addiu $v0, $a0, 0x1
    lui $at, %hi(magma2_drops)
    addiu $at, $at, %lo(magma2_drops)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801C8D0E)
    addiu $at, $at, %lo(D_801C8D0E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0110
     addu $v0, $v1, $a1
.L801B00F4:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B00A0
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B0110:
    jr $ra
     nop
