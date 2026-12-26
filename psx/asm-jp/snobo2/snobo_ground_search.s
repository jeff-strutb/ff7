# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A4870 FollowRiderPlace
# WHAT IT DOES: Finds the triangle of the slope a place lies on. When the place is off the course, the mover is put
#               back to where he was and bounced off the edge.
# HOW: Compares the place, seen from the present piece, with the edges in the piece's first and last row. That
#      gives one of three columns and one of three or four rows; a table by the piece's kind says which routine
#      looks for the triangle there. The routine tells the edge that was met, 0 for none. Up to three edges are
#      dealt with one after the other.
# Entry: the new place, the place before. Exit: the course's place in the globals; the new place may be changed.
.section .text.FollowRiderPlace, "ax", @progbits
.globl FollowRiderPlace
FollowRiderPlace:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $v0, %hi(saucer_course_part_number)
    lhu $v0, %lo(saucer_course_part_number)($v0)
    lui $a1, %hi(saucer_piece_in_part)
    lhu $a1, %lo(saucer_piece_in_part)($a1)
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_1F800038)
    sw $ra, 0x1C($sp)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    sh $v0, %lo(D_1F800000)($s0)
    lui $at, %hi(D_1F800002)
    sh $a1, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800010)
    sw $v1, %lo(D_1F800010)($at)
    lw $v0, 0x0($s1)
    nop
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lw $v0, 0x8($s1)
    lui $a0, 0x1F80
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lw $v0, 0x0($s2)
    sll $a1, $a1, 16
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800050)
    sw $v0, %lo(D_1F800050)($at)
    lw $v0, 0x8($s2)
    nop
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800058)
    sw $v0, %lo(D_1F800058)($at)
    jal TurnPlaceIntoPiece
     sra $a1, $a1, 16
    addu $a2, $zero, $zero
    lui $v0, %hi(D_1F80003C)
    lw $v0, %lo(D_1F80003C)($v0)
    lui $a1, %hi(D_1F800034)
    lh $a1, %lo(D_1F800034)($a1)
    addiu $a3, $v0, 0x8
    addu $v1, $a3, $zero
.L800A4938:
    lh $v0, 0x6($v1)
    nop
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800A495C
     addu $a0, $zero, $zero
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L800A4938
     addiu $v1, $v1, 0x8
.L800A495C:
    lhu $v0, %lo(D_1F800038)($s0)
    addu $v1, $a3, $zero
    sll $v0, $v0, 16
    sra $a1, $v0, 16
.L800A496C:
    lh $v0, 0x1E($v1)
    nop
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800A4990
     nop
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800A496C
     addiu $v1, $v1, 0x8
