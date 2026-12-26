# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B6D34 DrawDolphinBlowSprayTask
# WHAT IT DOES: Draws a piece of spray that jumps up and falls.
# HOW: It waits for the frame in otherActor. From frame 2 on it gets darker. Upwards its speed gets less by step.pad in each frame, which
#      itself grows; downwards half of the speed is lost each time.
# Entry: nothing; the running task has the place, the speed in step.vy, the size in valueC and the last frame in target. Exit: the packet
#        pointer moves on.
.section .text.DrawDolphinBlowSprayTask, "ax", @progbits
.globl DrawDolphinBlowSprayTask
DrawDolphinBlowSprayTask:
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
    lh $v1, 0x2($s1)
    lh $v0, 0x1E($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B6D90
     addu $a0, $v1, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6E8C
     addiu $v0, $a0, 0x1
    j .L801B6E8C
     sh $v0, 0x2($s1)
.L801B6D90:
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B6DAC
     addiu $v0, $v1, -0x2
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B6DB0
     subu $v1, $v1, $v0
.L801B6DAC:
    ori $v1, $zero, 0x80
.L801B6DB0:
    lui $s0, %hi(D_801F3BBC)
    addiu $s0, $s0, %lo(D_801F3BBC)
    lui $at, %hi(D_801F3BBE)
    sb $v1, %lo(D_801F3BBE)($at)
    lui $at, %hi(D_801F3BBD)
    sb $v1, %lo(D_801F3BBD)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x1C($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B6E28
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B6E28:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6E8C
     nop
    lhu $v1, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $v0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    blez $v0, .L801B6E6C
     sh $v1, 0x6($s1)
    sra $v0, $v0, 17
    sh $v0, 0xE($s1)
.L801B6E6C:
    lhu $a0, 0x2($s1)
    lhu $v1, 0x12($s1)
    addiu $a0, $a0, 0x1
    sll $v0, $v1, 16
    sra $v0, $v0, 21
    addu $v1, $v1, $v0
    sh $v1, 0x12($s1)
    sh $a0, 0x2($s1)
.L801B6E8C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tifa 801B6EA4 DrawDolphinBlowPoolTask
# WHAT IT DOES: Draws the pool the dolphin jumps out of.
# HOW: A model, larger in each frame. The growth loses an eighth in each frame. It gets darker from the frame in stepD to the one in
#      valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer moves
#        on.
.section .text.DrawDolphinBlowPoolTask, "ax", @progbits
.globl DrawDolphinBlowPoolTask
DrawDolphinBlowPoolTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(dolphin_pool_model)
    addiu $v0, $v0, %lo(dolphin_pool_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a2, 0x2($s1)
    lh $a1, 0x1A($s1)
    nop
    slt $v0, $a2, $a1
    bne $v0, $zero, .L801B6FF8
     lui $a0, 0x1F80
    lh $v0, 0x18($s1)
    ori $v1, $zero, 0x80
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B6FC0
     nop
    break 7
.L801B6FC0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B6FD8
     lui $at, 0x8000
    bne $v1, $at, .L801B6FD8
     nop
    break 6
.L801B6FD8:
    mflo $v0
    subu $a0, $a2, $a1
    mult $v0, $a0
    mflo $v0
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $a0, 0x1F80
.L801B6FF8:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B7034
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B7034:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7078
     nop
    lhu $a1, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0xE($s1)
    sh $a1, 0x2($s1)
.L801B7078:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B7090 DrawDolphinBlowColumnTask
# WHAT IT DOES: Draws the column of water round the dolphin.
# HOW: A model that gets wider and lower in each frame. The growth loses an eighth in each frame. It gets darker from the frame in stepD
#      to the one in valueD, where it ends.
# Entry: nothing; the running task has the place, the width in step.vx with its growth in step.vy, the height in step.vz with its growth in
#        step.pad. Exit: the packet pointer moves on.
.section .text.DrawDolphinBlowColumnTask, "ax", @progbits
.globl DrawDolphinBlowColumnTask
DrawDolphinBlowColumnTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(dolphin_water_column_model)
    addiu $v0, $v0, %lo(dolphin_water_column_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a2, 0x2($s1)
    lh $a1, 0x1A($s1)
    nop
    slt $v0, $a2, $a1
    bne $v0, $zero, .L801B71EC
     lui $a0, 0x1F80
    lh $v0, 0x18($s1)
    ori $v1, $zero, 0x80
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B71B4
     nop
    break 7
.L801B71B4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B71CC
     lui $at, 0x8000
    bne $v1, $at, .L801B71CC
     nop
    break 6
.L801B71CC:
    mflo $v0
    subu $a0, $a2, $a1
    mult $v0, $a0
    mflo $v0
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $a0, 0x1F80
.L801B71EC:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B7228
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B7228:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B727C
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s1)
    subu $a0, $a0, $v0
    sh $a0, 0xE($s1)
    sh $a2, 0x2($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x10($s1)
.L801B727C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B7294 DrawDolphinTask
# WHAT IT DOES: Draws the dolphin and moves it along its jump.
# HOW: It has a shape of its own for each of the first 13 frames and keeps the last one. It looks the way Tifa does. It fades to black from
#      the frame in otherActor to the one in target. Upwards the speed gets less by step.pad in each frame; downwards three quarters of it
#      are lost each time. From frame 8 on the nose goes down, faster in each frame.
# Entry: nothing; the running task has the place, the step, the size in valueC and the tilt in valueD. Exit: the packet pointer moves on.
.section .text.DrawDolphinTask, "ax", @progbits
.globl DrawDolphinTask
DrawDolphinTask:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(tifa_actor)
    lw $a1, %lo(tifa_actor)($a1)
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    sll $v1, $a1, 1
    lhu $v0, 0x18($s1)
    addu $v1, $v1, $a1
    sh $v0, 0x10($sp)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addiu $v0, $v0, 0x800
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xD
    bne $v0, $zero, .L801B7390
     lui $s2, %hi(D_1F800000)
    ori $v1, $zero, 0xC
.L801B7390:
    sll $v0, $v1, 2
    lui $at, %hi(dolphin_shapes)
    addiu $at, $at, %lo(dolphin_shapes)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $v0, %hi(dolphin_model)
    addiu $v0, $v0, %lo(dolphin_model)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sw $v1, %lo(D_1F800000)($s2)
    lui $v1, %hi(tifa_next_packet)
    lw $v1, %lo(tifa_next_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800010)
    sw $v1, %lo(D_1F800010)($at)
    lh $a1, 0x2($s1)
    lh $a0, 0x1E($s1)
    nop
    slt $v0, $a1, $a0
    bne $v0, $zero, .L801B744C
     addu $s0, $zero, $zero
    lh $v0, 0x1C($s1)
    ori $v1, $zero, 0x1000
    subu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B741C
     nop
    break 7
.L801B741C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B7434
     lui $at, 0x8000
    bne $v1, $at, .L801B7434
     nop
    break 6
.L801B7434:
    mflo $v1
    subu $v0, $a1, $a0
    mult $v1, $v0
    mflo $s0
    j .L801B7450
     addu $a0, $zero, $zero
.L801B744C:
    addu $a0, $zero, $zero
.L801B7450:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s2, $zero
    jal DrawDolphinModel
     addu $a1, $s0, $zero
    lh $v1, 0x2($s1)
    lh $a0, 0x1C($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B7488
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B7488:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7558
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    blez $v0, .L801B74EC
     sh $v1, 0x8($s1)
    sra $v0, $v0, 18
    sh $v0, 0xE($s1)
.L801B74EC:
    lui $v0, 0x9249
    lhu $a1, 0x12($s1)
    ori $v0, $v0, 0x2493
    sll $v1, $a1, 16
    sra $a0, $v1, 16
    mult $a0, $v0
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lh $v1, 0x2($s1)
    addu $a1, $a1, $v0
    slti $v1, $v1, 0x8
    bne $v1, $zero, .L801B7548
     sh $a1, 0x12($s1)
    lhu $v0, 0x18($s1)
    lhu $a0, 0x1A($s1)
    lhu $v1, 0x1A($s1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x5
    sh $v0, 0x18($s1)
    sh $v1, 0x1A($s1)
.L801B7548:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B7558:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B7574 DirectDolphinBlowTask
# WHAT IT DOES: The timetable of Dolphin Blow.
# HOW: All sizes go by the radius of Tifa's body, where 256 is the normal size. At frame 10 the dolphin, the column of water and the pool
#      start behind her with a sound. Frames 10 to 13 throw up 18 pieces of spray each. The target is hit at 11. Six flashes follow at
#      set frames, each higher over the target than the last. Dust rises at 10 and 16. The task ends at frame 23.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectDolphinBlowTask, "ax", @progbits
.globl DirectDolphinBlowTask
DirectDolphinBlowTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B7EF4
     sw $s0, 0x18($sp)
    ori $a1, $zero, 0x1
    lui $s5, %hi(tifa_place)
    addiu $s5, $s5, %lo(tifa_place)
    addu $a2, $s5, $zero
    lui $t1, %hi(effect_tasks)
    addiu $t1, $t1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $s6, $v0, $t1
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B7948
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $s3, 0x0($at)
    addiu $s1, $v1, 0x32
    slti $v0, $s1, 0x641
    bne $v0, $zero, .L801B7650
     slti $v0, $s1, 0x100
    ori $s1, $zero, 0x640
    slti $v0, $s1, 0x100
.L801B7650:
    beq $v0, $zero, .L801B765C
     nop
    ori $s1, $zero, 0x100
.L801B765C:
    lui $a0, %hi(DrawDolphinTask)
    addiu $a0, $a0, %lo(DrawDolphinTask)
    jal StartEffectTask
     sh $s1, 0xC($s6)
    sll $v0, $v0, 5
    lui $t1, %hi(effect_tasks)
    addiu $t1, $t1, %lo(effect_tasks)
    addu $s0, $v0, $t1
    sll $v1, $s1, 2
    addu $v1, $v1, $s1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $s2, $v0, 2
    bgez $s2, .L801B769C
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0xFF
.L801B769C:
    sra $v0, $v0, 8
    subu $s4, $zero, $v0
    jal rsin
     addu $a0, $s3, $zero
    mult $s4, $v0
    addu $a0, $s3, $zero
    lhu $v1, 0x0($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s0)
    mult $s4, $v0
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $a0, $v0, 4
    lhu $v1, 0x4($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    bgez $a0, .L801B7700
     sh $v1, 0x8($s0)
    addiu $a0, $a0, 0xFF
.L801B7700:
    lui $a2, 0x6666
    lhu $v0, 0x6($s0)
    sra $v1, $a0, 8
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lh $v1, 0x0($s5)
    lh $v0, 0x4($s0)
    ori $a2, $a2, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a2
    sll $a3, $s1, 4
    subu $a1, $a3, $s1
    sll $v0, $a1, 5
    subu $a0, $zero, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    bgez $a0, .L801B7754
     sh $v0, 0xC($s0)
    addiu $a0, $a0, 0xFF
.L801B7754:
    sra $v0, $a0, 8
    sh $v0, 0xE($s0)
    lh $v1, 0x4($s5)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    sll $a1, $a1, 2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    bgez $a1, .L801B7790
     sh $v0, 0x10($s0)
    addiu $a1, $a1, 0xFF
.L801B7790:
    lui $a0, %hi(DrawDolphinBlowColumnTask)
    addiu $a0, $a0, %lo(DrawDolphinBlowColumnTask)
    sra $v0, $a1, 8
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x5
    ori $t1, $zero, 0x14
    ori $s7, $zero, 0xE
    sh $a3, 0x14($s0)
    sh $zero, 0x18($s0)
    sh $v0, 0x1A($s0)
    sh $t1, 0x1C($s0)
    jal StartEffectTask
     sh $s7, 0x1E($s0)
    sll $v0, $v0, 5
    lui $t1, %hi(effect_tasks)
    addiu $t1, $t1, %lo(effect_tasks)
    addu $s0, $v0, $t1
    jal rsin
     addu $a0, $s3, $zero
    mult $s4, $v0
    lhu $v1, 0x0($s5)
    addu $a0, $s3, $zero
    sh $zero, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s0)
    mult $s4, $v0
    lui $v0, 0x576
    mflo $t0
    ori $v0, $v0, 0x19F1
    sll $s1, $s1, 12
    mult $s1, $v0
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sra $fp, $s1, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $fp
    sll $a3, $v1, 16
    sra $v0, $a3, 16
    mult $v0, $a0
    lhu $a2, 0x4($s5)
    ori $t1, $zero, 0x14
    lui $a0, 0x2AAA
    ori $a0, $a0, 0xAAAB
    sh $v1, 0x10($s0)
    lhu $v1, 0x10($s0)
    mfhi $a1
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sh $t1, 0x18($s0)
    sh $s7, 0x1A($s0)
    sra $t0, $t0, 12
    addu $a2, $a2, $t0
    sh $a2, 0x8($s0)
    sra $a3, $a3, 31
    sra $v1, $v1, 31
    lui $a0, %hi(DrawDolphinBlowPoolTask)
    addiu $a0, $a0, %lo(DrawDolphinBlowPoolTask)
    subu $a1, $a1, $a3
    sh $a1, 0xE($s0)
    sh $a1, 0xC($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x12($s0)
    sll $v0, $v0, 5
    lui $t1, %hi(effect_tasks)
    addiu $t1, $t1, %lo(effect_tasks)
    addu $s0, $v0, $t1
    jal rsin
     addu $a0, $s3, $zero
    mult $s4, $v0
    lhu $v1, 0x0($s5)
    addu $a0, $s3, $zero
    sh $zero, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s0)
    mult $s4, $v0
    mflo $v1
    lui $v0, 0xC22E
    ori $v0, $v0, 0x4507
    mult $s1, $v0
    addu $a0, $s5, $zero
    lhu $v0, 0x4($s5)
    ori $t1, $zero, 0x14
    sra $v1, $v1, 12
    sh $t1, 0x18($s0)
    sh $s7, 0x1A($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    mfhi $v0
    addu $v0, $v0, $s1
    sra $v0, $v0, 10
    subu $v0, $v0, $fp
    sh $v0, 0xE($s0)
    jal GetSoundPan
     sh $v0, 0xC($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x196
.L801B7948:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B7CD4
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $s1, 0x0($at)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $s3, 0x0($at)
    slti $v0, $s1, 0x4F3
    bne $v0, $zero, .L801B79BC
     slti $v0, $s1, 0x100
    ori $s1, $zero, 0x4F2
    slti $v0, $s1, 0x100
.L801B79BC:
    beq $v0, $zero, .L801B79C8
     nop
    ori $s1, $zero, 0x100
.L801B79C8:
    lh $v0, 0xC($s6)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    bgez $v0, .L801B79F0
     nop
    addiu $v0, $v0, 0xFF
.L801B79F0:
    sra $v0, $v0, 8
    subu $s4, $zero, $v0
    jal rsin
     addu $a0, $s3, $zero
    mult $s4, $v0
    addu $a0, $s3, $zero
    lui $s0, %hi(rays_middle)
    addiu $s0, $s0, %lo(rays_middle)
    lui $v1, %hi(tifa_place)
    lhu $v1, %lo(tifa_place)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x0($s0)
    mult $s4, $v0
    sll $a1, $s1, 3
    addu $v0, $a1, $s1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sll $a0, $v0, 2
    lui $v1, %hi(D_801F3D6C)
    lhu $v1, %lo(D_801F3D6C)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F3D64)
    sh $v1, %lo(D_801F3D64)($at)
    bgez $a0, .L801B7A6C
     sll $v0, $s1, 4
    addiu $a0, $a0, 0xFF
.L801B7A6C:
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $v1, $v0, 1
    bgez $v1, .L801B7A90
     sra $fp, $a0, 8
    addiu $v1, $v1, 0xFF
.L801B7A90:
    subu $v0, $a1, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $a0, $v0, 1
    sra $v1, $v1, 8
    bgez $a0, .L801B7AB0
     sw $v1, 0x10($sp)
    addiu $a0, $a0, 0xFF
.L801B7AB0:
    sll $v1, $s1, 2
    addu $v1, $v1, $s1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    bgez $v0, .L801B7AD0
     sra $s7, $a0, 8
    addiu $v0, $v0, 0xFF
.L801B7AD0:
    sra $s5, $v0, 8
    addu $s3, $zero, $zero
    sll $s2, $fp, 1
.L801B7ADC:
    lui $a0, %hi(DrawDolphinBlowSprayTask)
    addiu $a0, $a0, %lo(DrawDolphinBlowSprayTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B7B10
     nop
    break 7
.L801B7B10:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B7B28
     lui $at, 0x8000
    bne $v0, $at, .L801B7B28
     nop
    break 6
.L801B7B28:
    mfhi $v1
    lui $v0, %hi(rays_middle)
    lhu $v0, %lo(rays_middle)($v0)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $fp
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s5
    bne $s5, $zero, .L801B7B58
     nop
    break 7
.L801B7B58:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B7B70
     lui $at, 0x8000
    bne $v0, $at, .L801B7B70
     nop
    break 6
.L801B7B70:
    mfhi $v1
    nop
    subu $v1, $zero, $v1
    jal func_80042DA8
     sh $v1, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B7B94
     nop
    break 7
.L801B7B94:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B7BAC
     lui $at, 0x8000
    bne $v0, $at, .L801B7BAC
     nop
    break 6
.L801B7BAC:
    mfhi $v1
    lui $v0, %hi(D_801F3D64)
    lhu $v0, %lo(D_801F3D64)($v0)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $fp
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lw $t1, 0x10($sp)
    nop
    sra $v1, $t1, 2
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B7BE8
     nop
    break 7
.L801B7BE8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B7C00
     lui $at, 0x8000
    bne $v0, $at, .L801B7C00
     nop
    break 6
.L801B7C00:
    mfhi $v1
    nop
    addu $v1, $t1, $v1
    subu $v1, $zero, $v1
    jal func_80042DA8
     sh $v1, 0xE($s0)
    sra $v1, $s7, 2
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B7C2C
     nop
    break 7
.L801B7C2C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B7C44
     lui $at, 0x8000
    bne $v0, $at, .L801B7C44
     nop
    break 6
.L801B7C44:
    mfhi $v1
    nop
    addu $v1, $s7, $v1
    jal func_80042DA8
     sh $v1, 0x12($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $s4, $v0, 0x700
    sll $v0, $s4, 3
    mult $s1, $v0
    ori $v0, $zero, 0xA
    sh $v0, 0x1C($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7CB8
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3
.L801B7CB8:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x1E($s0)
    slti $v0, $s3, 0x12
    bne $v0, $zero, .L801B7ADC
     nop
.L801B7CD4:
    lh $v1, 0x2($s6)
    lui $v0, %hi(dolphin_flash_frames)
    lw $v0, %lo(dolphin_flash_frames)($v0)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B7E88
     ori $v0, $zero, 0xA
    lui $v0, %hi(D_801F3BD8)
    lw $v0, %lo(D_801F3BD8)($v0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B7E88
     ori $v0, $zero, 0xA
    lui $a2, %hi(rays_middle)
    addiu $a2, $a2, %lo(rays_middle)
    addu $s3, $zero, $zero
    addu $s4, $a2, $zero
    lh $a0, 0x14($s6)
    lui $s2, 0x1062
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
     ori $s2, $s2, 0x4DD3
    sll $s1, $s3, 2
.L801B7D58:
    lh $v1, 0x2($s6)
    lui $at, %hi(dolphin_flash_frames)
    addiu $at, $at, %lo(dolphin_flash_frames)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B7E70
     nop
    lui $a0, %hi(HitFlashTask)
    addiu $a0, $a0, %lo(HitFlashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x0($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xFA
    sh $a0, 0x4($s0)
    lui $at, %hi(dolphin_flash_heights)
    addiu $at, $at, %lo(dolphin_flash_heights)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x4($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xFA
    jal func_80042DA8
     sh $a0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7E44
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B7E44:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $s1, $v0, 0xD00
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0xC($s0)
.L801B7E70:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801B7D58
     sll $s1, $s3, 2
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xA
.L801B7E88:
    beq $v1, $v0, .L801B7E98
     ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B7EB0
     nop
.L801B7E98:
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
    jal StartTifaFootDust
     ori $a0, $zero, 0x1
.L801B7EB0:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L801B7ECC
     nop
    lh $a0, 0x14($s6)
    jal ShowTargetHit
     nop
.L801B7ECC:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B7EE4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B7EE4:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B7EF4:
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
