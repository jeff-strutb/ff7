# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B1F10 TakeWhirlsandGround
# WHAT IT DOES: Makes the picture of the ground at the place of the effect.
# HOW: Looks straight down on it. When the effect is turned round, the picture's place along z is
#      not negated.
# Entry: nothing. Exit: nothing.
.section .text.TakeWhirlsandGround, "ax", @progbits
.globl TakeWhirlsandGround
TakeWhirlsandGround:
    lui $v0, %hi(whirlsand_space)
    lhu $v0, %lo(whirlsand_space)($v0)
    lui $v1, %hi(D_801E3F06)
    lh $v1, %lo(D_801E3F06)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(D_801E3FFC)
    sh $v0, %lo(D_801E3FFC)($at)
    lui $at, %hi(ground_picture_place)
    sh $v0, %lo(ground_picture_place)($at)
    beq $v1, $zero, .L801B1F50
     nop
    lui $v0, %hi(D_801E3F28)
    lw $v0, %lo(D_801E3F28)($v0)
    j .L801B1F60
     nop
.L801B1F50:
    lui $v0, %hi(D_801E3F28)
    lw $v0, %lo(D_801E3F28)($v0)
    nop
    subu $v0, $zero, $v0
.L801B1F60:
    lui $at, %hi(D_801E4008)
    sw $v0, %lo(D_801E4008)($at)
    lui $a0, %hi(ground_picture_view)
    addiu $a0, $a0, %lo(ground_picture_view)
    lui $a1, %hi(ground_picture_place)
    addiu $a1, $a1, %lo(ground_picture_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ground_picture_area)
    addiu $a1, $a1, %lo(ground_picture_area)
    jal TakeWhirlsandGroundPicture
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
