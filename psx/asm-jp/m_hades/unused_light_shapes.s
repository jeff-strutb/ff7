# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B3664 RunHadesGroundAlone
# WHAT IT DOES: A task that lets the ground alone grow from its middle. Nothing is known to start it.
# HOW: The limit grows by 64 in each frame. A matrix that nobody uses is made larger on the way.
# Entry: nothing; the running task. Exit: the task ends after 90 frames.
.section .text.RunHadesGroundAlone, "ax", @progbits
.globl RunHadesGroundAlone
RunHadesGroundAlone:
    addiu $sp, $sp, -0x50
    addiu $a0, $sp, 0x10
    lui $a1, %hi(ground_matrix)
    addiu $a1, $a1, %lo(ground_matrix)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s0, $v1, $v0
    addiu $a0, $sp, 0x18
    addiu $a1, $sp, 0x38
    ori $v0, $zero, 0x1000
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $v0, %hi(ground_mesh)
    addiu $v0, $v0, %lo(ground_mesh)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $a1, 0x2($s0)
    lui $a0, 0x1F80
    addiu $a1, $a1, 0x1
    jal DrawHadesGround
     sll $a1, $a1, 6
    lh $v1, 0x2($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v1, $v1, 0x5A
    bne $v1, $zero, .L801B3730
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3730:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3754
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3754:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_hades 801B3768 RunHadesPillarAlone
# WHAT IT DOES: A task that shows one pillar alone and lets it sink away. Nothing is known to start it.
# HOW: For 16 frames the pillar moves by a step and its lower limit goes up by the same.
# Entry: nothing; the running task holds place, limit (valueD) and step (stepD). Exit: the task ends after 40 frames.
.section .text.RunHadesPillarAlone, "ax", @progbits
.globl RunHadesPillarAlone
RunHadesPillarAlone:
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
    addu $a0, $s0, $zero
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x30($sp)
    lh $v1, 0x8($s1)
    ori $v0, $zero, 0x1000
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    sw $v0, 0x38($sp)
    jal ScaleMatrix
     sw $v1, 0x34($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(pillar_mesh)
    addiu $v0, $v0, %lo(pillar_mesh)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $a1, 0x18($s1)
    jal DrawHadesPillar
     lui $a0, 0x1F80
    lh $v1, 0x2($s1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v1, $v1, 0x28
    bne $v1, $zero, .L801B386C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B386C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B38C4
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B38B4
     nop
    lhu $v0, 0x6($s1)
    lhu $a0, 0x1A($s1)
    lhu $v1, 0x18($s1)
    lhu $a1, 0x1A($s1)
    addu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x6($s1)
    sh $v1, 0x18($s1)
.L801B38B4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B38C4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hades 801B38DC RunHadesWallOnTrail
# WHAT IT DOES: A task that draws a round wall of light along a trail going up or down. Nothing is known to start it.
# HOW: Each frame adds the task's place to its trail. The ring is placed round the oldest point; for each newer one it only
#      changes its height.
# Entry: nothing; the running task holds place, radius (valueC), speed (valueD) and trail (valueE). Exit: the task ends
#        after 40 frames.
.section .text.RunHadesWallOnTrail, "ax", @progbits
.globl RunHadesWallOnTrail
RunHadesWallOnTrail:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_1F80003A)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $a0, 0x1C($s5)
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $a0, $a0, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B39A8
     addu $a3, $a0, $v0
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    lwl $a0, 0xB($s5)
    lwr $a0, 0x8($s5)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $a3, $a1
.L801B39A8:
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B39C4
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x1
    j .L801B3BA4
     sh $v0, 0x2($s5)
.L801B39C4:
    lui $v1, 0x40
    ori $v1, $v1, 0x202
    lui $v0, 0x78
    ori $v0, $v0, 0x7878
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x38
    ori $a2, $zero, 0x20
    lui $at, %hi(D_1F8000A8)
    sw $v1, %lo(D_1F8000A8)($at)
    lui $at, %hi(D_1F8000B0)
    sw $v0, %lo(D_1F8000B0)($at)
    lui $at, %hi(D_1F8000AC)
    sw $v0, %lo(D_1F8000AC)($at)
    lw $s1, 0x4($s4)
    ori $s2, $zero, 0x1
    sll $v0, $s1, 2
    addu $v0, $v0, $s4
    lw $v0, 0x14($v0)
    lw $v1, 0x8($s4)
    lui $t2, 0x1F80
    ori $t2, $t2, 0x38
    lwl $a3, 0x3($v0)
    lwr $a3, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $a3, 0x3($t2)
    swr $a3, 0x0($t2)
    swl $t0, 0x7($t2)
    swr $t0, 0x4($t2)
    lh $a3, 0x14($s5)
    jal PlaceHadesWallRing
     addiu $s6, $v1, -0x1
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    jal ProjectHadesWallRing
     ori $a1, $zero, 0x20
    blez $s6, .L801B3B5C
     nop
    lui $s7, %hi(wall_screen_last)
    addiu $s7, $s7, %lo(wall_screen_last)
    lui $s0, %hi(wall_screen_now)
    addiu $s0, $s0, %lo(wall_screen_now)
.L801B3A84:
    lw $v1, 0xC($s4)
    nop
    slt $v0, $s1, $v1
    bne $v0, $zero, .L801B3AA0
     addiu $a0, $s1, 0x1
    addu $s1, $zero, $zero
    addiu $a0, $s1, 0x1
.L801B3AA0:
    slt $v0, $a0, $v1
    bne $v0, $zero, .L801B3AB0
     addu $t2, $zero, $zero
    addu $a0, $zero, $zero
.L801B3AB0:
    addu $t1, $zero, $zero
    lw $v0, %lo(D_1F80001C)($s3)
    lw $v1, %lo(D_1F8000B0)($s3)
    addu $t0, $s7, $zero
    sw $v0, %lo(D_1F800020)($s3)
    sll $v0, $a0, 2
    addu $v0, $v0, $s4
    sw $v1, %lo(D_1F8000B4)($s3)
    lw $v0, 0x14($v0)
    addu $a3, $s0, $zero
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s3)
    swr $v1, %lo(D_1F800038)($s3)
    swl $a0, %lo(D_1F80003F)($s3)
    swr $a0, %lo(D_1F80003C)($s3)
.L801B3AF8:
    lw $v0, 0x0($a3)
    addiu $a3, $a3, 0x4
    addiu $t2, $t2, 0x1
    sw $v0, 0x0($t0)
    lhu $v0, %lo(D_1F80003A)($s3)
    addiu $t0, $t0, 0x4
    lui $at, %hi(D_801F74D2)
    addiu $at, $at, %lo(D_801F74D2)
    addu $at, $at, $t1
    sh $v0, 0x0($at)
    slti $v0, $t2, 0x20
    bne $v0, $zero, .L801B3AF8
     addiu $t1, $t1, 0x8
    addu $a0, $s3, $zero
    jal ProjectHadesWallRing
     ori $a1, $zero, 0x20
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    addu $a2, $s6, $zero
    jal DrawHadesWallPiece
     ori $a3, $zero, 0x20
    addiu $s2, $s2, 0x1
    slt $v0, $s6, $s2
    beq $v0, $zero, .L801B3A84
     addiu $s1, $s1, 0x1
.L801B3B5C:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B3B74
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B3B74:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3BA4
     nop
    lhu $v0, 0x6($s5)
    lhu $v1, 0x2($s5)
    lhu $a0, 0x18($s5)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x6($s5)
    sh $v1, 0x2($s5)
.L801B3BA4:
    lw $ra, 0x38($sp)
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

# @routine m_hades 801B3BD4 RunHadesRibbonOnTrail
# WHAT IT DOES: A task that draws a strip of light with three edges, going round a place. Nothing is known to start it.
# HOW: Two trails are kept, at two distances from the place; the strip stands upright in the first and its middle edge
#      follows the second. The second trail gets the wrong place: it is handed the point the first one has just been given.
# Entry: nothing; the running task holds place, angle (stepY) with its speed (valueB), distance (valueC) and the first
#        trail (valueE). Exit: the task ends after 40 frames.
.section .text.RunHadesRibbonOnTrail, "ax", @progbits
.globl RunHadesRibbonOnTrail
RunHadesRibbonOnTrail:
    addiu $sp, $sp, -0x38
    lui $a0, 0x1F80
    ori $a0, $a0, 0xC8
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, 0x1F80
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a2, 0x1C($s3)
    ori $a1, $a1, 0xD0
    lui $at, %hi(D_1F8000C8)
    sh $zero, %lo(D_1F8000C8)($at)
    lhu $v0, 0xE($s3)
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    lui $at, %hi(D_1F8000CC)
    sh $zero, %lo(D_1F8000CC)($at)
    lui $at, %hi(D_1F8000CA)
    sh $v0, %lo(D_1F8000CA)($at)
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    addiu $v1, $v1, 0x114
    addu $s6, $v0, $v1
    sll $a2, $a2, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    jal RotMatrix
     addu $s2, $a2, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3DF8
     lui $s1, %hi(D_1F800058)
    lui $s0, 0x1F80
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x28
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lhu $v0, 0x14($s3)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x28
    ori $s0, $s0, 0x28
    lw $v1, 0x0($s4)
    lhu $v0, 0x4($s3)
    lhu $a0, 0x0($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s2
    addu $v0, $v0, $a0
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s4)
    lhu $v1, 0x6($s3)
    lui $a0, %hi(D_1F80002A)
    lhu $a0, %lo(D_1F80002A)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    addu $v1, $v1, $a0
    sh $v1, 0x2($v0)
    lw $v0, 0x0($s4)
    lhu $v1, 0x8($s3)
    lui $a0, %hi(D_1F80002C)
    lhu $a0, %lo(D_1F80002C)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    addu $v1, $v1, $a0
    sh $v1, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $s2, $a1
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x28
    lui $a2, 0x1F80
    sh $zero, 0x0($s0)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lhu $v0, 0x14($s3)
    nop
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x28
    lw $v0, 0x0($s4)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    addu $v1, $v1, $a0
    sh $v1, 0x0($v0)
    lw $v0, 0x0($s4)
    lhu $v1, 0x6($s3)
    lui $a0, %hi(D_1F80002A)
    lhu $a0, %lo(D_1F80002A)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    addu $v1, $v1, $a0
    sh $v1, 0x2($v0)
    lw $v0, 0x0($s4)
    lhu $v1, 0x8($s3)
    lui $a0, %hi(D_1F80002C)
    lhu $a0, %lo(D_1F80002C)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    addu $v1, $v1, $a0
    sh $v1, 0x4($v0)
    lw $a1, 0x0($s6)
    addu $a0, $s6, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $s2, $a1
.L801B3DF8:
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B3E14
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x1
    j .L801B40D0
     sh $v0, 0x2($s3)
.L801B3E14:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, 0x30
    ori $t0, $t0, 0x1818
    lui $v1, 0x10
    ori $v1, $v1, 0x202
    lui $a3, 0x78
    ori $a3, $a3, 0x7878
    lui $v0, 0x48
    ori $v0, $v0, 0x202
    lui $t1, 0x1F80
    ori $t1, $t1, 0x38
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x48
    lui $a2, 0x1F80
    ori $a2, $a2, 0x50
    lui $at, %hi(D_1F8000B8)
    sw $a3, %lo(D_1F8000B8)($at)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x58
    ori $s0, $zero, 0x1
    lui $at, %hi(D_1F8000A8)
    sw $t0, %lo(D_1F8000A8)($at)
    lui $at, %hi(D_1F8000B0)
    sw $v1, %lo(D_1F8000B0)($at)
    lui $at, %hi(D_1F8000AC)
    sw $v1, %lo(D_1F8000AC)($at)
    lui $at, %hi(D_1F8000C0)
    sw $v0, %lo(D_1F8000C0)($at)
    lui $at, %hi(D_1F8000BC)
    sw $v0, %lo(D_1F8000BC)($at)
    lw $s2, 0x4($s4)
    lw $t3, 0x8($s4)
    sll $t0, $s2, 2
    addu $v0, $t0, $s4
    lw $v0, 0x14($v0)
    addu $t0, $t0, $s6
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t2, 0x7($v0)
    lwr $t2, 0x4($v0)
    swl $v1, 0x3($t1)
    swr $v1, 0x0($t1)
    swl $t2, 0x7($t1)
    swr $t2, 0x4($t1)
    lhu $t2, 0x0($t1)
    lui $v1, %hi(D_1F80003A)
    lhu $v1, %lo(D_1F80003A)($v1)
    lui $t1, %hi(D_1F80003C)
    lhu $t1, %lo(D_1F80003C)($t1)
    addiu $v0, $v1, -0xB4
    addiu $v1, $v1, 0xB4
    lui $at, %hi(D_1F800048)
    sh $t2, %lo(D_1F800048)($at)
    lui $at, %hi(D_1F80004A)
    sh $v0, %lo(D_1F80004A)($at)
    lui $at, %hi(D_1F80004C)
    sh $t1, %lo(D_1F80004C)($at)
    lui $at, %hi(D_1F800050)
    sh $t2, %lo(D_1F800050)($at)
    lui $at, %hi(D_1F800052)
    sh $v1, %lo(D_1F800052)($at)
    lui $at, %hi(D_1F800054)
    sh $t1, %lo(D_1F800054)($at)
    lw $v0, 0x14($t0)
    lui $t2, 0x1F80
    ori $t2, $t2, 0x58
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, 0x3($t2)
    swr $v1, 0x0($t2)
    swl $t0, 0x7($t2)
    swr $t0, 0x4($t2)
    jal ProjectHadesRibbonEdge
     addiu $s5, $t3, -0x1
    blez $s5, .L801B4088
     nop
.L801B3F64:
    lw $v1, 0xC($s4)
    nop
    slt $v0, $s2, $v1
    bne $v0, $zero, .L801B3F80
     addiu $t2, $s2, 0x1
    addu $s2, $zero, $zero
    addiu $t2, $s2, 0x1
.L801B3F80:
    slt $v0, $t2, $v1
    bne $v0, $zero, .L801B3F90
     addu $a0, $s1, $zero
    addu $t2, $zero, $zero
.L801B3F90:
    lw $v0, %lo(D_1F800068)($s1)
    lw $v1, %lo(D_1F80006C)($s1)
    lw $a2, %lo(D_1F800070)($s1)
    lw $a3, %lo(D_1F80001C)($s1)
    lw $t0, %lo(D_1F8000B0)($s1)
    lw $t1, %lo(D_1F8000C0)($s1)
    nop
    sw $t1, %lo(D_1F8000C4)($s1)
    sll $t1, $t2, 2
    sw $v0, %lo(D_1F800088)($s1)
    addu $v0, $t1, $s4
    sw $v1, %lo(D_1F80008C)($s1)
    sw $a2, %lo(D_1F800090)($s1)
    sw $a3, %lo(D_1F800020)($s1)
    sw $t0, %lo(D_1F8000B4)($s1)
    lw $v0, 0x14($v0)
    addiu $a1, $s1, %lo(D_1F800048)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a3, 0x7($v0)
    lwr $a3, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s1)
    swr $v1, %lo(D_1F800038)($s1)
    swl $a3, %lo(D_1F80003F)($s1)
    swr $a3, %lo(D_1F80003C)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lhu $v1, %lo(D_1F80003C)($s1)
    lhu $t0, %lo(D_1F800038)($s1)
    addiu $s2, $s2, 0x1
    sh $v0, %lo(D_1F800048)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    addiu $a2, $s1, %lo(D_1F800050)
    sh $v1, %lo(D_1F80004C)($s1)
    lhu $v1, %lo(D_1F80003C)($s1)
    addiu $v0, $v0, -0xB4
    sh $v0, %lo(D_1F80004A)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    addu $t1, $t1, $s6
    sh $t0, %lo(D_1F800050)($s1)
    sh $v1, %lo(D_1F800054)($s1)
    addiu $v0, $v0, 0xB4
    sh $v0, %lo(D_1F800052)($s1)
    lw $v0, 0x14($t1)
    nop
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, %lo(D_1F80005B)($s1)
    swr $v1, %lo(D_1F800058)($s1)
    swl $t0, %lo(D_1F80005F)($s1)
    swr $t0, %lo(D_1F80005C)($s1)
    jal ProjectHadesRibbonEdge
     addiu $a3, $s1, %lo(D_1F800058)
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal DrawHadesRibbonPiece
     addu $a2, $s5, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s5, $s0
    beq $v0, $zero, .L801B3F64
     nop
.L801B4088:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B40A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B40A0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B40D0
     nop
    lhu $v0, 0xE($s3)
    lhu $v1, 0x2($s3)
    lhu $a0, 0x12($s3)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s3)
    sh $v1, 0x2($s3)
.L801B40D0:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hades 801B40FC RunHadesShaftOnTrail
# WHAT IT DOES: A task that draws a shaft of light along a trail going up or down. Nothing is known to start it.
# HOW: The shaft is 600 wide and turned by the task's angle. It stands at a distance from the task's place.
# Entry: nothing; the running task holds place, angle (stepY), distance (valueC), speed (valueD) and trail (valueE).
#        Exit: the task ends after 40 frames.
.section .text.RunHadesShaftOnTrail, "ax", @progbits
.globl RunHadesShaftOnTrail
RunHadesShaftOnTrail:
    addiu $sp, $sp, -0x38
    lui $a0, 0x1F80
    ori $a0, $a0, 0xC8
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, 0x1F80
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a2, 0x1C($s3)
    ori $a1, $a1, 0xD0
    lui $at, %hi(D_1F8000C8)
    sh $zero, %lo(D_1F8000C8)($at)
    lhu $v0, 0xE($s3)
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    lui $at, %hi(D_1F8000CC)
    sh $zero, %lo(D_1F8000CC)($at)
    lui $at, %hi(D_1F8000CA)
    sh $v0, %lo(D_1F8000CA)($at)
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $a2, $a2, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    jal RotMatrix
     addu $s0, $a2, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4264
     lui $s1, %hi(D_1F800054)
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x28
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lhu $v0, 0x14($s3)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x28
    lw $v0, 0x0($s4)
    lhu $v1, 0x4($s3)
    lui $a0, %hi(D_1F800028)
    lhu $a0, %lo(D_1F800028)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    addu $v1, $v1, $a0
    sh $v1, 0x0($v0)
    lw $v0, 0x0($s4)
    lhu $v1, 0x6($s3)
    lui $a0, %hi(D_1F80002A)
    lhu $a0, %lo(D_1F80002A)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    addu $v1, $v1, $a0
    sh $v1, 0x2($v0)
    lw $v0, 0x0($s4)
    lhu $v1, 0x8($s3)
    lui $a0, %hi(D_1F80002C)
    lhu $a0, %lo(D_1F80002C)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    addu $v1, $v1, $a0
    sh $v1, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $s0, $a1
