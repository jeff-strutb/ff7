# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B4F70 DrawWaterkickTrailTask
# WHAT IT DOES: Draws the trail of Tifa's foot in the water kick.
# HOW: The foot goes round her other foot, both taken at the height of the ground. The point for the middle line lies 300 beyond the
#      foot, those of the sides at the foot, 60 and 10 above the ground; the points in between are filled in. From the
#      frame in stepD on five points go in each frame. The task ends with the last one, at the latest at frame 12. The frame it was made
#      in draws nothing.
# Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
.section .text.DrawWaterkickTrailTask, "ax", @progbits
.globl DrawWaterkickTrailTask
DrawWaterkickTrailTask:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s5, 0x54($sp)
    lui $s5, %hi(D_1F8000D0)
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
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
    addu $s4, $v0, $v1
    addu $s7, $v0, $a0
    addiu $v1, $v1, 0x1B0
    addu $s6, $v0, $v1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 7
    lui $v1, %hi(trail_line_points)
    addiu $v1, $v1, %lo(trail_line_points)
    addu $s0, $v0, $v1
    addiu $a0, $v1, 0x180
    addu $a0, $v0, $a0
    addiu $v1, $v1, 0x300
    sw $a0, 0x28($sp)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B5258
     sw $v0, 0x30($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x34
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    ori $a2, $a2, 0x4C
    lui $s1, 0x1F80
    ori $s1, $s1, 0x44
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    lui $s2, %hi(actor_part_nodes)
    addiu $s2, $s2, %lo(actor_part_nodes)
    lui $at, %hi(D_1F800034)
    sh $zero, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $zero, %lo(D_1F800038)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s2
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x340
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $a2, $a2, 0x44
    lui $at, %hi(D_1F80004E)
    sh $zero, %lo(D_1F80004E)($at)
    sh $zero, 0x0($s3)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $zero, %lo(D_1F800038)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s2
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x4AC
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    sw $zero, 0x1C($sp)
    lh $v0, 0x0($s1)
    lui $a2, %hi(D_1F80004C)
    lh $a2, %lo(D_1F80004C)($a2)
    lui $v1, %hi(D_1F800048)
    lh $v1, %lo(D_1F800048)($v1)
    lui $a3, %hi(D_1F800050)
    lh $a3, %lo(D_1F800050)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x18($sp)
    jal func_80039EC4
     sw $v1, 0x20($sp)
    addu $a0, $s4, $zero
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x44
    lui $a3, 0x1F80
    lw $v0, 0x18($sp)
    lw $t0, 0x20($sp)
    ori $s0, $zero, 0x80
    sw $s0, 0x10($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x0($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F800048)
    lhu $v1, %lo(D_1F800048)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800048)
    sh $v1, %lo(D_1F800048)($at)
    jal WaterkickTrailPointAdd
     ori $a3, $a3, 0x4C
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $a2, $a2, 0x44
    sh $zero, 0x0($s3)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $zero, %lo(D_1F800038)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s2
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x4AC
    addu $a0, $s7, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x44
    lui $a3, 0x1F80
    ori $a3, $a3, 0x4C
    lw $a1, 0x28($sp)
    addiu $v0, $zero, -0x3C
    lui $at, %hi(D_1F800046)
    sh $v0, %lo(D_1F800046)($at)
    jal WaterkickTrailPointAdd
     sw $s0, 0x10($sp)
    addu $a0, $s6, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x44
    lui $a3, 0x1F80
    ori $a3, $a3, 0x4C
    lw $a1, 0x30($sp)
    addiu $v0, $zero, -0xA
    lui $at, %hi(D_1F800046)
    sh $v0, %lo(D_1F800046)($at)
    jal WaterkickTrailPointAdd
     sw $s0, 0x10($sp)
.L801B5258:
    lh $v0, 0x2($fp)
    nop
    bne $v0, $zero, .L801B527C
     addu $v1, $v0, $zero
    j .L801B54B0
     addiu $v0, $v1, 0x1
.L801B5270:
    addiu $v0, $zero, -0x1
    j .L801B54A4
     sh $v0, 0x0($fp)
.L801B527C:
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
    lui $a0, 0x1F80
    lui $at, %hi(D_1F8000B4)
    sw $v0, %lo(D_1F8000B4)($at)
    lui $v0, 0x6
    lui $at, %hi(D_1F8000BC)
    sw $v0, %lo(D_1F8000BC)($at)
    lui $at, %hi(D_1F8000B8)
    sw $v0, %lo(D_1F8000B8)($at)
    lui $at, %hi(D_1F8000C4)
    sw $a1, %lo(D_1F8000C4)($at)
    lui $at, %hi(D_1F8000CC)
    sw $v1, %lo(D_1F8000CC)($at)
    lui $at, %hi(D_1F8000C8)
    sw $v1, %lo(D_1F8000C8)($at)
    lw $s0, 0x4($s4)
    ori $s1, $zero, 0x1
    sll $v1, $s0, 2
    addu $v0, $v1, $s7
    lw $a1, 0x18($v0)
    addu $v0, $v1, $s6
    addu $v1, $v1, $s4
    lw $a2, 0x18($v0)
    lw $v0, 0x8($s4)
    lw $a3, 0x18($v1)
    jal TransformBeatRushPoints
     addiu $s2, $v0, -0x1
    blez $s2, .L801B53BC
     nop
.L801B531C:
    lw $v1, 0xC($s4)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B5338
     addiu $t1, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t1, $s0, 0x1
.L801B5338:
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B5348
     addu $a0, $s5, $zero
    addu $t1, $zero, $zero
.L801B5348:
    lw $v0, %lo(D_1F800074)($s5)
    lw $v1, %lo(D_1F800078)($s5)
    lw $a1, %lo(D_1F80007C)($s5)
    lw $a2, %lo(D_1F800024)($s5)
    lw $a3, %lo(D_1F8000BC)($s5)
    lw $t0, %lo(D_1F8000CC)($s5)
    sw $v1, %lo(D_1F800098)($s5)
    sll $v1, $t1, 2
    sw $v0, %lo(D_1F800094)($s5)
    addu $v0, $v1, $s7
    sw $a1, %lo(D_1F80009C)($s5)
    sw $a2, %lo(D_1F800028)($s5)
    sw $a3, %lo(D_1F8000C0)($s5)
    sw $t0, %lo(D_1F8000D0)($s5)
    lw $a1, 0x18($v0)
    addu $v0, $v1, $s6
    addu $v1, $v1, $s4
    lw $a2, 0x18($v0)
    lw $a3, 0x18($v1)
    jal TransformBeatRushPoints
     addiu $s0, $s0, 0x1
    addu $a0, $s5, $zero
    addu $a1, $s1, $zero
    jal DrawBeatRushTrailStep
     addu $a2, $s2, $zero
    addiu $s1, $s1, 0x1
    slt $v0, $s2, $s1
    beq $v0, $zero, .L801B531C
     nop
.L801B53BC:
    lh $v0, 0x2($fp)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B53D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B53D4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B54B4
     nop
    lh $v0, 0x2($fp)
    lh $v1, 0x1A($fp)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B54A4
     nop
    addu $s0, $zero, $zero
.L801B5404:
    lw $v0, 0x4($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s4)
    lw $v0, 0x4($s7)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s7)
    lw $v0, 0x4($s6)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s6)
    lw $v0, 0x8($s4)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s4)
    lw $v0, 0x8($s7)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s7)
    lw $v0, 0x8($s6)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s6)
    lw $v0, 0x4($s4)
    lw $v1, 0xC($s4)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B5488
     nop
    sw $zero, 0x4($s6)
    sw $zero, 0x4($s7)
    sw $zero, 0x4($s4)
