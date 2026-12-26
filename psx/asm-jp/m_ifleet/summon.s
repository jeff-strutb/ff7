# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B35FC RunIfritSummon
# WHAT IT DOES: Runs the summon: starts each part at its frame.
# HOW: A timetable of ten sections, each counted from its own start: the stage goes dark and red, the opening flame, Ifrit in his column of fire,
#      a pause, the rings of flames, a pause, his breath, the gathering fire, the rush, the pillars of fire, and last the blow on every target with
#      the waving picture. Then the stage comes back.
# Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
.section .text.RunIfritSummon, "ax", @progbits
.globl RunIfritSummon
RunIfritSummon:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    lui $a1, %hi(ifrit_summon_matrix)
    addiu $a1, $a1, %lo(ifrit_summon_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(ifrit_summon_view_matrix)
    addiu $a2, $a2, %lo(ifrit_summon_view_matrix)
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s3, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3B90
     nop
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801B36A8
     nop
    bne $s0, $zero, .L801B3B80
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    ori $v0, $zero, 0x80
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    j .L801B3B80
     nop
.L801B36A8:
    addiu $s0, $s0, -0x4
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B36F4
     nop
    bne $s0, $zero, .L801B3B80
     nop
    lui $a0, %hi(RunIfritOpeningFlame)
    addiu $a0, $a0, %lo(RunIfritOpeningFlame)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1AE
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1AC
    jal PlayEffectSound
     ori $a3, $zero, 0x1AD
    j .L801B3B80
     nop
.L801B36F4:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B3788
     nop
    bne $s0, $zero, .L801B3B80
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801F0444)
    lhu $v1, %lo(D_801F0444)($v1)
    nop
    sh $v1, 0x4($v0)
    lui $v1, %hi(D_801F0448)
    lhu $v1, %lo(D_801F0448)($v1)
    nop
    sh $v1, 0x6($v0)
    lui $v1, %hi(D_801F044C)
    lhu $v1, %lo(D_801F044C)($v1)
    nop
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801EFECA)
    lhu $v1, %lo(D_801EFECA)($v1)
    lui $a0, %hi(RunIfritFireColumn)
    addiu $a0, $a0, %lo(RunIfritFireColumn)
    xori $v1, $v1, 0x800
    jal StartEffectTask
     sh $v1, 0x10($v0)
    lui $a0, %hi(RunIfritTurningFlames)
    addiu $a0, $a0, %lo(RunIfritTurningFlames)
    jal StartEffectTask
     nop
    lui $a0, %hi(MoveIfrit)
    addiu $a0, $a0, %lo(MoveIfrit)
    jal StartEffectTask
     nop
    j .L801B3B80
     nop
.L801B3788:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B3B80
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x32
    beq $v0, $zero, .L801B3874
     nop
    bne $s0, $zero, .L801B37CC
     slti $v0, $s0, 0x5
    ori $v0, $zero, 0x1B1
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1AF
    jal PlayEffectSound
     ori $a3, $zero, 0x1B0
    slti $v0, $s0, 0x5
