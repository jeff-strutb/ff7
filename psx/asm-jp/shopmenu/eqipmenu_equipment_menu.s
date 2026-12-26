# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine shopmenu 801D0C60 DrawShopMateriaSlotsLow
# WHAT IT DOES: Draws the materia slots of a weapon or an armor.
# HOW: The links lie over the slots, so they are drawn first. Slots 3 and 7 are the right ends of a
#      pair. Slots from 5 up have the look of equipment that lets materia grow.
# Entry: the place and the eight slots. Exit: nothing.
.section .text.DrawShopMateriaSlotsLow, "ax", @progbits
.globl DrawShopMateriaSlotsLow
DrawShopMateriaSlotsLow:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s4, 0x38($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x30($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x3C($sp)
    ori $s5, $zero, 0x3
    sw $s3, 0x34($sp)
    ori $s3, $zero, 0x10
    sw $s1, 0x2C($sp)
    addu $s1, $s7, $zero
    sw $s0, 0x28($sp)
    addu $s0, $s4, $zero
    sw $ra, 0x48($sp)
.L801D0CA8:
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L801D0CFC
     nop
    beq $v1, $s5, .L801D0CC8
     ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0CFC
     nop
.L801D0CC8:
    addiu $a0, $s1, -0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s6, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0CFC:
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D0CA8
     addiu $s0, $s0, 0x1
    sll $s3, $s6, 16
    ori $s2, $zero, 0x10
    ori $s5, $zero, 0x1
    addu $s1, $s7, $zero
    addu $s0, $s4, $zero
.L801D0D24:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801D0D74
     sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L801D0D50
     sll $a0, $s1, 16
    sra $a0, $a0, 16
    sra $a1, $s3, 16
    ori $a2, $zero, 0x80
    j .L801D0D60
     ori $a3, $zero, 0x30
.L801D0D50:
    sra $a0, $a0, 16
    sra $a1, $s3, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x20
.L801D0D60:
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s5, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0D74:
    addiu $s0, $s0, 0x1
    addiu $v0, $s4, 0x8
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801D0D24
     addiu $s1, $s1, 0x10
    addiu $a0, $sp, 0x20
    addiu $v0, $s7, -0x2
    sh $v0, 0x20($sp)
    ori $v0, $zero, 0x80
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xB
    sh $s6, 0x22($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
