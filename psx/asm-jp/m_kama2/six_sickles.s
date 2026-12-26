# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kama2 801B0010 Kama2PacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
#      Nothing is known to call it directly. The request that DrawKama2Sickle starts from lies in front of it.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.Kama2PacketBufferTask, "ax", @progbits
.globl Kama2PacketBufferTask
Kama2PacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v1, 0x2($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 14
    lui $v1, %hi(kama2_packet_buffers)
    addiu $v1, $v1, %lo(kama2_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(kama2_packet_pointer)
    sw $v0, %lo(kama2_packet_pointer)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0074
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0074:
    jr $ra
     nop

# @routine m_kama2 801B0238 DrawKama2Sickle
# WHAT IT DOES: Draws one sickle on its way.
# HOW: It flies once round a circle through both actors in 35 frames, one way round or the other, and turns round itself by a quarter each frame.
#      The circle lies tilted by a random angle. The request starts as a copy of the one at the beginning of the program.
# Entry: nothing; the running task holds the circle's middle, turn (step) and radius (stepD), how far the sickle is (stepC) and its step (valueD).
#        Exit: the packet pointer moves on.
.section .text.DrawKama2Sickle, "ax", @progbits
.globl DrawKama2Sickle
DrawKama2Sickle:
    addiu $sp, $sp, -0x88
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    lui $a1, %hi(kama2_sickle_request)
    addiu $a1, $a1, %lo(kama2_sickle_request)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x50($sp)
    sw $v1, 0x54($sp)
    sw $a0, 0x58($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x5C($sp)
    lui $s0, 0xEA0E
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x16($s1)
    ori $s0, $s0, 0xA0EB
    sll $v0, $v0, 12
    mult $v0, $s0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    subu $a0, $a0, $v0
    jal rsin
     addiu $a0, $a0, 0x800
    lh $v1, 0x1A($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x68($sp)
    lh $v0, 0x16($s1)
    nop
    sll $v0, $v0, 12
    mult $v0, $s0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    subu $a0, $a0, $v0
    jal rcos
     addiu $a0, $a0, 0x800
    lh $v1, 0x1A($s1)
    nop
    mult $v0, $v1
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    sh $zero, 0x6A($sp)
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     sh $v0, 0x6C($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x68
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    sh $zero, 0x60($sp)
    lhu $v0, 0x2($s1)
    addiu $a0, $sp, 0x60
    sll $v0, $v0, 10
    sh $v0, 0x62($sp)
    lhu $v0, 0x10($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixZYX
     sh $v0, 0x64($sp)
    lh $a0, 0xE($s1)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $a1, %hi(kama2_sickle_scale)
    addiu $a1, $a1, %lo(kama2_sickle_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x30
    lh $v0, 0x68($sp)
    lh $v1, 0x6A($sp)
    lh $a3, 0x6C($sp)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x50
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kama2_packet_pointer)
    lw $a3, %lo(kama2_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kama2_packet_pointer)
    sw $v0, %lo(kama2_packet_pointer)($at)
    bne $v1, $zero, .L801B0454
     nop
    lhu $v1, 0x16($s1)
    lhu $a0, 0x18($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x16($s1)
    ori $v1, $zero, 0x23
    bne $v0, $v1, .L801B0454
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0454:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_kama2 801B046C RunKama2
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts six puffs near the attacker and six sickles, whose circles have their middle halfway between the two; every other one flies
#      the other way round. The frames 14 to 16 start two sparks each round the target. The hit comes in frame 17, when the sickles are there, and
#      frame 40 is the end.
# Entry: nothing; the running task holds the attacker's middle in place and the target's middle in step. Exit: nothing.
.section .text.RunKama2, "ax", @progbits
.globl RunKama2
RunKama2:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B08F0
     addu $s1, $v0, $a0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0710
     nop
    addu $s3, $zero, $zero
    addu $s4, $a0, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B04CC:
    lui $a0, %hi(DrawKama2Puff)
    addiu $a0, $a0, %lo(DrawKama2Puff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s0, $v0, $s4
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s0)
    mult $v0, $s2
    lui $a0, %hi(DrawKama2Sickle)
    addiu $a0, $a0, %lo(DrawKama2Sickle)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    lhu $a1, 0x8($s1)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x190
    jal StartEffectTask
     sh $a1, 0x8($s0)
    sll $v0, $v0, 5
    lh $v1, 0x4($s1)
    lh $a0, 0xC($s1)
    addu $s0, $v0, $s4
    addu $v1, $v1, $a0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x4($s0)
    lh $v0, 0x6($s1)
    lh $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x6($s0)
    lh $v0, 0x8($s1)
    lh $v1, 0x10($s1)
    sh $zero, 0xC($s0)
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    jal func_80042BE0
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B064C
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B064C:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    sh $v0, 0x10($s0)
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x28($sp)
    lhu $v1, 0xE($s1)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x2A($sp)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x2C($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    sra $v0, $v0, 1
    sh $v0, 0x1A($s0)
    andi $v0, $s3, 0x1
    bne $v0, $zero, .L801B06EC
     sh $zero, 0x16($s0)
    j .L801B06F0
     ori $v0, $zero, 0x1
.L801B06EC:
    addiu $v0, $zero, -0x1
.L801B06F0:
    sh $v0, 0x18($s0)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B04CC
     nop
.L801B0710:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B073C
     ori $a1, $zero, 0x9
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1800
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B073C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0xE
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B08CC
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B0760:
    lui $a0, %hi(DrawKama2Spark)
    addiu $a0, $a0, %lo(DrawKama2Spark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s1)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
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
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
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
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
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
     sh $a1, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0760
     sh $v0, 0x18($s0)
.L801B08CC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08F0:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_kama2 801B0914 StartKama2OnTarget
# WHAT IT DOES: Starts the six sickles at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKama2OnTarget, "ax", @progbits
.globl StartKama2OnTarget
StartKama2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKama2)
    addiu $a0, $a0, %lo(RunKama2)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
