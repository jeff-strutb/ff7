# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hyper 801B1160 PrepareHyperJumpShards
# WHAT IT DOES: Puts the 176 shards of the dome at rest and gives each a random step.
# HOW: The steps go outward in all directions with a speed of up to 199, and upward with 100 to 199.
# Entry: nothing. Exit: nothing.
.section .text.PrepareHyperJumpShards, "ax", @progbits
.globl PrepareHyperJumpShards
PrepareHyperJumpShards:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B1188:
    jal func_80042DA8
     nop
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    jal func_80042DA8
     subu $s1, $v0, $v1
    bgez $v0, .L801B11CC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B11CC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s2, $s3, 16
    sra $s2, $s2, 13
    lui $v0, %hi(hyper_jump_shard_places)
    addiu $v0, $v0, %lo(hyper_jump_shard_places)
    addu $v0, $s2, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(hyper_jump_shard_places)
    addiu $at, $at, %lo(hyper_jump_shard_places)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal rcos
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(hyper_jump_shard_steps)
    addiu $at, $at, %lo(hyper_jump_shard_steps)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801ECD24)
    addiu $at, $at, %lo(D_801ECD24)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    subu $v0, $zero, $v0
    mult $v0, $s4
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0xB0
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    bne $a1, $zero, .L801B1188
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hyper 801B12E8 MoveHyperJumpShards
# WHAT IT DOES: Moves the shards of the dome by one frame.
# HOW: Each falls faster by 20 a frame. One that is lower than its start goes back to that height and jumps up again.
# Entry: nothing. Exit: nothing.
.section .text.MoveHyperJumpShards, "ax", @progbits
.globl MoveHyperJumpShards
MoveHyperJumpShards:
    addu $a3, $zero, $zero
.L801B12EC:
    sll $v0, $a3, 16
    sra $a2, $v0, 13
    lui $at, %hi(hyper_jump_shard_places)
    addiu $at, $at, %lo(hyper_jump_shard_places)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(hyper_jump_shard_steps)
    addiu $at, $at, %lo(hyper_jump_shard_steps)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801ECD24)
    addiu $at, $at, %lo(D_801ECD24)
    addu $at, $at, $a2
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(hyper_jump_shard_places)
    addiu $at, $at, %lo(hyper_jump_shard_places)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801EC7A2)
    addiu $at, $at, %lo(D_801EC7A2)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801EC7A4)
    addiu $at, $at, %lo(D_801EC7A4)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801EC7A2)
    addiu $at, $at, %lo(D_801EC7A2)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801EC7A4)
    addiu $at, $at, %lo(D_801EC7A4)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_801EC7A2)
    addiu $at, $at, %lo(D_801EC7A2)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    addiu $v0, $v0, 0x14
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    blez $v1, .L801B1404
     addiu $v0, $a3, 0x1
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801EC7A2)
    addiu $at, $at, %lo(D_801EC7A2)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    subu $v0, $zero, $v0
    lui $at, %hi(D_801ECD22)
    addiu $at, $at, %lo(D_801ECD22)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    addiu $v0, $a3, 0x1
.L801B1404:
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xB0
    bne $v0, $zero, .L801B12EC
     nop
    jr $ra
     nop