.L801B5488:
    lw $v0, 0x8($s4)
    nop
    beq $v0, $zero, .L801B5270
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B5404
     nop
.L801B54A4:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
.L801B54B0:
    sh $v0, 0x2($fp)
.L801B54B4:
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_tifa 801B54E8 DirectWaterkickTask
# WHAT IT DOES: The timetable of the water kick.
# HOW: The trail and its sound start at frame 0. At 5 the place of the hit is taken, 320 above the foot, and the sparks start. At 6 come the
#      picture of the hit, six to nine splashes round it, the sound, a ring of light and the hit on the target; at 8 a second, smaller
#      ring. The task ends at frame 16.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectWaterkickTask, "ax", @progbits
.globl DirectWaterkickTask
DirectWaterkickTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B5C48
     sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B584C
     lui $s5, %hi(D_1F800038)
    lui $a0, %hi(HitPictureTask)
    addiu $a0, $a0, %lo(HitPictureTask)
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
    jal func_80042BE0
     lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    ori $s0, $zero, 0x1400
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5660
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B5660:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $s4, $v0, 0x1100
    mult $s4, $s0
    ori $v0, $zero, 0x1
    sh $v0, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5698
     addu $s0, $zero, $zero
    addiu $v0, $v1, 0x3
.L801B5698:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $s4, $v0, 0x6
    blez $s4, .L801B5830
     nop
    lui $s3, 0x5D9F
    ori $s3, $s3, 0x7391
    ori $s6, $zero, 0xDC0
