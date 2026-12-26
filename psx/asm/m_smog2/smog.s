# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_smog2 801B008C DrawSmogBurst
# WHAT IT DOES: Draws one burst of smoke at the target.
# HOW: There are seven kinds, each with its own pictures and size. It lasts as long as it has pictures.
# Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
.section .text.DrawSmogBurst, "ax", @progbits
.globl DrawSmogBurst
DrawSmogBurst:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x16($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(smog_burst_sizes)
    addiu $at, $at, %lo(smog_burst_sizes)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D19D0)
    addiu $v1, $v1, %lo(D_801D19D0)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(smog_packet_pointer)
    lw $a3, %lo(smog_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(smog_burst_animations)
    addiu $at, $at, %lo(smog_burst_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(smog_packet_pointer)
    sw $v0, %lo(smog_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(smog_burst_animations)
    addiu $s1, $s1, %lo(smog_burst_animations)
    bne $v0, $zero, .L801B0178
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0178
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0178:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_smog2 801B0190 DrawSmogRibbon
# WHAT IT DOES: Draws a ribbon of smoke that is bent like a wave.
# HOW: Eight quads one below the other, each 128 wide and 16 high before all is taken eight times as large. A sine moves the upper and the lower
#      edge of each to the side. They are half clear, and the matrix that is set already turns them to the camera.
# Entry: how far the wave goes to the side, its angle at the upper end, the angle from one quad to the next, the brightness. Exit: the packet
#        pointer moves on.
.section .text.DrawSmogRibbon, "ax", @progbits
.globl DrawSmogRibbon
DrawSmogRibbon:
    addiu $sp, $sp, -0x90
    sw $s2, 0x70($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x68($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x6C($sp)
    addu $s1, $a2, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    sll $t1, $a3, 16
    addu $a3, $zero, $zero
    sra $t1, $t1, 16
    sll $t0, $t1, 16
    sll $v0, $t1, 8
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    or $t0, $t0, $v0
    or $t0, $t0, $t1
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    jal GetTPage
     sw $t0, 0x60($sp)
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x1E3
    jal GetClut
     sh $v0, 0x58($sp)
    addu $s5, $zero, $zero
    sll $s0, $s0, 16
    sra $fp, $s0, 16
    sll $s1, $s1, 16
    sra $s7, $s1, 16
    sll $s2, $s2, 16
    lui $s4, %hi(smog_packet_pointer)
    lw $s4, %lo(smog_packet_pointer)($s4)
    sra $s6, $s2, 16
    sh $v0, 0x50($sp)
    addiu $s3, $s4, 0xE
    sll $s1, $s5, 16
.L801B0240:
    sra $s1, $s1, 16
    mult $s1, $s7
    mflo $a0
    jal rsin
     addu $a0, $fp, $a0
    mult $v0, $s6
    mflo $s0
    addiu $s2, $s1, 0x1
    mult $s2, $s7
    sra $s0, $s0, 12
    mflo $a0
    jal rsin
     addu $a0, $fp, $a0
    addiu $a0, $sp, 0x28
    addiu $a1, $sp, 0x30
    addiu $a2, $sp, 0x38
    addiu $a3, $sp, 0x40
    addiu $t2, $s0, -0x40
    addiu $s0, $s0, 0x40
    sll $s1, $s1, 4
    addiu $t1, $s1, -0x40
    addu $v1, $t1, $zero
    sll $s2, $s2, 4
    addiu $t0, $s2, -0x40
    sh $v1, 0x32($sp)
    sh $v1, 0x2A($sp)
    addu $v1, $t0, $zero
    sh $t2, 0x28($sp)
    sll $t2, $t2, 3
    sh $s0, 0x30($sp)
    sll $s0, $s0, 3
    sll $t1, $t1, 3
    sll $t0, $t0, 3
    sh $v1, 0x42($sp)
    mult $v0, $s6
    sh $v1, 0x3A($sp)
    sh $t2, 0x28($sp)
    sh $s0, 0x30($sp)
    sh $t1, 0x2A($sp)
    sh $t1, 0x32($sp)
    sh $t0, 0x3A($sp)
    sh $t0, 0x42($sp)
    sh $zero, 0x44($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x2C($sp)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v1, $v0, -0x40
    addiu $v0, $v0, 0x40
    sh $v1, 0x38($sp)
    sll $v1, $v1, 3
    sh $v0, 0x40($sp)
    sll $v0, $v0, 3
    sh $v0, 0x40($sp)
    addiu $v0, $s4, 0x8
    sh $v1, 0x38($sp)
    sw $v0, 0x10($sp)
    addiu $v0, $s4, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s4, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s4, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotTransPers4
     sw $v0, 0x24($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B0404
     addiu $v0, $s5, 0x1
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $v0, 0x900
    sw $v0, 0x0($s4)
    lw $t3, 0x60($sp)
    ori $v0, $zero, 0x80
    sb $v0, 0x16($s3)
    sb $v0, 0x6($s3)
    addu $v0, $s1, $zero
    sb $v0, 0x7($s3)
    sb $v0, -0x1($s3)
    addu $v0, $s2, $zero
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $zero, 0xE($s3)
    sb $zero, -0x2($s3)
    sb $v0, 0x17($s3)
    sb $v0, 0xF($s3)
    sw $t3, -0xA($s3)
    lhu $t3, 0x58($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $a1, 0xFF00
    sh $t3, 0x8($s3)
    lhu $t3, 0x50($sp)
    addu $a0, $a0, $v0
    sh $t3, 0x0($s3)
    addiu $s3, $s3, 0x28
    lw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    and $v1, $v1, $a1
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    and $a2, $s4, $a2
    sw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $a2
    sw $v0, 0x70($a0)
    addiu $v0, $s5, 0x1
.L801B0404:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0240
     sll $s1, $s5, 16
    lui $at, %hi(smog_packet_pointer)
    sw $s4, %lo(smog_packet_pointer)($at)
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_smog2 801B0458 DrawSmogCloud
# WHAT IT DOES: Draws one ribbon of the cloud at the target and moves it.
# HOW: The wave runs through the ribbon by 256 in each frame, also while the battle is paused. It flies away from the middle, slower by an eighth
#      in every frame, gets darker and is gone after 20 frames.
# Entry: nothing; the running task is the ribbon. Exit: the packet pointer moves on.
.section .text.DrawSmogCloud, "ax", @progbits
.globl DrawSmogCloud
DrawSmogCloud:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x8
    ori $a2, $zero, 0x320
    ori $a3, $zero, 0x78
    lh $v1, 0x2($s0)
    lh $a1, 0x16($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a3, $a3, $v0
    sll $a3, $a3, 16
    jal DrawSmogRibbon
     sra $a3, $a3, 16
    lhu $v0, 0x16($s0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $v0, $v0, 0x100
    bne $v1, $zero, .L801B057C
     sh $v0, 0x16($s0)
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lh $a2, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    addu $v1, $a2, $zero
    bgez $a2, .L801B0514
     sh $v0, 0x6($s0)
    addiu $a2, $a2, 0x7
.L801B0514:
    sra $v0, $a2, 3
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B0530
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x7
.L801B0530:
    sra $v0, $a0, 3
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B054C
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x7
.L801B054C:
    sra $v0, $v1, 3
    lhu $v1, 0x2($s0)
    subu $v0, $a0, $v0
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x14
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    bne $v1, $v0, .L801B057C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B057C:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_smog2 801B0590 DrawSmogPuff
# WHAT IT DOES: Draws one of the puffs that fly from the attacker to the target.
# HOW: The six have sizes of their own, taken from a table and half as large again. A puff gets darker in each of its eight frames.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.DrawSmogPuff, "ax", @progbits
.globl DrawSmogPuff
DrawSmogPuff:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x14($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(smog_puff_sizes)
    addiu $at, $at, %lo(smog_puff_sizes)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 15
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $t0, %hi(D_801D1A04)
    addiu $t0, $t0, %lo(D_801D1A04)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x80
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(smog_packet_pointer)
    lw $a3, %lo(smog_packet_pointer)($a3)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D1A06)
    sb $v1, %lo(D_801D1A06)($at)
    lui $at, %hi(D_801D1A05)
    sb $v1, %lo(D_801D1A05)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(smog_packet_pointer)
    sw $v0, %lo(smog_packet_pointer)($at)
    bne $v1, $zero, .L801B06A0
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B06A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_smog2 801B06B4 RunSmogEffect
# WHAT IT DOES: Runs Smog on one target: starts everything that is seen of it, each in its frame.
# HOW: At once six puffs, one behind the other, 300 apart; each frame they do a fourteenth of the way. In frame 8 five bursts at the target and
#      twelve ribbons that fly away to all sides. In frames 9 to 27 two more bursts each. The hit comes in frame 25, the end after frame 30.
# Entry: nothing; the running task has where the smoke comes from and goes to. Exit: new tasks.
.section .text.RunSmogEffect, "ax", @progbits
.globl RunSmogEffect
RunSmogEffect:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0DA0
     addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0888
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x30
    lhu $v0, 0xC($s4)
    lhu $v1, 0x4($s4)
    addu $s0, $zero, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x30($sp)
    lhu $v0, 0xE($s4)
    lhu $v1, 0x6($s4)
    lui $s1, 0x9249
    subu $v0, $v0, $v1
    sh $v0, 0x32($sp)
    lhu $v0, 0x10($s4)
    lhu $v1, 0x8($s4)
    ori $s1, $s1, 0x2493
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x34($sp)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x38
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x12C
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    jal ApplyMatrixSV
     sh $v0, 0x3C($sp)
.L801B0768:
    lui $a0, %hi(DrawSmogPuff)
    addiu $a0, $a0, %lo(DrawSmogPuff)
    jal StartEffectTask
     nop
    lhu $a0, 0x30($sp)
    nop
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    mult $a1, $s1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    sra $a0, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    sh $v0, 0xC($s3)
    lhu $v1, 0x32($sp)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $s1
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s3)
    lhu $v1, 0x34($sp)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $s1
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s3)
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    ori $a0, $zero, 0x6
    lh $v1, 0x38($sp)
    subu $a0, $a0, $v0
    mult $v1, $a0
    lhu $v0, 0x4($s4)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lh $v0, 0x3A($sp)
    nop
    mult $v0, $a0
    lhu $v0, 0x6($s4)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x6($s3)
    lh $v0, 0x3C($sp)
    nop
    mult $v0, $a0
    lhu $a0, 0x8($s4)
    addiu $v0, $s0, 0x1
    sh $s0, 0x14($s3)
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    mflo $v1
    addu $a0, $a0, $v1
    bne $v0, $zero, .L801B0768
     sh $a0, 0x8($s3)
.L801B0888:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0B60
     nop
    lui $a0, %hi(DrawSmogBurst)
    addiu $a0, $a0, %lo(DrawSmogBurst)
    jal StartEffectTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    addu $s0, $zero, $zero
    lui $s1, 0x1B4E
    ori $s1, $s1, 0x81B5
    ori $v1, $zero, 0x1
    lhu $a1, 0x10($s4)
    sra $a0, $v0, 31
    sh $v1, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x12C
    sh $a1, 0x8($s3)
.L801B0990:
    lui $a0, %hi(DrawSmogBurst)
    addiu $a0, $a0, %lo(DrawSmogBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x10($s4)
    slti $a1, $a1, 0x4
    sh $zero, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x258
    bne $a1, $zero, .L801B0990
     sh $a2, 0x8($s3)
    addu $s0, $zero, $zero
.L801B0A90:
    lui $a0, %hi(DrawSmogCloud)
    addiu $a0, $a0, %lo(DrawSmogCloud)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s4)
    addu $s3, $v0, $v1
    sh $a0, 0x4($s3)
    lhu $v0, 0xE($s4)
    nop
    sh $v0, 0x6($s3)
    lhu $v0, 0x10($s4)
    nop
    sh $v0, 0x8($s3)
    ori $v0, $zero, 0xC8
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    jal func_80042DA8
     sh $v0, 0x3C($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AF8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0AF8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x30($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B18
     addiu $a0, $sp, 0x30
    addiu $v0, $v1, 0xFFF
.L801B0B18:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x32($sp)
    jal RotMatrixYXZ
     sh $zero, 0x34($sp)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x38
    jal ApplyMatrixSV
     addiu $a2, $s3, 0xC
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0A90
     sh $zero, 0x16($s3)
.L801B0B60:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x9
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B0D60
     nop
    lui $s1, %hi(DrawSmogBurst)
    addiu $s1, $s1, %lo(DrawSmogBurst)
    jal StartEffectTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $s2
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xE($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x6($s3)
    mult $v0, $s0
    addu $a0, $s1, $zero
    lhu $a2, 0x10($s4)
    ori $v1, $zero, 0x6
    sh $v1, 0x16($s3)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x1F4
    jal StartEffectTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s3, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xE($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x6($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x10($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x8($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D50
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0D50:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2
    sh $v0, 0x16($s3)
.L801B0D60:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B0D7C
     nop
    lh $a0, 0x18($s4)
    jal ShowTargetHit
     nop
.L801B0D7C:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DA0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0DA0:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_smog2 801B0DC4 StartSmogOnTarget
# WHAT IT DOES: Starts Smog on one target.
# HOW: Gives the task the part of the attacker the smoke comes from and the middle of the target.
# Entry: the target, the attacker. Exit: a new task.
.section .text.StartSmogOnTarget, "ax", @progbits
.globl StartSmogOnTarget
StartSmogOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunSmogEffect)
    addiu $a0, $a0, %lo(RunSmogEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x18($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_smog2 801B0E84 StartSmogOnTargets
# WHAT IT DOES: Starts Smog on all its targets.
# HOW: Starts the task of the packet buffers, loads the textures and has the battle start the smoke on one target after the other, 4 frames apart.
#      The sound comes from the attacker.
# Entry: the targets as bits, the attacker. Exit: the tasks run.
.section .text.StartSmogOnTargets, "ax", @progbits
.globl StartSmogOnTargets
StartSmogOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SmogPacketBufferTask)
    addiu $a0, $a0, %lo(SmogPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(smog_textures)
    addiu $a0, $a0, %lo(smog_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSmogOnTarget)
    addiu $a3, $a3, %lo(StartSmogOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x8A
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
