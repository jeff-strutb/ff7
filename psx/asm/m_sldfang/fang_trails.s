# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B04BC DrawFangTrailStep
# WHAT IT DOES: Draws one step of a trail: a half clear quad between two steps.
# HOW: The colour goes to the far colour, all the way at the front and less with each step. The quad's far side keeps the colour and the points
#      of the step before. Its place in the order comes from the depths of the two steps.
# Entry: the work record, how many steps are left, how many there are. Exit: the packet pointer moves on.
.section .text.DrawFangTrailStep, "ax", @progbits
.globl DrawFangTrailStep
DrawFangTrailStep:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B04D0
     nop
    break 7
.L801B04D0:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B04E8
     lui $at, 0x8000
    bne $v0, $at, .L801B04E8
     nop
    break 6
.L801B04E8:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0xE4
    sw $ra, 0x14($sp)
    mflo $a1
    jal DpqColor
     addiu $a2, $s0, 0xE8
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $a0, %hi(fang_packet_pointer)
    lw $a0, %lo(fang_packet_pointer)($a0)
    lw $v0, 0x40($s0)
    lw $v1, 0xE8($s0)
    lw $a1, 0xE0($s0)
    lw $t1, 0x8($s0)
    lw $a3, 0xEC($s0)
    addu $a1, $a1, $t1
    sw $v0, 0x8($a0)
    lw $v0, 0x44($s0)
    sra $a1, $a1, 3
    sw $v0, 0x10($a0)
    lw $v0, 0x90($s0)
    sll $a1, $a1, 2
    sw $v0, 0x18($a0)
    lw $t0, 0x94($s0)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x3A
    sw $a3, 0x14($a0)
    sw $a3, 0x1C($a0)
    lui $a3, 0xFF00
    sw $v1, 0x4($a0)
    sw $v1, 0xC($a0)
    sb $v0, 0x7($a0)
    sw $t0, 0x20($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a0)
    addu $a1, $a1, $v0
    lw $v0, 0x70($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    and $a2, $a0, $a2
    sw $v1, 0x0($a0)
    lw $v0, 0x70($a1)
    addiu $a0, $a0, 0x24
    lui $at, %hi(fang_packet_pointer)
    sw $a0, %lo(fang_packet_pointer)($at)
    and $v0, $v0, $a3
    or $v0, $v0, $a2
    sw $v0, 0x70($a1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sldfang 801B05DC TransformFangTrailPoints
# WHAT IT DOES: Puts the two edges of a trail's step on the screen.
# HOW: The view must have been set. The depth is that of the first edge.
# Entry: the work record, the points of both edges. Exit: the work record's screen points and depth.
.section .text.TransformFangTrailPoints, "ax", @progbits
.globl TransformFangTrailPoints
TransformFangTrailPoints:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $a1, $zero
    addiu $a1, $s0, 0x40
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $s0, 0x4
    addu $a2, $s2, $zero
    sw $s1, 0x14($sp)
    addiu $s1, $s0, 0xC
    sw $ra, 0x20($sp)
    jal RotTransPers
     addu $a3, $s1, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x44
    addu $a2, $s2, $zero
    addu $a3, $s1, $zero
    jal RotTransPers
     sw $v0, 0x8($s0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sldfang 801B0754 ClearFangTrails
# WHAT IT DOES: Empties all six trails.
# HOW: Sets their counts and every point to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearFangTrails, "ax", @progbits
.globl ClearFangTrails
ClearFangTrails:
    lui $v0, %hi(fang_trails)
    addiu $v0, $v0, %lo(fang_trails)
    addiu $a2, $v0, 0xC
    addu $a1, $zero, $zero
    addu $a0, $v0, $zero
.L801B0768:
    ori $v1, $zero, 0x17
    addiu $v0, $a2, 0x5C
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(fang_trails)
    addiu $at, $at, %lo(fang_trails)
    addu $at, $at, $a1
    sw $zero, 0x0($at)
.L801B0788:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0788
     addiu $v0, $v0, -0x4
    addiu $a2, $a2, 0x6C
    addiu $a1, $a1, 0x6C
    slti $v0, $a1, 0x288
    bne $v0, $zero, .L801B0768
     addiu $a0, $a0, 0x6C
    jr $ra
     nop

# @routine m_sldfang 801B07B4 AddFangTrailPoint
# WHAT IT DOES: Adds a point to a trail.
# HOW: The points go round in a list. When it is full the oldest one drops out.
# Entry: the trail, the point. Exit: nothing.
.section .text.AddFangTrailPoint, "ax", @progbits
.globl AddFangTrailPoint
AddFangTrailPoint:
    lw $a2, 0x0($a0)
    lw $a3, 0x4($a0)
    lw $v1, 0x8($a0)
    sll $v0, $a2, 2
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sw $a1, 0xC($v0)
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L801B07E0
     addiu $a2, $a2, 0x1
    ori $v1, $zero, 0x18
.L801B07E0:
    slti $v0, $a2, 0x18
    bne $v0, $zero, .L801B07F0
     nop
    addu $a2, $zero, $zero
.L801B07F0:
    bne $a2, $a3, .L801B0818
     nop
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0808
     addiu $a3, $a3, 0x1
    addu $v1, $zero, $zero
.L801B0808:
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0818
     nop
    addu $a3, $zero, $zero
.L801B0818:
    sw $a2, 0x0($a0)
    sw $a3, 0x4($a0)
    jr $ra
     sw $v1, 0x8($a0)

# @routine m_sldfang 801B0828 DrawFangTrailTask
# WHAT IT DOES: Draws one of the three long trails of Red XIII's run and adds the place of his fangs to it.
# HOW: Each frame adds a point half way to the fangs and the fangs' own; from frame 10 on, when he is faster, two more in between. The trail is drawn
#      from its newest point back. Each step stands on a circle round the point, wound a little further than the one before, and a table gives the
#      width of the band and the size of the circle. The whole turns with the frames. From frame 16 on it loses two points a frame, and it ends
#      after frame 24. While the battle is paused it is drawn but gets no points.
# Entry: nothing; the running task has the trail's number and its shape. Exit: the packet pointer moves on.
.section .text.DrawFangTrailTask, "ax", @progbits
.globl DrawFangTrailTask
DrawFangTrailTask:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x54($sp)
    lui $s1, %hi(D_1F80003C)
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $a0, 0x14($v0)
    lui $v1, %hi(fang_trails)
    addiu $v1, $v1, %lo(fang_trails)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(fang_trail_points)
    addiu $v1, $v1, %lo(fang_trail_points)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B0B64
     addu $s2, $v0, $v1
    lui $s5, 0x1F80
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    lui $a2, 0x1F80
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $a2, $a2, 0x10
    addiu $s6, $zero, -0x17C
    lui $at, %hi(D_1F800012)
    sh $s6, %lo(D_1F800012)($at)
    lw $v0, 0x0($s4)
    nop
    addiu $s3, $v0, -0x1
    bgez $s3, .L801B0928
     ori $s5, $s5, 0x10
    ori $s3, $zero, 0x17
.L801B0928:
    lui $a3, 0x1F80
    ori $a3, $a3, 0x18
    sll $v0, $s3, 3
    addu $v0, $v0, $s2
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    lw $t2, 0x10($sp)
    nop
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B09C4
     lui $s0, 0x1F80
    lw $v1, 0x0($s4)
    lh $v0, 0x0($s5)
    lh $a0, 0x0($a3)
    sll $v1, $v1, 3
    addu $v1, $v1, $s2
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800014)
    lh $v0, %lo(D_1F800014)($v0)
    lui $a0, %hi(D_1F80001C)
    lh $a0, %lo(D_1F80001C)($a0)
    j .L801B0AFC
     sll $v1, $v1, 3
.L801B09C4:
    lh $v1, 0x0($s5)
    lh $a1, 0x0($a3)
    lui $v0, %hi(D_1F800014)
    lh $v0, %lo(D_1F800014)($v0)
    lui $a0, %hi(D_1F80001C)
    lh $a0, %lo(D_1F80001C)($a0)
    lui $at, %hi(D_1F800022)
    sh $s6, %lo(D_1F800022)($at)
    addu $v1, $v1, $a1
    sra $v1, $v1, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    lui $at, %hi(D_1F800020)
    sh $v1, %lo(D_1F800020)($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_1F800024)
    sh $v0, %lo(D_1F800024)($at)
    lw $v0, 0x0($s4)
    sra $v1, $v1, 1
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    sh $v1, 0x0($v0)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800024)
    lh $v0, %lo(D_1F800024)($v0)
    lui $a1, %hi(D_1F80001C)
    lh $a1, %lo(D_1F80001C)($a1)
    sll $v1, $v1, 3
    addu $v1, $v1, $s2
    addu $v0, $v0, $a1
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s2, $a1
    lw $v0, 0x0($s4)
    ori $s0, $s0, 0x20
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s2, $a1
    lw $v1, 0x0($s4)
    lh $v0, 0x0($s0)
    lh $a0, 0x0($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s2
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800024)
    lh $v0, %lo(D_1F800024)($v0)
    lui $a0, %hi(D_1F800014)
    lh $a0, %lo(D_1F800014)($a0)
    sll $v1, $v1, 3
.L801B0AFC:
    addu $v1, $v1, $s2
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s2, $a1
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    lwl $v1, %lo(D_1F800013)($s1)
    lwr $v1, %lo(D_1F800010)($s1)
    lwl $a0, %lo(D_1F800017)($s1)
    lwr $a0, %lo(D_1F800014)($s1)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s2, $a1
.L801B0B64:
    addiu $s5, $s1, %lo(D_1F800100)
    addu $a0, $s5, $zero
    lw $t1, 0x10($sp)
    lui $v0, %hi(D_801D69BC)
    lw $v0, %lo(D_801D69BC)($v0)
    lh $v1, 0x2($t1)
    lui $a1, %hi(fang_attacker)
    lw $a1, %lo(fang_attacker)($a1)
    mult $v1, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lh $v1, 0xC($t1)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $s2, $s1, %lo(D_1F800108)
    sh $zero, %lo(D_1F800100)($s1)
    sh $zero, %lo(D_1F800104)($s1)
    sh $v0, %lo(D_1F800102)($s1)
    lui $t2, %hi(D_801D69C0)
    lw $t2, %lo(D_801D69C0)($t2)
    addu $a1, $s2, $zero
    sw $t2, 0x30($sp)
    mflo $v0
    addu $v1, $v1, $v0
    jal RotMatrixYXZ
     sw $v1, 0x28($sp)
    addu $a0, $s2, $zero
    lui $a1, %hi(fang_back_axis)
    addiu $a1, $a1, %lo(fang_back_axis)
    jal ApplyMatrixLV
     ori $a2, $s1, 0x128
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(fang_trail_look)
    lbu $a0, %lo(fang_trail_look)($a0)
    lui $a1, %hi(D_801D69B5)
    lbu $a1, %lo(D_801D69B5)($a1)
    lui $a2, %hi(D_801D69B6)
    lbu $a2, %lo(D_801D69B6)($a2)
    jal SetFarColor
     nop
    lui $v0, %hi(D_801D69B8)
    lw $v0, %lo(D_801D69B8)($v0)
    nop
    sw $v0, %lo(D_1F8000E8)($s1)
    sw $v0, %lo(D_1F8000E4)($s1)
    lw $v0, 0x0($s4)
    lw $v1, 0x8($s4)
    lw $t1, 0x10($sp)
    lw $t2, 0x10($sp)
    lh $t1, 0x10($t1)
    addiu $s3, $v0, -0x1
    sw $t1, 0x18($sp)
    lh $t2, 0x12($t2)
    addiu $fp, $v1, -0x1
    bgez $s3, .L801B0C78
     sw $t2, 0x20($sp)
    ori $s3, $zero, 0x17
.L801B0C78:
    sll $v0, $s3, 2
    addu $v0, $v0, $s4
    lw $v0, 0xC($v0)
    nop
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, %lo(D_1F800033)($s1)
    swr $v1, %lo(D_1F800030)($s1)
    swl $a0, %lo(D_1F800037)($s1)
    swr $a0, %lo(D_1F800034)($s1)
    lw $v0, %lo(D_1F800128)($s1)
    lw $t1, 0x20($sp)
    nop
    mult $t1, $v0
    mflo $a3
    lw $v0, %lo(D_1F80012C)($s1)
    nop
    mult $t1, $v0
    addiu $s0, $s1, %lo(D_1F800030)
    ori $s7, $zero, 0x1
    mflo $v1
    lw $v0, %lo(D_1F800130)($s1)
    addu $a0, $s1, $zero
    mult $t1, $v0
    addu $a1, $s0, $zero
    lhu $v0, %lo(D_1F800030)($s1)
    sra $a3, $a3, 12
    addu $v0, $v0, $a3
    sh $v0, %lo(D_1F800030)($s1)
    lhu $v0, %lo(D_1F800032)($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lhu $v1, %lo(D_1F800034)($s1)
    addu $a2, $s0, $zero
    sh $v0, %lo(D_1F800032)($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal TransformFangTrailPoints
     sh $v1, %lo(D_1F800034)($s1)
    blez $fp, .L801B0EF0
     addiu $t2, $s1, %lo(D_1F800038)
    addu $s6, $s2, $zero
    sw $s5, 0x38($sp)
    addu $s5, $s0, $zero
    lui $s2, %hi(D_801BCC74)
    addiu $s2, $s2, %lo(D_801BCC74)
    ori $t1, $zero, 0x8
    sw $t2, 0x40($sp)
    sw $t1, 0x48($sp)
.L801B0D48:
    bgez $s3, .L801B0D58
     addiu $s0, $s3, -0x1
    ori $s3, $zero, 0x17
    addiu $s0, $s3, -0x1
.L801B0D58:
    bgez $s0, .L801B0D64
     addu $a1, $s6, $zero
    ori $s0, $zero, 0x17
.L801B0D64:
    lw $t2, 0x28($sp)
    lw $t1, 0x30($sp)
    nop
    addu $t2, $t2, $t1
    sw $t2, 0x28($sp)
    sh $zero, %lo(D_1F800030)($s1)
    lw $t2, 0x48($sp)
    lw $a0, 0x38($sp)
    lui $at, %hi(D_801BCC70)
    addiu $at, $at, %lo(D_801BCC70)
    addu $at, $at, $t2
    lhu $v0, 0x0($at)
    lhu $t1, 0x20($sp)
    nop
    sh $t1, %lo(D_1F800034)($s1)
    lw $t2, 0x18($sp)
    nop
    addu $v0, $v0, $t2
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800032)($s1)
    lhu $v0, 0x0($s2)
    lw $t1, 0x28($sp)
    nop
    subu $v0, $t1, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800104)($s1)
    addu $a0, $s6, $zero
    lw $a2, 0x40($sp)
    jal ApplyMatrixSV
     addu $a1, $s5, $zero
    addu $a1, $s6, $zero
    lhu $v0, 0x0($s2)
    lw $t2, 0x28($sp)
    lw $a0, 0x38($sp)
    addu $v0, $t2, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800104)($s1)
    addu $a0, $s6, $zero
    addu $a1, $s5, $zero
    jal ApplyMatrixSV
     addu $a2, $s5, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s4
    lw $a0, 0xC($v0)
    lhu $v0, %lo(D_1F800030)($s1)
    lhu $v1, 0x0($a0)
    addiu $s3, $s3, -0x1
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800030)($s1)
    lhu $v0, %lo(D_1F800032)($s1)
    lhu $v1, 0x2($a0)
    addiu $s2, $s2, 0x8
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800032)($s1)
    lhu $v0, %lo(D_1F800034)($s1)
    lhu $v1, 0x4($a0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800034)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lw $t1, 0x48($sp)
    lhu $v1, 0x0($a0)
    addiu $t1, $t1, 0x8
    addu $v0, $v0, $v1
    sw $t1, 0x48($sp)
    sh $v0, %lo(D_1F800038)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    lhu $v1, 0x2($a0)
    lw $a1, %lo(D_1F800044)($s1)
    lw $a2, %lo(D_1F800008)($s1)
    lw $a3, %lo(D_1F8000E8)($s1)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F80003A)($s1)
    lhu $v0, %lo(D_1F80003C)($s1)
    lhu $t0, 0x4($a0)
    lw $v1, %lo(D_1F800040)($s1)
    addu $a0, $s0, $zero
    sw $a1, %lo(D_1F800094)($s1)
    sw $a2, %lo(D_1F8000E0)($s1)
    sw $a3, %lo(D_1F8000EC)($s1)
    addu $v0, $v0, $t0
    sw $v1, %lo(D_1F800090)($s1)
    jal SetRotMatrix
     sh $v0, %lo(D_1F80003C)($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    lw $a2, 0x40($sp)
    jal TransformFangTrailPoints
     addu $a1, $s5, $zero
    addu $a0, $s1, $zero
    subu $a1, $fp, $s7
    jal DrawFangTrailStep
     addu $a2, $fp, $zero
    addiu $s7, $s7, 0x1
    slt $v0, $fp, $s7
    beq $v0, $zero, .L801B0D48
     nop
.L801B0EF0:
    lw $t2, 0x10($sp)
    nop
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0x18
    bne $v0, $zero, .L801B0F10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t2)
