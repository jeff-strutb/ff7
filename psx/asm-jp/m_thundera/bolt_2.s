# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundera 801B0020 DrawBolt2Ring
# WHAT IT DOES: Draws one ring on the ground.
# HOW: A model that lies flat. It grows less in each frame and gets darker, for eight frames.
# Entry: nothing; the running task holds the place, the size and its growth. Exit: the packet pointer moves on.
.section .text.DrawBolt2Ring, "ax", @progbits
.globl DrawBolt2Ring
DrawBolt2Ring:
    addiu $sp, $sp, -0x40
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    addiu $a1, $sp, 0x10
    sh $v0, 0x1E($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s1)
    addu $a2, $a1, $zero
    sh $zero, 0x20($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x16($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    subu $v0, $zero, $v0
    sh $v0, 0x1A($sp)
    lh $v0, 0x4($s1)
    ori $s0, $zero, 0x80
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    sll $v1, $v1, 4
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    subu $s0, $s0, $v1
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $v0, %hi(bolt_2_ring_model)
    addiu $v0, $v0, %lo(bolt_2_ring_model)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_2_packet_pointer)
    lw $a3, %lo(bolt_2_packet_pointer)($a3)
    ori $s2, $zero, 0x8
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $s2, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $s0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_2_packet_pointer)
    sw $v0, %lo(bolt_2_packet_pointer)($at)
    bne $v1, $zero, .L801B0184
     nop
    lhu $v0, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a0, 0x10($s1)
    addu $v0, $v0, $v1
    sll $v1, $a0, 16
    sra $v1, $v1, 18
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    subu $a0, $a0, $v1
    sh $a0, 0x10($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s2, .L801B0184
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0184:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_thundera 801B01A0 DrawBolt2Flash
# WHAT IT DOES: Draws the first stroke of lightning, a flash that goes out in four frames.
# HOW: The first picture of an animated sprite, darker in each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt2Flash, "ax", @progbits
.globl DrawBolt2Flash
DrawBolt2Flash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(bolt_2_flash_animation)
    addiu $v0, $v0, %lo(bolt_2_flash_animation)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    sll $v1, $v1, 5
    addu $s0, $v1, $v0
    lbu $v0, 0x2($s0)
    ori $v1, $zero, 0x2C
    lui $at, %hi(D_1F800007)
    sb $v1, %lo(D_1F800007)($at)
    sll $v0, $v0, 6
    nor $v0, $zero, $v0
    lui $at, %hi(D_1F800006)
    sb $v0, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800005)
    sb $v0, %lo(D_1F800005)($at)
    lui $at, %hi(D_1F800004)
    sb $v0, %lo(D_1F800004)($at)
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_2_packet_pointer)
    lw $a3, %lo(bolt_2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_2_packet_pointer)
    sw $v0, %lo(bolt_2_packet_pointer)($at)
    bne $v1, $zero, .L801B0278
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0278
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0278:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_thundera 801B028C DrawBolt2BodySparks
# WHAT IT DOES: Draws the lightning that runs over the target's body.
# HOW: An animated sprite at three times its size. Each picture stays for two frames. It ends after 16 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt2BodySparks, "ax", @progbits
.globl DrawBolt2BodySparks
DrawBolt2BodySparks:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C90C4)
    addiu $v1, $v1, %lo(D_801C90C4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(bolt_2_packet_pointer)
    lw $a3, %lo(bolt_2_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_2_packet_pointer)
    sw $v0, %lo(bolt_2_packet_pointer)($at)
    bne $v1, $zero, .L801B0334
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0334
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0334:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_thundera 801B0348 DrawBolt2Spark
# WHAT IT DOES: Draws one spark.
# HOW: One of two animated sprites, for eight frames. Only its place goes through the camera's matrix, so it faces the camera. Two bits say whether
#      it is turned round.
# Entry: nothing; the running task holds the place and those bits. Exit: the packet pointer moves on.
.section .text.DrawBolt2Spark, "ax", @progbits
.globl DrawBolt2Spark
DrawBolt2Spark:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $a1, %hi(D_801C90DC)
    addiu $a1, $a1, %lo(D_801C90DC)
    jal RotTrans
     addiu $a2, $sp, 0x10
    lh $v0, 0x14($s1)
    lui $v1, %hi(D_801C90E4)
    lw $v1, %lo(D_801C90E4)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801C90E4)
    sw $v0, %lo(D_801C90E4)($at)
    lhu $v0, 0x12($s1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B03D8
     lui $s2, %hi(D_1F800000)
    j .L801B03DC
     addiu $v0, $zero, -0x2000
.L801B03D8:
    ori $v0, $zero, 0x2000
.L801B03DC:
    lui $at, %hi(bolt_2_spark_matrix)
    sh $v0, %lo(bolt_2_spark_matrix)($at)
    lhu $v0, 0x12($s1)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L801B03FC
     addiu $v0, $zero, -0x2000
    ori $v0, $zero, 0x2000
.L801B03FC:
    lui $at, %hi(D_801C90D0)
    sh $v0, %lo(D_801C90D0)($at)
    lui $s0, %hi(bolt_2_spark_matrix)
    addiu $s0, $s0, %lo(bolt_2_spark_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x12($s1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B0440
     nop
    lui $v0, %hi(bolt_2_spark_animation_1)
    addiu $v0, $v0, %lo(bolt_2_spark_animation_1)
    j .L801B044C
     sw $v0, %lo(D_1F800000)($s2)
.L801B0440:
    lui $v0, %hi(bolt_2_spark_animation_2)
    addiu $v0, $v0, %lo(bolt_2_spark_animation_2)
    sw $v0, %lo(D_1F800000)($s2)
.L801B044C:
    lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    sw $v0, 0x4($a0)
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_2_packet_pointer)
    lw $a3, %lo(bolt_2_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x8($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_2_packet_pointer)
    sw $v0, %lo(bolt_2_packet_pointer)($at)
    bne $v1, $zero, .L801B04BC
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04BC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_thundera 801B04D8 RunBolt2
# WHAT IT DOES: Runs Bolt 2 on one target frame by frame.
# HOW: Frame 1 starts the flash under the target and tells the battle of the hit. Every second frame up to frame 20 starts a ring on the ground, up
#      to 1000 away. Frame 8 starts the lightning on the body, and each of the first 16 frames a spark up to 500 from the middle. The task ends at
#      21.
# Entry: nothing; the running task holds the target, its middle and how far in front of it to draw. Exit: the tasks it starts.
.section .text.RunBolt2, "ax", @progbits
.globl RunBolt2
RunBolt2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B07D4
     addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0574
     nop
    lui $a0, %hi(DrawBolt2Flash)
    addiu $a0, $a0, %lo(DrawBolt2Flash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    sh $zero, 0x6($s1)
    lhu $v0, 0x14($s2)
    nop
    sh $v0, 0x14($s1)
    lh $a0, 0xC($s2)
    jal ShowTargetHit
     nop
.L801B0574:
    lhu $v1, 0x2($s2)
    nop
    sltiu $v0, $v1, 0x15
    beq $v0, $zero, .L801B0644
     andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B0644
     nop
    lui $a0, %hi(DrawBolt2Ring)
    addiu $a0, $a0, %lo(DrawBolt2Ring)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s0
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x3E8
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    ori $v1, $zero, 0x1000
    sh $v1, 0xE($s1)
    ori $v1, $zero, 0x800
    sh $v1, 0x10($s1)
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
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x3E8
    sh $a1, 0x8($s1)
.L801B0644:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B06A0
     nop
    lui $a0, %hi(DrawBolt2BodySparks)
    addiu $a0, $a0, %lo(DrawBolt2BodySparks)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lhu $v0, 0x14($s2)
    nop
    sh $v0, 0x14($s1)
.L801B06A0:
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B07B0
     nop
    lui $a0, %hi(DrawBolt2Spark)
    addiu $a0, $a0, %lo(DrawBolt2Spark)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042BE0
     sh $a0, 0x6($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042BE0
     sh $a0, 0x8($s1)
    andi $v0, $v0, 0x7
    sh $v0, 0x12($s1)
    lhu $v0, 0x14($s2)
    nop
    sh $v0, 0x14($s1)
.L801B07B0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x15
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07D4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thundera 801B07F0 StartBolt2OnTarget
# WHAT IT DOES: Starts Bolt 2 on one target.
# HOW: The task takes the target's middle and is drawn in front of its body.
# Entry: the target's number. Exit: nothing.
.section .text.StartBolt2OnTarget, "ax", @progbits
.globl StartBolt2OnTarget
StartBolt2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunBolt2)
    addiu $a0, $a0, %lo(RunBolt2)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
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
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sh $s2, 0xC($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x14($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thundera 801B08F4 StartBolt2Tasks
# WHAT IT DOES: Starts the spell Bolt 2.
# HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the lightning at each target 2 frames apart, and
#      plays the sound from the targets' direction.
# Entry: the targets as bits, the number of the one that acts. Exit: nothing.
.section .text.StartBolt2Tasks, "ax", @progbits
.globl StartBolt2Tasks
StartBolt2Tasks:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(bolt_2_textures)
    addiu $a0, $a0, %lo(bolt_2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Bolt2PacketBufferTask)
    addiu $a0, $a0, %lo(Bolt2PacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartBolt2OnTarget)
    addiu $a3, $a3, %lo(StartBolt2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x2
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xC
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
