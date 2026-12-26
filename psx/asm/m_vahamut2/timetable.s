# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B7610 RunNeoBahamutSummon
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. A picture of the ground is made, lightning flashes round a piece
#      of it and the stage goes dark; the piece is torn out with the targets on it and climbs through clouds that part. Over the sea of clouds
#      the summon rises, light gathers at its mouth, and the breath blows the piece of ground up. The stage comes back, and stones and targets
#      fall down on it. New textures are loaded behind the white in between. Then all targets are hit. In every frame it also works out the
#      view of the summon's own space.
# Entry: nothing; the running task counts the frames. Exit: the matrix neo_bahamut_view, the tasks it starts.
.section .text.RunNeoBahamutSummon, "ax", @progbits
.globl RunNeoBahamutSummon
RunNeoBahamutSummon:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(neo_bahamut_space)
    addiu $a1, $a1, %lo(neo_bahamut_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(neo_bahamut_view)
    addiu $a2, $a2, %lo(neo_bahamut_view)
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7C30
     nop
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801B76A8
     nop
    bne $s0, $zero, .L801B7690
     ori $v0, $zero, 0x4
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
.L801B7690:
    bne $s0, $v0, .L801B7C20
     nop
    jal PrepareNeoBahamutGroundPictures
     nop
    j .L801B7C20
     nop
.L801B76A8:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B7758
     nop
    bne $s0, $zero, .L801B7708
     ori $v0, $zero, 0x5
    lui $a0, %hi(StartNeoBahamutLightning)
    addiu $a0, $a0, %lo(StartNeoBahamutLightning)
    jal StartEffectTask
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $a0, $zero, 0x32
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x14
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x5
    sh $v0, 0x10($v1)
    lui $v0, %hi(neo_bahamut_textures)
    addiu $v0, $v0, %lo(neo_bahamut_textures)
    jal StartNeoBahamutShake
     sw $v0, 0xC($v1)
    ori $v0, $zero, 0x5
.L801B7708:
    bne $s0, $v0, .L801B7730
     ori $a0, $zero, 0x800
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x19
.L801B7730:
    bne $s0, $zero, .L801B7C20
     ori $v0, $zero, 0x28A
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x288
    jal PlayEffectSound
     ori $a3, $zero, 0x289
    j .L801B7C20
     nop
.L801B7758:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B7794
     ori $v0, $zero, 0x9
    bne $s0, $v0, .L801B7C20
     ori $a0, $zero, 0x3F0
    addu $a1, $zero, $zero
    lui $a3, %hi(StartNeoBahamutTargetRide)
    addiu $a3, $a3, %lo(StartNeoBahamutTargetRide)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal ToggleNeoBahamutTargetShadows
     nop
    j .L801B7C20
     nop
.L801B7794:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B77F8
     nop
    bne $s0, $zero, .L801B7C20
     nop
    lui $a0, %hi(RunNeoBahamutGroundBlock)
    addiu $a0, $a0, %lo(RunNeoBahamutGroundBlock)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartNeoBahamutDust)
    addiu $a0, $a0, %lo(StartNeoBahamutDust)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartNeoBahamutCrumblingStones)
    addiu $a0, $a0, %lo(StartNeoBahamutCrumblingStones)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x64
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x2D
    jal StartNeoBahamutShake
     addu $a3, $zero, $zero
    j .L801B7C20
     nop
.L801B77F8:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B7850
     ori $v0, $zero, 0x12
    bne $s0, $v0, .L801B7C20
     nop
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(neo_bahamut_textures)
    addiu $a0, $a0, %lo(neo_bahamut_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B7C20
     nop
.L801B7850:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x64
    beq $v0, $zero, .L801B79B0
     nop
    bne $s0, $zero, .L801B78AC
     ori $v0, $zero, 0xF
    lui $a0, %hi(RunNeoBahamutFirstClouds)
    addiu $a0, $a0, %lo(RunNeoBahamutFirstClouds)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunNeoBahamutSkyMask)
    addiu $a0, $a0, %lo(RunNeoBahamutSkyMask)
    jal StartEffectTask
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x6
    sh $v0, 0x10($v1)
    lui $v0, %hi(neo_bahamut_textures)
    addiu $v0, $v0, %lo(neo_bahamut_textures)
    sw $v0, 0xC($v1)
    ori $v0, $zero, 0xF