# @routine m_hyper 801B1630 DrawHyperJumpRingTask
# WHAT IT DOES: Draws one ring that spreads from the hit.
# HOW: The ring grows from nothing and gets darker for 20 frames.
# Entry: nothing; the running task has the place, and which of two models it is in stepD. Exit: nothing.
.section .text.DrawHyperJumpRingTask, "ax", @progbits
.globl DrawHyperJumpRingTask
DrawHyperJumpRingTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(hyper_jump_ring_turn)
    addiu $a0, $a0, %lo(hyper_jump_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $t0, %hi(D_801D46C6)
    addiu $t0, $t0, %lo(D_801D46C6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sh $v0, 0x0($t0)
    lh $v0, 0x1A($s1)
    lui $a3, %hi(hyper_jump_packet_pointer)
    lw $a3, %lo(hyper_jump_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(hyper_jump_ring_models)
    addiu $at, $at, %lo(hyper_jump_ring_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $v0, %lo(hyper_jump_packet_pointer)($at)
    bne $v1, $zero, .L801B1784
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1784
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1784:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_hyper 801B179C DrawHyperJumpRayTask
# WHAT IT DOES: Draws one ray of the hit.
# HOW: The ray goes round the upright axis and leans to and fro. It gets longer for 20 frames, then it gets darker for 20.
# Entry: nothing; the running task has the place, the lean and the angle in step, the turn per frame in valueC, the length in valueD and
#        the side it leans to in stepD. Exit: nothing.
.section .text.DrawHyperJumpRayTask, "ax", @progbits
.globl DrawHyperJumpRayTask
DrawHyperJumpRayTask:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B17F0
     addiu $v1, $v1, -0x14
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    j .L801B17F4
     sll $v0, $v0, 3
.L801B17F0:
    addu $v0, $zero, $zero
.L801B17F4:
    lui $at, %hi(D_801D46DE)
    sh $v0, %lo(D_801D46DE)($at)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 9
    sll $v0, $v0, 6
    lh $v1, 0x1A($s1)
    sra $v0, $v0, 12
    mult $v0, $v1
    addiu $a0, $sp, 0x50
    lhu $v0, 0xC($s1)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x50($sp)
    lhu $v0, 0xE($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lui $v0, %hi(D_801D46E8)
    addiu $v0, $v0, %lo(D_801D46E8)
    lh $v1, 0x18($s1)
    addiu $a1, $v0, -0x4
    jal ScaleMatrix
     sw $v1, 0x0($v0)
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
    lui $a0, %hi(hyper_jump_ray_request)
    addiu $a0, $a0, %lo(hyper_jump_ray_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hyper_jump_packet_pointer)
    lw $a3, %lo(hyper_jump_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $v0, %lo(hyper_jump_packet_pointer)($at)
    bne $v1, $zero, .L801B1940
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B190C
     nop
    lhu $v0, 0x18($s1)
    nop
    addiu $v0, $v0, 0x78
    sh $v0, 0x18($s1)
.L801B190C:
    lhu $v1, 0xE($s1)
    lhu $a0, 0x14($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s1)
    ori $v1, $zero, 0x28
    bne $v0, $v1, .L801B1940
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1940:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hyper 801B1958 DrawHyperJumpBreakTask
# WHAT IT DOES: Draws the dome as it breaks into shards.
# HOW: The shards turn by 256 a frame and get darker for 20 frames.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHyperJumpBreakTask, "ax", @progbits
.globl DrawHyperJumpBreakTask
DrawHyperJumpBreakTask:
    addiu $sp, $sp, -0x90
    sw $s0, 0x80($sp)
    lui $s0, %hi(hyper_jump_shards_turn)
    addiu $s0, $s0, %lo(hyper_jump_shards_turn)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a1, %hi(hyper_jump_shards_scale)
    addiu $a1, $a1, %lo(hyper_jump_shards_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x20
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s2)
    addiu $s1, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x40
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $a0, 0x2($s2)
    addu $a1, $s0, $zero
    jal RotMatrixX
     sll $a0, $a0, 8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D46FE)
    addiu $t0, $t0, %lo(D_801D46FE)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $a3, 0x2($s2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(hyper_jump_shard_places)
    addiu $v0, $v0, %lo(hyper_jump_shard_places)
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x80
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    addiu $a1, $a1, 0x70
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 1
    lui $a3, %hi(hyper_jump_packet_pointer)
    lw $a3, %lo(hyper_jump_packet_pointer)($a3)
    subu $v0, $v0, $v1
    jal DrawHyperJumpShards
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $v0, %lo(hyper_jump_packet_pointer)($at)
    bne $v1, $zero, .L801B1AA4
     nop
    jal MoveHyperJumpShards
     nop
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1AA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1AA4:
    lw $ra, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_hyper 801B1AC0 DrawHyperJumpDomeTask
# WHAT IT DOES: Draws the dome of light over the hit.
# HOW: Three models make the dome. Two of them go from one shape to another in 20 frames, point by point. Then the shards take over with
#      another blast.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHyperJumpDomeTask, "ax", @progbits
.globl DrawHyperJumpDomeTask
DrawHyperJumpDomeTask:
    addiu $sp, $sp, -0xB8
    lui $a0, %hi(hyper_jump_dome_turn)
    addiu $a0, $a0, %lo(hyper_jump_dome_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xB4($sp)
    sw $s2, 0xB0($sp)
    sw $s1, 0xAC($sp)
    sw $s0, 0xA8($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    lui $a1, %hi(hyper_jump_dome_scale)
    addiu $a1, $a1, %lo(hyper_jump_dome_scale)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x2000
    lui $at, %hi(D_801D4724)
    sw $v0, %lo(D_801D4724)($at)
    lui $at, %hi(D_801D4720)
    sw $v0, %lo(D_801D4720)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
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
    lui $s0, %hi(hyper_jump_dome_request)
    addiu $s0, $s0, %lo(hyper_jump_dome_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(hyper_jump_packet_pointer)
    lw $a3, %lo(hyper_jump_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $s2, %hi(hyper_jump_dome_mesh_1)
    addiu $s2, $s2, %lo(hyper_jump_dome_mesh_1)
    sw $s2, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(hyper_jump_dome_mesh_2)
    addiu $v0, $v0, %lo(hyper_jump_dome_mesh_2)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $a3, %lo(hyper_jump_packet_pointer)($at)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(hyper_jump_dome_model)
    addiu $v0, $v0, %lo(hyper_jump_dome_model)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $a3, %lo(hyper_jump_packet_pointer)($at)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $v0, %lo(hyper_jump_packet_pointer)($at)
    bne $v1, $zero, .L801B1E88
     addiu $t4, $s2, 0x4
    lui $t6, %hi(hyper_jump_dome_1_from)
    addiu $t6, $t6, %lo(hyper_jump_dome_1_from)
    lui $t5, %hi(hyper_jump_dome_1_to)
    addiu $t5, $t5, %lo(hyper_jump_dome_1_to)
    addu $t1, $zero, $zero
    lui $t3, 0x6666
    lh $t2, 0x2($s1)
    ori $t3, $t3, 0x6667
    addu $t7, $t2, $zero
.L801B1C5C:
    sll $a0, $t1, 16
    sra $a0, $a0, 13
    addu $a3, $t6, $a0
    addu $a2, $t5, $a0
    lh $v0, 0x0($a2)
    lh $a1, 0x0($a3)
    nop
    subu $v0, $v0, $a1
    mult $v0, $t2
    mflo $v1
    mult $v1, $t3
    addu $t0, $t4, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x0($t0)
    lh $v0, 0x2($a2)
    lh $a0, 0x2($a3)
    nop
    subu $v0, $v0, $a0
    mult $v0, $t2
    mflo $v1
    mult $v1, $t3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($t0)
    lh $v0, 0x4($a2)
    lh $a1, 0x4($a3)
    nop
    subu $v0, $v0, $a1
    mult $v0, $t2
    mflo $a0
    mult $a0, $t3
    addiu $v1, $t1, 0x1
    addu $t1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x72
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B1C5C
     sh $a1, 0x4($t0)
    lui $t6, %hi(hyper_jump_dome_2_from)
    addiu $t6, $t6, %lo(hyper_jump_dome_2_from)
    lui $t5, %hi(hyper_jump_dome_2_to)
    addiu $t5, $t5, %lo(hyper_jump_dome_2_to)
    lui $t4, %hi(D_801CF724)
    addiu $t4, $t4, %lo(D_801CF724)
    addu $t1, $zero, $zero
    addu $t3, $t7, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L801B1D4C:
    sll $a0, $t1, 16
    sra $a0, $a0, 13
    addu $a3, $t6, $a0
    addu $a2, $t5, $a0
    lh $v0, 0x0($a2)
    lh $a1, 0x0($a3)
    nop
    subu $v0, $v0, $a1
    mult $v0, $t3
    mflo $v1
    mult $v1, $t2
    addu $t0, $t4, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x0($t0)
    lh $v0, 0x2($a2)
    lh $a0, 0x2($a3)
    nop
    subu $v0, $v0, $a0
    mult $v0, $t3
    mflo $v1
    mult $v1, $t2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($t0)
    lh $v0, 0x4($a2)
    lh $a1, 0x4($a3)
    nop
    subu $v0, $v0, $a1
    mult $v0, $t3
    mflo $a0
    mult $a0, $t2
    addiu $v1, $t1, 0x1
    addu $t1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x72
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B1D4C
     sh $a1, 0x4($t0)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1E88
     nop
    lui $a0, %hi(DrawHyperJumpBreakTask)
    addiu $a0, $a0, %lo(DrawHyperJumpBreakTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $v0, $v0, $v1
    sh $a0, 0x4($v0)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s1)
    addu $a2, $zero, $zero
    sh $v1, 0x8($v0)
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     ori $a0, $zero, 0x98
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1E88:
    lw $ra, 0xB4($sp)
    lw $s2, 0xB0($sp)
    lw $s1, 0xAC($sp)
    lw $s0, 0xA8($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_hyper 801B1EA4 DrawHyperJumpForceTask
# WHAT IT DOES: Draws the force round the weapon as it comes down.
# HOW: The model hangs on a body part of the attacker and points the way he moved since the last frame. It lasts six frames.
# Entry: nothing; the running task has the attacker in otherActor. Exit: nothing.
.section .text.DrawHyperJumpForceTask, "ax", @progbits
.globl DrawHyperJumpForceTask
DrawHyperJumpForceTask:
    addiu $sp, $sp, -0x88
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x1E($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151916)
    addiu $at, $at, %lo(D_80151916)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $a0, %hi(hyper_jump_way)
    addiu $a0, $a0, %lo(hyper_jump_way)
    addiu $s0, $sp, 0x50
    jal BuildDirectionMatrix
     addu $a1, $s0, $zero
    lui $a0, %hi(hyper_jump_force_turn)
    addiu $a0, $a0, %lo(hyper_jump_force_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(hyper_jump_force_scale)
    addiu $a1, $a1, %lo(hyper_jump_force_scale)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(hyper_jump_force_request)
    addiu $a0, $a0, %lo(hyper_jump_force_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(hyper_jump_packet_pointer)
    lw $a3, %lo(hyper_jump_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(hyper_jump_packet_pointer)
    sw $v0, %lo(hyper_jump_packet_pointer)($at)
    bne $v1, $zero, .L801B1FFC
     ori $v1, $zero, 0x6
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1FFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1FFC:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_hyper 801B2014 DirectHyperJumpTask
# WHAT IT DOES: Runs Hyper Jump frame by frame.
# HOW: Each frame notes how far the attacker moved. Frame 28 plays the sound of the jump, 54 starts the force round the weapon. Frame 60
#      starts the dome, a ring, a flash and eight rays on the ground under the attacker. Frames 60, 62 and 64 add a ring each at other
#      heights, and frames 60 to 79 three sparks each. Frame 80 tells the battle of the hits. The task ends after 100 frames.
# Entry: nothing; the running task has the attacker in otherActor. Exit: nothing.
.section .text.DirectHyperJumpTask, "ax", @progbits
.globl DirectHyperJumpTask
DirectHyperJumpTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B252C
     addu $s2, $v0, $s0
    lh $a0, 0x1E($s2)
    nop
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
     addiu $a2, $sp, 0x18
    lui $a3, %hi(hyper_jump_last_place)
    addiu $a3, $a3, %lo(hyper_jump_last_place)
    lhu $a2, 0x18($sp)
    lhu $v0, 0x0($a3)
    lhu $a1, 0x1A($sp)
    lhu $a0, 0x1C($sp)
    lui $v1, %hi(D_801EC794)
    lhu $v1, %lo(D_801EC794)($v1)
    subu $v0, $a2, $v0
    lui $at, %hi(hyper_jump_way)
    sh $v0, %lo(hyper_jump_way)($at)
    lui $v0, %hi(D_801EC792)
    lhu $v0, %lo(D_801EC792)($v0)
    subu $v1, $a0, $v1
    lui $at, %hi(D_801EC79C)
    sh $v1, %lo(D_801EC79C)($at)
    subu $v0, $a1, $v0
    lui $at, %hi(D_801EC79A)
    sh $v0, %lo(D_801EC79A)($at)
    sh $a2, 0x0($a3)
    lui $at, %hi(D_801EC792)
    sh $a1, %lo(D_801EC792)($at)
    lui $at, %hi(D_801EC794)
    sh $a0, %lo(D_801EC794)($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B2114
     ori $v0, $zero, 0x36
    ori $a0, $zero, 0x30
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
.L801B2114:
    bne $v1, $v0, .L801B214C
     nop
    lui $a0, %hi(DrawHyperJumpForceTask)
    addiu $a0, $a0, %lo(DrawHyperJumpForceTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x1E($s2)
    ori $a0, $zero, 0xD4
    sh $v0, 0x1E($s1)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B214C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B22E8
     nop
    lh $a0, 0x1E($s2)
    nop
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
     addiu $a2, $s2, 0x4
    lui $a0, %hi(DrawHyperJumpRingTask)
    addiu $a0, $a0, %lo(DrawHyperJumpRingTask)
    jal StartEffectTask
     sh $zero, 0x6($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawHyperJumpExplosion)
    addiu $a0, $a0, %lo(DrawHyperJumpExplosion)
    sh $zero, 0x1A($s1)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    addu $s3, $zero, $zero
    sh $v0, 0x8($s1)
.L801B2204:
    lui $a0, %hi(DrawHyperJumpRayTask)
    addiu $a0, $a0, %lo(DrawHyperJumpRayTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    lhu $v0, 0x8($s2)
    addu $v1, $a0, $zero
    bgez $a0, .L801B2254
     sh $v0, 0x8($s1)
    addiu $v1, $a0, 0x3
.L801B2254:
    sra $v1, $v1, 2
    sll $v0, $v1, 8
    addiu $v0, $v0, 0x200
    sh $v0, 0xC($s1)
    sll $v0, $a0, 10
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x100
    sh $v0, 0x14($s1)
    ori $v0, $zero, 0x3E8
    sh $v0, 0x18($s1)
    sll $v0, $v1, 1
    addiu $v0, $v0, -0x1
    sh $v0, 0x1A($s1)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B2204
     nop
    lui $a0, %hi(DrawHyperJumpDomeTask)
    addiu $a0, $a0, %lo(DrawHyperJumpDomeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    ori $a0, $zero, 0x98
    sh $v0, 0x8($s1)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B22E8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x3C
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L801B2394
     nop
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2394
     nop
    lui $a0, %hi(DrawHyperJumpRingTask)
    addiu $a0, $a0, %lo(DrawHyperJumpRingTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x3C
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    lhu $v1, 0x6($s1)
    lui $at, %hi(hyper_jump_ring_heights)
    addiu $at, $at, %lo(hyper_jump_ring_heights)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s1)
    addu $v1, $v1, $a0
    sh $v1, 0x6($s1)
.L801B2394:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x3C
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B24A4
     nop
    addu $s3, $zero, $zero
.L801B23B0:
    jal func_80042DA8
     nop
    bgez $v0, .L801B23C4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B23C4:
    lui $a0, %hi(DrawHyperJumpDust)
    addiu $a0, $a0, %lo(DrawHyperJumpDust)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartEffectTask
     subu $s0, $v0, $s0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lhu $a0, 0x4($s2)
    sll $s0, $s0, 16
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    sra $s0, $s0, 16
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    jal rcos
     sh $v0, 0xC($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x3
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B23B0
     sh $v0, 0xE($s1)
.L801B24A4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L801B2508
     nop
    addu $s3, $zero, $zero
.L801B24B8:
    lui $v1, %hi(hyper_jump_targets)
    lh $v1, %lo(hyper_jump_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B24E4
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B24E4:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B24B8
     ori $a0, $zero, 0xFA
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B2508:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B252C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B252C:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_hyper 801B254C StartHyperJump
# WHAT IT DOES: Starts Hyper Jump.
# HOW: Loads the textures, notes the targets and their middle, and starts the task that runs it.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartHyperJump, "ax", @progbits
.globl StartHyperJump
StartHyperJump:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HyperJumpPacketBufferTask)
    addiu $a0, $a0, %lo(HyperJumpPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(hyper_jump_textures)
    addiu $a0, $a0, %lo(hyper_jump_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(hyper_jump_targets_centre)
    addiu $a1, $a1, %lo(hyper_jump_targets_centre)
    lui $at, %hi(hyper_jump_targets)
    sh $a0, %lo(hyper_jump_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(DirectHyperJumpTask)
    addiu $a0, $a0, %lo(DirectHyperJumpTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162996)
    addiu $at, $at, %lo(D_80162996)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    jal PrepareHyperJumpShards
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
