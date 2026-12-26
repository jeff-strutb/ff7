# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss2 801B008C SetSuperNovaPictureMatrix
# WHAT IT DOES: Sets the matrix for one of the pictures and shells in the sky from a place, a turn and a size.
# HOW: The place is in front of the camera, so the matrix of the camera is not used. All three axes get the same size.
# Entry: the place, the turn, the size (0x1000 is 1). Exit: the address of the matrix; it is the present matrix as well.
.section .text.SetSuperNovaPictureMatrix, "ax", @progbits
.globl SetSuperNovaPictureMatrix
SetSuperNovaPictureMatrix:
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    addu $a0, $a1, $zero
    sw $s1, 0x24($sp)
    lui $s1, %hi(super_nova_picture_matrix)
    addiu $s1, $s1, %lo(super_nova_picture_matrix)
    addu $a1, $s1, $zero
    sw $s0, 0x20($sp)
    sw $ra, 0x2C($sp)
    jal RotMatrixYXZ
     addu $s0, $a2, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sw $s0, 0x18($sp)
    sw $s0, 0x14($sp)
    jal ScaleMatrix
     sw $s0, 0x10($sp)
    lh $v0, 0x0($s2)
    nop
    lui $at, %hi(D_801CD70C)
    sw $v0, %lo(D_801CD70C)($at)
    lh $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801CD710)
    sw $v0, %lo(D_801CD710)($at)
    lh $v0, 0x4($s2)
    nop
    lui $at, %hi(D_801CD714)
    sw $v0, %lo(D_801CD714)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $v0, $s1, $zero
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