.L801B78AC:
    bne $s0, $v0, .L801B78F8
     ori $v0, $zero, 0x1E
    lui $a0, %hi(RunNeoBahamutPartingClouds)
    addiu $a0, $a0, %lo(RunNeoBahamutPartingClouds)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $v1, $zero, 0x2580
    sh $v1, 0x4($v0)
    addiu $v1, $zero, -0x4E20
    sh $v1, 0x6($v0)
    ori $v1, $zero, 0x1F00
    sh $zero, 0x8($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $v1, 0x18($v0)
    ori $v0, $zero, 0x1E
.L801B78F8:
    bne $s0, $v0, .L801B7914
     ori $v0, $zero, 0x50
    lui $a0, %hi(StartNeoBahamutLightLines)
    addiu $a0, $a0, %lo(StartNeoBahamutLightLines)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x50
.L801B7914:
    bne $s0, $v0, .L801B7928
     ori $v0, $zero, 0x5A
    jal FadeScreenToWhite
     ori $a0, $zero, 0xA
    ori $v0, $zero, 0x5A
.L801B7928:
    bne $s0, $v0, .L801B7950
     ori $v0, $zero, 0x62
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    ori $v0, $zero, 0x62
.L801B7950:
    bne $s0, $v0, .L801B7C20
     nop
    jal WaitForEffectLoad
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s0, %hi(D_801B7DD8)
    addiu $s0, $s0, %lo(D_801B7DD8)
    addu $a3, $zero, $zero
    lw $a0, 0x0($s0)
    addiu $s0, $s0, -0x4
    sll $a0, $a0, 2
    jal EffectTexturesLoad
     addu $a0, $a0, $s0
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801B7DDC)
    lw $a0, %lo(D_801B7DDC)($a0)
    addu $a3, $zero, $zero
    sll $a0, $a0, 2
    jal EffectTexturesLoad
     addu $a0, $a0, $s0
    j .L801B7C20
     nop
.L801B79B0:
    addiu $s0, $s0, -0x64
    slti $v0, $s0, 0x37
    beq $v0, $zero, .L801B7A14
     nop
    bne $s0, $zero, .L801B7C20
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xF
    lui $a0, %hi(RunNeoBahamutCloudSea)
    addiu $a0, $a0, %lo(RunNeoBahamutCloudSea)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunNeoBahamutSky)
    addiu $a0, $a0, %lo(RunNeoBahamutSky)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x28D
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x28B
    jal PlayEffectSound
     ori $a3, $zero, 0x28C
    j .L801B7C20
     nop
.L801B7A14:
    addiu $s0, $s0, -0x37
    slti $v0, $s0, 0xA3
    bne $v0, $zero, .L801B7C20
     addiu $s0, $s0, -0xA3
    slti $v0, $s0, 0x2A
    beq $v0, $zero, .L801B7A8C
     nop
    bne $s0, $zero, .L801B7C20
     nop
    lui $a0, %hi(StartNeoBahamutGatheringLights)
    addiu $a0, $a0, %lo(StartNeoBahamutGatheringLights)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunNeoBahamutBreathGlow)
    addiu $a0, $a0, %lo(RunNeoBahamutBreathGlow)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartNeoBahamutBlueRays)
    addiu $a0, $a0, %lo(StartNeoBahamutBlueRays)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x290
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x28E
    jal PlayEffectSound
     ori $a3, $zero, 0x28F
    j .L801B7C20
     nop
.L801B7A8C:
    addiu $s0, $s0, -0x2A
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B7ABC
     nop
    bne $s0, $zero, .L801B7C20
     nop
    lui $a0, %hi(RunNeoBahamutBreath)
    addiu $a0, $a0, %lo(RunNeoBahamutBreath)
    jal StartEffectTask
     nop
    j .L801B7C20
     nop
.L801B7ABC:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B7AEC
     nop
    bne $s0, $zero, .L801B7C20
     nop
    lui $a0, %hi(StartNeoBahamutBlownStones)
    addiu $a0, $a0, %lo(StartNeoBahamutBlownStones)
    jal StartEffectTask
     nop
    j .L801B7C20
     nop
.L801B7AEC:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0x1E
    bne $v0, $zero, .L801B7C20
     addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x28
    beq $v0, $zero, .L801B7BA8
     nop
    bne $s0, $zero, .L801B7B44
     ori $v0, $zero, 0x14
    lui $a0, %hi(RunNeoBahamutFlash)
    addiu $a0, $a0, %lo(RunNeoBahamutFlash)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartNeoBahamutFallingStones)
    addiu $a0, $a0, %lo(StartNeoBahamutFallingStones)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartNeoBahamutYellowRays)
    addiu $a0, $a0, %lo(StartNeoBahamutYellowRays)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x14
