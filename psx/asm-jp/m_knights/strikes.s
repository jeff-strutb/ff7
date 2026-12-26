# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B6690 ShowKnight1Hit
# WHAT IT DOES: Starts the model that swells up where the first knight hits a target.
# HOW: It appears at the place that was noted for the target when the hit began.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight1Hit, "ax", @progbits
.globl ShowKnight1Hit
ShowKnight1Hit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 3
    lui $a1, %hi(knights_hit_places)
    addiu $a1, $a1, %lo(knights_hit_places)
    lui $a0, %hi(knight1_hit_model)
    addiu $a0, $a0, %lo(knight1_hit_model)
    jal StartKnightHitModel
     addu $a1, $v0, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B66C4 RunKnight1Hit
# WHAT IT DOES: Runs the hit of the first knight: a model swells up at every target.
# HOW: Notes the middle of every target and starts the models, all in one frame.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnight1Hit, "ax", @progbits
.globl RunKnight1Hit
RunKnight1Hit:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B67A4
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B676C
     addu $a1, $zero, $zero
    addu $s0, $zero, $zero
    lui $s2, %hi(knights_hit_places)
    addiu $s2, $s2, %lo(knights_hit_places)
    addu $s1, $zero, $zero
.L801B6720:
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B6754
     addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addu $a2, $s2, $zero
.L801B6754:
    addiu $s2, $s2, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B6720
     addiu $s1, $s1, 0xB9C
    addu $a1, $zero, $zero
.L801B676C:
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    lui $a3, %hi(ShowKnight1Hit)
    addiu $a3, $a3, %lo(ShowKnight1Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    blez $v0, .L801B67A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B67A4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801B67C4 RunKnight1
# WHAT IT DOES: Moves the first knight: it comes round in half a circle, strikes, and goes on round and away.
# HOW: For thirty frames it grows and gets its colours while it turns upright, for 26 it stands, and for thirty it follows a wider
#      and flatter circle and fades. The circle lies aslant, 500 above the ground and 10000 before the middle. It hits in frame 50.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight1, "ax", @progbits
.globl RunKnight1
RunKnight1:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lw $s0, 0x14($s1)
    beq $v0, $zero, .L801B680C
     addu $a0, $s0, $zero
    jal DrawKnight
     addu $a0, $s0, $zero
    j .L801B681C
     nop
.L801B680C:
    lui $a2, %hi(knight1_trail)
    addiu $a2, $a2, %lo(knight1_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x56
.L801B681C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6B60
     ori $v0, $zero, 0x32
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B6870
     nop
    jal StartKnightSparks
     addu $a0, $s0, $zero
    lui $a0, %hi(RunKnight1Hit)
    addiu $a0, $a0, %lo(RunKnight1Hit)
    jal StartEffectTask
     nop
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B6870:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B6928
     nop
    bne $a0, $zero, .L801B68A8
     lui $v1, 0x8888
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s0)
    addiu $v0, $zero, -0x1F4
    sh $v0, 0x26($s0)
    ori $v0, $zero, 0x2710
    sh $zero, 0x24($s0)
    sh $v0, 0x28($s0)
.L801B68A8:
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3D0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a2, $v0, $zero
    sll $v1, $a2, 10
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x400
    ori $v0, $zero, 0xBB8
    lui $at, %hi(knight1_distance)
    sw $v0, %lo(knight1_distance)($at)
    sll $v0, $a2, 11
    sra $v0, $v0, 12
    lui $a1, %hi(knight1_work)
    lw $a1, %lo(knight1_work)($a1)
    ori $a0, $zero, 0x1000
    lui $at, %hi(knight1_angle)
    sw $v0, %lo(knight1_angle)($at)
    subu $v0, $a0, $a2
    sh $a2, 0xBA6($s0)
    sh $v0, 0xBAA($s0)
    sw $a0, 0xC($a1)
    sh $v1, 0xA6C($s0)
    j .L801B6A6C
     sh $v1, 0xA68($s0)
.L801B6928:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x1A
    beq $v0, $zero, .L801B697C
     nop
    bne $a0, $zero, .L801B6950
     ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s0)
    sh $zero, 0xBAA($s0)
    sh $zero, 0xA6C($s0)
    sh $zero, 0xA68($s0)
