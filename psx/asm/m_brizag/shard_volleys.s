# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B210C RunIce3Shards
# WHAT IT DOES: Sends six volleys of six shards at the target and then puts the block of ice in their place.
# HOW: Tables give the frame of each volley, how long it flies, and the turn of every shard and volley. The screen goes white at frame 24 for the
#      change. At 26 the block starts, the kind that bursts when the ribbons came first, and the task ends. Alone it also darkens the stage.
# Entry: nothing; the running task holds place, size and whether the ribbons came first. Exit: the colour and the darkness of the stage.
.section .text.RunIce3Shards, "ax", @progbits
.globl RunIce3Shards
RunIce3Shards:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B251C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s3, 0x1A($s1)
    lh $v1, 0x2($s1)
    sll $a0, $s3, 1
    lui $at, %hi(ice3_volley_frames)
    addiu $at, $at, %lo(ice3_volley_frames)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B23F0
     ori $v0, $zero, 0x18
    slti $v0, $s3, 0x6
    beq $v0, $zero, .L801B23F0
     ori $v0, $zero, 0x18
    lh $v1, 0x10($s1)
    nop
    slti $v0, $v1, 0x3E9
    bne $v0, $zero, .L801B21A4
     addu $s2, $zero, $zero
    ori $v1, $zero, 0x3E8
.L801B21A4:
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $v0, %hi(ice3_volley_flight_frames)
    addiu $v0, $v0, %lo(ice3_volley_flight_frames)
    addu $s4, $a0, $zero
    addu $s5, $s4, $v0
    lui $v0, %hi(ice3_volley_turns_x)
    addiu $v0, $v0, %lo(ice3_volley_turns_x)
    addu $s7, $s4, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    subu $s6, $v0, $v1
    slti $v0, $s3, 0x3
.L801B21E4:
    beq $v0, $zero, .L801B229C
     nop
    lui $a0, %hi(RunIce3Shard)
    addiu $a0, $a0, %lo(RunIce3Shard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA0
    sh $v0, 0x14($s0)
    andi $v0, $v0, 0x3
    lhu $a0, 0x0($s5)
    lh $v1, 0x14($s0)
    addu $a0, $a0, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2274
     nop
    break 7
.L801B2274:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B228C
     lui $at, 0x8000
    bne $v1, $at, .L801B228C
     nop
    break 6
.L801B228C:
    mflo $v1
    sh $a0, 0x18($s0)
    j .L801B2360
     sh $v1, 0x16($s0)
.L801B229C:
    lui $a0, %hi(RunIce3StuckShard)
    addiu $a0, $a0, %lo(RunIce3StuckShard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA0
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    sh $v0, 0x14($s0)
    lh $v1, 0x0($s5)
    andi $v0, $v0, 0x3
    addu $v1, $v1, $v0
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B2320
     nop
    break 7
.L801B2320:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2338
     lui $at, 0x8000
    bne $a0, $at, .L801B2338
     nop
    break 6
.L801B2338:
    mflo $a0
    nop
    sh $a0, 0x16($s0)
    lui $at, %hi(ice3_volley_frames)
    addiu $at, $at, %lo(ice3_volley_frames)
    addu $at, $at, $s4
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x18
    subu $v0, $v0, $v1
    sh $v0, 0x18($s0)
.L801B2360:
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sll $a0, $s2, 1
    lui $at, %hi(ice3_shard_turns_x)
    addiu $at, $at, %lo(ice3_shard_turns_x)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lhu $v1, 0x0($s7)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lui $at, %hi(ice3_shard_turns_y)
    addiu $at, $at, %lo(ice3_shard_turns_y)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(ice3_volley_turns_y)
    addiu $at, $at, %lo(ice3_volley_turns_y)
    addu $at, $at, $s4
    lhu $v1, 0x0($at)
    addiu $s2, $s2, 0x1
    sh $s6, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801B21E4
     slti $v0, $s3, 0x3
    addiu $s3, $s3, 0x1
    sh $s3, 0x1A($s1)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x18
.L801B23F0:
    bne $v1, $v0, .L801B2408
     ori $v0, $zero, 0x1A
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B249C
     nop
.L801B2408:
    bne $v1, $v0, .L801B249C
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x4
    lh $v0, 0x18($s1)
    lui $a0, %hi(RunIce3Melt)
    addiu $a0, $a0, %lo(RunIce3Melt)
    beq $v0, $zero, .L801B2434
     nop
    lui $a0, %hi(RunIce3Burst)
    addiu $a0, $a0, %lo(RunIce3Burst)
.L801B2434:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x1062
    lh $v1, 0x10($s1)
    ori $v0, $v0, 0x4DD3
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B249C:
    lh $v0, 0x18($s1)
    nop
    bne $v0, $zero, .L801B250C
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B2504
     ori $v0, $zero, 0x800
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    j .L801B250C
     nop
.L801B2504:
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
.L801B250C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B251C:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
