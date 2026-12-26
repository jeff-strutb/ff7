# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C07D8 ModelTexturesSend
# WHAT IT DOES: Sends the pictures of a model file to video memory.
# HOW: Each entry has its place and size, and the place of its data in the file.
# Entry: the file's picture part. Exit: nothing.
.section .text.ModelTexturesSend, "ax", @progbits
.globl ModelTexturesSend
ModelTexturesSend:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s0, 0x20($sp)
    lbu $s3, 0x4($s2)
    nop
    beq $s3, $zero, .L800C0858
     addiu $v0, $s2, 0x8
    addu $s0, $v0, $zero
.L800C080C:
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x12($sp)
    lhu $v0, 0x0($s0)
    addiu $s1, $s1, 0x1
    sh $v0, 0x14($sp)
    lhu $v0, 0x2($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x16($sp)
    lw $a1, 0x8($s0)
    addiu $s0, $s0, 0xC
    jal LoadImage
     addu $a1, $s2, $a1
    sltu $v0, $s1, $s3
    bne $v0, $zero, .L800C080C
     nop
.L800C0858:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
