# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_northern 801B008C DrawNorthernCrossHit
# WHAT IT DOES: Draws one flash of a hit.
# HOW: One of several animated pictures that face the camera; the first is drawn smaller. It ends with its animation.
# Entry: nothing; the running drawing task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawNorthernCrossHit, "ax", @progbits
.globl DrawNorthernCrossHit
DrawNorthernCrossHit:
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
    ori $a1, $zero, 0x1800
.L801B00CC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801CC218)
    addiu $v1, $v1, %lo(D_801CC218)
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
    lui $at, %hi(northern_cross_hit_animations)
    addiu $at, $at, %lo(northern_cross_hit_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(northern_cross_hit_animations)
    addiu $s1, $s1, %lo(northern_cross_hit_animations)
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

# @routine m_northern 801B018C DrawNorthernCrossBurst
# WHAT IT DOES: Draws the burst of a big star that has come down.
# HOW: Two models at the same place. They turn, grow and get darker for 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawNorthernCrossBurst, "ax", @progbits
.globl DrawNorthernCrossBurst
DrawNorthernCrossBurst:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x38
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0x2($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x2($s2)
    lui $a1, %hi(northern_cross_burst_scale)
    addiu $a1, $a1, %lo(northern_cross_burst_scale)
    sll $v0, $v0, 9
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801CC268)
    sw $v0, %lo(D_801CC268)($at)
    lui $at, %hi(D_801CC264)
    sw $v0, %lo(D_801CC264)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801CC23E)
    addiu $s0, $s0, %lo(D_801CC23E)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lh $t0, 0x2($s2)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_801CC238)
    sw $v0, %lo(D_801CC238)($at)
    lui $v0, %hi(northern_cross_burst_first_model)
    addiu $v0, $v0, %lo(northern_cross_burst_first_model)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(northern_cross_packet_pointer)
    lw $a3, %lo(northern_cross_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(northern_cross_burst_second_model)
    addiu $v0, $v0, %lo(northern_cross_burst_second_model)
    lui $at, %hi(northern_cross_packet_pointer)
    sw $a3, %lo(northern_cross_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(northern_cross_packet_pointer)
    sw $v0, %lo(northern_cross_packet_pointer)($at)
    bne $v1, $zero, .L801B0318
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0318
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0318:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_northern 801B0334 DrawNorthernCrossStar
# WHAT IT DOES: Draws one falling star.
# HOW: A picture that faces the camera. It falls by 133 a frame and goes round the middle, one half of the stars each way. Its size goes up and
#      down. It gets darker in the last 8 of its 30 frames.
# Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
#        packet pointer moves on.
.section .text.DrawNorthernCrossStar, "ax", @progbits
.globl DrawNorthernCrossStar
DrawNorthernCrossStar:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B037C
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s1, $v0, $v1
.L801B037C:
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rcos
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v0, 0x10($sp)
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x14($sp)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x8($s0)
    nop
    addu $a0, $a0, $v0
    sh $a0, 0x14($sp)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x12($sp)
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 8
    addiu $a0, $sp, 0x10
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    sll $v0, $s1, 16
    srl $v0, $v0, 12
    lui $v1, %hi(D_801CC248)
    addiu $v1, $v1, %lo(D_801CC248)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801CC24A)
    sb $v0, %lo(D_801CC24A)($at)
    lui $at, %hi(D_801CC249)
    sb $v0, %lo(D_801CC249)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B04D0
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x14($s0)
    lh $a0, 0x16($s0)
    addiu $v0, $v0, 0x85
    addiu $v1, $v1, 0x40
    sll $a0, $a0, 7
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    subu $v1, $v1, $a0
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B04D0:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_northern 801B04E8 DrawNorthernCrossBigStar
# WHAT IT DOES: Draws one big falling star.
# HOW: A model that tumbles and falls on the same way as the small ones. After 30 frames a burst takes its place.
# Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
#        packet pointer moves on.
.section .text.DrawNorthernCrossBigStar, "ax", @progbits
.globl DrawNorthernCrossBigStar
DrawNorthernCrossBigStar:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x80
    sw $s2, 0x78($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $a0, 0x14($s1)
    jal rsin
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x60($sp)
    lh $a0, 0x14($s1)
    jal rcos
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    lhu $v0, 0x60($sp)
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x64($sp)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x60($sp)
    lhu $v0, 0x8($s1)
    nop
    addu $a0, $a0, $v0
    sh $a0, 0x64($sp)
    lhu $v0, 0x6($s1)
    addiu $s0, $sp, 0x40
    sh $v0, 0x62($sp)
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v0, 8
    sh $v0, 0x68($sp)
    lhu $v0, 0x2($s1)
    addiu $a0, $sp, 0x68
    sh $zero, 0x6C($sp)
    sll $v0, $v0, 9
    jal RotMatrixYXZ
     sh $v0, 0x6A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x1000
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x20
    lh $v0, 0x60($sp)
    lh $v1, 0x62($sp)
    lh $a3, 0x64($sp)
    addu $a2, $s0, $zero
    sw $v0, 0x54($sp)
    sw $v1, 0x58($sp)
    jal CompMatrix
     sw $a3, 0x5C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(northern_cross_big_star_request)
    addiu $a0, $a0, %lo(northern_cross_big_star_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(northern_cross_packet_pointer)
    lw $a3, %lo(northern_cross_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(northern_cross_packet_pointer)
    sw $v0, %lo(northern_cross_packet_pointer)($at)
    bne $v1, $zero, .L801B06E0
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    lh $a0, 0x16($s1)
    addiu $v0, $v0, 0x85
    addiu $v1, $v1, 0x40
    sll $a0, $a0, 7
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    subu $v1, $v1, $a0
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06E0
     nop
    lui $a0, %hi(DrawNorthernCrossBurst)
    addiu $a0, $a0, %lo(DrawNorthernCrossBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x60($sp)
    addu $v0, $v0, $s2
    sh $v1, 0x4($v0)
    lhu $v1, 0x62($sp)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x64($sp)
    nop
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06E0:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_northern 801B06FC RunNorthernCross
# WHAT IT DOES: Runs Northern Cross frame by frame.
# HOW: Two stars start in each of the first 30 frames, one for each way round, and a big one in every other frame from 15 on. Small flashes appear
#      about every target from frame 21 to 59, and two larger ones in frames 68, 70 and 72. The battle is told of the hits at 70. At 80 the stage
#      gets light again and the task ends.
# Entry: nothing. Exit: the pieces have started.
.section .text.RunNorthernCross, "ax", @progbits
.globl RunNorthernCross
RunNorthernCross:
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
    bne $a0, $zero, .L801B0DDC
     addu $s6, $v0, $v1
    lhu $v0, 0x2($s6)
    nop
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0820
     nop
    addu $s3, $zero, $zero
    lui $s0, %hi(northern_cross_centre)
    addiu $s0, $s0, %lo(northern_cross_centre)
.L801B076C:
    lui $a0, %hi(DrawNorthernCrossStar)
    addiu $a0, $a0, %lo(DrawNorthernCrossStar)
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
    lui $a0, %hi(DrawNorthernCrossBigStar)
    addiu $a0, $a0, %lo(DrawNorthernCrossBigStar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $v1, %hi(northern_cross_centre)
    lhu $v1, %lo(northern_cross_centre)($v1)
    addiu $v0, $zero, -0xFA0
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lui $v0, %hi(D_801E427C)
    lhu $v0, %lo(D_801E427C)($v0)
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
    lui $v1, %hi(northern_cross_targets)
    lh $v1, %lo(northern_cross_targets)($v1)
    sll $v0, $s3, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0A60
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawNorthernCrossHit)
    addiu $a0, $a0, %lo(DrawNorthernCrossHit)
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
    lui $v1, %hi(northern_cross_targets)
    lh $v1, %lo(northern_cross_targets)($v1)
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
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x43
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0DAC
     nop
    lhu $v0, 0x2($s6)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0DAC
     nop
    addu $s3, $zero, $zero
    lui $fp, %hi(DrawNorthernCrossHit)
    addiu $fp, $fp, %lo(DrawNorthernCrossHit)
    lui $s7, %hi(drawTasks)
    addiu $s7, $s7, %lo(drawTasks)
    lui $s5, 0x5D9F
    ori $s5, $s5, 0x7391
    lui $s4, 0x1B4E
    ori $s4, $s4, 0x81B5
.L801B0B2C:
    lui $v1, %hi(northern_cross_targets)
    lh $v1, %lo(northern_cross_targets)($v1)
    sll $v0, $s3, 16
    sra $s2, $v0, 16
    srav $v1, $v1, $s2
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0D94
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
    bgez $v1, .L801B0D80
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0D80:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1
    sh $v0, 0x16($s1)
    addiu $v0, $s3, 0x1
.L801B0D94:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0B2C
     nop
.L801B0DAC:
    lhu $v0, 0x2($s6)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DDC
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0DDC:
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

# @routine m_northern 801B0E10 StartNorthernCrossTask
# WHAT IT DOES: Starts Northern Cross.
# HOW: Loads the textures and starts the task that runs it and the one that changes the packet buffers. The stage gets dark in 20 frames and a sound
#      plays. The stars come down about the middle of the targets.
# Entry: targets, attacker. Exit: targets and their middle are kept; two tasks more.
.section .text.StartNorthernCrossTask, "ax", @progbits
.globl StartNorthernCrossTask
StartNorthernCrossTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(northern_cross_textures)
    addiu $a0, $a0, %lo(northern_cross_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunNorthernCross)
    addiu $a0, $a0, %lo(RunNorthernCross)
    lui $at, %hi(northern_cross_targets)
    sh $s1, %lo(northern_cross_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $a1, $s0, 1
    addu $a1, $a1, $s0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $a2, %hi(D_80162D78)
    addiu $a2, $a2, %lo(D_80162D78)
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $v0, $a2
    lui $a1, %hi(northern_cross_centre)
    addiu $a1, $a1, %lo(northern_cross_centre)
    jal GetTargetsCentre
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x123
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    lui $a0, %hi(NorthernCrossPacketBufferTask)
    addiu $a0, $a0, %lo(NorthernCrossPacketBufferTask)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
