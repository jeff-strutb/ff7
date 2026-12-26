# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_riva 801B142C PrepareLeviathanBallShards
# WHAT IT DOES: Makes the pieces of the ball of water ready to fly apart.
# HOW: Each face of the ball's model is a piece. Its step is half the way from the model's middle to the middle of the face, and all pieces start
#      where they are. The model holds the size of its points in bytes, the points, the number of triangles, the triangles, the number of quads and
#      the quads; a face names its points by their places in bytes.
# Entry: nothing. Exit: the steps and the ways gone of all pieces, and how many there are.
.section .text.PrepareLeviathanBallShards, "ax", @progbits
.globl PrepareLeviathanBallShards
PrepareLeviathanBallShards:
    lui $v0, %hi(leviathan_ball_point_bytes)
    lw $v0, %lo(leviathan_ball_point_bytes)($v0)
    lui $t6, %hi(leviathan_ball_points)
    addiu $t6, $t6, %lo(leviathan_ball_points)
    bgez $v0, .L801B1448
     addiu $sp, $sp, -0x10
    addiu $v0, $v0, 0x7
.L801B1448:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    addu $t2, $v0, $t6
    lh $t7, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t4, $zero, $zero
    blez $t7, .L801B15AC
     addu $t5, $zero, $zero
    lui $t3, 0x2AAA
    ori $t3, $t3, 0xAAAB
    addu $t0, $zero, $zero
    addiu $t1, $t2, 0x4
.L801B1478:
    lh $v0, 0x0($t2)
    nop
    bgez $v0, .L801B148C
     nop
    addiu $v0, $v0, 0x7
.L801B148C:
    lh $a2, -0x2($t1)
    nop
    bgez $a2, .L801B14A0
     sra $a3, $v0, 3
    addiu $a2, $a2, 0x7
.L801B14A0:
    lh $v0, 0x0($t1)
    nop
    bgez $v0, .L801B14B4
     sra $a2, $a2, 3
    addiu $v0, $v0, 0x7
