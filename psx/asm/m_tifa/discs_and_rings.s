# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B18C4 DrawTifaDisc
# WHAT IT DOES: Draws a disc of light: one colour in the middle, another at the edge.
# HOW: The view must have been set. Triangles go round from the middle; the last one ends at the first point again. All are half clear and
#      lie at the depth of the middle.
# Entry: the work record, how many corners, the colours of the middle and of the edge. Exit: the packet pointer moves on.
.section .text.DrawTifaDisc, "ax", @progbits
.globl DrawTifaDisc
DrawTifaDisc:
    addu $t1, $a0, $zero
    addiu $v0, $t1, 0x34
    sh $zero, 0x38($t1)
    sh $zero, 0x36($t1)
    sh $zero, 0x34($t1)
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xB4
    swc2 $14, 0x0($v0)
    addiu $v0, $t1, 0x24
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lui $t7, %hi(light_disc_points)
    addiu $t7, $t7, %lo(light_disc_points)
    lui $t2, %hi(tifa_next_packet)
    lw $t2, %lo(tifa_next_packet)($t2)
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xB8
    swc2 $14, 0x0($v0)
    blez $a1, .L801B1A28
     ori $t3, $zero, 0x1
    addu $t6, $v0, $zero
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t5, 0xFF00
    addiu $t0, $t2, 0x7
.L801B1950:
    lw $v0, 0xB8($t1)
    lui $v1, %hi(light_disc_points)
    addiu $v1, $v1, %lo(light_disc_points)
    beq $t3, $a1, .L801B196C
     sw $v0, 0xBC($t1)
    sll $v0, $t3, 3
    addu $v1, $v0, $v1