.L801B6950:
    lui $v1, %hi(knight1_work)
    lw $v1, %lo(knight1_work)($v1)
    ori $v0, $zero, 0x800
    lui $at, %hi(knight1_angle)
    sw $v0, %lo(knight1_angle)($at)
    ori $v0, $zero, 0xBB8
    lui $at, %hi(knight1_distance)
    sw $v0, %lo(knight1_distance)($at)
    ori $v0, $zero, 0x1000
    j .L801B6A6C
     sw $v0, 0xC($v1)
.L801B697C:
    addiu $a0, $a0, -0x1A
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B6A60
     nop
    bne $a0, $zero, .L801B69C8
     addiu $a1, $zero, -0x1E0
    lhu $v0, 0x2C($s0)
    ori $v1, $zero, 0x2
    sh $v1, 0xBA8($s0)
    lhu $v1, 0x2E($s0)
    subu $v0, $zero, $v0
    sh $v0, 0x24($s0)
    addiu $v0, $zero, -0x1F4
    subu $v0, $v0, $v1
    lhu $v1, 0x30($s0)
    sh $v0, 0x26($s0)
    ori $v0, $zero, 0x2710
    subu $v0, $v0, $v1
    sh $v0, 0x28($s0)
.L801B69C8:
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a2, $v0, $zero
    sll $v0, $a2, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x800
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    lui $at, %hi(knight1_angle)
    sw $v0, %lo(knight1_angle)($at)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xBB8
    lui $at, %hi(knight1_distance)
    sw $v0, %lo(knight1_distance)($at)
    sll $v0, $a2, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $v1, %hi(knight1_work)
    lw $v1, %lo(knight1_work)($v1)
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s0)
    ori $v0, $zero, 0x400
    sh $a2, 0xBAA($s0)
    j .L801B6A6C
     sw $v0, 0xC($v1)
.L801B6A60:
    addiu $v0, $zero, -0x1
    j .L801B6B60
     sh $v0, 0x0($s1)
