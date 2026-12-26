# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B3414 RunGreatGospel
# WHAT IT DOES: Runs Great Gospel frame by frame.
# HOW: Makes the view of the scene for this frame, also while the game is paused. Its frames are cut into spans, and most spans only wait. The
#      rain begins at once, the darkness round a ring in frame 40, the light in the sky in frame 65. Frame 105 brings the turning light, three
#      figures, the thin beams and five spots in the camera's glass. Frame 135 brings the thick beams and the sparkles on every target. After
#      30 more frames nothing of the stage is hidden any more and the task ends.
# Entry: nothing. Exit: nothing.
.section .text.RunGreatGospel, "ax", @progbits
.globl RunGreatGospel
RunGreatGospel:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(gospel_scene_matrix)
    addiu $a1, $a1, %lo(gospel_scene_matrix)
    lui $a2, %hi(gospel_view_matrix)
    addiu $a2, $a2, %lo(gospel_view_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s4, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3884
     nop
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0xE
    beq $v0, $zero, .L801B34DC
     nop
    bne $v1, $zero, .L801B3874
     ori $a0, $zero, 0x800
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lui $a0, %hi(StartGreatGospelRain)
    addiu $a0, $a0, %lo(StartGreatGospelRain)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x242
    j .L801B3874
     nop
.L801B34DC:
    addiu $v1, $v1, -0xE
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x8
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B353C
     nop
    bne $v1, $zero, .L801B3874
     nop
    lui $a0, %hi(RunGreatGospelUnusedLight)
    addiu $a0, $a0, %lo(RunGreatGospelUnusedLight)
    jal StartEffectTask
     nop
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x19
    j .L801B3874
     nop
.L801B353C:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B356C
     nop
    bne $v1, $zero, .L801B3874
     nop
    lui $a0, %hi(DrawGreatGospelSkyLight)
    addiu $a0, $a0, %lo(DrawGreatGospelSkyLight)
    jal StartEffectTask
     nop
    j .L801B3874
     nop
.L801B356C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x14
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B380C
     nop
    bne $v1, $zero, .L801B3874
     nop
    lui $a0, %hi(DrawGreatGospelTurningLight)
    addiu $a0, $a0, %lo(DrawGreatGospelTurningLight)
    jal StartEffectTask
     addu $s2, $zero, $zero
    lui $s3, 0x6666
    ori $s3, $s3, 0x6667
.L801B35C0:
    lui $a0, %hi(DrawGreatGospelFigure)
    addiu $a0, $a0, %lo(DrawGreatGospelFigure)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s1)
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sll $v1, $s2, 12
    mult $v1, $a0
    mfhi $s0
    lui $a0, 0x300C
    ori $a0, $a0, 0x301
    mult $v0, $a0
    sra $v1, $v1, 31
    subu $s0, $s0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    subu $v0, $v0, $v1
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    jal func_80042DA8
     sh $v0, 0x4($s1)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x2710
    jal func_80042DA8
     sh $v0, 0x6($s1)
    mult $v0, $s3
    ori $v1, $zero, 0x200
    sh $v1, 0xC($s1)
    sra $v1, $v0, 31
    sh $s0, 0xE($s1)
    sh $zero, 0x10($s1)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x14
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3744
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x3F
.L801B3744:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    sh $v0, 0x18($s1)
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B35C0
     nop
    lui $a0, %hi(StartGreatGospelThinBeams)
    addiu $a0, $a0, %lo(StartGreatGospelThinBeams)
    jal StartEffectTask
     addu $s2, $zero, $zero
    addu $s3, $zero, $zero
    addu $s0, $zero, $zero
