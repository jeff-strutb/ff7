# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B0E58 DrawNightmareStreak
# WHAT IT DOES: Draws one streak.
# HOW: The mesh has shaded quads only, so the three empty lists before them are skipped. The stack is in the fast RAM
#      while they are drawn.
# Entry: the working memory with model, order table, shift, packet pointer and the two colours; how far the first colour goes to
#        the second. Exit: the place behind the last packet.
.section .text.DrawNightmareStreak, "ax", @progbits
.globl DrawNightmareStreak
DrawNightmareStreak:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawNightmareStreakFaces
     addiu $a2, $a2, 0xC
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
