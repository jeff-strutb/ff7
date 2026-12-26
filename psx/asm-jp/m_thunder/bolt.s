# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder 801B0020 DrawBolt1Ring
# WHAT IT DOES: Draws the ring on the ground where the lightning strikes.
# HOW: A model that lies flat and grows by the same amount in each frame. It stays bright for eight frames and fades in eight more.
# Entry: nothing; the running task holds the place, the size and its growth. Exit: the packet pointer moves on.
.section .text.DrawBolt1Ring, "ax", @progbits
.globl DrawBolt1Ring
DrawBolt1Ring:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0068
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801C0E56)
    sh $v0, %lo(D_801C0E56)($at)
    j .L801B009C
     nop
.L801B0068:
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801B0090
     addiu $v1, $v1, -0x8
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C0E56)
    sh $v0, %lo(D_801C0E56)($at)
    j .L801B009C
     nop
.L801B0090:
    addiu $v0, $zero, -0x1
    j .L801B016C
     sh $v0, 0x0($s0)
.L801B009C:
    lhu $v0, 0x16($s0)
    lui $a1, %hi(bolt_ring_matrix)
    addiu $a1, $a1, %lo(bolt_ring_matrix)
    lui $at, %hi(D_801C0E3A)
    sh $v0, %lo(D_801C0E3A)($at)
    sh $v0, 0x0($a1)
    lhu $v0, 0x16($s0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(D_801C0E36)
    sh $v0, %lo(D_801C0E36)($at)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801C0E40)
    sw $v0, %lo(D_801C0E40)($at)
    lh $v0, 0x6($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C0E44)
    sw $v0, %lo(D_801C0E44)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801C0E48)
    sw $v0, %lo(D_801C0E48)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(bolt_ring_request)
    addiu $a0, $a0, %lo(bolt_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_packet_pointer)
    lw $a3, %lo(bolt_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_packet_pointer)
    sw $v0, %lo(bolt_packet_pointer)($at)
    bne $v1, $zero, .L801B016C
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x16($s0)
    lhu $a0, 0x18($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    sh $v1, 0x16($s0)
.L801B016C:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_thunder 801B0180 DrawBolt1Flash
# WHAT IT DOES: Draws the stroke of lightning.
# HOW: An animated sprite that faces the camera. Each picture stays for two frames. It ends after nine frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt1Flash, "ax", @progbits
.globl DrawBolt1Flash
DrawBolt1Flash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x1C($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C0E64)
    addiu $v1, $v1, %lo(D_801C0E64)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(bolt_packet_pointer)
    lw $a3, %lo(bolt_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_packet_pointer)
    sw $v0, %lo(bolt_packet_pointer)($at)
    bne $v1, $zero, .L801B0228
     ori $v1, $zero, 0x9
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0228
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0228:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_thunder 801B023C DrawBolt1Spark
# WHAT IT DOES: Draws one spark.
# HOW: An animated sprite that faces the camera, for eight frames. Two bits say whether it is turned round, so that the sparks do not look the same.
# Entry: nothing; the running task holds the place and those bits. Exit: the packet pointer moves on.
.section .text.DrawBolt1Spark, "ax", @progbits
.globl DrawBolt1Spark
DrawBolt1Spark:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a2, 0x1C($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    lhu $v1, 0x1A($s1)
    nop
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0298
     addu $s0, $v0, $zero
    lhu $v0, 0x0($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x0($s0)
.L801B0298:
    lhu $v0, 0x1A($s1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801B02BC
     nop
    lhu $v0, 0x8($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x8($s0)
.L801B02BC:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801C0E70)
    addiu $v1, $v1, %lo(D_801C0E70)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_packet_pointer)
    lw $a3, %lo(bolt_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_packet_pointer)
    sw $v0, %lo(bolt_packet_pointer)($at)
    bne $v1, $zero, .L801B0338
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0338
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0338:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thunder 801B0350 RunBolt1
# WHAT IT DOES: Runs Bolt on one target frame by frame.
# HOW: Frame 0 starts the stroke and the ring on the ground under the target and tells the battle of the hit. From frame 2 on a spark starts in each
#      frame, up to 500 from the target's middle. The task ends after 16 frames.
# Entry: nothing; the running task holds the target, its middle and how far in front of it to draw. Exit: the tasks it starts.
.section .text.RunBolt1, "ax", @progbits
.globl RunBolt1
RunBolt1:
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
    bne $v1, $zero, .L801B0588
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0460
     slti $v0, $v0, 0x2
    lui $a0, %hi(DrawBolt1Flash)
    addiu $a0, $a0, %lo(DrawBolt1Flash)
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
    lhu $v0, 0x1C($s2)
    nop
    sh $v0, 0x1C($s1)
    lh $a0, 0x14($s2)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0460
     slti $v0, $v0, 0x2
    lui $a0, %hi(DrawBolt1Ring)
    addiu $a0, $a0, %lo(DrawBolt1Ring)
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
    ori $v0, $zero, 0x1000
    sh $v0, 0x16($s1)
    ori $v0, $zero, 0x200
    sh $zero, 0x6($s1)
    sh $v0, 0x18($s1)
    lhu $v0, 0x1C($s2)
    nop
    sh $v0, 0x1C($s1)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2
.L801B0460:
    bne $v0, $zero, .L801B0564
     nop
    lui $a0, %hi(DrawBolt1Spark)
    addiu $a0, $a0, %lo(DrawBolt1Spark)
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
    andi $v0, $v0, 0x3
    sh $v0, 0x1A($s1)
    lhu $v0, 0x1C($s2)
    nop
    sh $v0, 0x1C($s1)
.L801B0564:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x10
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0588
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0588:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thunder 801B05A4 StartBolt1OnTarget
# WHAT IT DOES: Starts Bolt on one target.
# HOW: The task takes the target's middle and is drawn in front of its body. The sound comes from the target's direction.
# Entry: the target's number. Exit: nothing.
.section .text.StartBolt1OnTarget, "ax", @progbits
.globl StartBolt1OnTarget
StartBolt1OnTarget:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunBolt1)
    addiu $a0, $a0, %lo(RunBolt1)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    addiu $s3, $s1, 0x4
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s3, $zero
    sh $s2, 0x14($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a0, $s3, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x1C($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xB
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_thunder 801B06CC StartBolt1Targets
# WHAT IT DOES: Starts the spell Bolt.
# HOW: Loads the textures, starts the task that changes the packet buffers, and has the battle start the lightning at each target 2 frames apart.
# Entry: the targets as bits, the number of the one that acts. Exit: nothing.
.section .text.StartBolt1Targets, "ax", @progbits
.globl StartBolt1Targets
StartBolt1Targets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(bolt_textures)
    addiu $a0, $a0, %lo(bolt_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Bolt1PacketBufferTask)
    addiu $a0, $a0, %lo(Bolt1PacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBolt1OnTarget)
    addiu $a3, $a3, %lo(StartBolt1OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x2
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
