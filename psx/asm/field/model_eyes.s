# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B1C7C ModelFaceSet
# WHAT IT DOES: Effect 0: gives a model other eyes and another mouth.
# HOW: The tables name the pictures of each model's looks. They are sent to the model's own place in video memory:
#      the two eyes side by side, four models to a row, the mouths below them, eight to a row. Models from 33 on
#      have no place.
# Entry: the model, four bytes: the look of the first eye, of the second, of the mouth, the model's number. Exit: 1.
.section .text.ModelFaceSet, "ax", @progbits
.globl ModelFaceSet
ModelFaceSet:
    addiu $sp, $sp, -0x40
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lbu $s2, 0x3($s3)
    nop
    slti $v0, $s2, 0x21
    beq $v0, $zero, .L800B1E0C
     addu $s4, $a0, $zero
    addu $s1, $s2, $zero
    lui $s7, %hi(model_eye_pictures)
    addiu $s7, $s7, %lo(model_eye_pictures)
    lbu $v1, 0x15($s4)
    lbu $a1, 0x0($s3)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $s7
    addu $v0, $v0, $a1
    lui $v1, %hi(model_pictures)
    lw $v1, %lo(model_pictures)($v1)
    lbu $v0, 0x0($v0)
    lw $a0, 0x8($v1)
    sll $v0, $v0, 9
    addu $v1, $v1, $a0
    bgez $s2, .L800B1D04
     addu $a1, $v1, $v0
    addiu $s1, $s2, 0x3
.L800B1D04:
    addiu $a0, $sp, 0x10
    sra $s1, $s1, 2
    sll $s0, $s1, 2
    subu $s0, $s2, $s0
    sll $s0, $s0, 4
    addiu $v0, $s0, 0x300
    sll $s1, $s1, 5
    addiu $s1, $s1, 0x100
    ori $s6, $zero, 0x8
    ori $s5, $zero, 0x20
    sh $v0, 0x10($sp)
    sh $s1, 0x12($sp)
    sh $s6, 0x14($sp)
    jal LoadImage
     sh $s5, 0x16($sp)
    addiu $a0, $sp, 0x10
    addiu $s0, $s0, 0x308
    lbu $v1, 0x15($s4)
    lbu $a1, 0x1($s3)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $s7
    addu $v0, $v0, $a1
    lui $v1, %hi(model_pictures)
    lw $v1, %lo(model_pictures)($v1)
    lbu $a1, 0x0($v0)
    lw $a2, 0x8($v1)
    sll $a1, $a1, 9
    sh $s0, 0x10($sp)
    sh $s1, 0x12($sp)
    sh $s6, 0x14($sp)
    sh $s5, 0x16($sp)
    addu $v1, $v1, $a2
    jal LoadImage
     addu $a1, $v1, $a1
    addu $a2, $s2, $zero
    lui $a0, %hi(model_mouth_pictures)
    addiu $a0, $a0, %lo(model_mouth_pictures)
    lbu $v1, 0x15($s4)
    lbu $a1, 0x2($s3)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    addu $v0, $v0, $a1
    lui $v1, %hi(model_pictures)
    lw $v1, %lo(model_pictures)($v1)
    lbu $v0, 0x0($v0)
    lw $a0, 0x8($v1)
    sll $v0, $v0, 9
    addu $v1, $v1, $a0
    bgez $s2, .L800B1DD8
     addu $a1, $v1, $v0
    addiu $a2, $s2, 0x7
.L800B1DD8:
    sra $v1, $a2, 3
    sll $v0, $v1, 3
    subu $v0, $s2, $v0
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x300
    sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    sll $v0, $v1, 5
    addiu $v0, $v0, 0x1A0
    sh $v0, 0x12($sp)
    sh $s6, 0x14($sp)
    jal LoadImage
     sh $s5, 0x16($sp)
.L800B1E0C:
    ori $v0, $zero, 0x1
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
