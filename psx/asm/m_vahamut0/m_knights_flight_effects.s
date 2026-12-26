# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B2BDC DrawBahamutZeroBackdropSprite
# WHAT IT DOES: Puts a picture on the screen.
# HOW: Writes a sprite and the command that sets its texture page. The page is put into the list last, so it is run first.
# Entry: the picture, the order table, the place for the packets. Exit: the place behind the packets.
.section .text.DrawBahamutZeroBackdropSprite, "ax", @progbits
.globl DrawBahamutZeroBackdropSprite
DrawBahamutZeroBackdropSprite:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a2, $zero
    lui $v0, 0x400
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $v0, 0x0($s0)
    lw $v0, 0xC($s1)
    nop
    sw $v0, 0x4($s0)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x8($s0)
    lbu $v0, 0x4($s1)
    nop
    sb $v0, 0xC($s0)
    lbu $v0, 0x6($s1)
    addu $s3, $a1, $zero
    sb $v0, 0xD($s0)
    lhu $v0, 0x12($s1)
    addu $a0, $s3, $zero
    sh $v0, 0xE($s0)
    lw $v0, 0x8($s1)
    addu $a1, $s0, $zero
    jal AddPrim
     sw $v0, 0x10($s0)
    addiu $s2, $s0, 0x14
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    lhu $a3, 0x10($s1)
    ori $a2, $zero, 0x1
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s3, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    addiu $v0, $s0, 0x20
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
