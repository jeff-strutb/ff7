# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hadoho 801B04C8 RunWaveCannonScreenGlow
# WHAT IT DOES: Lets the whole screen glow orange while the wave cannon fires.
# HOW: Adds red and half as much green to the screen. The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from
#      frame 35 on and ends at 50.
# Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
.section .text.RunWaveCannonScreenGlow, "ax", @progbits
.globl RunWaveCannonScreenGlow
RunWaveCannonScreenGlow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(cannon_screen_glow)
    lhu $a1, %lo(cannon_screen_glow)($a1)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sll $a1, $a1, 16
    sra $a0, $a1, 16
    jal AddScreenColour
     sra $a1, $a1, 17
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B059C
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B054C
     nop
    lui $v0, %hi(cannon_screen_glow)
    lhu $v0, %lo(cannon_screen_glow)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(cannon_screen_glow)
    sh $v0, %lo(cannon_screen_glow)($at)
.L801B054C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B0578
     ori $v1, $zero, 0x32
    lui $v0, %hi(cannon_screen_glow)
    lhu $v0, %lo(cannon_screen_glow)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(cannon_screen_glow)
    sh $v0, %lo(cannon_screen_glow)($at)
.L801B0578:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B059C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B059C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hadoho 801B0B44 DrawWaveCannonTrailRing
# WHAT IT DOES: Draws a ring that the ball of the wave cannon leaves behind.
# HOW: Shows from frame 3 on, turned the way the cannon points. Shrinks by 400 a frame and fades. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaveCannonTrailRing, "ax", @progbits
.globl DrawWaveCannonTrailRing
DrawWaveCannonTrailRing:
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
    bne $v0, $zero, .L801B0C78
     nop
    lui $a0, %hi(cannon_trail_ring_turn)
    addiu $a0, $a0, %lo(cannon_trail_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $a0, %hi(cannon_aim_matrix)
    addiu $a0, $a0, %lo(cannon_aim_matrix)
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
    lui $t0, %hi(D_801D55A6)
    addiu $t0, $t0, %lo(D_801D55A6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(cannon_packet_pointer)
    lw $a3, %lo(cannon_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $at, %hi(cannon_packet_pointer)
    sw $v0, %lo(cannon_packet_pointer)($at)
.L801B0C78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CB0
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CB0:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_hadoho 801B0CC8 DrawWaveCannonExplosion
# WHAT IT DOES: Moves and draws an explosion of the wave cannon at a target.
# HOW: Runs as a draw task and ends after the last picture of the sprite.
# Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawWaveCannonExplosion, "ax", @progbits
.globl DrawWaveCannonExplosion
DrawWaveCannonExplosion:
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
    lui $v1, %hi(D_801D55B4)
    addiu $v1, $v1, %lo(D_801D55B4)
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
    bne $v1, $zero, .L801B0DA0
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
    lui $v1, %hi(D_801D53AC)
    lw $v1, %lo(D_801D53AC)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0DA0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0DA0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hadoho 801B0DB4 DrawWaveCannonChargeLight
# WHAT IT DOES: Draws the light where the power gathers.
# HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures. Ends at 40.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaveCannonChargeLight, "ax", @progbits
.globl DrawWaveCannonChargeLight
DrawWaveCannonChargeLight:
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
    lui $t0, %hi(D_801D55C0)
    addiu $t0, $t0, %lo(D_801D55C0)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(cannon_packet_pointer)
    lw $a3, %lo(cannon_packet_pointer)($a3)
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
    lui $at, %hi(cannon_packet_pointer)
    sw $v0, %lo(cannon_packet_pointer)($at)
    bne $v1, $zero, .L801B0EA0
     ori $v1, $zero, 0x28
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0EA0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0EA0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hadoho 801B10A8 DrawWaveCannonBall
# WHAT IT DOES: Moves and draws the ball of the wave cannon and tears up the ground on its way.
# HOW: Three models and a light that flickers. It leaves a ring behind every other frame. As long as it is over the ground it throws up a
#      fragment each frame and a rock every third. Fades from frame 13 on and ends at 20.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawWaveCannonBall, "ax", @progbits
.globl DrawWaveCannonBall
DrawWaveCannonBall:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(cannon_ball_turn)
    addiu $a0, $a0, %lo(cannon_ball_turn)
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
    lui $a0, %hi(cannon_aim_matrix)
    addiu $a0, $a0, %lo(cannon_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(cannon_ball_scale)
    addiu $a1, $a1, %lo(cannon_ball_scale)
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
    lui $s0, %hi(D_801D55FE)
    addiu $s0, $s0, %lo(D_801D55FE)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(cannon_packet_pointer)
    lw $a3, %lo(cannon_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cannon_ball_model_1)
    addiu $v0, $v0, %lo(cannon_ball_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(cannon_ball_brightness)
    lhu $v0, %lo(cannon_ball_brightness)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cannon_ball_model_2)
    addiu $v0, $v0, %lo(cannon_ball_model_2)
    lui $at, %hi(cannon_packet_pointer)
    sw $a3, %lo(cannon_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cannon_ball_model_3)
    addiu $v0, $v0, %lo(cannon_ball_model_3)
    lui $at, %hi(cannon_packet_pointer)
    sw $a3, %lo(cannon_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x4000
    lui $at, %hi(cannon_packet_pointer)
    sw $v0, %lo(cannon_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D5608)
    addiu $a1, $a1, %lo(D_801D5608)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(cannon_ball_brightness)
    lh $v1, %lo(cannon_ball_brightness)($v1)
    lui $a3, %hi(cannon_packet_pointer)
    lw $a3, %lo(cannon_packet_pointer)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D560A)
    sb $v0, %lo(D_801D560A)($at)
    lui $at, %hi(D_801D5609)
    sb $v0, %lo(D_801D5609)($at)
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
    lui $at, %hi(D_801D560C)
    sh $v1, %lo(D_801D560C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cannon_packet_pointer)
    sw $v0, %lo(cannon_packet_pointer)($at)
    bne $v1, $zero, .L801B1578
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
    bne $v1, $zero, .L801B1314
     sh $v0, 0x8($s2)
    lui $a0, %hi(DrawWaveCannonTrailRing)
    addiu $a0, $a0, %lo(DrawWaveCannonTrailRing)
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
.L801B1314:
    lh $v0, 0x6($s2)
    nop
    bgez $v0, .L801B1528
     nop
    lui $a0, %hi(DrawWaveCannonFragment)
    addiu $a0, $a0, %lo(DrawWaveCannonFragment)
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
    bgez $v1, .L801B1368
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1368:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(cannon_fragment_angle)
    sh $v0, %lo(cannon_fragment_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $a0, %hi(cannon_fragment_angle)
    lh $a0, %lo(cannon_fragment_angle)($a0)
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
    bne $a0, $zero, .L801B1528
     nop
    lui $a0, %hi(DrawWaveCannonRock)
    addiu $a0, $a0, %lo(DrawWaveCannonRock)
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
    bgez $v1, .L801B151C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B151C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s1)
.L801B1528:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B1554
     ori $v1, $zero, 0x14
    lui $v0, %hi(cannon_ball_brightness)
    lhu $v0, %lo(cannon_ball_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(cannon_ball_brightness)
    sh $v0, %lo(cannon_ball_brightness)($at)
.L801B1554:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1578
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1578:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hadoho 801B1598 RunWaveCannon
# WHAT IT DOES: Runs the wave cannon frame by frame.
# HOW: Frame 0 gathers power at the attacker with a flash and a light. Frame 20 fires: beam, ball and a glow over the screen; from then on
#      the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction at every target. Frame 40
#      tells the battle of the hits. The stage gets light from frame 54 on; the task ends at 75.
# Entry: nothing; the running task holds place and step of the ball. Exit: nothing.
.section .text.RunWaveCannon, "ax", @progbits
.globl RunWaveCannon
RunWaveCannon:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s1, 0x4C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1954
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B165C
     nop
    lui $a0, %hi(DrawWaveCannonFlash)
    addiu $a0, $a0, %lo(DrawWaveCannonFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawWaveCannonChargeLight)
    addiu $a0, $a0, %lo(DrawWaveCannonChargeLight)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    ori $a0, $zero, 0x174
    sh $v0, 0x8($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B165C:
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $s3, $v0, .L801B1724
     nop
    lui $a0, %hi(DrawWaveCannonBeam)
    addiu $a0, $a0, %lo(DrawWaveCannonBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawWaveCannonBall)
    addiu $a0, $a0, %lo(DrawWaveCannonBall)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s2)
    ori $a0, $zero, 0x176
    sh $v0, 0x10($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s3, .L801B1724
     nop
    lui $a0, %hi(RunWaveCannonScreenGlow)
    addiu $a0, $a0, %lo(RunWaveCannonScreenGlow)
    jal StartEffectTask
     nop
.L801B1724:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B173C
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B173C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1880
     nop
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x20
.L801B175C:
    lui $v1, %hi(cannon_targets)
    lh $v1, %lo(cannon_targets)($v1)
    sll $v0, $s3, 16
    sra $s1, $v0, 16
    srav $v1, $v1, $s1
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1868
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawWaveCannonExplosion)
    addiu $a0, $a0, %lo(DrawWaveCannonExplosion)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s0, $v0, $v1
    addu $a0, $s1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x50
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal func_80042BE0
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B17FC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B17FC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B181C
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B181C:
    addu $a1, $s4, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1C($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1A($sp)
    addu $a0, $s4, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s3, 0x1
.L801B1868:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B175C
     nop
.L801B1880:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B18E4
     nop
    addu $s3, $zero, $zero
.L801B1894:
    lui $v1, %hi(cannon_targets)
    lh $v1, %lo(cannon_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B18C0
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B18C0:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1894
     ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B18E4:
    lhu $v0, 0x2($s2)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x15
    bne $v0, $zero, .L801B1930
     srl $v0, $a2, 31
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 11
    addiu $v1, $v1, 0x10
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B1930:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x4B
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1954
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1954:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
