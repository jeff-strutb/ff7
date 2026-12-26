# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B6AE0 LeadBahamutZeroSummon
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. Behind a white screen the stage is hidden and the enemies'
#      animations are halted; space opens and the view turns round the Earth; the sun comes out; light gathers, the breath goes down and strikes the
#      Earth; the sky bursts open; the stage comes back for ten frames, then the blast covers it. New textures are loaded behind the white in
#      between. Then all targets are hit. In every frame it also works out the view of the summon's own space.
# Entry: nothing; the running task counts the frames. Exit: the matrix bahamut_zero_view, the tasks it starts.
.section .text.LeadBahamutZeroSummon, "ax", @progbits
.globl LeadBahamutZeroSummon
LeadBahamutZeroSummon:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(bahamut_zero_space)
    addiu $a1, $a1, %lo(bahamut_zero_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(bahamut_zero_view)
    addiu $a2, $a2, %lo(bahamut_zero_view)
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s4, $v0, $s0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B72FC
     nop
    lh $s3, 0x2($s4)
    nop
    slti $v0, $s3, 0x5
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0x5
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B6C90
     nop
    bne $s3, $zero, .L801B6B90
     ori $v0, $zero, 0x1C
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x7
    sh $v0, 0x10($v1)
    lui $v0, %hi(bahamut_zero_archive)
    addiu $v0, $v0, %lo(bahamut_zero_archive)
    sw $v0, 0xC($v1)
    ori $v0, $zero, 0x1C
.L801B6B90:
    bne $s3, $v0, .L801B6BF8
     nop
    jal WaitForEffectLoad
     nop
    lui $s0, %hi(D_801B7A40)
    addiu $s0, $s0, %lo(D_801B7A40)
    addiu $s2, $s0, -0x4
    lw $a1, 0x0($s0)
    addiu $s1, $s0, 0x4
    sll $a1, $a1, 2
    addu $a0, $a1, $s2
    jal ImageQueueLoad
     addu $a1, $a1, $s1
    lw $a1, 0x4($s0)
    nop
    sll $a1, $a1, 2
    addu $a0, $a1, $s2
    jal ImageQueueLoad
     addu $a1, $a1, $s1
    lui $a1, %hi(D_801B7A48)
    lw $a1, %lo(D_801B7A48)($a1)
    nop
    sll $a1, $a1, 2
    addu $a0, $a1, $s2
    jal ImageQueueLoad
     addu $a1, $a1, $s1
.L801B6BF8:
    bne $s3, $zero, .L801B6C0C
     ori $v0, $zero, 0x1D
    jal FadeScreenToWhite
     ori $a0, $zero, 0x19
    ori $v0, $zero, 0x1D
.L801B6C0C:
    bne $s3, $v0, .L801B6C68
     nop
    ori $s0, $zero, 0x4
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $v1, %hi(D_80154779)
    addiu $v1, $v1, %lo(D_80154779)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B6C34:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(bahamut_zero_kept_display_flags)
    addiu $at, $at, %lo(bahamut_zero_kept_display_flags)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B6C34
     addiu $v1, $v1, 0xB9C
.L801B6C68:
    bne $s3, $zero, .L801B72EC
     ori $v0, $zero, 0x2A4
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2A2
    jal PlayEffectSound
     ori $a3, $zero, 0x2A3
    j .L801B72EC
     nop
.L801B6C90:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x14
    beq $v0, $zero, .L801B6D0C
     ori $v0, $zero, 0x5
    bne $s3, $v0, .L801B6CB0
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xF
.L801B6CB0:
    bne $s3, $zero, .L801B72EC
     nop
    lui $a0, %hi(DrawBahamutZeroEarthTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroEarthTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroStarsTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroStarsTask)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sh $zero, 0x8($v0)
    sh $zero, 0x6($v0)
    sh $zero, 0x4($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0xE($v0)
    jal StartEffectTask
     sh $zero, 0xC($v0)
    lui $a0, %hi(DrawBahamutZeroNebulaeTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroNebulaeTask)
    jal StartEffectTask
     nop
    j .L801B72EC
     nop
.L801B6D0C:
    addiu $s3, $s3, -0x14
    slti $v0, $s3, 0xB4
    beq $v0, $zero, .L801B6D2C
     nop
    jal RollBahamutZeroView
     addu $a0, $s3, $zero
    j .L801B72EC
     nop
.L801B6D2C:
    addiu $s3, $s3, -0xB4
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B6D80
     nop
    bne $s3, $zero, .L801B6D58
     ori $v0, $zero, 0x5
    lui $a0, %hi(StartBahamutZeroSunTask)
    addiu $a0, $a0, %lo(StartBahamutZeroSunTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x5
.L801B6D58:
    bne $s3, $v0, .L801B72EC
     ori $v0, $zero, 0x2A7
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2A5
    jal PlayEffectSound
     ori $a3, $zero, 0x2A6
    j .L801B72EC
     nop
.L801B6D80:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0xF
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0xA
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0xF
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0x14
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0x14
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0x14
    slti $v0, $s3, 0x1E
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B6E14
     nop
    bne $s3, $zero, .L801B72EC
     nop
    lui $a0, %hi(StartBahamutZeroGatherRaysTask)
    addiu $a0, $a0, %lo(StartBahamutZeroGatherRaysTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroGatherGlowTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroGatherGlowTask)
    jal StartEffectTask
     nop
    j .L801B72EC
     nop
.L801B6E14:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B72EC
     addiu $s3, $s3, -0xF
    slti $v0, $s3, 0x5A
    beq $v0, $zero, .L801B6EAC
     nop
    bne $s3, $zero, .L801B6E6C
     ori $v0, $zero, 0x4B
    lui $a0, %hi(StartBahamutZeroBreathRingsTask)
    addiu $a0, $a0, %lo(StartBahamutZeroBreathRingsTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroBreathBallTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBreathBallTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartBahamutZeroBreathStreaksTask)
    addiu $a0, $a0, %lo(StartBahamutZeroBreathStreaksTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x4B
.L801B6E6C:
    bne $s3, $v0, .L801B6E84
     nop
    lui $a0, %hi(DrawBahamutZeroBreathTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBreathTask)
    jal StartEffectTask
     nop
.L801B6E84:
    bne $s3, $zero, .L801B72EC
     ori $v0, $zero, 0x2AA
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2A8
    jal PlayEffectSound
     ori $a3, $zero, 0x2A9
    j .L801B72EC
     nop
.L801B6EAC:
    addiu $s3, $s3, -0x5A
    slti $v0, $s3, 0x37
    beq $v0, $zero, .L801B6F68
     ori $v0, $zero, 0xF
    bne $s3, $v0, .L801B6EE8
     ori $v0, $zero, 0x23
    lui $a0, %hi(DrawBahamutZeroFirstImpactTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroFirstImpactTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroSecondImpactTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroSecondImpactTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x23
.L801B6EE8:
    bne $s3, $v0, .L801B6F14
     ori $v0, $zero, 0x2E
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x8
    sh $v0, 0x10($v1)
    lui $v0, %hi(bahamut_zero_sky_archive)
    addiu $v0, $v0, %lo(bahamut_zero_sky_archive)
    sw $v0, 0xC($v1)
    ori $v0, $zero, 0x2E
.L801B6F14:
    bne $s3, $v0, .L801B6F28
     ori $v0, $zero, 0x34
    jal FadeScreenToWhite
     ori $a0, $zero, 0x6
    ori $v0, $zero, 0x34
.L801B6F28:
    bne $s3, $v0, .L801B72EC
     nop
    jal WaitForEffectLoad
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801C1680)
    addiu $a0, $a0, %lo(D_801C1680)
    lw $v0, 0x0($a0)
    addu $a3, $zero, $zero
    addiu $a0, $a0, -0x4
    sll $v0, $v0, 2
    jal EffectTexturesLoad
     addu $a0, $v0, $a0
    j .L801B72EC
     nop
.L801B6F68:
    addiu $s3, $s3, -0x37
    slti $v0, $s3, 0x46
    beq $v0, $zero, .L801B7088
     nop
    bne $s3, $zero, .L801B6FDC
     ori $v0, $zero, 0x19
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $a0, $zero, 0x6
    ori $v0, $zero, 0x9
    sh $v0, 0x10($v1)
    lui $v0, %hi(bahamut_zero_archive)
    addiu $v0, $v0, %lo(bahamut_zero_archive)
    jal FadeScreenFromWhite
     sw $v0, 0xC($v1)
    lui $a0, %hi(DrawBahamutZeroSkyTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroSkyTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(BlackenBahamutZeroViewTask)
    addiu $a0, $a0, %lo(BlackenBahamutZeroViewTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroSkyGlintTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroSkyGlintTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x19
.L801B6FDC:
    bne $s3, $v0, .L801B6FF8
     ori $v0, $zero, 0x37
    lui $a0, %hi(DrawBahamutZeroSkyGlowTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroSkyGlowTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x37
.L801B6FF8:
    bne $s3, $v0, .L801B7034
     ori $v0, $zero, 0x39
    jal WaitForEffectLoad
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801B7A40)
    addiu $a0, $a0, %lo(D_801B7A40)
    lw $v0, 0x0($a0)
    addu $a3, $zero, $zero
    addiu $a0, $a0, -0x4
    sll $v0, $v0, 2
    jal EffectTexturesLoad
     addu $a0, $v0, $a0
    ori $v0, $zero, 0x39
.L801B7034:
    bne $s3, $v0, .L801B7060
     ori $v0, $zero, 0xA
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $v0, $zero, 0xA
    sh $v0, 0x10($v1)
    lui $v0, %hi(bahamut_zero_archive)
    addiu $v0, $v0, %lo(bahamut_zero_archive)
    sw $v0, 0xC($v1)
    ori $v0, $zero, 0xA
.L801B7060:
    bne $s3, $v0, .L801B72EC
     ori $v0, $zero, 0x2AD
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2AB
    jal PlayEffectSound
     ori $a3, $zero, 0x2AC
    j .L801B72EC
     nop
.L801B7088:
    addiu $s3, $s3, -0x46
    slti $v0, $s3, 0xA
    beq $v0, $zero, .L801B717C
     nop
    bne $s3, $zero, .L801B7154
     ori $v0, $zero, 0x9
    ori $a0, $zero, 0x1000
    ori $a1, $zero, 0xA
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal FadeStageBrightness
     ori $s0, $zero, 0x4
    ori $v1, $zero, 0x2E70
.L801B70E8:
    lui $at, %hi(bahamut_zero_kept_display_flags)
    addiu $at, $at, %lo(bahamut_zero_kept_display_flags)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B70E8
     addiu $v1, $v1, 0xB9C
    bne $s3, $zero, .L801B7154
     ori $v0, $zero, 0x9
    jal WaitForEffectLoad
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801B7A50)
    addiu $a0, $a0, %lo(D_801B7A50)
    lw $v0, 0x0($a0)
    addu $a3, $zero, $zero
    addiu $a0, $a0, -0x14
    sll $v0, $v0, 2
    jal EffectTexturesLoad
     addu $a0, $v0, $a0
    ori $v0, $zero, 0x9
.L801B7154:
    bne $s3, $v0, .L801B72EC
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B72EC
     nop
.L801B717C:
    addiu $s3, $s3, -0xA
    slti $v0, $s3, 0x5A
    beq $v0, $zero, .L801B7284
     nop
    bne $s3, $zero, .L801B71F0
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_801B7A50)
    addiu $v1, $v1, %lo(D_801B7A50)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x14
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(sparks)
    sw $v0, %lo(sparks)($at)
    jal ClearBahamutZeroSparks
     nop
    lui $a0, %hi(DrawBahamutZeroStrikeTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroStrikeTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartBahamutZeroBombsTask)
    addiu $a0, $a0, %lo(StartBahamutZeroBombsTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunBahamutZeroSparksTask)
    addiu $a0, $a0, %lo(RunBahamutZeroSparksTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801B71F0:
    bne $s3, $v0, .L801B724C
     ori $v0, $zero, 0x3C
    lui $a0, %hi(DrawBahamutZeroBlastGlowTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBlastGlowTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroBlastShellTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBlastShellTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutZeroBlastTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBlastTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartBahamutZeroBlastRingsTask)
    addiu $a0, $a0, %lo(StartBahamutZeroBlastRingsTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartBahamutZeroBlastLinesTask)
    addiu $a0, $a0, %lo(StartBahamutZeroBlastLinesTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x3C
.L801B724C:
    bne $s3, $v0, .L801B725C
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0xF
.L801B725C:
    bne $s3, $zero, .L801B72EC
     ori $v0, $zero, 0x2B0
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2AE
    jal PlayEffectSound
     ori $a3, $zero, 0x2AF
    j .L801B72EC
     nop
.L801B7284:
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xF
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    addu $s0, $zero, $zero
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B72AC:
    lui $v0, %hi(bahamut_zero_targets)
    lw $v0, %lo(bahamut_zero_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B72D0
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B72D0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B72AC
     addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B72EC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B72FC:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