.L801B37CC:
    beq $v0, $zero, .L801B3B80
     nop
    lui $a0, %hi(RunIfritFlameRing)
    addiu $a0, $a0, %lo(RunIfritFlameRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    jal func_80042BE0
     sh $zero, 0x4($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x8($s0)
    sh $zero, 0xC($s0)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xDAC
    jal func_80042BE0
     sh $v0, 0x6($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s0)
    jal func_80042BE0
     sh $zero, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3860
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B3860:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x180
    j .L801B3B80
     sh $v0, 0x14($s0)
.L801B3874:
    addiu $s0, $s0, -0x32
    slti $v0, $s0, 0x15
    beq $v0, $zero, .L801B38AC
     nop
    bne $s0, $zero, .L801B3B80
     ori $v0, $zero, 0x1B4
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1B2
    jal PlayEffectSound
     ori $a3, $zero, 0x1B3
    j .L801B3B80
     nop
.L801B38AC:
    addiu $s0, $s0, -0x15
    slti $v0, $s0, 0x1D
    beq $v0, $zero, .L801B3A50
     addu $a0, $s1, $zero
    lui $a1, %hi(D_8015422C)
    addiu $a1, $a1, %lo(D_8015422C)
    lui $a2, %hi(ifrit_mouth_work)
    lw $a2, %lo(ifrit_mouth_work)($a2)
    jal MakeMatrixRelative
     lui $s2, 0x6666
    lui $a0, %hi(ifrit_mouth_work)
    lw $a0, %lo(ifrit_mouth_work)($a0)
    jal SetRotMatrix
     ori $s2, $s2, 0x6667
    lui $a0, %hi(ifrit_mouth_work)
    lw $a0, %lo(ifrit_mouth_work)($a0)
    jal SetTransMatrix
     addu $s1, $zero, $zero
    lui $a2, %hi(ifrit_mouth_work)
    lw $a2, %lo(ifrit_mouth_work)($a2)
    lui $a0, %hi(ifrit_mouth_offset)
    addiu $a0, $a0, %lo(ifrit_mouth_offset)
    addiu $a1, $a2, 0x20
    jal RotTrans
     addiu $a2, $a2, 0x30
.L801B3910:
    lui $a0, %hi(RunIfritBreathSpark)
    addiu $a0, $a0, %lo(RunIfritBreathSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(ifrit_mouth_work)
    lw $a1, %lo(ifrit_mouth_work)($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x20($a1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x24($a1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x28($a1)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(ifrit_breath_ways)
    addu $at, $at, $s1
    lhu $a0, %lo(ifrit_breath_ways)($at)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x5
    jal func_80042BE0
     sh $a0, 0xC($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_801F02D2)
    addu $at, $at, $s1
    lhu $a0, %lo(D_801F02D2)($at)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x5
    jal func_80042BE0
     sh $a0, 0xE($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_801F02D4)
    addu $at, $at, $s1
    lhu $a0, %lo(D_801F02D4)($at)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x5
    jal func_80042BE0
     sh $a0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3A28
     addiu $s1, $s1, 0x8
    addiu $v0, $v1, 0x1FF
.L801B3A28:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x10
    beq $v0, $zero, .L801B3B80
     nop
    j .L801B3910
     nop
.L801B3A50:
    addiu $s0, $s0, -0x1D
    slti $v0, $s0, 0x12
    beq $v0, $zero, .L801B3A80
     nop
    bne $s0, $zero, .L801B3B80
     nop
    lui $a0, %hi(RunIfritGatheringFire)
    addiu $a0, $a0, %lo(RunIfritGatheringFire)
    jal StartEffectTask
     nop
    j .L801B3B80
     nop
.L801B3A80:
    addiu $s0, $s0, -0x12
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B3ACC
     nop
    bne $s0, $zero, .L801B3B80
     nop
    lui $a0, %hi(RunIfritFireRush)
    addiu $a0, $a0, %lo(RunIfritFireRush)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1B7
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1B5
    jal PlayEffectSound
     ori $a3, $zero, 0x1B6
    j .L801B3B80
     nop
.L801B3ACC:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B3B04
     nop
    bne $s0, $zero, .L801B3B80
     nop
    lui $a0, %hi(RunIfritFirePillars)
    addiu $a0, $a0, %lo(RunIfritFirePillars)
    jal StartEffectTask
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B3B80
     nop
.L801B3B04:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B3B68
     addu $a0, $zero, $zero
    bne $s0, $zero, .L801B3B80
     addu $s0, $zero, $zero
.L801B3B1C:
    lui $v0, %hi(ifrit_targets)
    lw $v0, %lo(ifrit_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3B40
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B3B40:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B3B1C
     nop
    lui $a0, %hi(RunIfritScreenWave)
    addiu $a0, $a0, %lo(RunIfritScreenWave)
    jal StartEffectTask
     nop
    j .L801B3B80
     nop
.L801B3B68:
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s3)
.L801B3B80:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B3B90:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_ifleet 801B3BB0 SetUpIfritScene
# WHAT IT DOES: Sets the summon up: its textures, its place, its timetable and its camera.
# HOW: Ifrit stands in the middle between the targets, 5000 before them, and turns round when they are on the far side of the caster. One of two
#      camera scripts is taken by chance.
# Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the summon's own space, and the running tasks.
.section .text.SetUpIfritScene, "ax", @progbits
.globl SetUpIfritScene
SetUpIfritScene:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(ifrit_textures)
    addiu $a0, $a0, %lo(ifrit_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(D_801F0448)
    sw $zero, %lo(D_801F0448)($at)
    lui $at, %hi(D_801F0444)
    sw $zero, %lo(D_801F0444)($at)
    lui $at, %hi(ifrit_targets)
    sw $a0, %lo(ifrit_targets)($at)
    jal GetTargetsCentre
     lui $a1, 0x1F80
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F800004)
    lh $v1, %lo(D_1F800004)($v1)
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lh $v0, %lo(D_80151E4C)($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B3C60
     addiu $v0, $v1, 0x1388
    lui $at, %hi(D_801F044C)
    sw $v0, %lo(D_801F044C)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801EFECA)
    sh $v0, %lo(D_801EFECA)($at)
    j .L801B3C6C
     nop
.L801B3C60:
    addiu $v0, $v1, -0x1388
    lui $at, %hi(D_801F044C)
    sw $v0, %lo(D_801F044C)($at)
.L801B3C6C:
    lui $a0, %hi(ifrit_summon_turn)
    addiu $a0, $a0, %lo(ifrit_summon_turn)
    lui $s0, %hi(ifrit_summon_matrix)
    addiu $s0, $s0, %lo(ifrit_summon_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(RunIfritSummon)
    addiu $a0, $a0, %lo(RunIfritSummon)
    jal StartEffectTask
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(ifrit_camera_script_other)
    addiu $a0, $a0, %lo(ifrit_camera_script_other)
    beq $v0, $zero, .L801B3CB8
     addu $a1, $s0, $zero
    lui $a0, %hi(ifrit_camera_script_one)
    addiu $a0, $a0, %lo(ifrit_camera_script_one)
.L801B3CB8:
    jal StartIfritCameraScript
     addu $a2, $s1, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
