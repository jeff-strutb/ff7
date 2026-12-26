# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kama 801B009C DrawKamaSpark
# WHAT IT DOES: Draws one spark at the target.
# HOW: One of five sprites that face the camera, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place, and in valueD which sprite it is. Exit: the packet pointer moves on.
.section .text.DrawKamaSpark, "ax", @progbits
.globl DrawKamaSpark
DrawKamaSpark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C928C)
    addiu $v1, $v1, %lo(D_801C928C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x18($s0)
    lui $a3, %hi(kama_packet_pointer)
    lw $a3, %lo(kama_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kama_spark_animations)
    addiu $at, $at, %lo(kama_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(kama_packet_pointer)
    sw $v0, %lo(kama_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(kama_spark_animations)
    addiu $s1, $s1, %lo(kama_spark_animations)
    bne $v0, $zero, .L801B0178
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0178
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0178:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kama 801B0190 DrawKamaPuff
# WHAT IT DOES: Draws one puff at the attacker.
# HOW: A sprite that faces the camera and rises by 50 a frame, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawKamaPuff, "ax", @progbits
.globl DrawKamaPuff
DrawKamaPuff:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1600
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C92AC)
    addiu $v1, $v1, %lo(D_801C92AC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kama_packet_pointer)
    lw $a3, %lo(kama_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kama_packet_pointer)
    sw $v0, %lo(kama_packet_pointer)($at)
    bne $v1, $zero, .L801B0244
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x32
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sh $v0, 0x6($s0)
    lui $v0, %hi(kama_puff_animation)
    lw $v0, %lo(kama_puff_animation)($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B0244
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0244:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kama 801B0258 DrawKamaSickle
# WHAT IT DOES: Draws the sickle on its way.
# HOW: It flies once round a circle through both actors in 35 frames and turns round itself by a quarter each frame. The circle lies tilted by a
#      random angle. The request starts as a copy of the one at the beginning of the program.
# Entry: nothing; the running task holds the circle's middle, turn (step) and radius (stepD), how far the sickle is (stepC) and its step (valueD).
#        Exit: the packet pointer moves on.
.section .text.DrawKamaSickle, "ax", @progbits
.globl DrawKamaSickle
DrawKamaSickle:
    addiu $sp, $sp, -0x88
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    lui $a1, %hi(kama_sickle_request)
    addiu $a1, $a1, %lo(kama_sickle_request)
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
    lui $a1, %hi(kama_sickle_scale)
    addiu $a1, $a1, %lo(kama_sickle_scale)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x50
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kama_packet_pointer)
    lw $a3, %lo(kama_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kama_packet_pointer)
    sw $v0, %lo(kama_packet_pointer)($at)
    bne $v1, $zero, .L801B0484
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
    bne $v0, $v1, .L801B0484
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0484:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_kama 801B049C RunKama
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts a puff near the attacker and the sickle, whose circle has its middle halfway between the two. The frames 14 to 16 start two
#      sparks each round the target. The hit comes in frame 17, when the sickle is there, and frame 40 is the end.
# Entry: nothing; the running task holds the attacker's middle in place and the target's middle in step. Exit: nothing.
.section .text.RunKama, "ax", @progbits
.globl RunKama
RunKama:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s3, 0x5C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B08E4
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0704
     nop
    lui $a0, %hi(DrawKamaPuff)
    addiu $a0, $a0, %lo(DrawKamaPuff)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s1, $v0, $s3
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042DA8
     sh $a0, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042DA8
     sh $a0, 0x6($s1)
    mult $v0, $s0
    lui $a0, %hi(DrawKamaSickle)
    addiu $a0, $a0, %lo(DrawKamaSickle)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    lhu $a1, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x190
    jal StartEffectTask
     sh $a1, 0x8($s1)
    sll $v0, $v0, 5
    lh $v1, 0x4($s2)
    lh $a0, 0xC($s2)
    addu $s1, $v0, $s3
    addu $v1, $v1, $a0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x4($s1)
    lh $v0, 0x6($s2)
    lh $v1, 0xE($s2)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x6($s1)
    lh $v0, 0x8($s2)
    lh $v1, 0x10($s2)
    sh $zero, 0xC($s1)
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    jal func_80042DA8
     sh $v0, 0xE($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B066C
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B066C:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    sh $v0, 0x10($s1)
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x28($sp)
    lhu $v1, 0xE($s2)
    lhu $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x2A($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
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
    sh $v0, 0x1A($s1)
    ori $v0, $zero, 0x1
    sh $zero, 0x16($s1)
    sh $v0, 0x18($s1)
.L801B0704:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B0730
     ori $a1, $zero, 0x9
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0730:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xE
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B08C0
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
.L801B0754:
    lui $a0, %hi(DrawKamaSpark)
    addiu $a0, $a0, %lo(DrawKamaSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s2)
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
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s0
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
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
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
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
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
    jal func_80042DA8
     sh $a1, 0x8($s1)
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
    bne $a1, $zero, .L801B0754
     sh $v0, 0x18($s1)
.L801B08C0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B08E4:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_kama 801B09C4 StartKamaTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKamaTargets, "ax", @progbits
.globl StartKamaTargets
StartKamaTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KamaPacketBufferTask)
    addiu $a0, $a0, %lo(KamaPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kama_textures)
    addiu $a0, $a0, %lo(kama_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKamaOnTarget)
    addiu $a3, $a3, %lo(StartKamaOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x83
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
