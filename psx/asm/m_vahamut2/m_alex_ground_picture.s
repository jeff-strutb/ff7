# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B2A1C PrepareNeoBahamutGroundPictures
# WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
# HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
#      not negated.
# Entry: nothing. Exit: nothing.
.section .text.PrepareNeoBahamutGroundPictures, "ax", @progbits
.globl PrepareNeoBahamutGroundPictures
PrepareNeoBahamutGroundPictures:
    lui $v0, %hi(neo_bahamut_space)
    lhu $v0, %lo(neo_bahamut_space)($v0)
    lui $v1, %hi(D_801EEDD2)
    lh $v1, %lo(D_801EEDD2)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(D_801EF144)
    sh $v0, %lo(D_801EF144)($at)
    lui $at, %hi(ground_picture_place)
    sh $v0, %lo(ground_picture_place)($at)
    beq $v1, $zero, .L801B2A5C
     nop
    lui $v0, %hi(D_801EEDF4)
    lw $v0, %lo(D_801EEDF4)($v0)
    j .L801B2A6C
     nop
.L801B2A5C:
    lui $v0, %hi(D_801EEDF4)
    lw $v0, %lo(D_801EEDF4)($v0)
    nop
    subu $v0, $zero, $v0
.L801B2A6C:
    lui $at, %hi(D_801EF150)
    sw $v0, %lo(D_801EF150)($at)
    lui $a0, %hi(ground_picture_view)
    addiu $a0, $a0, %lo(ground_picture_view)
    lui $a1, %hi(ground_picture_place)
    addiu $a1, $a1, %lo(ground_picture_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ground_picture_area)
    addiu $a1, $a1, %lo(ground_picture_area)
    jal TakeNeoBahamutGroundPictures
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
