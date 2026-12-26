# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B3034 DrawGreatGospelSparkle
# WHAT IT DOES: Draws one sparkle.
# HOW: A sprite that shows its pictures once, rising by 20 in every frame. Its colour goes from the first one to one of three others.
# Entry: nothing; the running task has the place, the size in valueC and in state which colour it goes to. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelSparkle, "ax", @progbits
.globl DrawGreatGospelSparkle
DrawGreatGospelSparkle:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x1C($sp)
    lui $s3, %hi(gospel_sparkle_frames)
    addiu $s3, $s3, %lo(gospel_sparkle_frames)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v1, 0x2($s2)
    lbu $v0, 0x0($s3)
    sll $s0, $v1, 12
    div $zero, $s0, $v0
    bne $v0, $zero, .L801B3088
     nop
    break 7
.L801B3088:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B30A0
     lui $at, 0x8000
    bne $s0, $at, .L801B30A0
     nop
    break 6
.L801B30A0:
    mflo $s0
    lui $s1, %hi(D_801E0908)
    addiu $s1, $s1, %lo(D_801E0908)
    sh $v1, 0x0($s1)
    lh $v0, 0x0($s2)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(gospel_sparkle_last_colours)
    addiu $at, $at, %lo(gospel_sparkle_last_colours)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_801E0911)
    addiu $at, $at, %lo(D_801E0911)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $at, %hi(D_801E0912)
    addiu $at, $at, %lo(D_801E0912)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal SetFarColor
     nop
    lui $a0, %hi(gospel_sparkle_first_colour)
    addiu $a0, $a0, %lo(gospel_sparkle_first_colour)
    addiu $a2, $s1, -0x4
    jal DpqColor
     addu $a1, $s0, $zero
    addiu $a0, $s2, 0x4
    ori $v0, $zero, 0x2E
    lui $at, %hi(D_801E0907)
    sb $v0, %lo(D_801E0907)($at)
    lh $a1, 0x14($s2)
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x1F4
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B319C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    lbu $v1, 0x0($s3)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B318C
     addiu $v0, $zero, -0x1
    j .L801B319C
     sh $v0, 0x0($s2)
.L801B318C:
    lhu $v0, 0x6($s2)
    nop
    addiu $v0, $v0, -0x14
    sh $v0, 0x6($s2)
.L801B319C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gospel 801B31BC RunGreatGospelSparkles
# WHAT IT DOES: Starts the sparkles round one target.
# HOW: One in each of 15 frames, at most 800 away along each axis. Then it tells the battle of the hit.
# Entry: nothing; the running task has the target in state and its middle. Exit: nothing.
.section .text.RunGreatGospelSparkles, "ax", @progbits
.globl RunGreatGospelSparkles
RunGreatGospelSparkles:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3374
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B3204:
    lui $a0, %hi(DrawGreatGospelSparkle)
    addiu $a0, $a0, %lo(DrawGreatGospelSparkle)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    mult $v0, $s2
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3324
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x7FF
.L801B3324:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1800
    blez $s3, .L801B3204
     sh $v0, 0x14($s0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B3374
     nop
    lh $a0, 0x0($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B3374:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
