# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B1258 GetTifaBonePoint
# WHAT IT DOES: Gives the place in the battle of a point on a part of an actor.
# HOW: The part's matrix already has the camera in it. The camera's place is taken off and its turn is undone.
# Entry: the part's matrix, the point on the part, where the place goes. Exit: the place.
.section .text.GetTifaBonePoint, "ax", @progbits
.globl GetTifaBonePoint
GetTifaBonePoint:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x64($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a2, $zero
    lui $a0, %hi(D_800FA650)
    addiu $a0, $a0, %lo(D_800FA650)
    sw $ra, 0x68($sp)
    sw $s0, 0x58($sp)
    lhu $v0, 0x14($s2)
    lhu $v1, 0x0($a0)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s2)
    lui $v1, %hi(D_800FA654)
    lhu $v1, %lo(D_800FA654)($v1)
    addiu $s0, $sp, 0x18
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x1C($s2)
    lui $v1, %hi(D_800FA658)
    lhu $v1, %lo(D_800FA658)($v1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addiu $s0, $sp, 0x38
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