.L800A4990:
    lw $v0, %lo(D_1F80003C)($s0)
    nop
    lh $v1, 0x0($v0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a2
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(ground_search_kinds)
    addu $at, $at, $v0
    lbu $a1, %lo(ground_search_kinds)($at)
    nop
    sll $v0, $a1, 2
    lui $at, %hi(ground_searches)
    addu $at, $at, $v0
    lw $v0, %lo(ground_searches)($at)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    sh $v0, %lo(D_1F800006)($s0)
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A4A44
     nop
    lhu $v0, %lo(D_1F800008)($s0)
    nop
    addiu $v0, $v0, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800A4A44
     sh $v1, %lo(D_1F800008)($s0)
    lw $v0, 0x0($s2)
    lw $v1, 0x4($s2)
    lw $a0, 0x8($s2)
    lw $a1, 0xC($s2)
    sw $v0, 0x0($s1)
    sw $v1, 0x4($s1)
    sw $a0, 0x8($s1)
    sw $a1, 0xC($s1)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal HitSlopeEdge
     addu $a2, $s2, $zero
    j .L800A4A5C
     nop
.L800A4A44:
    lhu $v0, %lo(D_1F800034)($s0)
    lhu $v1, %lo(D_1F800038)($s0)
    lui $at, %hi(saucer_rider_in_piece)
    sh $v0, %lo(saucer_rider_in_piece)($at)
    lui $at, %hi(D_80106B18)
    sh $v1, %lo(D_80106B18)($at)
.L800A4A5C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A4A78 TurnPlaceIntoPiece
# WHAT IT DOES: Turns the place looked for into a place within a piece of the course.
# HOW: Takes the piece's own place away and turns the rest back by the piece's angle.
# Entry: the search's values, the piece. Exit: place and coursePiece.
.section .text.TurnPlaceIntoPiece, "ax", @progbits
.globl TurnPlaceIntoPiece
TurnPlaceIntoPiece:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x10($a0)
    sll $a1, $a1, 16
    lw $v0, 0x8($v0)
    sra $a1, $a1, 16
    addu $v0, $v0, $a1
    lbu $v1, 0x0($v0)
    lw $a2, 0x10($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_course_pieces)
    addiu $v1, $v1, %lo(saucer_course_pieces)
    addu $v0, $v0, $v1
    sw $v0, 0x3C($a0)
    lw $v0, 0x18($a2)
    sll $a2, $a1, 1
    addu $v0, $a2, $v0
    lh $v0, 0x0($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x1C($a0)
    lw $v0, 0x10($a0)
    addu $a2, $a2, $a1
    sh $zero, 0x16($a0)
    sh $zero, 0x1A($a0)
    sh $zero, 0x1E($a0)
    sh $zero, 0x22($a0)
    sh $v1, 0x18($a0)
    subu $v1, $zero, $v1
    sh $a3, 0x14($a0)
    sh $v1, 0x20($a0)
    sh $a3, 0x24($a0)
    lw $v0, 0x1C($v0)
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    lhu $v0, 0x40($a0)
    lhu $v1, 0x0($a2)
    addiu $a1, $a0, 0x34
    subu $v0, $v0, $v1
    sh $v0, 0x34($a0)
    lhu $v0, 0x48($a0)
    lhu $v1, 0x8($a2)
    addu $a2, $a1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x38($a0)
    jal ApplyMatrixSV
     addiu $a0, $a0, 0x14
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A4B78 FindSlopeFace
# WHAT IT DOES: Finds the triangle of a piece that a place lies on.
# HOW: Goes through the 72 triangles from the last to the first. One with a corner further away than the piece's
#      reach is passed over. For the others the geometry processor tells for each side whether the place lies
#      inside of it.
# Entry: the place, the piece, the search's values. Exit: the triangle's number or -1; corner holds its corners.
.section .text.FindSlopeFace, "ax", @progbits
.globl FindSlopeFace
FindSlopeFace:
    addiu $sp, $sp, -0x8
    sw $s0, 0x0($sp)
    addu $s0, $a0, $zero
    ori $t3, $zero, 0x47
    addiu $t9, $a2, 0xC
    addiu $t1, $a1, 0x11C
    lh $t0, 0x3E($a1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    sll $v0, $v0, 16
    or $t8, $v0, $v1
.L800A4BA4:
    lbu $v0, 0x254($t1)
    lh $a3, 0x0($s0)
    sll $v0, $v0, 3
    addu $v1, $a1, $v0
    lh $v0, 0x8($v1)
    nop
    subu $v0, $v0, $a3
    bgez $v0, .L800A4BCC
     nop
    subu $v0, $zero, $v0
.L800A4BCC:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lh $v0, 0xC($v1)
    lh $a0, 0x4($s0)
    nop
    subu $v0, $v0, $a0
    bgez $v0, .L800A4BF4
     nop
    subu $v0, $zero, $v0
.L800A4BF4:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lbu $v0, 0x255($t1)
    nop
    sll $v0, $v0, 3
    addu $v1, $a1, $v0
    lh $v0, 0x8($v1)
    nop
    subu $v0, $v0, $a3
    bgez $v0, .L800A4C28
     nop
    subu $v0, $zero, $v0
.L800A4C28:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lh $v0, 0xC($v1)
    nop
    subu $v0, $v0, $a0
    bgez $v0, .L800A4C4C
     nop
    subu $v0, $zero, $v0
.L800A4C4C:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lbu $v0, 0x256($t1)
    nop
    sll $v0, $v0, 3
    addu $v1, $a1, $v0
    lh $v0, 0x8($v1)
    nop
    subu $v0, $v0, $a3
    bgez $v0, .L800A4C80
     nop
    subu $v0, $zero, $v0
.L800A4C80:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lh $v0, 0xC($v1)
    nop
    subu $v0, $v0, $a0
    bgez $v0, .L800A4CA4
     nop
    subu $v0, $zero, $v0
.L800A4CA4:
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800A4DD4
     nop
    lw $v0, 0x254($t1)
    nop
    sw $v0, 0x60($a2)
    lbu $v0, 0x60($a2)
    lbu $v1, 0x62($a2)
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x8
    addu $a3, $a1, $v0
    sll $v1, $v1, 3
    addiu $v1, $v1, 0x8
    lh $v0, 0x0($a3)
    lhu $a0, 0x4($a3)
    addu $a3, $a1, $v1
    sll $v0, $v0, 16
    or $a0, $v0, $a0
    lh $v0, 0x0($a3)
    lhu $v1, 0x4($a3)
    sll $v0, $v0, 16
    or $t2, $v0, $v1
    addu $t4, $t8, $zero
    addu $t5, $t2, $zero
    addu $t6, $a0, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $t9, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0xC($a2)
    nop
    bltz $v0, .L800A4DD4
     nop
    lbu $v0, 0x61($a2)
    nop
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x8
    addu $a3, $a1, $v0
    lh $v0, 0x0($a3)
    lhu $v1, 0x4($a3)
    sll $v0, $v0, 16
    or $v1, $v0, $v1
    addu $t4, $t8, $zero
    addu $t5, $a0, $zero
    addu $t6, $v1, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $t9, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0xC($a2)
    nop
    bltz $v0, .L800A4DD4
     nop
    addu $t4, $t8, $zero
    addu $t5, $v1, $zero
    addu $t6, $t2, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $t9, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0xC($a2)
    nop
    bgez $v0, .L800A4DE8
     addu $v0, $t3, $zero
.L800A4DD4:
    addiu $t3, $t3, -0x1
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800A4BA4
     addiu $t1, $t1, -0x4
    addu $v0, $t3, $zero
.L800A4DE8:
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo2 800A4DF8 StayOnPiece
# WHAT IT DOES: Looks for the triangle in the present piece only.
# HOW: The place within the piece is known already, so all that is done is the search through the piece's 72
#      triangles. Piece and part stay as they are.
# Entry: the search's values. Exit: 0 with the triangle and its kind of ground in the globals, 1 when there is none.
.section .text.StayOnPiece, "ax", @progbits
.globl StayOnPiece
StayOnPiece:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x34
    sw $ra, 0x14($sp)
    lw $a1, 0x3C($s0)
    jal FindSlopeFace
     addu $a2, $s0, $zero
    addu $v1, $v0, $zero
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    bltz $v0, .L800A4E48
     addu $v0, $zero, $zero
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s0)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
    j .L800A4E4C
     nop
.L800A4E48:
    ori $v0, $zero, 0x1
.L800A4E4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A4FF8 EnterPieceBefore
# WHAT IT DOES: Looks for the triangle in the piece before this one, which may be the last piece of the part before.
# HOW: Goes one piece back in the part's list. Before its first piece it takes the last one of the part before,
#      unless that part's number is 255, which means none. The place is worked out anew for the piece, and the
#      globals change only when a triangle was found.
# Entry: the search's values. Exit: 0 with the new place on the course in the globals, 1 when there is none.
.section .text.EnterPieceBefore, "ax", @progbits
.globl EnterPieceBefore
EnterPieceBefore:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $a3, $v0, 16
    bgez $a3, .L800A5198
     sll $a2, $a3, 1
    lw $a0, 0x10($s1)
    nop
    lbu $v1, 0x3($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A529C
     addiu $s0, $s1, 0x34
    lui $v1, %hi(saucer_course_parts)
    addiu $v1, $v1, %lo(saucer_course_parts)
    lbu $v0, 0x3($a0)
    nop
    sh $v0, 0x0($s1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($s1)
    lhu $a1, 0x0($v0)
    lw $v0, 0x10($s1)
    lw $a0, 0x10($s1)
    addiu $a1, $a1, -0x1
    sh $a1, 0x2($s1)
    sll $a1, $a1, 16
    lw $v0, 0x8($v0)
    sra $a1, $a1, 16
    addu $v0, $v0, $a1
    lbu $v1, 0x0($v0)
    sll $a2, $a1, 1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_course_pieces)
    addiu $v1, $v1, %lo(saucer_course_pieces)
    addu $v0, $v0, $v1
    sw $v0, 0x3C($s1)
    lw $v0, 0x18($a0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $a2, $v0
    lh $v0, 0x0($v0)
    addiu $a0, $s1, 0x14
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x1C($s1)
    lw $v0, 0x10($s1)
    addu $a2, $a2, $a1
    sh $zero, 0x16($s1)
    sh $zero, 0x1A($s1)
    sh $zero, 0x1E($s1)
    sh $zero, 0x22($s1)
    sh $v1, 0x18($s1)
    subu $v1, $zero, $v1
    sh $a3, 0x14($s1)
    sh $v1, 0x20($s1)
    sh $a3, 0x24($s1)
    lw $v0, 0x1C($v0)
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    lhu $v0, 0x40($s1)
    lhu $v1, 0x0($a2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x34($s1)
    lhu $v0, 0x48($s1)
    lhu $v1, 0x8($a2)
    addu $a2, $s0, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x38($s1)
    addu $a0, $s0, $zero
    lw $a1, 0x3C($s1)
    jal FindSlopeFace
     addu $a2, $s1, $zero
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    bltz $v0, .L800A52CC
     ori $v0, $zero, 0x1
    lhu $v0, 0x0($s1)
    lw $v1, 0x10($s1)
    lui $at, %hi(saucer_course_part_number)
    sh $v0, %lo(saucer_course_part_number)($at)
    lui $at, %hi(saucer_course_part)
    sw $v1, %lo(saucer_course_part)($at)
    j .L800A52A4
     nop
.L800A5198:
    lw $v0, 0x10($s1)
    nop
    lw $v0, 0x8($v0)
    addiu $s0, $s1, 0x34
    addu $v0, $v0, $a3
    lbu $v1, 0x0($v0)
    lw $a0, 0x10($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_course_pieces)
    addiu $v1, $v1, %lo(saucer_course_pieces)
    addu $v0, $v0, $v1
    sw $v0, 0x3C($s1)
    lw $v0, 0x18($a0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $a2, $v0
    lh $v0, 0x0($v0)
    addiu $a0, $s1, 0x14
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x1C($s1)
    lw $v0, 0x10($s1)
    addu $a2, $a2, $a3
    sh $zero, 0x16($s1)
    sh $zero, 0x1A($s1)
    sh $zero, 0x1E($s1)
    sh $zero, 0x22($s1)
    sh $v1, 0x18($s1)
    subu $v1, $zero, $v1
    sh $a1, 0x14($s1)
    sh $v1, 0x20($s1)
    sh $a1, 0x24($s1)
    lw $v0, 0x1C($v0)
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    lhu $v0, 0x40($s1)
    lhu $v1, 0x0($a2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x34($s1)
    lhu $v0, 0x48($s1)
    lhu $v1, 0x8($a2)
    addu $a2, $s0, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x38($s1)
    addu $a0, $s0, $zero
    lw $a1, 0x3C($s1)
    jal FindSlopeFace
     addu $a2, $s1, $zero
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    bgez $v0, .L800A52A4
     nop
.L800A529C:
    j .L800A52CC
     ori $v0, $zero, 0x1
.L800A52A4:
    lhu $v0, 0x2($s1)
    lhu $v1, 0x4($s1)
    lui $at, %hi(saucer_piece_in_part)
    sh $v0, %lo(saucer_piece_in_part)($at)
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s1)
    addu $v0, $zero, $zero
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
.L800A52CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A52E4 StayOrEnterNext
# WHAT IT DOES: Looks for the triangle in the present piece, and then in the next one.
# HOW: The next piece is asked only when no triangle of this one has the place in it, and its answer is handed on.
#      Otherwise piece and part stay as they are.
# Entry: the search's values. Exit: 0 when it was found, 1 when not.
.section .text.StayOrEnterNext, "ax", @progbits
.globl StayOrEnterNext
StayOrEnterNext:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x34
    sw $ra, 0x14($sp)
    lw $a1, 0x3C($s0)
    jal FindSlopeFace
     addu $a2, $s0, $zero
    addu $v1, $v0, $zero
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    bltz $v0, .L800A5334
     addu $v0, $zero, $zero
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s0)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
    j .L800A533C
     nop
.L800A5334:
    jal EnterNextPiece
     addu $a0, $s0, $zero
.L800A533C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A53A0 EnterCoursePart
# WHAT IT DOES: Looks for the triangle in the first piece of a new part.
# HOW: Puts the part's record and piece 0 into the search's values and works out the place within that piece. The
#      globals take the new part over only when a triangle was found.
# Entry: the search's values with the part. Exit: 0 with the new place on the course in the globals, 1 when there is
#        no triangle.
.section .text.EnterCoursePart, "ax", @progbits
.globl EnterCoursePart
EnterCoursePart:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lh $v0, 0x0($s1)
    lui $v1, %hi(saucer_course_parts)
    addiu $v1, $v1, %lo(saucer_course_parts)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($s1)
    lw $v0, 0x10($s1)
    sh $zero, 0x2($s1)
    lw $v0, 0x8($v0)
    nop
    lbu $v1, 0x0($v0)
    lw $a0, 0x10($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_course_pieces)
    addiu $v1, $v1, %lo(saucer_course_pieces)
    addu $v0, $v0, $v1
    sw $v0, 0x3C($s1)
    lw $v0, 0x18($a0)
    addiu $s0, $s1, 0x34
    lh $v0, 0x0($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x1C($s1)
    lw $v0, 0x10($s1)
    addiu $a0, $s1, 0x14
    sh $zero, 0x16($s1)
    sh $zero, 0x1A($s1)
    sh $zero, 0x1E($s1)
    sh $zero, 0x22($s1)
    sh $v1, 0x18($s1)
    subu $v1, $zero, $v1
    sh $a1, 0x14($s1)
    sh $v1, 0x20($s1)
    sh $a1, 0x24($s1)
    lw $a2, 0x1C($v0)
    lhu $v0, 0x40($s1)
    lhu $v1, 0x0($a2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x34($s1)
    lhu $v0, 0x48($s1)
    lhu $v1, 0x8($a2)
    addu $a2, $s0, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x38($s1)
    addu $a0, $s0, $zero
    lw $a1, 0x3C($s1)
    jal FindSlopeFace
     addu $a2, $s1, $zero
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    bltz $v0, .L800A5504
     nop
    lhu $v0, 0x0($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x4($s1)
    lw $a1, 0x10($s1)
    lui $at, %hi(saucer_course_part_number)
    sh $v0, %lo(saucer_course_part_number)($at)
    lui $at, %hi(saucer_piece_in_part)
    sh $v1, %lo(saucer_piece_in_part)($at)
    lui $at, %hi(saucer_face_number)
    sh $a0, %lo(saucer_face_number)($at)
    lui $at, %hi(saucer_course_part)
    sw $a1, %lo(saucer_course_part)($at)
    lbu $v1, 0x63($s1)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
    j .L800A5508
     addu $v0, $zero, $zero
.L800A5504:
    ori $v0, $zero, 0x1
.L800A5508:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A58F0 HeightOnFace
# WHAT IT DOES: Tells how high a triangle is at a place.
# HOW: The formula of the plane through the three corners. For an upright triangle it is the first corner's height.
# Entry: the place, the three corners. Exit: the height.
.section .text.HeightOnFace, "ax", @progbits
.globl HeightOnFace
HeightOnFace:
    lh $t6, 0x2($a1)
    lh $t5, 0x2($a2)
    lh $t4, 0x4($a1)
    lh $t3, 0x4($a3)
    subu $t5, $t6, $t5
    subu $t3, $t4, $t3
    mult $t5, $t3
    lh $t2, 0x2($a3)
    lh $t1, 0x4($a2)
    mflo $t0
    subu $t2, $t6, $t2
    subu $t1, $t4, $t1
    mult $t2, $t1
    lh $a1, 0x0($a1)
    lh $v0, 0x0($a0)
    mflo $v1
    subu $v0, $a1, $v0
    subu $t0, $t0, $v1
    mult $t0, $v0
    lh $a3, 0x0($a3)
    mflo $t7
    subu $a3, $a1, $a3
    nop
    mult $t1, $a3
    lh $v0, 0x0($a2)
    mflo $t0
    subu $a1, $a1, $v0
    nop
    mult $t3, $a1
    mflo $a2
    nop
    nop
    mult $a1, $t2
    mflo $v1
    nop
    nop
    mult $a3, $t5
    lh $a0, 0x4($a0)
    mflo $v0
    subu $t4, $t4, $a0
    subu $v1, $v1, $v0
    mult $v1, $t4
    subu $t0, $t0, $a2
    mflo $v0
    beq $t0, $zero, .L800A59D8
     nop
    addu $v0, $t7, $v0
    div $zero, $v0, $t0
    bne $t0, $zero, .L800A59BC
     nop
    break 7
.L800A59BC:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L800A59D4
     lui $at, 0x8000
    bne $v0, $at, .L800A59D4
     nop
    break 6
.L800A59D4:
    mflo $t0
.L800A59D8:
    jr $ra
     addu $v0, $t0, $t6

# @routine snobo2 800A59E0 GetPathAngle
# WHAT IT DOES: Tells the way the course goes at the rider's place.
# HOW: In a bend the angle goes with the place as seen from the bend's centre. A straight piece has one angle.
# Entry: the place within the piece, the piece. Exit: the angle; its part inside the piece is in angle_in_piece.
.section .text.GetPathAngle, "ax", @progbits
.globl GetPathAngle
GetPathAngle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lh $v1, 0x4($a1)
    nop
    blez $v1, .L800A5A1C
     nop
    lh $a1, 0x0($a0)
    lh $a0, 0x4($a0)
    jal ratan2
     addu $a1, $v1, $a1
    subu $v0, $zero, $v0
    lui $at, %hi(angle_in_piece)
    sh $v0, %lo(angle_in_piece)($at)
    j .L800A5A54
     nop
.L800A5A1C:
    bgez $v1, .L800A5A4C
     nop
    lh $a1, 0x38($a1)
    lh $v0, 0x0($a0)
    lh $a0, 0x4($a0)
    subu $a1, $a1, $v0
    jal ratan2
     subu $a1, $a1, $v1
    lui $at, %hi(angle_in_piece)
    sh $v0, %lo(angle_in_piece)($at)
    j .L800A5A54
     nop
.L800A5A4C:
    lui $at, %hi(angle_in_piece)
    sh $zero, %lo(angle_in_piece)($at)
.L800A5A54:
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    lui $v0, %hi(saucer_piece_in_part)
    lh $v0, %lo(saucer_piece_in_part)($v0)
    lw $v1, 0x18($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    lui $v1, %hi(angle_in_piece)
    lhu $v1, %lo(angle_in_piece)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A5A9C GetSlopeAngles
# WHAT IT DOES: Works out the turns that lay the rider on the slope.
# HOW: The turn forwards is the angle between the direction's height and its z, the turn sideways the one between its
#      height and its x. The turn about the upright axis is 0.
# Entry: the direction the ground looks in. Exit: the turns.
.section .text.GetSlopeAngles, "ax", @progbits
.globl GetSlopeAngles
GetSlopeAngles:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    lh $a0, 0x4($s0)
    lh $a1, 0x2($s0)
    jal ratan2
     subu $a0, $zero, $a0
    sh $v0, 0x0($s1)
    sh $zero, 0x2($s1)
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    jal ratan2
     nop
    sh $v0, 0x4($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A5AF8 GetFaceUpright
# WHAT IT DOES: Tells the direction a triangle of the course looks in, which is also how the slope drives the rider.
# HOW: The product of two of its sides, turned by the matrix of the rider's piece.
# Entry: the piece within the part, the triangle, where to put the direction, the fast RAM. Exit: nothing is put there
#        for a triangle below 0.
.section .text.GetFaceUpright, "ax", @progbits
.globl GetFaceUpright
GetFaceUpright:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $t0, $a1, $zero
    addu $t5, $a2, $zero
    bltz $t0, .L800A5C44
     addu $t4, $a3, $zero
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    nop
    lw $v0, 0x8($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    lui $a0, %hi(D_800B87EC)
    addiu $a0, $a0, %lo(D_800B87EC)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a1, $v1, $a0
    sll $v0, $t0, 2
    addu $a1, $a1, $v0
    addiu $a0, $a0, -0x24C
    addu $v1, $v1, $a0
    lbu $a2, 0x0($a1)
    lbu $a0, 0x1($a1)
    lbu $v0, 0x2($a1)
    sll $a2, $a2, 3
    addu $a2, $v1, $a2
    sll $a0, $a0, 3
    addu $a0, $v1, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lh $t1, 0x2($a0)
    lh $t3, 0x4($a0)
    lh $a1, 0x4($a2)
    lh $t2, 0x2($v1)
    subu $a1, $t3, $a1
    subu $t2, $t2, $t1
    mult $a1, $t2
    lh $v0, 0x2($a2)
    lh $a3, 0x4($v1)
    mflo $t0
    subu $t1, $t1, $v0
    subu $a3, $a3, $t3
    mult $t1, $a3
    lh $a0, 0x0($a0)
    lh $v0, 0x0($v1)
    mflo $t3
    subu $v0, $v0, $a0
    nop
    mult $a1, $v0
    lh $v1, 0x0($a2)
    mflo $a1
    subu $a0, $a0, $v1
    nop
    mult $a0, $a3
    mflo $a2
    nop
    nop
    mult $t1, $v0
    mflo $v1
    nop
    nop
    mult $a0, $t2
    subu $t0, $t0, $t3
    sra $t0, $t0, 3
    sh $t0, 0x10($t4)
    subu $a1, $a1, $a2
    sra $a1, $a1, 3
    sh $a1, 0x12($t4)
    addiu $a1, $t4, 0x10
    addu $a2, $t5, $zero
    lui $a0, %hi(piece_matrix)
    addiu $a0, $a0, %lo(piece_matrix)
    mflo $v0
    subu $v1, $v1, $v0
    sra $v1, $v1, 3
    jal ApplyMatrixSV
     sh $v1, 0x14($t4)
.L800A5C44:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