.L801B6A6C:
    lui $a0, %hi(knight1_work)
    lw $a0, %lo(knight1_work)($a0)
    addiu $v0, $zero, -0x300
    addiu $a1, $a0, 0x18
    sh $v0, 0x0($a0)
    addiu $v0, $zero, -0x280
    sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x100
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(knight1_work)
    lw $v0, %lo(knight1_work)($v0)
    ori $v1, $zero, 0x1000
    addiu $a0, $v0, 0x18
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a0, %hi(knight1_angle)
    lw $a0, %lo(knight1_angle)($a0)
    jal rcos
     nop
    lui $v1, %hi(knight1_distance)
    lw $v1, %lo(knight1_distance)($v1)
    nop
    mult $v0, $v1
    lui $a0, %hi(knight1_angle)
    lw $a0, %lo(knight1_angle)($a0)
    lui $v1, %hi(knight1_work)
    lw $v1, %lo(knight1_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    lui $v1, %hi(knight1_distance)
    lw $v1, %lo(knight1_distance)($v1)
    nop
    mult $v0, $v1
    lui $a1, %hi(knight1_work)
    lw $a1, %lo(knight1_work)($a1)
    addiu $a2, $s0, 0x2C
    addiu $a0, $a1, 0x18
    sh $zero, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    addu $a0, $s0, $zero
    lhu $v0, 0x2C($s0)
    lhu $v1, 0x30($a0)
    sh $v0, 0x2C($a0)
    lhu $v0, 0x2E($a0)
    addiu $v1, $v1, 0x2710
    sh $v1, 0x30($a0)
    addiu $v0, $v0, -0x1F4
    jal AdvanceKnight
     sh $v0, 0x2E($a0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B6B60:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B6B78 ShowKnight2Hit
# WHAT IT DOES: Starts the model that swells up where the second knight hits a target.
# HOW: It appears at the place that was noted for the target when the hit began.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight2Hit, "ax", @progbits
.globl ShowKnight2Hit
ShowKnight2Hit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 3
    lui $a1, %hi(knights_hit_places)
    addiu $a1, $a1, %lo(knights_hit_places)
    lui $a0, %hi(knight2_hit_model)
    addiu $a0, $a0, %lo(knight2_hit_model)
    jal StartKnightHitModel
     addu $a1, $v0, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B6BAC RunKnight2Hit
# WHAT IT DOES: Runs the hit of the second knight: a model swells up at every target.
# HOW: Notes the middle of every target and starts the models, all in one frame.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnight2Hit, "ax", @progbits
.globl RunKnight2Hit
RunKnight2Hit:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B6C8C
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B6C54
     addu $a1, $zero, $zero
    addu $s0, $zero, $zero
    lui $s2, %hi(knights_hit_places)
    addiu $s2, $s2, %lo(knights_hit_places)
    addu $s1, $zero, $zero
.L801B6C08:
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B6C3C
     addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addu $a2, $s2, $zero
.L801B6C3C:
    addiu $s2, $s2, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B6C08
     addiu $s1, $s1, 0xB9C
    addu $a1, $zero, $zero
.L801B6C54:
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    lui $a3, %hi(ShowKnight2Hit)
    addiu $a3, $a3, %lo(ShowKnight2Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    blez $v0, .L801B6C8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B6C8C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801B6CAC RunKnight2
# WHAT IT DOES: Moves the second knight: it goes straight through the targets and away.
# HOW: Its way is a line that lies aslant. For 56 frames it comes nearer, grows and gets its colours, and for 16 it leaves and
#      fades to white. It hits in frame 50.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight2, "ax", @progbits
.globl RunKnight2
RunKnight2:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lw $s1, 0x14($s2)
    beq $v0, $zero, .L801B6CF8
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B6D1C
     nop
.L801B6CF8:
    lui $a2, %hi(knight2_trail_a)
    addiu $a2, $a2, %lo(knight2_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x48
    addu $a0, $s1, $zero
    lui $a2, %hi(knight2_trail_b)
    addiu $a2, $a2, %lo(knight2_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x48
.L801B6D1C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6F80
     ori $v0, $zero, 0x32
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B6D70
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(RunKnight2Hit)
    addiu $a0, $a0, %lo(RunKnight2Hit)
    jal StartEffectTask
     nop
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B6D70:
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0x38
    beq $v0, $zero, .L801B6E7C
     nop
    bne $s0, $zero, .L801B6DB4
     slti $v0, $s0, 0x28
    ori $v0, $zero, 0x1388
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x480
    sh $zero, 0x4($s2)
    sh $zero, 0x8($s2)
    sh $v0, 0x24($s1)
    ori $v0, $zero, 0x800
    sh $v0, 0x26($s1)
    sh $v0, 0x28($s1)
    slti $v0, $s0, 0x28
.L801B6DB4:
    beq $v0, $zero, .L801B6DF0
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3D0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    j .L801B6DF4
     sh $v1, 0xBAA($s1)
.L801B6DF0:
    sh $zero, 0xBAA($s1)
.L801B6DF4:
    lui $v0, 0x9249
    ori $v0, $v0, 0x2493
    sll $v1, $s0, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x3D0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x3D0
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x100
    jal EaseKnightsShare
     sh $v1, 0xBA6($s1)
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1388
    j .L801B6F0C
     sh $v0, 0x6($s2)
.L801B6E7C:
    addiu $s0, $s0, -0x38
    slti $v0, $s0, 0x10
    beq $v0, $zero, .L801B6F00
     sll $v0, $s0, 12
    bgez $v0, .L801B6E9C
     sra $s0, $v0, 4
    addiu $v0, $v0, 0xF
    sra $s0, $v0, 4
.L801B6E9C:
    addu $a0, $s0, $zero
    jal EaseKnightsShare
     ori $a1, $zero, 0x1FF
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1FF
    jal EaseKnightsShare
     sh $v0, 0xBAA($s1)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1FF
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    jal EaseKnightsShare
     sh $v0, 0xBA6($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x1B58
    j .L801B6F0C
     sh $v1, 0x6($s2)
.L801B6F00:
    addiu $v0, $zero, -0x1
    j .L801B6F80
     sh $v0, 0x0($s2)
.L801B6F0C:
    lui $a0, %hi(knight2_work)
    lw $a0, %lo(knight2_work)($a0)
    ori $v0, $zero, 0x380
    addiu $a1, $a0, 0x8
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x800
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    addiu $a1, $s2, 0x4
    lui $a0, %hi(knight2_work)
    lw $a0, %lo(knight2_work)($a0)
    addiu $a2, $s1, 0x2C
    jal ApplyMatrixSV
     addiu $a0, $a0, 0x8
    addu $a0, $s1, $zero
    lhu $v0, 0x2C($s1)
    lhu $v1, 0x30($a0)
    sh $v0, 0x2C($a0)
    lhu $v0, 0x2E($a0)
    addiu $v1, $v1, 0x2710
    sh $v1, 0x30($a0)
    addiu $v0, $v0, -0x1F4
    jal AdvanceKnight
     sh $v0, 0x2E($a0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B6F80:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B7C28 ShowKnight4Hit
# WHAT IT DOES: Starts the model that swells up where the fourth knight hits a target.
# HOW: The model appears at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight4Hit, "ax", @progbits
.globl ShowKnight4Hit
ShowKnight4Hit:
    addiu $sp, $sp, -0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x18($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addiu $a2, $sp, 0x10
    lui $a0, %hi(knight4_hit_model)
    addiu $a0, $a0, %lo(knight4_hit_model)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B7C84 RunKnight4
# WHAT IT DOES: Moves the fourth knight: it comes round in half a circle and then rushes straight through the targets.
# HOW: For 24 frames it grows and gets its colours on its way round, for six it waits, and for 54 it moves along a line to the
#      other side. A fade for the last thirty frames is worked out but not used. It hits in frame 52.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight4, "ax", @progbits
.globl RunKnight4
RunKnight4:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lw $s1, 0x14($s2)
    beq $v0, $zero, .L801B7CD0
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B7CE0
     nop
.L801B7CD0:
    lui $a2, %hi(knight4_trail)
    addiu $a2, $a2, %lo(knight4_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x54
.L801B7CE0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7FF8
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x34
    bne $v1, $v0, .L801B7D40
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(ShowKnight4Hit)
    addiu $a3, $a3, %lo(ShowKnight4Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B7D40:
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0x18
    beq $v0, $zero, .L801B7DD4
     nop
    bne $s0, $zero, .L801B7D78
     lui $v1, 0x2AAA
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s1)
    addiu $v0, $zero, -0x3E8
    sh $v0, 0x26($s1)
    ori $v0, $zero, 0x2710
    sh $zero, 0x24($s1)
    sh $v0, 0x28($s1)
.L801B7D78:
    ori $v1, $v1, 0xAAAB
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3D0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    ori $v0, $zero, 0xBB8
    lui $at, %hi(knight4_distance)
    sw $v0, %lo(knight4_distance)($at)
    sll $v0, $a0, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $at, %hi(knight4_angle)
    sw $v0, %lo(knight4_angle)($at)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sh $a0, 0xBA6($s1)
    j .L801B7F14
     sh $v0, 0xBAA($s1)
.L801B7DD4:
    addiu $s0, $s0, -0x18
    slti $v0, $s0, 0x6
    beq $v0, $zero, .L801B7E18
     nop
    bne $s0, $zero, .L801B7DFC
     addiu $v0, $zero, -0x800
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
    addiu $v0, $zero, -0x800
.L801B7DFC:
    lui $at, %hi(knight4_angle)
    sw $v0, %lo(knight4_angle)($at)
    ori $v0, $zero, 0xBB8
    lui $at, %hi(knight4_distance)
    sw $v0, %lo(knight4_distance)($at)
    j .L801B7F14
     nop
.L801B7E18:
    addiu $s0, $s0, -0x6
    slti $v0, $s0, 0x36
    beq $v0, $zero, .L801B7F08
     nop
    bne $s0, $zero, .L801B7E64
     addiu $a1, $zero, -0x3D0
    lhu $v0, 0x2C($s1)
    ori $v1, $zero, 0x2
    sh $v1, 0xBA8($s1)
    lhu $v1, 0x2E($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x24($s1)
    addiu $v0, $zero, -0x3E8
    subu $v0, $v0, $v1
    lhu $v1, 0x30($s1)
    sh $v0, 0x26($s1)
    ori $v0, $zero, 0x2710
    subu $v0, $v0, $v1
    sh $v0, 0x28($s1)
.L801B7E64:
    lui $v1, 0x4BDA
    ori $v1, $v1, 0x12F7
    sll $v0, $s0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    addiu $v0, $zero, -0x800
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    lui $at, %hi(knight4_angle)
    sw $v0, %lo(knight4_angle)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xBB8
    lui $at, %hi(knight4_distance)
    sw $v0, %lo(knight4_distance)($at)
    slti $v0, $s0, 0x19
    bne $v0, $zero, .L801B7F14
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    addiu $v1, $s0, -0x18
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v1
    sra $a0, $a0, 4
    sra $v1, $v1, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v1
    j .L801B7F14
     nop
.L801B7F08:
    addiu $v0, $zero, -0x1
    j .L801B7FF8
     sh $v0, 0x0($s2)
.L801B7F14:
    lui $a0, %hi(knight4_work)
    lw $a0, %lo(knight4_work)($a0)
    addiu $v0, $zero, -0x480
    addiu $a1, $a0, 0x8
    sh $zero, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    lui $a0, %hi(knight4_angle)
    lw $a0, %lo(knight4_angle)($a0)
    jal rcos
     nop
    lui $v1, %hi(knight4_distance)
    lw $v1, %lo(knight4_distance)($v1)
    nop
    mult $v0, $v1
    lui $a0, %hi(knight4_angle)
    lw $a0, %lo(knight4_angle)($a0)
    lui $v1, %hi(knight4_work)
    lw $v1, %lo(knight4_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    lui $v1, %hi(knight4_distance)
    lw $v1, %lo(knight4_distance)($v1)
    nop
    mult $v0, $v1
    lui $a1, %hi(knight4_work)
    lw $a1, %lo(knight4_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $zero, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    lui $v1, %hi(knight4_work)
    lw $v1, %lo(knight4_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, -0x3E8
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x2710
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B7FF8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B8014 ShowKnight5Hit
# WHAT IT DOES: Starts the model that swells up where the fifth knight hits a target.
# HOW: The model appears at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight5Hit, "ax", @progbits
.globl ShowKnight5Hit
ShowKnight5Hit:
    addiu $sp, $sp, -0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x18($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addiu $a2, $sp, 0x10
    lui $a0, %hi(knight5_hit_model)
    addiu $a0, $a0, %lo(knight5_hit_model)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B8070 RunKnight5
# WHAT IT DOES: Moves the fifth knight: it comes up from below and flies forward through the targets.
# HOW: For 15 frames it rises, grows and gets its colours. For 41 it goes from 8000 to 20000 before the middle, and shrinks and
#      fades in the last 15 of them. It hits in frame 35.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight5, "ax", @progbits
.globl RunKnight5
RunKnight5:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lw $s1, 0x14($s2)
    beq $v0, $zero, .L801B80BC
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B80CC
     nop
.L801B80BC:
    lui $a2, %hi(knight5_trail)
    addiu $a2, $a2, %lo(knight5_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x38
.L801B80CC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B8300
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B812C
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(ShowKnight5Hit)
    addiu $a3, $a3, %lo(ShowKnight5Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B812C:
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B81DC
     nop
    bne $s0, $zero, .L801B8150
     sll $v1, $s0, 12
    ori $v0, $zero, 0x800
    sh $v0, 0x26($s1)
.L801B8150:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $v1, $v0
    addiu $a1, $zero, -0x1FF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1FF
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    jal EaseKnightsShare
     sh $v0, 0xBAA($s1)
    addu $a0, $v0, $zero
    ori $v0, $zero, 0x7D0
    sh $v0, 0x2C($s1)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1388
    sh $v0, 0x2E($s1)
    ori $v0, $zero, 0x1F40
    j .L801B82E8
     sh $v0, 0x30($s1)
.L801B81DC:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x29
    beq $v0, $zero, .L801B82DC
     lui $v1, 0x63E7
    ori $v1, $v1, 0x63F
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v0, $v1, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x7D0
    sh $v0, 0x2C($s1)
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    sll $v1, $v1, 5
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x1F40
    sh $v0, 0x2E($s1)
    slti $v0, $s0, 0x1A
    beq $v0, $zero, .L801B828C
     sh $v1, 0x30($s1)
    bne $s0, $zero, .L801B82E8
     ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B82E8
     sh $zero, 0xBAA($s1)
.L801B828C:
    addiu $s0, $s0, -0x1A
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v0, $a0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B82E8
     sh $a0, 0xBAA($s1)
.L801B82DC:
    addiu $v0, $zero, -0x1
    j .L801B8300
     sh $v0, 0x0($s2)
.L801B82E8:
    jal AdvanceKnight
     addu $a0, $s1, $zero
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B8300:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B831C ShowKnight6Hit
# WHAT IT DOES: Starts the two models that swell up where the sixth knight hits a target.
# HOW: Both models appear at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight6Hit, "ax", @progbits
.globl ShowKnight6Hit
ShowKnight6Hit:
    addiu $sp, $sp, -0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x18($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addiu $a2, $sp, 0x10
    lui $a0, %hi(knight6_hit_model_a)
    addiu $a0, $a0, %lo(knight6_hit_model_a)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lui $a0, %hi(knight6_hit_model_b)
    addiu $a0, $a0, %lo(knight6_hit_model_b)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B8388 RunKnight6
# WHAT IT DOES: Moves the sixth knight: it runs past the targets along a line.
# HOW: It goes from 2000 behind the middle of its way to 12000 before it within 48 frames, on a line that lies a little aslant. In
#      the last 14 it shrinks and fades. It hits in frame 14.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight6, "ax", @progbits
.globl RunKnight6
RunKnight6:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lw $s1, 0x14($s2)
    beq $v0, $zero, .L801B83D4
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B83E4
     nop
.L801B83D4:
    lui $a2, %hi(knight6_trail)
    addiu $a2, $a2, %lo(knight6_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x30
.L801B83E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B85DC
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B8444
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(ShowKnight6Hit)
    addiu $a3, $a3, %lo(ShowKnight6Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B8444:
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x7
    beq $v0, $zero, .L801B846C
     nop
    bne $a0, $zero, .L801B8500
     lui $v1, 0x2AAA
    ori $v0, $zero, 0x900
    j .L801B8500
     sh $v0, 0x26($s1)
.L801B846C:
    addiu $a0, $a0, -0x7
    slti $v0, $a0, 0x1B
    beq $v0, $zero, .L801B8494
     nop
    bne $a0, $zero, .L801B8500
     lui $v1, 0x2AAA
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B8500
     sh $zero, 0xBAA($s1)
.L801B8494:
    addiu $a0, $a0, -0x1B
    slti $v0, $a0, 0xE
    bne $v0, $zero, .L801B84B0
     lui $v1, 0x9249
    addiu $v0, $zero, -0x1
    j .L801B85DC
     sh $v0, 0x0($s2)
.L801B84B0:
    ori $v1, $v1, 0x2493
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $s0, $v0, $zero
    sll $v0, $s0, 8
    subu $v0, $v0, $s0
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    sh $s0, 0xBAA($s1)
    lui $v1, 0x2AAA
.L801B8500:
    lh $v0, 0x2($s2)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1C0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $s0, $v0, $zero
    lui $a0, %hi(knight6_work)
    lw $a0, %lo(knight6_work)($a0)
    ori $v0, $zero, 0x100
    addiu $a1, $a0, 0x8
    sh $v0, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    sll $v1, $s0, 5
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    lui $a1, %hi(knight6_work)
    lw $a1, %lo(knight6_work)($a1)
    addiu $v0, $v0, -0x7D0
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $zero, 0x2($a1)
    sh $zero, 0x0($a1)
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $v1, %hi(knight6_work)
    lw $v1, %lo(knight6_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x5DC
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x2710
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B85DC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