.L801B0F10:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F68
     nop
    lw $t1, 0x10($sp)
    nop
    lh $v0, 0x2($t1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0F50
     nop
    lw $v0, 0x8($s4)
    nop
    addiu $v0, $v0, -0x2
    sw $v0, 0x8($s4)
.L801B0F50:
    lw $t2, 0x10($sp)
    nop
    lhu $v0, 0x2($t2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t2)
.L801B0F68:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_sldfang 801B0F9C DrawBloodFangTrailTask
# WHAT IT DOES: Draws one of the three trails that only Blood Fang has, which wind round the others, and adds the place of the fangs to it.
# HOW: As the long trails, with colours, a turning speed and a shape table of their own. It is 15 steps long at most, gets the points in between from
#      frame 2 on, loses points from frame 7 on and ends after frame 16.
# Entry: nothing; the running task has the trail's number and its shape. Exit: the packet pointer moves on.
.section .text.DrawBloodFangTrailTask, "ax", @progbits
.globl DrawBloodFangTrailTask
DrawBloodFangTrailTask:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x54($sp)
    lui $s1, %hi(D_1F80003C)
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $a0, 0x14($v0)
    lui $v1, %hi(fang_trails)
    addiu $v1, $v1, %lo(fang_trails)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(fang_trail_points)
    addiu $v1, $v1, %lo(fang_trail_points)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B12D8
     addu $s3, $v0, $v1
    lui $s5, 0x1F80
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    lui $a2, 0x1F80
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $a2, $a2, 0x10
    addiu $s6, $zero, -0x17C
    lui $at, %hi(D_1F800012)
    sh $s6, %lo(D_1F800012)($at)
    lw $v0, 0x0($s4)
    nop
    addiu $s2, $v0, -0x1
    bgez $s2, .L801B109C
     ori $s5, $s5, 0x10
    ori $s2, $zero, 0x17
.L801B109C:
    lui $a3, 0x1F80
    ori $a3, $a3, 0x18
    sll $v0, $s2, 3
    addu $v0, $v0, $s3
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    lw $t1, 0x10($sp)
    nop
    lh $v0, 0x2($t1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B1138
     lui $s0, 0x1F80
    lw $v1, 0x0($s4)
    lh $v0, 0x0($s5)
    lh $a0, 0x0($a3)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800014)
    lh $v0, %lo(D_1F800014)($v0)
    lui $a0, %hi(D_1F80001C)
    lh $a0, %lo(D_1F80001C)($a0)
    j .L801B1270
     sll $v1, $v1, 3
.L801B1138:
    lh $v1, 0x0($s5)
    lh $a1, 0x0($a3)
    lui $v0, %hi(D_1F800014)
    lh $v0, %lo(D_1F800014)($v0)
    lui $a0, %hi(D_1F80001C)
    lh $a0, %lo(D_1F80001C)($a0)
    lui $at, %hi(D_1F800022)
    sh $s6, %lo(D_1F800022)($at)
    addu $v1, $v1, $a1
    sra $v1, $v1, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    lui $at, %hi(D_1F800020)
    sh $v1, %lo(D_1F800020)($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_1F800024)
    sh $v0, %lo(D_1F800024)($at)
    lw $v0, 0x0($s4)
    sra $v1, $v1, 1
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $v1, 0x0($v0)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800024)
    lh $v0, %lo(D_1F800024)($v0)
    lui $a1, %hi(D_1F80001C)
    lh $a1, %lo(D_1F80001C)($a1)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a1
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s3, $a1
    lw $v0, 0x0($s4)
    ori $s0, $s0, 0x20
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s3, $a1
    lw $v1, 0x0($s4)
    lh $v0, 0x0($s0)
    lh $a0, 0x0($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $s6, 0x2($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800024)
    lh $v0, %lo(D_1F800024)($v0)
    lui $a0, %hi(D_1F800014)
    lh $a0, %lo(D_1F800014)($a0)
    sll $v1, $v1, 3
.L801B1270:
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s3, $a1
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    lwl $v1, %lo(D_1F800013)($s1)
    lwr $v1, %lo(D_1F800010)($s1)
    lwl $a0, %lo(D_1F800017)($s1)
    lwr $a0, %lo(D_1F800014)($s1)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddFangTrailPoint
     addu $a1, $s3, $a1
.L801B12D8:
    addiu $s5, $s1, %lo(D_1F800100)
    addu $a0, $s5, $zero
    lw $t2, 0x10($sp)
    lui $v0, %hi(D_801D69CC)
    lw $v0, %lo(D_801D69CC)($v0)
    lh $v1, 0x2($t2)
    lui $a1, %hi(fang_attacker)
    lw $a1, %lo(fang_attacker)($a1)
    mult $v1, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lh $v1, 0xC($t2)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $s3, $s1, %lo(D_1F800108)
    sh $zero, %lo(D_1F800100)($s1)
    sh $zero, %lo(D_1F800104)($s1)
    sh $v0, %lo(D_1F800102)($s1)
    lui $t1, %hi(D_801D69D0)
    lw $t1, %lo(D_801D69D0)($t1)
    addu $a1, $s3, $zero
    sw $t1, 0x30($sp)
    mflo $v0
    addu $v1, $v1, $v0
    jal RotMatrixYXZ
     sw $v1, 0x28($sp)
    addu $a0, $s3, $zero
    lui $a1, %hi(fang_back_axis)
    addiu $a1, $a1, %lo(fang_back_axis)
    jal ApplyMatrixLV
     ori $a2, $s1, 0x128
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(blood_fang_trail_look)
    lbu $a0, %lo(blood_fang_trail_look)($a0)
    lui $a1, %hi(D_801D69C5)
    lbu $a1, %lo(D_801D69C5)($a1)
    lui $a2, %hi(D_801D69C6)
    lbu $a2, %lo(D_801D69C6)($a2)
    jal SetFarColor
     nop
    lui $v0, %hi(D_801D69C8)
    lw $v0, %lo(D_801D69C8)($v0)
    nop
    sw $v0, %lo(D_1F8000E8)($s1)
    sw $v0, %lo(D_1F8000E4)($s1)
    lw $v0, 0x8($s4)
    lw $t2, 0x10($sp)
    lw $t1, 0x10($sp)
    lh $t2, 0x10($t2)
    addiu $fp, $v0, -0x1
    sw $t2, 0x18($sp)
    lh $t1, 0x12($t1)
    slti $v0, $fp, 0x10
    bne $v0, $zero, .L801B13E8
     sw $t1, 0x20($sp)
    ori $fp, $zero, 0xF
.L801B13E8:
    lw $v0, 0x0($s4)
    nop
    addiu $s2, $v0, -0x1
    bgez $s2, .L801B1400
     addiu $s0, $s1, %lo(D_1F800030)
    ori $s2, $zero, 0x17
.L801B1400:
    sll $v0, $s2, 2
    addu $v0, $v0, $s4
    lw $v0, 0xC($v0)
    nop
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, %lo(D_1F800033)($s1)
    swr $v1, %lo(D_1F800030)($s1)
    swl $a0, %lo(D_1F800037)($s1)
    swr $a0, %lo(D_1F800034)($s1)
    lw $v0, %lo(D_1F800128)($s1)
    lw $t2, 0x20($sp)
    nop
    mult $t2, $v0
    mflo $a3
    lw $v0, %lo(D_1F80012C)($s1)
    nop
    mult $t2, $v0
    ori $s7, $zero, 0x1
    mflo $v1
    lw $v0, %lo(D_1F800130)($s1)
    addu $a0, $s1, $zero
    mult $t2, $v0
    addu $a1, $s0, $zero
    lhu $v0, %lo(D_1F800030)($s1)
    sra $a3, $a3, 12
    addu $v0, $v0, $a3
    sh $v0, %lo(D_1F800030)($s1)
    lhu $v0, %lo(D_1F800032)($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lhu $v1, %lo(D_1F800034)($s1)
    addu $a2, $s0, $zero
    sh $v0, %lo(D_1F800032)($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal TransformFangTrailPoints
     sh $v1, %lo(D_1F800034)($s1)
    blez $fp, .L801B1674
     addiu $t1, $s1, %lo(D_1F800038)
    addu $s6, $s3, $zero
    sw $s5, 0x38($sp)
    addu $s5, $s0, $zero
    lui $s3, %hi(D_801BCD34)
    addiu $s3, $s3, %lo(D_801BCD34)
    ori $t2, $zero, 0x8
    sw $t1, 0x40($sp)
    sw $t2, 0x48($sp)
.L801B14CC:
    bgez $s2, .L801B14DC
     addiu $s0, $s2, -0x1
    ori $s2, $zero, 0x17
    addiu $s0, $s2, -0x1
.L801B14DC:
    bgez $s0, .L801B14E8
     addu $a1, $s6, $zero
    ori $s0, $zero, 0x17
.L801B14E8:
    lw $t1, 0x28($sp)
    lw $t2, 0x30($sp)
    nop
    addu $t1, $t1, $t2
    sw $t1, 0x28($sp)
    sh $zero, %lo(D_1F800030)($s1)
    lw $t1, 0x48($sp)
    lw $a0, 0x38($sp)
    lui $at, %hi(D_801BCD30)
    addiu $at, $at, %lo(D_801BCD30)
    addu $at, $at, $t1
    lhu $v0, 0x0($at)
    lhu $t2, 0x20($sp)
    nop
    sh $t2, %lo(D_1F800034)($s1)
    lw $t1, 0x18($sp)
    nop
    addu $v0, $v0, $t1
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800032)($s1)
    lhu $v0, 0x0($s3)
    lw $t2, 0x28($sp)
    nop
    subu $v0, $t2, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800104)($s1)
    addu $a0, $s6, $zero
    lw $a2, 0x40($sp)
    jal ApplyMatrixSV
     addu $a1, $s5, $zero
    addu $a1, $s6, $zero
    lhu $v0, 0x0($s3)
    lw $t1, 0x28($sp)
    lw $a0, 0x38($sp)
    addu $v0, $t1, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800104)($s1)
    addu $a0, $s6, $zero
    addu $a1, $s5, $zero
    jal ApplyMatrixSV
     addu $a2, $s5, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s4
    lw $a0, 0xC($v0)
    lhu $v0, %lo(D_1F800030)($s1)
    lhu $v1, 0x0($a0)
    addiu $s2, $s2, -0x1
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800030)($s1)
    lhu $v0, %lo(D_1F800032)($s1)
    lhu $v1, 0x2($a0)
    addiu $s3, $s3, 0x8
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800032)($s1)
    lhu $v0, %lo(D_1F800034)($s1)
    lhu $v1, 0x4($a0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800034)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lw $t2, 0x48($sp)
    lhu $v1, 0x0($a0)
    addiu $t2, $t2, 0x8
    addu $v0, $v0, $v1
    sw $t2, 0x48($sp)
    sh $v0, %lo(D_1F800038)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    lhu $v1, 0x2($a0)
    lw $a1, %lo(D_1F800044)($s1)
    lw $a2, %lo(D_1F800008)($s1)
    lw $a3, %lo(D_1F8000E8)($s1)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F80003A)($s1)
    lhu $v0, %lo(D_1F80003C)($s1)
    lhu $t0, 0x4($a0)
    lw $v1, %lo(D_1F800040)($s1)
    addu $a0, $s0, $zero
    sw $a1, %lo(D_1F800094)($s1)
    sw $a2, %lo(D_1F8000E0)($s1)
    sw $a3, %lo(D_1F8000EC)($s1)
    addu $v0, $v0, $t0
    sw $v1, %lo(D_1F800090)($s1)
    jal SetRotMatrix
     sh $v0, %lo(D_1F80003C)($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    lw $a2, 0x40($sp)
    jal TransformFangTrailPoints
     addu $a1, $s5, $zero
    addu $a0, $s1, $zero
    subu $a1, $fp, $s7
    jal DrawFangTrailStep
     addu $a2, $fp, $zero
    addiu $s7, $s7, 0x1
    slt $v0, $fp, $s7
    beq $v0, $zero, .L801B14CC
     nop
.L801B1674:
    lw $t1, 0x10($sp)
    nop
    lh $v0, 0x2($t1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B1694
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t1)
.L801B1694:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B16EC
     nop
    lw $t2, 0x10($sp)
    nop
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B16D4
     nop
    lw $v0, 0x8($s4)
    nop
    addiu $v0, $v0, -0x2
    sw $v0, 0x8($s4)
.L801B16D4:
    lw $t1, 0x10($sp)
    nop
    lhu $v0, 0x2($t1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t1)
.L801B16EC:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
