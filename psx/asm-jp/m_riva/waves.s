# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_riva 801B21B0 DrawLeviathanPulsingModelTask
# WHAT IT DOES: Draws a model in the middle of the summon that gets a little larger and smaller all the time.
# HOW: For 135 frames each face goes into the picture at its own depth, for 47 more frames the whole model lies behind everything near. Then the
#      task ends.
# Entry: nothing; the running task. Exit: the packet pointer moves on.
.section .text.DrawLeviathanPulsingModelTask, "ax", @progbits
.globl DrawLeviathanPulsingModelTask
DrawLeviathanPulsingModelTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    sll $a0, $a0, 6
    jal rsin
     andi $a0, $a0, 0xFC0
    sra $v0, $v0, 5
    addiu $v0, $v0, 0x1000
    lui $a0, %hi(leviathan_view_matrix)
    addiu $a0, $a0, %lo(leviathan_view_matrix)
    lui $a1, %hi(leviathan_pulsing_model_matrix)
    addiu $a1, $a1, %lo(leviathan_pulsing_model_matrix)
    addiu $a2, $sp, 0x10
    lui $at, %hi(D_801F35EC)
    sh $v0, %lo(D_801F35EC)($at)
    lui $at, %hi(D_801F35E4)
    sh $v0, %lo(D_801F35E4)($at)
    jal CompMatrix
     sh $v0, 0x0($a1)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v1, 0x2($s0)
    nop
    addiu $v0, $v1, -0x87
    bgez $v0, .L801B2278
     addiu $v0, $v1, -0xB6
    lui $v0, %hi(D_801F35D0)
    addiu $v0, $v0, %lo(D_801F35D0)
    addiu $a0, $v0, -0x4
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sw $zero, 0x0($v0)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801F35D6)
    sh $v0, %lo(D_801F35D6)($at)
    j .L801B22C0
     addiu $a1, $a1, 0x70
.L801B2278:
    bgez $v0, .L801B229C
     addiu $v0, $zero, -0x1
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801F35D0)
    sw $zero, %lo(D_801F35D0)($at)
    lui $at, %hi(D_801F35D6)
    sh $v0, %lo(D_801F35D6)($at)
    j .L801B22A4
     addu $a2, $zero, $zero
.L801B229C:
    j .L801B22F4
     sh $v0, 0x0($s0)
