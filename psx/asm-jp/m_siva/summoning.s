# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B4334 CentreShivaSwirlTask
# WHAT IT DOES: Keeps the snow's swirl at a joint of Shiva's model for 60 frames.
# HOW: The joint's place in the summon's space goes into the first two forces of the list; the second one's axis is turned with the joint.
# Entry: the running task. Exit: the list of forces.
.section .text.CentreShivaSwirlTask, "ax", @progbits
.globl CentreShivaSwirlTask
CentreShivaSwirlTask:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    lui $a1, %hi(D_80154AE8)
    addiu $a1, $a1, %lo(D_80154AE8)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(shiva_swirl_matrix_work)
    lw $a2, %lo(shiva_swirl_matrix_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal MakeMatrixRelative
     addu $s0, $v0, $v1
    lui $a0, %hi(shiva_swirl_matrix_work)
    lw $a0, %lo(shiva_swirl_matrix_work)($a0)
    lui $v0, %hi(shiva_snow_forces)
    lw $v0, %lo(shiva_snow_forces)($v0)
    lhu $v1, 0x14($a0)
    nop
    sh $v1, 0x18($v0)
    sh $v1, 0x4($v0)
    lhu $v1, 0x18($a0)
    lui $a1, %hi(shiva_swirl_axis)
    addiu $a1, $a1, %lo(shiva_swirl_axis)
    sh $v1, 0x1A($v0)
    sh $v1, 0x6($v0)
    lhu $v1, 0x1C($a0)
    addiu $a2, $v0, 0x20
    sh $v1, 0x1C($v0)
    jal ApplyMatrixSV
     sh $v1, 0x8($v0)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B43F8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B43F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B43F8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B440C LeadShivaSummon
# WHAT IT DOES: Runs the summon from the dark stage to the hit.
# HOW: Works out where Shiva's hand is in her space, then goes by a timetable: the stage darkens in 5 frames, then come the snow and the light,
#      the swirl, the cold in her hand, the breath, the blocks of ice with the smoke, and the hits. At the end the stage comes back.
# Entry: the running task. Exit: the place of the hand and the matrix of the summon's space as the camera sees it.
.section .text.LeadShivaSummon, "ax", @progbits
.globl LeadShivaSummon
LeadShivaSummon:
    addiu $sp, $sp, -0x48
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(shiva_matrix)
    addiu $a1, $a1, %lo(shiva_matrix)
    sw $s0, 0x38($sp)
    lui $s0, %hi(shiva_view_matrix)
    addiu $s0, $s0, %lo(shiva_view_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a2, $s0, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s1, 0x3C($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $s2
    addu $a0, $s0, $zero
    lui $a2, %hi(shiva_hand_work)
    lw $a2, %lo(shiva_hand_work)($a2)
    lui $a1, %hi(D_80154AB4)
    addiu $a1, $a1, %lo(D_80154AB4)
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x8
    lui $a2, %hi(shiva_hand_work)
    lw $a2, %lo(shiva_hand_work)($a2)
    lui $a1, %hi(shiva_hand_offset)
    addiu $a1, $a1, %lo(shiva_hand_offset)
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x8
    lui $a0, %hi(shiva_hand_work)
    lw $a0, %lo(shiva_hand_work)($a0)
    nop
    lhu $v0, 0x0($a0)
    lhu $v1, 0x1C($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(shiva_hand_place)
    sh $v0, %lo(shiva_hand_place)($at)
    lhu $v0, 0x2($a0)
    lhu $v1, 0x20($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F139A)
    sh $v0, %lo(D_801F139A)($at)
    lhu $v0, 0x4($a0)
    lhu $v1, 0x24($a0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F139C)
    sh $v0, %lo(D_801F139C)($at)
    bne $a0, $zero, .L801B4798
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4528
     ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    j .L801B4788
     nop
.L801B4528:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B45A8
     nop
    bne $v1, $zero, .L801B4788
     nop
    lui $a0, %hi(shiva_falling_forces)
    addiu $a0, $a0, %lo(shiva_falling_forces)
    jal SetShivaSnowForces
     nop
    lui $a0, %hi(MakeShivaSnowTask)
    addiu $a0, $a0, %lo(MakeShivaSnowTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawShivaSpotlightTask)
    addiu $a0, $a0, %lo(DrawShivaSpotlightTask)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x264
    ori $a3, $zero, 0x265
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    sh $zero, 0x4($v0)
    sh $zero, 0x6($v0)
    sh $zero, 0x8($v0)
    ori $v0, $zero, 0x266
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B4788
     nop
.L801B45A8:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B4788
     addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B4788
     addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B45F0
     nop
    bne $v1, $zero, .L801B4788
     ori $a0, $zero, 0x21
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x267
    jal PlayEffectSound
     ori $a3, $zero, 0x268
    j .L801B4788
     nop
.L801B45F0:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B4630
     nop
    bne $v1, $zero, .L801B4788
     nop
    lui $a0, %hi(shiva_swirl_forces)
    addiu $a0, $a0, %lo(shiva_swirl_forces)
    jal SetShivaSnowForces
     nop
    lui $a0, %hi(CentreShivaSwirlTask)
    addiu $a0, $a0, %lo(CentreShivaSwirlTask)
    jal StartEffectTask
     nop
    j .L801B4788
     nop
.L801B4630:
    addiu $v1, $v1, -0xA
    bltz $v1, .L801B4788
     slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B4664
     nop
    bne $v1, $zero, .L801B4788
     nop
    lui $a0, %hi(GatherShivaColdTask)
    addiu $a0, $a0, %lo(GatherShivaColdTask)
    jal StartEffectTask
     nop
    j .L801B4788
     nop
.L801B4664:
    addiu $v1, $v1, -0x32
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B46C0
     nop
    bne $v1, $zero, .L801B4788
     nop
    lui $a0, %hi(shiva_breath_forces)
    addiu $a0, $a0, %lo(shiva_breath_forces)
    jal SetShivaSnowForces
     nop
    lui $a0, %hi(BreatheShivaIceTask)
    addiu $a0, $a0, %lo(BreatheShivaIceTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x26B
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x269
    jal PlayEffectSound
     ori $a3, $zero, 0x26A
    j .L801B4788
     nop
.L801B46C0:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x23
    beq $v0, $zero, .L801B471C
     nop
    bne $v1, $zero, .L801B4788
     nop
    lui $a0, %hi(StartShivaIceBlocksTask)
    addiu $a0, $a0, %lo(StartShivaIceBlocksTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(SpreadShivaSmokeTask)
    addiu $a0, $a0, %lo(SpreadShivaSmokeTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x26E
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x26C
    jal PlayEffectSound
     ori $a3, $zero, 0x26D
    j .L801B4788
     nop
.L801B471C:
    addiu $v1, $v1, -0x23
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B4770
     addu $a0, $zero, $zero
    bne $v1, $zero, .L801B4788
     addu $s0, $zero, $zero
.L801B4734:
    lui $v0, %hi(shiva_targets)
    lw $v0, %lo(shiva_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4758
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B4758:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4788
     nop
    j .L801B4734
     nop
.L801B4770:
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s1)
.L801B4788:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4798:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_siva 801B47B4 MoveShivaTask
# WHAT IT DOES: Shows Shiva, lets her sink down, and takes her away again.
# HOW: She appears after 34 frames, comes down from 3000 to 1000 units above the ground in 75 frames, and goes 90 frames later.
# Entry: the running task. Exit: her place among the actors.
.section .text.MoveShivaTask, "ax", @progbits
.globl MoveShivaTask
MoveShivaTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s3, %hi(D_80153FB4)
    addiu $s3, $s3, %lo(D_80153FB4)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B49AC
     sw $s0, 0x10($sp)
    lh $s1, 0x2($s2)
    nop
    slti $v0, $s1, 0x22
    bne $v0, $zero, .L801B492C
     addiu $s1, $s1, -0x22
    slti $v0, $s1, 0x4B
    beq $v0, $zero, .L801B4904
     nop
    bne $s1, $zero, .L801B48BC
     lui $v1, 0x1B4E
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $a0, %hi(shiva_matrix)
    addiu $a0, $a0, %lo(shiva_matrix)
    lui $a1, %hi(shiva_own_place)
    addiu $a1, $a1, %lo(shiva_own_place)
    lui $a2, %hi(shiva_own_place_work)
    lw $a2, %lo(shiva_own_place_work)($a2)
    jal ApplyMatrixSV
     addu $s0, $v0, $zero
    lui $a0, %hi(shiva_own_place_work)
    lw $a0, %lo(shiva_own_place_work)($a0)
    lui $v1, %hi(D_801F0034)
    lhu $v1, %lo(D_801F0034)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801F0038)
    lhu $v1, %lo(D_801F0038)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801F003C)
    lhu $v1, %lo(D_801F003C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801F001A)
    lhu $v0, %lo(D_801F001A)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x1800
    lui $at, %hi(D_80153FBA)
    sh $v0, %lo(D_80153FBA)($at)
    lui $v1, 0x1B4E
.L801B48BC:
    ori $v1, $v1, 0x81B5
    sll $v0, $s1, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addiu $v0, $v0, -0xBB8
    lui $at, %hi(D_801F038A)
    sh $v0, %lo(D_801F038A)($at)
    j .L801B492C
     nop
.L801B4904:
    addiu $s1, $s1, -0x4B
    slti $v0, $s1, 0x5A
    beq $v0, $zero, .L801B492C
     ori $v0, $zero, 0x59
    bne $s1, $v0, .L801B492C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B492C:
    lui $a0, %hi(shiva_matrix)
    addiu $a0, $a0, %lo(shiva_matrix)
    lui $a2, %hi(shiva_own_place_work)
    lw $a2, %lo(shiva_own_place_work)($a2)
    lui $a1, %hi(shiva_own_place)
    addiu $a1, $a1, %lo(shiva_own_place)
    jal ApplyMatrixSV
     nop
    lui $a0, %hi(shiva_own_place_work)
    lw $a0, %lo(shiva_own_place_work)($a0)
    lui $v1, %hi(D_801F0034)
    lhu $v1, %lo(D_801F0034)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x168($s3)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801F0038)
    lhu $v1, %lo(D_801F0038)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($s3)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801F003C)
    lhu $v1, %lo(D_801F003C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($s3)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B49AC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_siva 801B49CC StageShivaSummon
# WHAT IT DOES: Starts the summon Shiva.
# HOW: Loads the textures, puts the summon's space 5000 units before the targets, turned to them from the attacker's side, and starts her moves,
#      one of two camera scripts, the timetable and the glitter.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StageShivaSummon, "ax", @progbits
.globl StageShivaSummon
StageShivaSummon:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(shiva_textures)
    addiu $a0, $a0, %lo(shiva_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x28($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(shiva_targets)
    sw $a0, %lo(shiva_targets)($at)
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
    addu $at, $at, $v0
    lh $v0, %lo(D_80151E4C)($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B4A5C
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801F001A)
    sh $v0, %lo(D_801F001A)($at)
    j .L801B4A60
     addiu $v0, $v1, 0x1388
.L801B4A5C:
    addiu $v0, $v1, -0x1388
.L801B4A60:
    lui $at, %hi(D_801F003C)
    sw $v0, %lo(D_801F003C)($at)
    lui $a0, %hi(shiva_turn)
    addiu $a0, $a0, %lo(shiva_turn)
    lui $s0, %hi(shiva_matrix)
    addiu $s0, $s0, %lo(shiva_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ClearShivaSnow
     nop
    lui $a0, %hi(MoveShivaTask)
    addiu $a0, $a0, %lo(MoveShivaTask)
    jal StartEffectTask
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(shiva_other_camera_script)
    addiu $a0, $a0, %lo(shiva_other_camera_script)
    beq $v0, $zero, .L801B4ABC
     addu $a1, $s0, $zero
    lui $a0, %hi(shiva_camera_script)
    addiu $a0, $a0, %lo(shiva_camera_script)
.L801B4ABC:
    jal CameraScriptStart
     addu $a2, $s1, $zero
    lui $a0, %hi(LeadShivaSummon)
    addiu $a0, $a0, %lo(LeadShivaSummon)
    jal StartEffectTask
     nop
    jal ClearShivaGlitters
     nop
    lui $a0, %hi(RunShivaGlitterTask)
    addiu $a0, $a0, %lo(RunShivaGlitterTask)
    jal StartEffectTask
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
