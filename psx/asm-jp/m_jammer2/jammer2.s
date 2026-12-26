# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jammer2 801B008C DrawJammer2Spark
# WHAT IT DOES: Draws one burst at a target and moves it on.
# HOW: A sprite that faces the camera at one and a half times its size, a little nearer than it is. The task holds which of ten animations it is; it
#      ends after that one's last picture.
# Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
.section .text.DrawJammer2Spark, "ax", @progbits
.globl DrawJammer2Spark
DrawJammer2Spark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x1800
    addiu $a2, $zero, -0x1F4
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
    lui $v1, %hi(D_801D5084)
    addiu $v1, $v1, %lo(D_801D5084)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x14($s0)
    lui $a3, %hi(jammer2_next_packet)
    lw $a3, %lo(jammer2_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(jammer2_spark_animations)
    addiu $at, $at, %lo(jammer2_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(jammer2_next_packet)
    sw $v0, %lo(jammer2_next_packet)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(jammer2_spark_animations)
    addiu $s1, $s1, %lo(jammer2_spark_animations)
    bne $v0, $zero, .L801B0194
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0194
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0194:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_jammer2 801B0324 DrawJammer2Pattern
# WHAT IT DOES: Draws the pattern that lies over the whole picture.
# HOW: A flat model far before the camera, turned by a quarter, that spins and gets taller. It gets bright in eight frames and dark from frame 23 on.
#      The middle of the picture is moved to its real middle for it and put back.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawJammer2Pattern, "ax", @progbits
.globl DrawJammer2Pattern
DrawJammer2Pattern:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(jammer2_saved_center_x)
    addiu $a0, $a0, %lo(jammer2_saved_center_x)
    lui $a1, %hi(jammer2_saved_center_y)
    addiu $a1, $a1, %lo(jammer2_saved_center_y)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    jal ReadGeomOffset
     addu $s1, $v0, $v1
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x64
    addiu $a0, $sp, 0x50
    ori $v0, $zero, 0x400
    lh $a1, 0x2($s1)
    lui $s0, %hi(D_801D50D0)
    addiu $s0, $s0, %lo(D_801D50D0)
    sh $v0, 0x50($sp)
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x2000
    sw $v0, 0x0($s0)
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $s0, -0x4
    addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1F40
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D50E6)
    addiu $t0, $t0, %lo(D_801D50E6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(jammer2_pattern_brightness)
    lh $v1, %lo(jammer2_pattern_brightness)($v1)
    lui $a3, %hi(jammer2_next_packet)
    lw $a3, %lo(jammer2_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $a0, %hi(jammer2_saved_center_x)
    lh $a0, %lo(jammer2_saved_center_x)($a0)
    lui $a1, %hi(jammer2_saved_center_y)
    lh $a1, %lo(jammer2_saved_center_y)($a1)
    lui $at, %hi(jammer2_next_packet)
    sw $v0, %lo(jammer2_next_packet)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04E4
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0494
     nop
    lui $v0, %hi(jammer2_pattern_brightness)
    lhu $v0, %lo(jammer2_pattern_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(jammer2_pattern_brightness)
    sh $v0, %lo(jammer2_pattern_brightness)($at)
.L801B0494:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B04C0
     ori $v1, $zero, 0x1E
    lui $v0, %hi(jammer2_pattern_brightness)
    lhu $v0, %lo(jammer2_pattern_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(jammer2_pattern_brightness)
    sh $v0, %lo(jammer2_pattern_brightness)($at)
.L801B04C0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04E4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_jammer2 801B06E4 RunJammer2
# WHAT IT DOES: Runs the effect.
# HOW: For 20 frames two pieces fly off in each frame, to reach the middle of the targets in 15, a little beside the straight way. The pattern
#      starts in frame 30. In frame 54 a ring opens at each target with a sound, from frame 57 to 63 two bursts in each frame fly round each, and
#      all are hit in frame 60. The stage gets light again at the end.
# Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
.section .text.RunJammer2, "ax", @progbits
.globl RunJammer2
RunJammer2:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D60
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0944
     nop
    addu $s3, $zero, $zero
    lui $s5, 0x8888
    ori $s5, $s5, 0x8889
    addiu $s4, $sp, 0x20
.L801B0750:
    lui $a0, %hi(DrawJammer2Picture)
    addiu $a0, $a0, %lo(DrawJammer2Picture)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($s1)
    bgez $v0, .L801B0824
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0824:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x18
    addu $a1, $s4, $zero
    sh $v0, 0x16($s1)
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    lh $v0, 0xC($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0xE($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x10($s1)
    addu $a0, $s4, $zero
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B0750
     sh $v0, 0x14($s1)
.L801B0944:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B096C
     ori $v0, $zero, 0x36
    lui $a0, %hi(DrawJammer2Pattern)
    addiu $a0, $a0, %lo(DrawJammer2Pattern)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
.L801B096C:
    bne $v1, $v0, .L801B0A18
     nop
    addu $s3, $zero, $zero
    sll $v1, $s3, 16
.L801B097C:
    lui $v0, %hi(jammer2_targets)
    lw $v0, %lo(jammer2_targets)($v0)
    sra $s0, $v1, 16
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B09F0
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawJammer2Burst)
    addiu $a0, $a0, %lo(DrawJammer2Burst)
    jal StartEffectTask
     nop
    lui $s1, %hi(D_80162D78)
    addiu $s1, $s1, %lo(D_80162D78)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $a2, $v0, $s1
    addiu $v0, $s3, 0x1
.L801B09F0:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B097C
     sll $v1, $s3, 16
    ori $a0, $zero, 0x189
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0A18:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x39
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0CD8
     nop
    addu $s3, $zero, $zero
    lui $s5, 0x1B4E
    ori $s5, $s5, 0x81B5
    sll $v1, $s3, 16
.L801B0A40:
    lui $v0, %hi(jammer2_targets)
    lw $v0, %lo(jammer2_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0CC0
     addiu $v0, $s3, 0x1
    addu $s6, $zero, $zero
    addu $s4, $a0, $zero
.L801B0A64:
    lui $a0, %hi(DrawJammer2Spark)
    addiu $a0, $a0, %lo(DrawJammer2Spark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s4, $zero
    sll $v1, $s4, 1
    addu $v1, $v1, $s4
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s5
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s5
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x14($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    addiu $v0, $v0, 0x1000
    jal func_80042BE0
     sh $v0, 0x18($s1)
    bgez $v0, .L801B0BF8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0BF8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    jal func_80042BE0
     sh $zero, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C5C
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B0C5C:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s6, 0x1
    addu $s6, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0A64
     addiu $v0, $s3, 0x1
.L801B0CC0:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0A40
     sll $v1, $s3, 16
.L801B0CD8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0D30
     nop
    addu $s3, $zero, $zero
    sll $v1, $s3, 16
.L801B0CF0:
    lui $v0, %hi(jammer2_targets)
    lw $v0, %lo(jammer2_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0D18
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B0D18:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0CF0
     sll $v1, $s3, 16
.L801B0D30:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D60
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0D60:
    lw $ra, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_jammer2 801B0D8C StartJammer2Task
# WHAT IT DOES: Starts the effect: its packets, its textures, its first sound and its timetable, and lets the stage go dark and green.
# HOW: The pieces go from the part the caster throws from to the middle of all targets.
# Entry: the targets, one bit for each actor; the caster. Exit: the running task.
.section .text.StartJammer2Task, "ax", @progbits
.globl StartJammer2Task
StartJammer2Task:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(Jammer2PacketBufferTask)
    addiu $a0, $a0, %lo(Jammer2PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(jammer2_textures)
    addiu $a0, $a0, %lo(jammer2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(jammer2_targets)
    sw $s1, %lo(jammer2_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x11E
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lui $a0, %hi(RunJammer2)
    addiu $a0, $a0, %lo(RunJammer2)
    jal StartEffectTask
     nop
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0xF00
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
