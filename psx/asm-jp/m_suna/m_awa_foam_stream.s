# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_suna 801B0160 TakeSandGrain
# WHAT IT DOES: Finds a free place for a grain of sand and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the grain with its age set to 0, or NULL when all are used.
.section .text.TakeSandGrain, "ax", @progbits
.globl TakeSandGrain
TakeSandGrain:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(sand_grains)
    addiu $a1, $a1, %lo(sand_grains)
    sll $v0, $a0, 16
.L801B0174:
    sra $v1, $v0, 13
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B01BC
     addiu $v0, $a0, 0x1
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B01D8
     addu $v0, $v1, $a1
.L801B01BC:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0174
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B01D8:
    jr $ra
     nop