.L801B7B44:
    bne $s0, $v0, .L801B7B58
     ori $v0, $zero, 0x27
    jal FadeScreenToWhite
     ori $a0, $zero, 0xA
    ori $v0, $zero, 0x27
.L801B7B58:
    bne $s0, $v0, .L801B7B80
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal ToggleNeoBahamutTargetShadows
     nop
.L801B7B80:
    bne $s0, $zero, .L801B7C20
     ori $v0, $zero, 0x293
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x291
    jal PlayEffectSound
     ori $a3, $zero, 0x292
    j .L801B7C20
     nop
.L801B7BA8:
    addiu $s0, $s0, -0x28
    bgtz $s0, .L801B7BCC
     nop
    bne $s0, $zero, .L801B7C20
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xA
    j .L801B7C20
     nop
.L801B7BCC:
    lui $a0, %hi(D_80154779)
    lbu $a0, %lo(D_80154779)($a0)
    jal MagicNothing
     addu $s0, $zero, $zero
.L801B7BDC:
    lui $v0, %hi(neo_bahamut_targets)
    lw $v0, %lo(neo_bahamut_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B7C00
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B7C00:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B7BDC
     addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    j .L801B7C30
     sh $v0, 0x0($s1)
.L801B7C20:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B7C30:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B7C4C SetUpNeoBahamutScene
# WHAT IT DOES: Starts the summon.
# HOW: Loads its textures and makes its own space, which lies at the middle of the targets and is turned round when they stand behind the summoner. A
#      second space is made for the breath, which points a little down from the mouth. Then the flight, one of two camera scripts and the timetable
#      are started, and the rain is hidden.
# Entry: the targets as bits, the summoner. Exit: nothing.
.section .text.SetUpNeoBahamutScene, "ax", @progbits
.globl SetUpNeoBahamutScene
SetUpNeoBahamutScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(neo_bahamut_textures)
    addiu $a0, $a0, %lo(neo_bahamut_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(neo_bahamut_targets)
    sw $a0, %lo(neo_bahamut_targets)($at)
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
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B7CD8
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801EEDD2)
    sh $v0, %lo(D_801EEDD2)($at)
.L801B7CD8:
    lui $a0, %hi(neo_bahamut_turn)
    addiu $a0, $a0, %lo(neo_bahamut_turn)
    lui $s0, %hi(neo_bahamut_space)
    addiu $s0, $s0, %lo(neo_bahamut_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a1, %hi(breath_space)
    addiu $a1, $a1, %lo(breath_space)
    lh $v1, 0x14($sp)
    addiu $v0, $zero, -0x15
    sh $v0, 0x10($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    lui $at, %hi(D_801EEDF4)
    sw $v1, %lo(D_801EEDF4)($at)
    jal RotMatrixYXZ
     addiu $a0, $sp, 0x10
    lui $v0, %hi(neo_bahamut_mouth)
    lh $v0, %lo(neo_bahamut_mouth)($v0)
    lui $v1, %hi(D_801EEDFA)
    lh $v1, %lo(D_801EEDFA)($v1)
    lui $a1, %hi(D_801EEDFC)
    lh $a1, %lo(D_801EEDFC)($a1)
    lui $a0, %hi(MoveNeoBahamut)
    addiu $a0, $a0, %lo(MoveNeoBahamut)
    lui $at, %hi(D_801F1AF4)
    sw $v0, %lo(D_801F1AF4)($at)
    lui $at, %hi(D_801F1AF8)
    sw $v1, %lo(D_801F1AF8)($at)
    lui $at, %hi(D_801F1AFC)
    sw $a1, %lo(D_801F1AFC)($at)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(second_camera_script)
    addiu $a0, $a0, %lo(second_camera_script)
    beq $v0, $zero, .L801B7D80
     addu $a1, $s0, $zero
    lui $a0, %hi(first_camera_script)
    addiu $a0, $a0, %lo(first_camera_script)
.L801B7D80:
    jal CameraScriptStart
     addu $a2, $s1, $zero
    lui $a0, %hi(RunNeoBahamutSummon)
    addiu $a0, $a0, %lo(RunNeoBahamutSummon)
    jal StartEffectTask
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $a0, %hi(D_80154779)
    lbu $a0, %lo(D_80154779)($a0)
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal MagicNothing
     nop
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
