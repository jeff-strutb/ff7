# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B41C0 RunPhoenixScene
# WHAT IT DOES: Runs the scene: starts every part of it at its frame.
# HOW: The picture of the ground is taken first. A light falls at frame 10, the ground moves, and a ring of fire opens at 55. Phoenix comes at
#      74 and rises from 75 on with lights and beams. From 95 to 109 the camera is held close to it by a part of its body. The burst goes off at
#      120, the rainbow follows at 130, and at 150 Phoenix flies in its stream of flames. At 215 the targets show that they are hit.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunPhoenixScene, "ax", @progbits
.globl RunPhoenixScene
RunPhoenixScene:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(battle_camera_matrix)
    addiu $s3, $s3, %lo(battle_camera_matrix)
    addu $a0, $s3, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(phoenix_scene_matrix)
    addiu $s2, $s2, %lo(phoenix_scene_matrix)
    addu $a1, $s2, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(phoenix_view_matrix)
    addiu $a2, $a2, %lo(phoenix_view_matrix)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s4, $v0, $s1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B47B8
     nop
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4288
     nop
    bne $s0, $zero, .L801B47A8
     nop
    jal ReadGeomScreen
     nop
    lui $a0, %hi(D_801EC85E)
    addiu $a0, $a0, %lo(D_801EC85E)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sh $v1, 0x0($a0)
    lui $a1, %hi(phoenix_ground_picture_area)
    addiu $a1, $a1, %lo(phoenix_ground_picture_area)
    jal TakePhoenixGroundPicture
     addiu $a0, $a0, -0x2
    jal BuildPhoenixGround
     nop
    j .L801B47A8
     nop
.L801B4288:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B4310
     nop
    bne $s0, $zero, .L801B47A8
     nop
    lui $a0, %hi(RunPhoenixFallingLight)
    addiu $a0, $a0, %lo(RunPhoenixFallingLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    lui $a0, %hi(RunPhoenixGround)
    addiu $a0, $a0, %lo(RunPhoenixGround)
    addiu $v0, $zero, -0xC35
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x9C
    sh $v0, 0xE($v1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x4($v1)
    sh $zero, 0x8($v1)
    sh $zero, 0xC($v1)
    sh $zero, 0x10($v1)
    jal StartEffectTask
     sh $v0, 0x14($v1)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1F1
    ori $a3, $zero, 0x1F2
    ori $v0, $zero, 0x1F3
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B47A8
     nop
.L801B4310:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B43B0
     nop
    bne $s0, $zero, .L801B436C
     ori $v0, $zero, 0x13
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1F4
    ori $a3, $zero, 0x1F5
    ori $v0, $zero, 0x1F6
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    lui $a0, %hi(RunPhoenixFireRing)
    addiu $a0, $a0, %lo(RunPhoenixFireRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    sh $zero, 0x4($v1)
    sh $zero, 0x6($v1)
    sh $zero, 0x8($v1)
    ori $v0, $zero, 0x13
.L801B436C:
    bne $s0, $v0, .L801B47A8
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lhu $a0, 0x14($s2)
    addiu $v1, $zero, -0x3E8
    sh $v1, 0x6($v0)
    sh $a0, 0x4($v0)
    lhu $v1, 0x1C($s2)
    nop
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801EC54A)
    lhu $v1, %lo(D_801EC54A)($v1)
    nop
    xori $v1, $v1, 0x800
    j .L801B47A8
     sh $v1, 0x10($v0)
.L801B43B0:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B4410
     nop
    bne $s0, $zero, .L801B47A8
     nop
    lui $a0, %hi(StartPhoenixRisingLights)
    addiu $a0, $a0, %lo(StartPhoenixRisingLights)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartPhoenixBeams)
    addiu $a0, $a0, %lo(StartPhoenixBeams)
    jal StartEffectTask
     nop
    lui $a0, %hi(RaisePhoenix)
    addiu $a0, $a0, %lo(RaisePhoenix)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawPhoenixShine)
    addiu $a0, $a0, %lo(DrawPhoenixShine)
    jal StartEffectTask
     nop
    j .L801B47A8
     nop
