# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_death 801B0494 DrawDeathSweepQuads
# WHAT IT DOES: Draws the eight quads between two edges of the sweep.
# HOW: The points of this edge and of the last one were projected before. Half clear, shaded from one edge to the other.
# Entry: the working memory, the colour of this edge, the colour of the last one. Exit: the packet pointer moves on.
.section .text.DrawDeathSweepQuads, "ax", @progbits
.globl DrawDeathSweepQuads
DrawDeathSweepQuads:
    addiu $sp, $sp, -0x8
    addu $t6, $a0, $zero
    addu $t7, $a1, $zero
    addu $t8, $a2, $zero
    addu $t4, $zero, $zero
    sw $s0, 0x0($sp)
    ori $s0, $zero, 0x8
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $t3, %hi(death_packet_pointer)
    lw $t3, %lo(death_packet_pointer)($t3)
    lui $t9, 0xFF00
    addiu $t2, $t3, 0x7
.L801B04C8:
    addiu $t0, $t4, 0x1
    sll $a1, $t4, 2
    addu $a1, $a1, $t6
    sll $v1, $t0, 2
    addu $v1, $v1, $t6
    addu $t4, $t0, $zero
    lw $v0, 0x30($v1)
    lw $a0, 0x58($a1)
    lw $a2, 0x58($v1)
    lw $a3, 0xA8($a1)
    lw $t1, 0xA8($v1)
    addu $a0, $a0, $a2
    addu $a0, $a0, $a3
    addu $a0, $a0, $t1
    sw $v0, 0x1($t2)
    lw $v0, 0x30($a1)
    sra $a0, $a0, 4
    sw $v0, 0x9($t2)
    lw $v0, 0x80($v1)
    sll $a0, $a0, 2
    sw $v0, 0x11($t2)
    lw $v1, 0x80($a1)
    ori $v0, $zero, 0x3A
    sw $t7, -0x3($t2)
    sw $t7, 0x5($t2)
    sw $t8, 0xD($t2)
    sw $t8, 0x15($t2)
    sb $s0, -0x4($t2)
    sb $v0, 0x0($t2)
    sw $v1, 0x19($t2)
    addiu $t2, $t2, 0x24
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($t3)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    and $v1, $t3, $t5
    lw $v0, 0x70($a0)
    nop
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    slti $v0, $t4, 0x8
    bne $v0, $zero, .L801B04C8
     addiu $t3, $t3, 0x24
    lui $at, %hi(death_packet_pointer)
    sw $t3, %lo(death_packet_pointer)($at)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_death 801B05A4 ProjectDeathSweepEdge
# WHAT IT DOES: Projects one edge of the sweep.
# HOW: Halving three times gives seven points between the two ends. All nine get the height of the first end.
# Entry: the working memory, the two ends. Exit: the nine places on the screen and their depths.
.section .text.ProjectDeathSweepEdge, "ax", @progbits
.globl ProjectDeathSweepEdge
ProjectDeathSweepEdge:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a1, $zero
    lui $v0, %hi(death_edge_points)
    addiu $v0, $v0, %lo(death_edge_points)
    sw $ra, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lwl $v1, 0x3($s6)
    lwr $v1, 0x0($s6)
    lwl $a0, 0x7($s6)
    lwr $a0, 0x4($s6)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $a3, %hi(D_801D7558)
    addiu $a3, $a3, %lo(D_801D7558)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    addu $s5, $zero, $zero
    addu $s4, $s1, $zero
    ori $s3, $zero, 0x30
    addu $s0, $v0, $zero
    addu $s2, $zero, $zero
    lh $t0, 0x0($s0)
    lui $t3, %hi(D_801D7558)
    lh $t3, %lo(D_801D7558)($t3)
    lui $t1, %hi(D_801D751C)
    lh $t1, %lo(D_801D751C)($t1)
    lui $t2, %hi(D_801D755C)
    lh $t2, %lo(D_801D755C)($t2)
    addu $a3, $t0, $t3
    sra $a3, $a3, 1
    addu $a2, $t1, $t2
    sra $a2, $a2, 1
    addu $v1, $t0, $a3
    sra $v1, $v1, 1
    addu $v0, $t1, $a2
    sra $v0, $v0, 1
    addu $a0, $a3, $t3
    sra $a0, $a0, 1
    addu $a1, $a2, $t2
    sra $a1, $a1, 1
    addu $t0, $t0, $v1
    sra $t0, $t0, 1
    addu $t1, $t1, $v0
    sra $t1, $t1, 1
    lui $at, %hi(D_801D7528)
    sh $v1, %lo(D_801D7528)($at)
    addu $v1, $v1, $a3
    sra $v1, $v1, 1
    lui $at, %hi(D_801D752C)
    sh $v0, %lo(D_801D752C)($at)
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    lui $at, %hi(D_801D7538)
    sh $a3, %lo(D_801D7538)($at)
    addu $a3, $a3, $a0
    sra $a3, $a3, 1
    lui $at, %hi(D_801D753C)
    sh $a2, %lo(D_801D753C)($at)
    addu $a2, $a2, $a1
    sra $a2, $a2, 1
    lui $at, %hi(D_801D7548)
    sh $a0, %lo(D_801D7548)($at)
    addu $a0, $a0, $t3
    sra $a0, $a0, 1
    lui $at, %hi(D_801D754C)
    sh $a1, %lo(D_801D754C)($at)
    addu $a1, $a1, $t2
    sra $a1, $a1, 1
    lui $at, %hi(D_801D7520)
    sh $t0, %lo(D_801D7520)($at)
    lui $at, %hi(D_801D7524)
    sh $t1, %lo(D_801D7524)($at)
    lui $at, %hi(D_801D7530)
    sh $v1, %lo(D_801D7530)($at)
    lui $at, %hi(D_801D7534)
    sh $v0, %lo(D_801D7534)($at)
    lui $at, %hi(D_801D7540)
    sh $a3, %lo(D_801D7540)($at)
    lui $at, %hi(D_801D7544)
    sh $a2, %lo(D_801D7544)($at)
    lui $at, %hi(D_801D7550)
    sh $a0, %lo(D_801D7550)($at)
    lui $at, %hi(D_801D7554)
    sh $a1, %lo(D_801D7554)($at)
.L801B0730:
    addu $a1, $s1, $s3
    addiu $s3, $s3, 0x4
    addu $a0, $s0, $zero
    addiu $s0, $s0, 0x8
    addiu $s5, $s5, 0x1
    addiu $a2, $s1, 0x4
    lhu $v0, 0x2($s6)
    nop
    lui $at, %hi(D_801D751A)
    addiu $at, $at, %lo(D_801D751A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal RotTransPers
     addiu $a3, $s1, 0xC
    sw $v0, 0x58($s4)
    addiu $s4, $s4, 0x4
    slti $v0, $s5, 0x9
    bne $v0, $zero, .L801B0730
     addiu $s2, $s2, 0x8
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_death 801B07A8 DrawDeathTrailQuadReversed
# WHAT IT DOES: Draws one quad of the trail with its corners the other way round. Nothing is known to call it.
# HOW: As DrawDeathTrailQuad, but the colours are given.
# Entry: the working memory, the colour of this edge, the colour of the last one. Exit: the packet pointer moves on.
.section .text.DrawDeathTrailQuadReversed, "ax", @progbits
.globl DrawDeathTrailQuadReversed
DrawDeathTrailQuadReversed:
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $a3, %hi(death_packet_pointer)
    lw $a3, %lo(death_packet_pointer)($a3)
    lw $t0, 0xD0($a0)
    lw $t2, 0x8($a0)
    lw $v0, 0x34($a0)
    addu $t0, $t0, $t2
    sw $v0, 0x8($a3)
    lw $v0, 0x30($a0)
    sra $t0, $t0, 3
    sw $v0, 0x10($a3)
    lw $v0, 0x84($a0)
    sll $t0, $t0, 2
    sw $v0, 0x18($a3)
    lw $v1, 0x80($a0)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a3)
    ori $v0, $zero, 0x3A
    lui $a0, 0xFF00
    sw $a1, 0x4($a3)
    sw $a1, 0xC($a3)
    sw $a2, 0x14($a3)
    sw $a2, 0x1C($a3)
    sb $v0, 0x7($a3)
    sw $v1, 0x20($a3)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a3)
    addu $t0, $t0, $v0
    lw $v0, 0x70($t0)
    and $v1, $v1, $a0
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    and $t1, $a3, $t1
    sw $v1, 0x0($a3)
    lw $v0, 0x70($t0)
    addiu $a3, $a3, 0x24
    lui $at, %hi(death_packet_pointer)
    sw $a3, %lo(death_packet_pointer)($at)
    and $v0, $v0, $a0
    or $v0, $v0, $t1
    jr $ra
     sw $v0, 0x70($t0)

# @routine m_death 801B0858 DrawDeathTrailQuad
# WHAT IT DOES: Draws one quad of the blade's trail.
# HOW: The newer the edge, the farther its colour has gone from the base colour to the far colour. Half clear, shaded between the edges.
# Entry: the working memory with both edges, the number of this edge from the oldest on, how many there are. Exit: the packet pointer moves on.
.section .text.DrawDeathTrailQuad, "ax", @progbits
.globl DrawDeathTrailQuad
DrawDeathTrailQuad:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B086C
     nop
    break 7
.L801B086C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0884
     lui $at, 0x8000
    bne $v0, $at, .L801B0884
     nop
    break 6
.L801B0884:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0xD4
    sw $ra, 0x14($sp)
    mflo $a1
    jal DpqColor
     addiu $a2, $s0, 0xD8
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $a0, %hi(death_packet_pointer)
    lw $a0, %lo(death_packet_pointer)($a0)
    lw $v0, 0x30($s0)
    lw $v1, 0xD8($s0)
    lw $a1, 0xD0($s0)
    lw $t1, 0x8($s0)
    lw $a3, 0xDC($s0)
    addu $a1, $a1, $t1
    sw $v0, 0x8($a0)
    lw $v0, 0x34($s0)
    sra $a1, $a1, 3
    sw $v0, 0x10($a0)
    lw $v0, 0x80($s0)
    sll $a1, $a1, 2
    sw $v0, 0x18($a0)
    lw $t0, 0x84($s0)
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
    lui $at, %hi(death_packet_pointer)
    sw $a0, %lo(death_packet_pointer)($at)
    and $v0, $v0, $a3
    or $v0, $v0, $a2
    sw $v0, 0x70($a1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_death 801B0978 ProjectDeathTrailEdge
# WHAT IT DOES: Projects the two ends of the blade.
# HOW: Only the first one's depth is kept.
# Entry: the working memory, the two ends. Exit: the two places on the screen and the depth.
.section .text.ProjectDeathTrailEdge, "ax", @progbits
.globl ProjectDeathTrailEdge
ProjectDeathTrailEdge:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $a1, $zero
    addiu $a1, $s0, 0x30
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
    addiu $a1, $s0, 0x34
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

# @routine m_death 801B09EC DrawDeathLine
# WHAT IT DOES: Draws a line between two points in the battle. Nothing is known to call it.
# HOW: Half clear and of one colour. The depth of the first point gives its place in the order.
# Entry: the working memory, the two points, the colour. Exit: the packet pointer moves on.
.section .text.DrawDeathLine, "ax", @progbits
.globl DrawDeathLine
DrawDeathLine:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     sw $s2, 0x18($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s2, $s3, 0x4
    addu $a2, $s2, $zero
    addiu $s1, $s3, 0xC
    lui $s0, %hi(death_packet_pointer)
    lw $s0, %lo(death_packet_pointer)($s0)
    addu $a3, $s1, $zero
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $a0, $s5, $zero
    addiu $a1, $s0, 0x10
    addu $a2, $s2, $zero
    addu $a3, $s1, $zero
    jal RotTransPers
     sw $v0, 0x8($s3)
    lui $a0, 0xFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x52
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    sw $s4, 0x4($s0)
    sw $s4, 0xC($s0)
    sb $v0, 0x7($s0)
    lw $v0, 0x8($s3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x8($s3)
    and $a0, $s0, $a0
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0x14
    lui $at, %hi(death_packet_pointer)
    sw $s0, %lo(death_packet_pointer)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_death 801B0B1C GetDeathBonePoint
# WHAT IT DOES: Gives the place in the battle of a point on a part of an actor.
# HOW: The part's matrix already has the camera in it. The camera's place is taken off and its turn is undone.
# Entry: the part's matrix, the point on the part, where the place goes. Exit: the place.
.section .text.GetDeathBonePoint, "ax", @progbits
.globl GetDeathBonePoint
GetDeathBonePoint:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x64($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a2, $zero
    lui $a0, %hi(D_800FAA4C)
    addiu $a0, $a0, %lo(D_800FAA4C)
    sw $ra, 0x68($sp)
    sw $s0, 0x58($sp)
    lhu $v0, 0x14($s2)
    lhu $v1, 0x0($a0)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s2)
    lui $v1, %hi(D_800FAA50)
    lhu $v1, %lo(D_800FAA50)($v1)
    addiu $s0, $sp, 0x18
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x1C($s2)
    lui $v1, %hi(D_800FAA54)
    lhu $v1, %lo(D_800FAA54)($v1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addiu $s0, $sp, 0x38
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_death 801B0C20 DrawDeathScytheTrail
# WHAT IT DOES: Draws the trail of the blade.
# HOW: While the trail grows, the two ends of the blade are written into a ring of eight; a full ring loses its oldest entry. After that the oldest
#      entry goes in each frame. A quad is drawn between every two neighbours, from the oldest on.
# Entry: 1 while the trail grows. Exit: the packet pointer moves on.
.section .text.DrawDeathScytheTrail, "ax", @progbits
.globl DrawDeathScytheTrail
DrawDeathScytheTrail:
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_80154260)
    addiu $s0, $s0, %lo(D_80154260)
    addu $a0, $s0, $zero
    lui $a1, %hi(death_blade_inner_point)
    addiu $a1, $a1, %lo(death_blade_inner_point)
    addiu $a2, $sp, 0x10
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal GetDeathBonePoint
     sw $s2, 0x28($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(death_blade_outer_point)
    addiu $a1, $a1, %lo(death_blade_outer_point)
    addiu $a2, $sp, 0x18
    jal GetDeathBonePoint
     lui $s2, %hi(D_1F8000DC)
    beq $s1, $zero, .L801B0D84
     nop
    lui $v0, %hi(death_trail)
    addiu $v0, $v0, %lo(death_trail)
    lui $s0, %hi(death_trail_newest)
    lw $s0, %lo(death_trail_newest)($s0)
    lui $t1, %hi(death_trail_oldest)
    lw $t1, %lo(death_trail_oldest)($t1)
    lui $s1, %hi(death_trail_count)
    lw $s1, %lo(death_trail_count)($s1)
    sll $a0, $s0, 5
    addu $v1, $a0, $v0
    lwl $a1, 0x13($sp)
    lwr $a1, 0x10($sp)
    lwl $a2, 0x17($sp)
    lwr $a2, 0x14($sp)
    swl $a1, 0x3($v1)
    swr $a1, 0x0($v1)
    swl $a2, 0x7($v1)
    swr $a2, 0x4($v1)
    addiu $v0, $v0, 0x8
    addu $v0, $a0, $v0
    lwl $v1, 0x1B($sp)
    lwr $v1, 0x18($sp)
    lwl $a1, 0x1F($sp)
    lwr $a1, 0x1C($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    addiu $s1, $s1, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801B0D1C
     addiu $s0, $s0, 0x1
    ori $s1, $zero, 0x8
.L801B0D1C:
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801B0D2C
     nop
    addu $s0, $zero, $zero
.L801B0D2C:
    bne $s0, $t1, .L801B0D64
     sll $v0, $s0, 5
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $s1, $s1, -0x1
    bgez $s1, .L801B0D54
     addiu $t1, $s0, 0x1
    addu $s1, $zero, $zero
.L801B0D54:
    slti $v0, $t1, 0x8
    bne $v0, $zero, .L801B0D64
     nop
    addu $t1, $zero, $zero
.L801B0D64:
    lui $at, %hi(death_trail_newest)
    sw $s0, %lo(death_trail_newest)($at)
    lui $at, %hi(death_trail_oldest)
    sw $t1, %lo(death_trail_oldest)($at)
    lui $at, %hi(death_trail_count)
    sw $s1, %lo(death_trail_count)($at)
    j .L801B0DD0
     nop
.L801B0D84:
    lui $v1, %hi(death_trail_oldest)
    lw $v1, %lo(death_trail_oldest)($v1)
    lui $v0, %hi(death_trail_newest)
    lw $v0, %lo(death_trail_newest)($v0)
    nop
    beq $v1, $v0, .L801B0DD0
     addu $t1, $v1, $zero
    sll $v0, $t1, 5
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x8
    bne $v0, $zero, .L801B0DC8
     nop
    addu $t1, $zero, $zero
.L801B0DC8:
    lui $at, %hi(death_trail_oldest)
    sw $t1, %lo(death_trail_oldest)($at)
.L801B0DD0:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x68
    ori $a1, $zero, 0x28
    jal SetFarColor
     ori $a2, $zero, 0x28
    addu $a0, $s2, $zero
    ori $s3, $zero, 0x1
    lui $v0, %hi(death_trail)
    addiu $v0, $v0, %lo(death_trail)
    addu $s4, $v0, $zero
    addiu $v0, $s4, 0x8
    addu $s5, $v0, $zero
    lui $s1, %hi(death_trail_oldest)
    lw $s1, %lo(death_trail_oldest)($s1)
    lui $s6, %hi(death_trail_count)
    lw $s6, %lo(death_trail_count)($s6)
    ori $v0, $zero, 0x10
    sw $v0, %lo(D_1F8000D8)($s2)
    sw $v0, %lo(D_1F8000D4)($s2)
    sll $a2, $s1, 5
    addu $a1, $a2, $s4
    jal ProjectDeathTrailEdge
     addu $a2, $a2, $s5
    addu $s0, $s1, $zero
.L801B0E44:
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801B0E58
     addiu $t1, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t1, $s0, 0x1
.L801B0E58:
    slti $v0, $t1, 0x8
    bne $v0, $zero, .L801B0E6C
     sll $a2, $t1, 5
    addu $t1, $zero, $zero
    sll $a2, $t1, 5
.L801B0E6C:
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0ED0
     addu $a0, $s2, $zero
    addu $a1, $a2, $s4
    addu $a2, $a2, $s5
    lw $v0, %lo(D_1F800030)($s2)
    lw $v1, %lo(D_1F800034)($s2)
    lw $a3, %lo(D_1F800008)($s2)
    lw $t0, %lo(D_1F8000D8)($s2)
    addiu $s0, $s0, 0x1
    sw $v0, %lo(D_1F800080)($s2)
    sw $v1, %lo(D_1F800084)($s2)
    sw $a3, %lo(D_1F8000D0)($s2)
    jal ProjectDeathTrailEdge
     sw $t0, %lo(D_1F8000DC)($s2)
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    jal DrawDeathTrailQuad
     addu $a2, $s6, $zero
    j .L801B0E44
     addiu $s3, $s3, 0x1
.L801B0ED0:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_death 801B0EFC DrawDeathSweep
# WHAT IT DOES: Draws the wide sweep of the scythe round the reaper.
# HOW: The scythe gives only the way from the reaper; the sweep reaches from 300 to 4400 along it, 700 above the reaper's place. It keeps its
#      ring of eight as DrawDeathScytheTrail does. Between two neighbours the edge is turned in steps of 128, so that the sweep stays round, and its
#      distance changes evenly. Every edge drifts outwards, the outer end twice as fast. The colours are mixed first from entry to entry and
#      then from step to step.
# Entry: 1 while the sweep grows. Exit: the packet pointer moves on.
.section .text.DrawDeathSweep, "ax", @progbits
.globl DrawDeathSweep
DrawDeathSweep:
    addiu $sp, $sp, -0x78
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(D_80154260)
    addiu $a0, $a0, %lo(D_80154260)
    lui $a1, %hi(death_blade_inner_point)
    addiu $a1, $a1, %lo(death_blade_inner_point)
    addiu $a2, $sp, 0x10
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    jal GetDeathBonePoint
     sw $s0, 0x50($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x110
    lui $a0, 0x1F80
    ori $a0, $a0, 0x110
    lui $a1, 0x1F80
    lh $v0, 0x10($sp)
    lui $s0, %hi(death_reaper_place)
    addiu $s0, $s0, %lo(death_reaper_place)
    lui $at, %hi(D_1F800114)
    sw $zero, %lo(D_1F800114)($at)
    lh $a2, 0x0($s0)
    lh $v1, 0x14($sp)
    lui $a3, %hi(D_801D666C)
    lh $a3, %lo(D_801D666C)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_1F800110)
    sw $v0, %lo(D_1F800110)($at)
    lui $at, %hi(D_1F800118)
    sw $v1, %lo(D_1F800118)($at)
    jal func_80039EC4
     ori $a1, $a1, 0x110
    lui $s2, %hi(D_1F8000DC)
    lui $a3, %hi(D_801D666A)
    lhu $a3, %lo(D_801D666A)($a3)
    lw $a0, 0x0($s3)
    lhu $a2, 0x0($s0)
    lui $a1, %hi(D_1F800118)
    lw $a1, %lo(D_1F800118)($a1)
    addiu $a3, $a3, -0x2BC
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    sra $v0, $v0, 12
    addu $v0, $a2, $v0
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sh $v0, 0x10($sp)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801D666C)
    lhu $v1, %lo(D_801D666C)($v1)
    sra $v0, $v0, 12
    sh $a3, 0x1A($sp)
    sh $a3, 0x12($sp)
    addu $v0, $v1, $v0
    sh $v0, 0x14($sp)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addu $a2, $a2, $v0
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $a2, 0x18($sp)
    beq $s1, $zero, .L801B119C
     sh $v1, 0x1C($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11E8
     nop
    lui $v1, %hi(death_trail)
    addiu $v1, $v1, %lo(death_trail)
    lui $s7, %hi(death_trail_newest)
    lw $s7, %lo(death_trail_newest)($s7)
    lui $s4, %hi(death_trail_oldest)
    lw $s4, %lo(death_trail_oldest)($s4)
    lui $s1, %hi(death_trail_count)
    lw $s1, %lo(death_trail_count)($s1)
    sll $a0, $s7, 5
    addu $v0, $a0, $v1
    lwl $a1, 0x13($sp)
    lwr $a1, 0x10($sp)
    lwl $a2, 0x17($sp)
    lwr $a2, 0x14($sp)
    swl $a1, 0x3($v0)
    swr $a1, 0x0($v0)
    swl $a2, 0x7($v0)
    swr $a2, 0x4($v0)
    addiu $v0, $v1, 0x8
    addu $v0, $a0, $v0
    lwl $a1, 0x1B($sp)
    lwr $a1, 0x18($sp)
    lwl $a2, 0x1F($sp)
    lwr $a2, 0x1C($sp)
    swl $a1, 0x3($v0)
    swr $a1, 0x0($v0)
    swl $a2, 0x7($v0)
    swr $a2, 0x4($v0)
    ori $v0, $zero, 0x1
    addiu $v1, $v1, 0x10
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addu $a0, $a0, $v1
    lw $v0, 0x0($s3)
    lw $v1, 0x4($s3)
    lw $a1, 0x8($s3)
    lw $a2, 0xC($s3)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    sw $a1, 0x8($a0)
    sw $a2, 0xC($a0)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801B1134
     addiu $s7, $s7, 0x1
    ori $s1, $zero, 0x8
.L801B1134:
    slti $v0, $s7, 0x8
    bne $v0, $zero, .L801B1144
     nop
    addu $s7, $zero, $zero
.L801B1144:
    bne $s7, $s4, .L801B117C
     sll $v0, $s7, 5
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $s1, $s1, -0x1
    bgez $s1, .L801B116C
     addiu $s4, $s7, 0x1
    addu $s1, $zero, $zero
.L801B116C:
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B117C
     nop
    addu $s4, $zero, $zero
.L801B117C:
    lui $at, %hi(death_trail_newest)
    sw $s7, %lo(death_trail_newest)($at)
    lui $at, %hi(death_trail_oldest)
    sw $s4, %lo(death_trail_oldest)($at)
    lui $at, %hi(death_trail_count)
    sw $s1, %lo(death_trail_count)($at)
    j .L801B11E8
     nop
.L801B119C:
    lui $v1, %hi(death_trail_oldest)
    lw $v1, %lo(death_trail_oldest)($v1)
    lui $v0, %hi(death_trail_newest)
    lw $v0, %lo(death_trail_newest)($v0)
    nop
    beq $v1, $v0, .L801B11E8
     addu $s4, $v1, $zero
    sll $v0, $s4, 5
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B11E0
     nop
    addu $s4, $zero, $zero
.L801B11E0:
    lui $at, %hi(death_trail_oldest)
    sw $s4, %lo(death_trail_oldest)($at)
.L801B11E8:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x10
    sw $v0, %lo(D_1F8000D8)($s2)
    jal SetRotMatrix
     sw $v0, %lo(D_1F8000D4)($s2)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $t4, $zero, 0x1
    lui $fp, %hi(death_reaper_place)
    addiu $fp, $fp, %lo(death_reaper_place)
    sw $t4, 0x28($sp)
    addiu $t4, $s2, %lo(D_1F800110)
    sw $t4, 0x40($sp)
    addiu $t4, $s2, %lo(D_1F8000F0)
    sw $t4, 0x48($sp)
    lui $t4, %hi(death_trail)
    addiu $t4, $t4, %lo(death_trail)
    lui $v0, %hi(death_trail_oldest)
    lw $v0, %lo(death_trail_oldest)($v0)
    addiu $a2, $t4, 0x8
    sll $v0, $v0, 5
    addu $a1, $v0, $t4
    jal ProjectDeathSweepEdge
     addu $a2, $v0, $a2
    lui $s7, %hi(death_trail_oldest)
    lw $s7, %lo(death_trail_oldest)($s7)
    lui $t4, %hi(death_trail_count)
    lw $t4, %lo(death_trail_count)($t4)
    nop
    sw $t4, 0x30($sp)
.L801B126C:
    slti $v0, $s7, 0x8
    bne $v0, $zero, .L801B1280
     addiu $s4, $s7, 0x1
    addu $s7, $zero, $zero
    addiu $s4, $s7, 0x1
.L801B1280:
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B1294
     sll $s1, $s4, 5
    addu $s4, $zero, $zero
    sll $s1, $s4, 5
.L801B1294:
    lui $at, %hi(D_801D668A)
    addiu $at, $at, %lo(D_801D668A)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B1AC0
     sll $s0, $s7, 5
    lui $t4, %hi(death_trail)
    addiu $t4, $t4, %lo(death_trail)
    addu $v0, $s0, $t4
    lui $a2, %hi(death_sweep_edges)
    addiu $a2, $a2, %lo(death_sweep_edges)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lui $a1, %hi(death_sweep_edges)
    addiu $a1, $a1, %lo(death_sweep_edges)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, %lo(D_1F800023)($s2)
    swr $v0, %lo(D_1F800020)($s2)
    swl $v1, %lo(D_1F800027)($s2)
    swr $v1, %lo(D_1F800024)($s2)
    addiu $v0, $t4, 0x8
    addu $v0, $s0, $v0
    lui $a2, %hi(D_801D6D20)
    addiu $a2, $a2, %lo(D_801D6D20)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lui $a1, %hi(D_801D6D20)
    addiu $a1, $a1, %lo(D_801D6D20)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, %lo(D_1F80002B)($s2)
    swr $v0, %lo(D_1F800028)($s2)
    swl $v1, %lo(D_1F80002F)($s2)
    swr $v1, %lo(D_1F80002C)($s2)
    lw $a0, 0x40($sp)
    lw $a1, 0x40($sp)
    lhu $v1, %lo(D_1F800020)($s2)
    ori $t4, $zero, 0x1
    sw $t4, 0x38($sp)
    sw $zero, %lo(D_1F800114)($s2)
    lh $a2, 0x0($fp)
    lhu $v0, %lo(D_1F800024)($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    subu $v1, $v1, $a2
    sll $v0, $v0, 16
    sw $v1, %lo(D_1F800110)($s2)
    lh $v1, 0x4($fp)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, %lo(D_1F800118)($s2)
    addu $a0, $v0, $zero
    jal SquareRoot0
     sw $a0, %lo(D_1F8000E0)($s2)
    lw $a0, 0x40($sp)
    lw $a1, 0x40($sp)
    lhu $v1, %lo(D_1F800028)($s2)
    sw $v0, %lo(D_1F8000E0)($s2)
    sw $zero, %lo(D_1F800114)($s2)
    lh $a2, 0x0($fp)
    lhu $v0, %lo(D_1F80002C)($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    subu $v1, $v1, $a2
    sll $v0, $v0, 16
    sw $v1, %lo(D_1F800110)($s2)
    lh $v1, 0x4($fp)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, %lo(D_1F800118)($s2)
    addu $a0, $v0, $zero
    jal SquareRoot0
     sw $a0, %lo(D_1F8000E4)($s2)
    sw $v0, %lo(D_1F8000E4)($s2)
    lui $at, %hi(death_trail)
    addiu $at, $at, %lo(death_trail)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x0($fp)
    lw $a0, 0x40($sp)
    sw $zero, %lo(D_1F800114)($s2)
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800110)($s2)
    lui $at, %hi(D_801D6680)
    addiu $at, $at, %lo(D_801D6680)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x4($fp)
    lw $a1, 0x40($sp)
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, %lo(D_1F800118)($s2)
    addu $a0, $v0, $zero
    jal SquareRoot0
     sw $a0, %lo(D_1F8000E8)($s2)
    sw $v0, %lo(D_1F8000E8)($s2)
    lui $at, %hi(D_801D6684)
    addiu $at, $at, %lo(D_801D6684)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x0($fp)
    lw $a0, 0x40($sp)
    sw $zero, %lo(D_1F800114)($s2)
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800110)($s2)
    lui $at, %hi(D_801D6688)
    addiu $at, $at, %lo(D_801D6688)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x4($fp)
    lw $a1, 0x40($sp)
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, %lo(D_1F800118)($s2)
    addu $a0, $v0, $zero
    jal SquareRoot0
     sw $a0, %lo(D_1F8000EC)($s2)
    lui $t4, %hi(D_801D668C)
    addiu $t4, $t4, %lo(D_801D668C)
    addu $s0, $s0, $t4
    sw $v0, %lo(D_1F8000EC)($s2)
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    lw $a0, 0x8($s0)
    lw $a1, 0xC($s0)
    sw $v0, %lo(D_1F800110)($s2)
    sw $v1, %lo(D_1F800114)($s2)
    sw $a0, %lo(D_1F800118)($s2)
    sw $a1, %lo(D_1F80011C)($s2)
    addu $v0, $s1, $t4
    lw $v1, 0x0($v0)
    lw $a0, 0x4($v0)
    lw $a1, 0x8($v0)
    lw $a2, 0xC($v0)
    sw $v1, %lo(D_1F800120)($s2)
    sw $a0, %lo(D_1F800124)($s2)
    sw $a1, %lo(D_1F800128)($s2)
    sw $a2, %lo(D_1F80012C)($s2)
    addiu $a1, $s2, %lo(D_1F800120)
    lw $a0, 0x40($sp)
    jal AngleBetweenVectors
     addiu $a2, $s2, %lo(D_1F800130)
    sra $s6, $v0, 7
    sw $v0, 0x20($sp)
    slti $v0, $s6, 0x2
    bne $v0, $zero, .L801B17B0
     ori $s3, $zero, 0x1
    lw $a3, %lo(D_1F8000E0)($s2)
    lw $v0, %lo(D_1F8000E8)($s2)
    nop
    subu $a3, $a3, $v0
    div $zero, $a3, $s6
    bne $s6, $zero, .L801B1550
     nop
    break 7
.L801B1550:
    addiu $at, $zero, -0x1
    bne $s6, $at, .L801B1568
     lui $at, 0x8000
    bne $a3, $at, .L801B1568
     nop
    break 6
.L801B1568:
    mflo $a3
    lw $a2, %lo(D_1F8000E4)($s2)
    lw $v0, %lo(D_1F8000EC)($s2)
    nop
    subu $a2, $a2, $v0
    div $zero, $a2, $s6
    bne $s6, $zero, .L801B158C
     nop
    break 7
.L801B158C:
    addiu $at, $zero, -0x1
    bne $s6, $at, .L801B15A4
     lui $at, 0x8000
    bne $a2, $at, .L801B15A4
     nop
    break 6
.L801B15A4:
    mflo $a2
    lhu $v1, 0x0($fp)
    lhu $v0, %lo(D_1F800020)($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, %lo(D_1F800020)($s2)
    lhu $v0, %lo(D_1F800024)($s2)
    lhu $a0, 0x4($fp)
    lhu $v1, %lo(D_1F800028)($s2)
    lhu $a1, 0x0($fp)
    subu $v0, $v0, $a0
    sh $v0, %lo(D_1F800024)($s2)
    lhu $v0, %lo(D_1F80002C)($s2)
    lhu $a0, %lo(D_1F800022)($s2)
    subu $v1, $v1, $a1
    sw $a3, %lo(D_1F8000E0)($s2)
    lw $a1, %lo(D_1F8000E0)($s2)
    sh $v1, %lo(D_1F800028)($s2)
    sw $a2, %lo(D_1F8000E4)($s2)
    lw $a2, %lo(D_1F8000E4)($s2)
    lhu $v1, 0x4($fp)
    sh $a0, %lo(D_1F80001A)($s2)
    sh $a0, %lo(D_1F800012)($s2)
    sw $a1, %lo(D_1F8000E8)($s2)
    subu $v0, $v0, $v1
    sh $v0, %lo(D_1F80002C)($s2)
    slt $v0, $s3, $s6
    beq $v0, $zero, .L801B17A8
     sw $a2, %lo(D_1F8000EC)($s2)
    ori $s0, $zero, 0x10
.L801B161C:
    lw $v1, %lo(D_1F8000E0)($s2)
    lw $v0, %lo(D_1F800110)($s2)
    nop
    mult $v1, $v0
    lw $v1, %lo(D_1F8000E0)($s2)
    mflo $t2
    lw $v0, %lo(D_1F800118)($s2)
    nop
    mult $v1, $v0
    sll $a0, $s3, 7
    lw $v1, %lo(D_1F8000E4)($s2)
    mflo $t3
    lw $v0, %lo(D_1F800110)($s2)
    addiu $a2, $s2, %lo(D_1F800130)
    mult $v1, $v0
    lw $a1, 0x48($sp)
    lw $t1, %lo(D_1F8000E4)($s2)
    lw $v0, %lo(D_1F8000E0)($s2)
    lw $v1, %lo(D_1F8000E8)($s2)
    lw $a3, %lo(D_1F800118)($s2)
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F8000E0)($s2)
    lw $v0, %lo(D_1F8000E4)($s2)
    lw $v1, %lo(D_1F8000EC)($s2)
    sra $t2, $t2, 12
    addu $v0, $v0, $v1
    mflo $t0
    sw $v0, %lo(D_1F8000E4)($s2)
    lhu $v0, %lo(D_1F800020)($s2)
    mult $t1, $a3
    sra $t3, $t3, 12
    subu $v0, $v0, $t2
    sh $v0, %lo(D_1F800010)($s2)
    lhu $v0, %lo(D_1F800024)($s2)
    lhu $v1, %lo(D_1F80002C)($s2)
    subu $v0, $v0, $t3
    sh $v0, %lo(D_1F800014)($s2)
    lhu $v0, %lo(D_1F800028)($s2)
    sra $t0, $t0, 12
    subu $v0, $v0, $t0
    sh $v0, %lo(D_1F800018)($s2)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal BuildAxisAngleMatrix
     sh $v1, %lo(D_1F80001C)($s2)
    addiu $a1, $s2, %lo(D_1F800010)
    lw $a0, 0x48($sp)
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    addiu $a1, $s2, %lo(D_1F800018)
    lw $a0, 0x48($sp)
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, %lo(D_1F800010)($s2)
    lhu $v1, 0x0($fp)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(death_sweep_edges)
    addiu $at, $at, %lo(death_sweep_edges)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, %lo(D_1F800014)($s2)
    lhu $v1, 0x4($fp)
    addiu $s3, $s3, 0x1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D6D1C)
    addiu $at, $at, %lo(D_801D6D1C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, %lo(D_1F800018)($s2)
    lw $t4, 0x38($sp)
    lhu $v1, 0x0($fp)
    addiu $t4, $t4, 0x1
    addu $v0, $v0, $v1
    sw $t4, 0x38($sp)
    lui $at, %hi(D_801D6D20)
    addiu $at, $at, %lo(D_801D6D20)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, %lo(D_1F80001C)($s2)
    lhu $v1, 0x4($fp)
    lui $t4, %hi(death_sweep_edges)
    addiu $t4, $t4, %lo(death_sweep_edges)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D6D24)
    addiu $at, $at, %lo(D_801D6D24)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v1, %lo(D_1F800012)($s2)
    addu $v0, $s0, $t4
    sh $v1, 0xA($v0)
    lui $at, %hi(D_801D6D1A)
    addiu $at, $at, %lo(D_801D6D1A)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801B161C
     addiu $s0, $s0, 0x10
.L801B17A8:
    j .L801B17B4
     addiu $s6, $s6, -0x1
.L801B17B0:
    addu $s6, $zero, $zero
.L801B17B4:
    sll $v1, $s4, 5
    addiu $s6, $s6, 0x2
    lw $t4, 0x38($sp)
    ori $s1, $zero, 0x1000
    sll $a1, $t4, 4
    lui $t4, %hi(death_sweep_edges)
    addiu $t4, $t4, %lo(death_sweep_edges)
    addu $a0, $a1, $t4
    lui $t4, %hi(death_trail)
    addiu $t4, $t4, %lo(death_trail)
    addu $v0, $v1, $t4
    lwl $a2, 0x3($v0)
    lwr $a2, 0x0($v0)
    lwl $a3, 0x7($v0)
    lwr $a3, 0x4($v0)
    swl $a2, 0x3($a0)
    swr $a2, 0x0($a0)
    swl $a3, 0x7($a0)
    swr $a3, 0x4($a0)
    lui $t4, %hi(D_801D6D20)
    addiu $t4, $t4, %lo(D_801D6D20)
    addu $a1, $a1, $t4
    lui $t4, %hi(death_trail)
    addiu $t4, $t4, %lo(death_trail)
    addiu $v0, $t4, 0x8
    addu $v1, $v1, $v0
    lwl $v0, 0x3($v1)
    lwr $v0, 0x0($v1)
    lwl $a0, 0x7($v1)
    lwr $a0, 0x4($v1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $a0, 0x7($a1)
    swr $a0, 0x4($a1)
    sll $a3, $s7, 5
    lw $t4, 0x30($sp)
    lw $v1, %lo(D_1F800110)($s2)
    div $zero, $s1, $t4
    bne $t4, $zero, .L801B1858
     nop
    break 7
.L801B1858:
    addiu $at, $zero, -0x1
    bne $t4, $at, .L801B1870
     lui $at, 0x8000
    bne $s1, $at, .L801B1870
     nop
    break 6
.L801B1870:
    mflo $t0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(death_trail)
    addiu $at, $at, %lo(death_trail)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(death_trail)
    addiu $at, $at, %lo(death_trail)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lw $v1, %lo(D_1F800118)($s2)
    ori $a0, $zero, 0x78
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_801D6680)
    addiu $at, $at, %lo(D_801D6680)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D6680)
    addiu $at, $at, %lo(D_801D6680)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lw $v1, %lo(D_1F800110)($s2)
    ori $a1, $zero, 0x1A
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_801D6684)
    addiu $at, $at, %lo(D_801D6684)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D6684)
    addiu $at, $at, %lo(D_801D6684)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lw $v1, %lo(D_1F800118)($s2)
    lw $t4, 0x28($sp)
    sll $v0, $v1, 1
    mult $t0, $t4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_801D6688)
    addiu $at, $at, %lo(D_801D6688)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D6688)
    addiu $at, $at, %lo(D_801D6688)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lw $v0, %lo(D_1F8000D8)($s2)
    ori $a2, $zero, 0x1A
    mflo $s0
    jal SetFarColor
     sw $v0, %lo(D_1F8000DC)($s2)
    addiu $a0, $s2, %lo(D_1F8000D4)
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s2, %lo(D_1F8000D8)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    div $zero, $s1, $s6
    bne $s6, $zero, .L801B19CC
     nop
    break 7
