# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B4194 DrawTyphonGroundPiece
# WHAT IT DOES: Draws a piece of ground.
# HOW: It has one of three models, and the ground's own picture on it from the place where it lay.
# Entry: its matrix, which model, the place in the picture. Exit: the packet pointer moves on.
.section .text.DrawTyphonGroundPiece, "ax", @progbits
.globl DrawTyphonGroundPiece
DrawTyphonGroundPiece:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sll $a1, $a1, 2
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(typhon_ground_piece_models)
    addiu $at, $at, %lo(typhon_ground_piece_models)
    addu $at, $at, $a1
    lw $v0, 0x0($at)
    lui $s0, %hi(typhon_ground_piece_request)
    addiu $s0, $s0, %lo(typhon_ground_piece_request)
    lui $at, %hi(D_801EDBD8)
    sh $a2, %lo(D_801EDBD8)($at)
    jal SetRotMatrix
     sw $v0, 0x0($s0)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B421C DrawTyphonShard
# WHAT IT DOES: Draws a shard of the ground and moves it on, for 15 frames.
# HOW: It rises at one speed and tumbles.
# Entry: nothing; the running task has the shard. Exit: the packet pointer moves on.
.section .text.DrawTyphonShard, "ax", @progbits
.globl DrawTyphonShard
DrawTyphonShard:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lbu $v0, 0x14($s0)
    lui $a0, %hi(typhon_shard_work)
    lw $a0, %lo(typhon_shard_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s0)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(typhon_shard_work)
    lw $v0, %lo(typhon_shard_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s0)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(typhon_shard_work)
    lw $a1, %lo(typhon_shard_work)($a1)
    lui $a0, %hi(typhon_scene_view_matrix)
    addiu $a0, $a0, %lo(typhon_scene_view_matrix)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lh $a1, 0x0($s0)
    lui $a0, %hi(typhon_shard_work)
    lw $a0, %lo(typhon_shard_work)($a0)
    lhu $a2, 0x1A($s0)
    jal DrawTyphonGroundPiece
     addiu $a0, $a0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4364
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B4330
     addiu $v0, $zero, -0x1
    j .L801B4364
     sh $v0, 0x0($s0)
.L801B4330:
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    lbu $v1, 0x14($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lbu $v0, 0x15($s0)
    addiu $v1, $v1, 0x1
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    addiu $v0, $v0, 0x10
    addiu $v1, $v1, 0x20
    sb $v0, 0x15($s0)
    sb $v1, 0x16($s0)
.L801B4364:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tupon 801B4378 StartTyphonShards
# WHAT IT DOES: Tears shards out of the ground for 50 frames.
# HOW: Two in each frame, 1000 to 5000 away from the middle of the targets.
# Entry: nothing; the running task counts the frames. Exit: the shards run as tasks.
.section .text.StartTyphonShards, "ax", @progbits
.globl StartTyphonShards
StartTyphonShards:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4598
     addu $s5, $v0, $v1
    addu $s4, $zero, $zero
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
.L801B43C8:
    lui $a0, %hi(DrawTyphonShard)
    addiu $a0, $a0, %lo(DrawTyphonShard)
    jal StartEffectTask
     addiu $s4, $s4, 0x1
    sll $s2, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $s2, $v0
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x0($s2)
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    addu $s0, $v0, $zero
    mult $s0, $s3
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x3E8
    mult $s0, $v0
    addu $a0, $s1, $zero
    mflo $s1
    jal rcos
     sra $s1, $s1, 12
    mult $s0, $v0
    sh $s1, 0x4($s2)
    sh $zero, 0x6($s2)
    mflo $s0
    sra $s0, $s0, 12
    addiu $v0, $s0, 0x1B58
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s2)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    jal func_80042BE0
     sw $v0, 0x14($s2)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    mfhi $a0
    addiu $s1, $s1, 0x1388
    mult $s1, $s3
    addiu $s0, $s0, 0x1388
    sra $v1, $v0, 31
    sra $a0, $a0, 6
    mfhi $a1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    mult $s0, $s3
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    sra $s1, $s1, 31
    sh $v0, 0x18($s2)
    sra $a1, $a1, 4
    subu $a1, $a1, $s1
    addiu $a1, $a1, 0x14
    sra $s0, $s0, 31
    andi $a1, $a1, 0xFF
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $s0
    addiu $v0, $v0, 0x14
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L801B43C8
     sh $a1, 0x1A($s2)
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B4598
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B4598:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
