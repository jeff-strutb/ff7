# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A4E60 EnterNextPiece
# WHAT IT DOES: Looks for the triangle in the next piece of the part.
# HOW: A place that still lies before the new piece counts as on its edge.
# Entry: the search's values. Exit: 0 when all is well, 1 when there is no triangle, 2 behind the last piece.
.section .text.EnterNextPiece, "ax", @progbits
.globl EnterNextPiece
EnterNextPiece:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v1, 0x2($s0)
    lw $a0, 0x10($s0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    lh $v0, 0x0($a0)
    sra $a3, $v1, 16
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800A4EA4
     sll $a2, $a3, 1
    j .L800A4FE0
     ori $v0, $zero, 0x2
.L800A4EA4:
    lw $v0, 0x8($a0)
    addiu $s1, $s0, 0x34
    addu $v0, $v0, $a3
    lbu $v1, 0x0($v0)
    lw $a0, 0x10($s0)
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
    sw $v0, 0x3C($s0)
    lw $v0, 0x18($a0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $a2, $v0
    lh $v0, 0x0($v0)
    addiu $a0, $s0, 0x14
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x1C($s0)
    lw $v0, 0x10($s0)
    addu $a2, $a2, $a3
    sh $zero, 0x16($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x1E($s0)
    sh $zero, 0x22($s0)
    sh $v1, 0x18($s0)
    subu $v1, $zero, $v1
    sh $a1, 0x14($s0)
    sh $v1, 0x20($s0)
    sh $a1, 0x24($s0)
    lw $v0, 0x1C($v0)
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    lhu $v0, 0x40($s0)
    lhu $v1, 0x0($a2)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x34($s0)
    lhu $v0, 0x48($s0)
    lhu $v1, 0x8($a2)
    addu $a2, $s1, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x38($s0)
    lh $v0, 0x38($s0)
    nop
    blez $v0, .L800A4F94
     addu $a0, $s1, $zero
    sh $zero, 0x38($s0)
.L800A4F94:
    lw $a1, 0x3C($s0)
    jal FindSlopeFace
     addu $a2, $s0, $zero
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    bltz $v0, .L800A4FDC
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lui $at, %hi(saucer_piece_in_part)
    sh $v0, %lo(saucer_piece_in_part)($at)
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s0)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
    j .L800A4FE0
     addu $v0, $zero, $zero
.L800A4FDC:
    ori $v0, $zero, 0x1
.L800A4FE0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A5350 EnterFirstWay
# WHAT IT DOES: Goes over into the first way behind a parting.
# HOW: Looks whether that part is closed; if not, it becomes the present part and its first piece is searched.
# Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not, 3 when the way is closed.
.section .text.EnterFirstWay, "ax", @progbits
.globl EnterFirstWay
EnterFirstWay:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x10($a0)
    nop
    lbu $v0, 0x4($v1)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_800C820E)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800C820E)($at)
    nop
    bne $v0, $zero, .L800A5390
     ori $v0, $zero, 0x3
    lbu $v0, 0x4($v1)
    jal EnterCoursePart
     sh $v0, 0x0($a0)
.L800A5390:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A5520 EnterSecondWay
# WHAT IT DOES: Goes over into the other way behind a parting.
# HOW: Looks whether that part is closed; if not, it becomes the present part and its first piece is searched.
# Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not, 4 when the way is closed.
.section .text.EnterSecondWay, "ax", @progbits
.globl EnterSecondWay
EnterSecondWay:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x10($a0)
    nop
    lbu $v0, 0x5($v1)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_800C820E)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800C820E)($at)
    nop
    bne $v0, $zero, .L800A5560
     ori $v0, $zero, 0x4
    lbu $v0, 0x5($v1)
    jal EnterCoursePart
     sh $v0, 0x0($a0)
.L800A5560:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A5570 StayOrEnterFirstWay
# WHAT IT DOES: Looks for the triangle in the present piece, and then in the first way behind a parting.
# HOW: Goes through the piece's triangles first. One that is found is kept as the rider's triangle, with its kind of
#      ground. Only when there is none does it go over into the next part.
# Entry: the search's values. Exit: 0 when it was found, 1 when not, 3 when the way is closed.
.section .text.StayOrEnterFirstWay, "ax", @progbits
.globl StayOrEnterFirstWay
StayOrEnterFirstWay:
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
    bgez $v0, .L800A55E8
     addu $v0, $zero, $zero
    lw $v1, 0x10($s0)
    nop
    lbu $v0, 0x4($v1)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_800C820E)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800C820E)($at)
    nop
    bne $v0, $zero, .L800A55FC
     ori $v0, $zero, 0x3
    lbu $v0, 0x4($v1)
    addu $a0, $s0, $zero
    jal EnterCoursePart
     sh $v0, 0x0($a0)
    j .L800A55FC
     nop
.L800A55E8:
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s0)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
.L800A55FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A5610 StayOrEnterSecondWay
# WHAT IT DOES: Looks for the triangle in the present piece, and then in the other way behind a parting.
# HOW: Goes through the piece's triangles first. One that is found is kept as the rider's triangle, with its kind of
#      ground. Only when there is none does it go over into the other next part.
# Entry: the search's values. Exit: 0 when it was found, 1 when not, 4 when the way is closed.
.section .text.StayOrEnterSecondWay, "ax", @progbits
.globl StayOrEnterSecondWay
StayOrEnterSecondWay:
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
    bgez $v0, .L800A5688
     addu $v0, $zero, $zero
    lw $v1, 0x10($s0)
    nop
    lbu $v0, 0x5($v1)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_800C820E)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800C820E)($at)
    nop
    bne $v0, $zero, .L800A569C
     ori $v0, $zero, 0x4
    lbu $v0, 0x5($v1)
    addu $a0, $s0, $zero
    jal EnterCoursePart
     sh $v0, 0x0($a0)
    j .L800A569C
     nop
.L800A5688:
    lui $at, %hi(saucer_face_number)
    sh $v1, %lo(saucer_face_number)($at)
    lbu $v1, 0x63($s0)
    lui $at, %hi(saucer_ground_kind)
    sb $v1, %lo(saucer_ground_kind)($at)
.L800A569C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A56B0 HitSideOfPiece
# WHAT IT DOES: Answers for a place beside the course: there is no triangle, the edge at the side was met.
# HOW: Always gives the answer for not found; the values are not looked at.
# Entry: nothing. Exit: 1.
.section .text.HitSideOfPiece, "ax", @progbits
.globl HitSideOfPiece
HitSideOfPiece:
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo2 800A56B8 HitSlopeEdge
# WHAT IT DOES: Bounces the rider off an edge of the course.
# HOW: A slow rider, or one in step 2, stands still. A fast one bounces, at the angle between his way and the edge.
# Entry: the search's values with the edge; the two places are not used. Exit: the rider's movement is changed.
.section .text.HitSlopeEdge, "ax", @progbits
.globl HitSlopeEdge
HitSlopeEdge:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800DDE30)
    addiu $s0, $s0, %lo(D_800DDE30)
    sw $ra, 0x14($sp)
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A56F4
     nop
    lui $v0, %hi(D_800DDE38)
    lh $v0, %lo(D_800DDE38)($v0)
    nop
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A570C
     nop
.L800A56F4:
    lui $at, %hi(D_800DDE58)
    sw $zero, %lo(D_800DDE58)($at)
    lui $at, %hi(D_800DDE60)
    sw $zero, %lo(D_800DDE60)($at)
    j .L800A5730
     nop
.L800A570C:
    jal TurnFromSlopeEdge
     nop
    addu $a1, $v0, $zero
    slti $v0, $a1, 0x801
    bne $v0, $zero, .L800A5728
     ori $v0, $zero, 0x1000
    subu $a1, $v0, $a1
.L800A5728:
    jal BounceRider
     addiu $a0, $s0, -0xC
.L800A5730:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A5744 TurnFromSlopeEdge
# WHAT IT DOES: Turns the rider's movement as the edge he met throws it back.
# HOW: The angle of the side, edge 1, lies with the corners of the piece. The edges 2 to 4, the end of the course and
#      the closed ways, stand across the way the course goes. Movement and edge give the angle he is turned by, which
#      is twice what is missing to a straight line.
# Entry: the search's values. Exit: that angle.
.section .text.TurnFromSlopeEdge, "ax", @progbits
.globl TurnFromSlopeEdge
TurnFromSlopeEdge:
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lhu $v1, %lo(saucer_piece_in_part)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $v0, 0x10($s0)
    lw $v0, 0x10($s0)
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    lw $v0, 0x8($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    nop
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
    sw $v0, 0x3C($s0)
    lui $a0, %hi(D_800DDE58)
    lw $a0, %lo(D_800DDE58)($a0)
    lui $a1, %hi(D_800DDE60)
    lw $a1, %lo(D_800DDE60)($a1)
    jal ratan2
     nop
    andi $a1, $v0, 0xFFF
    lh $v1, 0x6($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A5844
     lui $a0, 0x2AAA
    lui $v1, %hi(saucer_face_number)
    lhu $v1, %lo(saucer_face_number)($v1)
    ori $a0, $a0, 0xAAAB
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    lw $a0, 0x10($s0)
    sra $v1, $v1, 31
    lw $a0, 0x18($a0)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    lw $v1, 0x3C($s0)
    sra $v0, $v0, 13
    addu $v0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $v0, 0x4E($v0)
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    lh $v1, 0x0($v1)
    nop
    addu $v0, $v0, $v1
    j .L800A5864
     addiu $s1, $v0, 0x800
.L800A5844:
    blez $v1, .L800A5864
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800A5868
     andi $v1, $s1, 0x7FF
    lui $v0, %hi(saucer_path_angle)
    lh $v0, %lo(saucer_path_angle)($v0)
    nop
    addiu $s1, $v0, 0x400
.L800A5864:
    andi $v1, $s1, 0x7FF
.L800A5868:
    subu $v1, $a1, $v1
    ori $v0, $zero, 0x800
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    andi $s1, $v0, 0xFFF
    addiu $a0, $s0, 0x14
    sll $v0, $s1, 2
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lui $a1, %hi(D_800DDE58)
    addiu $a1, $a1, %lo(D_800DDE58)
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x16($s0)
    sh $zero, 0x1A($s0)
    sh $v0, 0x1C($s0)
    sh $zero, 0x1E($s0)
    sh $zero, 0x22($s0)
    sh $v1, 0x18($s0)
    subu $v1, $zero, $v1
    sh $a2, 0x14($s0)
    sh $a2, 0x24($s0)
    addu $a2, $a1, $zero
    jal ApplyMatrixLV
     sh $v1, 0x20($s0)
    addu $v0, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
