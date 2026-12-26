# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B7594 RunHadesLightWall
# WHAT IT DOES: A task that draws the wall of light, which shoots up, turns all white and goes out.
# HOW: The trail gets four points, in the frames 0, 2, 3 and 4, and the wall stands on them, one storey between two. Then the
#      upper colour goes to the lower one in eight frames, stays there for six, and both go to black in ten.
# Entry: nothing; the running task holds the place, the height of a storey (stepD) and the trail (valueE). Exit: the task
#        ends after 29 frames.
.section .text.RunHadesLightWall, "ax", @progbits
.globl RunHadesLightWall
RunHadesLightWall:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x24($sp)
    lui $s1, %hi(D_1F80003A)
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x1C($s4)
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $s3, $v0, $v1
    sll $a0, $a0, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B7680
     addu $a3, $a0, $v0
    lh $v0, 0x2($s4)
    nop
    beq $v0, $zero, .L801B763C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x2
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B7680
     nop
.L801B763C:
    lw $v0, 0x0($s3)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    lwl $a0, 0xB($s4)
    lwr $a0, 0x8($s4)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s3)
    addu $a0, $s3, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $a3, $a1
.L801B7680:
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B7698
     addu $v1, $v0, $zero
    j .L801B7970
     addiu $v0, $v1, 0x1
.L801B7698:
    addu $a0, $s1, $zero
    ori $a1, $s1, 0x38
    ori $a2, $zero, 0x20
    ori $a3, $zero, 0xBB8
    lui $v1, %hi(wall_colour_end)
    lw $v1, %lo(wall_colour_end)($v1)
    lui $v0, %hi(wall_colour_start)
    lw $v0, %lo(wall_colour_start)($v0)
    ori $s2, $zero, 0x1
    sw $v1, %lo(D_1F8000A8)($s1)
    sw $v0, %lo(D_1F8000B0)($s1)
    sw $v0, %lo(D_1F8000AC)($s1)
    lw $s0, 0x4($s3)
    lw $v1, 0x8($s3)
    sll $v0, $s0, 2
    addu $v0, $v0, $s3
    lw $v0, 0x14($v0)
    nop
    lwl $t0, 0x3($v0)
    lwr $t0, 0x0($v0)
    lwl $t1, 0x7($v0)
    lwr $t1, 0x4($v0)
    swl $t0, %lo(D_1F80003B)($s1)
    swr $t0, %lo(D_1F800038)($s1)
    swl $t1, %lo(D_1F80003F)($s1)
    swr $t1, %lo(D_1F80003C)($s1)
    jal PlaceHadesWallRing
     addiu $s5, $v1, -0x1
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    jal SetRotMatrix
     nop
    lui $a0, %hi(ground_view)
    addiu $a0, $a0, %lo(ground_view)
    jal SetTransMatrix
     nop
    addu $a0, $s1, $zero
    jal ProjectHadesWallRing
     ori $a1, $zero, 0x20
    blez $s5, .L801B7824
     nop
    lui $s7, %hi(wall_screen_last)
    addiu $s7, $s7, %lo(wall_screen_last)
    lui $s6, %hi(wall_screen_now)
    addiu $s6, $s6, %lo(wall_screen_now)
.L801B774C:
    lw $v1, 0xC($s3)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B7768
     addiu $a0, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $a0, $s0, 0x1
.L801B7768:
    slt $v0, $a0, $v1
    bne $v0, $zero, .L801B7778
     addu $t2, $zero, $zero
    addu $a0, $zero, $zero
.L801B7778:
    addu $t1, $zero, $zero
    lw $v0, %lo(D_1F80001C)($s1)
    lw $v1, %lo(D_1F8000B0)($s1)
    addu $t0, $s7, $zero
    sw $v0, %lo(D_1F800020)($s1)
    sll $v0, $a0, 2
    addu $v0, $v0, $s3
    sw $v1, %lo(D_1F8000B4)($s1)
    lw $v0, 0x14($v0)
    addu $a3, $s6, $zero
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s1)
    swr $v1, %lo(D_1F800038)($s1)
    swl $a0, %lo(D_1F80003F)($s1)
    swr $a0, %lo(D_1F80003C)($s1)