.L801B196C:
    lwc2 $0, 0x0($v1)
    lwc2 $1, 0x4($v1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($t6)
    lw $v0, 0xB4($t1)
    nop
    sw $v0, 0x1($t0)
    lw $v0, 0xB8($t1)
    addiu $t3, $t3, 0x1
    sw $v0, 0x9($t0)
    lw $v1, 0xBC($t1)
    ori $v0, $zero, 0x6
    sb $v0, -0x4($t0)
    ori $v0, $zero, 0x32
    sw $a2, -0x3($t0)
    sw $a3, 0xD($t0)
    sw $a3, 0x5($t0)
    sb $v0, 0x0($t0)
    sw $v1, 0x11($t0)
    lw $v0, 0x24($t1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x24($t1)
    addiu $t0, $t0, 0x1C
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    and $a0, $t2, $t4
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slt $v0, $a1, $t3
    beq $v0, $zero, .L801B1950
     addiu $t2, $t2, 0x1C
.L801B1A28:
    lui $at, %hi(tifa_next_packet)
    sw $t2, %lo(tifa_next_packet)($at)
    jr $ra
     nop

# @routine m_tifa 801B1A38 DrawTifaRing
# WHAT IT DOES: Draws a ring of light: one colour at the outer edge, another at the inner one.
# HOW: The view must have been set. Quads go round between the points of the two circles; the last one ends at the first points
#      again. All are half clear and lie at the depth of the first inner point.
# Entry: the work record, how many corners, the colours of the outer and of the inner edge. Exit: the packet pointer moves on.
.section .text.DrawTifaRing, "ax", @progbits
.globl DrawTifaRing
DrawTifaRing:
    addu $t1, $a0, $zero
    lui $t2, %hi(tifa_next_packet)
    lw $t2, %lo(tifa_next_packet)($t2)
    lui $t7, %hi(light_ring_outer_points)
    addiu $t7, $t7, %lo(light_ring_outer_points)
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xB8
    swc2 $14, 0x0($v0)
    lui $t7, %hi(light_ring_inner_points)
    addiu $t7, $t7, %lo(light_ring_inner_points)
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xC8
    swc2 $14, 0x0($v0)
    addiu $v0, $t1, 0x24
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    blez $a1, .L801B1BDC
     ori $t3, $zero, 0x1
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $t6, 0xFF00
    ori $t4, $zero, 0x8
    addiu $t0, $t2, 0x7
.L801B1ABC:
    lw $v0, 0xB8($t1)
    lw $v1, 0xC8($t1)
    lui $a0, %hi(light_ring_outer_points)
    addiu $a0, $a0, %lo(light_ring_outer_points)
    sw $v0, 0xBC($t1)
    beq $t3, $a1, .L801B1ADC
     sw $v1, 0xCC($t1)
    addu $a0, $t4, $a0
.L801B1ADC:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xB8
    swc2 $14, 0x0($v0)
    lui $v0, %hi(light_ring_inner_points)
    addiu $v0, $v0, %lo(light_ring_inner_points)
    beq $t3, $a1, .L801B1B0C
     nop
    addu $v0, $t4, $v0
.L801B1B0C:
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0xC8
    swc2 $14, 0x0($v0)
    lw $v0, 0xBC($t1)
    nop
    sw $v0, 0x1($t0)
    lw $v0, 0xB8($t1)
    addiu $t4, $t4, 0x8
    sw $v0, 0x9($t0)
    lw $v0, 0xCC($t1)
    addiu $t3, $t3, 0x1
    sw $v0, 0x11($t0)
    lw $v1, 0xC8($t1)
    ori $v0, $zero, 0x8
    sb $v0, -0x4($t0)
    ori $v0, $zero, 0x3A
    sw $a2, 0x5($t0)
    sw $a2, -0x3($t0)
    sw $a3, 0x15($t0)
    sw $a3, 0xD($t0)
    sb $v0, 0x0($t0)
    sw $v1, 0x19($t0)
    lw $v0, 0x24($t1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $t6
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x24($t1)
    addiu $t0, $t0, 0x24
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    and $a0, $t2, $t5
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $t6
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slt $v0, $a1, $t3
    beq $v0, $zero, .L801B1ABC
     addiu $t2, $t2, 0x24
.L801B1BDC:
    lui $at, %hi(tifa_next_packet)
    sw $t2, %lo(tifa_next_packet)($at)
    jr $ra
     nop

# @routine m_tifa 801B1BEC MakeTifaCirclePoints
# WHAT IT DOES: Makes the points of the disc.
# HOW: They lie on a circle at even angles, flat in front of the camera.
# Entry: how many, the radius. Exit: the points.
.section .text.MakeTifaCirclePoints, "ax", @progbits
.globl MakeTifaCirclePoints
MakeTifaCirclePoints:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    ori $v0, $zero, 0x1000
    sw $s4, 0x20($sp)
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B1C10
     nop
    break 7
.L801B1C10:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B1C28
     lui $at, 0x8000
    bne $v0, $at, .L801B1C28
     nop
    break 6
.L801B1C28:
    mflo $s4
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    blez $a0, .L801B1CB4
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
    sll $s3, $a0, 3
.L801B1C4C:
    jal rcos
     addu $a0, $s1, $zero
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(light_disc_points)
    addiu $at, $at, %lo(light_disc_points)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $s2, $v0
    lui $at, %hi(D_801F5038)
    addiu $at, $at, %lo(D_801F5038)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801F5036)
    addiu $at, $at, %lo(D_801F5036)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    addiu $s0, $s0, 0x8
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B1C4C
     addu $s1, $s1, $s4
.L801B1CB4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tifa 801B1CD8 MakeTifaRingPoints
# WHAT IT DOES: Makes the points of one edge of the ring.
# HOW: As for the disc.
# Entry: how many, the radius, the place for the points. Exit: the points.
.section .text.MakeTifaRingPoints, "ax", @progbits
.globl MakeTifaRingPoints
MakeTifaRingPoints:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    ori $v0, $zero, 0x1000
    sw $s5, 0x2C($sp)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1D0C
     nop
    break 7
.L801B1D0C:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1D24
     lui $at, 0x8000
    bne $v0, $at, .L801B1D24
     nop
    break 6
.L801B1D24:
    mflo $s5
    sw $ra, 0x30($sp)
    sw $s1, 0x1C($sp)
    blez $s3, .L801B1D88
     sw $s0, 0x18($sp)
    addu $s0, $a2, $zero
    addu $s1, $zero, $zero
.L801B1D40:
    jal rcos
     addu $a0, $s1, $zero
    mult $s4, $v0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($s0)
    mult $s4, $v0
    addu $s1, $s1, $s5
    addiu $s2, $s2, 0x1
    sh $zero, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x2($s0)
    slt $v0, $s2, $s3
    bne $v0, $zero, .L801B1D40
     addiu $s0, $s0, 0x8
.L801B1D88:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
