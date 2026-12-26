# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_southern 801B008C DrawSouthernCrossHit
# WHAT IT DOES: Draws one light that shows where the Southern Cross hits.
# HOW: There are six kinds, each with its own pictures. The first is drawn at its own size, the others twice as large.
# Entry: nothing; the running draw task is the light. Exit: the packet pointer moves on.
.section .text.DrawSouthernCrossHit, "ax", @progbits
.globl DrawSouthernCrossHit
DrawSouthernCrossHit:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x16($s0)
    nop
    bne $v0, $zero, .L801B00CC
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x1000
.L801B00CC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801CC238)
    addiu $v1, $v1, %lo(D_801CC238)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(southern_cross_hit_animations)
    addiu $at, $at, %lo(southern_cross_hit_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(southern_cross_hit_animations)
    addiu $s1, $s1, %lo(southern_cross_hit_animations)
    bne $v0, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0174
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0174:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_southern 801B06FC RunSouthernCross
# WHAT IT DOES: Runs the Southern Cross: starts everything that is seen of it, each in its frame.
# HOW: For 30 frames two stars in each, one for each way round; from frame 15 on a large star in every second frame as well. All fall from 4000
#      above the middle of the targets, at any distance up to 4000 from it. In frames 21 to 59 a small light at each target. All targets are hit in
#      frame 70, and in frames 69 and 72 two large lights burst at each. In frame 80 the stage gets its light back and the task ends.
# Entry: nothing; the running task counts the frames. Exit: new tasks.
.section .text.RunSouthernCross, "ax", @progbits
.globl RunSouthernCross
RunSouthernCross:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0DFC
     addu $s6, $v0, $v1
    lhu $v0, 0x2($s6)
    nop
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0820
     nop
    addu $s3, $zero, $zero
    lui $s0, %hi(southern_cross_centre)
    addiu $s0, $s0, %lo(southern_cross_centre)
.L801B076C:
    lui $a0, %hi(DrawSouthernCrossStar)
    addiu $a0, $a0, %lo(DrawSouthernCrossStar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lhu $v1, 0x0($s0)
    addiu $v0, $zero, -0xFA0
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x4($s0)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B07BC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B07BC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x14($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    sh $s3, 0x16($s1)
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B076C
     sh $v0, 0x18($s1)
.L801B0820:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0xF
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B08F8
     nop
    lhu $v0, 0x2($s6)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B08F8
     nop
    lui $a0, %hi(DrawSouthernCrossBigStar)
    addiu $a0, $a0, %lo(DrawSouthernCrossBigStar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $v1, %hi(southern_cross_centre)
    lhu $v1, %lo(southern_cross_centre)($v1)
    addiu $v0, $zero, -0xFA0
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lui $v0, %hi(D_801E429C)
    lhu $v0, %lo(D_801E429C)($v0)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08A4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B08A4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x14($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x18($s1)
    andi $v0, $v0, 0x1
    sh $v0, 0x16($s1)
.L801B08F8:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x15
    sltiu $v0, $v0, 0x27
    beq $v0, $zero, .L801B0A78
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B091C:
    lui $v1, %hi(southern_cross_targets)
    lh $v1, %lo(southern_cross_targets)($v1)
    sll $v0, $s3, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0A60
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawSouthernCrossHit)
    addiu $a0, $a0, %lo(DrawSouthernCrossHit)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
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
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s2
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s2
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    sh $zero, 0x16($s1)
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    addiu $v0, $s3, 0x1
.L801B0A60:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B091C
     nop
.L801B0A78:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B0ADC
     nop
    addu $s3, $zero, $zero
.L801B0A8C:
    lui $v1, %hi(southern_cross_targets)
    lh $v1, %lo(southern_cross_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0AB8
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B0AB8:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0A8C
     ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0ADC:
    lhu $a0, 0x2($s6)
    nop
    addiu $v0, $a0, -0x43
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0DCC
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0DCC
     nop
    addu $s3, $zero, $zero
    lui $fp, %hi(DrawSouthernCrossHit)
    addiu $fp, $fp, %lo(DrawSouthernCrossHit)
    lui $s7, %hi(drawTasks)
    addiu $s7, $s7, %lo(drawTasks)
    lui $s5, 0x5D9F
    ori $s5, $s5, 0x7391
    lui $s4, 0x1B4E
    ori $s4, $s4, 0x81B5
.L801B0B4C:
    lui $v1, %hi(southern_cross_targets)
    lh $v1, %lo(southern_cross_targets)($v1)
    sll $v0, $s3, 16
    sra $s2, $v0, 16
    srav $v1, $v1, $s2
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0DB4
     addiu $v0, $s3, 0x1
    jal StartDrawTask
     addu $a0, $fp, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s7
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x2BC
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s5
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x2BC
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s5
    addu $a0, $fp, $zero
    lhu $a2, 0x8($s1)
    ori $v1, $zero, 0x5
    sh $v1, 0x16($s1)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x2BC
    mfhi $a1
    sra $a1, $a1, 9
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal StartDrawTask
     sh $a2, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s7
    addu $a0, $s2, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s4
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s4
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s4
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DA0
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0DA0:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1
    sh $v0, 0x16($s1)
    addiu $v0, $s3, 0x1
.L801B0DB4:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0B4C
     nop
.L801B0DCC:
    lhu $v0, 0x2($s6)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DFC
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0DFC:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
