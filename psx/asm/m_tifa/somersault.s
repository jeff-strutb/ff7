# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B416C DrawSomersaultTrailTask
# WHAT IT DOES: Draws the trail of Tifa's foot in the somersault.
# HOW: Until the frame in stepD the way from her body to the foot gives a point 600 away for the middle line and one 300 away for each of
#      the sides; the points in between are filled in. From then on the oldest point goes in each frame, and with the last one the task
#      ends. The frame it was made in draws nothing.
# Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
.section .text.DrawSomersaultTrailTask, "ax", @progbits
.globl DrawSomersaultTrailTask
DrawSomersaultTrailTask:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x4C($sp)
    lui $s3, %hi(D_1F8000D0)
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lui $v1, %hi(trail_lines)
    addiu $v1, $v1, %lo(trail_lines)
    lh $a1, 0x18($s5)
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
    addu $fp, $v0, $v1
    addiu $a0, $v1, 0x180
    addu $a0, $v0, $a0
    addiu $v1, $v1, 0x300
    sw $a0, 0x28($sp)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B4550
     sw $v0, 0x30($sp)
    lh $v0, 0x2($s5)
    lh $v1, 0x1A($s5)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B4550
     lui $s1, 0x1F80
    ori $s1, $s1, 0x4C
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    ori $a2, $a2, 0x4C
    lui $s2, 0x1F80
    ori $s2, $s2, 0x3C
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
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
    addu $a0, $a0, $s0
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x34
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $a2, $a2, 0x44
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
    addu $a0, $a0, $s0
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x4AC
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    lui $v0, %hi(D_1F800044)
    lh $v0, %lo(D_1F800044)($v0)
    lh $v1, 0x0($s1)
    lui $a2, %hi(D_1F80004E)
    lh $a2, %lo(D_1F80004E)($a2)
    lui $a3, %hi(D_1F800050)
    lh $a3, %lo(D_1F800050)($a3)
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lui $v0, %hi(D_1F800046)
    lh $v0, %lo(D_1F800046)($v0)
    lui $v1, %hi(D_1F800048)
    lh $v1, %lo(D_1F800048)($v1)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x1C($sp)
    jal func_8003A08C
     sw $v1, 0x20($sp)
    addu $a0, $s4, $zero
    addu $a1, $fp, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x3C
    lui $a3, 0x1F80
    lw $v0, 0x18($sp)
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    ori $s0, $zero, 0xC0
    sw $s0, 0x10($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x0($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80003C)
    sh $v1, %lo(D_1F80003C)($at)
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_1F80004E)
    lhu $v1, %lo(D_1F80004E)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80003E)
    sh $v1, %lo(D_1F80003E)($at)
    sll $v1, $t1, 2
    addu $v1, $v1, $t1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_1F800050)
    lhu $v1, %lo(D_1F800050)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800040)
    sh $v1, %lo(D_1F800040)($at)
    jal SomersaultTrailPointAdd
     ori $a3, $a3, 0x4C
    addu $a0, $s7, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x3C
    lui $a3, 0x1F80
    lw $a1, 0x28($sp)
    lw $v0, 0x18($sp)
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x0($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F80004E)
    lhu $v1, %lo(D_1F80004E)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80003E)
    sh $v1, %lo(D_1F80003E)($at)
    sll $v1, $t1, 2
    addu $v1, $v1, $t1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F800050)
    lhu $v1, %lo(D_1F800050)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800040)
    sh $v1, %lo(D_1F800040)($at)
    jal SomersaultTrailPointAdd
     ori $a3, $a3, 0x4C
    addu $a0, $s6, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x3C
    lui $a3, 0x1F80
    lw $a1, 0x30($sp)
    lw $v0, 0x18($sp)
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x0($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F80004E)
    lhu $v1, %lo(D_1F80004E)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80003E)
    sh $v1, %lo(D_1F80003E)($at)
    sll $v1, $t1, 2
    addu $v1, $v1, $t1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F800050)
    lhu $v1, %lo(D_1F800050)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800040)
    sh $v1, %lo(D_1F800040)($at)
    jal SomersaultTrailPointAdd
     ori $a3, $a3, 0x4C
.L801B4550:
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B4568
     addu $v1, $v0, $zero
    j .L801B4760
     addiu $v0, $v1, 0x1
.L801B4568:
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
    addu $a0, $s3, $zero
    sw $v0, %lo(D_1F8000B4)($s3)
    lui $v0, 0x6
    sw $v0, %lo(D_1F8000BC)($s3)
    sw $v0, %lo(D_1F8000B8)($s3)
    sw $a1, %lo(D_1F8000C4)($s3)
    sw $v1, %lo(D_1F8000CC)($s3)
    sw $v1, %lo(D_1F8000C8)($s3)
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
    blez $s2, .L801B4690
     nop