.L801B377C:
    lui $a0, %hi(DrawGreatGospelLensSpot)
    addiu $a0, $a0, %lo(DrawGreatGospelLensSpot)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $v0, $zero, -0x258
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x4($s1)
    sh $v0, 0x8($s1)
    sh $s0, 0xC($s1)
    sh $s3, 0xE($s1)
    jal func_80042DA8
     sh $zero, 0x10($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s3, $s3, 0xF0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    sh $v0, 0x14($s1)
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801B377C
     addiu $s0, $s0, 0xC8
    j .L801B3874
     nop
.L801B380C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B3874
     addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B3864
     nop
    bne $v1, $zero, .L801B3874
     nop
    lui $a0, %hi(StartGreatGospelThickBeams)
    addiu $a0, $a0, %lo(StartGreatGospelThickBeams)
    jal StartEffectTask
     nop
    lui $a0, %hi(gospel_targets)
    lw $a0, %lo(gospel_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(StartGreatGospelSparkles)
    addiu $a3, $a3, %lo(StartGreatGospelSparkles)
    jal ForEachTarget
     addu $a2, $zero, $zero
    j .L801B3874
     nop
.L801B3864:
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B3874:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B3884:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gospel 801B38A8 EndGreatGospelTask
# WHAT IT DOES: Gives Great Gospel its buffer for packets, one of two by turns, and ends it.
# HOW: When only the rain's task runs beside it, it ends and says that no film is running any more. The buffers lie over the textures,
#      which are in the video memory by then.
# Entry: nothing. Exit: the packet pointer stands at the start of a buffer.
.section .text.EndGreatGospelTask, "ax", @progbits
.globl EndGreatGospelTask
EndGreatGospelTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(gospel_textures)
    addiu $v1, $v1, %lo(gospel_textures)
    bne $v0, $zero, .L801B38D8
     ori $v0, $zero, 0x8000
    addu $v1, $v1, $v0
.L801B38D8:
    lhu $v0, 0x2($a0)
    lui $at, %hi(gospel_packet_pointer)
    sw $v1, %lo(gospel_packet_pointer)($at)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x3
    beq $v1, $zero, .L801B390C
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
.L801B390C:
    jr $ra
     nop

# @routine m_gospel 801B3914 StartGreatGospel
# WHAT IT DOES: Starts Great Gospel.
# HOW: Brings its textures to the video memory and puts the scene where the caster stands, turned the way he looks. Starts the tasks for
#      the packets, the rain and the timetable, and one of two scripts for the camera by chance. Hides the stage's own rain. It also asks for the
#      middle of the targets but does not use it.
# Entry: the targets as bits, the caster. Exit: nothing.
.section .text.StartGreatGospel, "ax", @progbits
.globl StartGreatGospel
StartGreatGospel:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(gospel_textures)
    addiu $a0, $a0, %lo(gospel_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x24($sp)
    jal EffectTexturesLoad
     sw $s2, 0x20($sp)
    lui $a0, %hi(EndGreatGospelTask)
    addiu $a0, $a0, %lo(EndGreatGospelTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(gospel_targets)
    sw $a0, %lo(gospel_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $v1, %hi(D_801E0622)
    addiu $v1, $v1, %lo(D_801E0622)
    addiu $a0, $v1, -0x2
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    lui $s2, %hi(gospel_scene_matrix)
    addiu $s2, $s2, %lo(gospel_scene_matrix)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a1, $s2, $zero
    addiu $v0, $v0, 0x800
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E0614)
    sw $v0, %lo(D_801E0614)($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E061C)
    sw $v0, %lo(D_801E061C)($at)
    jal ClearGreatGospelDrops
     nop
    lui $a0, %hi(RunGreatGospelRain)
    addiu $a0, $a0, %lo(RunGreatGospelRain)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(gospel_camera_script_2)
    addiu $a0, $a0, %lo(gospel_camera_script_2)
    beq $v0, $zero, .L801B3A30
     addu $a1, $s2, $zero
    lui $a0, %hi(gospel_camera_script_1)
    addiu $a0, $a0, %lo(gospel_camera_script_1)
.L801B3A30:
    jal StartGreatGospelCamera
     addu $a2, $s1, $zero
    lui $a0, %hi(RunGreatGospel)
    addiu $a0, $a0, %lo(RunGreatGospel)
    jal StartEffectTask
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v1, %lo(cinematicEffectActive)($at)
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