.L801B19CC:
    addiu $at, $zero, -0x1
    bne $s6, $at, .L801B19E4
     lui $at, 0x8000
    bne $s1, $at, .L801B19E4
     nop
    break 6
.L801B19E4:
    mflo $t4
    lw $v0, %lo(D_1F8000DC)($s2)
    ori $s3, $zero, 0x1
    sw $v0, 0x20($sp)
    slt $v0, $s3, $s6
    beq $v0, $zero, .L801B1AAC
     sw $t4, 0x38($sp)
    lui $t4, %hi(D_801D6D20)
    addiu $t4, $t4, %lo(D_801D6D20)
    addiu $s5, $t4, 0x10
    lui $t4, %hi(death_sweep_edges)
    addiu $t4, $t4, %lo(death_sweep_edges)
    addiu $s4, $t4, 0x10
    addu $s0, $zero, $zero
.L801B1A1C:
    addu $a0, $s2, $zero
.L801B1A20:
    lw $v0, 0x30($a0)
    lw $v1, 0x58($a0)
    addiu $s0, $s0, 0x1
    sw $v0, 0x80($a0)
    sw $v1, 0xA8($a0)
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L801B1A20
     addiu $a0, $a0, 0x4
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    jal ProjectDeathSweepEdge
     addu $a2, $s5, $zero
    lw $t4, 0x38($sp)
    nop
    mult $t4, $s3
    addiu $s5, $s5, 0x10
    addiu $s4, $s4, 0x10
    lbu $a0, %lo(D_1F8000D8)($s2)
    lw $s1, 0x20($sp)
    lbu $a1, %lo(D_1F8000D9)($s2)
    lbu $a2, %lo(D_1F8000DA)($s2)
    mflo $s0
    jal SetFarColor
     addiu $s3, $s3, 0x1
    addiu $a0, $s2, %lo(D_1F8000DC)
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $sp, 0x20
    addu $a0, $s2, $zero
    lw $a1, 0x20($sp)
    jal DrawDeathSweepQuads
     addu $a2, $s1, $zero
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801B1A1C
     addu $s0, $zero, $zero
.L801B1AAC:
    lw $t4, 0x28($sp)
    addiu $s7, $s7, 0x1
    addiu $t4, $t4, 0x1
    j .L801B126C
     sw $t4, 0x28($sp)
.L801B1AC0:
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
