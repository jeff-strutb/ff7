# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B7F28 MeteorStrikePoolTask
# WHAT IT DOES: Draws the pool of light on the ground where the target lands.
# HOW: A model, larger in each frame. The growth loses a sixth in each frame. It gets darker from the frame in stepD to the one in
#      valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer moves
#        on.
.section .text.MeteorStrikePoolTask, "ax", @progbits
.globl MeteorStrikePoolTask
MeteorStrikePoolTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteor_strike_pool_model)
    addiu $v0, $v0, %lo(meteor_strike_pool_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a2, 0x2($s1)
    lh $a1, 0x1A($s1)
    nop
    slt $v0, $a2, $a1
    bne $v0, $zero, .L801B807C
     lui $a0, 0x1F80
    lh $v0, 0x18($s1)
    ori $v1, $zero, 0x80
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B8044
     nop
    break 7
.L801B8044:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B805C
     lui $at, 0x8000
    bne $v1, $at, .L801B805C
     nop
    break 6
.L801B805C:
    mflo $v0
    subu $a0, $a2, $a1
    mult $v0, $a0
    mflo $v0
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $a0, 0x1F80
.L801B807C:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B80B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B80B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B8110
     lui $v1, 0x2AAA
    lhu $a2, 0xE($s1)
    ori $v1, $v1, 0xAAAB
    sll $a1, $a2, 16
    sra $v0, $a1, 16
    mult $v0, $v1
    lhu $a0, 0xE($s1)
    sra $a1, $a1, 31
    lhu $v1, 0x2($s1)
    lhu $v0, 0xC($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    subu $a2, $a2, $v0
    sh $a2, 0xE($s1)
.L801B8110:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B8128 MeteorStrikeWaveTask
# WHAT IT DOES: Draws a wave of light that rises round the target where it lands.
# HOW: A model, larger in each frame and a quarter higher than wide. It turns round. The growth and the turning lose a sixth in each
#      frame. It gets darker from the frame in stepD to the one in valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx with its growth in step.vy, the turn in step.vz with its speed in
#        step.pad, the palette in stepC. Exit: the packet pointer moves on.
.section .text.MeteorStrikeWaveTask, "ax", @progbits
.globl MeteorStrikeWaveTask
MeteorStrikeWaveTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v1, 0xC($s1)
    addu $a0, $s0, $zero
    sw $v1, 0x40($sp)
    sw $v1, 0x3C($sp)
    sw $v1, 0x38($sp)
    lhu $v0, 0xC($s1)
    addiu $a1, $sp, 0x38
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    addu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteor_strike_wave_model)
    addiu $v0, $v0, %lo(meteor_strike_wave_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lhu $v0, 0x16($s1)
    nop
    lui $at, %hi(D_1F80000E)
    sh $v0, %lo(D_1F80000E)($at)
    lh $a2, 0x2($s1)
    lh $a1, 0x1A($s1)
    nop
    slt $v0, $a2, $a1
    bne $v0, $zero, .L801B82A0
     lui $a0, 0x1F80
    lh $v0, 0x18($s1)
    ori $v1, $zero, 0x80
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B8268
     nop
    break 7
.L801B8268:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B8280
     lui $at, 0x8000
    bne $v1, $at, .L801B8280
     nop
    break 6
.L801B8280:
    mflo $v0
    subu $a0, $a2, $a1
    mult $v0, $a0
    mflo $v0
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $a0, 0x1F80
.L801B82A0:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B82DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B82DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B8368
     lui $v1, 0x2AAA
    lhu $t3, 0xE($s1)
    ori $v1, $v1, 0xAAAB
    sll $t1, $t3, 16
    sra $v0, $t1, 16
    mult $v0, $v1
    lhu $a3, 0x2($s1)
    lhu $t2, 0x12($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addiu $a3, $a3, 0x1
    sll $a2, $t2, 16
    mfhi $t0
    sra $v0, $a2, 16
    sra $t1, $t1, 31
    mult $v0, $v1
    sra $a2, $a2, 31
    sh $a3, 0x2($s1)
    subu $t0, $t0, $t1
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    subu $t3, $t3, $t0
    sh $t3, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
    mfhi $v0
    subu $v0, $v0, $a2
    subu $t2, $t2, $v0
    sh $t2, 0x12($s1)
.L801B8368:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B8380 DrawMeteorStrikeFlameTask
# WHAT IT DOES: Draws the flame in front of the target while it falls.
# HOW: The flame points along the way to the target's own place and stands two thirds of its size ahead. Its palette changes in each frame.
# Entry: nothing; the running task has the target in valueC, the size in step.vx and the last frame in valueD. Exit: the packet pointer moves
#        on.
.section .text.DrawMeteorStrikeFlameTask, "ax", @progbits
.globl DrawMeteorStrikeFlameTask
DrawMeteorStrikeFlameTask:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x14($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    lwl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lwr $a0, 0x0($at)
    swl $v1, 0x8B($sp)
    swr $v1, 0x88($sp)
    swl $a0, 0x8F($sp)
    swr $a0, 0x8C($sp)
    lh $a0, 0x14($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(target_own_place)
    lh $v1, %lo(target_own_place)($v1)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v1, $v1, $v0
    sw $v1, 0x68($sp)
    lh $a0, 0x14($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801F5336)
    lh $v1, %lo(D_801F5336)($v1)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $s0, $sp, 0x68
    subu $v1, $v1, $v0
    sw $v1, 0x6C($sp)
    lh $a1, 0x14($s3)
    addu $a0, $s0, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801F5338)
    lh $v1, %lo(D_801F5338)($v1)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $a1, $s0, $zero
    subu $v1, $v1, $v0
    jal func_8003A08C
     sw $v1, 0x70($sp)
    lui $a0, %hi(meteor_strike_up)
    addiu $a0, $a0, %lo(meteor_strike_up)
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x78
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    addiu $s2, $sp, 0x38
    addu $a1, $s2, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lui $a0, 0x5555
    lhu $v1, 0xC($s3)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    addiu $a0, $sp, 0x10
    sra $v1, $v1, 31
    mfhi $s0
    subu $s0, $s0, $v1
    sll $s0, $s0, 16
    jal RotMatrix
     sra $s0, $s0, 15
    lw $v0, 0x68($sp)
    nop
    mult $s0, $v0
    mflo $v1
    lw $v0, 0x6C($sp)
    nop
    mult $s0, $v0
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    mflo $a2
    lw $v0, 0x70($sp)
    sra $v1, $v1, 12
    mult $s0, $v0
    lh $v0, 0x88($sp)
    sra $a2, $a2, 12
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lh $v0, 0x8A($sp)
    lui $v1, %hi(D_801F534A)
    lh $v1, %lo(D_801F534A)($v1)
    addu $v0, $v0, $a2
    subu $v0, $v0, $v1
    lui $a2, %hi(D_801F5352)
    lh $a2, %lo(D_801F5352)($a2)
    lh $v1, 0x8C($sp)
    addu $v0, $v0, $a2
    sw $v0, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal MulMatrix2
     sw $v1, 0x34($sp)
    lui $v0, 0x9C09
    lh $v1, 0xC($s3)
    ori $v0, $v0, 0xC09D
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x58
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(meteor_strike_flame_model)
    addiu $v0, $v0, %lo(meteor_strike_flame_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lhu $v0, 0x2($s3)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    andi $v0, $v0, 0x1
    sll $v0, $v0, 6
    lui $at, %hi(D_1F80000E)
    sh $v0, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lh $a0, 0x18($s3)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B86E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B86E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B870C
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B870C:
    lw $ra, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_tifa 801B872C MoveMeteorStrikeTask
# WHAT IT DOES: Moves the target and Tifa through Meteor Strike.
# HOW: Frame 0 keeps the target's place, finds the actors that stand at it and takes the highest and the lowest point of all of them.
#      Tifa goes up in frames 31 to 35 and comes down in 48 to 56. From frame 8 the target hangs at her hand, from 19 on it also turns
#      with her. At 44 the way down is cut into five steps; it falls head first until 49, then lies on the ground and still turns a
#      little. At frame 60 everything goes back.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.MoveMeteorStrikeTask, "ax", @progbits
.globl MoveMeteorStrikeTask
MoveMeteorStrikeTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x60
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    bne $v0, $zero, .L801B9690
     sw $s0, 0x48($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B8A94
     addiu $a1, $sp, 0x10
    lui $a1, %hi(D_801F534A)
    addiu $a1, $a1, %lo(D_801F534A)
    lh $a0, 0x14($s2)
    lui $a2, %hi(D_801F5352)
    addiu $a2, $a2, %lo(D_801F5352)
    jal MeasureActorHeight
     addu $s0, $zero, $zero
    lui $a1, %hi(D_80151A4C)
    addiu $a1, $a1, %lo(D_80151A4C)
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $a3, %hi(tifa_place)
    addiu $a3, $a3, %lo(tifa_place)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    ori $v0, $zero, 0x348
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x1D2
    lh $a0, 0x14($s2)
    lui $a2, %hi(target_own_place)
    addiu $a2, $a2, %lo(target_own_place)
    sh $v0, 0x12($s2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lh $a0, 0x14($s2)
    addiu $a1, $a1, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $a3, %hi(target_own_turn)
    addiu $a3, $a3, %lo(target_own_turn)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    lh $a0, 0x14($s2)
    lui $a1, %hi(follower_actors)
    addiu $a1, $a1, %lo(follower_actors)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x14($s2)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(target_own_display_flags)
    sb $v0, %lo(target_own_display_flags)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $a0, $zero, $zero
    ori $v1, $v1, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(follower_count)
    sw $zero, %lo(follower_count)($at)
.L801B8930:
    lh $v0, 0x14($s2)
    nop
    beq $s0, $v0, .L801B89F0
     nop
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x0($a2)
    nop
    bne $v1, $v0, .L801B89F0
     nop
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x4($a2)
    nop
    bne $v1, $v0, .L801B89F0
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v1, %hi(follower_count)
    lw $v1, %lo(follower_count)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $a1
    addiu $v1, $v1, 0x1
    sw $s0, 0x0($v0)
    lui $at, %hi(follower_count)
    sw $v1, %lo(follower_count)($at)
.L801B89F0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B8930
     addiu $a0, $a0, 0xB9C
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801B9680
     addu $s0, $zero, $zero
    lui $s4, %hi(D_801F534A)
    addiu $s4, $s4, %lo(D_801F534A)
    lui $s3, %hi(D_801F5352)
    addiu $s3, $s3, %lo(D_801F5352)
    lui $s1, %hi(follower_actors)
    addiu $s1, $s1, %lo(follower_actors)
.L801B8A2C:
    addiu $a1, $sp, 0x10
    lw $a0, 0x0($s1)
    jal MeasureActorHeight
     addiu $a2, $sp, 0x14
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s4)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B8A58
     nop
    sh $a0, 0x0($s4)
.L801B8A58:
    lh $v1, 0x14($sp)
    lh $v0, 0x0($s3)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B8A74
     addu $a0, $v1, $zero
    sh $a0, 0x0($s3)
.L801B8A74:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B8A2C
     addiu $s1, $s1, 0x4
    j .L801B9680
     nop
.L801B8A94:
    lui $a2, %hi(tifa_fist)
    addiu $a2, $a2, %lo(tifa_fist)
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    addiu $v0, $zero, -0x64
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_801520D8)
    addiu $v0, $v0, %lo(D_801520D8)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x1F
    bne $v0, $zero, .L801B8BD8
     slti $v0, $v1, 0x24
    beq $v0, $zero, .L801B8B74
     slti $v0, $v1, 0x30
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0x10($s2)
    nop
    subu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $v0, %hi(D_801F5362)
    lhu $v0, %lo(D_801F5362)($v0)
    lhu $v1, 0x10($s2)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F5362)
    sh $v0, %lo(D_801F5362)($at)
    j .L801B8BD8
     nop
.L801B8B74:
    bne $v0, $zero, .L801B8BD8
     slti $v0, $v1, 0x39
    beq $v0, $zero, .L801B8BD8
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0x12($s2)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L801B8BD8:
    lui $a3, %hi(D_801F5336)
    addiu $a3, $a3, %lo(D_801F5336)
    lui $t0, %hi(D_801F5352)
    addiu $t0, $t0, %lo(D_801F5352)
    lhu $v0, 0x0($a3)
    lhu $v1, 0x0($t0)
    lh $a0, 0x2($s2)
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    slti $v0, $a0, 0x8
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
    bne $v0, $zero, .L801B926C
     slti $v0, $a0, 0x13
    beq $v0, $zero, .L801B8CF0
     slti $v0, $a0, 0x2D
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a2, %hi(tifa_fist)
    addiu $a2, $a2, %lo(tifa_fist)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $a0, 0x14($s2)
    lhu $a1, 0x0($t0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x0($a3)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    subu $a0, $zero, $a0
    addu $a0, $a0, $a1
    subu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L801B926C
     nop
.L801B8CF0:
    beq $v0, $zero, .L801B8FD4
     slti $v0, $a0, 0x32
    lh $a0, 0x14($s2)
    lui $t1, %hi(D_80151A4C)
    addiu $t1, $t1, %lo(D_80151A4C)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lui $a2, %hi(tifa_fist)
    addiu $a2, $a2, %lo(tifa_fist)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $a0, 0x14($s2)
    lhu $a1, 0x0($t0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x0($a3)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    subu $a0, $zero, $a0
    addu $a0, $a0, $a1
    subu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    subu $v0, $v0, $a0
    sll $v1, $v1, 6
    lui $at, %hi(weapon_turns_z)
    addiu $at, $at, %lo(weapon_turns_z)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B8E58
     ori $v0, $zero, 0x2C
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0x10($s2)
    nop
    subu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2C
.L801B8E58:
    bne $v1, $v0, .L801B926C
     lui $a1, 0x6666
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7($s2)
    swr $v1, 0x4($s2)
    swl $a0, 0xB($s2)
    swr $a0, 0x8($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x0($t0)
    lh $a0, 0x14($s2)
    subu $v0, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x6($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(target_own_place)
    lh $v1, %lo(target_own_place)($v1)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    ori $a1, $a1, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(target_step)
    sh $v0, %lo(target_step)($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F536A)
    sh $v0, %lo(D_801F536A)($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801F5338)
    lh $v1, %lo(D_801F5338)($v1)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F536C)
    sh $v0, %lo(D_801F536C)($at)
    j .L801B926C
     nop
.L801B8FD4:
    beq $v0, $zero, .L801B9124
     nop
    lhu $v0, 0x4($s2)
    lui $v1, %hi(target_step)
    lhu $v1, %lo(target_step)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lui $v1, %hi(D_801F536A)
    lhu $v1, %lo(D_801F536A)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lui $v1, %hi(D_801F536C)
    lhu $v1, %lo(D_801F536C)($v1)
    lh $a0, 0x14($s2)
    addu $v0, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x8($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $a0, 0x14($s2)
    lhu $a1, 0x0($t0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(D_801F534A)
    lhu $a0, %lo(D_801F534A)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addu $a0, $a0, $a1
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L801B926C
     nop
.L801B9124:
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a2, %hi(target_own_place)
    addiu $a2, $a2, %lo(target_own_place)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_801F534A)
    lhu $v1, %lo(D_801F534A)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x2($s2)
    ori $v0, $zero, 0x3C
    subu $v0, $v0, $a0
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    sll $v0, $v0, 7
    addu $a0, $a0, $v0
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
.L801B926C:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801B9380
     addu $s0, $zero, $zero
    lui $t1, %hi(D_80151A4C)
    addiu $t1, $t1, %lo(D_80151A4C)
    addiu $t2, $t1, -0x8
    lui $t0, %hi(follower_actors)
    addiu $t0, $t0, %lo(follower_actors)
.L801B9294:
    addiu $s0, $s0, 0x1
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t1
    addu $v0, $v0, $t1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t2
    addu $v0, $v0, $t2
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B9294
     addiu $t0, $t0, 0x4
.L801B9380:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B9680
     nop
    lui $a3, %hi(D_80151A4C)
    addiu $a3, $a3, %lo(D_80151A4C)
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    lui $t2, %hi(target_own_place)
    addiu $t2, $t2, %lo(target_own_place)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_801F3D6A)
    lhu $v1, %lo(D_801F3D6A)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    addiu $t1, $a3, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lwl $v1, 0x3($t2)
    lwr $v1, 0x0($t2)
    lwl $a0, 0x7($t2)
    lwr $a0, 0x4($t2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $a0, 0x14($s2)
    lui $t0, %hi(target_own_turn)
    addiu $t0, $t0, %lo(target_own_turn)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lwl $v1, 0x3($t0)
    lwr $v1, 0x0($t0)
    lwl $a0, 0x7($t0)
    lwr $a0, 0x4($t0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B94D8
     nop
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801B94D8:
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B953C
     addu $s0, $zero, $zero
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801B953C:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801B967C
     addiu $v0, $zero, -0x1
    addu $t5, $a3, $zero
    addu $t4, $t2, $zero
    addu $t3, $t1, $zero
    addu $t2, $t0, $zero
    lui $t1, %hi(follower_actors)
    addiu $t1, $t1, %lo(follower_actors)
.L801B9568:
    lw $t0, 0x0($t1)
    nop
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $a3, $v0, 2
    addu $v0, $a3, $t5
    lwl $v1, 0x3($t4)
    lwr $v1, 0x0($t4)
    lwl $a0, 0x7($t4)
    lwr $a0, 0x4($t4)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addu $v0, $a3, $t3
    lwl $v1, 0x3($t2)
    lwr $v1, 0x0($t2)
    lwl $a0, 0x7($t2)
    lwr $a0, 0x4($t2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B961C
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801B961C:
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B9664
     addiu $t1, $t1, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801B9664:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B9568
     addiu $v0, $zero, -0x1
.L801B967C:
    sh $v0, 0x0($s2)
.L801B9680:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B9690:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_tifa 801B96B4 DirectMeteorStrikeTask
# WHAT IT DOES: The timetable of Meteor Strike.
# HOW: The routine that moves both starts at frame 0; sounds follow at 9 and 31. At 45 the flame starts, its size by the target's radius. The
#      target lands at 50: two waves that turn opposite ways and the pool start with a sound. In every other frame up to 59 a ring starts
#      over the ground, each higher and as a rule narrower. The camera shakes from 49 to 56, the target is hit at 55, and the task ends
#      at frame 60.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectMeteorStrikeTask, "ax", @progbits
.globl DirectMeteorStrikeTask
DirectMeteorStrikeTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B9CEC
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B972C
     nop
    lui $a0, %hi(MoveMeteorStrikeTask)
    addiu $a0, $a0, %lo(MoveMeteorStrikeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x14($s3)
    addu $s2, $v0, $s0
    sh $v1, 0x14($s2)
.L801B972C:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L801B975C
     ori $v0, $zero, 0x1F
    lui $a0, %hi(tifa_fist)
    addiu $a0, $a0, %lo(tifa_fist)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    j .L801B9780
     ori $a2, $zero, 0x15
.L801B975C:
    bne $v1, $v0, .L801B9788
     nop
    lui $a0, %hi(tifa_fist)
    addiu $a0, $a0, %lo(tifa_fist)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x21
.L801B9780:
    jal PlayEffectSound
     nop
.L801B9788:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B9820
     ori $v0, $zero, 0x32
    lui $a0, %hi(DrawMeteorStrikeFlameTask)
    addiu $a0, $a0, %lo(DrawMeteorStrikeFlameTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a1, 0x14($s3)
    lui $a2, %hi(effect_tasks)
    addiu $a2, $a2, %lo(effect_tasks)
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    addu $s2, $v0, $a2
    addiu $s0, $v1, 0x2A8
    slti $v0, $s0, 0x76D
    bne $v0, $zero, .L801B9800
     addu $v0, $s0, $zero
    ori $s0, $zero, 0x76C
    addu $v0, $s0, $zero
.L801B9800:
    sh $v0, 0xC($s3)
    sh $v0, 0xC($s2)
    lhu $v1, 0x14($s3)
    ori $v0, $zero, 0x5
    sh $v0, 0x18($s2)
    sh $v1, 0x14($s2)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x32
.L801B9820:
    bne $v1, $v0, .L801B9A78
     nop
    lui $s1, %hi(MeteorStrikeWaveTask)
    addiu $s1, $s1, %lo(MeteorStrikeWaveTask)
    jal StartEffectTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s6, %hi(effect_tasks)
    addiu $s6, $s6, %lo(effect_tasks)
    addu $s2, $v0, $s6
    lui $s5, %hi(target_own_place)
    addiu $s5, $s5, %lo(target_own_place)
    lwl $v0, 0x3($s5)
    lwr $v0, 0x0($s5)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lui $v0, 0xC22E
    sh $zero, 0x6($s2)
    lh $v1, 0xC($s3)
    ori $v0, $v0, 0x4507
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    jal func_80042DA8
     sh $v0, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B98B8
     lui $s0, 0xB60B
    addiu $v0, $v1, 0xFFF
.L801B98B8:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    ori $s0, $s0, 0x60B7
    mult $v0, $s0
    addu $a0, $s1, $zero
    ori $s4, $zero, 0x12
    ori $s1, $zero, 0xC
    sra $a1, $v0, 31
    sh $zero, 0x16($s2)
    sh $s4, 0x18($s2)
    sh $s1, 0x1A($s2)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x106
    jal StartEffectTask
     sh $v0, 0x12($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s6
    lwl $v0, 0x3($s5)
    lwr $v0, 0x0($s5)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lui $v0, 0x9EE0
    sh $zero, 0x6($s2)
    lh $v1, 0xC($s3)
    ori $v0, $v0, 0x9EF
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    jal func_80042DA8
     sh $v0, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B9998
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B9998:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    mult $v0, $s0
    lui $a0, %hi(MeteorStrikePoolTask)
    addiu $a0, $a0, %lo(MeteorStrikePoolTask)
    ori $v1, $zero, 0x40
    sra $a1, $v0, 31
    sh $v1, 0x16($s2)
    sh $s4, 0x18($s2)
    sh $s1, 0x1A($s2)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x106
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x12($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s6
    lwl $v0, 0x3($s5)
    lwr $v0, 0x0($s5)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lui $v0, 0x4D54
    sh $zero, 0x6($s2)
    lh $v1, 0xC($s3)
    ori $v0, $v0, 0x2005
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $s5, $zero
    sh $s4, 0x18($s2)
    sh $s1, 0x1A($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    jal GetSoundPan
     sh $v0, 0xC($s2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
.L801B9A78:
    lhu $v1, 0x2($s3)
    nop
    addiu $v0, $v1, -0x32
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B9C34
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B9C34
     nop
    lui $a0, %hi(GroundWaveSlowingTask)
    addiu $a0, $a0, %lo(GroundWaveSlowingTask)
    jal StartEffectTask
     lui $s1, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(target_own_place)
    lhu $a0, %lo(target_own_place)($a0)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lui $v0, %hi(D_801F5338)
    lhu $v0, %lo(D_801F5338)($v0)
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    lh $a1, 0x2($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xBE
    mult $a1, $v0
    mflo $v0
    lh $v1, 0xC($s3)
    addiu $s0, $v0, 0x122
    mult $v1, $s0
    mflo $v1
    ori $s1, $s1, 0x851F
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    subu $v0, $v0, $v1
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x6($s2)
    jal func_80042DA8
     addu $s0, $v0, $zero
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $s0, $v1
    mfhi $a1
    mult $v0, $s1
    lh $a2, 0x2($s3)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x32
    sra $a1, $a1, 5
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    mult $a2, $v0
    sra $v0, $s0, 31
    subu $a1, $a1, $v0
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    lh $v0, 0xC($s3)
    nop
    sll $v0, $v0, 12
    mflo $v1
    addiu $v1, $v1, 0xDC
    addu $s0, $s0, $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B9BE4
     nop
    break 7
.L801B9BE4:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B9BFC
     lui $at, 0x8000
    bne $v0, $at, .L801B9BFC
     nop
    break 6
.L801B9BFC:
    mflo $v1
    nop
    bgez $v1, .L801B9C14
     srl $v0, $v1, 2
    addiu $v1, $v1, 0x3
    srl $v0, $v1, 2
.L801B9C14:
    sh $v0, 0xE($s2)
    sh $v0, 0xC($s2)
    ori $v0, $zero, 0x5
    sh $v0, 0x12($s2)
    ori $v0, $zero, 0xA
    sh $v0, 0x18($s2)
    ori $v0, $zero, 0x4
    sh $v0, 0x1A($s2)
.L801B9C34:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1C
    beq $v1, $v0, .L801B9C4C
     ori $v0, $zero, 0x3A
    bne $v1, $v0, .L801B9C6C
     nop
.L801B9C4C:
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
    jal StartTifaFootDust
     ori $a0, $zero, 0x1
    jal StartTifaFootDust
     addu $a0, $zero, $zero
.L801B9C6C:
    lhu $v1, 0x2($s3)
    nop
    addiu $v0, $v1, -0x31
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B9CA0
     andi $v1, $v1, 0x1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
.L801B9CA0:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B9CBC
     nop
    lh $a0, 0x14($s3)
    jal ShowTargetHit
     nop
.L801B9CBC:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B9CDC
     addiu $v0, $zero, -0x1
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($s3)
.L801B9CDC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B9CEC:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