.L801B45F0:
    lw $v1, 0xC($s4)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B460C
     addiu $t1, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t1, $s0, 0x1
.L801B460C:
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B461C
     addu $a0, $s3, $zero
    addu $t1, $zero, $zero
.L801B461C:
    lw $v0, %lo(D_1F800074)($s3)
    lw $v1, %lo(D_1F800078)($s3)
    lw $a1, %lo(D_1F80007C)($s3)
    lw $a2, %lo(D_1F800024)($s3)
    lw $a3, %lo(D_1F8000BC)($s3)
    lw $t0, %lo(D_1F8000CC)($s3)
    sw $v1, %lo(D_1F800098)($s3)
    sll $v1, $t1, 2
    sw $v0, %lo(D_1F800094)($s3)
    addu $v0, $v1, $s7
    sw $a1, %lo(D_1F80009C)($s3)
    sw $a2, %lo(D_1F800028)($s3)
    sw $a3, %lo(D_1F8000C0)($s3)
    sw $t0, %lo(D_1F8000D0)($s3)
    lw $a1, 0x18($v0)
    addu $v0, $v1, $s6
    addu $v1, $v1, $s4
    lw $a2, 0x18($v0)
    lw $a3, 0x18($v1)
    jal TransformBeatRushPoints
     addiu $s0, $s0, 0x1
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal DrawBeatRushTrailStep
     addu $a2, $s2, $zero
    addiu $s1, $s1, 0x1
    slt $v0, $s2, $s1
    beq $v0, $zero, .L801B45F0
     nop
.L801B4690:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4764
     nop
    lh $v0, 0x2($s5)
    lh $v1, 0x1A($s5)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4754
     nop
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
    bne $v0, $zero, .L801B4740
     nop
    sw $zero, 0x4($s6)
    sw $zero, 0x4($s7)
    sw $zero, 0x4($s4)
.L801B4740:
    lw $v0, 0x8($s4)
    nop
    bne $v0, $zero, .L801B4754
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B4754:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
.L801B4760:
    sh $v0, 0x2($s5)
.L801B4764:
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

