# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B9D18 DrawFinalHeavenTrailTask
# WHAT IT DOES: Draws the trail of Tifa's hand in Final Heaven.
# HOW: Until the frame in stepD each frame adds a point to the three lines, from places beside the hand. From then on the
#      oldest point goes in each frame, and with the last one the task ends. The frame it was made in draws nothing.
# Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
.section .text.DrawFinalHeavenTrailTask, "ax", @progbits
.globl DrawFinalHeavenTrailTask
DrawFinalHeavenTrailTask:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s4, 0x38($sp)
    lui $s4, %hi(D_1F8000D0)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $fp, $v0, $v1
    lui $v1, %hi(trail_lines)
    addiu $v1, $v1, %lo(trail_lines)
    lh $a1, 0x18($fp)
    addiu $a0, $v1, 0xD8
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $s5, $v0, $v1
    addu $s7, $v0, $a0
    addiu $v1, $v1, 0x1B0
    addu $s6, $v0, $v1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 7
    lui $v1, %hi(trail_line_points)
    addiu $v1, $v1, %lo(trail_line_points)
    addu $s2, $v0, $v1
    addiu $a0, $v1, 0x180
    addu $a0, $v0, $a0
    addiu $v1, $v1, 0x300
    sw $a0, 0x10($sp)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B9F60
     sw $v0, 0x18($sp)
    lh $v0, 0x2($fp)
    lh $v1, 0x1A($fp)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B9F60
     lui $s3, 0x1F80
    ori $s3, $s3, 0x34
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    addiu $v0, $zero, -0xAA
    addiu $s1, $zero, -0x82
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    lui $at, %hi(D_1F800034)
    sh $v0, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $s1, %lo(D_1F800038)($at)
    lw $a2, 0x0($s5)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    addiu $a0, $a0, 0x680
    sll $a2, $a2, 3
    jal GetTifaBonePoint
     addu $a2, $s2, $a2
    lw $a1, 0x0($s5)
    addu $a0, $s5, $zero
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $s2, $a1
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    addiu $s2, $zero, -0x6E
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    addiu $v0, $zero, -0x78
    sh $s2, 0x0($s3)
    lui $at, %hi(D_1F800036)
    sh $v0, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $s1, %lo(D_1F800038)($at)
    lw $a2, 0x0($s7)
    lw $t2, 0x10($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    addiu $a0, $a0, 0x680
    sll $a2, $a2, 3
    jal GetTifaBonePoint
     addu $a2, $t2, $a2
    addu $a0, $s7, $zero
    lw $a1, 0x0($s7)
    lw $t2, 0x10($sp)
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $t2, $a1
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $v0, $zero, 0x78
    sh $s2, 0x0($s3)
    lui $at, %hi(D_1F800036)
    sh $v0, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $s1, %lo(D_1F800038)($at)
    lw $a2, 0x0($s6)
    lw $t2, 0x18($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    addiu $a0, $a0, 0x680
    sll $a2, $a2, 3
    jal GetTifaBonePoint
     addu $a2, $t2, $a2
    addu $a0, $s6, $zero
    lw $a1, 0x0($s6)
    lw $t2, 0x18($sp)
    sll $a1, $a1, 3
    jal AddTifaTrailRecordPoint
     addu $a1, $t2, $a1
.L801B9F60:
    lh $v0, 0x2($fp)
    nop
    bne $v0, $zero, .L801B9F78
     addu $v1, $v0, $zero
    j .L801BA170
     addiu $v0, $v1, 0x1
.L801B9F78:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, 0x20
    ori $v0, $v0, 0x1010
    lui $a1, 0x78
    ori $a1, $a1, 0x5858
    lui $v1, 0x28
    ori $v1, $v1, 0x202
    addu $a0, $s4, $zero
    sw $v0, %lo(D_1F8000B4)($s4)
    lui $v0, 0x6
    sw $v0, %lo(D_1F8000BC)($s4)
    sw $v0, %lo(D_1F8000B8)($s4)
    sw $a1, %lo(D_1F8000C4)($s4)
    sw $v1, %lo(D_1F8000CC)($s4)
    sw $v1, %lo(D_1F8000C8)($s4)
    lw $s0, 0x4($s5)
    ori $s1, $zero, 0x1
    sll $v1, $s0, 2
    addu $v0, $v1, $s7
    lw $a1, 0x18($v0)
    addu $v0, $v1, $s6
    addu $v1, $v1, $s5
    lw $a2, 0x18($v0)
    lw $v0, 0x8($s5)
    lw $a3, 0x18($v1)
    jal TransformBeatRushPoints
     addiu $s2, $v0, -0x1
    blez $s2, .L801BA0A0
     nop
.L801BA000:
    lw $v1, 0xC($s5)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801BA01C
     addiu $t1, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t1, $s0, 0x1
.L801BA01C:
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801BA02C
     addu $a0, $s4, $zero
    addu $t1, $zero, $zero
.L801BA02C:
    lw $v0, %lo(D_1F800074)($s4)
    lw $v1, %lo(D_1F800078)($s4)
    lw $a1, %lo(D_1F80007C)($s4)
    lw $a2, %lo(D_1F800024)($s4)
    lw $a3, %lo(D_1F8000BC)($s4)
    lw $t0, %lo(D_1F8000CC)($s4)
    sw $v1, %lo(D_1F800098)($s4)
    sll $v1, $t1, 2
    sw $v0, %lo(D_1F800094)($s4)
    addu $v0, $v1, $s7
    sw $a1, %lo(D_1F80009C)($s4)
    sw $a2, %lo(D_1F800028)($s4)
    sw $a3, %lo(D_1F8000C0)($s4)
    sw $t0, %lo(D_1F8000D0)($s4)
    lw $a1, 0x18($v0)
    addu $v0, $v1, $s6
    addu $v1, $v1, $s5
    lw $a2, 0x18($v0)
    lw $a3, 0x18($v1)
    jal TransformBeatRushPoints
     addiu $s0, $s0, 0x1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    jal DrawBeatRushTrailStep
     addu $a2, $s2, $zero
    addiu $s1, $s1, 0x1
    slt $v0, $s2, $s1
    beq $v0, $zero, .L801BA000
     nop
.L801BA0A0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BA174
     nop
    lh $v0, 0x2($fp)
    lh $v1, 0x1A($fp)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801BA164
     nop
    lw $v0, 0x4($s5)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s5)
    lw $v0, 0x4($s7)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s7)
    lw $v0, 0x4($s6)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s6)
    lw $v0, 0x8($s5)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s5)
    lw $v0, 0x8($s7)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s7)
    lw $v0, 0x8($s6)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s6)
    lw $v0, 0x4($s5)
    lw $v1, 0xC($s5)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801BA150
     nop
    sw $zero, 0x4($s6)
    sw $zero, 0x4($s7)
    sw $zero, 0x4($s5)