.L801B14B4:
    sra $a1, $v0, 3
    sll $a3, $a3, 3
    addu $a3, $a3, $t6
    sll $a2, $a2, 3
    addu $a2, $a2, $t6
    sll $a1, $a1, 3
    addu $a1, $a1, $t6
    lh $v1, 0x0($a3)
    lh $v0, 0x0($a2)
    lh $a0, 0x0($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(leviathan_shard_steps)
    addiu $at, $at, %lo(leviathan_shard_steps)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lh $v1, 0x2($a3)
    lh $v0, 0x2($a2)
    lh $a0, 0x2($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F403E)
    addiu $at, $at, %lo(D_801F403E)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lh $v1, 0x4($a3)
    lh $v0, 0x4($a2)
    lh $a0, 0x4($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t3
    addiu $t1, $t1, 0x10
    addiu $t2, $t2, 0x10
    addiu $t5, $t5, 0x1
    addiu $t4, $t4, 0x1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F4040)
    addiu $at, $at, %lo(D_801F4040)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lui $v0, %hi(leviathan_shard_ways)
    addiu $v0, $v0, %lo(leviathan_shard_ways)
    addu $v0, $t0, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(leviathan_shard_ways)
    addiu $at, $at, %lo(leviathan_shard_ways)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    slt $v0, $t4, $t7
    bne $v0, $zero, .L801B1478
     addiu $t0, $t0, 0x8
.L801B15AC:
    lh $t7, 0x0($t2)
    addiu $t2, $t2, 0x4
    blez $t7, .L801B1730
     addu $t4, $zero, $zero
    addiu $t3, $t2, 0x6
.L801B15C0:
    lh $v0, 0x0($t2)
    nop
    bgez $v0, .L801B15D4
     nop
    addiu $v0, $v0, 0x7
.L801B15D4:
    lh $a2, -0x4($t3)
    nop
    bgez $a2, .L801B15E8
     sra $a3, $v0, 3
    addiu $a2, $a2, 0x7
.L801B15E8:
    lh $v0, -0x2($t3)
    nop
    bgez $v0, .L801B15FC
     sra $a2, $a2, 3
    addiu $v0, $v0, 0x7
.L801B15FC:
    lh $v1, 0x0($t3)
    nop
    bgez $v1, .L801B1610
     sra $a1, $v0, 3
    addiu $v1, $v1, 0x7
.L801B1610:
    addiu $t3, $t3, 0x14
    addiu $t2, $t2, 0x14
    sll $v0, $a3, 3
    addu $t1, $v0, $t6
    sll $v0, $a2, 3
    addu $t0, $v0, $t6
    sra $v1, $v1, 3
    sll $v1, $v1, 3
    addu $a2, $v1, $t6
    lh $a0, 0x0($t1)
    lh $v0, 0x0($t0)
    lh $v1, 0x0($a2)
    addu $a0, $a0, $v0
    sll $v0, $a1, 3
    addu $a3, $v0, $t6
    lh $v0, 0x0($a3)
    nop
    addu $a0, $a0, $v0
    addu $v0, $a0, $v1
    bgez $v0, .L801B1668
     sll $a1, $t5, 3
    addiu $v0, $v0, 0x7
.L801B1668:
    sra $v0, $v0, 3
    lui $at, %hi(leviathan_shard_steps)
    addiu $at, $at, %lo(leviathan_shard_steps)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lh $v1, 0x2($t1)
    lh $v0, 0x2($t0)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x2($a3)
    lh $a0, 0x2($a2)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B16A8
     nop
    addiu $v0, $v0, 0x7
.L801B16A8:
    sra $v0, $v0, 3
    lui $at, %hi(D_801F403E)
    addiu $at, $at, %lo(D_801F403E)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lh $v1, 0x4($t1)
    lh $v0, 0x4($t0)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x4($a3)
    lh $a0, 0x4($a2)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B16E8
     addiu $t5, $t5, 0x1
    addiu $v0, $v0, 0x7
.L801B16E8:
    addiu $t4, $t4, 0x1
    sra $v0, $v0, 3
    lui $at, %hi(D_801F4040)
    addiu $at, $at, %lo(D_801F4040)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $v0, %hi(leviathan_shard_ways)
    addiu $v0, $v0, %lo(leviathan_shard_ways)
    addu $v0, $a1, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    slt $v0, $t4, $t7
    lui $at, %hi(leviathan_shard_ways)
    addiu $at, $at, %lo(leviathan_shard_ways)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    bne $v0, $zero, .L801B15C0
     nop
.L801B1730:
    lui $at, %hi(leviathan_shard_count)
    sw $t5, %lo(leviathan_shard_count)($at)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine m_riva 801B1744 DrawLeviathanWaterBallTask
# WHAT IT DOES: Draws the ball of water, first whole and then in pieces.
# HOW: Two shells of one model turn against each other. For 45 frames they grow and get brighter. Then every face flies outward and the light goes
#      down again. The ball ends after 65 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawLeviathanWaterBallTask, "ax", @progbits
.globl DrawLeviathanWaterBallTask
DrawLeviathanWaterBallTask:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B1914
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bgez $v0, .L801B17CC
     slti $v0, $v0, 0x100
    j .L801B17D8
     addu $v1, $zero, $zero
.L801B17CC:
    bne $v0, $zero, .L801B17D8
     nop
    ori $v1, $zero, 0xFF
.L801B17D8:
    lui $a0, %hi(leviathan_ball_turn)
    addiu $a0, $a0, %lo(leviathan_ball_turn)
    addiu $a1, $sp, 0x10
    lui $s0, %hi(D_801F3552)
    addiu $s0, $s0, %lo(D_801F3552)
    jal RotMatrixYXZ
     sh $v1, 0x0($s0)
    addiu $a0, $sp, 0x10
    addiu $s2, $sp, 0x30
    lh $v1, 0x2($s3)
    addu $a1, $s2, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, 0x600
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s1, %hi(leviathan_view_matrix)
    addiu $s1, $s1, %lo(leviathan_view_matrix)
    lh $v0, 0x4($s3)
    addu $a0, $s1, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s3)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s3)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $s0, -0xA
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(leviathan_ball_other_turn)
    addiu $a0, $a0, %lo(leviathan_ball_other_turn)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s3)
    addu $a1, $s2, $zero
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1B08
     nop
.L801B1914:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B19CC
     lui $v1, 0x6BCA
    lui $v0, %hi(leviathan_shard_count)
    lw $v0, %lo(leviathan_shard_count)($v0)
    nop
    blez $v0, .L801B19CC
     sll $v0, $v0, 3
    lui $a0, %hi(D_801F36E0)
    addiu $a0, $a0, %lo(D_801F36E0)
    addiu $a3, $a0, -0x2
    addiu $a2, $a0, -0x4
    addu $a1, $zero, $zero
    addu $t0, $v0, $a0
.L801B1954:
    lhu $v0, 0x0($a2)
    lui $at, %hi(leviathan_shard_steps)
    addiu $at, $at, %lo(leviathan_shard_steps)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a3)
    lui $at, %hi(D_801F403E)
    addiu $at, $at, %lo(D_801F403E)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $a2, $a2, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x8
    lhu $v0, 0x0($a0)
    lui $at, %hi(D_801F4040)
    addiu $at, $at, %lo(D_801F4040)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    addiu $a0, $a0, 0x8
    slt $v0, $a0, $t0
    bne $v0, $zero, .L801B1954
     addiu $a1, $a1, 0x8
    lui $v1, 0x6BCA
.L801B19CC:
    lh $v0, 0x2($s3)
    ori $v1, $v1, 0x1AF3
    addiu $v0, $v0, -0x2D
    sll $a2, $v0, 8
    subu $a2, $a2, $v0
    mult $a2, $v1
    lui $a0, %hi(leviathan_ball_turn)
    addiu $a0, $a0, %lo(leviathan_ball_turn)
    addiu $a1, $sp, 0x10
    lui $s0, %hi(D_801F3562)
    addiu $s0, $s0, %lo(D_801F3562)
    sra $a2, $a2, 31
    ori $v0, $zero, 0xFF
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $a2
    subu $v0, $v0, $v1
    jal RotMatrixYXZ
     sh $v0, 0x0($s0)
    addiu $a0, $sp, 0x10
    addiu $s2, $sp, 0x30
    addu $a1, $s2, $zero
    ori $v0, $zero, 0x1800
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s1, %hi(leviathan_view_matrix)
    addiu $s1, $s1, %lo(leviathan_view_matrix)
    lh $v0, 0x4($s3)
    addu $a0, $s1, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s3)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s3)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $s0, -0xA
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawScatteredModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(leviathan_ball_other_turn)
    addiu $a0, $a0, %lo(leviathan_ball_other_turn)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x10
    addu $a1, $s2, $zero
    ori $v0, $zero, 0x2000
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawScatteredModel
     addiu $a1, $a1, 0x70
.L801B1B08:
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1BF0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x41
    beq $v0, $zero, .L801B1BC0
     nop
    lui $a0, %hi(leviathan_ball_turn)
    addiu $a0, $a0, %lo(leviathan_ball_turn)
    lhu $v0, 0x0($a0)
    lui $v1, %hi(D_801F353A)
    lhu $v1, %lo(D_801F353A)($v1)
    addiu $v0, $v0, 0x10
    addiu $v1, $v1, 0x20
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_801F353C)
    lhu $v0, %lo(D_801F353C)($v0)
    lui $a0, %hi(leviathan_ball_other_turn)
    addiu $a0, $a0, %lo(leviathan_ball_other_turn)
    lui $at, %hi(D_801F353A)
    sh $v1, %lo(D_801F353A)($at)
    lhu $v1, 0x0($a0)
    addiu $v0, $v0, 0x40
    addiu $v1, $v1, -0x10
    lui $at, %hi(D_801F353C)
    sh $v0, %lo(D_801F353C)($at)
    sh $v1, 0x0($a0)
    lui $v0, %hi(D_801F3542)
    lhu $v0, %lo(D_801F3542)($v0)
    lui $v1, %hi(D_801F3544)
    lhu $v1, %lo(D_801F3544)($v1)
    addiu $v0, $v0, -0x20
    addiu $v1, $v1, -0x40
    lui $at, %hi(D_801F3542)
    sh $v0, %lo(D_801F3542)($at)
    lui $at, %hi(D_801F3544)
    sh $v1, %lo(D_801F3544)($at)
.L801B1BC0:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B1BD8
     nop
    jal PrepareLeviathanBallShards
     nop
.L801B1BD8:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B1BF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1BF0:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_riva 801B1C10 DrawLeviathanGatheringDropTask
# WHAT IT DOES: Draws one drop on its way into the ball and moves it on.
# HOW: The drop does not fly straight: it is moved aside by half a sine, across its way and the summon's depth. It gets brighter over 7 frames and
#      its width and height change by turns. It ends after 15 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawLeviathanGatheringDropTask, "ax", @progbits
.globl DrawLeviathanGatheringDropTask
DrawLeviathanGatheringDropTask:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1CA0
     addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B1C70
     addiu $v0, $zero, -0x1
    j .L801B1F74
     sh $v0, 0x0($s0)
.L801B1C70:
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B1CA0:
    addiu $a0, $sp, 0x18
    lh $v0, 0xC($s0)
    addiu $a1, $sp, 0x28
    sw $v0, 0x18($sp)
    lh $v0, 0xE($s0)
    addiu $a2, $sp, 0x38
    sw $v0, 0x1C($sp)
    lh $v1, 0x10($s0)
    ori $v0, $zero, 0x1000
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v0, 0x30($sp)
    jal OuterProduct0
     sw $v1, 0x20($sp)
    lw $a2, 0x38($sp)
    lw $a1, 0x3C($sp)
    lw $a0, 0x40($sp)
    bgez $a2, .L801B1CF0
     addu $v1, $a2, $zero
    subu $v1, $zero, $v1
.L801B1CF0:
    slti $v1, $v1, 0x4001
    xori $v1, $v1, 0x1
    bgez $a1, .L801B1D04
     addu $v0, $a1, $zero
    subu $v0, $zero, $v0
.L801B1D04:
    slti $v0, $v0, 0x4001
    xori $v0, $v0, 0x1
    or $v1, $v1, $v0
    bgez $a0, .L801B1D1C
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L801B1D1C:
    slti $v0, $v0, 0x4001
    xori $v0, $v0, 0x1
    or $v1, $v1, $v0
    beq $v1, $zero, .L801B1DB4
     nop
.L801B1D30:
    srl $v0, $a2, 31
    addu $v0, $a2, $v0
    sra $v0, $v0, 1
    addu $a2, $v0, $zero
    srl $v0, $a1, 31
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    addu $a1, $v0, $zero
    srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    addu $a0, $v0, $zero
    bgez $a2, .L801B1D6C
     addu $v1, $a2, $zero
    subu $v1, $zero, $v1
.L801B1D6C:
    slti $v1, $v1, 0x4001
    xori $v1, $v1, 0x1
    bgez $a1, .L801B1D80
     addu $v0, $a1, $zero
    subu $v0, $zero, $v0
.L801B1D80:
    slti $v0, $v0, 0x4001
    xori $v0, $v0, 0x1
    or $v1, $v1, $v0
    bgez $a0, .L801B1D98
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L801B1D98:
    slti $v0, $v0, 0x4001
    xori $v0, $v0, 0x1
    or $v1, $v1, $v0
    sw $a2, 0x38($sp)
    sw $a1, 0x3C($sp)
    bne $v1, $zero, .L801B1D30
     sw $a0, 0x40($sp)
.L801B1DB4:
    addiu $a0, $sp, 0x38
    jal func_80039EC4
     addu $a1, $a0, $zero
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    lw $v1, 0x38($sp)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 14
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    lw $v1, 0x3C($sp)
    nop
    mult $v0, $v1
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 14
    addu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    lw $v1, 0x40($sp)
    nop
    mult $v0, $v1
    lui $a0, %hi(D_801F3574)
    addiu $a0, $a0, %lo(D_801F3574)
    addiu $a2, $a0, 0x1
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 14
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x7
    beq $v0, $zero, .L801B1E98
     addiu $a1, $a0, 0x2
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    j .L801B1E9C
     sll $v0, $v0, 1