# @routine m_tifa 801B4798 DirectSomersaultTask
# WHAT IT DOES: The timetable of the somersault.
# HOW: The trail starts at frame 11. At 12 the picture of a hit, its sounds and the sparks start at the middle of the target, not higher
#      than the foot. Frames 12 and 13 send out eight rays each into random ways, with a side way at a right angle to each. The target is
#      hit at 13; at 14 comes the flash, and dust rises. The task ends at frame 28.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectSomersaultTask, "ax", @progbits
.globl DirectSomersaultTask
DirectSomersaultTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x80
    sw $ra, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    bne $v0, $zero, .L801B4F44
     sw $s0, 0x60($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s4
    lh $s6, 0x2($s3)
    ori $v0, $zero, 0xC
    bne $s6, $v0, .L801B4A94
     nop
    lh $a0, 0x14($s3)
    addiu $s5, $s3, 0x4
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
     addu $a2, $s5, $zero
    lui $a0, %hi(HitPictureTask)
    addiu $a0, $a0, %lo(HitPictureTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lui $a1, 0x1F80
    ori $a1, $a1, 0x34
    lui $a2, 0x1F80
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    ori $a2, $a2, 0x3C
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
    lui $v0, %hi(D_80151F04)
    addiu $v0, $v0, %lo(D_80151F04)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    lui $v1, %hi(D_1F80003E)
    lh $v1, %lo(D_1F80003E)($v1)
    lh $v0, 0x6($s3)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B48C0
     addu $a0, $v1, $zero
    sh $a0, 0x6($s3)
.L801B48C0:
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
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
    jal func_80042DA8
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
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    ori $s2, $zero, 0x1400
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
    jal func_80042DA8
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B49C0
     addu $a0, $s5, $zero
    addiu $v0, $v1, 0x7FF
.L801B49C0:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    mult $v0, $s2
    ori $v0, $zero, 0x1
    sh $v0, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0xC($s1)
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x125
    jal PlayEffectSound
     ori $a3, $zero, 0xE7
    lh $v0, 0x2($s3)
    nop
    bne $v0, $s6, .L801B4A94
     nop
    lui $a0, %hi(TifaSparkBurstTask)
    addiu $a0, $a0, %lo(TifaSparkBurstTask)
    jal StartEffectTask
     ori $s2, $zero, 0x63
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    ori $v0, $zero, 0x32
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x8C
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x3
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x14
    sh $v0, 0x12($s1)
    ori $v0, $zero, 0x8
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x5
    sh $v0, 0x1A($s1)
    addiu $v1, $v1, 0x948
.L801B4A84:
    sh $zero, 0x0($v1)
    addiu $s2, $s2, -0x1
    bgez $s2, .L801B4A84
     addiu $v1, $v1, -0x18
.L801B4A94:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0xC
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L801B4CF8
     nop
    lui $a1, %hi(rays_middle)
    addiu $a1, $a1, %lo(rays_middle)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    addu $s2, $zero, $zero
    addiu $s5, $sp, 0x18
    lui $s6, 0x51EB
    ori $s6, $s6, 0x851F
    addiu $s4, $sp, 0x28
.L801B4AE8:
    lui $a0, %hi(DrawTifaRayTask)
    addiu $a0, $a0, %lo(DrawTifaRayTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x3
    sh $v0, 0x1C($s1)
    jal func_80042DA8
     sh $zero, 0x1E($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4B2C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B4B2C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4B54
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B4B54:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x1C($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4B78
     addu $a0, $s5, $zero
    addiu $v0, $v1, 0xFFF
.L801B4B78:
    addu $a1, $s5, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_8003A08C
     sw $v0, 0x20($sp)
    lhu $v0, 0x18($sp)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x1C($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x20($sp)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4BCC
     sra $v0, $v0, 5
    addiu $v0, $v1, 0x1F
    sra $v0, $v0, 5
.L801B4BCC:
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x10
    jal func_80042DA8
     sh $v0, 0xA($s1)
    mult $v0, $s6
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
    addiu $v0, $v0, 0x190
    sh $v0, 0x16($s1)
    jal func_80042DA8
     sh $v0, 0x14($s1)
    mult $v0, $s6
    addu $a0, $s4, $zero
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
    addiu $v0, $v0, 0x384
    addu $a1, $s4, $zero
    sh $v0, 0x1A($s1)
    sh $v0, 0x18($s1)
    lw $a3, 0x1C($sp)
    lw $v1, 0x20($sp)
    lw $a2, 0x18($sp)
    subu $v0, $zero, $a3
    subu $v0, $v0, $v1
    subu $v1, $a2, $v1
    addu $a2, $a2, $a3
    sw $v0, 0x28($sp)
    sw $v1, 0x2C($sp)
    jal func_8003A08C
     sw $a2, 0x30($sp)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B4CA0
     addiu $s0, $sp, 0x38
    addiu $v0, $v1, 0xFFF
.L801B4CA0:
    sra $v0, $v0, 12
    sll $a0, $v0, 12
    subu $a0, $v1, $a0
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s5, $zero
    addu $a0, $s0, $zero
    addu $a1, $s4, $zero
    jal ApplyMatrixLV
     addu $a2, $s4, $zero
    lhu $v0, 0x28($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x2C($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x30($sp)
    addiu $s2, $s2, 0x1
    sh $v0, 0x10($s1)
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801B4AE8
     nop
.L801B4CF8:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B4D58
     ori $v0, $zero, 0xB
    lui $a0, %hi(HitFlashTask)
    addiu $a0, $a0, %lo(HitFlashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    ori $v0, $zero, 0x1000
    sh $v0, 0xC($s1)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xB
.L801B4D58:
    bne $v1, $v0, .L801B4EE0
     nop
    lui $a0, %hi(DrawSomersaultTrailTask)
    addiu $a0, $a0, %lo(DrawSomersaultTrailTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x6
    lui $a2, %hi(trail_lines)
    addiu $a2, $a2, %lo(trail_lines)
    lui $a0, %hi(trail_next_line)
    lhu $a0, %lo(trail_next_line)($a0)
    lui $v1, %hi(trail_next_line)
    lw $v1, %lo(trail_next_line)($v1)
    ori $a1, $zero, 0xA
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
    bne $v1, $zero, .L801B4E08
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B4E08:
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
    bne $v0, $zero, .L801B4E74
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B4E74:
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
    bne $v0, $zero, .L801B4EE0
     nop
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
.L801B4EE0:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B4F08
     ori $v0, $zero, 0xD
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xD
.L801B4F08:
    bne $v1, $v0, .L801B4F1C
     nop
    lh $a0, 0x14($s3)
    jal ShowTargetHit
     nop
.L801B4F1C:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L801B4F34
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4F34:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B4F44:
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
