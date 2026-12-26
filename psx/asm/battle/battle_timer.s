# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E16B8 DrawBattleTimer
# WHAT IT DOES: Draws a time in seconds as minutes and seconds, in the battle.
# HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks. Then takes the four
#      digits with the divisors 600, 60, 10 and 1. The time stops at 99:59.
# Entry: the drawing list, the place on the screen, the time in seconds. Exit: nothing; battle_packet_pointer is behind the new
#      packets.
.section .text.DrawBattleTimer, "ax", @progbits
.globl DrawBattleTimer
DrawBattleTimer:
    addiu $sp, $sp, -0x48
    sw $s7, 0x3C($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a1, $zero
    sw $fp, 0x40($sp)
    addu $fp, $a2, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a3, $zero
    ori $a1, $zero, 0x1
    sw $s2, 0x28($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    ori $v0, $zero, 0x4
    sw $ra, 0x44($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    addu $a0, $s2, $zero
    sb $v0, 0x3($s2)
    ori $v0, $zero, 0x64
    jal SetShadeTex
     sb $v0, 0x7($s2)
    addiu $v0, $s6, 0x20
    sh $v0, 0x8($s2)
    andi $v0, $s5, 0x1
    beq $v0, $zero, .L800E1734
     sh $fp, 0xA($s2)
    j .L800E1738
     ori $v0, $zero, 0xA8
.L800E1734:
    ori $v0, $zero, 0xA0
.L800E1738:
    sb $v0, 0xC($s2)
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1EC
    ori $v0, $zero, 0x50
    sb $v0, 0xD($s2)
    ori $v0, $zero, 0x8
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x15
    jal GetClut
     sh $v0, 0x12($s2)
    addu $a1, $s2, $zero
    sh $v0, 0xE($s2)
    addiu $s2, $s2, 0x14
    jal AddPrim
     addu $a0, $s7, $zero
    slti $v0, $s5, 0x1770
    bne $v0, $zero, .L800E1784
     addu $s4, $zero, $zero
    ori $s5, $zero, 0x176F
.L800E1784:
    lui $s3, %hi(battleTimerDivisors)
    addiu $s3, $s3, %lo(battleTimerDivisors)
    addu $s1, $s2, $zero
.L800E1790:
    lw $s0, 0x0($s3)
    nop
    div $zero, $s5, $s0
    bne $s0, $zero, .L800E17A8
     nop
    break 7
.L800E17A8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800E17C0
     lui $at, 0x8000
    bne $s5, $at, .L800E17C0
     nop
    break 6
.L800E17C0:
    mflo $s0
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s1)
    ori $v0, $zero, 0x64
    jal SetShadeTex
     sb $v0, 0x7($s1)
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    sh $s6, 0x8($s1)
    sh $fp, 0xA($s1)
    sra $v0, $s0, 31
    mfhi $t0
    sra $v1, $t0, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s0, $v0
    sll $v0, $v0, 4
    addiu $v0, $v0, -0x50
    slti $s0, $s0, 0x5
    bne $s0, $zero, .L800E182C
     sb $v0, 0xC($s1)
    j .L800E1830
     ori $v0, $zero, 0x68
.L800E182C:
    ori $v0, $zero, 0x50
.L800E1830:
    sb $v0, 0xD($s1)
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1EC
    ori $v0, $zero, 0x10
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x15
    jal GetClut
     sh $v0, 0x12($s1)
    addu $a1, $s1, $zero
    sh $v0, 0xE($s1)
    addiu $s1, $s1, 0x14
    addiu $s2, $s2, 0x14
    jal AddPrim
     addu $a0, $s7, $zero
    ori $v0, $zero, 0x1
    bne $s4, $v0, .L800E1878
     nop
    addiu $s6, $s6, 0x8
.L800E1878:
    addiu $s6, $s6, 0x10
    lw $v0, 0x0($s3)
    addiu $s4, $s4, 0x1
    div $zero, $s5, $v0
    bne $v0, $zero, .L800E1894
     nop
    break 7
.L800E1894:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800E18AC
     lui $at, 0x8000
    bne $s5, $at, .L800E18AC
     nop
    break 6
.L800E18AC:
    mfhi $s5
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L800E1790
     addiu $s3, $s3, 0x4
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    ori $v0, $zero, 0x100
    sh $v0, 0x1C($sp)
    sh $v0, 0x1E($sp)
    addiu $v0, $sp, 0x18
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3F
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal SetDrawMode
     sw $v0, 0x10($sp)
    addu $a1, $s2, $zero
    addiu $s2, $s2, 0xC
    jal AddPrim
     addu $a0, $s7, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $s2, %lo(battle_packet_pointer)($at)
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