.L801B4264:
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B4280
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x1
    j .L801B4588
     sh $v0, 0x2($s3)
.L801B4280:
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x28
    lui $a2, 0x1F80
    addiu $v0, $zero, -0x12C
    lui $at, %hi(D_1F800028)
    sh $v0, %lo(D_1F800028)($at)
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lui $at, %hi(D_1F80002C)
    sh $zero, %lo(D_1F80002C)($at)
    lui $at, %hi(D_1F800030)
    sh $v0, %lo(D_1F800030)($at)
    lui $at, %hi(D_1F800032)
    sh $zero, %lo(D_1F800032)($at)
    lui $at, %hi(D_1F800034)
    sh $zero, %lo(D_1F800034)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x28
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x30
    lui $a2, 0x1F80
    jal ApplyMatrixSV
     ori $a2, $a2, 0x30
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, 0x40
    ori $t0, $t0, 0x202
    lui $v0, 0x78
    ori $v0, $v0, 0x7878
    lui $v1, 0x1F80
    ori $v1, $v1, 0x38
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x48
    lui $a2, 0x1F80
    ori $a2, $a2, 0x50
    lui $a3, 0x1F80
    ori $a3, $a3, 0x48
    ori $s2, $zero, 0x1
    lui $at, %hi(D_1F8000A8)
    sw $t0, %lo(D_1F8000A8)($at)
    lui $at, %hi(D_1F8000B0)
    sw $v0, %lo(D_1F8000B0)($at)
    lui $at, %hi(D_1F8000AC)
    sw $v0, %lo(D_1F8000AC)($at)
    lw $s0, 0x4($s4)
    lw $t3, 0x8($s4)
    sll $v0, $s0, 2
    addu $v0, $v0, $s4
    lw $v0, 0x14($v0)
    nop
    lwl $t0, 0x3($v0)
    lwr $t0, 0x0($v0)
    lwl $t1, 0x7($v0)
    lwr $t1, 0x4($v0)
    swl $t0, 0x3($v1)
    swr $t0, 0x0($v1)
    swl $t1, 0x7($v1)
    swr $t1, 0x4($v1)
    lhu $t0, 0x0($v1)
    lui $v0, %hi(D_1F800028)
    lhu $v0, %lo(D_1F800028)($v0)
    lui $t2, %hi(D_1F80003A)
    lhu $t2, %lo(D_1F80003A)($t2)
    lui $v1, %hi(D_1F80002A)
    lhu $v1, %lo(D_1F80002A)($v1)
    lui $t1, %hi(D_1F800030)
    lhu $t1, %lo(D_1F800030)($t1)
    addu $v1, $t2, $v1
    lui $at, %hi(D_1F80004A)
    sh $v1, %lo(D_1F80004A)($at)
    lui $v1, %hi(D_1F80003C)
    lhu $v1, %lo(D_1F80003C)($v1)
    addu $v0, $t0, $v0
    lui $at, %hi(D_1F800048)
    sh $v0, %lo(D_1F800048)($at)
    lui $v0, %hi(D_1F80002C)
    lhu $v0, %lo(D_1F80002C)($v0)
    addu $t0, $t0, $t1
    lui $at, %hi(D_1F800050)
    sh $t0, %lo(D_1F800050)($at)
    lui $t0, %hi(D_1F800034)
    lhu $t0, %lo(D_1F800034)($t0)
    addu $v0, $v1, $v0
    lui $at, %hi(D_1F80004C)
    sh $v0, %lo(D_1F80004C)($at)
    lui $v0, %hi(D_1F800032)
    lhu $v0, %lo(D_1F800032)($v0)
    addu $v1, $v1, $t0
    lui $at, %hi(D_1F800054)
    sh $v1, %lo(D_1F800054)($at)
    addu $t2, $t2, $v0
    lui $at, %hi(D_1F800052)
    sh $t2, %lo(D_1F800052)($at)
    jal ProjectHadesRibbonEdge
     addiu $s5, $t3, -0x1
    blez $s5, .L801B4540
     nop
    lui $s6, 0x1F80
    ori $s6, $s6, 0x48
