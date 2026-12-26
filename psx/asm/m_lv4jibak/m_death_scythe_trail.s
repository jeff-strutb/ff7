# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv4jibak 801B115C DrawLevel4SuicideLine
# WHAT IT DOES: Draws a line between two points in the battle. Nothing is known to call it.
# HOW: Half clear and of one colour. The depth of the first point gives its place in the order.
# Entry: the working memory, the two points, the colour. Exit: the packet pointer moves on.
.section .text.DrawLevel4SuicideLine, "ax", @progbits
.globl DrawLevel4SuicideLine
DrawLevel4SuicideLine:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     sw $s2, 0x18($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s2, $s3, 0x4
    addu $a2, $s2, $zero
    addiu $s1, $s3, 0xC
    lui $s0, %hi(level4_suicide_packet_pointer)
    lw $s0, %lo(level4_suicide_packet_pointer)($s0)
    addu $a3, $s1, $zero
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $a0, $s5, $zero
    addiu $a1, $s0, 0x10
    addu $a2, $s2, $zero
    addu $a3, $s1, $zero
    jal RotTransPers
     sw $v0, 0x8($s3)
    lui $a0, 0xFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x52
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    sw $s4, 0x4($s0)
    sw $s4, 0xC($s0)
    sb $v0, 0x7($s0)
    lw $v0, 0x8($s3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x8($s3)
    and $a0, $s0, $a0
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0x14
    lui $at, %hi(level4_suicide_packet_pointer)
    sw $s0, %lo(level4_suicide_packet_pointer)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