.L801B56BC:
    lui $a0, %hi(SplashPictureTask)
    addiu $a0, $a0, %lo(SplashPictureTask)
    jal StartEffectTask
     addiu $s0, $s0, 0x1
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
    jal func_80042BE0
     nop
    mult $v0, $s3
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x15E
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x15E
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s3
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x15E
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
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
    addiu $v0, $v0, 0xA00
    mult $v0, $s6
    ori $v0, $zero, 0x1
    sh $v0, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    slt $v0, $s0, $s4
    bne $v0, $zero, .L801B56BC
     nop
.L801B5830:
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x125
    lh $v1, 0x2($s2)
.L801B584C:
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B5984
     ori $v0, $zero, 0x6
    ori $a1, $s5, 0x34
    lui $a2, %hi(rays_middle)
    addiu $a2, $a2, %lo(rays_middle)
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $v0, $zero, 0xC8
    sh $zero, %lo(D_1F800034)($s5)
    sh $v0, %lo(D_1F800036)($s5)
    sh $zero, %lo(D_1F800038)($s5)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80152300)
    addiu $v0, $v0, %lo(D_80152300)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    lh $a0, 0x14($s2)
    ori $s0, $zero, 0x63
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
     addiu $a2, $s2, 0x4
    lui $v0, %hi(D_801F3D62)
    lhu $v0, %lo(D_801F3D62)($v0)
    lui $a0, %hi(TifaSparkBurstTask)
    addiu $a0, $a0, %lo(TifaSparkBurstTask)
    addiu $v0, $v0, -0x140
    jal StartEffectTask
     sh $v0, 0x6($s2)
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
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    ori $v0, $zero, 0x32
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x10E
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x3
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x14
    sh $v0, 0x12($s1)
    ori $v0, $zero, 0xA
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x6
    sh $v0, 0x1A($s1)
    addiu $v1, $v1, 0x948
.L801B596C:
    sh $zero, 0x0($v1)
    addiu $s0, $s0, -0x1
    bgez $s0, .L801B596C
     addiu $v1, $v1, -0x18
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x6
.L801B5984:
    bne $v1, $v0, .L801B59E8
     nop
    lui $a0, %hi(DrawWaterkickRingTask)
    addiu $a0, $a0, %lo(DrawWaterkickRingTask)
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
    ori $v0, $zero, 0xB75
    sh $v0, 0xE($s1)
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x9
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x5
    sh $v0, 0x1A($s1)
.L801B59E8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B5A54
     nop
    lui $a0, %hi(DrawWaterkickRingTask)
    addiu $a0, $a0, %lo(DrawWaterkickRingTask)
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
    ori $v0, $zero, 0x898
    sh $v0, 0xE($s1)
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x7
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x3
    sh $v0, 0x1A($s1)
.L801B5A54:
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B5C04
     nop
    lui $a0, %hi(DrawWaterkickTrailTask)
    addiu $a0, $a0, %lo(DrawWaterkickTrailTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x7
    lui $a2, %hi(trail_lines)
    addiu $a2, $a2, %lo(trail_lines)
    lui $a0, %hi(trail_next_line)
    lhu $a0, %lo(trail_next_line)($a0)
    lui $v1, %hi(trail_next_line)
    lw $v1, %lo(trail_next_line)($v1)
    ori $a1, $zero, 0x14
    sh $v0, 0x1A($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sh $a0, 0x18($s1)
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
    bne $v1, $zero, .L801B5B0C
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B5B0C:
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
    bne $v0, $zero, .L801B5B78
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B5B78:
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
    bne $v0, $zero, .L801B5BE4
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B5BE4:
    lui $a0, %hi(tifa_targets)
    lw $a0, %lo(tifa_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xE7
.L801B5C04:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B5C20
     nop
    lh $a0, 0x14($s2)
    jal ShowTargetHit
     nop
.L801B5C20:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B5C38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B5C38:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B5C48:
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
