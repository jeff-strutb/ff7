# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_slow 801B0020 SetSlowClockSteps
# WHAT IT DOES: Works out how each point of the clock moves in one frame to get from one shape to another.
# HOW: The way of each point divided by the number of frames.
# Entry: the points as they are, the points as they are to be, the number of frames. Exit: the steps of all points.
.section .text.SetSlowClockSteps, "ax", @progbits
.globl SetSlowClockSteps
SetSlowClockSteps:
    addu $a3, $zero, $zero
    addiu $t1, $a1, 0x4
    addiu $t0, $a0, 0x4
.L801B002C:
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B004C
     nop
    break 7
.L801B004C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0064
     lui $at, 0x8000
    bne $v0, $at, .L801B0064
     nop
    break 6
.L801B0064:
    mflo $v0
    nop
    lui $at, %hi(slow_clock_steps)
    addiu $at, $at, %lo(slow_clock_steps)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lh $v0, -0x2($t1)
    lh $v1, -0x2($t0)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B009C
     nop
    break 7
.L801B009C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B00B4
     lui $at, 0x8000
    bne $v0, $at, .L801B00B4
     nop
    break 6
.L801B00B4:
    mflo $v0
    nop
    lui $at, %hi(D_801BA88E)
    addiu $at, $at, %lo(D_801BA88E)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lh $v1, 0x0($t1)
    lh $v0, 0x0($t0)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a2
    bne $a2, $zero, .L801B00EC
     nop
    break 7
.L801B00EC:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0104
     lui $at, 0x8000
    bne $v1, $at, .L801B0104
     nop
    break 6
.L801B0104:
    mflo $v1
    addiu $a0, $a0, 0x8
    addiu $a1, $a1, 0x8
    addiu $t0, $t0, 0x8
    lui $at, %hi(D_801BA890)
    addiu $at, $at, %lo(D_801BA890)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    addiu $a3, $a3, 0x8
    slti $v0, $a3, 0x890
    bne $v0, $zero, .L801B002C
     addiu $t1, $t1, 0x8
    jr $ra
     nop

# @routine m_slow 801B013C MoveSlowClockPoints
# WHAT IT DOES: Moves the points of the clock by one frame.
# HOW: Adds to each its step.
# Entry: the points. Exit: they are changed.
.section .text.MoveSlowClockPoints, "ax", @progbits
.globl MoveSlowClockPoints
MoveSlowClockPoints:
    addu $a2, $zero, $zero
    addiu $a1, $a0, 0x4
.L801B0144:
    lhu $v0, 0x0($a0)
    lui $at, %hi(slow_clock_steps)
    addiu $at, $at, %lo(slow_clock_steps)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x2($a1)
    lui $at, %hi(D_801BA88E)
    addiu $at, $at, %lo(D_801BA88E)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a0, $a0, 0x8
    addu $v0, $v0, $v1
    sh $v0, -0x2($a1)
    lhu $v0, 0x0($a1)
    lui $at, %hi(D_801BA890)
    addiu $at, $at, %lo(D_801BA890)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a2, $a2, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    slti $v0, $a2, 0x890
    bne $v0, $zero, .L801B0144
     addiu $a1, $a1, 0x8
    jr $ra
     nop

