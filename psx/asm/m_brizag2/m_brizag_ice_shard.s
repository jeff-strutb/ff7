# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B3474 RunIce3AllStuckShard
# WHAT IT DOES: Draws a shard that stays at the middle of the targets until the volleys are over.
# HOW: The way it points and its distance give its place. It comes nearer with its speed until the distance is 0.
# Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
.section .text.RunIce3AllStuckShard, "ax", @progbits
.globl RunIce3AllStuckShard
RunIce3AllStuckShard:
    addiu $sp, $sp, -0x88
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x28
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    lhu $v0, 0x14($s1)
    addiu $a2, $sp, 0x3C
    sh $zero, 0x24($sp)
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x22($sp)
    lh $v0, 0x4($s1)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    lw $v1, 0x44($sp)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    lui $v0, %hi(ice3_all_shard_model)
    addiu $v0, $v0, %lo(ice3_all_shard_model)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B35E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B35E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3628
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B3618
     nop
    sh $zero, 0x14($s1)
.L801B3618:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3628:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_brizag2 801B3640 RunIce3AllShard
# WHAT IT DOES: Draws a shard that goes out once it has arrived.
# HOW: As the other kind, but after its last frame it gets darker for six more.
# Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
.section .text.RunIce3AllShard, "ax", @progbits
.globl RunIce3AllShard
RunIce3AllShard:
    addiu $sp, $sp, -0x88
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x28
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    lhu $v0, 0x14($s1)
    addiu $a2, $sp, 0x3C
    sh $zero, 0x24($sp)
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x22($sp)
    lh $v0, 0x4($s1)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    lw $v1, 0x44($sp)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(ice3_all_shard_model)
    addiu $v0, $v0, %lo(ice3_all_shard_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a1, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L801B37A4
     ori $a2, $zero, 0xC
    subu $v1, $v1, $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $v0, $a1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B37A4:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    lh $v0, 0x18($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x6
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B37E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B37E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B382C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B381C
     nop
    sh $zero, 0x14($s1)
.L801B381C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B382C:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop
