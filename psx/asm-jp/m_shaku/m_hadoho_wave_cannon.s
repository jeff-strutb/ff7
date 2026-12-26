# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shaku 801B0B3C DrawWaveArtilleryTrailRing
# WHAT IT DOES: Draws a ring that the ball of Wave Artillery leaves behind.
# HOW: Shows from frame 3 on, turned the way the ball goes. Shrinks by 400 a frame and fades. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaveArtilleryTrailRing, "ax", @progbits
.globl DrawWaveArtilleryTrailRing
DrawWaveArtilleryTrailRing:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0C70
     nop
    lui $a0, %hi(wave_artillery_trail_ring_turn)
    addiu $a0, $a0, %lo(wave_artillery_trail_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $a0, %hi(wave_artillery_way_matrix)
    addiu $a0, $a0, %lo(wave_artillery_way_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x4000
    subu $v1, $v1, $v0
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    jal ScaleMatrix
     sw $v1, 0x50($sp)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D56C6)
    addiu $t0, $t0, %lo(D_801D56C6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
.L801B0C70:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CA8
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CA8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CA8:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_shaku 801B0CC0 DrawWaveArtilleryExplosion
# WHAT IT DOES: Moves and draws an explosion at a target.
# HOW: Runs as a draw task and ends after the last picture of the sprite.
# Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawWaveArtilleryExplosion, "ax", @progbits
.globl DrawWaveArtilleryExplosion
DrawWaveArtilleryExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x4000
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
    lui $v1, %hi(D_801D56D4)
    addiu $v1, $v1, %lo(D_801D56D4)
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
    bne $v1, $zero, .L801B0D98
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D54CC)
    lw $v1, %lo(D_801D54CC)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0D98
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0D98:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shaku 801B0DAC DrawWaveArtilleryMuzzleLight
# WHAT IT DOES: Draws the light where the power gathers.
# HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures. Ends at 40.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaveArtilleryMuzzleLight, "ax", @progbits
.globl DrawWaveArtilleryMuzzleLight
DrawWaveArtilleryMuzzleLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 11
    sra $v0, $v0, 16
    sll $v0, $v0, 7
    addiu $v0, $v0, 0x1000
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D56E0)
    addiu $t0, $t0, %lo(D_801D56E0)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
    bne $v1, $zero, .L801B0E98
     ori $v1, $zero, 0x28
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E98
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0E98:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shaku 801B10A0 RunWaveArtilleryBall
# WHAT IT DOES: Moves and draws the ball of Wave Artillery and tears up the ground on its way.
# HOW: Three models and a light that flickers. It leaves a ring behind every other frame. As long as it is over the ground it throws up a
#      fragment each frame and a rock every third. Fades from frame 13 on and ends at 20.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.RunWaveArtilleryBall, "ax", @progbits
.globl RunWaveArtilleryBall
RunWaveArtilleryBall:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(wave_artillery_ball_turn)
    addiu $a0, $a0, %lo(wave_artillery_ball_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s3, 0x5C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $s3
    lui $a0, %hi(wave_artillery_way_matrix)
    addiu $a0, $a0, %lo(wave_artillery_way_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(wave_artillery_ball_scale)
    addiu $a1, $a1, %lo(wave_artillery_ball_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $s0, %hi(D_801D571E)
    addiu $s0, $s0, %lo(D_801D571E)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(wave_artillery_ball_model_1)
    addiu $v0, $v0, %lo(wave_artillery_ball_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(wave_artillery_ball_brightness)
    lhu $v0, %lo(wave_artillery_ball_brightness)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(wave_artillery_ball_model_2)
    addiu $v0, $v0, %lo(wave_artillery_ball_model_2)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $a3, %lo(wave_artillery_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(wave_artillery_ball_model_3)
    addiu $v0, $v0, %lo(wave_artillery_ball_model_3)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $a3, %lo(wave_artillery_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x4000
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D5728)
    addiu $a1, $a1, %lo(D_801D5728)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(wave_artillery_ball_brightness)
    lh $v1, %lo(wave_artillery_ball_brightness)($v1)
    lui $a3, %hi(wave_artillery_packet_pointer)
    lw $a3, %lo(wave_artillery_packet_pointer)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D572A)
    sb $v0, %lo(D_801D572A)($at)
    lui $at, %hi(D_801D5729)
    sb $v0, %lo(D_801D5729)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D572C)
    sh $v1, %lo(D_801D572C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wave_artillery_packet_pointer)
    sw $v0, %lo(wave_artillery_packet_pointer)($at)
    bne $v1, $zero, .L801B1570
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x2($s2)
    addu $v0, $v0, $a0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L801B130C
     sh $v0, 0x8($s2)
    lui $a0, %hi(DrawWaveArtilleryTrailRing)
    addiu $a0, $a0, %lo(DrawWaveArtilleryTrailRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
.L801B130C:
    lh $v0, 0x6($s2)
    nop
    bgez $v0, .L801B1520
     nop
    lui $a0, %hi(DrawWaveArtilleryFragment)
    addiu $a0, $a0, %lo(DrawWaveArtilleryFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0x6($s1)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1360
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1360:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(wave_artillery_fragment_angle)
    sh $v0, %lo(wave_artillery_fragment_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $a0, %hi(wave_artillery_fragment_angle)
    lh $a0, %lo(wave_artillery_fragment_angle)($a0)
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042BE0
     sh $v1, 0x10($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal func_80042BE0
     sh $v0, 0xE($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    lui $a1, 0x5555
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x16($s1)
    lhu $v0, 0x2($s2)
    ori $a1, $a1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1520
     nop
    lui $a0, %hi(DrawWaveArtilleryRock)
    addiu $a0, $a0, %lo(DrawWaveArtilleryRock)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s3
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x7D0
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x7D0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1514
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B1514:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s1)
.L801B1520:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B154C
     ori $v1, $zero, 0x14
    lui $v0, %hi(wave_artillery_ball_brightness)
    lhu $v0, %lo(wave_artillery_ball_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(wave_artillery_ball_brightness)
    sh $v0, %lo(wave_artillery_ball_brightness)($at)
.L801B154C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1570:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
