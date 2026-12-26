# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A212C DrawSlope
# WHAT IT DOES: Draws the slope: some pieces, beginning behind the rider, and the things that stand on them.
# HOW: Goes back into the part before when the first piece lies there. After a piece of kind 3 the way parts: it
#      follows the next part to the end of the count, then comes back for the other one, with the count kept at the
#      parting. A piece takes its first row from the last row of the piece before it, or from the halved last row
#      of a parting.
# Entry: whether flat triangles are used, how many pieces behind the rider it begins, how many follow the first.
# Exit: the packets are linked in, drawn_pieces lists the pieces, slope_things the things.
.section .text.DrawSlope, "ax", @progbits
.globl DrawSlope
DrawSlope:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_1F8003A0)
    sw $ra, 0x14($sp)
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    sb $a0, %lo(D_1F800000)($s0)
    lui $a3, %hi(snowboard_view)
    addiu $a3, $a3, %lo(snowboard_view)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x84
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a3)
    lw $v1, 0xC($a3)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a3)
    lw $v1, 0x14($a3)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a3)
    lw $v1, 0x1C($a3)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $t0, %hi(piece_in_part)
    lhu $t0, %lo(piece_in_part)($t0)
    lui $v0, %hi(course_part_number)
    lhu $v0, %lo(course_part_number)($v0)
    lui $v1, %hi(snowboard_order_table)
    lw $v1, %lo(snowboard_order_table)($v1)
    lui $a0, %hi(snowboard_packet)
    lw $a0, %lo(snowboard_packet)($a0)
    lui $at, %hi(D_1F80002E)
    sh $a2, %lo(D_1F80002E)($at)
    lui $a2, %hi(D_80102850)
    lw $a2, %lo(D_80102850)($a2)
    lui $a3, %hi(D_80102854)
    lw $a3, %lo(D_80102854)($a3)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    subu $t3, $t0, $a1
    addu $t1, $v0, $zero
    lui $a1, %hi(piece_origin)
    lw $a1, %lo(piece_origin)($a1)
    sll $v0, $t3, 16
    lui $at, %hi(D_1F800032)
    sh $t1, %lo(D_1F800032)($at)
    lui $at, %hi(D_1F800034)
    sh $t0, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F80039C)
    sw $v1, %lo(D_1F80039C)($at)
    lui $at, %hi(D_1F8003A0)
    sw $a0, %lo(D_1F8003A0)($at)
    lui $at, %hi(D_1F80001C)
    sw $a2, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800020)
    sw $a3, %lo(D_1F800020)($at)
    lui $at, %hi(D_1F800018)
    sw $a1, %lo(D_1F800018)($at)
    bgez $v0, .L800A227C
     addu $t2, $t3, $zero
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    nop
    lbu $a0, 0x3($v0)
    ori $v0, $zero, 0xFF
    addu $v1, $a0, $zero
    bne $v1, $v0, .L800A2254
     sll $v0, $v1, 5
    j .L800A227C
     addu $t2, $zero, $zero
.L800A2254:
    lui $at, %hi(course_parts)
    addu $at, $at, $v0
    lhu $v0, %lo(course_parts)($at)
    nop
    addu $v0, $t3, $v0
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800A227C
     addu $t1, $a0, $zero
    addu $t2, $zero, $zero