.L801B4410:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B4504
     slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B47A8
     nop
    addu $a0, $s3, $zero
    lui $a2, %hi(phoenix_scene_work)
    lw $a2, %lo(phoenix_scene_work)($a2)
    lui $a1, %hi(D_80153F34)
    addiu $a1, $a1, %lo(D_80153F34)
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x18
    jal SetRotMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(phoenix_scene_work)
    lw $a0, %lo(phoenix_scene_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $s0, %hi(phoenix_close_view)
    addiu $s0, $s0, %lo(phoenix_close_view)
    lui $a2, %hi(phoenix_scene_work)
    lw $a2, %lo(phoenix_scene_work)($a2)
    addu $a0, $s0, $zero
    addiu $a1, $a2, 0x8
    jal RotTrans
     addiu $a2, $a2, 0x38
    lui $a2, %hi(phoenix_scene_work)
    lw $a2, %lo(phoenix_scene_work)($a2)
    nop
    lhu $v0, 0x8($a2)
    addiu $a0, $s0, 0x8
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lhu $v0, 0xC($a2)
    addiu $a1, $a2, 0x8
    lui $at, %hi(D_801031EA)
    sh $v0, %lo(D_801031EA)($at)
    lhu $v0, 0x10($a2)
    nop
    lui $at, %hi(D_801031EC)
    sh $v0, %lo(D_801031EC)($at)
    jal RotTrans
     addiu $a2, $a2, 0x38
    lui $v1, %hi(phoenix_scene_work)
    lw $v1, %lo(phoenix_scene_work)($v1)
    nop
    lhu $v0, 0x8($v1)
    nop
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lhu $v0, 0xC($v1)
    nop
    lui $at, %hi(D_80158D02)
    sh $v0, %lo(D_80158D02)($at)
    lhu $v0, 0x10($v1)
    nop
    lui $at, %hi(D_80158D04)
    sh $v0, %lo(D_80158D04)($at)
    j .L801B47A8
     nop
.L801B4504:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4658
     nop
    bne $s0, $zero, .L801B47A8
     nop
    lui $a0, %hi(RunPhoenixBurst)
    addiu $a0, $a0, %lo(RunPhoenixBurst)
    jal StartEffectTask
     addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B4530:
    lui $v0, %hi(phoenix_burst_lights)
    lw $v0, %lo(phoenix_burst_lights)($v0)
    addiu $v1, $zero, -0x7D0
    addu $v0, $s1, $v0
    sh $zero, 0x0($v0)
    sh $v1, 0x2($v0)
    jal func_80042DA8
     sh $zero, 0x4($v0)
    addu $v1, $v0, $zero
    lui $v0, %hi(phoenix_burst_lights)
    lw $v0, %lo(phoenix_burst_lights)($v0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B456C
     addu $a1, $s1, $v0
    addiu $a0, $v1, 0x3FF
.L801B456C:
    sra $v0, $a0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    jal func_80042DA8
     sw $v0, 0x10($a1)
    lui $v1, %hi(phoenix_scene_work)
    lw $v1, %lo(phoenix_scene_work)($v1)
    andi $v0, $v0, 0x1FF
    sh $v0, 0x0($v1)
    jal func_80042DA8
     sh $zero, 0x2($v1)
    addu $v1, $v0, $zero
    lui $a0, %hi(phoenix_scene_work)
    lw $a0, %lo(phoenix_scene_work)($a0)
    bgez $v1, .L801B45B4
     addiu $a1, $a0, 0x18
    addiu $v0, $v1, 0xFFF
.L801B45B4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(phoenix_scene_work)
    lw $v0, %lo(phoenix_scene_work)($v0)
    jal func_80042DA8
     sh $zero, 0x0($v0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $s0, $s0, 0x1
    sra $v1, $v0, 31
    lui $a1, %hi(phoenix_scene_work)
    lw $a1, %lo(phoenix_scene_work)($a1)
    lui $a2, %hi(phoenix_burst_lights)
    lw $a2, %lo(phoenix_burst_lights)($a2)
    addiu $a0, $a1, 0x18
    addu $a2, $s1, $a2
    addiu $a2, $a2, 0x8
    addiu $s1, $s1, 0x14
    sh $zero, 0x4($a1)
    mfhi $a3
    sra $a3, $a3, 6
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    subu $v0, $zero, $v0
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    slti $v0, $s0, 0x64
    beq $v0, $zero, .L801B47A8
     nop
    j .L801B4530
     nop
.L801B4658:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B469C
     nop
    bne $s0, $zero, .L801B47A8
     nop
    lui $a0, %hi(RunPhoenixRainbow)
    addiu $a0, $a0, %lo(RunPhoenixRainbow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    addiu $v0, $zero, -0xBB8
    sh $zero, 0x4($v1)
    sh $v0, 0x6($v1)
    j .L801B47A8
     sh $zero, 0x8($v1)
.L801B469C:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B473C
     nop
    bne $s0, $zero, .L801B47A8
     ori $a1, $zero, 0x40
    ori $a0, $zero, 0x22
    ori $a2, $zero, 0x1F7
    ori $a3, $zero, 0x1F8
    ori $v0, $zero, 0x1F9
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    lui $a0, %hi(StartPhoenixRays)
    addiu $a0, $a0, %lo(StartPhoenixRays)
    jal StartEffectTask
     addiu $s0, $zero, -0xBB8
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    lui $a0, %hi(RunPhoenixFlameStream)
    addiu $a0, $a0, %lo(RunPhoenixFlameStream)
    addiu $v0, $zero, -0x3E8
    sh $zero, 0x4($v1)
    sh $s0, 0x6($v1)
    jal StartEffectTask
     sh $v0, 0x8($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    lui $a0, %hi(StartPhoenixFlyingLights)
    addiu $a0, $a0, %lo(StartPhoenixFlyingLights)
    ori $v0, $zero, 0x36B0
    sh $v0, 0x8($v1)
    addiu $v0, $zero, -0x1B58
    sh $zero, 0x4($v1)
    sh $s0, 0x6($v1)
    sh $zero, 0xC($v1)
    sh $s0, 0xE($v1)
    jal StartEffectTask
     sh $v0, 0x10($v1)
    j .L801B47A8
     nop
.L801B473C:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B4764
     ori $v0, $zero, 0x2B
    bne $s0, $v0, .L801B47A8
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B47A8
     nop
.L801B4764:
    addu $s0, $zero, $zero
.L801B4768:
    lui $v0, %hi(phoenix_targets)
    lw $v0, %lo(phoenix_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B478C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B478C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B4768
     addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B47A8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B47B8:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_phoenix 801B47DC StartPhoenixScene
# WHAT IT DOES: Starts the summon Phoenix.
# HOW: The scene stands 5000 from the middle of the targets, on the caster's side of them, and faces them. One of two camera scripts is
#      taken by chance. The scene's task then starts everything else.
# Entry: a bit for each target, the caster. Exit: nothing.
.section .text.StartPhoenixScene, "ax", @progbits
.globl StartPhoenixScene
StartPhoenixScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(phoenix_textures)
    addiu $a0, $a0, %lo(phoenix_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(phoenix_targets)
    sw $a0, %lo(phoenix_targets)($at)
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
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4870
     addiu $v0, $v1, -0x1388
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801EC54A)
    sh $v0, %lo(D_801EC54A)($at)
    addiu $v0, $v1, 0x1388
.L801B4870:
    lui $at, %hi(D_801EC544)
    sw $v0, %lo(D_801EC544)($at)
    lui $a0, %hi(phoenix_scene_turn)
    addiu $a0, $a0, %lo(phoenix_scene_turn)
    lui $s0, %hi(phoenix_scene_matrix)
    addiu $s0, $s0, %lo(phoenix_scene_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(phoenix_camera_script_b)
    addiu $a0, $a0, %lo(phoenix_camera_script_b)
    beq $v0, $zero, .L801B48B4
     addu $a1, $s0, $zero
    lui $a0, %hi(phoenix_camera_script_a)
    addiu $a0, $a0, %lo(phoenix_camera_script_a)
.L801B48B4:
    jal StartPhoenixCamera
     addu $a2, $s1, $zero
    lui $a0, %hi(RunPhoenixScene)
    addiu $a0, $a0, %lo(RunPhoenixScene)
    jal StartEffectTask
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
