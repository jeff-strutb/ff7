# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B3AB4 CheckSlopeCeiling
# WHAT IT DOES: Lets the rider hit the ceiling of the cave on the second course.
# HOW: He gets step 11, and his movement goes downwards, with at least 64 pixels per frame.
# Entry: nothing. Exit: the rider's step and movement.
.section .text.CheckSlopeCeiling, "ax", @progbits
.globl CheckSlopeCeiling
CheckSlopeCeiling:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_800DDE9C)
    lw $v1, %lo(D_800DDE9C)($v1)
    ori $v0, $zero, 0xB
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800DDE70)
    sh $v0, %lo(D_800DDE70)($at)
    bgez $v1, .L800B3ADC
     lui $v0, 0x3
    subu $v1, $zero, $v1
.L800B3ADC:
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B3AF0
     ori $a0, $zero, 0x2
    lui $v1, 0x4
.L800B3AF0:
    lui $at, %hi(D_800DDE9C)
    sw $v1, %lo(D_800DDE9C)($at)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
