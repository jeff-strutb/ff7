# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_netsu 801B008C RunHeatWaveRedScreen
# WHAT IT DOES: Lets the whole screen turn red and back.
# HOW: The red grows by 15 in each of the first 16 frames and goes down as fast from frame 17 on. It ends after 32 frames.
# Entry: nothing. Exit: the battle's packet pointer moves on.
.section .text.RunHeatWaveRedScreen, "ax", @progbits
.globl RunHeatWaveRedScreen
RunHeatWaveRedScreen:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(heat_wave_red_level)
    lh $a0, %lo(heat_wave_red_level)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0158
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0108
     nop
    lui $v0, %hi(heat_wave_red_level)
    lhu $v0, %lo(heat_wave_red_level)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(heat_wave_red_level)
    sh $v0, %lo(heat_wave_red_level)($at)
.L801B0108:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B0134
     ori $v1, $zero, 0x20
    lui $v0, %hi(heat_wave_red_level)
    lhu $v0, %lo(heat_wave_red_level)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(heat_wave_red_level)
    sh $v0, %lo(heat_wave_red_level)($at)
.L801B0134:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0158
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0158:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_netsu 801B016C DrawHeatWaveBall
# WHAT IT DOES: Draws the ball of glowing air in the middle of the battle.
# HOW: It grows by a quarter of its size in each frame. An outer shell with its own shade shows more as the light goes down, the inside is one of
#      ten models by turns, and a sprite lies over them. The point the camera looks at shakes up and down. The light goes down from frame 15 on;
#      the ball ends after 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target is changed.
.section .text.DrawHeatWaveBall, "ax", @progbits
.globl DrawHeatWaveBall
DrawHeatWaveBall:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    lui $a1, %hi(heat_wave_ball_scale)
    addiu $a1, $a1, %lo(heat_wave_ball_scale)
    sll $v0, $v0, 10
    lui $at, %hi(D_801D6214)
    sw $v0, %lo(D_801D6214)($at)
    lui $at, %hi(D_801D6210)
    sw $v0, %lo(D_801D6210)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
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
    lui $s0, %hi(heat_wave_ball_request)
    addiu $s0, $s0, %lo(heat_wave_ball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(heat_wave_ball_shell_model)
    addiu $v0, $v0, %lo(heat_wave_ball_shell_model)
    sw $v0, 0x0($s0)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_801D6164)
    sw $v0, %lo(D_801D6164)($at)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(heat_wave_ball_light)
    lh $v1, %lo(heat_wave_ball_light)($v1)
    nop
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D616A)
    sh $v0, %lo(D_801D616A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, 0x6666
    lhu $t1, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $t1, $t1, 16
    sra $t0, $t1, 16
    mult $t0, $v1
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(heat_wave_packet_pointer)
    sw $a3, %lo(heat_wave_packet_pointer)($at)
    addiu $a1, $a1, 0x70
    sra $t1, $t1, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $t1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $t0, $t0, $v0
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $at, %hi(heat_wave_ball_models)
    addiu $at, $at, %lo(heat_wave_ball_models)
    addu $at, $at, $t0
    lw $t0, 0x0($at)
    lui $v0, %hi(heat_wave_ball_light)
    lh $v0, %lo(heat_wave_ball_light)($v0)
    ori $v1, $zero, 0x28
    lui $at, %hi(D_801D6164)
    sw $v1, %lo(D_801D6164)($at)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D616A)
    sh $v0, %lo(D_801D616A)($at)
    jal DrawEffectModel
     sw $t0, 0x0($a0)
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D619C)
    addiu $v1, $v1, %lo(D_801D619C)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    lui $v0, %hi(heat_wave_ball_light)
    lh $v0, %lo(heat_wave_ball_light)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D619E)
    sb $v0, %lo(D_801D619E)($at)
    lui $at, %hi(D_801D619D)
    sb $v0, %lo(D_801D619D)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B0418
     nop
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, 0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B03F4
     ori $v1, $zero, 0x1E
    lui $v0, %hi(heat_wave_ball_light)
    lhu $v0, %lo(heat_wave_ball_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(heat_wave_ball_light)
    sh $v0, %lo(heat_wave_ball_light)($at)
.L801B03F4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0418
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0418:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_netsu 801B04EC DrawHeatWaveStone
# WHAT IT DOES: Draws one stone that is torn up from the ground.
# HOW: One of four models. It rises by 100 a frame, turns, and gets darker for 15 frames.
# Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
.section .text.DrawHeatWaveStone, "ax", @progbits
.globl DrawHeatWaveStone
DrawHeatWaveStone:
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
    lui $a1, %hi(heat_wave_stone_scale)
    addiu $a1, $a1, %lo(heat_wave_stone_scale)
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
    lui $t0, %hi(D_801D61CE)
    addiu $t0, $t0, %lo(D_801D61CE)
    addiu $a0, $t0, -0xA
    ori $v0, $zero, 0x80
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(heat_wave_stone_models)
    addiu $at, $at, %lo(heat_wave_stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B062C
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0x64
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B062C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B062C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_netsu 801B0644 DrawHeatWaveFragment
# WHAT IT DOES: Draws one glowing fragment that flies up from the ground.
# HOW: One of sixteen pictures that faces the camera. It rises by 300 a frame and gets darker for 15 frames.
# Entry: nothing; the running task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawHeatWaveFragment, "ax", @progbits
.globl DrawHeatWaveFragment
DrawHeatWaveFragment:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D61EC)
    addiu $v1, $v1, %lo(D_801D61EC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D61EA)
    sb $v0, %lo(D_801D61EA)($at)
    lui $at, %hi(D_801D61E9)
    sb $v0, %lo(D_801D61E9)($at)
    lui $at, %hi(D_801D61E8)
    sb $v0, %lo(D_801D61E8)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B0718
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x12C
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0718
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0718:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_netsu 801B072C DrawHeatWaveGroundRing
# WHAT IT DOES: Draws the ring that spreads from the ball and the dust that runs over the ground, and throws up what lies there.
# HOW: The ring is a model that turns, the dust a sprite laid flat on the ground; both grow and get darker for 20 frames. In each frame two
#      fragments, a stone and four flames start at random places on a circle that grows with them.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; seven tasks more.
.section .text.DrawHeatWaveGroundRing, "ax", @progbits
.globl DrawHeatWaveGroundRing
DrawHeatWaveGroundRing:
    addiu $sp, $sp, -0x88
    sw $s3, 0x74($sp)
    addiu $s3, $sp, 0x20
    addu $a0, $s3, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x6C($sp)
    addiu $s1, $sp, 0x48
    sw $ra, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x20($sp)
    sll $v1, $v1, 5
    addu $s4, $v1, $v0
    lhu $v0, 0x2($s4)
    addu $a1, $s1, $zero
    sh $zero, 0x24($sp)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x22($sp)
    addu $a0, $s1, $zero
    lh $v1, 0x2($s4)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    lh $v0, 0x4($s4)
    addu $a1, $s1, $zero
    sw $v0, 0x5C($sp)
    lh $v0, 0x6($s4)
    addiu $s0, $sp, 0x28
    sw $v0, 0x60($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x64($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D61FA)
    addiu $t0, $t0, %lo(D_801D61FA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s4)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    ori $v0, $zero, 0x400
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    jal RotMatrix
     sh $v0, 0x20($sp)
    addu $a0, $s1, $zero
    lh $v1, 0x2($s4)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    addu $a0, $s2, $zero
    lh $v0, 0x4($s4)
    addu $a1, $s1, $zero
    sw $zero, 0x60($sp)
    sw $v0, 0x5C($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x64($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D6204)
    addiu $t0, $t0, %lo(D_801D6204)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s4)
    lui $a3, %hi(heat_wave_packet_pointer)
    lw $a3, %lo(heat_wave_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D6206)
    sb $v1, %lo(D_801D6206)($at)
    lui $at, %hi(D_801D6205)
    sb $v1, %lo(D_801D6205)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(heat_wave_packet_pointer)
    sw $v0, %lo(heat_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B0B84
     addu $s2, $zero, $zero
    lh $v1, 0x2($s4)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $s6, $v0, 4
    sll $v0, $v0, 20
    sra $s3, $v0, 16
.L801B0958:
    lui $a0, %hi(DrawHeatWaveFragment)
    addiu $a0, $a0, %lo(DrawHeatWaveFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $s5
    bgez $v0, .L801B0988
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0988:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09E8
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B09E8:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sh $v0, 0x16($s1)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0958
     nop
    lui $a0, %hi(DrawHeatWaveStone)
    addiu $a0, $a0, %lo(DrawHeatWaveStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s5
    bgez $v0, .L801B0A38
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A38:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    sll $v1, $s6, 16
    sra $s3, $v1, 16
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AA0
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0AA0:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x16($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AC0
     addu $s2, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B0AC0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
.L801B0AD0:
    lui $a0, %hi(DrawHeatWaveDust)
    addiu $a0, $a0, %lo(DrawHeatWaveDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    bgez $v0, .L801B0B00
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0B00:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    bne $v1, $zero, .L801B0AD0
     sh $v0, 0x8($s1)
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B84
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0B84:
    lw $ra, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_netsu 801B0BB0 RunHeatWaveEffect
# WHAT IT DOES: Runs Heat Wave frame by frame.
# HOW: Frame 0 starts the ball and the ring, 1200 above the middle of the battle. Frame 12 starts the red screen, frame 28 lets the stage get
#      light again, and frame 35 tells the battle of the hit on each target. The task ends at 50.
# Entry: nothing. Exit: the targets are told of the hit.
.section .text.RunHeatWaveEffect, "ax", @progbits
.globl RunHeatWaveEffect
RunHeatWaveEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0CF0
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0C3C
     nop
    lui $a0, %hi(DrawHeatWaveBall)
    addiu $a0, $a0, %lo(DrawHeatWaveBall)
    jal StartEffectTask
     addiu $s0, $zero, -0x4B0
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lui $a0, %hi(DrawHeatWaveGroundRing)
    addiu $a0, $a0, %lo(DrawHeatWaveGroundRing)
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    jal StartEffectTask
     sh $zero, 0x8($v0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    sh $zero, 0x8($v0)
.L801B0C3C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0C64
     ori $v0, $zero, 0x1C
    lui $a0, %hi(RunHeatWaveRedScreen)
    addiu $a0, $a0, %lo(RunHeatWaveRedScreen)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1C
.L801B0C64:
    bne $v1, $v0, .L801B0C74
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B0C74:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0CCC
     nop
    addu $s0, $zero, $zero
.L801B0C88:
    lui $v1, %hi(heat_wave_targets)
    lh $v1, %lo(heat_wave_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0CB4
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B0CB4:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0C88
     nop
.L801B0CCC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CF0:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_netsu 801B0D0C StartHeatWaveEffect
# WHAT IT DOES: Starts Heat Wave.
# HOW: Starts the task that changes the packet buffers and loads the textures. Its own task is given a place on the attacker and the middle of the
#      targets, which nothing reads.
# Entry: targets, attacker. Exit: the targets are kept; two tasks more.
.section .text.StartHeatWaveEffect, "ax", @progbits
.globl StartHeatWaveEffect
StartHeatWaveEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(HeatWavePacketBufferTask)
    addiu $a0, $a0, %lo(HeatWavePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(heat_wave_textures)
    addiu $a0, $a0, %lo(heat_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunHeatWaveEffect)
    addiu $a0, $a0, %lo(RunHeatWaveEffect)
    lui $at, %hi(heat_wave_targets)
    sh $s1, %lo(heat_wave_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
