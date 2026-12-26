# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B8D7C ShowKnight8Hit
# WHAT IT DOES: Starts the model that swells up where the eighth knight hits a target.
# HOW: It appears at the place that was noted for the target when the hit began.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight8Hit, "ax", @progbits
.globl ShowKnight8Hit
ShowKnight8Hit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 3
    lui $a1, %hi(knights_hit_places)
    addiu $a1, $a1, %lo(knights_hit_places)
    lui $a0, %hi(knight8_hit_model)
    addiu $a0, $a0, %lo(knight8_hit_model)
    jal StartKnightHitModel
     addu $a1, $v0, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B8DB0 RunKnight8Hit
# WHAT IT DOES: Runs the hit of the eighth knight: a model swells up at every target.
# HOW: Notes the middle of every target and starts the models, all in one frame.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnight8Hit, "ax", @progbits
.globl RunKnight8Hit
RunKnight8Hit:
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
    bne $a0, $zero, .L801B8E90
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B8E58
     addu $a1, $zero, $zero
    addu $s0, $zero, $zero
    lui $s2, %hi(knights_hit_places)
    addiu $s2, $s2, %lo(knights_hit_places)
    addu $s1, $zero, $zero
.L801B8E0C:
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B8E40
     addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addu $a2, $s2, $zero
.L801B8E40:
    addiu $s2, $s2, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B8E0C
     addiu $s1, $s1, 0xB9C
    addu $a1, $zero, $zero
