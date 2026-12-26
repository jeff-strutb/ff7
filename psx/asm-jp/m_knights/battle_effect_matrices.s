# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B0070 SetKnightsSpriteMatrix
# WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
# HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
# Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
.section .text.SetKnightsSpriteMatrix, "ax", @progbits
.globl SetKnightsSpriteMatrix
SetKnightsSpriteMatrix:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    addu $a0, $s0, $zero
    sw $s3, 0x34($sp)
    lui $s3, %hi(knights_place_matrix)
    addiu $s3, $s3, %lo(knights_place_matrix)
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x38($sp)
    lui $at, %hi(D_801EC484)
    sh $a1, %lo(D_801EC484)($at)
    lui $at, %hi(D_801EC47C)
    sh $a1, %lo(D_801EC47C)($at)
    jal SetRotMatrix
     sh $a1, 0x0($s3)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s3, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s2, $zero, .L801B0158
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
    lui $v0, %hi(D_801EC48C)
    lw $v0, %lo(D_801EC48C)($v0)
    lui $v1, %hi(D_801EC490)
    lw $v1, %lo(D_801EC490)($v1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_801EC48C)
    sw $a0, %lo(D_801EC48C)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801EC490)
    sw $v0, %lo(D_801EC490)($at)
.L801B0158:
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

# @routine m_knights 801B018C GetKnightsTargetPartPlace
# WHAT IT DOES: Gives the place in the battle of a part of a unit.
# HOW: The parts are kept as the camera sees them, so the camera's place and turn are taken off again.
# Entry: the unit, the part, where the place goes. Exit: nothing.
.section .text.GetKnightsTargetPartPlace, "ax", @progbits
.globl GetKnightsTargetPartPlace
GetKnightsTargetPartPlace:
    addiu $sp, $sp, -0x38
    sw $s0, 0x30($sp)
    addu $s0, $a2, $zero
    sll $a2, $a1, 1
    addu $a2, $a2, $a1
    sll $a2, $a2, 2
    addu $a2, $a2, $a1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $a0, %hi(D_801EE9C0)
    addiu $a0, $a0, %lo(D_801EE9C0)
    sw $ra, 0x34($sp)
    lui $at, %hi(D_80151E68)
    addiu $at, $at, %lo(D_80151E68)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lhu $a1, 0x0($a0)
    nop
    subu $v0, $v0, $a1
    sh $v0, 0x0($s0)
    lui $at, %hi(D_80151E6C)
    addiu $at, $at, %lo(D_80151E6C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a1, %hi(D_801EE9C4)
    lhu $a1, %lo(D_801EE9C4)($a1)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $a1
    sh $v0, 0x2($s0)
    lui $at, %hi(D_80151E70)
    addiu $at, $at, %lo(D_80151E70)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_801EE9C8)
    lhu $v1, %lo(D_801EE9C8)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_knights 801B0264 GetKnightPartPlace
# WHAT IT DOES: Gives the place in the battle that a matrix as seen by the camera stands for.
# HOW: As GetActorBonePosition, for any matrix.
# Entry: the matrix, where the place goes. Exit: nothing.
.section .text.GetKnightPartPlace, "ax", @progbits
.globl GetKnightPartPlace
GetKnightPartPlace:
    addiu $sp, $sp, -0x38
    addu $a2, $a0, $zero
    lui $a0, %hi(D_801EE9C0)
    addiu $a0, $a0, %lo(D_801EE9C0)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    lhu $v0, 0x14($a2)
    lhu $v1, 0x0($a0)
    addu $s0, $a1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x18($a2)
    lui $v1, %hi(D_801EE9C4)
    lhu $v1, %lo(D_801EE9C4)($v1)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x1C($a2)
    lui $v1, %hi(D_801EE9C8)
    lhu $v1, %lo(D_801EE9C8)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
