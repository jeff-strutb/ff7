# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B75D8 PrepareKjataGroundPicture
# WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
# HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
#      not negated.
# Entry: nothing. Exit: nothing.
.section .text.PrepareKjataGroundPicture, "ax", @progbits
.globl PrepareKjataGroundPicture
PrepareKjataGroundPicture:
    lui $v0, %hi(summon_space)
    lhu $v0, %lo(summon_space)($v0)
    lui $v1, %hi(D_801EFCAA)
    lh $v1, %lo(D_801EFCAA)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(D_801F0364)
    sh $v0, %lo(D_801F0364)($at)
    lui $at, %hi(ground_picture_place)
    sh $v0, %lo(ground_picture_place)($at)
    beq $v1, $zero, .L801B7618
     nop
    lui $v0, %hi(D_801EFCA4)
    lw $v0, %lo(D_801EFCA4)($v0)
    j .L801B7628
     nop
.L801B7618:
    lui $v0, %hi(D_801EFCA4)
    lw $v0, %lo(D_801EFCA4)($v0)
    nop
    subu $v0, $zero, $v0
.L801B7628:
    lui $at, %hi(D_801F0370)
    sw $v0, %lo(D_801F0370)($at)
    lui $a0, %hi(ground_picture_view)
    addiu $a0, $a0, %lo(ground_picture_view)
    lui $a1, %hi(ground_picture_place)
    addiu $a1, $a1, %lo(ground_picture_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ground_picture_area)
    addiu $a1, $a1, %lo(ground_picture_area)
    jal DrawKjataGroundPicture
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
