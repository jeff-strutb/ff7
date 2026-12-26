# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B078C DrawSpiritLanceTrailSection
# WHAT IT DOES: Draws one piece of the band behind the Spirit Lance as a shaded face with four corners.
# HOW: The colour goes from the dark one at the end of the trail to the bright far colour at the lance. The two corners shared with the piece before
#      keep the colour of that piece. The face is half clear. A piece without depth is left out.
# Entry: the ribbon with its points on the screen, the pieces still to come, the number of all pieces. Exit: the packet pointer moves on.
.section .text.DrawSpiritLanceTrailSection, "ax", @progbits
.globl DrawSpiritLanceTrailSection
DrawSpiritLanceTrailSection:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B07A0
     nop
    break 7
.L801B07A0:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B07B8
     lui $at, 0x8000
    bne $v0, $at, .L801B07B8
     nop
    break 6
.L801B07B8:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x54
    sw $ra, 0x14($sp)
    mflo $a1
    jal DpqColor
     addiu $a2, $s0, 0x58
    lw $v0, 0x50($s0)
    lw $v1, 0x8($s0)
    lui $a3, %hi(cid_packet_pointer)
    lw $a3, %lo(cid_packet_pointer)($a3)
    lw $a2, 0x58($s0)
    lw $t0, 0x5C($s0)
    addu $v0, $v0, $v1
    sra $a0, $v0, 3
    blez $a0, .L801B0898
     lui $a1, 0xFF
    lw $v0, 0x40($s0)
    nop
    sw $v0, 0x8($a3)
    lw $v0, 0x44($s0)
    ori $a1, $a1, 0xFFFF
    sw $v0, 0x10($a3)
    lw $v0, 0x48($s0)
    sll $a0, $a0, 2
    sw $v0, 0x18($a3)
    lw $v1, 0x4C($s0)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a3)
    ori $v0, $zero, 0x3A
    sw $a2, 0x4($a3)
    sw $a2, 0xC($a3)
    lui $a2, 0xFF00
    sw $t0, 0x14($a3)
    sw $t0, 0x1C($a3)
    sb $v0, 0x7($a3)
    sw $v1, 0x20($a3)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a3)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $a3, $a1
    sw $v1, 0x0($a3)
    lw $v0, 0x70($a0)
    addiu $a3, $a3, 0x24
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B0898:
    lui $at, %hi(cid_packet_pointer)
    sw $a3, %lo(cid_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B0A2C ClearSpiritLanceTrails
# WHAT IT DOES: Empties the two trails of light behind the Spirit Lance.
# HOW: Sets the three counters and the 24 pointers of both rings to 0.
# Entry: nothing. Exit: the rings are empty.
.section .text.ClearSpiritLanceTrails, "ax", @progbits
.globl ClearSpiritLanceTrails
ClearSpiritLanceTrails:
    lui $v0, %hi(spirit_lance_trail_rings)
    addiu $v0, $v0, %lo(spirit_lance_trail_rings)
    addiu $a2, $v0, 0xC
    addu $a1, $zero, $zero
    addu $a0, $v0, $zero
.L801B0A40:
    ori $v1, $zero, 0x17
    addiu $v0, $a2, 0x5C
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(spirit_lance_trail_rings)
    addiu $at, $at, %lo(spirit_lance_trail_rings)
    addu $at, $at, $a1
    sw $zero, 0x0($at)
.L801B0A60:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0A60
     addiu $v0, $v0, -0x4
    addiu $a2, $a2, 0x6C
    addiu $a1, $a1, 0x6C
    slti $v0, $a1, 0xD8
    bne $v0, $zero, .L801B0A40
     addiu $a0, $a0, 0x6C
    jr $ra
     nop

# @routine m_wpsi 801B0B00 DrawSpiritLanceTrail
# WHAT IT DOES: Draws one of the two bands of light that wind around the way of the Spirit Lance.
# HOW: Each frame puts four points between the last place of the lance and its present one into the ring of the trail. Then it goes from the newest
#      point back to the oldest and joins their neighbours with pieces of a band. Each piece sits at a distance from the way and is turned about
#      it. Distance, turn and width change from piece to piece, so the band winds and widens. It is moved back along the flight by a fixed length.
#      From frame 13 on the trail loses two points a frame. The task ends when fewer than two are left, or on frame 30.
# Entry: nothing; the running task has the number of the trail in target. Exit: the packet pointer moves on.
.section .text.DrawSpiritLanceTrail, "ax", @progbits
.globl DrawSpiritLanceTrail
DrawSpiritLanceTrail:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x48($sp)
    lui $s2, %hi(D_1F80003C)
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $a1, 0x1C($v0)
    lui $v1, %hi(spirit_lance_trail_rings)
    addiu $v1, $v1, %lo(spirit_lance_trail_rings)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v0, $a0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $v1, %hi(spirit_lance_trail_looks)
    addiu $v1, $v1, %lo(spirit_lance_trail_looks)
    addu $fp, $v0, $v1
    sll $a0, $a0, 6
    lui $v0, %hi(spirit_lance_trail_points)
    addiu $v0, $v0, %lo(spirit_lance_trail_points)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B0DF4
     addu $s3, $a0, $v0
    lui $s1, 0x1F80
    ori $s1, $s1, 0x10
    lui $a1, %hi(spirit_lance_place)
    addiu $a1, $a1, %lo(spirit_lance_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($s1)
    swr $v0, 0x0($s1)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    lui $v0, 0x1F80
    ori $v0, $v0, 0x18
    lui $a2, %hi(cid_throw_last_place)
    addiu $a2, $a2, %lo(cid_throw_last_place)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $s0, 0x1F80
    lh $v1, 0x0($s1)
    lh $a2, 0x0($v0)
    lui $a0, %hi(D_1F800012)
    lh $a0, %lo(D_1F800012)($a0)
    lui $v0, %hi(D_1F80001A)
    lh $v0, %lo(D_1F80001A)($v0)
    lui $a1, %hi(D_1F80001C)
    lh $a1, %lo(D_1F80001C)($a1)
    addu $v1, $v1, $a2
    sra $v1, $v1, 1
    addu $a0, $a0, $v0
    lui $v0, %hi(D_1F800014)
    lh $v0, %lo(D_1F800014)($v0)
    sra $a0, $a0, 1
    lui $at, %hi(D_1F800020)
    sh $v1, %lo(D_1F800020)($at)
    addu $v1, $v1, $a2
    lui $at, %hi(D_1F800022)
    sh $a0, %lo(D_1F800022)($at)
    addu $v0, $v0, $a1
    sra $v0, $v0, 1
    lui $at, %hi(D_1F800024)
    sh $v0, %lo(D_1F800024)($at)
    lw $v0, 0x0($s4)
    sra $v1, $v1, 1
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $v1, 0x0($v0)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800022)
    lh $v0, %lo(D_1F800022)($v0)
    lui $a0, %hi(D_1F80001A)
    lh $a0, %lo(D_1F80001A)($a0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x2($v1)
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
    jal AddSpiritLanceTrailPoint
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
    jal AddSpiritLanceTrailPoint
     addu $a1, $s3, $a1
    lw $v1, 0x0($s4)
    lh $v0, 0x0($s0)
    lh $a0, 0x0($s1)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800022)
    lh $v0, %lo(D_1F800022)($v0)
    lui $a0, %hi(D_1F800012)
    lh $a0, %lo(D_1F800012)($a0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x2($v1)
    lw $v1, 0x0($s4)
    lui $v0, %hi(D_1F800024)
    lh $v0, %lo(D_1F800024)($v0)
    lui $a0, %hi(D_1F800014)
    lh $a0, %lo(D_1F800014)($a0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    addu $v0, $v0, $a0
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddSpiritLanceTrailPoint
     addu $a1, $s3, $a1
    lw $v0, 0x0($s4)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    lwl $v1, 0x3($s1)
    lwr $v1, 0x0($s1)
    lwl $a0, 0x7($s1)
    lwr $a0, 0x4($s1)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s4)
    addu $a0, $s4, $zero
    sll $a1, $a1, 3
    jal AddSpiritLanceTrailPoint
     addu $a1, $s3, $a1
.L801B0DF4:
    lui $s0, %hi(cid_throw_model_axis)
    addiu $s0, $s0, %lo(cid_throw_model_axis)
    addu $a0, $s0, $zero
    lui $a1, %hi(cid_throw_direction)
    addiu $a1, $a1, %lo(cid_throw_direction)
    lui $a2, 0x1F80
    jal AngleBetweenVectors
     ori $a2, $a2, 0xC8
    addu $a0, $v0, $zero
    lui $a1, 0x1F80
    ori $a1, $a1, 0x78
    lui $a2, 0x1F80
    jal BuildAxisAngleMatrix
     ori $a2, $a2, 0xC8
    lui $a0, 0x1F80
    ori $a0, $a0, 0x78
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    jal ApplyMatrixLV
     ori $a2, $a2, 0xB8
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lbu $a0, 0x0($fp)
    lbu $a1, 0x1($fp)
    lbu $a2, 0x2($fp)
    jal SetFarColor
     lui $s0, 0x1F80
    lw $v0, 0x4($fp)
    lw $t2, 0x10($sp)
    lui $at, %hi(D_1F800058)
    sw $v0, %lo(D_1F800058)($at)
    lui $at, %hi(D_1F800054)
    sw $v0, %lo(D_1F800054)($at)
    lh $v1, 0x2($t2)
    lw $v0, 0xC($fp)
    lw $a0, 0x8($fp)
    mult $v1, $v0
    lw $v0, 0x18($fp)
    nop
    lui $at, %hi(D_1F800060)
    sw $v0, %lo(D_1F800060)($at)
    lw $v0, 0x24($fp)
    nop
    lui $at, %hi(D_1F800068)
    sw $v0, %lo(D_1F800068)($at)
    lw $v0, 0x0($s4)
    lw $v1, 0x8($s4)
    addiu $s1, $v0, -0x1
    addiu $v1, $v1, -0x1
    sw $v1, 0x20($sp)
    mflo $v0
    addu $v0, $v0, $a0
    sw $v0, 0x28($sp)
    lw $t2, 0x30($fp)
    ori $s0, $s0, 0xB8
    bgez $s1, .L801B0EEC
     sw $t2, 0x18($sp)
    ori $s1, $zero, 0x17
.L801B0EEC:
    lui $t1, 0x1F80
    sll $v0, $s1, 2
    addu $v0, $v0, $s4
    lw $v0, 0xC($v0)
    ori $t1, $t1, 0x30
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($t1)
    swr $v1, 0x0($t1)
    swl $a0, 0x7($t1)
    swr $a0, 0x4($t1)
    lw $t2, 0x18($sp)
    lw $v0, 0x0($s0)
    subu $v1, $zero, $t2
    mult $v1, $v0
    mflo $t0
    lui $v0, %hi(D_1F8000BC)
    lw $v0, %lo(D_1F8000BC)($v0)
    nop
    mult $v1, $v0
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    mflo $a3
    lui $v0, %hi(D_1F8000C0)
    lw $v0, %lo(D_1F8000C0)($v0)
    ori $a1, $a1, 0x30
    mult $v1, $v0
    lui $a2, 0x1F80
    sra $t0, $t0, 12
    lhu $v0, 0x0($t1)
    sra $a3, $a3, 12
    addu $v0, $v0, $t0
    sh $v0, 0x0($t1)
    lui $v0, %hi(D_1F800032)
    lhu $v0, %lo(D_1F800032)($v0)
    lui $v1, %hi(D_1F800034)
    lhu $v1, %lo(D_1F800034)($v1)
    addu $v0, $v0, $a3
    lui $at, %hi(D_1F800032)
    sh $v0, %lo(D_1F800032)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800034)
    sh $v1, %lo(D_1F800034)($at)
    jal ProjectSpiritLanceTrailEdge
     ori $a2, $a2, 0x30
    lw $t2, 0x20($sp)
    nop
    blez $t2, .L801B11A8
     ori $s7, $zero, 0x1
    lui $t2, 0x1F80
    ori $t2, $t2, 0x70
    sw $t2, 0x30($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x98
    lui $s3, 0x1F80
    ori $s3, $s3, 0x30
    lui $s5, 0x1F80
    ori $s5, $s5, 0x38
    lui $t2, 0x1F80
    ori $t2, $t2, 0x78
    sw $t2, 0x38($sp)
.L801B0FF0:
    bgez $s1, .L801B1000
     addiu $s0, $s1, -0x1
    ori $s1, $zero, 0x17
    addiu $s0, $s1, -0x1
.L801B1000:
    bgez $s0, .L801B100C
     addu $a1, $s6, $zero
    ori $s0, $zero, 0x17
.L801B100C:
    lw $a0, 0x30($sp)
    lw $a2, 0x10($fp)
    sh $zero, %lo(D_1F800030)($s2)
    lhu $t2, 0x18($sp)
    lhu $v1, %lo(D_1F800060)($s2)
    sh $t2, %lo(D_1F800034)($s2)
    lw $t2, 0x28($sp)
    lhu $v0, %lo(D_1F800068)($s2)
    addu $t2, $t2, $a2
    subu $v0, $t2, $v0
    sw $t2, 0x28($sp)
    sh $v1, %lo(D_1F800032)($s2)
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800074)($s2)
    addu $a0, $s6, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s5, $zero
    addu $a1, $s5, $zero
    lw $a0, 0x38($sp)
    jal ApplyMatrixSV
     addu $a2, $s5, $zero
    addu $a1, $s6, $zero
    lhu $v0, %lo(D_1F800068)($s2)
    lw $t2, 0x28($sp)
    lw $a0, 0x30($sp)
    addu $v0, $t2, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800074)($s2)
    addu $a0, $s6, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s3, $zero
    addu $a1, $s3, $zero
    lw $a0, 0x38($sp)
    jal ApplyMatrixSV
     addu $a2, $s3, $zero
    lw $v0, %lo(D_1F800060)($s2)
    lw $v1, 0x1C($fp)
    nop
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800060)($s2)
    lw $v0, %lo(D_1F800068)($s2)
    lw $v1, 0x28($fp)
    nop
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800068)($s2)
    sll $v0, $s0, 2
    addu $v0, $v0, $s4
    lw $a0, 0xC($v0)
    lhu $v0, %lo(D_1F800030)($s2)
    lhu $v1, 0x0($a0)
    addiu $s1, $s1, -0x1
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800030)($s2)
    lhu $v0, %lo(D_1F800032)($s2)
    lhu $v1, 0x2($a0)
    lw $a1, %lo(D_1F800044)($s2)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800032)($s2)
    lhu $v0, %lo(D_1F800034)($s2)
    lhu $v1, 0x4($a0)
    lw $a2, %lo(D_1F800008)($s2)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800034)($s2)
    lhu $v0, %lo(D_1F800038)($s2)
    lhu $v1, 0x0($a0)
    lw $a3, %lo(D_1F800058)($s2)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800038)($s2)
    lhu $v0, %lo(D_1F80003A)($s2)
    lhu $v1, 0x2($a0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F80003A)($s2)
    lhu $v0, %lo(D_1F80003C)($s2)
    lhu $t0, 0x4($a0)
    lw $v1, %lo(D_1F800040)($s2)
    addu $a0, $s0, $zero
    sw $a1, %lo(D_1F80004C)($s2)
    sw $a2, %lo(D_1F800050)($s2)
    sw $a3, %lo(D_1F80005C)($s2)
    addu $v0, $v0, $t0
    sw $v1, %lo(D_1F800048)($s2)
    jal SetRotMatrix
     sh $v0, %lo(D_1F80003C)($s2)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    jal ProjectSpiritLanceTrailEdge
     addu $a2, $s5, $zero
    addu $a0, $s2, $zero
    lw $t2, 0x20($sp)
    lw $a2, 0x20($sp)
    jal DrawSpiritLanceTrailSection
     subu $a1, $t2, $s7
    lw $t2, 0x20($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $t2, $s7
    beq $v0, $zero, .L801B0FF0
     nop
.L801B11A8:
    lw $t2, 0x10($sp)
    nop
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B11C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t2)
.L801B11C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1240
     nop
    lw $t2, 0x10($sp)
    nop
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B1208
     nop
    lw $v0, 0x8($s4)
    nop
    addiu $v0, $v0, -0x2
    sw $v0, 0x8($s4)
.L801B1208:
    lw $v0, 0x8($s4)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B1228
     addiu $v0, $zero, -0x1
    lw $t2, 0x10($sp)
    nop
    sh $v0, 0x0($t2)
.L801B1228:
    lw $t2, 0x10($sp)
    nop
    lhu $v0, 0x2($t2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t2)
.L801B1240:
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
