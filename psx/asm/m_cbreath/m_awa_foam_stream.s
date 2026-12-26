# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cbreath 801B0148 NewSnowBreathFlake
# WHAT IT DOES: Finds a free place for a flake and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the flake with its age set to 0, or NULL when all are used.
.section .text.NewSnowBreathFlake, "ax", @progbits
.globl NewSnowBreathFlake
NewSnowBreathFlake:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(snow_flakes)
    addiu $a1, $a1, %lo(snow_flakes)
    sll $v0, $a0, 16
.L801B015C:
    sra $v1, $v0, 13
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B01A4
     addiu $v0, $a0, 0x1
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B01C0
     addu $v0, $v1, $a1
.L801B01A4:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B015C
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B01C0:
    jr $ra
     nop