.L801B4434:
    lw $v1, 0xC($s4)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B4450
     addiu $t2, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t2, $s0, 0x1
.L801B4450:
    slt $v0, $t2, $v1
    bne $v0, $zero, .L801B4460
     addu $a0, $s1, $zero
    addu $t2, $zero, $zero
.L801B4460:
    addu $a1, $s6, $zero
    addiu $a2, $s1, %lo(D_1F800050)
    lw $v0, %lo(D_1F800068)($s1)
    lw $v1, %lo(D_1F80006C)($s1)
    lw $t0, %lo(D_1F80001C)($s1)
    lw $t1, %lo(D_1F8000B0)($s1)
    addu $a3, $s6, $zero
    sw $v0, %lo(D_1F800088)($s1)
    sll $v0, $t2, 2
    addu $v0, $v0, $s4
    sw $v1, %lo(D_1F80008C)($s1)
    sw $t0, %lo(D_1F800020)($s1)
    sw $t1, %lo(D_1F8000B4)($s1)
    lw $v0, 0x14($v0)
    addiu $s0, $s0, 0x1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s1)
    swr $v1, %lo(D_1F800038)($s1)
    swl $t0, %lo(D_1F80003F)($s1)
    swr $t0, %lo(D_1F80003C)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lhu $t0, %lo(D_1F800028)($s1)
    lhu $v1, %lo(D_1F80003A)($s1)
    lhu $t1, %lo(D_1F80002A)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F800048)($s1)
    lhu $v0, %lo(D_1F80003C)($s1)
    lhu $t0, %lo(D_1F80002C)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F80004A)($s1)
    lhu $v1, %lo(D_1F800038)($s1)
    lhu $t1, %lo(D_1F800030)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F80004C)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    lhu $t0, %lo(D_1F800032)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F800050)($s1)
    lhu $v1, %lo(D_1F80003C)($s1)
    lhu $t1, %lo(D_1F800034)($s1)
    addu $v0, $v0, $t0
    addu $v1, $v1, $t1
    sh $v0, %lo(D_1F800052)($s1)
    jal ProjectHadesRibbonEdge
     sh $v1, %lo(D_1F800054)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal DrawHadesShaftPiece
     addu $a2, $s5, $zero
    addiu $s2, $s2, 0x1
    slt $v0, $s5, $s2
    beq $v0, $zero, .L801B4434
     nop
.L801B4540:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B4558
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4558:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4588
     nop
    lhu $v0, 0x6($s3)
    lhu $v1, 0x2($s3)
    lhu $a0, 0x18($s3)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x6($s3)
    sh $v1, 0x2($s3)
.L801B4588:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hades 801B45B4 HoldHadesBattleValue
# WHAT IT DOES: A task that sets one value of the battle to 320 in every frame. Nothing is known to start it.
# HOW: What the value does there is not known. The task never ends by itself.
# Entry: nothing; the running task. Exit: nothing.
.section .text.HoldHadesBattleValue, "ax", @progbits
.globl HoldHadesBattleValue
HoldHadesBattleValue:
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    ori $v0, $zero, 0x140
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    bne $v1, $zero, .L801B45F8
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lhu $v1, 0x2($v0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($v0)
.L801B45F8:
    jr $ra
     nop
