# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A5964 DrawMatrixAxes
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
    lui $a3, %hi(snowboard_packet)
    lw $a3, %lo(snowboard_packet)($a3)
    lui $t0, %hi(axis_ends)
    addiu $t0, $t0, %lo(axis_ends)
    addiu $t3, $sp, 0x8
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t8, 0xFF00
    addu $t1, $zero, $zero
    addiu $a2, $t0, 0x4
    addiu $a1, $a3, 0xC
.L800A59DC:
    ori $v0, $zero, 0x3
    sb $v0, -0x9($a1)
    ori $v0, $zero, 0x40
    sb $v0, -0x5($a1)
    lui $at, %hi(axis_colours)
    addu $at, $at, $t1
    lbu $v0, %lo(axis_colours)($at)
    nop
    sb $v0, -0x8($a1)
    lui $at, %hi(D_800BFFE9)
    addu $at, $at, $t1
    lbu $v0, %lo(D_800BFFE9)($at)
    nop
    sb $v0, -0x7($a1)
    lui $at, %hi(D_800BFFEA)
    addu $at, $at, $t1
    lbu $v0, %lo(D_800BFFEA)($at)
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
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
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
    bne $v0, $zero, .L800A59DC
     addiu $a3, $a3, 0x10
    lui $at, %hi(snowboard_packet)
    sw $a3, %lo(snowboard_packet)($at)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo 800A5B3C DrawMarkedTriangle
# WHAT IT DOES: Draws a triangle of the piece the rider is on, in three pale colours. Nothing is known to
#               call it.
# HOW: The piece's matrix is made as for drawing the slope.
# Entry: the fast RAM, the three corners. Exit: the packet is linked in near the front.
.section .text.DrawMarkedTriangle, "ax", @progbits
.globl DrawMarkedTriangle
DrawMarkedTriangle:
    lui $v0, %hi(piece_in_part)
    lh $v0, %lo(piece_in_part)($v0)
    lui $a3, %hi(course_part)
    lw $a3, %lo(course_part)($a3)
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
    lui $a2, %hi(piece_origin)
    lw $a2, %lo(piece_origin)($a2)
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    subu $v0, $v0, $a2
    sw $v0, 0x54($a0)
    lw $v0, 0x4($v1)
    lui $a2, %hi(D_80102850)
    lw $a2, %lo(D_80102850)($a2)
    nop
    subu $v0, $v0, $a2
    sw $v0, 0x58($a0)
    lw $v0, 0x8($v1)
    lui $v1, %hi(D_80102854)
    lw $v1, %lo(D_80102854)($v1)
    lui $t0, %hi(snowboard_view)
    addiu $t0, $t0, %lo(snowboard_view)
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
    lui $s0, %hi(snowboard_packet)
    lw $s0, %lo(snowboard_packet)($s0)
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
    lui $a0, %hi(snowboard_order_table)
    lw $a0, %lo(snowboard_order_table)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4
    addiu $s0, $s0, 0x1C
    lui $at, %hi(snowboard_packet)
    sw $s0, %lo(snowboard_packet)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A5E80 DrawSnowboardSky
# WHAT IT DOES: Draws the sky.
# HOW: On a piece with flag 2, in a cave, it is one box in a dark colour. Elsewhere it is a row of pictures 64 wide,
#      which moves with the camera's turn: the picture is 1024 wide over four pages. Below come two bands that go
#      from one colour to another. Everything goes behind the slope.
# Entry: the camera's turns. Exit: the packets are linked in.
.section .text.DrawSnowboardSky, "ax", @progbits
.globl DrawSnowboardSky
DrawSnowboardSky:
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x18($sp)
    lui $s0, %hi(snowboard_packet)
    lw $s0, %lo(snowboard_packet)($s0)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lw $v0, 0xC($v0)
    lui $a3, %hi(snowboard_order_table)
    lw $a3, %lo(snowboard_order_table)($a3)
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A5F5C
     addiu $s3, $a3, 0x3FFC
    lui $a2, 0x6006
    ori $a2, $a2, 0x203C
    lui $a1, 0xFF88
    ori $a1, $a1, 0xFF60
    lui $v1, 0xF0
    ori $v1, $v1, 0x140
    lui $a0, 0xFF
    lui $v0, 0x300
    sw $v0, 0x0($s0)
    sw $v1, 0xC($s0)
    lw $v1, 0x0($s0)
    ori $a0, $a0, 0xFFFF
    sw $a1, 0x8($s0)
    lui $a1, 0xFF00
    sw $a2, 0x4($s0)
    lw $v0, 0x3FFC($a3)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    addiu $v1, $s0, 0x10
    lw $v0, 0x3FFC($a3)
    and $a0, $s0, $a0
    lui $at, %hi(snowboard_packet)
    sw $v1, %lo(snowboard_packet)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    j .L800A61B8
     sw $v0, 0x3FFC($a3)
