# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_riva 801B29B0 LeadLeviathanSummon
# WHAT IT DOES: Runs the summon: starts each part at its frame.
# HOW: A timetable of sections, each counted from its own start: for 60 frames drops gather, two a frame from ever farther away, and the ball of
#      water grows; it bursts into 300 drops, Leviathan is shown and with him the model that pulses; a pause; the sounds; a pause; the two rising
#      waves; Leviathan goes; the tidal wave; the hits, with splashes at every target for 20 frames.
# Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
.section .text.LeadLeviathanSummon, "ax", @progbits
.globl LeadLeviathanSummon
LeadLeviathanSummon:
    addiu $sp, $sp, -0x58
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(leviathan_matrix)
    addiu $a1, $a1, %lo(leviathan_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(leviathan_view_matrix)
    addiu $a2, $a2, %lo(leviathan_view_matrix)
    sw $s1, 0x3C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s5, $v0, $s1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3070
     nop
    lh $s0, 0x2($s5)
    nop
    slti $v0, $s0, 0x3C
    beq $v0, $zero, .L801B2C30
     nop
    bne $s0, $zero, .L801B2A44
     ori $a0, $zero, 0x2A
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x13
.L801B2A44:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B2A8C
     nop
    lui $a0, %hi(DrawLeviathanWaterBallTask)
    addiu $a0, $a0, %lo(DrawLeviathanWaterBallTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s1
    lwl $v0, 0x7($s5)
    lwr $v0, 0x4($s5)
    lwl $v1, 0xB($s5)
    lwr $v1, 0x8($s5)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
.L801B2A8C:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x2D
    beq $v0, $zero, .L801B3060
     addu $s2, $zero, $zero
    lui $s3, %hi(leviathan_drop_turn)
    addiu $s3, $s3, %lo(leviathan_drop_turn)
    lui $s6, %hi(leviathan_drop_offset)
    addiu $s6, $s6, %lo(leviathan_drop_offset)
    lui $s4, 0x8888
    ori $s4, $s4, 0x8889
.L801B2AB8:
    lui $a0, %hi(DrawLeviathanGatheringDropTask)
    addiu $a0, $a0, %lo(DrawLeviathanGatheringDropTask)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    addiu $v0, $v0, 0x456
    sh $v0, 0x0($s3)
    lhu $v0, 0x2($s3)
    addiu $v1, $v1, 0x678
    sh $v1, 0x4($s3)
    addiu $v0, $v0, 0x567
    jal RotMatrixYXZ
     sh $v0, 0x2($s3)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 11
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addu $a1, $s6, $zero
    addiu $a2, $sp, 0x30
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    addiu $v1, $v1, 0x600
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xBB8
    jal ApplyMatrixSV
     sh $v0, 0x0($s6)
    lhu $v0, 0x4($s5)
    lhu $v1, 0x30($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s5)
    lhu $v1, 0x32($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s5)
    lhu $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lh $v1, 0x30($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s4
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0x32($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s4
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x34($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s4
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L801B3060
     nop
    j .L801B2AB8
     nop
.L801B2C30:
    addiu $s0, $s0, -0x3C
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B2DB0
     nop
    bne $s0, $zero, .L801B3060
     addu $s2, $zero, $zero
    lui $s1, %hi(leviathan_drop_turn)
    addiu $s1, $s1, %lo(leviathan_drop_turn)
    lui $s3, %hi(leviathan_drop_offset)
    addiu $s3, $s3, %lo(leviathan_drop_offset)
    addu $s0, $zero, $zero
.L801B2C5C:
    addu $a0, $s1, $zero
    lui $v0, %hi(leviathan_burst_drops)
    lw $v0, %lo(leviathan_burst_drops)($v0)
    addiu $a1, $sp, 0x10
    addu $v0, $s0, $v0
    sh $zero, 0x0($v0)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x4($s1)
    addiu $v0, $v0, 0x456
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x678
    sh $v1, 0x4($s1)
    addiu $v0, $v0, 0x567
    jal RotMatrixYXZ
     sh $v0, 0x2($s1)
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    addiu $a2, $sp, 0x30
    ori $v0, $zero, 0x5DC
    jal ApplyMatrixSV
     sh $v0, 0x0($s3)
    lui $a0, %hi(leviathan_burst_drops)
    lw $a0, %lo(leviathan_burst_drops)($a0)
    lhu $v0, 0x4($s5)
    lhu $v1, 0x30($sp)
    addu $a0, $s0, $a0
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lhu $v0, 0x6($s5)
    lhu $v1, 0x32($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($a0)
    lhu $v0, 0x8($s5)
    lhu $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, 0x30($sp)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    sh $v0, 0xC($a0)
    lhu $v0, 0x32($sp)
    addiu $s2, $s2, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    sh $v0, 0xE($a0)
    lhu $v0, 0x34($sp)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    sh $v0, 0x10($a0)
    slti $v0, $s2, 0x12C
    bne $v0, $zero, .L801B2C5C
     addiu $s0, $s0, 0x14
    lui $a0, %hi(DrawLeviathanBurstDropsTask)
    addiu $a0, $a0, %lo(DrawLeviathanBurstDropsTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawLeviathanPulsingModelTask)
    addiu $a0, $a0, %lo(DrawLeviathanPulsingModelTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(leviathan_pulsing_model_task)
    sw $v0, %lo(leviathan_pulsing_model_task)($at)
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    sh $zero, 0x4($v0)
    sh $zero, 0x6($v0)
    lui $v1, %hi(D_801F49DC)
    lhu $v1, %lo(D_801F49DC)($v1)
    nop
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801DD266)
    lhu $v1, %lo(D_801DD266)($v1)
    nop
    addiu $v1, $v1, 0x800
    j .L801B3060
     sh $v1, 0x10($v0)
.L801B2DB0:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B3060
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B3060
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B2E04
     nop
    bne $s0, $zero, .L801B3060
     ori $a0, $zero, 0x28
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0xE
    ori $a0, $zero, 0x29
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x11
    j .L801B3060
     nop
.L801B2E04:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801B3060
     addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B2E7C
     nop
    bne $s0, $zero, .L801B3060
     nop
    lui $a0, %hi(DrawLeviathanRisingWavesTask)
    addiu $a0, $a0, %lo(DrawLeviathanRisingWavesTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s1
    addiu $v0, $zero, -0x1388
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0x50
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0xC($s1)
    sh $v0, 0x10($s1)
    lhu $v0, 0x1C($s5)
    nop
    sh $v0, 0x1C($s1)
    lhu $v0, 0x1E($s5)
    lui $at, %hi(leviathan_rising_waves_task)
    sw $s1, %lo(leviathan_rising_waves_task)($at)
    j .L801B3060
     sh $v0, 0x1E($s1)
.L801B2E7C:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B2EA4
     ori $v0, $zero, 0xD
    bne $s0, $v0, .L801B3060
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B3060
     nop
.L801B2EA4:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x1B
    beq $v0, $zero, .L801B2EFC
     nop
    bne $s0, $zero, .L801B3060
     nop
    lui $a0, %hi(DrawLeviathanTidalWaveTask)
    addiu $a0, $a0, %lo(DrawLeviathanTidalWaveTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s1
    addiu $v0, $zero, -0xC8
    sh $v0, 0x6($s1)
    addiu $v0, $zero, -0x3A98
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0x1F4
    sh $zero, 0x4($s1)
    sh $zero, 0xC($s1)
    sh $zero, 0xE($s1)
    j .L801B3060
     sh $v0, 0x10($s1)
.L801B2EFC:
    addiu $s0, $s0, -0x1B
    slti $v0, $s0, 0x23
    beq $v0, $zero, .L801B3050
     nop
    bne $s0, $zero, .L801B2F4C
     slti $v0, $s0, 0x14
    addu $s2, $zero, $zero
.L801B2F18:
    lui $v0, %hi(leviathan_targets)
    lh $v0, %lo(leviathan_targets)($v0)
    nop
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2F3C
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B2F3C:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B2F18
     slti $v0, $s0, 0x14
.L801B2F4C:
    beq $v0, $zero, .L801B3060
     addu $s2, $zero, $zero
    lui $s3, %hi(D_80151CF2)
    addiu $s3, $s3, %lo(D_80151CF2)
    addu $s4, $zero, $zero
.L801B2F60:
    lui $v0, %hi(leviathan_targets)
    lh $v0, %lo(leviathan_targets)($v0)
    nop
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3034
     nop
    lui $a0, %hi(DrawLeviathanSplashTask)
    addiu $a0, $a0, %lo(DrawLeviathanSplashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s2, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s4
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    lui $v1, %hi(leviathan_caster_model)
    lw $v1, %lo(leviathan_caster_model)($v1)
    andi $v0, $v0, 0x3FF
    lh $s0, 0x162($v1)
    addiu $v0, $v0, 0x600
    addu $s0, $s0, $v0
    andi $s0, $s0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    lh $v1, 0x0($s3)
    nop
    mult $v0, $v1
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s1)
    addiu $v0, $zero, -0x320
    sh $v0, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s1)
    lh $v1, 0x0($s3)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s1)
.L801B3034:
    addiu $s3, $s3, 0xB9C
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B2F60
     addiu $s4, $s4, 0xB9C
    j .L801B3060
     nop
.L801B3050:
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s5)
.L801B3060:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B3070:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_riva 801B309C StageLeviathanSummon
# WHAT IT DOES: Sets the summon up: its textures, its place, its timetable and its camera.
# HOW: The summon's space lies in the middle between the targets, 5000 before them, and is turned round when they are on the near side of the
#      caster. One of two camera scripts is taken by chance.
# Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the summon's own space, and the running tasks.
.section .text.StageLeviathanSummon, "ax", @progbits
.globl StageLeviathanSummon
StageLeviathanSummon:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(leviathan_textures)
    addiu $a0, $a0, %lo(leviathan_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x24($sp)
    jal EffectTexturesLoad
     sw $s2, 0x20($sp)
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    lui $at, %hi(D_801F49D4)
    sw $zero, %lo(D_801F49D4)($at)
    lui $at, %hi(D_801F49D8)
    sw $zero, %lo(D_801F49D8)($at)
    lui $at, %hi(leviathan_targets)
    sh $s0, %lo(leviathan_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3148
     addiu $v0, $v1, -0x1388
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801DD266)
    sh $v0, %lo(D_801DD266)($at)
    addiu $v0, $v1, 0x1388
.L801B3148:
    lui $at, %hi(D_801F49DC)
    sw $v0, %lo(D_801F49DC)($at)
    lui $a0, %hi(leviathan_turn)
    addiu $a0, $a0, %lo(leviathan_turn)
    lui $s2, %hi(leviathan_matrix)
    addiu $s2, $s2, %lo(leviathan_matrix)
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    lui $a0, %hi(LeadLeviathanSummon)
    addiu $a0, $a0, %lo(LeadLeviathanSummon)
    lui $at, %hi(leviathan_targets)
    sh $s0, %lo(leviathan_targets)($at)
    addu $s0, $s1, $zero
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    addu $v0, $v0, $v1
    lui $at, %hi(leviathan_caster_model)
    sw $v0, %lo(leviathan_caster_model)($at)
    ori $v0, $zero, 0x3
    addiu $v1, $v1, 0x22D4
    lui $at, %hi(leviathan_caster)
    sh $s0, %lo(leviathan_caster)($at)
    lui $at, %hi(leviathan_actor)
    sh $v0, %lo(leviathan_actor)($at)
    lui $at, %hi(leviathan_actor_model)
    sw $v1, %lo(leviathan_actor_model)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    addiu $v1, $zero, -0x7D0
    sh $zero, 0x4($v0)
    sh $v1, 0x6($v0)
    sh $zero, 0x8($v0)
    sh $s0, 0x1E($v0)
    jal func_80042BE0
     sh $a0, 0x1C($v0)
    andi $v0, $v0, 0x100
    lui $a0, %hi(leviathan_other_camera_script)
    addiu $a0, $a0, %lo(leviathan_other_camera_script)
    beq $v0, $zero, .L801B322C
     addu $a1, $s2, $zero
    lui $a0, %hi(leviathan_camera_script)
    addiu $a0, $a0, %lo(leviathan_camera_script)
.L801B322C:
    jal StartLeviathanCameraScript
     addu $a2, $s1, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
