# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A3674 NoteDrawnPiece
# WHAT IT DOES: Puts the present piece on the list of the pieces drawn in this frame, with its matrix.
# HOW: The entry gets the numbers of part and piece, the address of the piece's corners and the matrix it was drawn
#      with. The place in the list is the count of pieces drawn so far; no limit is looked at.
# Entry: the slope's values. Exit: saucer_drawn_pieces is one longer.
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
    lui $v1, %hi(saucer_drawn_pieces)
    addiu $v1, $v1, %lo(saucer_drawn_pieces)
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

# @routine snobo2 800A370C SetSlopePiece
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
    lui $v1, %hi(saucer_course_pieces)
    addiu $v1, $v1, %lo(saucer_course_pieces)
    addu $v0, $v0, $v1
    jr $ra
     sw $v0, 0x3C($a0)

# @routine snobo2 800A39AC ProjectNextPiece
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
.L800A39C8:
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
    bne $t0, $t3, .L800A39C8
     addiu $t2, $t2, 0x4
    lw $v0, 0x3C($a0)
    ori $t0, $zero, 0x2A
    addiu $a1, $v0, 0x40
.L800A3A0C:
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
    bgtz $t0, .L800A3A0C
     addiu $t1, $t1, 0xC
    ori $t0, $zero, 0x29
    lw $v0, 0x3C($a0)
    addiu $a1, $zero, -0x1
    addiu $v1, $v0, 0x1AC
.L800A3A98:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $t0, $t0, -0x1
    sw $v0, 0x0($t2)
    bne $t0, $a1, .L800A3A98
     addiu $t2, $t2, 0x4
    lw $v0, 0x3C($a0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A3AD4
     addu $v0, $zero, $zero
    jal WidenForkRow
     nop
    addu $v0, $zero, $zero
.L800A3AD4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A4180 ProjectFirstPiece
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
.L800A419C:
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
    bgtz $a2, .L800A419C
     addiu $a3, $a3, 0xC
    lh $v0, 0x24($a0)
    nop
    addiu $v1, $v0, -0x1
    bgez $v1, .L800A4278
     nop
    lw $v0, 0x38($a0)
    nop
    lbu $v1, 0x3($v0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A4250
     sll $v1, $v1, 5
    lw $v0, 0x3C($a0)
    j .L800A42BC
     addiu $v1, $v0, 0x190
.L800A4250:
    lui $v0, %hi(saucer_course_parts)
    addiu $v0, $v0, %lo(saucer_course_parts)
    addu $v1, $v1, $v0
    lh $v0, 0x0($v1)
    lw $v1, 0x8($v1)
    nop
    addu $v0, $v0, $v1
    lbu $v1, -0x1($v0)
    j .L800A4298
     sll $v0, $v1, 3
.L800A4278:
    lw $v0, 0x38($a0)
    nop
    lw $v0, 0x8($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    nop
    sll $v0, $v1, 3
.L800A4298:
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800B87D0)
    addiu $v1, $v1, %lo(D_800B87D0)
    addu $v1, $v0, $v1
.L800A42BC:
    addiu $a2, $a0, 0xA4
    ori $a1, $zero, 0x6
    addiu $a3, $zero, -0x1
.L800A42C8:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, -0x1
    sw $v0, 0x0($a2)
    bne $a1, $a3, .L800A42C8
     addiu $a2, $a2, 0x4
    ori $a1, $zero, 0x29
    lw $v0, 0x3C($a0)
    addiu $a3, $zero, -0x1
    addiu $v1, $v0, 0x1AC
.L800A42F0:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, -0x1
    sw $v0, 0x0($a2)
    bne $a1, $a3, .L800A42F0
     addiu $a2, $a2, 0x4
    lw $v0, 0x3C($a0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A4328
     nop
    jal WidenForkRow
     nop
.L800A4328:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A4338 WidenForkRow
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
.L800A4350:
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
    bne $v0, $zero, .L800A4350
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

# @routine snobo2 800A47D0 UpdatePieceActors
# WHAT IT DOES: Moves the living things on the pieces drawn in this frame.
# HOW: Hands the number of each piece within the whole course to their routine.
# Entry: the slope's values. Exit: nothing.
.section .text.UpdatePieceActors, "ax", @progbits
.globl UpdatePieceActors
UpdatePieceActors:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_drawn_pieces)
    addiu $s0, $s0, %lo(saucer_drawn_pieces)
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
    beq $v0, $v1, .L800A4850
     addiu $s2, $zero, -0x1
    lui $s3, %hi(saucer_part_first_pieces)
    addiu $s3, $s3, %lo(saucer_part_first_pieces)
.L800A4818:
    lh $v0, 0x0($s0)
    lh $a0, 0x2($s0)
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lh $v0, 0x0($v0)
    addiu $s0, $s0, 0x2C
    jal PlaceSlopePieceThings
     addu $a0, $v0, $a0
    addiu $v0, $s1, -0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s2, .L800A4818
     nop
.L800A4850:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