.L800A5F5C:
    lui $v0, %hi(rider_camera)
    lh $v0, %lo(rider_camera)($v0)
    nop
    addu $s2, $v0, $zero
    slti $v0, $v0, 0x800
    bne $v0, $zero, .L800A5F7C
     lui $s4, 0xFF
    ori $s2, $s2, 0xF000
.L800A5F7C:
    sll $v0, $s2, 16
    sra $v0, $v0, 18
    subu $v0, $zero, $v0
    addiu $fp, $v0, -0x40
    ori $s4, $s4, 0xFFFF
    lui $s7, 0xFF00
    lui $v1, %hi(D_800FFAF6)
    lhu $v1, %lo(D_800FFAF6)($v1)
    addiu $s1, $s0, 0x4
    ori $v0, $zero, 0x400
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    subu $v0, $v0, $v1
    andi $v1, $v0, 0x3FF
    andi $s6, $v1, 0xC0
    srl $s5, $v1, 8
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0xA0
    subu $s2, $zero, $v0
    lui $a0, 0x60
.L800A5FCC:
    ori $a0, $a0, 0x40
    lui $v0, 0x400
    sw $v0, 0x0($s0)
    lui $v0, 0x6500
    sw $v0, 0x0($s1)
    sll $v0, $fp, 16
    andi $v1, $s2, 0xFFFF
    or $v0, $v0, $v1
    sw $v0, 0x4($s1)
    andi $v0, $s6, 0xFF
    lui $v1, 0x7800
    or $v0, $v0, $v1
    sw $v0, 0x8($s1)
    sw $a0, 0xC($s1)
    addiu $s1, $s1, 0x14
    lw $v1, 0x0($s0)
    lw $v0, 0x0($s3)
    and $v1, $v1, $s7
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    and $v1, $s0, $s4
    lw $v0, 0x0($s3)
    addiu $s0, $s0, 0x14
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
    ori $v0, $zero, 0x1
    jal GetGraphType
     sb $v0, -0x1($s1)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A6064
     lui $v1, 0xE100
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A606C
     lui $v1, 0xE100
.L800A6064:
    j .L800A6070
     ori $v1, $v1, 0x800
.L800A606C:
    ori $v1, $v1, 0x200
.L800A6070:
    addiu $v0, $s5, 0x5
    or $v0, $v0, $v1
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x8
    addiu $a0, $s2, 0x40
    addu $s2, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0xA0
    lw $v1, 0x0($s0)
    lw $v0, 0x0($s3)
    and $v1, $v1, $s7
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    and $v1, $s0, $s4
    lw $v0, 0x0($s3)
    addiu $s0, $s0, 0x8
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    beq $a0, $zero, .L800A60E4
     sw $v0, 0x0($s3)
    addiu $s6, $s6, 0x40
    andi $v0, $s6, 0xFF
    bne $v0, $zero, .L800A5FCC
     lui $a0, 0x60
    addiu $v0, $s5, 0x1
    j .L800A5FCC
     andi $s5, $v0, 0x3
.L800A60E4:
    addiu $fp, $fp, 0x60
    lui $a2, %hi(sky_bands)
    addiu $a2, $a2, %lo(sky_bands)
    ori $t0, $zero, 0x1
    lui $t2, 0x800
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t1, 0xFF00
    addiu $a1, $a2, 0x2
    addiu $a0, $s0, 0x20
.L800A610C:
    sw $t2, 0x0($s0)
    lw $v0, 0x2($a1)
    nop
    sw $v0, -0x14($a0)
    sw $v0, -0x1C($a0)
    lw $v0, 0x6($a1)
    addiu $t0, $t0, -0x1
    sw $v0, -0x4($a0)
    sw $v0, -0xC($a0)
    lh $v1, 0x0($a2)
    addiu $a2, $a2, 0xC
    addu $v1, $fp, $v1
    sll $v1, $v1, 16
    ori $v0, $v1, 0xFF60
    sw $v0, -0x18($a0)
    ori $v0, $v1, 0xA0
    sw $v0, -0x10($a0)
    lh $v0, 0x0($a1)
    addiu $a1, $a1, 0xC
    sll $v0, $v0, 16
    addu $v1, $v1, $v0
    ori $v0, $v1, 0xFF60
    ori $v1, $v1, 0xA0
    sw $v0, -0x8($a0)
    sw $v1, 0x0($a0)
    addiu $a0, $a0, 0x24
    lw $v1, 0x0($s0)
    lw $v0, 0x0($s3)
    and $v1, $v1, $t1
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    and $v1, $s0, $a3
    lw $v0, 0x0($s3)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
    addiu $v0, $zero, -0x1
    bne $t0, $v0, .L800A610C
     addiu $s0, $s0, 0x24
    lui $at, %hi(snowboard_packet)
    sw $s0, %lo(snowboard_packet)($at)
