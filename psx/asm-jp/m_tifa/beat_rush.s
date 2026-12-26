# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B36F4 DrawBeatRushTrailTask
# WHAT IT DOES: Draws the trail of Tifa's hand in Beat Rush.
# HOW: Until the frame in stepD each frame adds a point to the three lines, from places beside the hand. From then on the
#      oldest point goes in each frame, and with the last one the task ends. The frame it was made in draws nothing.
# Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
.section .text.DrawBeatRushTrailTask, "ax", @progbits
.globl DrawBeatRushTrailTask
DrawBeatRushTrailTask:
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
    bne $a0, $zero, .L801B393C
     sw $v0, 0x18($sp)
    lh $v0, 0x2($fp)
    lh $v1, 0x1A($fp)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B393C
     lui $s3, 0x1F80
    ori $s3, $s3, 0x34
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    addiu $v0, $zero, -0xAA
    addiu $s1, $zero, -0x50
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
.L801B393C:
    lh $v0, 0x2($fp)
    nop
    bne $v0, $zero, .L801B3954
     addu $v1, $v0, $zero
    j .L801B3B4C
     addiu $v0, $v1, 0x1
.L801B3954:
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
    blez $s2, .L801B3A7C
     nop
.L801B39DC:
    lw $v1, 0xC($s5)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B39F8
     addiu $t1, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t1, $s0, 0x1
.L801B39F8:
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B3A08
     addu $a0, $s4, $zero
    addu $t1, $zero, $zero
.L801B3A08:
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
    beq $v0, $zero, .L801B39DC
     nop
.L801B3A7C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3B50
     nop
    lh $v0, 0x2($fp)
    lh $v1, 0x1A($fp)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3B40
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
    bne $v0, $zero, .L801B3B2C
     nop
    sw $zero, 0x4($s6)
    sw $zero, 0x4($s7)
    sw $zero, 0x4($s5)
.L801B3B2C:
    lw $v0, 0x8($s5)
    nop
    bne $v0, $zero, .L801B3B40
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B3B40:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
.L801B3B4C:
    sh $v0, 0x2($fp)
.L801B3B50:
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

# @routine m_tifa 801B3B84 DirectBeatRushTask
# WHAT IT DOES: The timetable of Beat Rush.
# HOW: Trails start at frames 1 and 7. At frames 5, 9 and 12 the picture of a hit shows near the hand with a sound, the last one
#      larger. Dust rises at 5 and 12, and at 12 the target is hit. The task ends at frame 20.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectBeatRushTask, "ax", @progbits
.globl DirectBeatRushTask
DirectBeatRushTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B414C
     sw $s0, 0x10($sp)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L801B3BE8
     lui $s2, %hi(D_1F800038)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B3BE8
     ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B3DCC
     ori $v0, $zero, 0x1
.L801B3BE8:
    lui $a0, %hi(HitPictureTask)
    addiu $a0, $a0, %lo(HitPictureTask)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $a1, $s2, 0x34
    addiu $a2, $s1, 0x4
    ori $s0, $s0, 0x851F
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    addiu $v0, $zero, -0x12C
    sh $zero, %lo(D_1F800034)($s2)
    sh $zero, %lo(D_1F800036)($s2)
    sh $v0, %lo(D_1F800038)($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_801524D4)
    addiu $v0, $v0, %lo(D_801524D4)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    jal func_80042BE0
     nop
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
    sra $v1, $v0, 31
    lhu $a1, 0x8($s1)
    nop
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
    sh $a1, 0x8($s1)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B3D6C
     ori $s0, $zero, 0x1400
    jal func_80042BE0
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    j .L801B3D94
     addiu $v0, $v0, 0x1000
.L801B3D6C:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3D88
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B3D88:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA00
.L801B3D94:
    mult $s0, $v0
    addiu $a0, $s1, 0x4
    ori $v0, $zero, 0x2
    sh $v0, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0xC($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x15B
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1
.L801B3DCC:
    bne $v1, $v0, .L801B3F54
     nop
    lui $a0, %hi(DrawBeatRushTrailTask)
    addiu $a0, $a0, %lo(DrawBeatRushTrailTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x4
    lui $a2, %hi(trail_lines)
    addiu $a2, $a2, %lo(trail_lines)
    lui $a0, %hi(trail_next_line)
    lhu $a0, %lo(trail_next_line)($a0)
    lui $v1, %hi(trail_next_line)
    lw $v1, %lo(trail_next_line)($v1)
    ori $a1, $zero, 0x5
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
    bne $v1, $zero, .L801B3E7C
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B3E7C:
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
    bne $v0, $zero, .L801B3EE8
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B3EE8:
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
    bne $v0, $zero, .L801B3F54
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B3F54:
    lh $s0, 0x2($s3)
    ori $v0, $zero, 0x7
    bne $s0, $v0, .L801B40E0
     nop
    lui $a0, %hi(DrawBeatRushTrailTask)
    addiu $a0, $a0, %lo(DrawBeatRushTrailTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x6
    lui $a0, %hi(trail_next_line)
    lhu $a0, %lo(trail_next_line)($a0)
    lui $v1, %hi(trail_next_line)
    lw $v1, %lo(trail_next_line)($v1)
    lui $a1, %hi(trail_lines)
    addiu $a1, $a1, %lo(trail_lines)
    sh $v0, 0x1A($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sh $a0, 0x18($s1)
    addu $a0, $v0, $a1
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
    sw $s0, 0x0($at)
    bne $v1, $zero, .L801B4008
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B4008:
    lui $v0, %hi(trail_next_line)
    lw $v0, %lo(trail_next_line)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $v1, $a1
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
    sw $s0, 0x0($at)
    bne $v0, $zero, .L801B4074
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B4074:
    lui $v0, %hi(trail_next_line)
    lw $v0, %lo(trail_next_line)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $v1, $a1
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
    sw $s0, 0x0($at)
    bne $v0, $zero, .L801B40E0
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B40E0:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L801B40F8
     ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B4124
     nop
.L801B40F8:
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B4124
     nop
    lh $a0, 0x14($s3)
    jal ShowTargetHit
     nop
.L801B4124:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B413C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B413C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B414C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
