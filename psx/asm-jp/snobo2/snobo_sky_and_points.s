# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A68FC DrawMatrixAxes
# WHAT IT DOES: Draws the three axes of a matrix as three lines, each in its own colour. Nothing is known to call it.
# HOW: The ends of the lines are in axis_ends, the colours in axis_colours.
# Entry: the matrix. Exit: three packets are linked in, before everything else.
.section .text.DrawMatrixAxes, "ax", @progbits
.globl DrawMatrixAxes
DrawMatrixAxes:
    addiu $sp, $sp, -0x10
    addu $t4, $a0, $zero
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
    addu $t4, $a0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lui $a3, %hi(saucer_packet)
    lw $a3, %lo(saucer_packet)($a3)
    lui $t0, %hi(axis_ends)
    addiu $t0, $t0, %lo(axis_ends)
    addiu $t3, $sp, 0x8
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t8, 0xFF00
    addu $t1, $zero, $zero
    addiu $a2, $t0, 0x4
    addiu $a1, $a3, 0xC
.L800A6974:
    ori $v0, $zero, 0x3
    sb $v0, -0x9($a1)
    ori $v0, $zero, 0x40
    sb $v0, -0x5($a1)
    lui $at, %hi(axis_colours)
    addu $at, $at, $t1
    lbu $v0, %lo(axis_colours)($at)
    nop
    sb $v0, -0x8($a1)
    lui $at, %hi(D_800B84F5)
    addu $at, $at, $t1
    lbu $v0, %lo(D_800B84F5)($at)
    nop
    sb $v0, -0x7($a1)
    lui $at, %hi(D_800B84F6)
    addu $at, $at, $t1
    lbu $v0, %lo(D_800B84F6)($at)
    nop
    sb $v0, -0x6($a1)
    lhu $v0, 0x0($t0)
    nop
    sh $v0, 0x0($sp)
    lhu $v0, -0x2($a2)
    addiu $t0, $t0, 0x8
    sh $v0, 0x2($sp)
    lhu $v0, 0x0($a2)
    addiu $a2, $a2, 0x8
    sh $v0, 0x4($sp)
    addu $t4, $sp, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    addu $t4, $t3, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lhu $v0, 0x0($t0)
    nop
    sh $v0, 0x0($sp)
    lhu $v0, -0x2($a2)
    addiu $t0, $t0, 0x8
    sh $v0, 0x2($sp)
    lhu $v0, 0x0($a2)
    addiu $a2, $a2, 0x8
    sh $v0, 0x4($sp)
    addu $t4, $sp, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $a1, $zero
    swc2 $14, 0x0($t4)
    addu $t4, $t3, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x10
    lui $a0, %hi(saucer_order_table)
    lw $a0, %lo(saucer_order_table)($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t8
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t2
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t8
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $t1, 0xC
    bne $v0, $zero, .L800A6974
     addiu $a3, $a3, 0x10
    lui $at, %hi(saucer_packet)
    sw $a3, %lo(saucer_packet)($at)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo2 800A6AD4 DrawMarkedTriangle
# WHAT IT DOES: Draws a triangle of the piece the rider is on, in three pale colours. Nothing is known to
#               call it.
# HOW: The piece's matrix is made as for drawing the slope.
# Entry: the fast RAM, the three corners. Exit: the packet is linked in near the front.
.section .text.DrawMarkedTriangle, "ax", @progbits
.globl DrawMarkedTriangle
DrawMarkedTriangle:
    lui $v0, %hi(saucer_piece_in_part)
    lh $v0, %lo(saucer_piece_in_part)($v0)
    lui $a3, %hi(saucer_course_part)
    lw $a3, %lo(saucer_course_part)($a3)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sw $v0, 0x0($a0)
    lw $v1, 0x18($a3)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x48($a0)
    lw $v0, 0x0($a0)
    sh $zero, 0x42($a0)
    sh $zero, 0x46($a0)
    sh $zero, 0x4A($a0)
    sh $zero, 0x4E($a0)
    sh $v1, 0x44($a0)
    subu $v1, $zero, $v1
    sh $v1, 0x4C($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sh $a2, 0x40($a0)
    sh $a2, 0x50($a0)
    lw $v0, 0x1C($a3)
    lui $a2, %hi(saucer_piece_origin)
    lw $a2, %lo(saucer_piece_origin)($a2)
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    subu $v0, $v0, $a2
    sw $v0, 0x54($a0)
    lw $v0, 0x4($v1)
    lui $a2, %hi(D_80106A34)
    lw $a2, %lo(D_80106A34)($a2)
    nop
    subu $v0, $v0, $a2
    sw $v0, 0x58($a0)
    lw $v0, 0x8($v1)
    lui $v1, %hi(D_80106A38)
    lw $v1, %lo(D_80106A38)($v1)
    lui $t0, %hi(saucer_view)
    addiu $t0, $t0, %lo(saucer_view)
    subu $v0, $v0, $v1
    addiu $v1, $a0, 0x40
    sw $v0, 0x5C($a0)
    addu $t4, $t0, $zero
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
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a0, 0x42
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a0, 0x44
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $a0, $a0, 0x54
    addu $t4, $a0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a0, $zero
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
    lui $a2, 0x30F0
    ori $a2, $a2, 0x8080
    lui $a0, 0x80
    ori $a0, $a0, 0xF080
    lui $v1, 0x80
    ori $v1, $v1, 0x80F0
    lui $s0, %hi(saucer_packet)
    lw $s0, %lo(saucer_packet)($s0)
    lui $v0, 0x600
    sw $v0, 0x0($s0)
    sw $a2, 0x4($s0)
    sw $a0, 0xC($s0)
    sw $v1, 0x14($s0)
    addu $t4, $a1, $zero
    addiu $v0, $a1, 0x8
    addu $t5, $v0, $zero
    addiu $a1, $a1, 0x10
    addu $t6, $a1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $a0, %hi(saucer_order_table)
    lw $a0, %lo(saucer_order_table)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4
    addiu $s0, $s0, 0x1C
    lui $at, %hi(saucer_packet)
    sw $s0, %lo(saucer_packet)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A70A0 ShadeSnowboardScreen
# WHAT IT DOES: Lays a grey over the whole picture that is added to it, which makes it lighter.
# HOW: The grey is put into all three colours of a box of 320 by 240 pixels that mixes with what lies below. The
#      packet that sets the mixing to adding is linked in after it and so is drawn before it; its bits depend on the
#      graphics chip.
# Entry: the grey, the place in the ordering table. Exit: the box and the packet with its mode are linked in.
.section .text.ShadeSnowboardScreen, "ax", @progbits
.globl ShadeSnowboardScreen
ShadeSnowboardScreen:
    addiu $sp, $sp, -0x28
    addu $a2, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sll $v0, $a2, 16
    sll $v1, $a2, 8
    or $v0, $v0, $v1
    or $a2, $a2, $v0
    lui $a3, 0xFF88
    ori $a3, $a3, 0xFF60
    lui $v1, 0xF0
    ori $v1, $v1, 0x140
    addu $a0, $s1, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(saucer_packet)
    lw $s0, %lo(saucer_packet)($s0)
    lui $v0, 0x300
    sw $ra, 0x20($sp)
    addu $a1, $s0, $zero
    sw $v0, 0x0($s0)
    lui $v0, 0x6200
    or $a2, $a2, $v0
    sw $a2, 0x4($s0)
    sw $a3, 0x8($s0)
    jal AddPrim
     sw $v1, 0xC($s0)
    jal GetGraphType
     addiu $s0, $s0, 0x10
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A7134
     ori $a3, $zero, 0x80
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A7134
     ori $a3, $zero, 0x20
    ori $a3, $zero, 0x80
.L800A7134:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $v0, $s0, 0xC
    lui $at, %hi(saucer_packet)
    sw $v0, %lo(saucer_packet)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A7178 FillSnowboardScreen
# WHAT IT DOES: Fills the whole picture with a colour.
# HOW: It is one box of 320 by 240 pixels, which covers what lies below. Of the colour only the lower three bytes are
#      used.
# Entry: the colour, the place in the ordering table. Exit: the box is linked in.
.section .text.FillSnowboardScreen, "ax", @progbits
.globl FillSnowboardScreen
FillSnowboardScreen:
    addiu $sp, $sp, -0x18
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a3, 0xFF88
    ori $a3, $a3, 0xFF60
    lui $a2, 0xF0
    ori $a2, $a2, 0x140
    lui $v0, 0x300
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_packet)
    lw $s0, %lo(saucer_packet)($s0)
    and $a0, $a0, $v1
    sw $ra, 0x14($sp)
    sw $v0, 0x0($s0)
    lui $v0, 0x6100
    or $a0, $a0, $v0
    sw $a0, 0x4($s0)
    addu $a0, $a1, $zero
    addu $a1, $s0, $zero
    sw $a3, 0x8($s0)
    jal AddPrim
     sw $a2, 0xC($s0)
    addiu $s0, $s0, 0x10
    lui $at, %hi(saucer_packet)
    sw $s0, %lo(saucer_packet)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
