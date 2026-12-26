# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine statmenu 801D0964 DrawStatusMateriaSlotsLow
# WHAT IT DOES: Draws the slots of a weapon or an armor with the materia in them.
# HOW: Links first, then each materia as a half clear ball in its colour, with the slot under it.
# Entry: the place, the eight slots, the eight materia. Exit: nothing.
.section .text.DrawStatusMateriaSlotsLow, "ax", @progbits
.globl DrawStatusMateriaSlotsLow
DrawStatusMateriaSlotsLow:
    addiu $sp, $sp, -0x58
    sw $fp, 0x50($sp)
    addu $fp, $a0, $zero
    sw $s7, 0x4C($sp)
    addu $s7, $a1, $zero
    sw $s4, 0x40($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x38($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x44($sp)
    ori $s5, $zero, 0x3
    sw $s3, 0x3C($sp)
    ori $s3, $zero, 0x10
    sw $s1, 0x34($sp)
    addu $s1, $fp, $zero
    sw $s0, 0x30($sp)
    addu $s0, $s4, $zero
    sw $ra, 0x54($sp)
    sw $s6, 0x48($sp)
    sw $a3, 0x28($sp)
.L801D09B4:
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L801D0A08
     nop
    beq $v1, $s5, .L801D09D4
     ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0A08
     nop
.L801D09D4:
    addiu $a0, $s1, -0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s7, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0A08:
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D09B4
     addiu $s0, $s0, 0x1
    addu $s2, $zero, $zero
    sll $s5, $s7, 16
    ori $s3, $zero, 0x10
    ori $s6, $zero, 0x1
    addu $s0, $fp, $zero
    addu $s1, $s4, $zero
    lw $s4, 0x28($sp)
.L801D0A38:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801D0ADC
     ori $v0, $zero, 0xFF
    lbu $a0, 0x0($s4)
    nop
    beq $a0, $v0, .L801D0A90
     nop
    jal GetMateriaColour
     nop
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $s6, 0x1C($sp)
.L801D0A90:
    lbu $v0, 0x0($s1)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L801D0AB8
     sll $a0, $s0, 16
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x80
    j .L801D0AC8
     ori $a3, $zero, 0x30
.L801D0AB8:
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x20
.L801D0AC8:
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $s6, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0ADC:
    addiu $s0, $s0, 0x10
    addiu $s1, $s1, 0x1
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D0A38
     addiu $s4, $s4, 0x4
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x20
    addiu $v0, $fp, -0x2
    sh $v0, 0x20($sp)
    ori $v0, $zero, 0x80
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xB
    sh $s7, 0x22($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
