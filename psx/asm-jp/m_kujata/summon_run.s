# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B811C FlashKjataScreenWhite
# WHAT IT DOES: Makes the screen white when the summon begins and brings it back from frame 12 on.
# HOW: Counts its own frames from 0. In frame 0 it has the white come up over 7 frames, in frame 12 it has it go
#      again over 10 and ends. Nothing happens while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.FlashKjataScreenWhite, "ax", @progbits
.globl FlashKjataScreenWhite
FlashKjataScreenWhite:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B8194
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B8164
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x7
.L801B8164:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B8184
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B8184:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B8194:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kujata 801B81A8 RunKjataStillModel
# WHAT IT DOES: Draws one still model for 105 frames while Kjata is there.
# HOW: It has a place of its own in the order, after the list of depths.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataStillModel, "ax", @progbits
.globl RunKjataStillModel
RunKjataStillModel:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a1, %hi(still_model_place)
    addiu $a1, $a1, %lo(still_model_place)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(still_model_view)
    lw $a2, %lo(still_model_view)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(still_model_view)
    lw $a0, %lo(still_model_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(still_model_view)
    lw $a0, %lo(still_model_view)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(still_model_request)
    addiu $a0, $a0, %lo(still_model_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B826C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x69
    bne $v0, $zero, .L801B826C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B826C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kujata 801B8280 RunKjataSummon
# WHAT IT DOES: Runs the summon: starts every part of it at its frame.
# HOW: The frames are counted off span by span: the stage darkens (5), lightning (10 and 35), the shell comes together
#      and stands (30), bursts (20), a pause (20), its lights are drawn in (15), the ground glows (30), lights jump to the
#      summon's place (25), more textures come in (25), circles (15), Kjata stands there (30), the ground goes in waves
#      (45), the targets are hit (30).
# Entry: nothing. Exit: the battle is told of the summon's place and of its end; the task ends itself.
.section .text.RunKjataSummon, "ax", @progbits
.globl RunKjataSummon
RunKjataSummon:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(summon_view)
    addiu $a2, $a2, %lo(summon_view)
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
    bne $v0, $zero, .L801B8880
     nop
    lh $s1, 0x2($s4)
    nop
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801B833C
     nop
    bne $s1, $zero, .L801B87F8
     ori $a0, $zero, 0xA00
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    lui $a0, %hi(FlashKjataScreenWhite)
    addiu $a0, $a0, %lo(FlashKjataScreenWhite)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B833C:
    addiu $s1, $s1, -0x5
    slti $v0, $s1, 0xA
    beq $v0, $zero, .L801B83B4
     nop
    bne $s1, $zero, .L801B8394
     ori $v0, $zero, 0x5
    lui $a0, %hi(StartKjataLightning)
    addiu $a0, $a0, %lo(StartKjataLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s0
    ori $v0, $zero, 0xA
    lui $a0, %hi(RunKjataLightning)
    addiu $a0, $a0, %lo(RunKjataLightning)
    jal StartEffectTask
     sh $v0, 0x0($v1)
    lui $a0, %hi(StartKjataFlashes)
    addiu $a0, $a0, %lo(StartKjataFlashes)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x5
.L801B8394:
    bne $s1, $v0, .L801B87F8
     ori $v0, $zero, 0x271
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x26F
    j .L801B87F0
     ori $a3, $zero, 0x270
.L801B83B4:
    addiu $s1, $s1, -0xA
    slti $v0, $s1, 0x23
    beq $v0, $zero, .L801B83E4
     nop
    bne $s1, $zero, .L801B87F8
     nop
    lui $a0, %hi(MeasureKjataShell)
    addiu $a0, $a0, %lo(MeasureKjataShell)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B83E4:
    addiu $s1, $s1, -0x23
    slti $v0, $s1, 0x1E
    beq $v0, $zero, .L801B8424
     ori $v0, $zero, 0xF
    bne $s1, $v0, .L801B87F8
     nop
    lui $a0, %hi(stage_shell_colour)
    addiu $a0, $a0, %lo(stage_shell_colour)
    jal StartKjataStageColour
     ori $a1, $zero, 0x5
    lui $a0, %hi(RunKjataShell)
    addiu $a0, $a0, %lo(RunKjataShell)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B8424:
    addiu $s1, $s1, -0x1E
    slti $v0, $s1, 0x14
    beq $v0, $zero, .L801B84A0
     ori $v0, $zero, 0xA
    bne $s1, $v0, .L801B846C
     ori $v0, $zero, 0xF
    lui $a0, %hi(StartKjataRays)
    addiu $a0, $a0, %lo(StartKjataRays)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x274
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x272
    jal PlayEffectSound
     ori $a3, $zero, 0x273
    ori $v0, $zero, 0xF
.L801B846C:
    bne $s1, $v0, .L801B87F8
     nop
    lui $a0, %hi(RunKjataShellFlash)
    addiu $a0, $a0, %lo(RunKjataShellFlash)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    sll $v0, $v0, 5
    addu $v1, $v0, $s0
    addiu $v0, $zero, -0x3E8
    sh $zero, 0x4($v1)
    sh $v0, 0x6($v1)
    j .L801B87FC
     sh $zero, 0x8($v1)
.L801B84A0:
    addiu $s1, $s1, -0x14
    slti $v0, $s1, 0x14
    bne $v0, $zero, .L801B87F8
     nop
    addiu $s1, $s1, -0x14
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B84F0
     nop
    bne $s1, $zero, .L801B87F8
     nop
    lui $a0, %hi(stage_gathering_colour)
    addiu $a0, $a0, %lo(stage_gathering_colour)
    jal StartKjataStageColour
     ori $a1, $zero, 0x5
    lui $a0, %hi(RunKjataGatheringLights)
    addiu $a0, $a0, %lo(RunKjataGatheringLights)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B84F0:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x1E
    beq $v0, $zero, .L801B855C
     nop
    bne $s1, $zero, .L801B87F8
     nop
    lui $a0, %hi(RunKjataGroundGlow)
    addiu $a0, $a0, %lo(RunKjataGroundGlow)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    sll $v0, $v0, 5
    addu $v1, $v0, $s0
    lui $a0, %hi(StartKjataGroundBursts)
    addiu $a0, $a0, %lo(StartKjataGroundBursts)
    sh $zero, 0x8($v1)
    sh $zero, 0x6($v1)
    sh $zero, 0x4($v1)
    sh $zero, 0x10($v1)
    sh $zero, 0xE($v1)
    jal StartEffectTask
     sh $zero, 0xC($v1)
    lui $a0, %hi(StartKjataGlints)
    addiu $a0, $a0, %lo(StartKjataGlints)
    jal StartEffectTask
     nop
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B855C:
    addiu $s1, $s1, -0x1E
    slti $v0, $s1, 0x19
    beq $v0, $zero, .L801B8604
     nop
    bne $s1, $zero, .L801B85A0
     ori $v0, $zero, 0x1
    lui $a0, %hi(stage_jump_colour)
    addiu $a0, $a0, %lo(stage_jump_colour)
    jal StartKjataStageColour
     ori $a1, $zero, 0x5
    jal ClearKjataTrailLights
     nop
    lui $a0, %hi(StartKjataJumpingLights)
    addiu $a0, $a0, %lo(StartKjataJumpingLights)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801B85A0:
    bne $s1, $v0, .L801B85B8
     nop
    lui $a0, %hi(RunKjataTrailLights)
    addiu $a0, $a0, %lo(RunKjataTrailLights)
    jal StartEffectTask
     nop
.L801B85B8:
    bne $s1, $zero, .L801B85E4
     ori $v0, $zero, 0xF
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $s2, $v0, $zero
    ori $v0, $zero, 0x4
    sh $v0, 0x10($s2)
    lui $v0, %hi(kjata_textures)
    addiu $v0, $v0, %lo(kjata_textures)
    sw $v0, 0xC($s2)
    ori $v0, $zero, 0xF
.L801B85E4:
    bne $s1, $v0, .L801B87F8
     ori $v0, $zero, 0x277
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x275
    j .L801B87F0
     ori $a3, $zero, 0x276
.L801B8604:
    addiu $s1, $s1, -0x19
    slti $v0, $s1, 0x19
    beq $v0, $zero, .L801B8668
     ori $v0, $zero, 0x18
    bne $s1, $v0, .L801B87F8
     nop
    jal WaitForEffectLoad
     ori $s0, $zero, 0x1
    lui $s3, %hi(kjata_textures)
    addiu $s3, $s3, %lo(kjata_textures)
    addiu $s2, $s3, 0x4
    addu $a1, $zero, $zero
.L801B8634:
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    lw $a0, 0x0($s2)
    addiu $s2, $s2, 0x4
    addiu $s0, $s0, 0x1
    sll $a0, $a0, 2
    jal EffectTexturesLoad
     addu $a0, $a0, $s3
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B8634
     addu $a1, $zero, $zero
    j .L801B87FC
     addiu $s1, $s1, -0x2D
.L801B8668:
    addiu $s1, $s1, -0x19
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B8740
     nop
    bne $s1, $zero, .L801B86A4
     ori $v0, $zero, 0xE
    lui $a0, %hi(RunKjataCircle)
    addiu $a0, $a0, %lo(RunKjataCircle)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartKjataCircleRays)
    addiu $a0, $a0, %lo(StartKjataCircleRays)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0xE
.L801B86A4:
    bne $s1, $v0, .L801B87F8
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addu $s2, $v0, $zero
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(kjata_place_work)
    lw $a1, %lo(kjata_place_work)($a1)
    lui $a0, %hi(kjata_place)
    addiu $a0, $a0, %lo(kjata_place)
    jal RotTrans
     addiu $a2, $a1, 0x10
    lui $v1, %hi(kjata_place_work)
    lw $v1, %lo(kjata_place_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x8($s2)
    lui $v0, %hi(D_801EFCAA)
    lhu $v0, %lo(D_801EFCAA)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0xD00
    lui $at, %hi(D_80153FBA)
    sh $v0, %lo(D_80153FBA)($at)
    j .L801B87FC
     addiu $s1, $s1, -0x2D
.L801B8740:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x1E
    beq $v0, $zero, .L801B877C
     nop
    bne $s1, $zero, .L801B87F8
     nop
    lui $a0, %hi(RunKjataStillModel)
    addiu $a0, $a0, %lo(RunKjataStillModel)
    jal StartEffectTask
     addiu $s1, $s1, -0x2D
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    j .L801B8800
     slti $v0, $s1, 0x1E
.L801B877C:
    addiu $s1, $s1, -0x1E
    slti $v0, $s1, 0x2D
    beq $v0, $zero, .L801B87F8
     nop
    bne $s1, $zero, .L801B87C0
     ori $v0, $zero, 0x8
    lui $a0, %hi(RunKjataGroundWave)
    addiu $a0, $a0, %lo(RunKjataGroundWave)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x3F0
    addu $a1, $zero, $zero
    lui $a3, %hi(StartKjataWaveRider)
    addiu $a3, $a3, %lo(StartKjataWaveRider)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x8
.L801B87C0:
    bne $s1, $v0, .L801B87F8
     ori $a0, $zero, 0x78
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x14
    jal StartKjataShake
     ori $a3, $zero, 0xA
    ori $v0, $zero, 0x27A
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x278
    ori $a3, $zero, 0x279
.L801B87F0:
    jal PlayEffectSound
     nop
.L801B87F8:
    addiu $s1, $s1, -0x2D
.L801B87FC:
    slti $v0, $s1, 0x1E
.L801B8800:
    beq $v0, $zero, .L801B8860
     nop
    bne $s1, $zero, .L801B8848
     ori $v0, $zero, 0x1C
    addu $s0, $zero, $zero
.L801B8814:
    lui $v0, %hi(summon_targets)
    lw $v0, %lo(summon_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B8838
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B8838:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B8814
     ori $v0, $zero, 0x1C
.L801B8848:
    bne $s1, $v0, .L801B8870
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B8870
     nop
.L801B8860:
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B8870:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B8880:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kujata 801B88A4 SetUpKjataScene
# WHAT IT DOES: Sets the scene for the summon and starts it.
# HOW: The space of the summon lies level with the middle of the targets; which way it is turned depends on the side the
#      caller stands on. One of two camera scripts is taken by chance.
# Entry: the targets, the actor that calls the summon. Exit: summon_space, the space of the summon; summon_targets, the targets;
#        the stage's bit 8 in stage_hide_flags.
.section .text.SetUpKjataScene, "ax", @progbits
.globl SetUpKjataScene
SetUpKjataScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(kjata_textures)
    addiu $s2, $s2, %lo(kjata_textures)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x24($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(summon_targets)
    sw $a0, %lo(summon_targets)($at)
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
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B8938
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801EFCAA)
    sh $v0, %lo(D_801EFCAA)($at)
.L801B8938:
    lui $a0, %hi(summon_turn)
    addiu $a0, $a0, %lo(summon_turn)
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $v0, 0x14($sp)
    addiu $v1, $s2, 0x8C0
    lui $at, %hi(shell_normals)
    sw $s2, %lo(shell_normals)($at)
    lui $at, %hi(shell_piece_ways)
    sw $v1, %lo(shell_piece_ways)($at)
    lui $at, %hi(D_801EFCA4)
    sw $v0, %lo(D_801EFCA4)($at)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(kjata_camera_script_b)
    addiu $a0, $a0, %lo(kjata_camera_script_b)
    beq $v0, $zero, .L801B8994
     addu $a1, $s0, $zero
    lui $a0, %hi(kjata_camera_script_a)
    addiu $a0, $a0, %lo(kjata_camera_script_a)
.L801B8994:
    jal StartKjataCameraScript
     addu $a2, $s1, $zero
    lui $a0, %hi(RunKjataSummon)
    addiu $a0, $a0, %lo(RunKjataSummon)
    jal StartEffectTask
     nop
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
