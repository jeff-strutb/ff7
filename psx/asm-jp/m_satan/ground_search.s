# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B1E60 SortSatanSlamTriangles
# WHAT IT DOES: Puts the triangles of the ground into the lists of their squares.
# HOW: The middle of the three corners tells the square.
# Entry: the work record, the points, the list with its count in front. Exit: the place behind the list.
.section .text.SortSatanSlamTriangles, "ax", @progbits
.globl SortSatanSlamTriangles
SortSatanSlamTriangles:
    addiu $sp, $sp, -0x8
    addu $a3, $a0, $zero
    addu $t3, $a1, $zero
    addiu $t1, $a2, 0x4
    lhu $t5, 0x0($a2)
    nop
    beq $t5, $zero, .L801B2038
     addu $t2, $zero, $zero
    lui $t4, 0x5555
    ori $t4, $t4, 0x5556
    lui $t6, %hi(satan_squares)
    addiu $t6, $t6, %lo(satan_squares)
    addiu $t0, $a2, 0x8
.L801B1E94:
    lhu $v0, 0x0($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($a3)
    swr $v1, 0x70($a3)
    swl $a0, 0x77($a3)
    swr $a0, 0x74($a3)
    lhu $v0, -0x2($t0)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($a3)
    swr $v1, 0x78($a3)
    swl $a0, 0x7F($a3)
    swr $a0, 0x7C($a3)
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($a3)
    swr $v1, 0x80($a3)
    swl $a0, 0x87($a3)
    swr $a0, 0x84($a3)
    lh $v0, 0x70($a3)
    lh $v1, 0x78($a3)
    lh $a0, 0x80($a3)
    addu $v0, $v0, $v1
    addu $a2, $v0, $a0
    mult $a2, $t4
    lh $v0, 0x74($a3)
    lh $v1, 0x7C($a3)
    lh $a0, 0x84($a3)
    mfhi $a1
    addu $v0, $v0, $v1
    addu $v1, $v0, $a0
    mult $v1, $t4
    sra $v0, $a2, 31
    subu $a2, $a1, $v0
    addiu $a2, $a2, 0x888
    addu $a0, $a2, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v1, $v0, $v1
    bgez $a2, .L801B1F74
     addiu $v1, $v1, 0xE70
    addiu $a0, $a2, 0x1FF
.L801B1F74:
    sra $a2, $a0, 9
    bgez $v1, .L801B1F84
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x1FF
.L801B1F84:
    sra $v1, $v0, 9
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t6
    sll $v1, $a2, 2
    addu $a1, $v1, $v0
    lw $a0, 0x0($a1)
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801B1FD8
     addiu $t2, $t2, 0x1
    lui $v1, %hi(satan_square_face_count)
    lw $v1, %lo(satan_square_face_count)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(satan_square_faces)
    addiu $at, $at, %lo(satan_square_faces)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L801B1FD8:
    addiu $t0, $t0, 0x10
    lui $a0, %hi(satan_square_face_count)
    lw $a0, %lo(satan_square_face_count)($a0)
    lui $v0, %hi(satan_square_faces)
    addiu $v0, $v0, %lo(satan_square_faces)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v0, $v1, $v0
    sw $v0, 0x0($a1)
    lui $at, %hi(D_801E4D44)
    addiu $at, $at, %lo(D_801E4D44)
    addu $at, $at, $v1
    sw $t1, 0x0($at)
    addiu $a0, $a0, 0x1
    slt $v0, $t2, $t5
    lui $at, %hi(D_801E4D48)
    addiu $at, $at, %lo(D_801E4D48)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(satan_square_face_count)
    sw $a0, %lo(satan_square_face_count)($at)
    bne $v0, $zero, .L801B1E94
     addiu $t1, $t1, 0x10
.L801B2038:
    addu $v0, $t1, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_satan 801B2048 SortSatanSlamQuads
# WHAT IT DOES: Puts the quads of the ground into the lists of their squares.
# HOW: The same as for the triangles, with the middle of four corners.
# Entry: the work record, the points, the list with its count in front. Exit: the place behind the list.
.section .text.SortSatanSlamQuads, "ax", @progbits
.globl SortSatanSlamQuads
SortSatanSlamQuads:
    addiu $sp, $sp, -0x8
    addu $a3, $a0, $zero
    addu $t2, $a1, $zero
    addiu $t1, $a2, 0x4
    lhu $t4, 0x0($a2)
    nop
    beq $t4, $zero, .L801B225C
     addu $t3, $zero, $zero
    lui $t6, %hi(satan_squares)
    addiu $t6, $t6, %lo(satan_squares)
    ori $t5, $zero, 0x1
    addiu $t0, $a2, 0xA
.L801B2078:
    lhu $v0, 0x0($t1)
    nop
    addu $v0, $t2, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($a3)
    swr $v1, 0x70($a3)
    swl $a0, 0x77($a3)
    swr $a0, 0x74($a3)
    lhu $v0, -0x4($t0)
    nop
    addu $v0, $t2, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($a3)
    swr $v1, 0x78($a3)
    swl $a0, 0x7F($a3)
    swr $a0, 0x7C($a3)
    lhu $v0, -0x2($t0)
    nop
    addu $v0, $t2, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($a3)
    swr $v1, 0x80($a3)
    swl $a0, 0x87($a3)
    swr $a0, 0x84($a3)
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $t2, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x8B($a3)
    swr $v1, 0x88($a3)
    swl $a0, 0x8F($a3)
    swr $a0, 0x8C($a3)
    lh $v1, 0x70($a3)
    lh $v0, 0x78($a3)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x80($a3)
    lh $a0, 0x88($a3)
    addu $v1, $v1, $v0
    addu $a1, $v1, $a0
    bgez $a1, .L801B2154
     addu $a0, $a1, $zero
    addiu $a0, $a1, 0x3
.L801B2154:
    lh $v0, 0x74($a3)
    lh $v1, 0x7C($a3)
    sra $a1, $a0, 2
    addu $v0, $v0, $v1
    lh $v1, 0x84($a3)
    lh $a0, 0x8C($a3)
    addu $v0, $v0, $v1
    addu $v1, $v0, $a0
    bgez $v1, .L801B2180
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B2180:
    sra $v1, $v0, 2
    addiu $a1, $a1, 0x888
    addiu $v1, $v1, 0xE70
    bgez $a1, .L801B2198
     addu $v0, $a1, $zero
    addiu $v0, $a1, 0x1FF
.L801B2198:
    sra $a1, $v0, 9
    bgez $v1, .L801B21A8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x1FF
.L801B21A8:
    sra $v1, $v0, 9
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t6
    sll $v1, $a1, 2
    addu $a1, $v1, $v0
    lw $a0, 0x0($a1)
    nop
    beq $a0, $t5, .L801B21FC
     addiu $t3, $t3, 0x1
    lui $v1, %hi(satan_square_face_count)
    lw $v1, %lo(satan_square_face_count)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(satan_square_faces)
    addiu $at, $at, %lo(satan_square_faces)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L801B21FC:
    addiu $t0, $t0, 0x14
    lui $a0, %hi(satan_square_face_count)
    lw $a0, %lo(satan_square_face_count)($a0)
    lui $v0, %hi(satan_square_faces)
    addiu $v0, $v0, %lo(satan_square_faces)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v0, $v1, $v0
    sw $v0, 0x0($a1)
    lui $at, %hi(D_801E4D44)
    addiu $at, $at, %lo(D_801E4D44)
    addu $at, $at, $v1
    sw $t1, 0x0($at)
    addiu $a0, $a0, 0x1
    slt $v0, $t3, $t4
    lui $at, %hi(D_801E4D48)
    addiu $at, $at, %lo(D_801E4D48)
    addu $at, $at, $v1
    sw $t5, 0x0($at)
    lui $at, %hi(satan_square_face_count)
    sw $a0, %lo(satan_square_face_count)($at)
    bne $v0, $zero, .L801B2078
     addiu $t1, $t1, 0x14
.L801B225C:
    addu $v0, $t1, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_satan 801B226C BuildSatanSlamGrid
# WHAT IT DOES: Makes the lists of faces for all squares of the ground.
# HOW: Empties the squares, ends every list record and puts in the triangles and the quads of the mesh.
# Entry: the work record with the mesh. Exit: nothing.
.section .text.BuildSatanSlamGrid, "ax", @progbits
.globl BuildSatanSlamGrid
BuildSatanSlamGrid:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a0, %hi(satan_squares)
    addiu $a0, $a0, %lo(satan_squares)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(satan_square_face_count)
    sw $zero, %lo(satan_square_face_count)($at)
.L801B2298:
    ori $v1, $zero, 0x8
    addiu $v0, $a0, 0x20
.L801B22A0:
    sw $a2, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B22A0
     addiu $v0, $v0, -0x4
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xE
    bne $v0, $zero, .L801B2298
     addiu $a0, $a0, 0x24
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x30CC
.L801B22C8:
    lui $at, %hi(satan_square_faces)
    addiu $at, $at, %lo(satan_square_faces)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $v0, -0xC
    bgez $v0, .L801B22C8
     nop
    lw $v0, 0x0($s1)
    addu $a0, $s1, $zero
    addiu $s0, $v0, 0x4
    lw $a2, 0x0($v0)
    addu $a1, $s0, $zero
    jal SortSatanSlamTriangles
     addu $a2, $s0, $a2
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal SortSatanSlamQuads
     addu $a2, $v0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_satan 801B2328 IsInSatanSlamTriangle
# WHAT IT DOES: Tells whether a point lies in a triangle, seen from above.
# HOW: For each side it works out on which side of it the point lies. A point on a side counts as inside. Only one of the two ways
#      round a triangle can be gives a yes.
# Entry: the point, the three corners. Exit: 1 when it is inside.
.section .text.IsInSatanSlamTriangle, "ax", @progbits
.globl IsInSatanSlamTriangle
IsInSatanSlamTriangle:
    lh $t2, 0x0($a0)
    lh $t3, 0x0($a1)
    lh $t1, 0x4($a1)
    lh $a1, 0x4($a2)
    subu $v1, $t2, $t3
    subu $v0, $t1, $a1
    mult $v1, $v0
    lh $t0, 0x4($a0)
    lh $a0, 0x0($a2)
    mflo $t5
    subu $v1, $t0, $t1
    subu $v0, $a0, $t3
    mult $v1, $v0
    lh $a2, 0x4($a3)
    mflo $t4
    subu $v1, $t2, $a0
    subu $v0, $a1, $a2
    mult $v1, $v0
    lh $v0, 0x0($a3)
    mflo $a3
    subu $a1, $t0, $a1
    subu $a0, $v0, $a0
    mult $a1, $a0
    mflo $a0
    subu $t1, $a2, $t1
    subu $t2, $t2, $v0
    mult $t2, $t1
    mflo $v1
    subu $t0, $t0, $a2
    subu $t3, $t3, $v0
    mult $t0, $t3
    addu $t5, $t5, $t4
    addu $a3, $a3, $a0
    mflo $v0
    bne $t5, $zero, .L801B23BC
     addu $v1, $v1, $v0
    addiu $t5, $zero, -0x1
.L801B23BC:
    bne $a3, $zero, .L801B23C8
     nop
    addiu $a3, $zero, -0x1
.L801B23C8:
    bne $v1, $zero, .L801B23D4
     and $v0, $t5, $a3
    addiu $v1, $zero, -0x1
.L801B23D4:
    and $t5, $v0, $v1
    jr $ra
     srl $v0, $t5, 31

# @routine m_satan 801B23E0 FindSatanSlamGroundUnder
# WHAT IT DOES: Finds the highest face of the ground over or under a place.
# HOW: Goes through the lists of the place's square and those beside it. A quad is tested as two triangles, and the mean height of the
#      corners tells which face is highest. Only a face that looks upwards counts. The number of faces looked at and taken goes into
#      two counters of the battle.
# Entry: the work record with the mesh and, as its options, whether the ground is turned round; the place. Exit: in the work record how
#        many faces were taken, and of the last one a corner and the normal.
.section .text.FindSatanSlamGroundUnder, "ax", @progbits
.globl FindSatanSlamGroundUnder
FindSatanSlamGroundUnder:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    addu $a2, $a1, $zero
    ori $t1, $zero, 0x1
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $t1, 0x10($sp)
    lh $a1, 0x0($a2)
    lui $v1, %hi(D_801E0838)
    lw $v1, %lo(D_801E0838)($v1)
    lh $a0, 0x4($a2)
    lui $v0, %hi(D_801E0840)
    lw $v0, %lo(D_801E0840)($v0)
    subu $a1, $a1, $v1
    subu $a0, $a0, $v0
    lw $v0, 0x0($s0)
    lw $v1, 0x10($s0)
    nop
    beq $v1, $zero, .L801B2458
     addiu $s5, $v0, 0x4
    subu $a1, $zero, $a1
    subu $a0, $zero, $a0
.L801B2458:
    sh $a1, 0x98($s0)
    lhu $v0, 0x2($a2)
    addiu $a1, $a1, 0x888
    sh $a0, 0x9C($s0)
    addiu $a0, $a0, 0xE70
    addu $v1, $a1, $zero
    bgez $a1, .L801B247C
     sh $v0, 0x9A($s0)
    addiu $v1, $a1, 0x1FF
.L801B247C:
    sra $a1, $v1, 9
    bgez $a0, .L801B248C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x1FF
.L801B248C:
    sra $a0, $v0, 9
    addiu $t1, $a1, -0x1
    addiu $a1, $a1, 0x2
    addiu $a2, $a0, -0x1
    addiu $a0, $a0, 0x2
    sw $t1, 0x18($sp)
    sw $a1, 0x20($sp)
    bltz $t1, .L801B24CC
     sw $a0, 0x28($sp)
    lw $v1, 0x18($sp)
    nop
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L801B24D0
     nop
    j .L801B24D0
     ori $v1, $zero, 0x8
.L801B24CC:
    addu $v1, $zero, $zero
.L801B24D0:
    lw $t1, 0x20($sp)
    nop
    bltz $t1, .L801B24FC
     sw $v1, 0x18($sp)
    lw $a1, 0x20($sp)
    nop
    slti $v0, $a1, 0x9
    bne $v0, $zero, .L801B2500
     nop
    j .L801B2500
     ori $a1, $zero, 0x8
.L801B24FC:
    addu $a1, $zero, $zero
.L801B2500:
    bltz $a2, .L801B2520
     sw $a1, 0x20($sp)
    addu $v1, $a2, $zero
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L801B2524
     nop
    j .L801B2524
     ori $v1, $zero, 0xD
.L801B2520:
    addu $v1, $zero, $zero
.L801B2524:
    lw $t1, 0x28($sp)
    nop
    bltz $t1, .L801B2550
     addu $a2, $v1, $zero
    lw $a0, 0x28($sp)
    nop
    slti $v0, $a0, 0xE
    bne $v0, $zero, .L801B2558
     addu $s7, $a2, $zero
    j .L801B2558
     ori $a0, $zero, 0xD
.L801B2550:
    addu $a0, $zero, $zero
    addu $s7, $a2, $zero
.L801B2558:
    sw $a0, 0x28($sp)
    slt $v0, $s7, $a0
    sw $zero, 0xDC($s0)
    beq $v0, $zero, .L801B2864
     sw $zero, 0xD8($s0)
    addiu $t1, $s0, 0x78
    sw $t1, 0x30($sp)
    addiu $fp, $s0, 0x80
    lui $v1, %hi(satan_squares)
    addiu $v1, $v1, %lo(satan_squares)
    sll $v0, $s7, 3
    addu $v0, $v0, $s7
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
.L801B2594:
    lw $s3, 0x18($sp)
    lw $t1, 0x20($sp)
    nop
    slt $v0, $s3, $t1
    beq $v0, $zero, .L801B2840
     nop
    addiu $s6, $s0, 0x98
.L801B25B0:
    lw $t1, 0x38($sp)
    sll $v0, $s3, 2
    addu $v1, $v0, $t1
    lw $v0, 0x0($v1)
    ori $t1, $zero, 0x1
    beq $v0, $t1, .L801B282C
     addiu $s4, $s0, 0xA8
    lw $v0, 0xDC($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0xDC($s0)
    lw $s2, 0x0($v1)
.L801B25E0:
    nop
    lw $v1, 0x4($s2)
    nop
    lhu $v0, 0x0($v1)
    addu $a0, $s6, $zero
    addu $v0, $s5, $v0
    lwl $a1, 0x3($v0)
    lwr $a1, 0x0($v0)
    lwl $a2, 0x7($v0)
    lwr $a2, 0x4($v0)
    swl $a1, 0x73($s0)
    swr $a1, 0x70($s0)
    swl $a2, 0x77($s0)
    swr $a2, 0x74($s0)
    lhu $v0, 0x2($v1)
    addiu $a1, $s0, 0x70
    addu $v0, $s5, $v0
    lwl $a2, 0x3($v0)
    lwr $a2, 0x0($v0)
    lwl $a3, 0x7($v0)
    lwr $a3, 0x4($v0)
    swl $a2, 0x7B($s0)
    swr $a2, 0x78($s0)
    swl $a3, 0x7F($s0)
    swr $a3, 0x7C($s0)
    lhu $v0, 0x4($v1)
    lw $a2, 0x30($sp)
    addu $v0, $s5, $v0
    lwl $a3, 0x3($v0)
    lwr $a3, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $a3, 0x83($s0)
    swr $a3, 0x80($s0)
    swl $t0, 0x87($s0)
    swr $t0, 0x84($s0)
    lhu $v0, 0x6($v1)
    nop
    addu $v0, $s5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, 0x8B($s0)
    swr $v1, 0x88($s0)
    swl $t0, 0x8F($s0)
    swr $t0, 0x8C($s0)
    jal IsInSatanSlamTriangle
     addu $a3, $fp, $zero
    addu $a1, $v0, $zero
    lh $a0, 0x72($s0)
    lh $v1, 0x7A($s0)
    lh $v0, 0x82($s0)
    addu $a0, $a0, $v1
    lw $v1, 0x8($s2)
    nop
    beq $v1, $zero, .L801B2704
     addu $s1, $a0, $v0
    bne $a1, $zero, .L801B26E4
     addu $a0, $s6, $zero
    lw $a1, 0x30($sp)
    addiu $a2, $s0, 0x88
    jal IsInSatanSlamTriangle
     addu $a3, $fp, $zero
    addu $a1, $v0, $zero
.L801B26E4:
    lh $v0, 0x8A($s0)
    nop
    addu $s1, $s1, $v0
    bgez $s1, .L801B26FC
     addu $v0, $s1, $zero
    addiu $v0, $s1, 0x3
.L801B26FC:
    j .L801B271C
     sra $s1, $v0, 2
.L801B2704:
    lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $s1, $v0
    sra $v1, $s1, 31
    mfhi $v0
    subu $s1, $v0, $v1
.L801B271C:
    ori $t1, $zero, 0x1
    bne $a1, $t1, .L801B280C
     nop
    lw $t1, 0x10($sp)
    nop
    slt $v0, $s1, $t1
    beq $v0, $zero, .L801B2808
     addiu $a0, $s0, 0xB8
    addiu $a1, $s0, 0xC8
    addu $a2, $s4, $zero
    lh $v0, 0x78($s0)
    lh $a3, 0x80($s0)
    lh $v1, 0x7A($s0)
    lh $t0, 0x82($s0)
    subu $v0, $v0, $a3
    sw $v0, 0xB8($s0)
    lh $v0, 0x7C($s0)
    lh $a3, 0x84($s0)
    subu $v1, $v1, $t0
    sw $v1, 0xBC($s0)
    lh $v1, 0x70($s0)
    lh $t0, 0x78($s0)
    subu $v0, $v0, $a3
    sw $v0, 0xC0($s0)
    lh $v0, 0x72($s0)
    lh $a3, 0x7A($s0)
    subu $v1, $v1, $t0
    sw $v1, 0xC8($s0)
    lh $v1, 0x74($s0)
    lh $t0, 0x7C($s0)
    subu $v0, $v0, $a3
    subu $v1, $v1, $t0
    sw $v0, 0xCC($s0)
    jal OuterProduct12
     sw $v1, 0xD0($s0)
    lw $v0, 0xAC($s0)
    nop
    bgtz $v0, .L801B280C
     ori $t1, $zero, 0x1
    addu $a0, $s4, $zero
    jal func_80039EC4
     addu $a1, $s4, $zero
    sw $s1, 0x10($sp)
    lwl $v0, 0x73($s0)
    lwr $v0, 0x70($s0)
    lwl $v1, 0x77($s0)
    lwr $v1, 0x74($s0)
    swl $v0, 0xA3($s0)
    swr $v0, 0xA0($s0)
    swl $v1, 0xA7($s0)
    swr $v1, 0xA4($s0)
    lui $v1, %hi(model_faces_drawn)
    lhu $v1, %lo(model_faces_drawn)($v1)
    lw $v0, 0xD8($s0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x1
    sw $v0, 0xD8($s0)
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
.L801B2808:
    ori $t1, $zero, 0x1
.L801B280C:
    lui $v0, %hi(model_faces_read)
    lhu $v0, %lo(model_faces_read)($v0)
    lw $v1, 0x0($s2)
    addiu $v0, $v0, 0x1
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    bne $v1, $t1, .L801B25E0
     addu $s2, $v1, $zero
.L801B282C:
    lw $t1, 0x20($sp)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $t1
    bne $v0, $zero, .L801B25B0
     nop
.L801B2840:
    lw $t1, 0x38($sp)
    nop
    addiu $t1, $t1, 0x24
    sw $t1, 0x38($sp)
    lw $t1, 0x28($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $s7, $t1
    bne $v0, $zero, .L801B2594
     nop
.L801B2864:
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