.L801B1E98:
    ori $v0, $zero, 0x80
.L801B1E9C:
    sb $v0, 0x0($a1)
    sb $v0, 0x0($a2)
    sb $v0, 0x0($a0)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rsin
     andi $a0, $a0, 0xFFC
    lui $s1, %hi(leviathan_gathering_drop_matrix)
    addiu $s1, $s1, %lo(leviathan_gathering_drop_matrix)
    bgez $v0, .L801B1EE0
     nop
    addiu $v0, $v0, 0xF
.L801B1EE0:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x800
    sh $v0, 0x0($s1)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rcos
     andi $a0, $a0, 0xFFC
    bgez $v0, .L801B1F1C
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xF
.L801B1F1C:
    addu $a1, $zero, $zero
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801F3584)
    sh $v0, %lo(D_801F3584)($at)
    jal PlaceLeviathanSprite
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(leviathan_gathering_drop_request)
    addiu $a0, $a0, %lo(leviathan_gathering_drop_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B1F74:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_riva 801B1F8C DrawLeviathanBurstDrop
# WHAT IT DOES: Draws one drop of the burst ball and moves it on.
# HOW: The drop falls faster from frame to frame, and an eighth of its step to the sides is lost in each. It ends at the summon's ground. Its
#      width and height would change with its frame, but nothing counts that up.
# Entry: the drop. Exit: the packet pointer moves on.
.section .text.DrawLeviathanBurstDrop, "ax", @progbits
.globl DrawLeviathanBurstDrop
DrawLeviathanBurstDrop:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    bne $v0, $zero, .L801B1FF0
     sw $s1, 0x14($sp)
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0x6($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L801B1FF0
     sh $v0, 0x8($s0)
    addiu $v0, $zero, -0x1
    j .L801B20EC
     sh $v0, 0x0($s0)
.L801B1FF0:
    lh $v0, 0x2($s0)
    lhu $a1, 0xC($s0)
    lhu $v1, 0x10($s0)
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lhu $v0, 0xE($s0)
    andi $a0, $a0, 0xFFC
    addiu $v0, $v0, 0xC
    sh $v0, 0xE($s0)
    sll $v0, $a1, 16
    sra $v0, $v0, 19
    subu $a1, $a1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $a1, 0xC($s0)
    jal rsin
     sh $v1, 0x10($s0)
    lui $s1, %hi(leviathan_burst_drop_matrix)
    addiu $s1, $s1, %lo(leviathan_burst_drop_matrix)
    bgez $v0, .L801B2058
     nop
    addiu $v0, $v0, 0xF
.L801B2058:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x600
    sh $v0, 0x0($s1)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rcos
     andi $a0, $a0, 0xFFC
    bgez $v0, .L801B2094
     addiu $a0, $s0, 0x4
    addiu $v0, $v0, 0xF
.L801B2094:
    addu $a1, $zero, $zero
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x600
    lui $at, %hi(D_801F35B4)
    sh $v0, %lo(D_801F35B4)($at)
    jal PlaceLeviathanSprite
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(leviathan_burst_drop_request)
    addiu $a0, $a0, %lo(leviathan_burst_drop_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B20EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_riva 801B2104 DrawLeviathanBurstDropsTask
# WHAT IT DOES: Draws all drops of the burst ball.
# HOW: Goes through the 300 places. The task ends when no drop is left in the air.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawLeviathanBurstDropsTask, "ax", @progbits
.globl DrawLeviathanBurstDropsTask
DrawLeviathanBurstDropsTask:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s4, 0x20($sp)
    addiu $s4, $zero, -0x1
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B2148:
    lui $v0, %hi(leviathan_burst_drops)
    lw $v0, %lo(leviathan_burst_drops)($v0)
    nop
    addu $a0, $s0, $v0
    lh $v0, 0x0($a0)
    nop
    beq $v0, $s4, .L801B2170
     addiu $s0, $s0, 0x14
    jal DrawLeviathanBurstDrop
     addiu $s2, $s2, 0x1
.L801B2170:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x12C
    bne $v0, $zero, .L801B2148
     nop
    bne $s2, $zero, .L801B218C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B218C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