.L800A61B8:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine snobo 800A61EC ShadeSnowboardScreen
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
    lui $s0, %hi(snowboard_packet)
    lw $s0, %lo(snowboard_packet)($s0)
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
    beq $v0, $v1, .L800A6280
     ori $a3, $zero, 0x80
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A6280
     ori $a3, $zero, 0x20
    ori $a3, $zero, 0x80
.L800A6280:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $v0, $s0, 0xC
    lui $at, %hi(snowboard_packet)
    sw $v0, %lo(snowboard_packet)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A62C4 FillSnowboardScreen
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
    lui $s0, %hi(snowboard_packet)
    lw $s0, %lo(snowboard_packet)($s0)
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
    lui $at, %hi(snowboard_packet)
    sw $s0, %lo(snowboard_packet)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A633C CheckRacePoints
# WHAT IT DOES: Counts the points once, when the rider gets to piece 278 of the course.
# HOW: The counting sets a mark, and with the mark set it is not done again. The start of a race clears the mark.
# Entry: nothing. Exit: the points are in the globals.
.section .text.CheckRacePoints, "ax", @progbits
.globl CheckRacePoints
CheckRacePoints:
    lui $v0, %hi(are_points_counted)
    lh $v0, %lo(are_points_counted)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800A636C
     sw $ra, 0x10($sp)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    ori $v0, $zero, 0x116
    bne $v1, $v0, .L800A636C
     nop
    jal CountRacePoints
     nop
.L800A636C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A637C CountRacePoints
# WHAT IT DOES: Works out the points of a race.
# HOW: 30 for a race without a mistake, one less for each. 30 for a time of two minutes, one less for every two
#      seconds more. One for each balloon, up to 40. The time holds a digit in every four bits; its ten minutes
#      are counted as 3600 seconds each.
# Entry: the race's counts. Exit: the four values mistake_points to total_points.
.section .text.CountRacePoints, "ax", @progbits
.globl CountRacePoints
CountRacePoints:
    lui $v0, %hi(mistake_count)
    lh $v0, %lo(mistake_count)($v0)
    ori $a2, $zero, 0x1E
    subu $a0, $a2, $v0
    bgez $a0, .L800A6398
     nop
    addu $a0, $zero, $zero
.L800A6398:
    lui $a1, %hi(race_time)
    lw $a1, %lo(race_time)($a1)
    lui $at, %hi(mistake_points)
    sh $a0, %lo(mistake_points)($at)
    srl $a0, $a1, 16
    andi $a0, $a0, 0xF
    srl $v1, $a1, 20
    andi $v1, $v1, 0xF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
    srl $v1, $a1, 24
    andi $v1, $v1, 0xF
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    srl $a1, $a1, 28
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x78
    sra $a0, $a0, 1
    subu $a0, $a2, $a0
    slti $v0, $a0, 0x1F
    bne $v0, $zero, .L800A641C
     nop
    j .L800A6428
     ori $a0, $zero, 0x1E
.L800A641C:
    bgez $a0, .L800A6428
     nop
    addu $a0, $zero, $zero
.L800A6428:
    lui $a1, %hi(balloon_count)
    lh $a1, %lo(balloon_count)($a1)
    lui $at, %hi(time_points)
    sh $a0, %lo(time_points)($at)
    slti $v0, $a1, 0x29
    bne $v0, $zero, .L800A6448
     ori $v1, $zero, 0x1
    ori $a1, $zero, 0x28
.L800A6448:
    lui $v0, %hi(mistake_points)
    lhu $v0, %lo(mistake_points)($v0)
    lui $at, %hi(balloon_points)
    sh $a1, %lo(balloon_points)($at)
    lui $at, %hi(are_points_counted)
    sh $v1, %lo(are_points_counted)($at)
    lui $at, %hi(are_points_counted_copy)
    sh $v1, %lo(are_points_counted_copy)($at)
    addu $v0, $v0, $a0
    addu $v0, $v0, $a1
    lui $at, %hi(total_points)
    sh $v0, %lo(total_points)($at)
    jr $ra
     nop
