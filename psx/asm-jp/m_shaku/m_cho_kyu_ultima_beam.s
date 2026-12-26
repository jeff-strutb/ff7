# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shaku 801B05A8 DrawWaveArtilleryUnusedBurst
# WHAT IT DOES: Draws a burst that stays in its place.
# HOW: Runs as a draw task and ends after the last picture of the sprite. Nothing in this program starts it.
# Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawWaveArtilleryUnusedBurst, "ax", @progbits
.globl DrawWaveArtilleryUnusedBurst
DrawWaveArtilleryUnusedBurst:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D565C)
    addiu $v1, $v1, %lo(D_801D565C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0650
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801D5294)
    lw $v1, %lo(D_801D5294)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0650
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0650:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shaku 801B0664 DrawWaveArtilleryFragment
# WHAT IT DOES: Draws one glowing piece that the ball throws up from the ground and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the battle's packet pointer
#        moves on.
.section .text.DrawWaveArtilleryFragment, "ax", @progbits
.globl DrawWaveArtilleryFragment
DrawWaveArtilleryFragment:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0698:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0698
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B06E8
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B06E8:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x2000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D5668)
    sh $v0, %lo(D_801D5668)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0780
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0780:
    lui $at, %hi(D_801D5667)
    sb $v0, %lo(D_801D5667)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D5664)
    addiu $v1, $v1, %lo(D_801D5664)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D5666)
    sb $v0, %lo(D_801D5666)($at)
    lui $at, %hi(D_801D5665)
    sb $v0, %lo(D_801D5665)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0864
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0828
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0828:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0864
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0864:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_shaku 801B0880 DrawWaveArtilleryRock
# WHAT IT DOES: Draws one rock that the ball tears out of the ground.
# HOW: One of four models. It rises by 200 a frame and turns, and ends at 20.
# Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
.section .text.DrawWaveArtilleryRock, "ax", @progbits
.globl DrawWaveArtilleryRock
DrawWaveArtilleryRock:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrix
     sh $v0, 0x54($sp)
    lui $a1, %hi(wave_artillery_rock_scale)
    addiu $a1, $a1, %lo(wave_artillery_rock_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $t0, %hi(D_801D5686)
    addiu $t0, $t0, %lo(D_801D5686)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(wave_artillery_rock_models)
    addiu $at, $at, %lo(wave_artillery_rock_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
    bne $v1, $zero, .L801B09C8
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0xC8
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09C8:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_shaku 801B0EAC DrawWaveArtilleryWave
# WHAT IT DOES: Draws the wave that shoots out from the attacker when the ball is fired.
# HOW: Two models, turned the way the ball goes. They get longer by 900 a frame and thinner by 300. They fade from frame 13 on and end at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaveArtilleryWave, "ax", @progbits
.globl DrawWaveArtilleryWave
DrawWaveArtilleryWave:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(wave_artillery_wave_turn)
    addiu $a0, $a0, %lo(wave_artillery_wave_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a0, %hi(wave_artillery_way_matrix)
    addiu $a0, $a0, %lo(wave_artillery_way_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    addiu $a0, $sp, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x4000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v1, 0x2($s2)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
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
    lui $s0, %hi(D_801D56F2)
    addiu $s0, $s0, %lo(D_801D56F2)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(wave_artillery_wave_model_1)
    addiu $v0, $v0, %lo(wave_artillery_wave_model_1)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(wave_artillery_wave_brightness)
    lh $v1, %lo(wave_artillery_wave_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(wave_artillery_wave_model_2)
    addiu $v0, $v0, %lo(wave_artillery_wave_model_2)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $a3, %lo(wave_artillery_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
    bne $v1, $zero, .L801B1084
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B1060
     ori $v1, $zero, 0x14
    lui $v0, %hi(wave_artillery_wave_brightness)
    lhu $v0, %lo(wave_artillery_wave_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(wave_artillery_wave_brightness)
    sh $v0, %lo(wave_artillery_wave_brightness)($at)
.L801B1060:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1084
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1084:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_shaku 801B1970 AimWaveArtillery
# WHAT IT DOES: Starts Wave Artillery.
# HOW: Aims from the attacker's muzzle at the middle of the targets: the way there gives the matrix the models are turned with and the ball's
#      step of 600 a frame. Loads the textures and lets the stage get dark.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.AimWaveArtillery, "ax", @progbits
.globl AimWaveArtillery
AimWaveArtillery:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(WaveArtilleryPacketBufferTask)
    addiu $a0, $a0, %lo(WaveArtilleryPacketBufferTask)
    sw $ra, 0x34($sp)
    jal StartEffectTask
     sw $s1, 0x2C($sp)
    lui $a0, %hi(RunWaveArtillery)
    addiu $a0, $a0, %lo(RunWaveArtillery)
    lui $at, %hi(wave_artillery_targets)
    sh $s0, %lo(wave_artillery_targets)($at)
    jal StartEffectTask
     sll $s0, $s0, 16
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sra $a0, $s0, 16
    lui $s0, %hi(wave_artillery_target_center)
    addiu $s0, $s0, %lo(wave_artillery_target_center)
    jal GetTargetsAimCentre
     addu $a1, $s0, $zero
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801D5762)
    lhu $v0, %lo(D_801D5762)($v0)
    lhu $v1, 0x6($s1)
    addiu $a0, $sp, 0x20
    subu $v0, $v0, $v1
    sh $v0, 0x22($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    lui $v0, %hi(D_801D5764)
    lhu $v0, %lo(D_801D5764)($v0)
    lhu $v1, 0x8($s1)
    lui $a1, %hi(wave_artillery_way_matrix)
    addiu $a1, $a1, %lo(wave_artillery_way_matrix)
    subu $v0, $v0, $v1
    sh $v0, 0x24($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal BuildDirectionMatrix
     sw $v0, 0x18($sp)
    addiu $a0, $sp, 0x10
    jal func_80039EC4
     addu $a1, $a0, $zero
    lui $a0, %hi(wave_artillery_textures)
    addiu $a0, $a0, %lo(wave_artillery_textures)
    lw $v0, 0x10($sp)
    addu $a1, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xC($s1)
    lw $v0, 0x14($sp)
    addu $a2, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xE($s1)
    lw $v0, 0x18($sp)
    addu $a3, $zero, $zero
    sh $s2, 0x1E($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    jal EffectTexturesLoad
     sh $v0, 0x10($s1)
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
