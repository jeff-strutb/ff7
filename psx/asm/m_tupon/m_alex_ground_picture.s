# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B4104 PrepareTyphonGroundPicture
# WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
# HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
#      not negated.
# Entry: nothing. Exit: nothing.
.section .text.PrepareTyphonGroundPicture, "ax", @progbits
.globl PrepareTyphonGroundPicture
PrepareTyphonGroundPicture:
    lui $v0, %hi(typhon_scene_matrix)
    lhu $v0, %lo(typhon_scene_matrix)($v0)
    lui $v1, %hi(D_801ED8DA)
    lh $v1, %lo(D_801ED8DA)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(D_801EDBB8)
    sh $v0, %lo(D_801EDBB8)($at)
    lui $at, %hi(ground_picture_place)
    sh $v0, %lo(ground_picture_place)($at)
    beq $v1, $zero, .L801B4144
     nop
    lui $v0, %hi(D_801ED8D4)
    lw $v0, %lo(D_801ED8D4)($v0)
    j .L801B4154
     nop
.L801B4144:
    lui $v0, %hi(D_801ED8D4)
    lw $v0, %lo(D_801ED8D4)($v0)
    nop
    subu $v0, $zero, $v0
.L801B4154:
    lui $at, %hi(D_801EDBC4)
    sw $v0, %lo(D_801EDBC4)($at)
    lui $a0, %hi(ground_picture_view)
    addiu $a0, $a0, %lo(ground_picture_view)
    lui $a1, %hi(ground_picture_place)
    addiu $a1, $a1, %lo(ground_picture_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ground_picture_area)
    addiu $a1, $a1, %lo(ground_picture_area)
    jal CopyTyphonGround
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
