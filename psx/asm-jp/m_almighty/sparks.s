# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_almighty 801B0020 MoveRemedySparkle
# WHAT IT DOES: Draws one spark and moves it on.
# HOW: The frame's picture is a place in the texture, from a table. The way it goes is its turn put on a vector of its speed. The speed
#      falls by an eighth in each frame and the turn about z comes closer to -0x400. It lasts 17 frames.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.MoveRemedySparkle, "ax", @progbits
.globl MoveRemedySparkle
MoveRemedySparkle:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addu $a2, $zero, $zero
    lui $at, %hi(spark_picture_columns)
    addiu $at, $at, %lo(spark_picture_columns)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $s0, %hi(D_801B0578)
    addiu $s0, $s0, %lo(D_801B0578)
    sb $v0, 0x0($s0)
    lh $a1, 0x1A($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(spark_packet_pointer)
    lw $a3, %lo(spark_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(spark_packet_pointer)
    sw $v0, %lo(spark_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01A8
     lui $s0, %hi(D_1F800000)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B00E4
     addiu $a0, $s1, 0x10
    addiu $v0, $zero, -0x1
    j .L801B01A8
     sh $v0, 0x0($s1)
.L801B00E4:
    lui $a1, 0x1F80
    lhu $v0, 0x18($s1)
    ori $a1, $a1, 0x8
    lui $at, %hi(D_1F800002)
    sh $zero, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800000)($s0)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    lui $a1, 0x1F80
    jal ApplyMatrixSV
     lui $a2, 0x1F80
    lhu $v0, %lo(D_1F800000)($s0)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x18($s1)
    lhu $a2, 0x1C($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lui $v1, %hi(D_1F800002)
    lhu $v1, %lo(D_1F800002)($v1)
    lhu $v0, 0xA($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 20
    addu $v0, $v0, $v1
    sh $v0, 0xA($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    subu $a0, $a0, $v0
    lui $a1, %hi(D_1F800004)
    lhu $a1, %lo(D_1F800004)($a1)
    addiu $v0, $zero, -0x400
    sh $a0, 0x18($s1)
    lh $a0, 0x14($s1)
    lhu $v1, 0x10($s1)
    subu $v0, $v0, $a0
    sra $v0, $v0, 2
    addu $a0, $a0, $v0
    addu $v1, $v1, $a2
    sll $a1, $a1, 16
    lhu $v0, 0xC($s1)
    sra $a1, $a1, 20
    sh $a0, 0x14($s1)
    sh $v1, 0x10($s1)
    addu $v0, $v0, $a1
    sh $v0, 0xC($s1)
.L801B01A8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_almighty 801B01C0 ThrowRemedySparkles
# WHAT IT DOES: Sends out sparks from one target, then hits it.
# HOW: For ten frames it starts six sparks, or three when there are several targets. They are spread evenly round a
#      circle that starts at a random angle; speed, size and spin are random.
# Entry: nothing; the running task holds the target and its place. Exit: nothing.
.section .text.ThrowRemedySparkles, "ax", @progbits
.globl ThrowRemedySparkles
ThrowRemedySparkles:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B03C0
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B039C
     nop
    jal func_80042BE0
     addu $s1, $zero, $zero
    lui $a0, %hi(D_801B059A)
    addiu $a0, $a0, %lo(D_801B059A)
    lui $v1, %hi(sparks_per_frame)
    lw $v1, %lo(sparks_per_frame)($v1)
    andi $v0, $v0, 0xFFF
    blez $v1, .L801B03B0
     sh $v0, 0x0($a0)
    addiu $s4, $a0, -0x2
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B0244:
    lui $a0, %hi(MoveRemedySparkle)
    addiu $a0, $a0, %lo(MoveRemedySparkle)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s0)
    swr $v0, 0x8($s0)
    swl $v1, 0xF($s0)
    swr $v1, 0xC($s0)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B02A0
     sra $v0, $v0, 13
    addiu $v0, $v1, 0x1FFF
    sra $v0, $v0, 13
.L801B02A0:
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1A($s0)
    lwl $v0, 0x3($s4)
    lwr $v0, 0x0($s4)
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    swl $v0, 0x13($s0)
    swr $v0, 0x10($s0)
    swl $v1, 0x17($s0)
    swr $v1, 0x14($s0)
    jal func_80042BE0
     addiu $s1, $s1, 0x1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    sll $v0, $v0, 4
    jal func_80042BE0
     sh $v0, 0x18($s0)
    mult $v0, $s3
    mfhi $a0
    lui $a2, %hi(sparks_per_frame)
    lw $a2, %lo(sparks_per_frame)($a2)
    ori $a1, $zero, 0x1000
    div $zero, $a1, $a2
    bne $a2, $zero, .L801B0338
     nop
    break 7
.L801B0338:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0350
     lui $at, 0x8000
    bne $a1, $at, .L801B0350
     nop
    break 6
.L801B0350:
    mflo $a1
    sra $a0, $a0, 5
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    sh $v0, 0x1C($s0)
    lhu $v0, 0x2($s4)
    slt $a2, $s1, $a2
    addu $v0, $v0, $a1
    bne $a2, $zero, .L801B0244
     sh $v0, 0x2($s4)
    j .L801B03B0
     nop
.L801B039C:
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B03B0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B03C0:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_almighty 801B03E4 StartRemedyBurst
# WHAT IT DOES: Starts the effect at one target.
# HOW: The task takes the place of the target's middle bone, but on the ground. The sound comes from its side.
# Entry: the target. Exit: nothing.
.section .text.StartRemedyBurst, "ax", @progbits
.globl StartRemedyBurst
StartRemedyBurst:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowRemedySparkles)
    addiu $a0, $a0, %lo(ThrowRemedySparkles)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $s0, $s1, 0x8
    sh $a0, 0x4($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal GetSoundPan
     sh $zero, 0xA($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8B
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_almighty 801B04E8 StartRemedyTargets
# WHAT IT DOES: Starts the whole effect.
# HOW: A single target gets twice as many sparks. Up to three targets are done all at once, more of them
#      ten frames apart. No barrier stops it.
# Entry: the targets as bits, the action's number for the battle. Exit: the number of sparks for each frame.
.section .text.StartRemedyTargets, "ax", @progbits
.globl StartRemedyTargets
StartRemedyTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SparkPacketBufferTask)
    addiu $a0, $a0, %lo(SparkPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    ori $v0, $zero, 0x1
    bne $a2, $v0, .L801B0528
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x6
.L801B0528:
    lui $at, %hi(sparks_per_frame)
    sw $v0, %lo(sparks_per_frame)($at)
    addu $a0, $s0, $zero
    slti $a2, $a2, 0x4
    xori $a2, $a2, 0x1
    subu $a2, $zero, $a2
    addu $a1, $s1, $zero
    lui $a3, %hi(StartRemedyBurst)
    addiu $a3, $a3, %lo(StartRemedyBurst)
    jal ForEachTarget
     andi $a2, $a2, 0xA
    lui $at, %hi(barrier_targets)
    sh $zero, %lo(barrier_targets)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
