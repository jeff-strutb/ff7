# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_scope 801B05B4 DrawScorpionLaserHit
# WHAT IT DOES: Draws one puff of smoke where a beam ends.
# HOW: Shows two animations one after the other and ends after the second.
# Entry: nothing; the running task holds the place, and in stepD which animation it is. Exit: the packet pointer moves on.
.section .text.DrawScorpionLaserHit, "ax", @progbits
.globl DrawScorpionLaserHit
DrawScorpionLaserHit:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $v0, %hi(D_801B0020)
    lw $v0, %lo(D_801B0020)($v0)
    lui $v1, %hi(D_801B0024)
    lw $v1, %lo(D_801B0024)($v1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    ori $a1, $zero, 0x2400
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(scorpion_laser_hit_request)
    addiu $a0, $a0, %lo(scorpion_laser_hit_request)
    addiu $s1, $sp, 0x10
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(scorpion_packet_pointer)
    lw $a3, %lo(scorpion_packet_pointer)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $v0, 0x0($v0)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801BD918)
    sh $v0, %lo(D_801BD918)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(scorpion_packet_pointer)
    sw $v0, %lo(scorpion_packet_pointer)($at)
    bne $v1, $zero, .L801B06B8
     nop
    lhu $v1, 0x2($s0)
    lh $a0, 0x1A($s0)
    addiu $v1, $v1, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $s1
    sh $v1, 0x2($s0)
    lw $v0, 0x0($v0)
    sll $v1, $v1, 16
    lw $v0, 0x4($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B06B8
     nop
    bne $a0, $zero, .L801B06B4
     addiu $v0, $zero, -0x1
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s0)
    j .L801B06B8
     sh $zero, 0x2($s0)
.L801B06B4:
    sh $v0, 0x0($s0)
.L801B06B8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
