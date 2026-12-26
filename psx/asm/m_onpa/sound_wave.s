# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_onpa 801B0080 DrawSoundWaveSpark
# WHAT IT DOES: Draws one spark that flies away from the target until its animation ends.
# HOW: A sprite that faces the camera and moves up and to the side.
# Entry: nothing; the running task has the place and the step and counts the frames. Exit: the effect's packet pointer moves on.
.section .text.DrawSoundWaveSpark, "ax", @progbits
.globl DrawSoundWaveSpark
DrawSoundWaveSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801B0B00)
    addiu $v1, $v1, %lo(D_801B0B00)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(sound_wave_packets)
    lw $a3, %lo(sound_wave_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sound_wave_packets)
    sw $v0, %lo(sound_wave_packets)($at)
    bne $v1, $zero, .L801B0144
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x6($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x6($s0)
    lui $v1, %hi(D_801B0898)
    lw $v1, %lo(D_801B0898)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0144
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0144:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_onpa 801B0158 DrawSoundWaveRing
# WHAT IT DOES: Draws one ring of sound on its way to the target, for 20 frames.
# HOW: The ring's model is turned into the direction it goes and gets larger in every frame.
# Entry: nothing; the running task has the place, the step and the size in valueC, and counts the frames. Exit: the effect's packet pointer moves
#        on.
.section .text.DrawSoundWaveRing, "ax", @progbits
.globl DrawSoundWaveRing
DrawSoundWaveRing:
    addiu $sp, $sp, -0x90
    sw $s0, 0x80($sp)
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(sound_wave_ring_turn)
    addiu $a0, $a0, %lo(sound_wave_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x70
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(sound_wave_ring_request)
    addiu $a0, $a0, %lo(sound_wave_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(sound_wave_packets)
    lw $a3, %lo(sound_wave_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sound_wave_packets)
    sw $v0, %lo(sound_wave_packets)($at)
    bne $v1, $zero, .L801B02B8
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x14($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x190
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B02B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02B8:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_onpa 801B02D0 RunSoundWaveEffect
# WHAT IT DOES: The timetable of the attack on one target.
# HOW: A ring starts in each of the first ten frames. From frame 16 on a spark starts in each frame, one eighth of a turn further round the
#      target. The battle hears of the hit at the end.
# Entry: nothing; the running task has the attacker's place, the target's place in step and the target in valueD. Exit: the tasks it starts.
.section .text.RunSoundWaveEffect, "ax", @progbits
.globl RunSoundWaveEffect
RunSoundWaveEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B04C0
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B03D4
     nop
    lui $a0, %hi(DrawSoundWaveRing)
    addiu $a0, $a0, %lo(DrawSoundWaveRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $v0, $zero, 0x800
    sra $v1, $v1, 31
    sh $v0, 0x14($s0)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B03D4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x10
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B048C
     nop
    lui $a0, %hi(DrawSoundWaveSpark)
    addiu $a0, $a0, %lo(DrawSoundWaveSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x2($s1)
    addu $s0, $v0, $s2
    sll $a0, $a0, 9
    jal rcos
     addiu $a0, $a0, -0x2400
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0xC($s0)
    lh $a0, 0x2($s1)
    nop
    sll $a0, $a0, 9
    jal rsin
     addiu $a0, $a0, -0x2400
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lh $v0, 0xC($s0)
    srl $v1, $v1, 10
    sh $v1, 0xE($s0)
    lh $a0, 0xE($s0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lhu $v0, 0xC($s1)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lhu $v1, 0xE($s1)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x8($s0)
.L801B048C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x18
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04C0
     nop
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04C0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_onpa 801B04DC StartSoundWaveOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The task gets the part of the attacker that the wave comes from and the middle of the target.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartSoundWaveOnTarget, "ax", @progbits
.globl StartSoundWaveOnTarget
StartSoundWaveOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunSoundWaveEffect)
    addiu $a0, $a0, %lo(RunSoundWaveEffect)
    sw $ra, 0x20($sp)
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
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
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
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_onpa 801B059C StartSoundWaveOnTargets
# WHAT IT DOES: Starts the attack Sound Wave on all its targets.
# HOW: The targets follow each other by four frames.
# Entry: the targets as a set of bits, the attacker. Exit: nothing.
.section .text.StartSoundWaveOnTargets, "ax", @progbits
.globl StartSoundWaveOnTargets
StartSoundWaveOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SoundWavePacketBufferTask)
    addiu $a0, $a0, %lo(SoundWavePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSoundWaveOnTarget)
    addiu $a3, $a3, %lo(StartSoundWaveOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x118
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