# @routine m_slow 801B01B8 RunSlowClock
# WHAT IT DOES: Draws the clock of Slow with its hand and moves it.
# HOW: For 30 frames it flies to the targets, and its points go from the first shape to the second. In the next 15 frames it turns to the camera:
#      its first axis goes over to the camera's, and the two others are made to fit. In the last 15 frames the points go to a third shape while the
#      clock tumbles, grows to four times its size and fades to black; the targets are hit when that begins. The hand is a model of its own that
#      turns by 256 in each frame. While the battle is paused the clock is drawn but does not move.
# Entry: nothing; the running task has the place and its step. Exit: the packet pointer moves on.
.section .text.RunSlowClock, "ax", @progbits
.globl RunSlowClock
RunSlowClock:
    addiu $sp, $sp, -0xB8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xB0($sp)
    sw $s5, 0xAC($sp)
    sw $s4, 0xA8($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    sw $s0, 0x98($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $s2, 0x2($s3)
    nop
    slti $v0, $s2, 0x1E
    beq $v0, $zero, .L801B0284
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0278
     addu $s4, $zero, $zero
    bne $s2, $zero, .L801B0238
     nop
    lui $a0, %hi(slow_clock_points)
    addiu $a0, $a0, %lo(slow_clock_points)
    lui $a1, %hi(slow_clock_flat_shape)
    addiu $a1, $a1, %lo(slow_clock_flat_shape)
    jal SetSlowClockSteps
     ori $a2, $zero, 0x1E
.L801B0238:
    lui $a0, %hi(slow_clock_points)
    addiu $a0, $a0, %lo(slow_clock_points)
    jal MoveSlowClockPoints
     addu $s4, $zero, $zero
    lhu $v0, 0x4($s3)
    lhu $v1, 0xC($s3)
    lhu $a0, 0xE($s3)
    lhu $a1, 0x10($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s3)
    lhu $v1, 0x8($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s3)
    sh $v1, 0x8($s3)
.L801B0278:
    addu $s5, $zero, $zero
    j .L801B03BC
     ori $v0, $zero, 0x1000
.L801B0284:
    addiu $s2, $s2, -0x1E
    slti $v0, $s2, 0xF
    beq $v0, $zero, .L801B02A0
     addu $s4, $zero, $zero
    addu $s5, $zero, $zero
    j .L801B03BC
     ori $v0, $zero, 0x1000
.L801B02A0:
    addiu $s2, $s2, -0xF
    slti $v0, $s2, 0xF
    beq $v0, $zero, .L801B03CC
     addiu $v0, $zero, -0x1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0370
     lui $a1, 0x8888
    bne $s2, $zero, .L801B0334
     nop
    lui $a0, %hi(slow_clock_points)
    addiu $a0, $a0, %lo(slow_clock_points)
    lui $a1, %hi(slow_clock_melted_shape)
    addiu $a1, $a1, %lo(slow_clock_melted_shape)
    jal SetSlowClockSteps
     ori $a2, $zero, 0xF
    addu $s0, $zero, $zero
.L801B02E8:
    lui $v0, %hi(slow_targets)
    lh $v0, %lo(slow_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B030C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B030C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B02E8
     nop
    lui $at, %hi(D_801BA868)
    sh $zero, %lo(D_801BA868)($at)
    lui $at, %hi(D_801BA866)
    sh $zero, %lo(D_801BA866)($at)
    lui $at, %hi(slow_clock_spin)
    sh $zero, %lo(slow_clock_spin)($at)
.L801B0334:
    lui $a0, %hi(slow_clock_points)
    addiu $a0, $a0, %lo(slow_clock_points)
    jal MoveSlowClockPoints
     nop
    lui $v0, %hi(slow_clock_spin)
    addiu $v0, $v0, %lo(slow_clock_spin)
    lhu $v1, 0x0($v0)
    lui $a0, %hi(D_801BA866)
    lhu $a0, %lo(D_801BA866)($a0)
    addiu $v1, $v1, 0x104
    addiu $a0, $a0, 0x87
    sh $v1, 0x0($v0)
    lui $at, %hi(D_801BA866)
    sh $a0, %lo(D_801BA866)($at)
    lui $a1, 0x8888
.L801B0370:
    ori $a1, $a1, 0x8889
    sll $a0, $s2, 12
    mult $a0, $a1
    sll $v1, $s2, 1
    mfhi $v0
    addu $v1, $v1, $s2
    sll $v1, $v1, 12
    mult $v1, $a1
    ori $s5, $zero, 0x8
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    sra $a0, $a0, 31
    subu $s4, $v0, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
.L801B03BC:
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    j .L801B03D4
     sw $v0, 0x58($sp)
.L801B03CC:
    j .L801B0774
     sh $v0, 0x0($s3)
.L801B03D4:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s3)
    lui $a1, %hi(D_801BB13C)
    addiu $a1, $a1, %lo(D_801BB13C)
    sw $v0, 0x0($a1)
    lh $v0, 0x6($s3)
    addiu $a2, $sp, 0x10
    lui $at, %hi(D_801BB140)
    sw $v0, %lo(D_801BB140)($at)
    lh $v0, 0x8($s3)
    nop
    lui $at, %hi(D_801BB144)
    sw $v0, %lo(D_801BB144)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lh $s2, 0x2($s3)
    nop
    slti $v0, $s2, 0x1E
    bne $v0, $zero, .L801B064C
     addiu $a0, $sp, 0x10
    addiu $s2, $s2, -0x1E
    slti $v0, $s2, 0xF
    beq $v0, $zero, .L801B0594
     ori $s0, $zero, 0xF
    lh $v0, 0x10($sp)
    subu $s0, $s0, $s2
    mult $v0, $s0
    lui $s1, 0x8888
    ori $s1, $s1, 0x8889
    mflo $v0
    sll $a3, $s2, 12
    addu $a3, $a3, $v0
    mult $a3, $s1
    mfhi $v1
    lh $v0, 0x16($sp)
    nop
    mult $v0, $s0
    mflo $t0
    mult $t0, $s1
    mfhi $a2
    lh $v0, 0x1C($sp)
    nop
    mult $v0, $s0
    mflo $t1
    addiu $s2, $sp, 0x68
    addu $a0, $s2, $zero
    mult $t1, $s1
    addu $a1, $s2, $zero
    addu $v1, $v1, $a3
    sra $v1, $v1, 3
    sra $a3, $a3, 31
    subu $v1, $v1, $a3
    sw $v1, 0x68($sp)
    addu $a2, $a2, $t0
    sra $a2, $a2, 3
    sra $t0, $t0, 31
    subu $a2, $a2, $t0
    sw $a2, 0x6C($sp)
    mfhi $v0
    addu $v0, $v0, $t1
    sra $v0, $v0, 3
    sra $t1, $t1, 31
    subu $v0, $v0, $t1
    jal func_8003A08C
     sw $v0, 0x70($sp)
    lh $v0, 0x12($sp)
    nop
    mult $v0, $s0
    mflo $v1
    lhu $a2, 0x6C($sp)
    lhu $a3, 0x70($sp)
    mult $v1, $s1
    lh $t0, 0x18($sp)
    lh $t1, 0x1E($sp)
    addiu $s0, $sp, 0x78
    addu $a0, $s0, $zero
    lhu $v0, 0x68($sp)
    addu $a1, $s0, $zero
    sh $a2, 0x16($sp)
    sh $a3, 0x1C($sp)
    sw $t0, 0x7C($sp)
    sw $t1, 0x80($sp)
    sh $v0, 0x10($sp)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x78($sp)
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x88
    lhu $v0, 0x78($sp)
    lhu $v1, 0x7C($sp)
    lhu $a3, 0x80($sp)
    addu $a2, $s0, $zero
    sh $v0, 0x12($sp)
    sh $v1, 0x18($sp)
    jal OuterProduct12
     sh $a3, 0x1E($sp)
    addu $a0, $s0, $zero
    jal func_8003A08C
     addu $a1, $a0, $zero
    lhu $v0, 0x88($sp)
    lhu $v1, 0x8C($sp)
    lhu $a0, 0x90($sp)
    sh $v0, 0x14($sp)
    sh $v1, 0x1A($sp)
    j .L801B0648
     sh $a0, 0x20($sp)
.L801B0594:
    addiu $s0, $sp, 0x78
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    lh $v1, 0x18($sp)
    lh $a2, 0x1E($sp)
    ori $v0, $zero, 0x1000
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x1000
    sw $v0, 0x68($sp)
    sh $zero, 0x1C($sp)
    sw $zero, 0x70($sp)
    sh $zero, 0x16($sp)
    sw $zero, 0x6C($sp)
    sw $zero, 0x78($sp)
    sw $v1, 0x7C($sp)
    jal func_8003A08C
     sw $a2, 0x80($sp)
    addiu $a0, $sp, 0x68
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x88
    lhu $v0, 0x78($sp)
    lhu $v1, 0x7C($sp)
    lhu $a3, 0x80($sp)
    addu $a2, $s0, $zero
    sh $v0, 0x12($sp)
    sh $v1, 0x18($sp)
    jal OuterProduct12
     sh $a3, 0x1E($sp)
    addu $a0, $s0, $zero
    jal func_8003A08C
     addu $a1, $a0, $zero
    lui $a0, %hi(slow_clock_spin)
    addiu $a0, $a0, %lo(slow_clock_spin)
    addiu $s0, $sp, 0x30
    lhu $v0, 0x88($sp)
    lhu $v1, 0x8C($sp)
    lhu $a2, 0x90($sp)
    addu $a1, $s0, $zero
    sh $v0, 0x14($sp)
    sh $v1, 0x1A($sp)
    jal RotMatrixYXZ
     sh $a2, 0x20($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
.L801B0648:
    addiu $a0, $sp, 0x10
.L801B064C:
    jal ScaleMatrix
     addiu $a1, $sp, 0x58
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801BA870)
    addiu $v0, $v0, %lo(D_801BA870)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(slow_packet_pointer)
    lw $a3, %lo(slow_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $s1, $s5, 0x80
    sw $s1, 0x0($v0)
    lui $at, %hi(D_801BA876)
    sh $s4, %lo(D_801BA876)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x50
    addiu $s0, $sp, 0x30
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v1, 0x2($s3)
    addu $a1, $s0, $zero
    lui $at, %hi(slow_packet_pointer)
    sw $v0, %lo(slow_packet_pointer)($at)
    sll $v1, $v1, 8
    subu $v1, $zero, $v1
    jal RotMatrixYXZ
     sh $v1, 0x54($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    addu $a2, $s0, $zero
    sw $zero, 0x4C($sp)
    sw $zero, 0x48($sp)
    jal CompMatrix
     sw $zero, 0x44($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801BA880)
    addiu $v0, $v0, %lo(D_801BA880)
    addiu $a0, $v0, -0x4
    lui $a3, %hi(slow_packet_pointer)
    lw $a3, %lo(slow_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sw $s1, 0x0($v0)
    lui $at, %hi(D_801BA886)
    sh $s4, %lo(D_801BA886)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(slow_packet_pointer)
    sw $v0, %lo(slow_packet_pointer)($at)
    bne $v1, $zero, .L801B0774
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0774:
    lw $ra, 0xB0($sp)
    lw $s5, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_slow 801B07FC StartSlowTasks
# WHAT IT DOES: Starts Slow.
# HOW: Loads the textures, starts the task of the packet buffers and copies the model of the clock, as its points are going to be changed. The clock
#      starts in the corner of the view that lies across from the middle of the targets: that corner is turned back from the camera's axes to the
#      battle's. In 30 frames it is to be 1000 above the targets. The sound comes from the side where they stand.
# Entry: the targets as bits. Exit: the tasks run.
.section .text.StartSlowTasks, "ax", @progbits
.globl StartSlowTasks
StartSlowTasks:
    addiu $sp, $sp, -0x68
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(slow_textures)
    addiu $a0, $a0, %lo(slow_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x64($sp)
    sw $s1, 0x5C($sp)
    jal EffectTexturesLoad
     sw $s0, 0x58($sp)
    lui $a0, %hi(SlowPacketBufferTask)
    addiu $a0, $a0, %lo(SlowPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a1, %hi(slow_clock_model)
    addiu $a1, $a1, %lo(slow_clock_model)
    lui $a0, %hi(slow_clock_working_model)
    addiu $a0, $a0, %lo(slow_clock_working_model)
    addu $v1, $zero, $zero
.L801B0850:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a0)
    slti $v0, $v1, 0x21E4
    bne $v0, $zero, .L801B0850
     addiu $a0, $a0, 0x4
    addu $a0, $s2, $zero
    lui $s0, %hi(slow_targets_centre)
    addiu $s0, $s0, %lo(slow_targets_centre)
    lui $at, %hi(slow_targets)
    sh $s2, %lo(slow_targets)($at)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    lui $a0, %hi(RunSlowClock)
    addiu $a0, $a0, %lo(RunSlowClock)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x40
    addiu $a2, $sp, 0x50
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal RotTrans
     addu $s1, $v0, $v1
    lw $v0, 0x40($sp)
    nop
    bgez $v0, .L801B08CC
     addiu $v0, $zero, -0x7D0
    ori $v0, $zero, 0x7D0
.L801B08CC:
    sh $v0, 0x10($sp)
    lw $v0, 0x44($sp)
    nop
    bgez $v0, .L801B08E4
     addiu $v0, $zero, -0x3E8
    ori $v0, $zero, 0x3E8
.L801B08E4:
    sh $v0, 0x12($sp)
    lui $v1, %hi(D_800FA650)
    addiu $v1, $v1, %lo(D_800FA650)
    addiu $a0, $v1, -0x14
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x0($v1)
    lui $a2, %hi(D_800FA654)
    lhu $a2, %lo(D_800FA654)($a2)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(D_800FA658)
    lhu $v1, %lo(D_800FA658)($v1)
    subu $v0, $v0, $a2
    subu $v1, $zero, $v1
    sh $v0, 0x12($sp)
    jal TransposeMatrix
     sh $v1, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addiu $a2, $s1, 0x4
    lui $a0, 0x8888
    lui $v1, %hi(slow_targets_centre)
    lh $v1, %lo(slow_targets_centre)($v1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    sh $v0, 0x18($sp)
    lh $v0, 0x6($s1)
    lui $v1, %hi(D_801BB122)
    lh $v1, %lo(D_801BB122)($v1)
    addiu $v0, $v0, 0x3E8
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lui $v1, %hi(D_801BB124)
    lh $v1, %lo(D_801BB124)($v1)
    sh $v0, 0x1A($sp)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $a1, %hi(slow_clock_matrix)
    addiu $a1, $a1, %lo(slow_clock_matrix)
    addiu $a0, $sp, 0x18
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    jal BuildDirectionMatrix
     sh $v0, 0x1C($sp)
    jal GetTargetsSoundPan
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x41
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
