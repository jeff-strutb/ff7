# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A32C8 DrawSlope
# WHAT IT DOES: Draws the slope: some pieces, beginning behind the rider, and the things that stand on them.
# HOW: Goes back into the part before when the first piece lies there. After a piece of kind 3 the way parts: it
#      follows the next part to the end of the count, then comes back for the other one, with the count kept at the
#      parting. A piece takes its first row from the last row of the piece before it, or from the halved last row
#      of a parting.
#      Flat triangles are used in the race against the clock, when the pause was told so.
# Entry: how many pieces behind the rider it begins, how many follow the first.
# Exit: the packets are linked in, saucer_drawn_pieces lists the pieces, saucer_slope_things the things.
.section .text.DrawSlope, "ax", @progbits
.globl DrawSlope
DrawSlope:
    lui $v0, %hi(saucer_is_race_against_clock)
    lbu $v0, %lo(saucer_is_race_against_clock)($v0)
    lui $v1, %hi(saucer_is_slope_flat)
    lbu $v1, %lo(saucer_is_slope_flat)($v1)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_1F8003A0)
    sw $ra, 0x14($sp)
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    and $v0, $v0, $v1
    sb $v0, %lo(D_1F800000)($s0)
    lui $t0, %hi(saucer_view)
    addiu $t0, $t0, %lo(saucer_view)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x84
    lw $v0, 0x0($t0)
    lw $a2, 0x4($t0)
    sw $v0, 0x0($a3)
    sw $a2, 0x4($a3)
    lw $v0, 0x8($t0)
    lw $a2, 0xC($t0)
    sw $v0, 0x8($a3)
    sw $a2, 0xC($a3)
    lw $v0, 0x10($t0)
    lw $a2, 0x14($t0)
    sw $v0, 0x10($a3)
    sw $a2, 0x14($a3)
    lw $v0, 0x18($t0)
    lw $a2, 0x1C($t0)
    sw $v0, 0x18($a3)
    sw $a2, 0x1C($a3)
    lui $v1, %hi(saucer_piece_in_part)
    lhu $v1, %lo(saucer_piece_in_part)($v1)
    lui $v0, %hi(saucer_course_part_number)
    lhu $v0, %lo(saucer_course_part_number)($v0)
    lui $a2, %hi(saucer_packet)
    lw $a2, %lo(saucer_packet)($a2)
    lui $a3, %hi(saucer_piece_origin)
    lw $a3, %lo(saucer_piece_origin)($a3)
    lui $t0, %hi(D_80106A64)
    lw $t0, %lo(D_80106A64)($t0)
    lui $t1, %hi(D_80106A68)
    lw $t1, %lo(D_80106A68)($t1)
    lui $at, %hi(D_1F80002E)
    sh $a1, %lo(D_1F80002E)($at)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    subu $t4, $v1, $a0
    addu $t2, $v0, $zero
    lui $a0, %hi(saucer_order_table)
    lw $a0, %lo(saucer_order_table)($a0)
    sll $v0, $t4, 16
    lui $at, %hi(D_1F800032)
    sh $t2, %lo(D_1F800032)($at)
    lui $at, %hi(D_1F800034)
    sh $v1, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F8003A0)
    sw $a2, %lo(D_1F8003A0)($at)
    lui $at, %hi(D_1F800018)
    sw $a3, %lo(D_1F800018)($at)
    lui $at, %hi(D_1F80001C)
    sw $t0, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800020)
    sw $t1, %lo(D_1F800020)($at)
    lui $at, %hi(D_1F80039C)
    sw $a0, %lo(D_1F80039C)($at)
    bgez $v0, .L800A342C
     addu $t3, $t4, $zero
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    nop
    lbu $a0, 0x3($v0)
    ori $v0, $zero, 0xFF
    addu $v1, $a0, $zero
    bne $v1, $v0, .L800A3404
     sll $v0, $v1, 5
    j .L800A342C
     addu $t3, $zero, $zero
.L800A3404:
    lui $at, %hi(saucer_course_parts)
    addu $at, $at, $v0
    lhu $v0, %lo(saucer_course_parts)($at)
    nop
    addu $v0, $t4, $v0
    addu $t3, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800A342C
     addu $t2, $a0, $zero
    addu $t3, $zero, $zero
