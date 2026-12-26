# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B577C ProjectNeoBahamutRay
# WHAT IT DOES: Begins the packet of one streak of light.
# HOW: Projects the three points of the streak's own small shape through the matrix that is set.
# Entry: nothing. Exit: the packet, still without its colours; the packet pointer moves on.
.section .text.ProjectNeoBahamutRay, "ax", @progbits
.globl ProjectNeoBahamutRay
ProjectNeoBahamutRay:
    addiu $sp, $sp, -0x30
    addiu $v0, $sp, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x24
    lui $a0, %hi(neo_bahamut_ray_corners)
    addiu $a0, $a0, %lo(neo_bahamut_ray_corners)
    addiu $a1, $a0, 0x8
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addiu $a2, $a0, 0x10
    sw $ra, 0x2C($sp)
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    addiu $a3, $s0, 0x8
    jal RotTransPers3
     sw $v0, 0x14($sp)
    addu $v0, $s0, $zero
    lui $v1, 0x600
    sw $v1, 0x0($v0)
    addiu $v1, $v0, 0x1C
    lui $at, %hi(battle_packet_pointer)
    sw $v1, %lo(battle_packet_pointer)($at)
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
