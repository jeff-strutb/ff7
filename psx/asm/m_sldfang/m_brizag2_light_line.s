# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B0650 DrawFangLine
# WHAT IT DOES: Draws a straight half clear line between two places in one colour. Nothing here is known to call it.
# HOW: Projects both ends with the camera's matrix. The depth of the first gives the place in the order.
# Entry: the two places, the colour as a word. Exit: the packet pointer moves on.
.section .text.DrawFangLine, "ax", @progbits
.globl DrawFangLine
DrawFangLine:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a2, $sp, 0x10
    addiu $s1, $sp, 0x14
    lui $s0, %hi(fang_packet_pointer)
    lw $s0, %lo(fang_packet_pointer)($s0)
    addu $a3, $s1, $zero
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x10
    addiu $a2, $sp, 0x10
    addu $a3, $s1, $zero
    jal RotTransPers
     addu $s1, $v0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x52
    sra $s1, $s1, 2
    sll $s1, $s1, 2
    lui $a1, 0xFF00
    sw $s3, 0x4($s0)
    sw $s3, 0xC($s0)
    sb $v0, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $s1, $s1, $v0
    lw $v0, 0x70($s1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x70($s1)
    addiu $s0, $s0, 0x14
    lui $at, %hi(fang_packet_pointer)
    sw $s0, %lo(fang_packet_pointer)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x70($s1)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
