# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_riva 801B122C PlaceLeviathanBillboard
# WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
# HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
# Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
.section .text.PlaceLeviathanBillboard, "ax", @progbits
.globl PlaceLeviathanBillboard
PlaceLeviathanBillboard:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(leviathan_view_matrix)
    addiu $s0, $s0, %lo(leviathan_view_matrix)
    addu $a0, $s0, $zero
    sw $s3, 0x34($sp)
    lui $s3, %hi(leviathan_billboard_matrix)
    addiu $s3, $s3, %lo(leviathan_billboard_matrix)
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x38($sp)
    lui $at, %hi(D_801F3528)
    sh $a1, %lo(D_801F3528)($at)
    lui $at, %hi(D_801F3520)
    sh $a1, %lo(D_801F3520)($at)
    jal SetRotMatrix
     sh $a1, 0x0($s3)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s3, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s2, $zero, .L801B1314
     addu $a0, $s0, $zero
    jal func_8003A08C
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
    lui $v0, %hi(D_801F3530)
    lw $v0, %lo(D_801F3530)($v0)
    lui $v1, %hi(D_801F3534)
    lw $v1, %lo(D_801F3534)($v1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_801F3530)
    sw $a0, %lo(D_801F3530)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F3534)
    sw $v0, %lo(D_801F3534)($at)
.L801B1314:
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

# @routine m_riva 801B1348 PlaceLeviathanSprite
# WHAT IT DOES: Sets the place of a matrix for a picture that faces the camera at a point.
# HOW: The point goes through the camera. It can be moved along the line to the camera, so that the picture stands
#      in front of what is there. The turn and scale of the matrix stay.
# Entry: the point, how far to move it (less than 0 is nearer), the matrix. Exit: the matrix.
.section .text.PlaceLeviathanSprite, "ax", @progbits
.globl PlaceLeviathanSprite
PlaceLeviathanSprite:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(leviathan_view_matrix)
    addiu $s0, $s0, %lo(leviathan_view_matrix)
    sw $ra, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s2, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s3, $zero, .L801B1408
     addu $a0, $s0, $zero
    jal func_8003A08C
     addiu $a1, $sp, 0x10
    lw $v0, 0x10($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x14($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x14($s2)
    lw $v0, 0x14($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x18($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x18($s2)
    lw $v0, 0x18($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x1C($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s2)
.L801B1408:
    addu $v0, $s2, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