.L800A227C:
    addu $a0, $s0, $zero
    sll $a1, $t1, 16
    sra $a1, $a1, 11
    lui $v0, %hi(course_parts)
    addiu $v0, $v0, %lo(course_parts)
    sh $t2, %lo(D_1F800024)($s0)
    lhu $v1, %lo(D_1F800024)($s0)
    addu $a1, $a1, $v0
    sh $t1, %lo(D_1F800026)($s0)
    sw $a1, %lo(D_1F800038)($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x1C($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    jal SetSlopePiece
     sw $v0, %lo(D_1F800040)($s0)
    jal ProjectFirstPiece
     addu $a0, $s0, $zero
.L800A22D0:
    jal DrawPieceTriangles
     addu $a0, $s0, $zero
    jal NoteDrawnPiece
     addu $a0, $s0, $zero
    lhu $v0, %lo(D_1F80002E)($s0)
    sb $zero, %lo(D_1F800003)($s0)
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    blez $v0, .L800A241C
     sh $v1, %lo(D_1F80002E)($s0)
.L800A22F8:
    lw $v0, %lo(D_1F80003C)($s0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A2374
     nop
    lw $v0, %lo(D_1F800038)($s0)
    lw $v1, %lo(D_1F800038)($s0)
    lbu $v0, 0x4($v0)
    nop
    sh $v0, %lo(D_1F800026)($s0)
    lbu $v1, 0x5($v1)
    lhu $v0, %lo(D_1F800026)($s0)
    sh $zero, %lo(D_1F800024)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    sh $v1, %lo(D_1F800028)($s0)
    lui $v1, %hi(course_parts)
    addiu $v1, $v1, %lo(course_parts)
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800038)($s0)
    lw $v1, %lo(D_1F800038)($s0)
    lhu $v0, %lo(D_1F80002E)($s0)
    lw $v1, 0x1C($v1)
    addiu $v0, $v0, -0x1
    sh $v0, %lo(D_1F80002E)($s0)
    sh $v0, %lo(D_1F800030)($s0)
    ori $v0, $zero, 0x1
    sb $v0, %lo(D_1F800002)($s0)
    j .L800A23B4
     sw $v1, %lo(D_1F800040)($s0)
.L800A2374:
    lhu $v0, %lo(D_1F800024)($s0)
    nop
    addiu $v0, $v0, 0x1
    addu $v1, $v0, $zero
    sh $v1, %lo(D_1F800024)($s0)
    lw $v1, %lo(D_1F800038)($s0)
    sll $v0, $v0, 16
    lh $v1, 0x0($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A241C
     nop
    lw $v0, %lo(D_1F800040)($s0)
    sb $zero, %lo(D_1F800002)($s0)
    addiu $v0, $v0, 0xC
    sw $v0, %lo(D_1F800040)($s0)
.L800A23B4:
    jal SetSlopePiece
     addu $a0, $s0, $zero
    lbu $v0, %lo(D_1F800002)($s0)
    nop
    beq $v0, $zero, .L800A23DC
     addiu $a1, $s0, %lo(D_1F800268)
    addu $a0, $s0, $zero
    addiu $a2, $s0, %lo(D_1F800368)
    j .L800A23EC
     addiu $a3, $s0, %lo(D_1F800168)
.L800A23DC:
    addu $a0, $s0, $zero
    addiu $a1, $s0, %lo(D_1F800244)
    addiu $a2, $s0, %lo(D_1F800344)
    addiu $a3, $s0, %lo(D_1F80014C)
.L800A23EC:
    jal ProjectNextPiece
     nop
    jal DrawPieceTriangles
     addu $a0, $s0, $zero
    jal NoteDrawnPiece
     addu $a0, $s0, $zero
    lhu $v1, %lo(D_1F80002E)($s0)
    nop
    addiu $v0, $v1, -0x1
    sll $v1, $v1, 16
    bgtz $v1, .L800A22F8
     sh $v0, %lo(D_1F80002E)($s0)
.L800A241C:
    lhu $v0, %lo(D_1F800028)($s0)
    nop
    beq $v0, $zero, .L800A248C
     addu $a0, $s0, $zero
    sh $v0, %lo(D_1F800026)($s0)
    lhu $v0, %lo(D_1F800026)($s0)
    lui $v1, %hi(course_parts)
    addiu $v1, $v1, %lo(course_parts)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800038)($s0)
    lw $v0, %lo(D_1F800038)($s0)
    sh $zero, %lo(D_1F800028)($s0)
    sh $zero, %lo(D_1F800024)($s0)
    lw $v1, 0x1C($v0)
    lhu $v0, %lo(D_1F800030)($s0)
    nop
    sh $v0, %lo(D_1F80002E)($s0)
    jal SetSlopePiece
     sw $v1, %lo(D_1F800040)($s0)
    addu $a0, $s0, $zero
    ori $a1, $s0, 0x280
    ori $a2, $s0, 0x380
    jal ProjectNextPiece
     ori $a3, $s0, 0x180
    beq $v0, $zero, .L800A22D0
     nop
.L800A248C:
    lw $v0, %lo(D_1F8003A0)($s0)
    lui $at, %hi(snowboard_packet)
    sw $v0, %lo(snowboard_packet)($at)
    jal ListSlopeThings
     addu $a0, $s0, $zero
    jal UpdateDrawnPieces
     addu $a0, $s0, $zero
    jal MoveStoryActors
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A24C4 NoteDrawnPiece
# WHAT IT DOES: Puts the present piece on the list of the pieces drawn in this frame, with its matrix.
# HOW: The entry gets the numbers of part and piece, the address of the piece's corners and the matrix it was drawn
#      with. The place in the list is the count of pieces drawn so far; no limit is looked at.
# Entry: the slope's values. Exit: drawn_pieces is one longer.
.section .text.NoteDrawnPiece, "ax", @progbits
.globl NoteDrawnPiece
NoteDrawnPiece:
    lh $v1, 0x36($a0)
    lhu $a1, 0x26($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(drawn_pieces)
    addiu $v1, $v1, %lo(drawn_pieces)
    addu $v0, $v0, $v1
    sh $a1, 0x0($v0)
    lhu $v1, 0x24($a0)
    nop
    sh $v1, 0x2($v0)
    lw $v1, 0x3C($a0)
    nop
    sw $v1, 0x8($v0)
    lw $v1, 0x44($a0)
    lw $a1, 0x48($a0)
    lw $a2, 0x4C($a0)
    lw $a3, 0x50($a0)
    sw $v1, 0xC($v0)
    sw $a1, 0x10($v0)
    sw $a2, 0x14($v0)
    sw $a3, 0x18($v0)
    lw $v1, 0x54($a0)
    lw $a1, 0x58($a0)
    lw $a2, 0x5C($a0)
    lw $a3, 0x60($a0)
    sw $v1, 0x1C($v0)
    sw $a1, 0x20($v0)
    sw $a2, 0x24($v0)
    sw $a3, 0x28($v0)
    lhu $v0, 0x36($a0)
    nop
    addiu $v0, $v0, 0x1
    jr $ra
     sh $v0, 0x36($a0)

# @routine snobo 800A255C SetSlopePiece
# WHAT IT DOES: Gets a piece of the course ready to be drawn: its matrix, and where its corners lie.
# HOW: The piece's own turn about the upright axis and its place, measured from the rider's piece, are put into the
#      view's matrix. The result stays set in the geometry processor.
# Entry: the slope's values with part, piece and place. Exit: screen and coursePiece.
.section .text.SetSlopePiece, "ax", @progbits
.globl SetSlopePiece
SetSlopePiece:
    lw $v1, 0x38($a0)
    lh $v0, 0x24($a0)
    lw $v1, 0x18($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x6C($a0)
    lw $v0, 0x40($a0)
    sh $zero, 0x66($a0)
    sh $zero, 0x6A($a0)
    sh $zero, 0x6E($a0)
    sh $zero, 0x72($a0)
    sh $v1, 0x68($a0)
    subu $v1, $zero, $v1
    sh $a1, 0x64($a0)
    sh $v1, 0x70($a0)
    sh $a1, 0x74($a0)
    lw $v0, 0x0($v0)
    lw $v1, 0x18($a0)
    lw $a1, 0x40($a0)
    subu $v0, $v0, $v1
    sw $v0, 0x78($a0)
    lw $v0, 0x4($a1)
    lw $v1, 0x1C($a0)
    lw $a1, 0x40($a0)
    subu $v0, $v0, $v1
    sw $v0, 0x7C($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0x20($a0)
    addiu $a1, $a0, 0x84
    subu $v0, $v0, $v1
    sw $v0, 0x80($a0)
    addiu $v0, $a0, 0x64
    addu $t4, $a1, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v1, $a0, 0x44
    addu $t4, $v1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a0, 0x66
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $a0, 0x46
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a0, 0x68
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $a0, 0x48
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $a1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $a0, 0x78
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $a0, 0x58
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $v1, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $v1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x38($a0)
    lh $v1, 0x24($a0)
    lw $v0, 0x8($v0)
    nop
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
    lui $v1, %hi(course_pieces)
    addiu $v1, $v1, %lo(course_pieces)
    addu $v0, $v0, $v1
    jr $ra
     sw $v0, 0x3C($a0)

# @routine snobo 800A27FC ProjectNextPiece
# WHAT IT DOES: Works out the corners of a piece on the screen, when a piece before it was drawn already.
# HOW: The first row is taken over from that piece, which closes the seam. The other 42 corners go through the
#      geometry processor, three at a time. Their colours are copied.
# Entry: the slope's values; places, depths and colours of the row to take over. Exit: 0, always.
.section .text.ProjectNextPiece, "ax", @progbits
.globl ProjectNextPiece
ProjectNextPiece:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $v1, $a0, 0x19C
    addiu $t1, $a0, 0x29C
    addiu $t2, $a0, 0xA4
    ori $t0, $zero, 0x6
    addiu $t3, $zero, -0x1
.L800A2818:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $t0, $t0, -0x1
    sw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    lw $v0, 0x0($a2)
    addiu $a2, $a2, 0x4
    sw $v0, 0x0($t1)
    addiu $t1, $t1, 0x4
    lw $v0, 0x0($a3)
    addiu $a3, $a3, 0x4
    sw $v0, 0x0($t2)
    bne $t0, $t3, .L800A2818
     addiu $t2, $t2, 0x4
    lw $v0, 0x3C($a0)
    ori $t0, $zero, 0x2A
    addiu $a1, $v0, 0x40
.L800A285C:
    addu $t4, $a1, $zero
    addiu $v0, $a1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $a1, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addu $t4, $v1, $zero
    addiu $v0, $v1, 0x4
    addu $t5, $v0, $zero
    addiu $v0, $v1, 0x8
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addu $t4, $t1, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x4($t4)
    swc2 $19, 0x8($t4)
    addiu $t0, $t0, -0x3
    addiu $a1, $a1, 0x18
    addiu $v1, $v1, 0xC
    bgtz $t0, .L800A285C
     addiu $t1, $t1, 0xC
    ori $t0, $zero, 0x29
    lw $v0, 0x3C($a0)
    addiu $a1, $zero, -0x1
    addiu $v1, $v0, 0x1AC
.L800A28E8:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $t0, $t0, -0x1
    sw $v0, 0x0($t2)
    bne $t0, $a1, .L800A28E8
     addiu $t2, $t2, 0x4
    lw $v0, 0x3C($a0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A2924
     addu $v0, $zero, $zero
    jal WidenForkRow
     nop
    addu $v0, $zero, $zero
.L800A2924:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A2934 DrawPieceTriangles
# WHAT IT DOES: Draws the triangles of a piece.
# HOW: There are three ways. A piece whose last row is nearer than 0x1000 is drawn in its 72 shaded triangles, one
#      further away in 36 shaded squares. With the flat way each square is two triangles in one of the part's two
#      colours, by turns. What shows its back or lies outside the depths 1 to 0xFFF is left out. The deepest
#      corner gives the place in the ordering table.
# Entry: the slope's values with corners, depths and colours. Exit: the packets are linked in.
.section .text.DrawPieceTriangles, "ax", @progbits
.globl DrawPieceTriangles
DrawPieceTriangles:
    addiu $sp, $sp, -0x20
    addu $a2, $a0, $zero
    sw $s6, 0x18($sp)
    sw $s5, 0x14($sp)
    sw $s4, 0x10($sp)
    sw $s3, 0xC($sp)
    sw $s2, 0x8($sp)
    sw $s1, 0x4($sp)
    sw $s0, 0x0($sp)
    lbu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A2CF0
     addu $t2, $zero, $zero
    lw $v0, 0x350($a2)
    nop
    sltiu $v0, $v0, 0x1000
    beq $v0, $zero, .L800A2B18
     ori $s1, $zero, 0x47
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s2, 0xFF00
    lw $v0, 0x3C($a2)
    lw $t2, 0x3A0($a2)
    addiu $t3, $v0, 0x254
    addiu $a3, $t2, 0x18
.L800A299C:
    lw $v0, 0x0($t3)
    addiu $t3, $t3, 0x4
    srl $v1, $v0, 8
    srl $a0, $v0, 16
    andi $v0, $v0, 0xFF
    andi $v1, $v1, 0xFF
    andi $a0, $a0, 0xFF
    sll $v0, $v0, 2
    addu $t0, $v0, $a2
    lw $s6, 0x19C($t0)
    nop
    addu $t4, $s6, $zero
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    lw $s6, 0x19C($v1)
    nop
    addu $t5, $s6, $zero
    sll $a0, $a0, 2
    addu $t1, $a0, $a2
    lw $s6, 0x19C($t1)
    nop
    addu $t6, $s6, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a2, 0x14
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x14($a2)
    nop
    bltz $v0, .L800A2B00
     nop
    lw $a0, 0x29C($t0)
    lw $a1, 0x29C($v1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A2A44
     nop
    addu $a0, $a1, $zero
.L800A2A44:
    lw $a1, 0x29C($t1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A2A60
     sra $a0, $a0, 2
    addu $a0, $a1, $zero
    sra $a0, $a0, 2
.L800A2A60:
    addiu $v0, $a0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A2B00
     lui $v0, 0x600
    sw $v0, 0x0($t2)
    lw $v0, 0xA4($t0)
    nop
    sw $v0, -0x14($a3)
    lw $v0, 0x19C($t0)
    nop
    sw $v0, -0x10($a3)
    lw $v0, 0xA4($v1)
    nop
    sw $v0, -0xC($a3)
    lw $v0, 0x19C($v1)
    nop
    sw $v0, -0x8($a3)
    lw $v0, 0xA4($t1)
    nop
    sw $v0, -0x4($a3)
    lw $v0, 0x19C($t1)
    sll $a0, $a0, 2
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x1C
    lw $v0, 0x39C($a2)
    lw $v1, 0x0($t2)
    addu $v0, $a0, $v0
    lw $v0, 0x0($v0)
    and $v1, $v1, $s2
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v0, 0x39C($a2)
    and $v1, $t2, $s0
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    addiu $t2, $t2, 0x1C
    and $v0, $v0, $s2
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A2B00:
    addiu $s1, $s1, -0x1
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L800A299C
     nop
    j .L800A2FAC
     sw $t2, 0x3A0($a2)
.L800A2B18:
    lw $t8, 0x3A0($a2)
    addu $t1, $zero, $zero
    addu $t9, $zero, $zero
    lui $s2, 0x800
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s1, 0xFF00
    addiu $a3, $t8, 0x20
    addiu $v1, $t1, 0x1
.L800A2B3C:
    addiu $a0, $t1, 0x7
    addiu $t0, $t1, 0x8
    sll $v0, $t1, 2
    addu $t2, $v0, $a2
    lw $s6, 0x19C($t2)
    nop
    addu $t4, $s6, $zero
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    lw $s6, 0x19C($v1)
    nop
    addu $t5, $s6, $zero
    sll $a0, $a0, 2
    addu $t3, $a0, $a2
    lw $s6, 0x19C($t3)
    nop
    addu $t6, $s6, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a2, 0x14
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x14($a2)
    nop
    bltz $v0, .L800A2CC4
     nop
    lw $a0, 0x29C($t2)
    lw $a1, 0x29C($v1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A2BD0
     nop
    addu $a0, $a1, $zero
.L800A2BD0:
    lw $a1, 0x29C($t3)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A2BE8
     sll $v0, $t0, 2
    addu $a0, $a1, $zero
.L800A2BE8:
    addu $t0, $v0, $a2
    lw $a1, 0x29C($t0)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A2C08
     sra $a0, $a0, 2
    addu $a0, $a1, $zero
    sra $a0, $a0, 2
.L800A2C08:
    addiu $v0, $a0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A2CC4
     sll $a0, $a0, 2
    sw $s2, 0x0($t8)
    lw $v0, 0xA4($t2)
    nop
    or $v0, $v0, $s2
    sw $v0, -0x1C($a3)
    lw $v0, 0x19C($t2)
    nop
    sw $v0, -0x18($a3)
    lw $v0, 0xA4($v1)
    nop
    sw $v0, -0x14($a3)
    lw $v0, 0x19C($v1)
    nop
    sw $v0, -0x10($a3)
    lw $v0, 0xA4($t3)
    nop
    sw $v0, -0xC($a3)
    lw $v0, 0x19C($t3)
    nop
    sw $v0, -0x8($a3)
    lw $v0, 0xA4($t0)
    nop
    sw $v0, -0x4($a3)
    lw $v0, 0x19C($t0)
    nop
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x24
    lw $v0, 0x39C($a2)
    lw $v1, 0x0($t8)
    addu $v0, $a0, $v0
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t8)
    lw $v0, 0x39C($a2)
    and $v1, $t8, $s0
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    addiu $t8, $t8, 0x24
    and $v0, $v0, $s1
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A2CC4:
    addiu $t9, $t9, 0x1
    slti $v0, $t9, 0x6
    bne $v0, $zero, .L800A2CDC
     addiu $t1, $t1, 0x1
    addu $t9, $zero, $zero
    addiu $t1, $t1, 0x1
.L800A2CDC:
    slti $v0, $t1, 0x29
    bne $v0, $zero, .L800A2B3C
     addiu $v1, $t1, 0x1
    j .L800A2FAC
     sw $t8, 0x3A0($a2)
.L800A2CF0:
    addiu $s4, $a2, 0x14
    lui $s5, 0x400
    lui $t9, 0xFF
    ori $t9, $t9, 0xFFFF
    lui $s3, 0xFF00
    lh $v0, 0x26($a2)
    addu $s2, $a2, $zero
    sh $zero, 0x4($a2)
    sll $v0, $v0, 3
    lui $at, %hi(flat_slope_colours)
    addu $at, $at, $v0
    lw $v1, %lo(flat_slope_colours)($at)
    lh $v0, 0x26($a2)
    lw $t0, 0x3A0($a2)
    sll $v0, $v0, 3
    sw $v1, 0xC($a2)
    lui $at, %hi(D_800BFEE8)
    addu $at, $at, $v0
    lw $v0, %lo(D_800BFEE8)($at)
    addiu $a3, $t0, 0x10
    sw $v0, 0x10($a2)
.L800A2D44:
    lhu $v0, 0x4($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L800A2D70
     addiu $v0, $t2, 0x1
    j .L800A2F98
     sh $zero, 0x4($a2)
.L800A2D70:
    addiu $a0, $t2, 0x7
    sll $v0, $v0, 2
    addu $t8, $v0, $a2
    lw $a1, 0x29C($s2)
    lw $v1, 0x29C($t8)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A2D98
     addiu $t1, $t2, 0x8
    addu $a1, $v1, $zero
.L800A2D98:
    sll $v0, $a0, 2
    addu $t3, $v0, $a2
    lw $v1, 0x29C($t3)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A2DB8
     sll $v0, $t1, 2
    addu $a1, $v1, $zero
.L800A2DB8:
    addu $t1, $v0, $a2
    lw $v1, 0x29C($t1)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A2DD8
     sra $a1, $a1, 2
    addu $a1, $v1, $zero
    sra $a1, $a1, 2
.L800A2DD8:
    addiu $v0, $a1, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A2F98
     nop
    lw $s6, 0x19C($s2)
    nop
    addu $t4, $s6, $zero
    addiu $s0, $t8, 0x19C
    lw $s6, 0x0($s0)
    nop
    addu $t5, $s6, $zero
    addiu $s1, $t3, 0x19C
    lw $s6, 0x0($s1)
    nop
    addu $t6, $s6, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s4, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x14($a2)
    nop
    blez $v0, .L800A2EC4
     andi $v0, $t2, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sw $s5, 0x0($t0)
    lw $v0, 0xC($v0)
    nop
    sw $v0, -0xC($a3)
    lw $v0, 0x19C($s2)
    nop
    sw $v0, -0x8($a3)
    lw $v0, 0x19C($t8)
    nop
    sw $v0, -0x4($a3)
    lw $v0, 0x19C($t3)
    sll $a0, $a1, 2
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x14
    lw $v0, 0x39C($a2)
    lw $v1, 0x0($t0)
    addu $v0, $a0, $v0
    lw $v0, 0x0($v0)
    and $v1, $v1, $s3
    and $v0, $v0, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x39C($a2)
    and $v1, $t0, $t9
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    addiu $t0, $t0, 0x14
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A2EC4:
    lw $s0, 0x0($s0)
    nop
    addu $t4, $s0, $zero
    lw $s6, 0x19C($t1)
    nop
    addu $t5, $s6, $zero
    lw $s1, 0x0($s1)
    nop
    addu $t6, $s1, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s4, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x14($a2)
    nop
    blez $v0, .L800A2F98
     andi $v0, $t2, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sw $s5, 0x0($t0)
    lw $v0, 0xC($v0)
    nop
    sw $v0, -0xC($a3)
    lw $v0, 0x19C($t8)
    nop
    sw $v0, -0x8($a3)
    lw $v0, 0x19C($t1)
    nop
    sw $v0, -0x4($a3)
    lw $v0, 0x19C($t3)
    sll $a0, $a1, 2
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x14
    lw $v0, 0x39C($a2)
    lw $v1, 0x0($t0)
    addu $v0, $a0, $v0
    lw $v0, 0x0($v0)
    and $v1, $v1, $s3
    and $v0, $v0, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x39C($a2)
    and $v1, $t0, $t9
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    addiu $t0, $t0, 0x14
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A2F98:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x2A
    bne $v0, $zero, .L800A2D44
     addiu $s2, $s2, 0x4
    sw $t0, 0x3A0($a2)
.L800A2FAC:
    lw $s6, 0x18($sp)
    lw $s5, 0x14($sp)
    lw $s4, 0x10($sp)
    lw $s3, 0xC($sp)
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A2FD4 ProjectFirstPiece
# WHAT IT DOES: Works out the corners of the first piece that is drawn.
# HOW: All 49 go through the geometry processor, three at a time. The colours of the first row are those of the last
#      row of the piece before, which may be the last one of the part before; the very first piece has its own.
# Entry: the slope's values. Exit: corners, depths and colours are in the fast RAM.
.section .text.ProjectFirstPiece, "ax", @progbits
.globl ProjectFirstPiece
ProjectFirstPiece:
    addiu $sp, $sp, -0x18
    addiu $a1, $a0, 0x19C
    addiu $a3, $a0, 0x29C
    sw $ra, 0x10($sp)
    lw $v0, 0x3C($a0)
    ori $a2, $zero, 0x31
    addiu $v1, $v0, 0x8
.L800A2FF0:
    addu $t4, $v1, $zero
    addiu $v0, $v1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $v1, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addu $t4, $a1, $zero
    addiu $v0, $a1, 0x4
    addu $t5, $v0, $zero
    addiu $v0, $a1, 0x8
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addu $t4, $a3, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x4($t4)
    swc2 $19, 0x8($t4)
    addiu $a2, $a2, -0x3
    addiu $v1, $v1, 0x18
    addiu $a1, $a1, 0xC
    bgtz $a2, .L800A2FF0
     addiu $a3, $a3, 0xC
    lh $v0, 0x24($a0)
    nop
    addiu $v1, $v0, -0x1
    bgez $v1, .L800A30CC
     nop
    lw $v0, 0x38($a0)
    nop
    lbu $v1, 0x3($v0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A30A4
     sll $v1, $v1, 5
    lw $v0, 0x3C($a0)
    j .L800A3110
     addiu $v1, $v0, 0x190
.L800A30A4:
    lui $v0, %hi(course_parts)
    addiu $v0, $v0, %lo(course_parts)
    addu $v1, $v1, $v0
    lh $v0, 0x0($v1)
    lw $v1, 0x8($v1)
    nop
    addu $v0, $v0, $v1
    lbu $v1, -0x1($v0)
    j .L800A30EC
     sll $v0, $v1, 3
.L800A30CC:
    lw $v0, 0x38($a0)
    nop
    lw $v0, 0x8($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    nop
    sll $v0, $v1, 3
.L800A30EC:
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800C0244)
    addiu $v1, $v1, %lo(D_800C0244)
    addu $v1, $v0, $v1
.L800A3110:
    addiu $a2, $a0, 0xA4
    ori $a1, $zero, 0x6
    addiu $a3, $zero, -0x1
.L800A311C:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, -0x1
    sw $v0, 0x0($a2)
    bne $a1, $a3, .L800A311C
     addiu $a2, $a2, 0x4
    ori $a1, $zero, 0x29
    lw $v0, 0x3C($a0)
    addiu $a3, $zero, -0x1
    addiu $v1, $v0, 0x1AC
.L800A3144:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, -0x1
    sw $v0, 0x0($a2)
    bne $a1, $a3, .L800A3144
     addiu $a2, $a2, 0x4
    lw $v0, 0x3C($a0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A317C
     nop
    jal WidenForkRow
     nop
.L800A317C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A318C WidenForkRow
# WHAT IT DOES: Makes the first rows of the two ways behind a parting.
# HOW: Puts a corner halfway between each two of the piece's last row, for its place on the screen, its depth and its
#      colour. That gives 13 corners, seven for each way with the middle one shared.
# Entry: the slope's values. Exit: sideXy, sideDepth and sideColour.
.section .text.WidenForkRow, "ax", @progbits
.globl WidenForkRow
WidenForkRow:
    addiu $sp, $sp, -0x8
    addu $t6, $a0, $zero
    addu $t5, $zero, $zero
    ori $t4, $zero, 0x2A
    addiu $t3, $t6, 0xA8
    addu $t2, $t6, $zero
.L800A31A4:
    addiu $v0, $zero, -0x100
    and $t0, $t0, $v0
    lui $a2, 0xFFFF
    ori $a2, $a2, 0xFF
    lui $a3, 0xFF00
    ori $a3, $a3, 0xFFFF
    addiu $t5, $t5, 0x2
    lw $a1, 0x19C($t3)
    lw $a0, 0x1A0($t3)
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    srl $v1, $v1, 1
    sra $v0, $a1, 16
    sra $a0, $a0, 16
    addu $v0, $v0, $a0
    srl $v0, $v0, 1
    andi $t1, $v1, 0xFFFF
    sll $v0, $v0, 16
    or $t1, $t1, $v0
    sw $a1, 0x268($t2)
    sw $t1, 0x26C($t2)
    lw $v0, 0x29C($t3)
    lw $v1, 0x2A0($t3)
    addiu $t4, $t4, 0x1
    sw $v0, 0x368($t2)
    addu $v0, $v0, $v1
    srl $v0, $v0, 1
    sw $v0, 0x36C($t2)
    lw $a1, 0xA4($t3)
    lw $a0, 0xA8($t3)
    addiu $t3, $t3, 0x4
    andi $v0, $a1, 0xFF
    andi $v1, $a0, 0xFF
    addu $v0, $v0, $v1
    srl $v0, $v0, 1
    or $t0, $t0, $v0
    srl $v0, $a1, 8
    srl $v1, $a0, 8
    and $t0, $t0, $a2
    andi $v0, $v0, 0xFF
    andi $v1, $v1, 0xFF
    addu $v0, $v0, $v1
    srl $v0, $v0, 1
    sll $v0, $v0, 8
    or $t0, $t0, $v0
    srl $v0, $a1, 16
    srl $a0, $a0, 16
    and $t0, $t0, $a3
    andi $v0, $v0, 0xFF
    andi $a0, $a0, 0xFF
    addu $v0, $v0, $a0
    srl $v0, $v0, 1
    sll $v0, $v0, 16
    andi $v1, $t0, 0xFFFF
    or $t0, $v1, $v0
    srl $v0, $a1, 24
    sll $v0, $v0, 24
    or $t0, $t0, $v0
    sw $a1, 0x168($t2)
    sw $t0, 0x16C($t2)
    slti $v0, $t4, 0x30
    bne $v0, $zero, .L800A31A4
     addiu $t2, $t2, 0x8
    sll $a0, $t5, 2
    sll $v1, $t4, 2
    addu $v1, $v1, $t6
    lw $v0, 0x19C($v1)
    addu $a0, $a0, $t6
    sw $v0, 0x268($a0)
    lw $v0, 0x29C($v1)
    nop
    sw $v0, 0x368($a0)
    lw $v0, 0xA4($v1)
    nop
    sw $v0, 0x168($a0)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo 800A32E8 ListSlopeThings
# WHAT IT DOES: Lists the things that stand on the pieces drawn in this frame.
# HOW: A piece has up to four of them, a number each in one word: the first gets the piece's matrix, the others stand
#      where it stands. A piece without any gets model 230 at six of its corners.
# Entry: the slope's values. Exit: slope_things and its count slope_thing_count.
.section .text.ListSlopeThings, "ax", @progbits
.globl ListSlopeThings
ListSlopeThings:
    addiu $sp, $sp, -0x8
    addu $t0, $a0, $zero
    lui $t8, %hi(drawn_pieces)
    addiu $t8, $t8, %lo(drawn_pieces)
    sw $s1, 0x4($sp)
    sw $s0, 0x0($sp)
    lh $t3, 0x36($t0)
    addiu $v0, $zero, -0x1
    addiu $t3, $t3, -0x1
    beq $t3, $v0, .L800A3610
     ori $s0, $zero, 0x2
    lui $t9, %hi(slope_things)
    addiu $t9, $t9, %lo(slope_things)
    lui $s1, %hi(edge_thing_corners)
    addiu $s1, $s1, %lo(edge_thing_corners)
    addiu $t2, $t8, 0x8
.L800A3328:
    lw $v0, 0x4($t2)
    lw $v1, 0x8($t2)
    lw $a0, 0xC($t2)
    lw $a1, 0x10($t2)
    sw $v0, 0x44($t0)
    sw $v1, 0x48($t0)
    sw $a0, 0x4C($t0)
    sw $a1, 0x50($t0)
    lw $v0, 0x14($t2)
    lw $v1, 0x18($t2)
    lw $a0, 0x1C($t2)
    lw $a1, 0x20($t2)
    sw $v0, 0x54($t0)
    sw $v1, 0x58($t0)
    sw $a0, 0x5C($t0)
    sw $a1, 0x60($t0)
    lh $v1, 0x0($t8)
    lh $v0, -0x6($t2)
    sll $v1, $v1, 5
    lui $at, %hi(D_800D37E8)
    addu $at, $at, $v1
    lw $v1, %lo(D_800D37E8)($at)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $t1, 0x0($v0)
    nop
    beq $t1, $zero, .L800A347C
     andi $a0, $t1, 0xFF
    lui $v1, %hi(slope_thing_count)
    lhu $v1, %lo(slope_thing_count)($v1)
    srl $t1, $t1, 8
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(slope_thing_count)
    sh $v0, %lo(slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t9
    lw $v1, 0x44($t0)
    lw $a1, 0x48($t0)
    lw $a2, 0x4C($t0)
    lw $a3, 0x50($t0)
    sw $v1, 0x0($v0)
    sw $a1, 0x4($v0)
    sw $a2, 0x8($v0)
    sw $a3, 0xC($v0)
    lw $v1, 0x54($t0)
    lw $a1, 0x58($t0)
    lw $a2, 0x5C($t0)
    lw $a3, 0x60($t0)
    sw $v1, 0x10($v0)
    sw $a1, 0x14($v0)
    sw $a2, 0x18($v0)
    sw $a3, 0x1C($v0)
    sh $zero, 0x20($v0)
    sh $a0, 0x22($v0)
    sw $zero, 0x24($v0)
    beq $t1, $zero, .L800A35FC
     sw $zero, 0x28($v0)
.L800A3424:
    andi $a0, $t1, 0xFF
    lui $v1, %hi(slope_thing_count)
    lhu $v1, %lo(slope_thing_count)($v1)
    srl $t1, $t1, 8
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(slope_thing_count)
    sh $v0, %lo(slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t9
    sh $s0, 0x20($v0)
    sh $a0, 0x22($v0)
    sw $zero, 0x24($v0)
    bne $t1, $zero, .L800A3424
     sw $zero, 0x28($v0)
    j .L800A3600
     addiu $t2, $t2, 0x2C
.L800A347C:
    addu $t1, $zero, $zero
    lw $v0, 0x58($t0)
    lw $v1, 0x5C($t0)
    lw $a0, 0x60($t0)
    addu $a3, $s1, $zero
    sw $v0, 0x78($t0)
    sw $v1, 0x7C($t0)
    sw $a0, 0x80($t0)
.L800A349C:
    lh $v0, 0x0($a3)
    lw $v1, 0x0($t2)
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x8
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    sh $v1, 0x3A4($t0)
    lhu $v1, 0x2($v0)
    nop
    sh $v1, 0x3A6($t0)
    lhu $v0, 0x4($v0)
    nop
    sh $v0, 0x3A8($t0)
    addiu $v0, $t0, 0x44
    addu $t4, $v0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addiu $v0, $t0, 0x3A4
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $t0, 0x58
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addiu $t1, $t1, 0x1
    lw $v0, 0x58($t0)
    lw $a0, 0x78($t0)
    lw $v1, 0x5C($t0)
    lw $a1, 0x7C($t0)
    addu $v0, $v0, $a0
    sw $v0, 0x58($t0)
    lw $v0, 0x60($t0)
    lw $a0, 0x80($t0)
    addu $v1, $v1, $a1
    sw $v1, 0x5C($t0)
    lui $v1, %hi(slope_thing_count)
    lhu $v1, %lo(slope_thing_count)($v1)
    addu $v0, $v0, $a0
    sw $v0, 0x60($t0)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(slope_thing_count)
    sh $v0, %lo(slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t9
    lw $v1, 0x44($t0)
    lw $a0, 0x48($t0)
    lw $a1, 0x4C($t0)
    lw $a2, 0x50($t0)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, 0x54($t0)
    lw $a0, 0x58($t0)
    lw $a1, 0x5C($t0)
    lw $a2, 0x60($t0)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    ori $v1, $zero, 0xE6
    sh $zero, 0x20($v0)
    sh $v1, 0x22($v0)
    sw $s0, 0x24($v0)
    sw $zero, 0x28($v0)
    slti $v0, $t1, 0x6
    bne $v0, $zero, .L800A349C
     addiu $a3, $a3, 0x2
.L800A35FC:
    addiu $t2, $t2, 0x2C
.L800A3600:
    addiu $t3, $t3, -0x1
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800A3328
     addiu $t8, $t8, 0x2C
.L800A3610:
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo 800A3624 UpdateDrawnPieces
# WHAT IT DOES: Moves the living things on the pieces drawn in this frame.
# HOW: Hands the number of each piece within the whole course to their routine.
# Entry: the slope's values. Exit: nothing.
.section .text.UpdateDrawnPieces, "ax", @progbits
.globl UpdateDrawnPieces
UpdateDrawnPieces:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(drawn_pieces)
    addiu $s0, $s0, %lo(drawn_pieces)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $s1, 0x36($a0)
    addiu $v1, $zero, -0x1
    addiu $v0, $s1, -0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A36A4
     addiu $s2, $zero, -0x1
    lui $s3, %hi(part_first_pieces)
    addiu $s3, $s3, %lo(part_first_pieces)
.L800A366C:
    lh $v0, 0x0($s0)
    lh $a0, 0x2($s0)
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lh $v0, 0x0($v0)
    addiu $s0, $s0, 0x2C
    jal PlaceStoryPieceThings
     addu $a0, $v0, $a0
    addiu $v0, $s1, -0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s2, .L800A366C
     nop
.L800A36A4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
