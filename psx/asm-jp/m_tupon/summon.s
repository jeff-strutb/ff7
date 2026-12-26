# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B5EE8 RunTyphonScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark, the wind rises, Typhon appears in it and his
#      eyes light up. A picture of the ground is made for the pieces. He blows, the whirlwind stands up and tears shards from the ground, the screen
#      flashes white and the world turns over. Then the ground breaks away and the targets fall into the sky. In the end the actors get their
#      heights back, the targets that the fall left out are hit, and the stage comes back. In every frame it also works out the view of the
#      scene.
# Entry: nothing; the running task counts the frames. Exit: the matrix typhon_scene_view_matrix, the tasks it starts.
.section .text.RunTyphonScene, "ax", @progbits
.globl RunTyphonScene
RunTyphonScene:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(typhon_scene_matrix)
    addiu $a1, $a1, %lo(typhon_scene_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(typhon_scene_view_matrix)
    addiu $a2, $a2, %lo(typhon_scene_view_matrix)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s2, $v0, $s1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B64AC
     nop
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801B5F84
     nop
    bne $s0, $zero, .L801B649C
     nop
    lui $a0, %hi(CycleTyphonStageColour)
    addiu $a0, $a0, %lo(CycleTyphonStageColour)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x1000
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    j .L801B649C
     nop
.L801B5F84:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x32
    beq $v0, $zero, .L801B6000
     nop
    bne $s0, $zero, .L801B649C
     nop
    lui $a0, %hi(StartTyphonWind)
    addiu $a0, $a0, %lo(StartTyphonWind)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartTyphonWindRings)
    addiu $a0, $a0, %lo(StartTyphonWindRings)
    jal StartEffectTask
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x21A
    ori $a3, $zero, 0x21B
    ori $v0, $zero, 0x3
    sh $v0, 0x10($v1)
    lui $v0, %hi(typhon_textures)
    addiu $v0, $v0, %lo(typhon_textures)
    sw $v0, 0xC($v1)
    ori $v0, $zero, 0x21C
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B649C
     nop
.L801B6000:
    addiu $s0, $s0, -0x32
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B649C
     nop
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B6074
     ori $v0, $zero, 0x9
    bne $s0, $v0, .L801B649C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x4E20
    sh $zero, 0x4($v1)
    sh $v0, 0x6($v1)
    lui $v0, %hi(D_801ED8D4)
    lhu $v0, %lo(D_801ED8D4)($v0)
    nop
    sh $v0, 0x8($v1)
    lui $v0, %hi(D_801ED8DA)
    lhu $v0, %lo(D_801ED8DA)($v0)
    lui $a0, %hi(ShowTyphon)
    addiu $a0, $a0, %lo(ShowTyphon)
    addiu $v0, $v0, 0x800
    jal StartEffectTask
     sh $v0, 0x10($v1)
    j .L801B649C
     nop