.L801B77C0:
    lw $v0, 0x0($a3)
    addiu $a3, $a3, 0x4
    addiu $t2, $t2, 0x1
    sw $v0, 0x0($t0)
    lhu $v0, %lo(D_1F80003A)($s1)
    addiu $t0, $t0, 0x4
    lui $at, %hi(D_801F74D2)
    addiu $at, $at, %lo(D_801F74D2)
    addu $at, $at, $t1
    sh $v0, 0x0($at)
    slti $v0, $t2, 0x20
    bne $v0, $zero, .L801B77C0
     addiu $t1, $t1, 0x8
    addu $a0, $s1, $zero
    jal ProjectHadesWallRing
     ori $a1, $zero, 0x20
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    addu $a2, $s5, $zero
    jal DrawHadesWallPiece
     ori $a3, $zero, 0x20
    addiu $s2, $s2, 0x1
    slt $v0, $s5, $s2
    beq $v0, $zero, .L801B774C
     addiu $s0, $s0, 0x1
.L801B7824:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7974
     nop
    lh $a1, 0x2($s4)
    nop
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L801B7964
     addiu $a1, $a1, -0x2
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L801B7870
     addiu $a1, $a1, -0x3
    lhu $v0, 0x6($s4)
    lhu $v1, 0x1A($s4)
    nop
    addu $v0, $v0, $v1
    j .L801B7964
     sh $v0, 0x6($s4)
.L801B7870:
    slti $v0, $a1, 0x8
    beq $v0, $zero, .L801B78B8
     addiu $v0, $a1, 0x1
    sll $s0, $v0, 9
    slti $v0, $s0, 0x1001
    bne $v0, $zero, .L801B7890
     nop
    ori $s0, $zero, 0x1000
.L801B7890:
    lui $a0, %hi(wall_far_colour)
    lbu $a0, %lo(wall_far_colour)($a0)
    lui $a1, %hi(D_801F1171)
    lbu $a1, %lo(D_801F1171)($a1)
    lui $a2, %hi(D_801F1172)
    lbu $a2, %lo(D_801F1172)($a2)
    jal SetFarColor
     nop
    j .L801B793C
     nop
.L801B78B8:
    addiu $a1, $a1, -0x8
    slti $v0, $a1, 0x6
    beq $v0, $zero, .L801B78F4
     addiu $a1, $a1, -0x6
    lui $a1, %hi(wall_far_colour)
    addiu $a1, $a1, %lo(wall_far_colour)
    lui $a0, %hi(wall_base_colour)
    addiu $a0, $a0, %lo(wall_base_colour)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    nop
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    j .L801B7964
     nop
.L801B78F4:
    slti $v0, $a1, 0xA
    beq $v0, $zero, .L801B795C
     sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $a1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(wall_far_colour)
    addiu $a0, $a0, %lo(wall_far_colour)
    lui $a2, %hi(wall_colour_start)
    addiu $a2, $a2, %lo(wall_colour_start)
    jal DpqColor
     addu $a1, $s0, $zero
.L801B793C:
    lui $a0, %hi(wall_base_colour)
    addiu $a0, $a0, %lo(wall_base_colour)
    lui $a2, %hi(wall_colour_end)
    addiu $a2, $a2, %lo(wall_colour_end)
    jal DpqColor
     addu $a1, $s0, $zero
    j .L801B7964
     nop
.L801B795C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B7964:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
.L801B7970:
    sh $v0, 0x2($s4)
.L801B7974:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_hades 801B79A4 StartHadesLightWall
# WHAT IT DOES: A task that starts the wall of light after eight frames.
# HOW: The wall takes the last trail, with room for five points.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesLightWall, "ax", @progbits
.globl StartHadesLightWall
StartHadesLightWall:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B7A58
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B7A48
     nop
    lui $a0, %hi(RunHadesLightWall)
    addiu $a0, $a0, %lo(RunHadesLightWall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    addiu $v1, $zero, -0xD48
    sh $v1, 0x1A($v0)
    ori $v1, $zero, 0x1F
    sh $zero, 0x8($v0)
    sh $zero, 0x4($v0)
    sh $zero, 0x6($v0)
    sh $v1, 0x1C($v0)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_801F33C8)
    sw $v0, %lo(D_801F33C8)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F33C4)
    sw $zero, %lo(D_801F33C4)($at)
    lui $at, %hi(D_801F33C0)
    sw $zero, %lo(D_801F33C0)($at)
    lui $at, %hi(D_801F33BC)
    sw $zero, %lo(D_801F33BC)($at)
    sh $v0, 0x0($s0)
.L801B7A48:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B7A58:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
