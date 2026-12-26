# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B02D8 GetBahamutZeroScenePlace
# WHAT IT DOES: Gives the place of an actor or of one of its parts, as a matrix sees it.
# HOW: Takes the matrix's own place off and turns the rest back.
# Entry: the actor, its part or -1 for the actor itself, the matrix, where the place goes. Exit: the place.
.section .text.GetBahamutZeroScenePlace, "ax", @progbits
.globl GetBahamutZeroScenePlace
GetBahamutZeroScenePlace:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a3, $zero
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801B0308
     sw $ra, 0x38($sp)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    j .L801B036C
     nop
.L801B0308:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x2($s0)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x4($s0)
.L801B036C:
    lhu $v0, 0x0($s0)
    lhu $v1, 0x14($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s1)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x1C($a0)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