.L800A342C:
    addu $a0, $s0, $zero
    sll $a1, $t2, 16
    sra $a1, $a1, 11
    lui $v0, %hi(saucer_course_parts)
    addiu $v0, $v0, %lo(saucer_course_parts)
    sh $t3, %lo(D_1F800024)($s0)
    lhu $v1, %lo(D_1F800024)($s0)
    addu $a1, $a1, $v0
    sh $t2, %lo(D_1F800026)($s0)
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
.L800A3480:
    jal DrawSlopePiece
     addu $a0, $s0, $zero
    jal NoteDrawnPiece
     addu $a0, $s0, $zero
    lhu $v0, %lo(D_1F80002E)($s0)
    sb $zero, %lo(D_1F800003)($s0)
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    blez $v0, .L800A35CC
     sh $v1, %lo(D_1F80002E)($s0)
.L800A34A8:
    lw $v0, %lo(D_1F80003C)($s0)
    nop
    lh $v1, 0x0($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A3524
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
    lui $v1, %hi(saucer_course_parts)
    addiu $v1, $v1, %lo(saucer_course_parts)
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
    j .L800A3564
     sw $v1, %lo(D_1F800040)($s0)
.L800A3524:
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
    beq $v0, $zero, .L800A35CC
     nop
    lw $v0, %lo(D_1F800040)($s0)
    sb $zero, %lo(D_1F800002)($s0)
    addiu $v0, $v0, 0xC
    sw $v0, %lo(D_1F800040)($s0)
.L800A3564:
    jal SetSlopePiece
     addu $a0, $s0, $zero
    lbu $v0, %lo(D_1F800002)($s0)
    nop
    beq $v0, $zero, .L800A358C
     addiu $a1, $s0, %lo(D_1F800268)
    addu $a0, $s0, $zero
    addiu $a2, $s0, %lo(D_1F800368)
    j .L800A359C
     addiu $a3, $s0, %lo(D_1F800168)
.L800A358C:
    addu $a0, $s0, $zero
    addiu $a1, $s0, %lo(D_1F800244)
    addiu $a2, $s0, %lo(D_1F800344)
    addiu $a3, $s0, %lo(D_1F80014C)
.L800A359C:
    jal ProjectNextPiece
     nop
    jal DrawSlopePiece
     addu $a0, $s0, $zero
    jal NoteDrawnPiece
     addu $a0, $s0, $zero
    lhu $v1, %lo(D_1F80002E)($s0)
    nop
    addiu $v0, $v1, -0x1
    sll $v1, $v1, 16
    bgtz $v1, .L800A34A8
     sh $v0, %lo(D_1F80002E)($s0)
.L800A35CC:
    lhu $v0, %lo(D_1F800028)($s0)
    nop
    beq $v0, $zero, .L800A363C
     addu $a0, $s0, $zero
    sh $v0, %lo(D_1F800026)($s0)
    lhu $v0, %lo(D_1F800026)($s0)
    lui $v1, %hi(saucer_course_parts)
    addiu $v1, $v1, %lo(saucer_course_parts)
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
    beq $v0, $zero, .L800A3480
     nop
.L800A363C:
    lw $v0, %lo(D_1F8003A0)($s0)
    lui $at, %hi(saucer_packet)
    sw $v0, %lo(saucer_packet)($at)
    jal PlaceSlopeThings
     addu $a0, $s0, $zero
    jal UpdatePieceActors
     addu $a0, $s0, $zero
    jal MoveSlopeActors
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A3AE4 DrawSlopePiece
# WHAT IT DOES: Draws the triangles of a piece.
# HOW: There are three ways. A piece whose last row is nearer than 0x1000 is drawn in its 72 shaded triangles, one
#      further away in 36 shaded squares. With the flat way each square is two triangles in one of the part's two
#      colours, by turns. What shows its back or lies outside the depths 1 to 0xFFF is left out. The deepest
#      corner gives the place in the ordering table.
# Entry: the slope's values with corners, depths and colours. Exit: the packets are linked in.
.section .text.DrawSlopePiece, "ax", @progbits
.globl DrawSlopePiece
DrawSlopePiece:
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
    bne $v0, $zero, .L800A3E9C
     addu $t2, $zero, $zero
    lw $v0, 0x350($a2)
    nop
    sltiu $v0, $v0, 0x1000
    beq $v0, $zero, .L800A3CC4
     ori $s1, $zero, 0x47
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s2, 0xFF00
    lw $v0, 0x3C($a2)
    lw $t2, 0x3A0($a2)
    addiu $t3, $v0, 0x254
    addiu $a3, $t2, 0x18
.L800A3B48:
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
    bltz $v0, .L800A3CAC
     nop
    lw $a0, 0x29C($t0)
    lw $a1, 0x29C($v1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A3BF0
     nop
    addu $a0, $a1, $zero
.L800A3BF0:
    lw $a1, 0x29C($t1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A3C0C
     sra $a0, $a0, 2
    addu $a0, $a1, $zero
    sra $a0, $a0, 2
.L800A3C0C:
    addiu $v0, $a0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A3CAC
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
.L800A3CAC:
    addiu $s1, $s1, -0x1
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L800A3B48
     nop
    j .L800A4158
     sw $t2, 0x3A0($a2)
.L800A3CC4:
    lw $t8, 0x3A0($a2)
    addu $t1, $zero, $zero
    addu $t9, $zero, $zero
    lui $s2, 0x800
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s1, 0xFF00
    addiu $a3, $t8, 0x20
    addiu $v1, $t1, 0x1
.L800A3CE8:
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
    bltz $v0, .L800A3E70
     nop
    lw $a0, 0x29C($t2)
    lw $a1, 0x29C($v1)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A3D7C
     nop
    addu $a0, $a1, $zero
.L800A3D7C:
    lw $a1, 0x29C($t3)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A3D94
     sll $v0, $t0, 2
    addu $a0, $a1, $zero
.L800A3D94:
    addu $t0, $v0, $a2
    lw $a1, 0x29C($t0)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800A3DB4
     sra $a0, $a0, 2
    addu $a0, $a1, $zero
    sra $a0, $a0, 2
.L800A3DB4:
    addiu $v0, $a0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A3E70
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
.L800A3E70:
    addiu $t9, $t9, 0x1
    slti $v0, $t9, 0x6
    bne $v0, $zero, .L800A3E88
     addiu $t1, $t1, 0x1
    addu $t9, $zero, $zero
    addiu $t1, $t1, 0x1
.L800A3E88:
    slti $v0, $t1, 0x29
    bne $v0, $zero, .L800A3CE8
     addiu $v1, $t1, 0x1
    j .L800A4158
     sw $t8, 0x3A0($a2)
.L800A3E9C:
    addiu $s4, $a2, 0x14
    lui $s5, 0x400
    lui $t9, 0xFF
    ori $t9, $t9, 0xFFFF
    lui $s3, 0xFF00
    lh $v0, 0x26($a2)
    addu $s2, $a2, $zero
    sh $zero, 0x4($a2)
    sll $v0, $v0, 3
    lui $at, %hi(saucer_flat_slope_colours)
    addu $at, $at, $v0
    lw $v1, %lo(saucer_flat_slope_colours)($at)
    lh $v0, 0x26($a2)
    lw $t0, 0x3A0($a2)
    sll $v0, $v0, 3
    sw $v1, 0xC($a2)
    lui $at, %hi(D_800B844C)
    addu $at, $at, $v0
    lw $v0, %lo(D_800B844C)($at)
    addiu $a3, $t0, 0x10
    sw $v0, 0x10($a2)
.L800A3EF0:
    lhu $v0, 0x4($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L800A3F1C
     addiu $v0, $t2, 0x1
    j .L800A4144
     sh $zero, 0x4($a2)
.L800A3F1C:
    addiu $a0, $t2, 0x7
    sll $v0, $v0, 2
    addu $t8, $v0, $a2
    lw $a1, 0x29C($s2)
    lw $v1, 0x29C($t8)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A3F44
     addiu $t1, $t2, 0x8
    addu $a1, $v1, $zero
.L800A3F44:
    sll $v0, $a0, 2
    addu $t3, $v0, $a2
    lw $v1, 0x29C($t3)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A3F64
     sll $v0, $t1, 2
    addu $a1, $v1, $zero
.L800A3F64:
    addu $t1, $v0, $a2
    lw $v1, 0x29C($t1)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800A3F84
     sra $a1, $a1, 2
    addu $a1, $v1, $zero
    sra $a1, $a1, 2
.L800A3F84:
    addiu $v0, $a1, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A4144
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
    blez $v0, .L800A4070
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
.L800A4070:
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
    blez $v0, .L800A4144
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
.L800A4144:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x2A
    bne $v0, $zero, .L800A3EF0
     addiu $s2, $s2, 0x4
    sw $t0, 0x3A0($a2)
.L800A4158:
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

# @routine snobo2 800A4494 PlaceSlopeThings
# WHAT IT DOES: Lists the things that stand on the pieces drawn in this frame.
# HOW: A piece has up to four of them, a number each in one word: the first gets the piece's matrix, the others stand
#      where it stands. A piece without any gets model 175 at six of its corners.
# Entry: the slope's values. Exit: saucer_slope_things and its count saucer_slope_thing_count.
.section .text.PlaceSlopeThings, "ax", @progbits
.globl PlaceSlopeThings
PlaceSlopeThings:
    addiu $sp, $sp, -0x8
    addu $t0, $a0, $zero
    lui $t8, %hi(saucer_drawn_pieces)
    addiu $t8, $t8, %lo(saucer_drawn_pieces)
    sw $s1, 0x4($sp)
    sw $s0, 0x0($sp)
    lh $t3, 0x36($t0)
    addiu $v0, $zero, -0x1
    addiu $t3, $t3, -0x1
    beq $t3, $v0, .L800A47BC
     ori $s0, $zero, 0x2
    lui $t9, %hi(saucer_slope_things)
    addiu $t9, $t9, %lo(saucer_slope_things)
    lui $s1, %hi(saucer_edge_thing_corners)
    addiu $s1, $s1, %lo(saucer_edge_thing_corners)
    addiu $t2, $t8, 0x8
.L800A44D4:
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
    lui $at, %hi(D_800C8260)
    addu $at, $at, $v1
    lw $v1, %lo(D_800C8260)($at)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $t1, 0x0($v0)
    nop
    beq $t1, $zero, .L800A4628
     andi $a0, $t1, 0xFF
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    srl $t1, $t1, 8
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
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
    beq $t1, $zero, .L800A47A8
     sw $zero, 0x28($v0)
.L800A45D0:
    andi $a0, $t1, 0xFF
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    srl $t1, $t1, 8
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t9
    sh $s0, 0x20($v0)
    sh $a0, 0x22($v0)
    sw $zero, 0x24($v0)
    bne $t1, $zero, .L800A45D0
     sw $zero, 0x28($v0)
    j .L800A47AC
     addiu $t2, $t2, 0x2C
.L800A4628:
    addu $t1, $zero, $zero
    lw $v0, 0x58($t0)
    lw $v1, 0x5C($t0)
    lw $a0, 0x60($t0)
    addu $a3, $s1, $zero
    sw $v0, 0x78($t0)
    sw $v1, 0x7C($t0)
    sw $a0, 0x80($t0)
.L800A4648:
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
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    addu $v0, $v0, $a0
    sw $v0, 0x60($t0)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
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
    ori $v1, $zero, 0xAF
    sh $zero, 0x20($v0)
    sh $v1, 0x22($v0)
    sw $s0, 0x24($v0)
    sw $zero, 0x28($v0)
    slti $v0, $t1, 0x6
    bne $v0, $zero, .L800A4648
     addiu $a3, $a3, 0x2
.L800A47A8:
    addiu $t2, $t2, 0x2C
.L800A47AC:
    addiu $t3, $t3, -0x1
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800A44D4
     addiu $t8, $t8, 0x2C
.L800A47BC:
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop
