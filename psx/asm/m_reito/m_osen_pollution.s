# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reito 801B15CC DrawFreezeHitBurst
# WHAT IT DOES: Draws one puff of mist at the target until its animation ends.
# HOW: A sprite that faces the camera and does not move.
# Entry: nothing; the running draw task has the place and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawFreezeHitBurst, "ax", @progbits
.globl DrawFreezeHitBurst
DrawFreezeHitBurst:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D4B08)
    addiu $v1, $v1, %lo(D_801D4B08)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    bne $v1, $zero, .L801B1670
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(freeze_hit_burst_frames)
    lw $v1, %lo(freeze_hit_burst_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1670
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1670:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