.L801B6074:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B60FC
     nop
    bne $s0, $zero, .L801B649C
     nop
    lui $a0, %hi(DrawTyphonEyes)
    addiu $a0, $a0, %lo(DrawTyphonEyes)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lui $a1, %hi(typhon_first_eye_place)
    addiu $a1, $a1, %lo(typhon_first_eye_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a1, %hi(typhon_second_eye_place)
    addiu $a1, $a1, %lo(typhon_second_eye_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0xF($s0)
    swr $v0, 0xC($s0)
    swl $v1, 0x13($s0)
    swr $v1, 0x10($s0)
    j .L801B649C
     nop
.L801B60FC:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x1E
    bne $v0, $zero, .L801B649C
     nop
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x23
    beq $v0, $zero, .L801B615C
     nop
    bne $s0, $zero, .L801B6144
     ori $v0, $zero, 0x22
    ori $v0, $zero, 0x21F
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x21D
    jal PlayEffectSound
     ori $a3, $zero, 0x21E
    ori $v0, $zero, 0x22
.L801B6144:
    bne $s0, $v0, .L801B649C
     nop
    jal PrepareTyphonGroundPicture
     nop
    j .L801B649C
     nop
.L801B615C:
    addiu $s0, $s0, -0x23
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B618C
     nop
    bne $s0, $zero, .L801B649C
     nop
    lui $a0, %hi(StartTyphonBreath)
    addiu $a0, $a0, %lo(StartTyphonBreath)
    jal StartEffectTask
     nop
    j .L801B649C
     nop
.L801B618C:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B6200
     nop
    bne $s0, $zero, .L801B649C
     nop
    lui $a0, %hi(RunTyphonFunnel)
    addiu $a0, $a0, %lo(RunTyphonFunnel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s0, $v0, $s1
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0x4($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0x6($s0)
    lui $a0, %hi(StartTyphonShards)
    addiu $a0, $a0, %lo(StartTyphonShards)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x8($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0xE($s0)
    jal StartEffectTask
     sh $zero, 0xC($s0)
    j .L801B649C
     nop
.L801B6200:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B649C
     nop
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x1E
    bne $v0, $zero, .L801B649C
     nop
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x23
    beq $v0, $zero, .L801B62A8
     ori $v0, $zero, 0x22
    bne $s0, $v0, .L801B626C
     ori $v0, $zero, 0x1E
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(typhon_textures)
    addiu $a0, $a0, %lo(typhon_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(TurnTyphonWorldOver)
    addiu $a0, $a0, %lo(TurnTyphonWorldOver)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1E
.L801B626C:
    bne $s0, $v0, .L801B649C
     nop
    lui $a0, %hi(FlashTyphonWhite)
    addiu $a0, $a0, %lo(FlashTyphonWhite)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x222
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x220
    jal PlayEffectSound
     ori $a3, $zero, 0x221
    j .L801B649C
     nop
.L801B62A8:
    addiu $s0, $s0, -0x23
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B62EC
     nop
    bne $s0, $zero, .L801B62D4
     ori $v0, $zero, 0x17
    lui $a0, %hi(DrawTyphonSky)
    addiu $a0, $a0, %lo(DrawTyphonSky)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x17
.L801B62D4:
    bne $s0, $v0, .L801B649C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B649C
     nop
.L801B62EC:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B6388
     nop
    bne $s0, $zero, .L801B6354
     ori $v0, $zero, 0xA
    lui $a0, %hi(StartTyphonGroundPieces)
    addiu $a0, $a0, %lo(StartTyphonGroundPieces)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawTyphonHoles)
    addiu $a0, $a0, %lo(DrawTyphonHoles)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawTyphonBackdrop)
    addiu $a0, $a0, %lo(DrawTyphonBackdrop)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x225
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x223
    jal PlayEffectSound
     ori $a3, $zero, 0x224
    ori $v0, $zero, 0xA
.L801B6354:
    bne $s0, $v0, .L801B649C
     nop
    lui $a0, %hi(hitTargetMask)
    lh $a0, %lo(hitTargetMask)($a0)
    nop
    beq $a0, $zero, .L801B649C
     addu $a1, $zero, $zero
    lui $a3, %hi(StartTyphonTargetFall)
    addiu $a3, $a3, %lo(StartTyphonTargetFall)
    jal ForEachTarget
     ori $a2, $zero, 0x2
    j .L801B649C
     nop
.L801B6388:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0x32
    beq $v0, $zero, .L801B6424
     ori $v0, $zero, 0x19
    bne $s0, $v0, .L801B63AC
     ori $v0, $zero, 0x31
    jal StartTyphonWhite
     ori $a0, $zero, 0xF
    ori $v0, $zero, 0x31
.L801B63AC:
    bne $s0, $v0, .L801B649C
     addu $v1, $zero, $zero
    addu $s0, $zero, $zero
    lui $a1, %hi(typhon_targets)
    lw $a1, %lo(typhon_targets)($a1)
    lui $a0, %hi(typhon_actor_heights)
    addiu $a0, $a0, %lo(typhon_actor_heights)
.L801B63C8:
    srav $v0, $a1, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B63F0
     addiu $s0, $s0, 0x1
    lhu $v0, 0x0($a0)
    nop
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801B63F0:
    addiu $a0, $a0, 0x2
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B63C8
     addiu $v1, $v1, 0xB9C
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    andi $v0, $v0, 0xFB
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B649C
     nop
.L801B6424:
    jal EndTyphonWhite
     ori $a0, $zero, 0x5
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    lui $v1, %hi(typhon_targets)
    lw $v1, %lo(typhon_targets)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B6490
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
.L801B6450:
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    lui $v1, %hi(typhon_targets)
    lw $v1, %lo(typhon_targets)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B6480
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B6480:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B6450
     addiu $v0, $zero, -0x1
.L801B6490:
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s2)
.L801B649C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B64AC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tupon 801B64C8 StartTyphonScene
# WHAT IT DOES: Sets the summon up: its textures, its place, its pieces, its timetable and its camera.
# HOW: The scene lies 7000 before the middle of the targets and is turned round when they are on the far side of the caster. The heights of all
#      actors are kept, as the targets will fall. The last two commands of the camera's script take their number of frames from a variable that is
#      set here: 15 when not every target is to fall, else 0. So the camera stays a little longer at the end when somebody is left standing.
# Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the scene, and the running tasks.
.section .text.StartTyphonScene, "ax", @progbits
.globl StartTyphonScene
StartTyphonScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(typhon_textures)
    addiu $a0, $a0, %lo(typhon_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(typhon_targets)
    sw $a0, %lo(typhon_targets)($at)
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
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B655C
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801ED8DA)
    sh $v0, %lo(D_801ED8DA)($at)
    j .L801B6560
     addiu $v0, $v1, 0x1B58
.L801B655C:
    addiu $v0, $v1, -0x1B58
.L801B6560:
    lui $at, %hi(D_801ED8D4)
    sw $v0, %lo(D_801ED8D4)($at)
    lui $a0, %hi(typhon_scene_turn)
    addiu $a0, $a0, %lo(typhon_scene_turn)
    lui $a1, %hi(typhon_scene_matrix)
    addiu $a1, $a1, %lo(typhon_scene_matrix)
    jal RotMatrixYXZ
     nop
    addu $a1, $zero, $zero
    lui $a0, %hi(typhon_actor_heights)
    addiu $a0, $a0, %lo(typhon_actor_heights)
    addu $v1, $zero, $zero
.L801B6590:
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0xB9C
    addiu $a1, $a1, 0x1
    sh $v0, 0x0($a0)
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B6590
     addiu $a0, $a0, 0x2
    jal ClearTyphonPieces
     nop
    lui $a0, %hi(RunTyphonPieces)
    addiu $a0, $a0, %lo(RunTyphonPieces)
    jal StartEffectTask
     nop
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    lui $v1, %hi(typhon_targets)
    lw $v1, %lo(typhon_targets)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B6600
     ori $v0, $zero, 0xF
    lui $at, %hi(typhon_camera_last_hold)
    sh $v0, %lo(typhon_camera_last_hold)($at)
    j .L801B6608
     nop
.L801B6600:
    lui $at, %hi(typhon_camera_last_hold)
    sh $zero, %lo(typhon_camera_last_hold)($at)
.L801B6608:
    lui $a0, %hi(typhon_camera_script)
    addiu $a0, $a0, %lo(typhon_camera_script)
    lui $a1, %hi(typhon_scene_matrix)
    addiu $a1, $a1, %lo(typhon_scene_matrix)
    jal CameraScriptStart
     addu $a2, $s1, $zero
    lui $a0, %hi(RunTyphonScene)
    addiu $a0, $a0, %lo(RunTyphonScene)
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
