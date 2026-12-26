# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_elevator 801B0020 DrawWallShotShard
# WHAT IT DOES: Draws one shard of glass and moves it on.
# HOW: A half clear triangle with one colour that gets darker with the time left. The matrices are joined by the geometry processor, in the
#      fast RAM. A shard outside the screen is not drawn. Its sideways speed goes down by a quarter each frame, and it falls.
# Entry: the shard. Exit: the shard has one frame less; the packet pointer moves on if it was drawn.
.section .text.DrawWallShotShard, "ax", @progbits
.globl DrawWallShotShard
DrawWallShotShard:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    addiu $a0, $s0, 0x14
    lui $a1, 0x1F80
    sw $ra, 0x1C($sp)
    jal RotMatrixYXZ
     sw $s1, 0x14($sp)
    ori $s2, $s2, 0x20
    lh $v0, 0x4($s0)
    lui $v1, 0x1F80
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x6($s0)
    ori $v1, $v1, 0x24
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s0)
    lui $a3, %hi(battle_camera_matrix)
    addiu $a3, $a3, %lo(battle_camera_matrix)
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    lui $v0, 0x1F80
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x2
    addu $t4, $a3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x4
    addu $t4, $a3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $a3, %hi(battle_camera_matrix)
    addiu $a3, $a3, %lo(battle_camera_matrix)
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lui $a3, 0x1F80
    ori $a3, $a3, 0x14
    addu $t4, $a3, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a3, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $v0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $v0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lui $a3, %hi(wall_shot_shard_corner_1)
    addiu $a3, $a3, %lo(wall_shot_shard_corner_1)
    lui $s1, %hi(wall_shot_packets)
    lw $s1, %lo(wall_shot_packets)($s1)
    addu $t4, $a3, $zero
    lui $a3, %hi(wall_shot_shard_corner_2)
    addiu $a3, $a3, %lo(wall_shot_shard_corner_2)
    addu $t5, $a3, $zero
    lui $a3, %hi(wall_shot_shard_corner_3)
    addiu $a3, $a3, %lo(wall_shot_shard_corner_3)
    addu $t6, $a3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addu $t4, $v1, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B035C
     lui $v1, 0x8888
    lh $v0, 0x0($s0)
    ori $v1, $v1, 0x8889
    sll $v0, $v0, 7
    mult $v0, $v1
    lui $v1, 0x2200
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 3
    sra $v0, $v0, 31
    subu $a1, $a1, $v0
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a1, $a1, $a0
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s2, $zero
    swc2 $7, 0x0($t4)
    addiu $v0, $s1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $v0, 0x400
    sw $a1, 0x4($s1)
    addu $a1, $s1, $zero
    sw $v0, 0x0($s1)
    lw $a0, 0x0($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0x14
    lui $at, %hi(wall_shot_packets)
    sw $v0, %lo(wall_shot_packets)($at)
.L801B035C:
    lhu $a2, 0x0($s0)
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
    lh $a0, 0xC($s0)
    lhu $a1, 0x20($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s0)
    lh $v1, 0x10($s0)
    lhu $a0, 0x1C($s0)
    addiu $v0, $v0, 0xC8
    sh $v0, 0xE($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x14($s0)
    sra $v0, $v0, 2
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s0)
    addu $v1, $v1, $a0
    lhu $a0, 0x1E($s0)
    addiu $a2, $a2, -0x1
    sh $a2, 0x0($s0)
    sh $v1, 0x14($s0)
    lhu $v1, 0x18($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x16($s0)
    sh $v1, 0x18($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elevator 801B0418 RunWallShotShards
# WHAT IT DOES: Draws all shards that fly at the moment.
# HOW: Goes through the 600 places. The task ends when no shard flies and at most two tasks are left.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.RunWallShotShards, "ax", @progbits
.globl RunWallShotShards
RunWallShotShards:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(wall_shot_shards)
    addiu $s1, $s1, %lo(wall_shot_shards)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B0460:
    lui $at, %hi(wall_shot_shards)
    addiu $at, $at, %lo(wall_shot_shards)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0488
     addiu $s0, $s0, 0x24
    jal DrawWallShotShard
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B0488:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x258
    bne $v0, $zero, .L801B0460
     addiu $s1, $s1, 0x24
    bne $s3, $zero, .L801B04BC
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B04BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B04BC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_elevator 801B04E0 TakeWallShotShard
# WHAT IT DOES: Finds a free place for a shard and takes it.
# HOW: The first one without time left. It gets 15 frames.
# Entry: nothing. Exit: the shard. When none is free there is no answer, and the caller does not check for that.
.section .text.TakeWallShotShard, "ax", @progbits
.globl TakeWallShotShard
TakeWallShotShard:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF
    lui $a0, %hi(wall_shot_shards)
    addiu $a0, $a0, %lo(wall_shot_shards)
    addu $v1, $a0, $zero
.L801B04F4:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B050C
     addu $v0, $a0, $zero
    j .L801B0520
     sh $a2, 0x0($v1)
.L801B050C:
    addiu $a0, $a0, 0x24
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x258
    bne $v0, $zero, .L801B04F4
     addiu $v1, $v1, 0x24
.L801B0520:
    jr $ra
     nop

# @routine m_elevator 801B0528 DrawWallShotPuff
# WHAT IT DOES: Draws the puff at a place where the shot hit.
# HOW: The last four pictures of an animated sprite, with the palette of the request. It ends after 4 frames.
# Entry: nothing; the running task holds the place and the size in valueC. Exit: the packet pointer moves on.
.section .text.DrawWallShotPuff, "ax", @progbits
.globl DrawWallShotPuff
DrawWallShotPuff:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a1, 5
    subu $a2, $zero, $a2
    jal PlaceScaledBillboard
     sra $a2, $a2, 12
    lui $v1, %hi(D_801B1114)
    addiu $v1, $v1, %lo(D_801B1114)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(wall_shot_packets)
    lw $a3, %lo(wall_shot_packets)($a3)
    addiu $a1, $a1, 0x70
    addiu $v0, $v0, 0x4
    ori $v0, $v0, 0x8000
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lhu $a0, 0x6($s0)
    lhu $v1, 0x2($s0)
    lui $at, %hi(wall_shot_packets)
    sw $v0, %lo(wall_shot_packets)($at)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    bne $v1, $zero, .L801B05D0
     sh $a0, 0x6($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_elevator 801B05E4 DrawWallShotMark
# WHAT IT DOES: Draws the bright star where the shot goes through the glass.
# HOW: Eight triangles round the place, flat against the wall. The outer corners get a new distance each time and are black, the middle is grey.
# Entry: the place. Exit: the packet pointer moves on.
.section .text.DrawWallShotMark, "ax", @progbits
.globl DrawWallShotMark
DrawWallShotMark:
    addiu $sp, $sp, -0xA0
    sw $s0, 0x88($sp)
    addu $s0, $a0, $zero
    addiu $a0, $sp, 0x10
    sw $ra, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    lhu $v0, 0x0($s0)
    lui $v1, %hi(wall_shot_circle_middle)
    lhu $v1, %lo(wall_shot_circle_middle)($v1)
    addiu $s1, $sp, 0x18
    sh $zero, 0x12($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x4($s0)
    lui $v1, %hi(D_801B10F0)
    lhu $v1, %lo(D_801B10F0)($v1)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    addu $s2, $zero, $zero
    lh $v0, 0x0($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x2C($sp)
    lh $v0, 0x2($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x30($sp)
    lh $v0, 0x4($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
.L801B067C:
    jal func_80042DA8
     sll $s0, $s2, 9
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s1, $v0, $zero
    mult $s1, $v1
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s1, $s1, $v0
    jal rsin
     addiu $s1, $s1, 0x3E8
    mult $v0, $s1
    addu $a0, $s0, $zero
    sll $s0, $s2, 3
    addiu $s3, $sp, 0x38
    addu $s0, $s3, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($s0)
    mult $v0, $s1
    addiu $s2, $s2, 0x1
    sh $zero, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 11
    sh $v0, 0x2($s0)
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801B067C
     addu $s0, $s3, $zero
    lui $s1, %hi(wall_shot_packets)
    lw $s1, %lo(wall_shot_packets)($s1)
    addu $s2, $zero, $zero
    addiu $s3, $s1, 0x14
.L801B0720:
    lui $v0, 0x600
    sw $v0, 0x0($s1)
    sll $v0, $s2, 3
    addu $v0, $s0, $v0
    addu $t4, $v0, $zero
    addiu $a2, $s2, 0x1
    andi $v0, $a2, 0x7
    sll $v0, $v0, 3
    addu $v0, $s0, $v0
    addu $t5, $v0, $zero
    lui $a3, %hi(wall_shot_star_middle)
    addiu $a3, $a3, %lo(wall_shot_star_middle)
    addu $t6, $a3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $v0, $sp, 0x78
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    addiu $v0, $sp, 0x7C
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $sp, 0x80
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $v1, 0x3080
    ori $v1, $v1, 0x8080
    addu $a1, $s1, $zero
    lui $v0, 0x3200
    sw $v0, -0x10($s3)
    lui $v0, 0x3000
    sw $v0, -0x8($s3)
    sw $v1, 0x0($s3)
    addiu $s3, $s3, 0x1C
    addiu $s1, $s1, 0x1C
    addu $s2, $a2, $zero
    lw $a0, 0x80($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801B0720
     nop
    lui $at, %hi(wall_shot_packets)
    sw $s1, %lo(wall_shot_packets)($at)
    lw $ra, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_elevator 801B0854 StartWallShotShards
# WHAT IT DOES: Breaks 20 shards out of the glass where the shot goes through.
# HOW: Each flies the shot's way, turned by a random angle about two axes, and tumbles at random. A puff starts at the place.
# Entry: the place, the shot's way. Exit: 20 shards and one task more.
.section .text.StartWallShotShards, "ax", @progbits
.globl StartWallShotShards
StartWallShotShards:
    addiu $sp, $sp, -0x58
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s6, 0x50($sp)
    addu $s6, $a1, $zero
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x4C($sp)
    lui $s5, %hi(D_801B1122)
    addiu $s5, $s5, %lo(D_801B1122)
    sw $s4, 0x48($sp)
    lui $s4, 0x9249
    ori $s4, $s4, 0x2493
    sw $s2, 0x40($sp)
    addiu $s2, $sp, 0x18
    sw $ra, 0x54($sp)
    sw $s0, 0x38($sp)
.L801B0898:
    jal TakeWallShotShard
     addiu $s3, $s3, 0x1
    lhu $v1, 0x0($s1)
    addu $s0, $v0, $zero
    sh $v1, 0x4($s0)
    lhu $v0, 0x2($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s1)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 8
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x380
    jal func_80042DA8
     sh $v0, 0x0($s5)
    mult $v0, $s4
    addiu $a0, $s5, -0x2
    addu $a1, $s2, $zero
    sra $a2, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    subu $v1, $v1, $a2
    sll $a2, $v1, 3
    subu $a2, $a2, $v1
    sll $a2, $a2, 8
    subu $v0, $v0, $a2
    addiu $v0, $v0, -0x380
    jal RotMatrixYXZ
     sh $v0, -0x2($s5)
    lui $a1, %hi(wall_shot_shard_speed)
    addiu $a1, $a1, %lo(wall_shot_shard_speed)
    jal ScaleMatrix
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    addu $a1, $s6, $zero
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    sh $zero, 0x18($s0)
    sh $zero, 0x16($s0)
    jal func_80042DA8
     sh $zero, 0x14($s0)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x1C($s0)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x1E($s0)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0x20($s0)
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B0898
     nop
    lui $a0, %hi(DrawWallShotPuff)
    addiu $a0, $a0, %lo(DrawWallShotPuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x3($s1)
    lwr $v1, 0x0($s1)
    lwl $a0, 0x7($s1)
    lwr $a0, 0x4($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    ori $v1, $zero, 0x1000
    sh $v1, 0x14($v0)
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_elevator 801B0A10 CutShotWithRoundWall
# WHAT IT DOES: Finds the two places where a shot goes through the round wall.
# HOW: Solves the square equation of a line and a circle seen from above. The height follows from the same distance along the shot.
# Entry: the shot's way, where the near and the far place go. Exit: 0, or -1 when the shot misses the circle; then nothing is written.
.section .text.CutShotWithRoundWall, "ax", @progbits
.globl CutShotWithRoundWall
CutShotWithRoundWall:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $v1, 0x0($s0)
    lui $v0, %hi(wall_shot_shooter_x)
    lw $v0, %lo(wall_shot_shooter_x)($v0)
    nop
    mult $v1, $v0
    lh $a0, 0x4($s0)
    mflo $v0
    lui $v1, %hi(wall_shot_shooter_z)
    lw $v1, %lo(wall_shot_shooter_z)($v1)
    nop
    mult $a0, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    mult $v0, $v0
    addu $s1, $a1, $zero
    lui $v1, %hi(wall_shot_equation_c)
    lw $v1, %lo(wall_shot_equation_c)($v1)
    lui $at, %hi(wall_shot_equation_b)
    sw $v0, %lo(wall_shot_equation_b)($at)
    sll $v1, $v1, 14
    mflo $v0
    subu $a3, $v0, $v1
    bltz $a3, .L801B0BA0
     addu $s2, $a2, $zero
    jal SquareRoot0
     addu $a0, $a3, $zero
    lui $a0, %hi(wall_shot_equation_b)
    lw $a0, %lo(wall_shot_equation_b)($a0)
    addu $a3, $v0, $zero
    subu $a0, $zero, $a0
    subu $v0, $a0, $a3
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    lh $v1, 0x0($s0)
    sra $a2, $v0, 1
    mult $v1, $a2
    lui $a1, %hi(wall_shot_shooter)
    addiu $a1, $a1, %lo(wall_shot_shooter)
    lhu $v1, 0x0($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lui $v1, %hi(D_801D65C2)
    lhu $v1, %lo(D_801D65C2)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($s1)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    addu $a0, $a0, $a3
    lui $v1, %hi(D_801D65C4)
    lhu $v1, %lo(D_801D65C4)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    srl $v0, $a0, 31
    addu $a0, $a0, $v0
    sh $v1, 0x4($s1)
    lh $v0, 0x0($s0)
    sra $a2, $a0, 1
    mult $v0, $a2
    lhu $v1, 0x0($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lui $v1, %hi(D_801D65C2)
    lhu $v1, %lo(D_801D65C2)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($s2)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    lui $a0, %hi(D_801D65C4)
    lhu $a0, %lo(D_801D65C4)($a0)
    addu $v0, $zero, $zero
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    j .L801B0BA4
     sh $a0, 0x4($s2)
.L801B0BA0:
    addiu $v0, $zero, -0x1
.L801B0BA4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elevator 801B0BC0 RunWallShots
# WHAT IT DOES: Lets the shots sweep along the wall, one each frame.
# HOW: The angle grows for 45 frames and the height is random. Where the shot goes through the round wall, shards fly from both places, every
#      other frame with a star, and the first hit gives a sound. A shot that misses the round wall makes a large puff on the flat side.
# Entry: nothing; the running task holds the frame. Exit: shards, puffs and stars; the shot's way and hits in the globals.
.section .text.RunWallShots, "ax", @progbits
.globl RunWallShots
RunWallShots:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $s4
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B0E44
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $s1, $v0, -0x300
    jal rsin
     addu $a0, $s1, $zero
    lui $s0, %hi(wall_shot_way)
    addiu $s0, $s0, %lo(wall_shot_way)
    jal func_80042DA8
     sh $v0, 0x0($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C5C
     addu $a0, $s1, $zero
    addiu $v0, $v1, 0x1FF
.L801B0C5C:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal rcos
     sh $v0, 0x2($s0)
    addu $a0, $s0, $zero
    lui $s2, %hi(wall_shot_near_hit)
    addiu $s2, $s2, %lo(wall_shot_near_hit)
    addu $a1, $s2, $zero
    lui $s1, %hi(wall_shot_far_hit)
    addiu $s1, $s1, %lo(wall_shot_far_hit)
    addu $a2, $s1, $zero
    jal CutShotWithRoundWall
     sh $v0, 0x4($s0)
    lui $at, %hi(wall_shot_missed)
    sw $v0, %lo(wall_shot_missed)($at)
    bne $v0, $zero, .L801B0D24
     addiu $v0, $zero, -0xCE4
    addu $a0, $s2, $zero
    jal StartWallShotShards
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal StartWallShotShards
     addu $a1, $s0, $zero
    lhu $v0, 0x2($s3)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0CE4
     nop
    jal DrawWallShotMark
     addu $a0, $s2, $zero
    jal DrawWallShotMark
     addu $a0, $s1, $zero
.L801B0CE4:
    lui $v0, %hi(wall_shot_sound_given)
    lw $v0, %lo(wall_shot_sound_given)($v0)
    nop
    bne $v0, $zero, .L801B0E44
     nop
    jal GetSoundPan
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x227
    ori $v0, $zero, 0x1
    lui $at, %hi(wall_shot_sound_given)
    sw $v0, %lo(wall_shot_sound_given)($at)
    j .L801B0E44
     nop
.L801B0D24:
    lui $v1, %hi(wall_shot_shooter)
    lh $v1, %lo(wall_shot_shooter)($v1)
    nop
    subu $v0, $v0, $v1
    lh $v1, 0x0($s0)
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0D4C
     nop
    break 7
.L801B0D4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0D64
     lui $at, 0x8000
    bne $v0, $at, .L801B0D64
     nop
    break 6
.L801B0D64:
    mflo $a0
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a0
    lui $v1, %hi(D_801D65C4)
    lhu $v1, %lo(D_801D65C4)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    addiu $v0, $v1, 0xDAB
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x1067
    lui $at, %hi(D_801B1144)
    sh $v1, %lo(D_801B1144)($at)
    beq $v0, $zero, .L801B0E18
     nop
    lui $v0, %hi(D_801B1152)
    lh $v0, %lo(D_801B1152)($v0)
    nop
    mult $v0, $a0
    lui $a0, %hi(DrawWallShotPuff)
    addiu $a0, $a0, %lo(DrawWallShotPuff)
    addiu $v0, $zero, -0xCE4
    sh $v0, 0x0($s2)
    lui $v1, %hi(D_801D65C2)
    lhu $v1, %lo(D_801D65C2)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801B1142)
    sh $v1, %lo(D_801B1142)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x3($s2)
    lwr $v1, 0x0($s2)
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    ori $v1, $zero, 0x4000
    sh $v1, 0x14($v0)
.L801B0E18:
    lui $v0, %hi(wall_shot_sound_given)
    lw $v0, %lo(wall_shot_sound_given)($v0)
    nop
    bne $v0, $zero, .L801B0E44
     nop
    jal GetSoundPan
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1E7
.L801B0E44:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B0E6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0E6C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_elevator 801B0EF0 StartWallShots
# WHAT IT DOES: Starts the shots on the wall of the lift.
# HOW: Puts the shooter at its place and works out the numbers of the circle that stay the same. It frees all shards, starts the tasks, and
#      lets the two guns of actor 4 fire for 45 frames.
# Entry: nothing. Exit: the tasks run.
.section .text.StartWallShots, "ax", @progbits
.globl StartWallShots
StartWallShots:
    lui $a1, %hi(wall_shot_circle_middle)
    lh $a1, %lo(wall_shot_circle_middle)($a1)
    nop
    subu $a1, $zero, $a1
    mult $a1, $a1
    addiu $sp, $sp, -0x28
    addiu $a0, $zero, -0x1194
    lui $a2, 0xFF76
    lui $v0, %hi(D_801B10F0)
    lh $v0, %lo(D_801B10F0)($v0)
    mflo $v1
    ori $a2, $a2, 0xABC0
    subu $a0, $a0, $v0
    mult $a0, $a0
    ori $a3, $zero, 0x543C
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(wall_shot_shooter)
    sh $zero, %lo(wall_shot_shooter)($at)
    addiu $v0, $zero, -0x3E8
    lui $at, %hi(D_801D65C2)
    sh $v0, %lo(D_801D65C2)($at)
    addiu $v0, $zero, -0x1194
    lui $at, %hi(D_801D65C4)
    sh $v0, %lo(D_801D65C4)($at)
    lui $at, %hi(wall_shot_shooter_x)
    sw $a1, %lo(wall_shot_shooter_x)($at)
    lui $at, %hi(wall_shot_shooter_z)
    sw $a0, %lo(wall_shot_shooter_z)($at)
    mflo $v0
    addu $v1, $v1, $v0
    addu $v1, $v1, $a2
    sra $v1, $v1, 12
    lui $at, %hi(wall_shot_equation_c)
    sw $v1, %lo(wall_shot_equation_c)($at)
.L801B0F80:
    lui $at, %hi(wall_shot_shards)
    addiu $at, $at, %lo(wall_shot_shards)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    addiu $a3, $a3, -0x24
    bgez $a3, .L801B0F80
     nop
    lui $a0, %hi(WallShotPacketBufferTask)
    addiu $a0, $a0, %lo(WallShotPacketBufferTask)
    jal StartEffectTask
     ori $s0, $zero, 0x2D
    lui $a0, %hi(RunWallShots)
    addiu $a0, $a0, %lo(RunWallShots)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunWallShotShards)
    addiu $a0, $a0, %lo(RunWallShotShards)
    jal StartEffectTask
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $s1, %hi(D_80154CA4)
    addiu $s1, $s1, %lo(D_80154CA4)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x5DC
    sw $zero, 0x10($sp)
    jal StartMachineGun
     sw $s0, 0x14($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $s1, 0x340
    ori $a3, $zero, 0x5DC
    sw $zero, 0x10($sp)
    jal StartMachineGun
     sw $s0, 0x14($sp)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
