# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debucho 801B0068 SetFatChocoboSpriteMatrix
# WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
# HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
# Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
.section .text.SetFatChocoboSpriteMatrix, "ax", @progbits
.globl SetFatChocoboSpriteMatrix
SetFatChocoboSpriteMatrix:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(fat_chocobo_view)
    addiu $s0, $s0, %lo(fat_chocobo_view)
    addu $a0, $s0, $zero
    sw $s3, 0x34($sp)
    lui $s3, %hi(fat_chocobo_billboard_matrix)
    addiu $s3, $s3, %lo(fat_chocobo_billboard_matrix)
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x38($sp)
    lui $at, %hi(D_801C4068)
    sh $a1, %lo(D_801C4068)($at)
    lui $at, %hi(D_801C4060)
    sh $a1, %lo(D_801C4060)($at)
    jal SetRotMatrix
     sh $a1, 0x0($s3)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s3, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s2, $zero, .L801B0150
     addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x10
    lw $v0, 0x10($sp)
    nop
    mult $s2, $v0
    mflo $v1
    lw $v0, 0x14($sp)
    nop
    mult $s2, $v0
    mflo $a0
    lw $v0, 0x18($sp)
    nop
    mult $s2, $v0
    sra $v1, $v1, 12
    lw $v0, 0x14($s3)
    sra $a0, $a0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x14($s3)
    lui $v0, %hi(D_801C4070)
    lw $v0, %lo(D_801C4070)($v0)
    lui $v1, %hi(D_801C4074)
    lw $v1, %lo(D_801C4074)($v1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_801C4070)
    sw $a0, %lo(D_801C4070)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801C4074)
    sw $v0, %lo(D_801C4074)($at)
.L801B0150:
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addu $v0, $s3, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
