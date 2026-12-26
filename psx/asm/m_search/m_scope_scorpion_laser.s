# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_search 801B008C SetSearchBillboardMatrix
# WHAT IT DOES: Sets the view for something flat that faces the camera, turned and with a size. Nothing known reaches it.
# HOW: Multiplies the size, the camera's matrix and the turn into one matrix. The camera's own place, set first, is replaced by 0 at
#      the end. The first argument and 16 bytes of the stack are never used.
# Entry: a number that is not used, the turn, the size with 0x1000 as 1. Exit: the matrix is loaded.
.section .text.SetSearchBillboardMatrix, "ax", @progbits
.globl SetSearchBillboardMatrix
SetSearchBillboardMatrix:
    addiu $sp, $sp, -0x78
    sw $s3, 0x6C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x70($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    sw $a0, 0x38($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x3C($sp)
    sw $v1, 0x40($sp)
    sw $a0, 0x44($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x48($sp)
    sw $v1, 0x4C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $s1, $a2, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s2, $sp, 0x30
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    sh $s1, 0x40($sp)
    sh $s1, 0x38($sp)
    jal MulMatrix
     sh $s1, 0x30($sp)
    addu $a0, $s3, $zero
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s2, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lw $ra, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