.L801B22A4:
    lui $a0, %hi(leviathan_pulsing_model_request)
    addiu $a0, $a0, %lo(leviathan_pulsing_model_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x406C
.L801B22C0:
    jal DrawEffectModel
     nop
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B22F4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B22F4:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_riva 801B2308 DrawLeviathanRisingWavesTask
# WHAT IT DOES: Draws the two waves that rise out of the ground and come nearer.
# HOW: The first wave turns as it comes, the second one stands and lies one step of depth before it. Both rise by 93 units a frame, the second one
#      a little faster. The whole of a wave has one depth, that of a point in the middle. The task ends after 45 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawLeviathanRisingWavesTask, "ax", @progbits
.globl DrawLeviathanRisingWavesTask
DrawLeviathanRisingWavesTask:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    lui $s1, %hi(leviathan_view_matrix)
    addiu $s1, $s1, %lo(leviathan_view_matrix)
    addu $a0, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s2, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s3, %hi(leviathan_turning_wave_turn)
    addiu $s3, $s3, %lo(leviathan_turning_wave_turn)
    addu $a0, $s3, $zero
    jal RotMatrixYXZ
     lui $a1, 0x1F80
    addu $a0, $s1, $zero
    lh $v0, 0x4($s2)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v1, 0x2($s2)
    lui $a2, 0x1F80
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(leviathan_rising_wave_middle)
    addiu $a0, $a0, %lo(leviathan_rising_wave_middle)
    addiu $a1, $sp, 0x10
    addu $a2, $a1, $zero
    jal RotTransPers
     addu $a3, $a1, $zero
    lui $a0, %hi(leviathan_turning_wave_request)
    addiu $a0, $a0, %lo(leviathan_turning_wave_request)
    addu $a2, $zero, $zero
    sra $s0, $v0, 2
    sll $s0, $s0, 2
    addiu $a1, $s0, 0x74
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addu $a1, $a1, $v0
    lui $a0, %hi(leviathan_standing_wave_turn)
    addiu $a0, $a0, %lo(leviathan_standing_wave_turn)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal RotMatrixYXZ
     lui $a1, 0x1F80
    lui $a0, 0xB60B
    lh $v0, 0x2($s2)
    ori $a0, $a0, 0x60B7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    mult $v1, $a0
    lui $a1, 0x1F80
    lui $a2, 0x1F80
    ori $a2, $a2, 0x20
    lui $a3, %hi(D_1F800018)
    lw $a3, %lo(D_1F800018)($a3)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    subu $a3, $a3, $v0
    lui $at, %hi(D_1F800018)
    sw $a3, %lo(D_1F800018)($at)
    jal CompMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(leviathan_standing_wave_request)
    addiu $a0, $a0, %lo(leviathan_standing_wave_request)
    addu $a2, $zero, $zero
    addiu $s0, $s0, 0x70
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addu $a1, $s0, $a1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B252C
     nop
    lhu $v0, 0x0($s3)
    nop
    addiu $v0, $v0, -0x40
    sh $v0, 0x0($s3)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B252C
     sh $v1, 0x8($s2)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B252C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_riva 801B254C MeasureLeviathanWaveSteps
# WHAT IT DOES: Works out how far each point of a model has to go in one frame to get from its place to another.
# HOW: The way between the two places, divided by the number of frames.
# Entry: the places now, the places to go to, where the steps go, how many frames it takes, how many points. Exit: the steps.
.section .text.MeasureLeviathanWaveSteps, "ax", @progbits
.globl MeasureLeviathanWaveSteps
MeasureLeviathanWaveSteps:
    addiu $sp, $sp, -0x8
    addu $t1, $a0, $zero
    addu $t2, $a1, $zero
    addu $t3, $a2, $zero
    lw $t4, 0x18($sp)
    nop
    blez $t4, .L801B2664
     addu $t0, $zero, $zero
    addiu $a2, $a2, 0x4
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x4
.L801B2578:
    lh $v0, 0x0($t2)
    lh $v1, 0x0($t1)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a3
    bne $a3, $zero, .L801B2598
     nop
    break 7
.L801B2598:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B25B0
     lui $at, 0x8000
    bne $v0, $at, .L801B25B0
     nop
    break 6
.L801B25B0:
    mflo $v0
    nop
    sh $v0, 0x0($t3)
    lh $v0, -0x2($a1)
    lh $v1, -0x2($a0)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a3
    bne $a3, $zero, .L801B25DC
     nop
    break 7
.L801B25DC:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B25F4
     lui $at, 0x8000
    bne $v0, $at, .L801B25F4
     nop
    break 6
.L801B25F4:
    mflo $v0
    nop
    sh $v0, -0x2($a2)
    lh $v1, 0x0($a1)
    lh $v0, 0x0($a0)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a3
    bne $a3, $zero, .L801B2620
     nop
    break 7
.L801B2620:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B2638
     lui $at, 0x8000
    bne $v1, $at, .L801B2638
     nop
    break 6
.L801B2638:
    mflo $v1
    addiu $t1, $t1, 0x8
    addiu $t2, $t2, 0x8
    addiu $t0, $t0, 0x1
    addiu $t3, $t3, 0x8
    addiu $a0, $a0, 0x8
    addiu $a1, $a1, 0x8
    slt $v0, $t0, $t4
    sh $v1, 0x0($a2)
    bne $v0, $zero, .L801B2578
     addiu $a2, $a2, 0x8
.L801B2664:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_riva 801B2670 MoveLeviathanWavePoints
# WHAT IT DOES: Moves each point of a model by its step.
# HOW: Adds the three parts.
# Entry: the places, the steps, how many. Exit: the places.
.section .text.MoveLeviathanWavePoints, "ax", @progbits
.globl MoveLeviathanWavePoints
MoveLeviathanWavePoints:
    addiu $sp, $sp, -0x8
    addu $a3, $a0, $zero
    addu $t1, $a1, $zero
    blez $a2, .L801B26D8
     addu $t0, $zero, $zero
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x4
.L801B268C:
    lhu $v1, 0x0($t1)
    addiu $t1, $t1, 0x8
    lhu $v0, 0x0($a3)
    addiu $t0, $t0, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, -0x2($a0)
    lhu $v1, -0x2($a1)
    addiu $a3, $a3, 0x8
    addu $v0, $v0, $v1
    sh $v0, -0x2($a0)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    addiu $a1, $a1, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    slt $v0, $t0, $a2
    bne $v0, $zero, .L801B268C
     addiu $a0, $a0, 0x8
.L801B26D8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_riva 801B26E4 DrawLeviathanTidalWaveTask
# WHAT IT DOES: Draws the tidal wave, lets it roll over and brings it nearer.
# HOW: In its first 27 frames the points of the model go from shape to shape, four frames for each. From frame 47 on the wave fades to black. It
#      ends after 62 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on; the model's points are changed.
.section .text.DrawLeviathanTidalWaveTask, "ax", @progbits
.globl DrawLeviathanTidalWaveTask
DrawLeviathanTidalWaveTask:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2798
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x1B
    beq $v0, $zero, .L801B2798
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B2780
     nop
    bgez $v1, .L801B274C
     ori $v0, $zero, 0x1E0
    addiu $v1, $v1, 0x3
.L801B274C:
    lui $a0, %hi(leviathan_tidal_wave_points)
    addiu $a0, $a0, %lo(leviathan_tidal_wave_points)
    sw $v0, 0x10($sp)
    sra $v0, $v1, 2
    sll $v0, $v0, 2
    lui $a2, %hi(leviathan_tidal_wave_steps)
    lw $a2, %lo(leviathan_tidal_wave_steps)($a2)
    lui $at, %hi(leviathan_tidal_wave_shapes)
    addiu $at, $at, %lo(leviathan_tidal_wave_shapes)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal MeasureLeviathanWaveSteps
     ori $a3, $zero, 0x4
.L801B2780:
    lui $a0, %hi(leviathan_tidal_wave_points)
    addiu $a0, $a0, %lo(leviathan_tidal_wave_points)
    lui $a1, %hi(leviathan_tidal_wave_steps)
    lw $a1, %lo(leviathan_tidal_wave_steps)($a1)
    jal MoveLeviathanWavePoints
     ori $a2, $zero, 0x1E0
.L801B2798:
    lui $a0, %hi(leviathan_tidal_wave_turn)
    addiu $a0, $a0, %lo(leviathan_tidal_wave_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x18
    lh $v0, 0x4($s1)
    lui $a0, %hi(leviathan_view_matrix)
    addiu $a0, $a0, %lo(leviathan_view_matrix)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x18
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x38
    jal CompMatrix
     sw $v0, 0x34($sp)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2F
    bne $v0, $zero, .L801B2840
     ori $v0, $zero, 0xC0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x8888
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_801F3638)
    sw $v0, %lo(D_801F3638)($at)
    lh $v1, 0x2($s1)
    ori $a0, $a0, 0x8889
    addiu $v1, $v1, -0x2F
    sll $v1, $v1, 12
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F363E)
    sh $v0, %lo(D_801F363E)($at)
    j .L801B2854
     addiu $s0, $sp, 0x38
.L801B2840:
    lui $at, %hi(D_801F3638)
    sw $v0, %lo(D_801F3638)($at)
    lui $at, %hi(D_801F363E)
    sh $zero, %lo(D_801F363E)($at)
    addiu $s0, $sp, 0x38
.L801B2854:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(leviathan_tidal_wave_request)
    addiu $a0, $a0, %lo(leviathan_tidal_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B28D4
     nop
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    lhu $v1, 0x2($s1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3E
    bne $v1, $zero, .L801B28D4
     sh $v0, 0x8($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B28D4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_riva 801B28EC DrawLeviathanSplashTask
# WHAT IT DOES: Draws one splash at a target the tidal wave has reached.
# HOW: An animated sprite that faces the camera, 500 units before its place and twice as large. It ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawLeviathanSplashTask, "ax", @progbits
.globl DrawLeviathanSplashTask
DrawLeviathanSplashTask:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    addiu $a2, $zero, -0x1F4
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801F3664)
    addiu $s0, $s0, %lo(D_801F3664)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0x4
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B2998
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(leviathan_splash_frames)
    lw $v1, %lo(leviathan_splash_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2998
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2998:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
