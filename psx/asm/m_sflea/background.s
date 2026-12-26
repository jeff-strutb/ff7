# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sflea 801B0074 FillShadowFlareBackground
# WHAT IT DOES: Fills the whole picture behind the actors with one colour.
# HOW: Thirty bars across the screen, each 6 lines high, all at the farthest depth.
# Entry: the three parts of the colour. Exit: the packet pointer behind the bars.
.section .text.FillShadowFlareBackground, "ax", @progbits
.globl FillShadowFlareBackground
FillShadowFlareBackground:
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    ori $t8, $zero, 0x1E
    addu $t1, $zero, $zero
    ori $t0, $zero, 0x13F
    lui $t4, 0x6
    andi $a0, $a0, 0xFF
    andi $a1, $a1, 0xFF
    sll $a1, $a1, 8
    or $a0, $a0, $a1
    andi $a2, $a2, 0xFF
    sll $a2, $a2, 16
    or $t5, $a0, $a2
    addu $t2, $zero, $zero
    ori $t7, $zero, 0x5
    ori $t6, $zero, 0x28
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $t3, 0xFF00
    addiu $a1, $a3, 0x7
.L801B00C4:
    sw $t1, 0x9($a1)
    addu $t1, $t1, $t4
    sw $t0, 0xD($a1)
    addu $t0, $t0, $t4
    sw $t1, 0x1($a1)
    sw $t0, 0x5($a1)
    sw $t5, -0x3($a1)
    sb $t7, -0x4($a1)
    sb $t6, 0x0($a1)
    addiu $a1, $a1, 0x18
    addiu $t2, $t2, 0x1
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x406C($a0)
    and $v1, $v1, $t3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $a2
    lw $v0, 0x406C($a0)
    nop
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x406C($a0)
    slt $v0, $t2, $t8
    bne $v0, $zero, .L801B00C4
     addiu $a3, $a3, 0x18
    lui $at, %hi(shadow_flare_packets)
    sw $a3, %lo(shadow_flare_packets)($at)
    jr $ra
     nop