.L801B8E58:
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    lui $a3, %hi(ShowKnight8Hit)
    addiu $a3, $a3, %lo(ShowKnight8Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    blez $v0, .L801B8E90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B8E90:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801B8EB0 RunKnight8
# WHAT IT DOES: Moves the eighth knight: it rushes along a line, in front of the camera.
# HOW: The line lies aslant. In 37 frames the knight goes 15000 along it, and grows and gets its colours in the first 12; in 14
#      more it goes on for 10000 and fades. The two trails begin in frame 5, and it hits in frame 26.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight8, "ax", @progbits
.globl RunKnight8
RunKnight8:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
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
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    lw $s1, 0x14($s3)
    beq $v0, $zero, .L801B8F08
     nop
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B8F18
     nop
.L801B8F08:
    lhu $v0, 0x0($s1)
    nop
    ori $v0, $v0, 0x1
    sh $v0, 0x0($s1)
.L801B8F18:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B8F4C
     addu $a0, $s1, $zero
    lui $a2, %hi(knight8_trail_a)
    addiu $a2, $a2, %lo(knight8_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x2E
    addu $a0, $s1, $zero
    lui $a2, %hi(knight8_trail_b)
    addiu $a2, $a2, %lo(knight8_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x2E
.L801B8F4C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B91A0
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B8FA0
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(RunKnight8Hit)
    addiu $a0, $a0, %lo(RunKnight8Hit)
    jal StartEffectTask
     nop
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B8FA0:
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x25
    beq $v0, $zero, .L801B907C
     lui $v0, 0xDD67
    ori $v0, $v0, 0xC8A7
    sll $s2, $s0, 12
    mult $s2, $v0
    addiu $a1, $zero, -0x3D0
    sra $s4, $s2, 31
    mfhi $a0
    addu $a0, $a0, $s2
    sra $a0, $a0, 5
    jal EaseKnightsShare
     subu $a0, $a0, $s4
    addu $a2, $v0, $zero
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s5, $v0, 0x2710
    slti $v0, $s0, 0xC
    beq $v0, $zero, .L801B9058
     nop
    bne $s0, $zero, .L801B9024
     addiu $a1, $zero, -0x1FF
    ori $v0, $zero, 0x200
    sh $v0, 0x24($s1)
.L801B9024:
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $s2, $v0
    mfhi $a0
    sra $a0, $a0, 1
    jal EaseKnightsShare
     subu $a0, $a0, $s4
    addu $a2, $v0, $zero
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a2
    sh $a2, 0xBA6($s1)
    j .L801B9118
     sh $v0, 0xBAA($s1)
.L801B9058:
    addiu $s0, $s0, -0xC
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B9118
     nop
    bne $s0, $zero, .L801B9118
     ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B9118
     sh $zero, 0xBAA($s1)
.L801B907C:
    addiu $s0, $s0, -0x25
    slti $v0, $s0, 0xE
    bne $v0, $zero, .L801B9098
     lui $v0, 0x9249
    addiu $v0, $zero, -0x1
    j .L801B91A0
     sh $v0, 0x0($s3)
.L801B9098:
    ori $v0, $v0, 0x2493
    sll $v1, $s0, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x1FF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3FF
    sll $v0, $a2, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    jal EaseKnightsShare
     sh $a2, 0xBAA($s1)
    addu $a2, $v0, $zero
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s5, $v0, -0x1388
.L801B9118:
    lui $a1, %hi(knight8_work)
    lw $a1, %lo(knight8_work)($a1)
    lui $a0, %hi(knight8_line_turn)
    addiu $a0, $a0, %lo(knight8_line_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $a1, %hi(knight8_work)
    lw $a1, %lo(knight8_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    addu $a2, $a1, $zero
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
    jal ApplyMatrixSV
     sh $s5, 0x4($a1)
    lui $v1, %hi(knight8_work)
    lw $v1, %lo(knight8_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, -0x1F4
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x2710
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B91A0:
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

# @routine m_knights 801B9DF0 ShowKnight10Hit
# WHAT IT DOES: Starts the model that swells up where the tenth knight hits a target.
# HOW: The model appears at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight10Hit, "ax", @progbits
.globl ShowKnight10Hit
ShowKnight10Hit:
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
    lui $a0, %hi(knight10_hit_model)
    addiu $a0, $a0, %lo(knight10_hit_model)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B9E4C RunKnight10
# WHAT IT DOES: Moves the tenth knight: it comes round, turns to the targets, and rushes through them.
# HOW: For 25 frames it grows and gets its colours on part of a circle, for ten it turns, and for 41 it moves straight on by 14000,
#      and fades in the last 15. It hits in frame 51.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight10, "ax", @progbits
.globl RunKnight10
RunKnight10:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    lw $s1, 0x14($s3)
    beq $v0, $zero, .L801B9EA0
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B9EC4
     nop
.L801B9EA0:
    lui $a2, %hi(knight10_trail_a)
    addiu $a2, $a2, %lo(knight10_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x4C
    addu $a0, $s1, $zero
    lui $a2, %hi(knight10_trail_b)
    addiu $a2, $a2, %lo(knight10_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x4C
.L801B9EC4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BA20C
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x33
    bne $v1, $v0, .L801B9F24
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(ShowKnight10Hit)
    addiu $a3, $a3, %lo(ShowKnight10Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801B9F24:
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B9FEC
     nop
    bne $s0, $zero, .L801B9F54
     sll $v1, $s0, 12
    addiu $v0, $zero, -0x400
    sh $v0, 0x24($s1)
    ori $v0, $zero, 0x800
    sh $zero, 0x26($s1)
    sh $v0, 0x28($s1)
.L801B9F54:
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    ori $a1, $zero, 0x2F0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addiu $s4, $v0, 0x200
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s2, $v0, 0x1388
    addu $a0, $s0, $zero
    jal EaseKnightsShare
     addiu $a1, $zero, -0x1FF
    addu $a0, $v0, $zero
    sll $v0, $a0, 9
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x8
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    j .L801BA134
     sh $v0, 0xBAA($s1)
.L801B9FEC:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801BA054
     nop
    bne $s0, $zero, .L801BA010
     lui $v1, 0x6666
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
.L801BA010:
    ori $v1, $v1, 0x6667
    sll $v0, $s0, 12
    mult $v0, $v1
    ori $s4, $zero, 0x800
    ori $s2, $zero, 0xFA0
    ori $a1, $zero, 0x2FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    sll $v0, $v0, 10
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x400
    j .L801BA134
     sh $v0, 0x24($s1)
.L801BA054:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x29
    beq $v0, $zero, .L801BA128
     nop
    bne $s0, $zero, .L801BA074
     lui $v1, 0x63E7
    addiu $v0, $zero, -0x800
    sh $v0, 0x24($s1)
.L801BA074:
    ori $v1, $v1, 0x63F
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x2F0
    ori $s4, $zero, 0x800
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s2, $v0, 0xFA0
    slti $v0, $s0, 0x1B
    bne $v0, $zero, .L801BA134
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    addiu $v0, $s0, -0x1A
    sll $v0, $v0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v0, $a0, 9
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801BA134
     sh $a0, 0xBAA($s1)
.L801BA128:
    addiu $v0, $zero, -0x1
    j .L801BA20C
     sh $v0, 0x0($s3)
.L801BA134:
    lui $a1, %hi(knight10_work)
    lw $a1, %lo(knight10_work)($a1)
    lui $a0, %hi(knight10_circle_turn)
    addiu $a0, $a0, %lo(knight10_circle_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    jal rcos
     addu $a0, $s4, $zero
    mult $v0, $s2
    addu $a0, $s4, $zero
    lui $v1, %hi(knight10_work)
    lw $v1, %lo(knight10_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    mult $v0, $s2
    lui $v1, %hi(knight10_work)
    lw $v1, %lo(knight10_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sh $zero, 0x4($v1)
    sw $v0, 0x10($v1)
    sw $v0, 0x8($v1)
    sw $v0, 0xC($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sh $v0, 0x2($v1)
    lui $a1, %hi(knight10_work)
    lw $a1, %lo(knight10_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $v1, %hi(knight10_work)
    lw $v1, %lo(knight10_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x2710
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801BA20C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801BA230 ShowKnight11Hit
# WHAT IT DOES: Starts the two models that swell up where the eleventh knight hits a target.
# HOW: Both models appear at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight11Hit, "ax", @progbits
.globl ShowKnight11Hit
ShowKnight11Hit:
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
    lui $a0, %hi(knight11_hit_model_a)
    addiu $a0, $a0, %lo(knight11_hit_model_a)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lui $a0, %hi(knight11_hit_model_b)
    addiu $a0, $a0, %lo(knight11_hit_model_b)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BA29C StartKnight11Hit
# WHAT IT DOES: Starts all models of the eleventh knight's hit.
# HOW: One appears at a place of its own, and two at every target.
# Entry: nothing. Exit: nothing.
.section .text.StartKnight11Hit, "ax", @progbits
.globl StartKnight11Hit
StartKnight11Hit:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(knight11_place_model)
    addiu $a0, $a0, %lo(knight11_place_model)
    lui $a1, %hi(knight11_model_place)
    addiu $a1, $a1, %lo(knight11_model_place)
    sw $ra, 0x10($sp)
    jal StartKnightHitModel
     nop
    addu $a1, $zero, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    lui $a3, %hi(ShowKnight11Hit)
    addiu $a3, $a3, %lo(ShowKnight11Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801BA2E8 RunKnight11
# WHAT IT DOES: Moves the eleventh knight: it rises from below, strikes, and goes up.
# HOW: For 18 frames it rises, grows and gets its colours, for 38 it stands, and for 16 it rises by 9000 and fades. It hits in
#      frame 56.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight11, "ax", @progbits
.globl RunKnight11
RunKnight11:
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
    beq $v0, $zero, .L801BA334
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801BA344
     nop
.L801BA334:
    lui $a2, %hi(knight11_trail)
    addiu $a2, $a2, %lo(knight11_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x48
.L801BA344:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BA57C
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x38
    bne $v1, $v0, .L801BA39C
     slti $v0, $v1, 0x12
    jal StartKnightSparks
     addu $a0, $s1, $zero
    jal StartKnight11Hit
     nop
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x12
.L801BA39C:
    beq $v0, $zero, .L801BA448
     lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $a1, $zero, 0x3D0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3D0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $v1, %hi(knight11_work)
    lw $v1, %lo(knight11_work)($v1)
    addiu $v0, $v0, 0x1388
    sh $v0, 0x2($v1)
    ori $v0, $zero, 0xBB8
    sh $zero, 0x0($v1)
    jal EaseKnightsShare
     sh $v0, 0x4($v1)
    addu $a2, $v0, $zero
    sll $v0, $a2, 9
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x8
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a2
    j .L801BA534
     sh $v0, 0xBAA($s1)
.L801BA448:
    addiu $v1, $v1, -0x12
    slti $v0, $v1, 0x26
    beq $v0, $zero, .L801BA488
     nop
    bne $v1, $zero, .L801BA468
     ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
.L801BA468:
    lui $v0, %hi(knight11_work)
    lw $v0, %lo(knight11_work)($v0)
    addiu $v1, $zero, -0x3E8
    sh $v1, 0x2($v0)
    ori $v1, $zero, 0xBB8
    sh $zero, 0x0($v0)
    j .L801BA534
     sh $v1, 0x4($v0)
.L801BA488:
    addiu $v1, $v1, -0x26
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801BA528
     sll $v0, $v1, 12
    bgez $v0, .L801BA4A8
     sra $s0, $v0, 4
    addiu $v0, $v0, 0xF
    sra $s0, $v0, 4
.L801BA4A8:
    addu $a0, $s0, $zero
    jal EaseKnightsShare
     addiu $a1, $zero, -0x3D0
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x3D0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a2, $v1, 4
    subu $a2, $a2, $v1
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $a3, %hi(knight11_work)
    lw $a3, %lo(knight11_work)($a3)
    addiu $v0, $v0, -0x3E8
    sh $v0, 0x2($a3)
    ori $v0, $zero, 0xBB8
    sh $zero, 0x0($a3)
    jal EaseKnightsShare
     sh $v0, 0x4($a3)
    addu $a2, $v0, $zero
    sll $v0, $a2, 9
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801BA534
     sh $a2, 0xBAA($s1)
.L801BA528:
    addiu $v0, $zero, -0x1
    j .L801BA57C
     sh $v0, 0x0($s2)
.L801BA534:
    lui $v1, %hi(knight11_work)
    lw $v1, %lo(knight11_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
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
.L801BA57C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BA598 ShowKnight12Hit
# WHAT IT DOES: Starts the two models that swell up where the twelfth knight hits a target.
# HOW: Both models appear at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight12Hit, "ax", @progbits
.globl ShowKnight12Hit
ShowKnight12Hit:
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
    lui $a0, %hi(knight12_hit_model_a)
    addiu $a0, $a0, %lo(knight12_hit_model_a)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lui $a0, %hi(knight12_hit_model_b)
    addiu $a0, $a0, %lo(knight12_hit_model_b)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BA604 RunKnight12
# WHAT IT DOES: Moves the twelfth knight: it comes round in half a circle and rushes through the targets.
# HOW: For thirty frames it grows and gets its colours on its way round while it turns upright, for 11 it stands, and for thirty it
#      moves straight on by 15000. It hits in frame 56.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight12, "ax", @progbits
.globl RunKnight12
RunKnight12:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    lw $s1, 0x14($s4)
    beq $v0, $zero, .L801BA658
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801BA668
     nop
.L801BA658:
    lui $a2, %hi(knight12_trail)
    addiu $a2, $a2, %lo(knight12_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x47
.L801BA668:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BA940
     nop
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x38
    bne $v1, $v0, .L801BA6C8
     nop
    jal StartKnightSparks
     addu $a0, $s1, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    addu $a1, $zero, $zero
    lui $a3, %hi(ShowKnight12Hit)
    addiu $a3, $a3, %lo(ShowKnight12Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(FlashKnightHit)
    addiu $a0, $a0, %lo(FlashKnightHit)
    jal StartEffectTask
     nop
    jal ShowKnightDamage
     nop
.L801BA6C8:
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801BA788
     nop
    bne $a0, $zero, .L801BA6FC
     sll $v1, $a0, 12
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s1)
    ori $v0, $zero, 0x3A98
    sh $zero, 0x24($s1)
    sh $zero, 0x26($s1)
    sh $v0, 0x28($s1)
.L801BA6FC:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $v1, $v0
    addiu $a1, $zero, -0x2F0
    ori $s2, $zero, 0x1388
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 11
    sra $s3, $v0, 12
    sll $v0, $a0, 10
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x2F0
    sh $v0, 0xA6C($s1)
    jal EaseKnightsShare
     sh $v0, 0xA68($s1)
    addu $a0, $v0, $zero
    sll $v0, $a0, 9
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x8
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    j .L801BA864
     sh $v0, 0xBAA($s1)
.L801BA788:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0xB
    beq $v0, $zero, .L801BA7EC
     nop
    bne $a0, $zero, .L801BA7E4
     ori $s3, $zero, 0x800
    ori $v0, $zero, 0x2
    sh $v0, 0xBA8($s1)
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    lhu $v0, 0x2C($s1)
    lhu $v1, 0x2E($s1)
    sh $zero, 0xA6C($s1)
    sh $zero, 0xA68($s1)
    sh $zero, 0xBAA($s1)
    subu $v1, $zero, $v1
    sh $v1, 0x26($s1)
    lhu $v1, 0x30($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x24($s1)
    ori $v0, $zero, 0x3A98
    subu $v0, $v0, $v1
    sh $v0, 0x28($s1)
.L801BA7E4:
    j .L801BA864
     ori $s2, $zero, 0x1388
.L801BA7EC:
    addiu $a0, $a0, -0xB
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801BA858
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3F0
    ori $s3, $zero, 0x800
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801BA864
     addiu $s2, $v0, 0x1388
.L801BA858:
    addiu $v0, $zero, -0x1
    j .L801BA940
     sh $v0, 0x0($s4)
.L801BA864:
    lui $a1, %hi(knight12_work)
    lw $a1, %lo(knight12_work)($a1)
    lui $a0, %hi(knight12_circle_turn)
    addiu $a0, $a0, %lo(knight12_circle_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    jal rcos
     addu $a0, $s3, $zero
    mult $v0, $s2
    addu $a0, $s3, $zero
    lui $v1, %hi(knight12_work)
    lw $v1, %lo(knight12_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    mult $v0, $s2
    lui $v1, %hi(knight12_work)
    lw $v1, %lo(knight12_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0x8($v1)
    ori $v0, $zero, 0x800
    sh $zero, 0x4($v1)
    sw $v0, 0xC($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sh $v0, 0x2($v1)
    lui $a1, %hi(knight12_work)
    lw $a1, %lo(knight12_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $v1, %hi(knight12_work)
    lw $v1, %lo(knight12_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x3A98
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801BA940:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