.L801BA150:
    lw $v0, 0x8($s5)
    nop
    bne $v0, $zero, .L801BA164
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801BA164:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
.L801BA170:
    sh $v0, 0x2($fp)
.L801BA174:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_tifa 801BA1A8 ThrowFinalHeavenTargetTask
# WHAT IT DOES: Throws the target of Final Heaven up into the air.
# HOW: Frame 0 keeps the target's place, finds the actors that stand at it and chooses how fast it goes up and turns. It turns round the
#      middle of its body while it goes up and falls. Back at its own height it lies on the ground and is hit; the camera shakes for six more
#      frames. All who stand with it follow. At frame 31 everything goes back. The top of the target is put into vx of target_top, but the
#      height it lies at is read from vy, which this routine never sets.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.ThrowFinalHeavenTargetTask, "ax", @progbits
.globl ThrowFinalHeavenTargetTask
ThrowFinalHeavenTargetTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x70
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    bne $v0, $zero, .L801BAD98
     sw $s0, 0x58($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801BA580
     addiu $s0, $sp, 0x28
    lui $a2, %hi(target_own_place)
    addiu $a2, $a2, %lo(target_own_place)
    lui $a1, %hi(D_80151A4C)
    addiu $a1, $a1, %lo(D_80151A4C)
    lh $a0, 0x14($s2)
    addu $t1, $zero, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lh $a0, 0x14($s2)
    addiu $a1, $a1, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $a3, %hi(target_own_turn)
    addiu $a3, $a3, %lo(target_own_turn)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    lh $a0, 0x14($s2)
    lui $a1, %hi(follower_actors)
    addiu $a1, $a1, %lo(follower_actors)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x14($s2)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(target_own_display_flags)
    sb $v0, %lo(target_own_display_flags)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $a0, $zero, $zero
    ori $v1, $v1, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(follower_count)
    sw $zero, %lo(follower_count)($at)
.L801BA32C:
    lh $v0, 0x14($s2)
    nop
    beq $t1, $v0, .L801BA3EC
     nop
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x0($a2)
    nop
    bne $v1, $v0, .L801BA3EC
     nop
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x4($a2)
    nop
    bne $v1, $v0, .L801BA3EC
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t1
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v1, %hi(follower_count)
    lw $v1, %lo(follower_count)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $a1
    addiu $v1, $v1, 0x1
    sw $t1, 0x0($v0)
    lui $at, %hi(follower_count)
    sw $v1, %lo(follower_count)($at)
.L801BA3EC:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0xA
    bne $v0, $zero, .L801BA32C
     addiu $a0, $a0, 0xB9C
    lui $a1, %hi(target_top)
    addiu $a1, $a1, %lo(target_top)
    lh $a0, 0x14($s2)
    lui $a2, %hi(target_bottom)
    addiu $a2, $a2, %lo(target_bottom)
    jal MeasureActorHeight
     nop
    lh $a0, 0x14($s2)
    nop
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
    lui $a2, %hi(target_center)
    addiu $a2, $a2, %lo(target_center)
    jal GetActorBonePosition
     nop
    jal func_80042DA8
     nop
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA8
    jal func_80042DA8
     sh $v0, 0xC($s2)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x96
    jal func_80042DA8
     sh $v0, 0xE($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x28A
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x26
    sh $v0, 0x12($s2)
    lui $v0, %hi(D_801F5336)
    lhu $v0, %lo(D_801F5336)($v0)
    nop
    lui $at, %hi(D_801F536A)
    sh $v0, %lo(D_801F536A)($at)
    j .L801BAD88
     nop
.L801BA580:
    lui $s1, %hi(D_801F536A)
    addiu $s1, $s1, %lo(D_801F536A)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x10($s2)
    lhu $a0, 0x12($s2)
    lhu $v1, 0x12($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x10($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lh $a0, 0x14($s2)
    addu $v1, $v1, $v0
    sh $v1, 0x12($s2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xC($s2)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xE($s2)
    addu $a1, $s0, $zero
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x14($s2)
    lui $s3, %hi(D_80151A24)
    addiu $s3, $s3, %lo(D_80151A24)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    jal RotMatrixYXZ
     addiu $a0, $a0, 0x20
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    lui $s0, %hi(target_own_place)
    addiu $s0, $s0, %lo(target_own_place)
    addiu $a2, $sp, 0x18
    lui $v0, %hi(target_center)
    lhu $v0, %lo(target_center)($v0)
    lhu $v1, 0x0($s0)
    lui $a3, %hi(D_801F5336)
    lhu $a3, %lo(D_801F5336)($a3)
    lui $t0, %hi(D_801F5338)
    lhu $t0, %lo(D_801F5338)($t0)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801F535A)
    lhu $v0, %lo(D_801F535A)($v0)
    lui $v1, %hi(D_801F535C)
    lhu $v1, %lo(D_801F535C)($v1)
    subu $v0, $v0, $a3
    subu $v1, $v1, $t0
    sh $v0, 0x12($sp)
    jal ApplyMatrixSV
     sh $v1, 0x14($sp)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x10($sp)
    lhu $a0, 0x18($sp)
    lui $a2, %hi(D_801F5336)
    lhu $a2, %lo(D_801F5336)($a2)
    lhu $a1, 0x1C($sp)
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x20($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x1A($sp)
    lui $a0, %hi(D_801F535A)
    lhu $a0, %lo(D_801F535A)($a0)
    addu $v0, $a2, $v0
    subu $v0, $v0, $v1
    sll $a2, $a2, 16
    lhu $v1, 0x0($s1)
    sra $a2, $a2, 16
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x22($sp)
    lui $v0, %hi(D_801F5338)
    lhu $v0, %lo(D_801F5338)($v0)
    lhu $a0, 0x14($sp)
    slt $v1, $v1, $a2
    addu $v0, $v0, $a0
    subu $v0, $v0, $a1
    beq $v1, $zero, .L801BA7CC
     sh $v0, 0x24($sp)
    lh $v0, 0xC($s2)
    nop
    beq $v0, $zero, .L801BA934
     nop
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $v1, $s3, 0x28
    addu $v0, $v0, $v1
    lwl $v1, 0x23($sp)
    lwr $v1, 0x20($sp)
    lwl $a0, 0x27($sp)
    lwr $a0, 0x24($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    j .L801BA934
     nop
.L801BA7CC:
    lh $v0, 0xC($s2)
    nop
    beq $v0, $zero, .L801BA934
     nop
    lh $v0, 0xE($s2)
    nop
    beq $v0, $zero, .L801BA934
     nop
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $v1, $s3, 0x28
    addu $v0, $v0, $v1
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_801F534A)
    lhu $v1, %lo(D_801F534A)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    lhu $v0, 0xC($s2)
    lhu $a0, 0xE($s2)
    sll $v1, $v1, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lh $a0, 0x14($s2)
    sh $zero, 0xE($s2)
    jal ShowTargetHit
     sh $zero, 0xC($s2)
.L801BA934:
    lh $v1, 0xE($s2)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801BA984
     slti $v0, $v1, 0x8
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
    lhu $v0, 0xE($s2)
    nop
    addiu $v0, $v0, 0x1
    j .L801BA9A8
     sh $v0, 0xE($s2)
.L801BA984:
    beq $v0, $zero, .L801BA9A8
     nop
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BA9A8
     nop
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
.L801BA9A8:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801BAABC
     addu $t1, $zero, $zero
    lui $t2, %hi(D_80151A4C)
    addiu $t2, $t2, %lo(D_80151A4C)
    addiu $t3, $t2, -0x8
    lui $t0, %hi(follower_actors)
    addiu $t0, $t0, %lo(follower_actors)
.L801BA9D0:
    addiu $t1, $t1, 0x1
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t2
    addu $v0, $v0, $t2
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t3
    addu $v0, $v0, $t3
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    slt $v0, $t1, $v0
    bne $v0, $zero, .L801BA9D0
     addiu $t0, $t0, 0x4
.L801BAABC:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801BAD88
     nop
    lui $a3, %hi(D_80151A4C)
    addiu $a3, $a3, %lo(D_80151A4C)
    lui $t3, %hi(target_own_place)
    addiu $t3, $t3, %lo(target_own_place)
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    lh $a0, 0x14($s2)
    addiu $t2, $a3, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lwl $v1, 0x3($t3)
    lwr $v1, 0x0($t3)
    lwl $a0, 0x7($t3)
    lwr $a0, 0x4($t3)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $a0, 0x14($s2)
    lui $t0, %hi(target_own_turn)
    addiu $t0, $t0, %lo(target_own_turn)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t2
    lwl $v1, 0x3($t0)
    lwr $v1, 0x0($t0)
    lwl $a0, 0x7($t0)
    lwr $a0, 0x4($t0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801BABE0
     nop
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801BABE0:
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BAC44
     addu $t1, $zero, $zero
    lh $a0, 0x14($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801BAC44:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801BAD84
     addiu $v0, $zero, -0x1
    addu $t6, $a3, $zero
    addu $t5, $t3, $zero
    addu $t4, $t2, $zero
    addu $t3, $t0, $zero
    lui $t2, %hi(follower_actors)
    addiu $t2, $t2, %lo(follower_actors)
.L801BAC70:
    lw $t0, 0x0($t2)
    nop
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $a3, $v0, 2
    addu $v0, $a3, $t6
    lwl $v1, 0x3($t5)
    lwr $v1, 0x0($t5)
    lwl $a0, 0x7($t5)
    lwr $a0, 0x4($t5)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addu $v0, $a3, $t4
    lwl $v1, 0x3($t3)
    lwr $v1, 0x0($t3)
    lwl $a0, 0x7($t3)
    lwr $a0, 0x4($t3)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801BAD24
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801BAD24:
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BAD6C
     addiu $t2, $t2, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801BAD6C:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v0
    bne $v0, $zero, .L801BAC70
     addiu $v0, $zero, -0x1
.L801BAD84:
    sh $v0, 0x0($s2)
.L801BAD88:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801BAD98:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_tifa 801BADB8 DrawFinalHeavenRockTask
# WHAT IT DOES: Draws a rock that flies out of the ground, and its shadow.
# HOW: The shadow is the same model without height, in black on the ground, turned by its own angle. In the last four frames it gets
#      smaller. It goes into the battle's own packets, and only while these still have room. The rock ends when it is back in the ground
#      or at the frame in target.
# Entry: nothing; the running task has the place, the turn in step.vx and step.vz with their speeds in stepC and stepD, the speed upwards in
#        step.vy, the size in valueC and the kind of rock in valueD. Exit: the packet pointers move on.
.section .text.DrawFinalHeavenRockTask, "ax", @progbits
.globl DrawFinalHeavenRockTask
DrawFinalHeavenRockTask:
    addiu $sp, $sp, -0x78
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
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
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lh $v0, 0x18($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(rock_models)
    addiu $at, $at, %lo(rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, 0x18
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    bne $v1, $zero, .L801BAF0C
     ori $a0, $a0, 0x4000
    lui $a0, 0x16
    ori $a0, $a0, 0x8000
.L801BAF0C:
    lui $v0, 0x1
    ori $v0, $v0, 0xB000
    addu $a0, $a0, $v0
    lui $v1, 0x7FFF
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L801BB088
     addiu $a0, $sp, 0x10
    sh $zero, 0x10($sp)
    lhu $v0, 0xA($s1)
    addiu $a1, $sp, 0x38
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    sw $zero, 0x50($sp)
    sw $v0, 0x4C($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x54($sp)
    lh $a1, 0x1C($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $a1, -0x4
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801BAF8C
     addiu $s0, $sp, 0x38
    lh $v0, 0x14($s1)
    j .L801BAFBC
     nop
.L801BAF8C:
    lh $a0, 0x14($s1)
    nop
    bgez $a0, .L801BAFA0
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801BAFA0:
    sra $v0, $v0, 2
    addiu $v1, $v1, 0x4
    subu $v1, $v1, $a1
    mult $v0, $v1
    mflo $v0
    subu $v0, $a0, $v0
    addiu $s0, $sp, 0x38
.L801BAFBC:
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x58($sp)
    jal ScaleMatrix
     sw $zero, 0x5C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lh $v0, 0x18($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(rock_models)
    addiu $at, $at, %lo(rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801BB088:
    lh $v0, 0x6($s1)
    nop
    blez $v0, .L801BB09C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BB09C:
    lh $v0, 0x2($s1)
    lh $v1, 0x1C($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801BB0B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BB0B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB12C
     nop
    lhu $v0, 0x6($s1)
    lhu $a2, 0x2($s1)
    lhu $v1, 0xE($s1)
    lhu $a0, 0x12($s1)
    lhu $a1, 0x1A($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    lhu $v1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    lhu $v0, 0xC($s1)
    lhu $a0, 0x16($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    sh $v1, 0x12($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
.L801BB12C:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_tifa 801BB144 DrawFinalHeavenRingTask
# WHAT IT DOES: Draws a ring that goes out from the target over the ground.
# HOW: A model that turns round, wider in each frame and always of the same height. The growth loses a sixth in each frame. It fades to
#      black from the frame in stepD to the one in valueD, where it ends.
# Entry: nothing; the running task has the place, the height in place.pad, the width in step.vx with its growth in step.vy, the turn in
#        step.vz with its speed in step.pad. Exit: the packet pointer moves on.
.section .text.DrawFinalHeavenRingTask, "ax", @progbits
.globl DrawFinalHeavenRingTask
DrawFinalHeavenRingTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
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
    lh $v0, 0xA($s1)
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
    lui $v0, %hi(final_heaven_ring_model)
    addiu $v0, $v0, %lo(final_heaven_ring_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a1, 0x2($s1)
    lh $a0, 0x1A($s1)
    nop
    slt $v0, $a1, $a0
    bne $v0, $zero, .L801BB294
     ori $v1, $zero, 0x1000
    lh $v0, 0x18($s1)
    nop
    subu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801BB264
     nop
    break 7
.L801BB264:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801BB27C
     lui $at, 0x8000
    bne $v1, $at, .L801BB27C
     nop
    break 6
.L801BB27C:
    mflo $v1
    subu $v0, $a1, $a0
    mult $v1, $v0
    mflo $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801BB294:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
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
    bne $v1, $zero, .L801BB2E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BB2E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB34C
     lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    lhu $t0, 0xE($s1)
    lhu $a0, 0x2($s1)
    sll $a3, $t0, 16
    sra $v0, $a3, 16
    mult $v0, $v1
    lhu $a1, 0xE($s1)
    lhu $a2, 0x12($s1)
    addiu $a0, $a0, 0x1
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    sra $a3, $a3, 31
    sh $a0, 0x2($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
    mfhi $v0
    subu $v0, $v0, $a3
    subu $t0, $t0, $v0
    sh $t0, 0xE($s1)
.L801BB34C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801BB364 DrawFinalHeavenBlastTask
# WHAT IT DOES: Draws the blast on the ground under the target.
# HOW: A model, larger in each frame. The growth loses a sixth in each frame. It gets darker from the frame in stepD to the one in
#      valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx with its growth in step.vy, and the turn in step.vz. Exit: the packet
#        pointer moves on.
.section .text.DrawFinalHeavenBlastTask, "ax", @progbits
.globl DrawFinalHeavenBlastTask
DrawFinalHeavenBlastTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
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
    lui $v0, %hi(final_heaven_blast_model)
    addiu $v0, $v0, %lo(final_heaven_blast_model)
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
    bne $v0, $zero, .L801BB4BC
     lui $a0, 0x1F80
    lh $v0, 0x18($s1)
    ori $v1, $zero, 0x80
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801BB484
     nop
    break 7
.L801BB484:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801BB49C
     lui $at, 0x8000
    bne $v1, $at, .L801BB49C
     nop
    break 6
.L801BB49C:
    mflo $v0
    subu $a0, $a2, $a1
    mult $v0, $a0
    mflo $v0
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $a0, 0x1F80
.L801BB4BC:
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
    bne $v1, $zero, .L801BB4F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BB4F8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB550
     lui $v1, 0x2AAA
    lhu $a2, 0xE($s1)
    ori $v1, $v1, 0xAAAB
    sll $a1, $a2, 16
    sra $v0, $a1, 16
    mult $v0, $v1
    lhu $a0, 0xE($s1)
    sra $a1, $a1, 31
    lhu $v1, 0x2($s1)
    lhu $v0, 0xC($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    subu $a2, $a2, $v0
    sh $a2, 0xE($s1)
.L801BB550:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801BB568 DrawFinalHeavenBallTask
# WHAT IT DOES: Draws the ball of light at Tifa's fist.
# HOW: It waits for frame 12, grows until 17, then gets larger and smaller by turns until 67 and shrinks by an eighth in each frame after
#      that. From 84 on it also fades to black, and it ends at frame 88.
# Entry: nothing; the running task has the size in step.vx, its growth in step.vy and the angle for the change of size in step.vz. Exit: the
#        packet pointer moves on.
.section .text.DrawFinalHeavenBallTask, "ax", @progbits
.globl DrawFinalHeavenBallTask
DrawFinalHeavenBallTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xC
    beq $v0, $zero, .L801BB5C0
     addu $a0, $v1, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB71C
     addiu $v0, $a0, 0x1
    j .L801BB71C
     sh $v0, 0x2($s0)
.L801BB5C0:
    slti $v0, $v1, 0x54
    bne $v0, $zero, .L801BB5D4
     addu $s1, $zero, $zero
    addiu $v0, $v1, -0x54
    sll $s1, $v0, 10
.L801BB5D4:
    lui $v0, 0x10
    ori $v0, $v0, 0x8888
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x404
    jal SetFarColor
     sw $v0, 0x18($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $sp, 0x14
    addiu $a0, $sp, 0x18
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $sp, 0x1C
    lhu $a2, 0xC($s0)
    lui $a0, %hi(tifa_fist)
    addiu $a0, $a0, %lo(tifa_fist)
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    lw $a2, 0x14($sp)
    lw $a3, 0x1C($sp)
    jal DrawTifaDisc
     ori $a1, $zero, 0x20
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L801BB664
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801BB664:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB71C
     nop
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x12
    beq $v0, $zero, .L801BB6A4
     slti $v0, $v1, 0x44
    lhu $v0, 0xC($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    j .L801BB70C
     sh $v0, 0xC($s0)
.L801BB6A4:
    beq $v0, $zero, .L801BB6E4
     nop
    lh $a0, 0x10($s0)
    jal rsin
     nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    lhu $v0, 0xC($s0)
    lhu $a0, 0x10($s0)
    addu $v0, $v0, $v1
    addiu $a0, $a0, 0x17C
    sh $v0, 0xC($s0)
    j .L801BB70C
     sh $a0, 0x10($s0)
.L801BB6E4:
    lhu $v0, 0xC($s0)
    nop
    sll $v1, $v0, 16
    sra $v1, $v1, 19
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801BB70C
     nop
    sh $zero, 0xC($s0)
.L801BB70C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801BB71C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_tifa 801BB734 DrawFinalHeavenStreakTask
# WHAT IT DOES: Draws a streak of light that flies to Tifa's fist.
# HOW: A half clear line in green that gets brighter, from its place back by the length in step.vx. It ends when it is near the fist, when it
#      gets farther away again or when it has no length left.
# Entry: nothing; the running task has the place, the length in step.vx with what it loses in step.vy, the speed in step.vz, the
#      brightness in step.pad and the last two distances in valueD and stepD. Exit: the packet pointer moves on.
.section .text.DrawFinalHeavenStreakTask, "ax", @progbits
.globl DrawFinalHeavenStreakTask
DrawFinalHeavenStreakTask:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lui $v0, %hi(tifa_fist)
    lh $v0, %lo(tifa_fist)($v0)
    lh $v1, 0x4($s4)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801F5362)
    lh $v0, %lo(D_801F5362)($v0)
    lh $v1, 0x6($s4)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lui $v0, %hi(D_801F5364)
    lh $v0, %lo(D_801F5364)($v0)
    lh $v1, 0x8($s4)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lh $v1, 0xC($s4)
    lw $a0, 0x10($sp)
    subu $v1, $zero, $v1
    mult $v1, $a0
    lhu $a0, 0x4($s4)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x20($sp)
    lh $v1, 0xC($s4)
    lw $a0, 0x14($sp)
    subu $v1, $zero, $v1
    mult $v1, $a0
    lhu $a0, 0x6($s4)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x22($sp)
    lh $v1, 0xC($s4)
    lw $a0, 0x18($sp)
    subu $v1, $zero, $v1
    mult $v1, $a0
    lui $a2, 0x20
    ori $a2, $a2, 0x20
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $s5, $v0, $zero
    lhu $a1, 0x8($s4)
    mflo $v1
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    sh $a1, 0x24($sp)
    lh $s1, 0x12($s4)
    addu $a0, $s0, $zero
    addiu $s1, $s1, 0x38
    sll $s1, $s1, 8
    jal SetRotMatrix
     or $s1, $s1, $a2
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s4, 0x4
    addiu $s3, $sp, 0x28
    addu $a2, $s3, $zero
    addiu $s0, $sp, 0x2C
    lui $s2, %hi(tifa_next_packet)
    lw $s2, %lo(tifa_next_packet)($s2)
    addu $a3, $s0, $zero
    jal RotTransPers
     addiu $a1, $s2, 0x8
    addiu $a0, $sp, 0x20
    addiu $a1, $s2, 0x10
    addu $a2, $s3, $zero
    addu $a3, $s0, $zero
    jal RotTransPers
     addu $s0, $v0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s2)
    ori $v0, $zero, 0x52
    sra $s0, $s0, 2
    sll $s0, $s0, 2
    lui $a1, 0xFF00
    sw $s1, 0xC($s2)
    sw $s1, 0x4($s2)
    sb $v0, 0x7($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s2)
    addu $s0, $s0, $v0
    lw $v0, 0x70($s0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v0, 0x70($s0)
    and $a0, $s2, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x70($s0)
    lhu $v0, 0x1A($s4)
    addiu $s2, $s2, 0x14
    lui $at, %hi(tifa_next_packet)
    sw $s2, %lo(tifa_next_packet)($at)
    sh $s5, 0x1A($s4)
    sh $v0, 0x18($s4)
    slti $v0, $s5, 0x3C
    bne $v0, $zero, .L801BB94C
     addiu $v0, $zero, -0x1
    lh $v1, 0x18($s4)
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801BB94C
     addiu $v0, $zero, -0x1
    lh $v0, 0xC($s4)
    nop
    bgez $v0, .L801BB950
     addiu $v0, $zero, -0x1
.L801BB94C:
    sh $v0, 0x0($s4)
.L801BB950:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BBA08
     nop
    lh $v1, 0x10($s4)
    lw $v0, 0x10($sp)
    nop
    mult $v1, $v0
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s4)
    lh $v1, 0x10($s4)
    lw $v0, 0x14($sp)
    nop
    mult $v1, $v0
    lhu $a2, 0x12($s4)
    lhu $a1, 0x2($s4)
    lhu $a0, 0xE($s4)
    addiu $a2, $a2, 0x1
    lhu $v1, 0x6($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s4)
    lh $v1, 0x10($s4)
    lw $v0, 0x18($sp)
    addiu $a1, $a1, 0x1
    mult $v1, $v0
    sh $a2, 0x12($s4)
    sh $a1, 0x2($s4)
    lhu $v0, 0xC($s4)
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    sh $v0, 0xC($s4)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    addu $v1, $v1, $v0
    sh $v1, 0xE($s4)
    lhu $v1, 0x8($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s4)
.L801BBA08:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_tifa 801BBA30 DirectFinalHeavenTask
# WHAT IT DOES: The timetable of Final Heaven.
# HOW: The ball at the fist starts at frame 0. From 12 to 61 six streaks start in each frame and fly to it, while fewer than 90 tasks
#      run. At 68 the ground round the target is drawn into the texture memory and the battle is told of it; 68 to 70 send out seven rays
#      each. Tifa goes a third of the way to the target in each frame from 84 to 86. The blow lands at 85 with a flash, and the camera
#      shakes until 94. At 89 the blast and three rings start and the target is thrown up; twelve rocks fly in each frame until 94. The
#      stage gets dark in the first 16 frames and light again from 117. The task ends at frame 125.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectFinalHeavenTask, "ax", @progbits
.globl DirectFinalHeavenTask
DirectFinalHeavenTask:
    addiu $sp, $sp, -0x80
    addiu $a1, $sp, 0x30
    sw $s1, 0x64($sp)
    lui $s1, %hi(tifa_fist)
    addiu $s1, $s1, %lo(tifa_fist)
    addu $a2, $s1, $zero
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    addiu $v0, $zero, -0xB4
    sw $ra, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s0, 0x60($sp)
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_801520D8)
    addiu $v0, $v0, %lo(D_801520D8)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BCCA8
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s6, $v0, $s0
    lh $v0, 0x2($s6)
    nop
    bne $v0, $zero, .L801BBB18
     nop
    lui $a0, %hi(DrawFinalHeavenBallTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenBallTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x400
    ori $v0, $zero, 0x96
    sh $zero, 0xC($s0)
    sh $v0, 0xE($s0)
    jal MakeTifaCirclePoints
     sh $zero, 0x10($s0)
.L801BBB18:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801BBB40
     nop
    jal GetSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x241
.L801BBB40:
    lhu $v1, 0x2($s6)
    nop
    addiu $v0, $v1, -0xC
    sltiu $v0, $v0, 0x32
    beq $v0, $zero, .L801BBE14
     nop
    addu $s4, $zero, $zero
.L801BBB5C:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x5A
    beq $v0, $zero, .L801BBE14
     nop
    lui $a0, %hi(DrawFinalHeavenStreakTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenStreakTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(tifa_fist)
    addiu $a1, $a1, %lo(tifa_fist)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801BBBD8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BBBD8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801BBC00
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BBC00:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801BBC24
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801BBC24:
    addu $a1, $a0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    lh $v1, 0x2($s6)
    sra $a0, $v0, 31
    sll $a1, $v1, 3
    addu $a1, $a1, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x15E
    lw $v1, 0x10($sp)
    addu $s2, $a1, $v0
    mult $s2, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lw $v0, 0x14($sp)
    nop
    mult $s2, $v0
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lw $v0, 0x18($sp)
    nop
    mult $s2, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xD2
    jal func_80042DA8
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    lhu $v0, 0x2($s6)
    addu $a0, $v1, $zero
    sll $v0, $v0, 16
    bgez $v1, .L801BBD48
     sra $a1, $v0, 17
    addiu $a0, $v1, 0xF
.L801BBD48:
    sra $v0, $a0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x10
    addu $v0, $a1, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    lhu $a1, 0x2($s6)
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x16
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x10($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $s4, $s4, 0x1
    ori $v1, $zero, 0x2710
    lhu $a1, 0x2($s6)
    sra $a0, $v0, 31
    sh $v1, 0x1A($s0)
    sh $v1, 0x18($s0)
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xA
    addu $a1, $a1, $v0
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L801BBB5C
     sh $a1, 0x12($s0)
.L801BBE14:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x44
    bne $v1, $v0, .L801BBFCC
     addu $s4, $zero, $zero
    lui $v1, %hi(D_8015120C)
    addiu $v1, $v1, %lo(D_8015120C)
.L801BBE2C:
    lhu $v0, 0x0($v1)
    addiu $s4, $s4, 0x1
    ori $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801BBE2C
     addiu $v1, $v1, 0x74
    lh $a0, 0x14($s6)
    nop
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
     addiu $a2, $s6, 0x4
    lh $a0, 0x14($s6)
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
    lh $v0, 0x0($at)
    nop
    addiu $s4, $v0, 0x12C
    slti $v0, $s4, 0x3E8
    beq $v0, $zero, .L801BBED4
     slti $v0, $s4, 0x76D
    ori $s4, $zero, 0x3E8
    slti $v0, $s4, 0x76D
.L801BBED4:
    bne $v0, $zero, .L801BBEE0
     addiu $a0, $sp, 0x58
    ori $s4, $zero, 0x76C
.L801BBEE0:
    sll $a2, $s4, 1
    sra $v0, $s4, 1
    lhu $v1, 0x4($s6)
    addu $v0, $s4, $v0
    sh $v0, 0xC($s6)
    sh $v1, 0x58($sp)
    lhu $v0, 0x8($s6)
    lui $a1, %hi(tifa_ground_picture_area)
    addiu $a1, $a1, %lo(tifa_ground_picture_area)
    sh $a2, 0x5E($sp)
    sh $a2, 0x5C($sp)
    jal CopyFinalHeavenGround
     sh $v0, 0x5A($sp)
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    lui $s0, %hi(tifa_place)
    addiu $s0, $s0, %lo(tifa_place)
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
     addu $a2, $s0, $zero
    lui $a0, 0x5555
    lh $v1, 0x4($s6)
    lh $v0, 0x0($s0)
    ori $a0, $a0, 0x5556
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(tifa_step)
    sh $v0, %lo(tifa_step)($at)
    lh $v1, 0x8($s6)
    lui $v0, %hi(D_801F3D6C)
    lh $v0, %lo(D_801F3D6C)($v0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F5374)
    sh $v0, %lo(D_801F5374)($at)
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    ori $v1, $zero, 0x1A
    sh $v1, 0x10($v0)
    lui $v1, %hi(tifa_big_buffer)
    addiu $v1, $v1, %lo(tifa_big_buffer)
    sw $v1, 0xC($v0)
.L801BBFCC:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x44
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801BC248
     nop
    lui $a1, %hi(tifa_fist)
    addiu $a1, $a1, %lo(tifa_fist)
    lui $a0, %hi(rays_middle)
    addiu $a0, $a0, %lo(rays_middle)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    addu $s4, $zero, $zero
    addiu $s3, $sp, 0x20
.L801BC01C:
    lui $a0, %hi(DrawTifaRayTask)
    addiu $a0, $a0, %lo(DrawTifaRayTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0xA
    sh $v0, 0x1C($s1)
    ori $v0, $zero, 0x1
    jal func_80042DA8
     sh $v0, 0x1E($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC064
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BC064:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC08C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BC08C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC0B0
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801BC0B0:
    addu $a1, $a0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lhu $v0, 0x10($sp)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x18($sp)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7E
    jal func_80042DA8
     sh $v0, 0xA($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lh $v1, 0x1C($s1)
    addiu $v0, $v0, 0x3E8
    div $zero, $v0, $v1
    bne $v1, $zero, .L801BC174
     nop
    break 7
.L801BC174:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801BC18C
     lui $at, 0x8000
    bne $v0, $at, .L801BC18C
     nop
    break 6
.L801BC18C:
    mflo $v0
    addu $a1, $s3, $zero
    sh $zero, 0x1A($s1)
    addu $a0, $s3, $zero
    ori $v1, $zero, 0x1194
    sh $v1, 0x18($s1)
    sh $v0, 0x16($s1)
    sh $v0, 0x14($s1)
    lw $a3, 0x14($sp)
    lw $v1, 0x18($sp)
    lw $a2, 0x10($sp)
    subu $v0, $zero, $a3
    subu $v0, $v0, $v1
    subu $v1, $a2, $v1
    addu $a2, $a2, $a3
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    jal func_8003A08C
     sw $a2, 0x28($sp)
    jal func_80042DA8
     nop
    bgez $v0, .L801BC1EC
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0xFFF
.L801BC1EC:
    sra $s2, $v1, 12
    sll $a0, $s2, 12
    subu $a0, $v0, $a0
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x10
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixLV
     addu $a2, $s3, $zero
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x28($sp)
    addiu $s4, $s4, 0x1
    sh $v0, 0x10($s1)
    slti $v0, $s4, 0x7
    bne $v0, $zero, .L801BC01C
     nop
.L801BC248:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L801BC280
     ori $v0, $zero, 0x52
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(tifa_big_buffer)
    addiu $a0, $a0, %lo(tifa_big_buffer)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x52
.L801BC280:
    bne $v1, $v0, .L801BC2B0
     nop
    addu $s4, $zero, $zero
    lui $v1, %hi(D_8015120C)
    addiu $v1, $v1, %lo(D_8015120C)
.L801BC294:
    lhu $v0, 0x0($v1)
    addiu $s4, $s4, 0x1
    andi $v0, $v0, 0xFFFD
    sh $v0, 0x0($v1)
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801BC294
     addiu $v1, $v1, 0x74
.L801BC2B0:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x55
    bne $v1, $v0, .L801BC338
     ori $v0, $zero, 0x59
    lui $a0, %hi(HitShortFlashTask)
    addiu $a0, $a0, %lo(HitShortFlashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s6)
    lwr $v0, 0x4($s6)
    lwl $v1, 0xB($s6)
    lwr $v1, 0x8($s6)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a0, 0x1062
    lh $v1, 0xC($s6)
    ori $a0, $a0, 0x4DD3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    mult $v0, $a0
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x59
.L801BC338:
    bne $v1, $v0, .L801BC5B4
     nop
    lui $a0, %hi(DrawFinalHeavenBlastTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenBlastTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s6)
    lwr $v0, 0x4($s6)
    lwl $v1, 0xB($s6)
    lwr $v1, 0x8($s6)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x3D1B
    sh $zero, 0x6($s0)
    lh $v1, 0xC($s6)
    ori $v0, $v0, 0x1783
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    jal func_80042DA8
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC3C4
     addu $s4, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801BC3C4:
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x12
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0xC
    sh $v0, 0x1A($s0)
.L801BC3EC:
    jal func_80042DA8
     nop
    mult $v0, $s1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $s3, $v1, $a0
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    sll $v1, $v1, 2
    jal func_80042DA8
     subu $s3, $v0, $v1
    addiu $v1, $s3, 0x64
    mult $s4, $v1
    mflo $v1
    mult $v0, $s1
    lui $a0, %hi(DrawFinalHeavenRingTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenRingTask)
    lh $a2, 0xC($s6)
    addiu $v1, $v1, 0x64
    addu $a2, $a2, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     addu $s2, $a2, $v0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s6)
    lwr $v0, 0x4($s6)
    lwl $v1, 0xB($s6)
    lwr $v1, 0x8($s6)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    sll $v1, $s3, 2
    addiu $v1, $v1, 0x2BC
    mult $s4, $v1
    mflo $a2
    lui $v1, 0x64D3
    ori $v1, $v1, 0x19FF
    mult $v0, $v1
    lui $a3, 0x45E7
    ori $a3, $a3, 0xB273
    sll $a1, $s2, 12
    ori $v1, $zero, 0x8F5
    sh $v1, 0xA($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    mult $a1, $a3
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    addu $a2, $a2, $v0
    subu $a2, $zero, $a2
    sra $a1, $a1, 31
    sh $a2, 0x6($s0)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $a1
    sh $v0, 0xE($s0)
    jal func_80042DA8
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC54C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BC54C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC56C
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0x3F
.L801BC56C:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2E
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x12
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0xC
    sh $v0, 0x1A($s0)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801BC3EC
     nop
    jal GetSoundPan
     addiu $a0, $s6, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x176
.L801BC5B4:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x59
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L801BC924
     nop
    lhu $v0, 0xC($s6)
    addu $s4, $zero, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sra $v0, $v0, 17
    addu $s2, $v1, $v0
    sll $s3, $s2, 1
.L801BC5E8:
    jal func_80042DA8
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    lui $a0, %hi(DrawFinalHeavenRockTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenRockTask)
    sra $a1, $v0, 31
    mfhi $v1
    subu $s5, $v1, $a1
    sll $v1, $s5, 1
    addu $v1, $v1, $s5
    jal StartEffectTask
     subu $s5, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s6)
    lwr $v0, 0x4($s6)
    lwl $v1, 0xB($s6)
    lwr $v1, 0x8($s6)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801BC668
     nop
    break 7
.L801BC668:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801BC680
     lui $at, 0x8000
    bne $v0, $at, .L801BC680
     nop
    break 6
.L801BC680:
    mfhi $v1
    lhu $v0, 0x4($s1)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    sra $v1, $s2, 2
    div $zero, $v0, $v1
    bne $v1, $zero, .L801BC6AC
     nop
    break 7
.L801BC6AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801BC6C4
     lui $at, 0x8000
    bne $v0, $at, .L801BC6C4
     nop
    break 6
.L801BC6C4:
    mfhi $v1
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x1C2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s1)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801BC6F0
     nop
    break 7
.L801BC6F0:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801BC708
     lui $at, 0x8000
    bne $v0, $at, .L801BC708
     nop
    break 6
.L801BC708:
    mfhi $v1
    lhu $v0, 0x8($s1)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x17C
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC774
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801BC774:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x18
    jal func_80042DA8
     sh $v0, 0x12($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801BC79C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801BC79C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x10($s1)
    sh $v0, 0xC($s1)
    jal func_80042DA8
     sh $v0, 0xA($s1)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x60
    jal func_80042DA8
     sh $v0, 0x16($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4E
    sh $v0, 0x1A($s1)
    sll $v0, $s5, 2
    lui $at, %hi(rock_sizes)
    addiu $at, $at, %lo(rock_sizes)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    lui $at, %hi(rock_model_sizes)
    addiu $at, $at, %lo(rock_model_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sll $s0, $s0, 12
    div $zero, $s0, $v0
    bne $v0, $zero, .L801BC86C
     nop
    break 7
.L801BC86C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801BC884
     lui $at, 0x8000
    bne $s0, $at, .L801BC884
     nop
    break 6
.L801BC884:
    mflo $s0
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    mult $s0, $v0
    sh $s5, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x14($s1)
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
    addiu $v1, $v0, 0xC
    addiu $v0, $v0, 0x6
    sh $v0, 0x1E($s1)
    slti $v0, $s4, 0xC
    bne $v0, $zero, .L801BC5E8
     sh $v1, 0x1C($s1)
.L801BC924:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x59
    bne $v1, $v0, .L801BC964
     ori $v0, $zero, 0xB
    lui $a0, %hi(ThrowFinalHeavenTargetTask)
    addiu $a0, $a0, %lo(ThrowFinalHeavenTargetTask)
    jal StartEffectTask
     nop
    lhu $v1, 0x14($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xB
.L801BC964:
    beq $v1, $v0, .L801BC974
     ori $v0, $zero, 0x45
    bne $v1, $v0, .L801BC984
     nop
.L801BC974:
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
.L801BC984:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x52
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L801BC9AC
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
.L801BC9AC:
    lhu $v1, 0x2($s6)
    nop
    addiu $v0, $v1, -0x55
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801BC9E0
     andi $v0, $v1, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(cameraShakeY)
    sh $v1, %lo(cameraShakeY)($at)
.L801BC9E0:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x54
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801BCA80
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a0, %hi(tifa_step)
    lhu $a0, %lo(tifa_step)($a0)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a0, %hi(D_801F5374)
    lhu $a0, %lo(D_801F5374)($a0)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801BCA80:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x52
    bne $v1, $v0, .L801BCC1C
     slti $v0, $v1, 0x10
    lui $a0, %hi(DrawFinalHeavenTrailTask)
    addiu $a0, $a0, %lo(DrawFinalHeavenTrailTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    ori $v0, $zero, 0xA
    lui $a2, %hi(trail_lines)
    addiu $a2, $a2, %lo(trail_lines)
    lui $a0, %hi(trail_next_line)
    lhu $a0, %lo(trail_next_line)($a0)
    lui $v1, %hi(trail_next_line)
    lw $v1, %lo(trail_next_line)($v1)
    ori $a1, $zero, 0x10
    sh $v0, 0x1A($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sh $a0, 0x18($s0)
    addu $a0, $v0, $a2
    addiu $v1, $v1, 0x1
    lui $at, %hi(trail_next_line)
    sw $v1, %lo(trail_next_line)($at)
    slti $v1, $v1, 0x8
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(trail_lines)
    addiu $at, $at, %lo(trail_lines)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_801F3D80)
    addiu $at, $at, %lo(D_801F3D80)
    addu $at, $at, $v0
    sw $a1, 0x0($at)
    bne $v1, $zero, .L801BCB38
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801BCB38:
    lui $v0, %hi(trail_next_line)
    lw $v0, %lo(trail_next_line)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $v1, $a2
    addiu $v0, $v0, 0x1
    lui $at, %hi(trail_next_line)
    sw $v0, %lo(trail_next_line)($at)
    slti $v0, $v0, 0x8
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(trail_lines)
    addiu $at, $at, %lo(trail_lines)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801F3D80)
    addiu $at, $at, %lo(D_801F3D80)
    addu $at, $at, $v1
    sw $a1, 0x0($at)
    bne $v0, $zero, .L801BCBA4
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801BCBA4:
    lui $v0, %hi(trail_next_line)
    lw $v0, %lo(trail_next_line)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $v1, $a2
    addiu $v0, $v0, 0x1
    lui $at, %hi(trail_next_line)
    sw $v0, %lo(trail_next_line)($at)
    slti $v0, $v0, 0x8
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(trail_lines)
    addiu $at, $at, %lo(trail_lines)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801F3D80)
    addiu $at, $at, %lo(D_801F3D80)
    addu $at, $at, $v1
    sw $a1, 0x0($at)
    bne $v0, $zero, .L801BCC10
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801BCC10:
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0x10
.L801BCC1C:
    beq $v0, $zero, .L801BCC48
     slti $v0, $v1, 0x75
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s6)
    j .L801BCC68
     sll $v1, $v0, 7
.L801BCC48:
    bne $v0, $zero, .L801BCC60
     addiu $v0, $v1, -0x75
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    j .L801BCC64
     subu $v1, $v1, $v0
.L801BCC60:
    ori $v1, $zero, 0x800
.L801BCC64:
    lh $v0, 0x2($s6)
.L801BCC68:
    nop
    slti $v0, $v0, 0x7D
    bne $v0, $zero, .L801BCC90
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($s6)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
.L801BCC90:
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801BCCA8:
    lw $ra, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop
