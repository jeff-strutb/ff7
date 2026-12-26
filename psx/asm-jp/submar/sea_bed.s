# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800AC2FC SeaBedDraw
# WHAT IT DOES: Draws the bed of the sea.
# HOW: The corners of the grid are 64 apart, with the usual height of the cells. The heights of the row before stay
#      in fast RAM. Each cell has a line along two of its sides. In the part around the point ahead of the player
#      two triangles fill it, whose corners take their colours from a table by their height. A triangle with a
#      corner out of range goes to the routine that cuts it. The triangles are half transparent once the stage ends.
# Entry: the camera's matrix is set; the cells. Exit: the packets in the order table; how much of the two lists of
#      packets was used.
.section .text.SeaBedDraw, "ax", @progbits
.globl SeaBedDraw
SeaBedDraw:
    addiu $sp, $sp, -0x28
    lui $a3, 0x1F80
    ori $a3, $a3, 0xC
    lui $a0, %hi(sub_draw_buffer)
    lh $a0, %lo(sub_draw_buffer)($a0)
    lui $a1, %hi(sea_bed_triangle_packets)
    addiu $a1, $a1, %lo(sea_bed_triangle_packets)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    lui $a0, %hi(sea_bed_line_packets)
    addiu $a0, $a0, %lo(sea_bed_line_packets)
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    sll $v0, $v1, 15
    addu $v0, $v0, $a0
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lui $v0, %hi(sub_order_tables)
    addiu $v0, $v0, %lo(sub_order_tables)
    sll $v1, $v1, 11
    addu $v1, $v1, $v0
    lui $v0, %hi(sea_bed_line_colour)
    lw $v0, %lo(sea_bed_line_colour)($v0)
    lui $a2, 0x3000
    sw $s0, 0x10($sp)
    lui $at, %hi(D_1F800040)
    sw $v1, %lo(D_1F800040)($at)
    lui $v1, 0x4A00
    or $v0, $v0, $v1
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(sub_sea_see_through)
    lw $v0, %lo(sub_sea_see_through)($v0)
    lui $s0, %hi(D_1F800048)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    beq $v0, $zero, .L800AC3C0
     sw $s1, 0x14($sp)
    lui $a2, 0x3200
.L800AC3C0:
    sw $a2, 0x0($a3)
    lui $v1, %hi(D_800AE95C)
    lh $v1, %lo(D_800AE95C)($v1)
    ori $v0, $zero, 0x7E0
    subu $v0, $v0, $v1
    bgez $v0, .L800AC3E0
     nop
    addiu $v0, $v0, 0x3F
.L800AC3E0:
    lui $a0, %hi(D_800AE958)
    lh $a0, %lo(D_800AE958)($a0)
    nop
    addiu $v1, $a0, 0x7E0
    bgez $v1, .L800AC3FC
     sra $a1, $v0, 6
    addiu $v1, $a0, 0x81F
.L800AC3FC:
    lui $a0, 0x1F80
    ori $a0, $a0, 0x4
    lui $v0, %hi(sea_first_row)
    lhu $v0, %lo(sea_first_row)($v0)
    nop
    addu $v0, $a1, $v0
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800AC434
     sra $a2, $v1, 6
    ori $v0, $zero, 0x3F
    sh $v0, 0x0($a0)
.L800AC434:
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L800AC448
     lui $v1, 0x1F80
    sh $zero, 0x0($a0)
.L800AC448:
    lui $v0, %hi(sea_last_row)
    lhu $v0, %lo(sea_last_row)($v0)
    ori $v1, $v1, 0x6
    addu $v0, $a1, $v0
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800AC474
     ori $v0, $zero, 0x3F
    sh $v0, 0x0($v1)
.L800AC474:
    lh $v0, 0x0($v1)
    nop
    bgez $v0, .L800AC488
     nop
    sh $zero, 0x0($v1)
.L800AC488:
    lui $v0, %hi(sea_first_column)
    lhu $v0, %lo(sea_first_column)($v0)
    nop
    addu $v0, $a2, $v0
    sh $v0, %lo(D_1F800000)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800AC4B4
     ori $v0, $zero, 0x40
    sh $v0, %lo(D_1F800000)($s0)
.L800AC4B4:
    lh $v0, %lo(D_1F800000)($s0)
    nop
    bgez $v0, .L800AC4C8
     lui $v1, 0x1F80
    sh $zero, %lo(D_1F800000)($s0)
.L800AC4C8:
    lui $v0, %hi(sea_last_column)
    lhu $v0, %lo(sea_last_column)($v0)
    ori $v1, $v1, 0x2
    addu $v0, $a2, $v0
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800AC4F4
     ori $v0, $zero, 0x40
    sh $v0, 0x0($v1)
.L800AC4F4:
    lhu $v0, %lo(D_1F800002)($s0)
    nop
    sll $v0, $v0, 16
    bgez $v0, .L800AC50C
     addu $a1, $zero, $zero
    sh $zero, %lo(D_1F800002)($s0)
.L800AC50C:
    lui $a0, %hi(sea_bed_colours)
    addiu $a0, $a0, %lo(sea_bed_colours)
    addu $v1, $s0, $zero
.L800AC518:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x70($v1)
    slti $v0, $a1, 0x11
    bne $v0, $zero, .L800AC518
     addiu $v1, $v1, 0x4
    addu $a1, $zero, $zero
    lui $a0, %hi(sea_cells)
    addiu $a0, $a0, %lo(sea_cells)
    addu $v1, $s0, $zero
.L800AC544:
    lhu $v0, 0xE($a0)
    addiu $a0, $a0, 0x10
    addiu $a1, $a1, 0x1
    sh $v0, 0x174($v1)
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L800AC544
     addiu $v1, $v1, 0x2
    lui $v0, %hi(sub_view_length)
    lw $v0, %lo(sub_view_length)($v0)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, %lo(D_1F800068)($s0)
    ori $s4, $zero, 0x1
    lui $s2, %hi(D_800B634C)
    addiu $s2, $s2, %lo(D_800B634C)
    ori $v0, $zero, 0x7E0
    sh $v0, %lo(D_1F8000B8)($s0)
    sh $v0, %lo(D_1F8000C4)($s0)
    ori $v0, $zero, 0x7A0
    sh $v0, %lo(D_1F8000D0)($s0)
    sh $v0, %lo(D_1F8000DC)($s0)
.L800AC5A0:
    addiu $s1, $s0, %lo(D_1F800176)
    ori $s3, $zero, 0x1
    lhu $v1, %lo(D_1F800174)($s0)
    lhu $a0, %lo(D_1F800176)($s0)
    addiu $v0, $zero, -0x7E0
    sh $v0, %lo(D_1F8000B4)($s0)
    sh $v0, %lo(D_1F8000CC)($s0)
    addiu $v0, $zero, -0x7A0
    sh $v0, %lo(D_1F8000C0)($s0)
    sh $v0, %lo(D_1F8000D8)($s0)
    sh $v1, %lo(D_1F8000B6)($s0)
    sh $a0, %lo(D_1F8000C2)($s0)
    lhu $v1, 0xE($s2)
    lhu $a0, 0x1E($s2)
    addiu $s2, $s2, 0x10
    sh $v1, %lo(D_1F8000CE)($s0)
    sh $v1, %lo(D_1F800174)($s0)
    sh $a0, %lo(D_1F8000DA)($s0)
    sh $a0, %lo(D_1F800176)($s0)
.L800AC5EC:
    lwc2 $0, %lo(D_1F8000B4)($s0)
    lwc2 $1, %lo(D_1F8000B8)($s0)
    lwc2 $2, %lo(D_1F8000C0)($s0)
    lwc2 $3, %lo(D_1F8000C4)($s0)
    lwc2 $4, %lo(D_1F8000CC)($s0)
    lwc2 $5, %lo(D_1F8000D0)($s0)
    lh $v0, %lo(D_1F800004)($s0)
    lh $v1, %lo(D_1F800006)($s0)
    sltu $v0, $s4, $v0
    bne $v0, $zero, .L800AC858
     sltu $v0, $v1, $s4
    bne $v0, $zero, .L800AC858
     nop
    lh $v0, %lo(D_1F800000)($s0)
    lh $v1, %lo(D_1F800002)($s0)
    sltu $v0, $s3, $v0
    bne $v0, $zero, .L800AC858
     sltu $v0, $v1, $s3
    bne $v0, $zero, .L800AC858
     nop
    .word 0x4A280030         # cop2 0x0280030
    lhu $v1, %lo(D_1F8000B6)($s0)
    lhu $a0, %lo(D_1F8000C2)($s0)
    srl $v0, $v1, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x70($v0)
    srl $v0, $a0, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x70($v0)
    sw $v1, %lo(D_1F8000BC)($s0)
    sw $a0, %lo(D_1F8000C8)($s0)
    lhu $v1, %lo(D_1F8000CE)($s0)
    lhu $a0, %lo(D_1F8000DA)($s0)
    srl $v0, $v1, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x70($v0)
    srl $v0, $a0, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x70($v0)
    sw $v1, %lo(D_1F8000D4)($s0)
    sw $a0, %lo(D_1F8000E0)($s0)
    .word 0x4844F800         # cfc2 $a0, $31
    mfc2 $a1, $17
    mfc2 $a3, $18
    mfc2 $t0, $19
    mfc2 $v1, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    .word 0x4B400006         # cop2 0x1400006
    lw $a2, %lo(D_1F800048)($s0)
    lw $v0, %lo(D_1F800008)($s0)
    sw $a0, %lo(D_1F800010)($s0)
    sw $v0, 0x4($a2)
    sw $t2, 0x8($a2)
    sw $v1, 0xC($a2)
    sw $t1, 0x10($a2)
    sw $v1, %lo(D_1F800020)($s0)
    mfc2 $v0, $24
    nop
    blez $v0, .L800AC7F8
     slt $v0, $a1, $a3
    beq $v0, $zero, .L800AC700
     slt $v0, $a1, $t0
    addu $a1, $a3, $zero
    slt $v0, $a1, $t0
.L800AC700:
    beq $v0, $zero, .L800AC710
     sra $a1, $a1, 2
    addu $a1, $t0, $zero
    sra $a1, $a1, 2
.L800AC710:
    lui $v0, 0x5555
    ori $v0, $v0, 0x5555
    sw $a1, %lo(D_1F80004C)($s0)
    sw $v0, 0x14($a2)
    slti $v0, $a1, 0x600
    beq $v0, $zero, .L800AC808
     nop
    lw $v0, %lo(D_1F800010)($s0)
    sw $t1, %lo(D_1F800024)($s0)
    bltz $v0, .L800AC7E8
     sw $t2, %lo(D_1F800028)($s0)
    lui $v1, 0x500
    lw $v0, %lo(D_1F80004C)($s0)
    lw $a0, %lo(D_1F800040)($s0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lw $a1, %lo(D_1F800048)($s0)
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    sll $v0, $a1, 8
    addiu $a1, $a1, 0x18
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $a1, %lo(D_1F800048)($s0)
    lw $a1, %lo(D_1F800044)($s0)
    lw $v0, %lo(D_1F80000C)($s0)
    lw $v1, %lo(D_1F8000BC)($s0)
    lw $a2, %lo(D_1F8000C8)($s0)
    or $v0, $v0, $v1
    lw $v1, %lo(D_1F800020)($s0)
    sw $v0, 0x4($a1)
    sw $a2, 0xC($a1)
    sw $v1, 0x8($a1)
    lw $v0, %lo(D_1F800024)($s0)
    lw $v1, %lo(D_1F8000D4)($s0)
    lw $a2, %lo(D_1F800028)($s0)
    sw $v0, 0x10($a1)
    sw $v1, 0x14($a1)
    sw $a2, 0x18($a1)
    lw $v0, 0x0($a0)
    lui $v1, 0x600
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    sll $v0, $a1, 8
    addiu $a1, $a1, 0x1C
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    j .L800AC7F8
     sw $a1, %lo(D_1F800044)($s0)
.L800AC7E8:
    addiu $a0, $s0, %lo(D_1F8000B4)
    addiu $a1, $s0, %lo(D_1F8000C0)
    jal SeaBedTriangleDraw
     addiu $a2, $s0, %lo(D_1F8000CC)
.L800AC7F8:
    addiu $a0, $s0, %lo(D_1F8000C0)
    addiu $a1, $s0, %lo(D_1F8000D8)
    jal SeaBedTriangleDraw
     addiu $a2, $s0, %lo(D_1F8000CC)
.L800AC808:
    lw $v0, %lo(D_1F8000C0)($s0)
    lw $v1, %lo(D_1F8000D8)($s0)
    sw $v0, %lo(D_1F8000B4)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x40
    sw $v1, %lo(D_1F8000CC)($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, %lo(D_1F8000C0)($s0)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x40
    sh $v1, %lo(D_1F8000D8)($s0)
    sh $v0, %lo(D_1F8000C2)($s0)
    lhu $v0, 0x1E($s2)
    addiu $s2, $s2, 0x10
    sh $v0, %lo(D_1F8000DA)($s0)
    sh $v0, 0x2($s1)
    j .L800AC964
     addiu $s1, $s1, 0x2
.L800AC858:
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, %lo(D_1F8000C0)($s0)
    lw $v1, %lo(D_1F8000D8)($s0)
    sw $v0, %lo(D_1F8000B4)($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x40
    sw $v1, %lo(D_1F8000CC)($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, %lo(D_1F8000C0)($s0)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x40
    sh $v1, %lo(D_1F8000D8)($s0)
    sh $v0, %lo(D_1F8000C2)($s0)
    lhu $v0, 0x1E($s2)
    addiu $s2, $s2, 0x10
    sh $v0, %lo(D_1F8000DA)($s0)
    sh $v0, 0x2($s1)
    addiu $s1, $s1, 0x2
    .word 0x4846F800         # cfc2 $a2, $31
    lw $t0, %lo(D_1F800048)($s0)
    bltz $a2, .L800AC964
     nop
    mfc2 $a0, $12
    mfc2 $a1, $13
    mfc2 $v1, $14
    mfc2 $a3, $17
    mfc2 $a2, $18
    mfc2 $t1, $19
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, %lo(D_1F800008)($s0)
    sw $v1, 0x8($t0)
    sw $a0, 0xC($t0)
    sw $a1, 0x10($t0)
    sw $v0, 0x4($t0)
    slt $v0, $a3, $a2
    beq $v0, $zero, .L800AC8FC
     slt $v0, $a3, $t1
    addu $a3, $a2, $zero
    slt $v0, $a3, $t1
.L800AC8FC:
    beq $v0, $zero, .L800AC90C
     sra $a3, $a3, 2
    addu $a3, $t1, $zero
    sra $a3, $a3, 2
.L800AC90C:
    slti $v0, $a3, 0x600
    beq $v0, $zero, .L800AC964
     nop
    mfc2 $a2, $24
    lui $v0, 0x5555
    ori $v0, $v0, 0x5555
    blez $a2, .L800AC964
     sw $v0, 0x14($t0)
    lw $a0, %lo(D_1F800040)($s0)
    sll $v0, $a3, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $v1, 0x500
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
    sll $v0, $t0, 8
    addiu $t0, $t0, 0x18
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $t0, %lo(D_1F800048)($s0)
.L800AC964:
    addiu $s3, $s3, 0x1
    sltiu $v0, $s3, 0x40
    bne $v0, $zero, .L800AC5EC
     nop
    addiu $s4, $s4, 0x1
    lhu $v0, %lo(D_1F8000B8)($s0)
    lhu $v1, %lo(D_1F8000D0)($s0)
    addiu $v0, $v0, -0x40
    addiu $v1, $v1, -0x40
    sh $v0, %lo(D_1F8000B8)($s0)
    sh $v0, %lo(D_1F8000C4)($s0)
    sltiu $v0, $s4, 0x40
    sh $v1, %lo(D_1F8000D0)($s0)
    bne $v0, $zero, .L800AC5A0
     sh $v1, %lo(D_1F8000DC)($s0)
    lui $a2, 0x2492
    ori $a2, $a2, 0x4925
    lui $v0, %hi(sea_bed_triangle_packets)
    addiu $v0, $v0, %lo(sea_bed_triangle_packets)
    lw $v1, %lo(D_1F800044)($s0)
    lui $a0, %hi(sub_draw_buffer)
    lh $a0, %lo(sub_draw_buffer)($a0)
    subu $v1, $v1, $v0
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v0, $a1, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 2
    multu $v1, $a2
    lui $v1, %hi(sea_bed_line_packets)
    addiu $v1, $v1, %lo(sea_bed_line_packets)
    lw $v0, %lo(D_1F800048)($s0)
    sll $a1, $a1, 15
    subu $v0, $v0, $v1
    subu $v0, $v0, $a1
    lui $at, %hi(sea_bed_lines_used)
    sw $v0, %lo(sea_bed_lines_used)($at)
    mfhi $t3
    lui $at, %hi(sea_bed_triangles_used)
    sw $t3, %lo(sea_bed_triangles_used)($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine submar 800ACA40 SeaBedTriangleDraw
# WHAT IT DOES: Draws a triangle of the bed of the sea, and cuts it where it comes too near to the eye.
# HOW: Each corner nearer than half the length of the view sets a bit. With none the triangle is drawn as it is. With
#      one or two, the corner that is alone on its side of the edge goes first to one of the two routines that cut.
#      Left out are triangles that have all corners too near, are turned away, too deep or out of range otherwise.
# Entry: the corners. Exit: the packets in the order table.
.section .text.SeaBedTriangleDraw, "ax", @progbits
.globl SeaBedTriangleDraw
SeaBedTriangleDraw:
    addiu $sp, $sp, -0x18
    addu $t2, $a0, $zero
    addu $t3, $a1, $zero
    sw $ra, 0x10($sp)
    lwc2 $0, 0x0($t2)
    lwc2 $1, 0x4($t2)
    lwc2 $2, 0x0($t3)
    lwc2 $3, 0x4($t3)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    lui $t1, %hi(D_1F800044)
    .word 0x4A280030         # cop2 0x0280030
    lui $v0, %hi(D_1F800044)
    lw $v0, %lo(D_1F800044)($v0)
    lui $a0, %hi(D_1F80000C)
    lw $a0, %lo(D_1F80000C)($a0)
    lw $v1, 0x8($t2)
    lw $a1, 0x8($t3)
    or $a0, $a0, $v1
    sw $a0, 0x4($v0)
    lw $a0, 0x8($a2)
    sw $a1, 0xC($v0)
    sw $a0, 0x14($v0)
    .word 0x4843F800         # cfc2 $v1, $31
    mfc2 $t0, $17
    mfc2 $a3, $18
    mfc2 $a1, $19
    .word 0x4B400006         # cop2 0x1400006
    bgez $v1, .L800ACAC8
     lui $v0, 0x7FF9
    ori $v0, $v0, 0xEFFF
    and $v0, $v1, $v0
    bne $v0, $zero, .L800ACC98
     nop
.L800ACAC8:
    lui $v1, %hi(D_1F800068)
    lw $v1, %lo(D_1F800068)($v1)
    nop
    slt $v0, $a3, $v1
    beq $v0, $zero, .L800ACAE4
     slt $a0, $t0, $v1
    ori $a0, $a0, 0x2
.L800ACAE4:
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800ACAF4
     ori $v0, $zero, 0x7
    ori $a0, $a0, 0x4
.L800ACAF4:
    beq $a0, $v0, .L800ACC98
     slt $v0, $t0, $a3
    beq $v0, $zero, .L800ACB08
     addu $v1, $t0, $zero
    addu $v1, $a3, $zero
.L800ACB08:
    slt $v0, $v1, $a1
    beq $v0, $zero, .L800ACB1C
     sra $v1, $v1, 2
    addu $v1, $a1, $zero
    sra $v1, $v1, 2
.L800ACB1C:
    lui $at, %hi(D_1F80004C)
    sw $v1, %lo(D_1F80004C)($at)
    slti $v0, $v1, 0x600
    beq $v0, $zero, .L800ACC98
     sltiu $v0, $a0, 0x8
    lui $at, %hi(D_1F8001F4)
    sw $a0, %lo(D_1F8001F4)($at)
    beq $v0, $zero, .L800ACB88
     sll $v0, $a0, 2
    lui $at, %hi(D_800A007C)
    addiu $at, $at, %lo(D_800A007C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800ACB5C:
    sw $a1, %lo(D_1F8001F8)($t1)
    sw $t0, %lo(D_1F8001FC)($t1)
    j .L800ACB88
     sw $a3, %lo(D_1F800200)($t1)
.L800ACB6C:
    sw $a3, %lo(D_1F8001F8)($t1)
    sw $a1, %lo(D_1F8001FC)($t1)
    j .L800ACB88
     sw $t0, %lo(D_1F800200)($t1)
.L800ACB7C:
    sw $t0, %lo(D_1F8001F8)($t1)
    sw $a3, %lo(D_1F8001FC)($t1)
    sw $a1, %lo(D_1F800200)($t1)
.L800ACB88:
    mfc2 $v0, $24
    nop
    blez $v0, .L800ACC98
     nop
    lw $v1, %lo(D_1F8001F4)($t1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800ACC98
     sll $v0, $v1, 2
    lui $at, %hi(D_800A009C)
    addiu $at, $at, %lo(D_800A009C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800ACBC8:
    lw $a0, %lo(D_1F800044)($t1)
    mfc2 $a1, $12
    mfc2 $v0, $13
    mfc2 $v1, $14
    sw $v0, 0x10($a0)
    sw $v1, 0x18($a0)
    sw $a1, 0x8($a0)
    lw $v0, %lo(D_1F80004C)($t1)
    lw $a1, %lo(D_1F800040)($t1)
    sll $v0, $v0, 2
    addu $a1, $a1, $v0
    lw $v0, 0x0($a1)
    lui $v1, 0x600
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    sll $v0, $a0, 8
    addiu $a0, $a0, 0x1C
    srl $v0, $v0, 8
    sw $v0, 0x0($a1)
    j .L800ACC98
     sw $a0, %lo(D_1F800044)($t1)
.L800ACC24:
    addu $a0, $t2, $zero
    jal SeaBedCutToTwo
     addu $a1, $t3, $zero
    j .L800ACC98
     nop
.L800ACC38:
    addu $a0, $t3, $zero
    addu $a1, $a2, $zero
    jal SeaBedCutToTwo
     addu $a2, $t2, $zero
    j .L800ACC98
     nop
.L800ACC50:
    addu $a0, $a2, $zero
    addu $a1, $t2, $zero
    j .L800ACC90
     addu $a2, $t3, $zero
.L800ACC60:
    addu $a0, $a2, $zero
    addu $a1, $t2, $zero
    jal SeaBedCutToTwo
     addu $a2, $t3, $zero
    j .L800ACC98
     nop
.L800ACC78:
    addu $a0, $t3, $zero
    addu $a1, $a2, $zero
    j .L800ACC90
     addu $a2, $t2, $zero
.L800ACC88:
    addu $a0, $t2, $zero
    addu $a1, $t3, $zero
.L800ACC90:
    jal SeaBedCutToOne
     nop
.L800ACC98:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table submar 800A007C D_800A007C
.section .rodata.D_800A007C, "a", @progbits
.globl D_800A007C
D_800A007C:
    .word .L800ACB88
    .word .L800ACB7C
    .word .L800ACB6C
    .word .L800ACB5C
    .word .L800ACB5C
    .word .L800ACB6C
    .word .L800ACB7C
    .word .L800ACC98

# @table submar 800A009C D_800A009C
.section .rodata.D_800A009C, "a", @progbits
.globl D_800A009C
D_800A009C:
    .word .L800ACBC8
    .word .L800ACC24
    .word .L800ACC38
    .word .L800ACC50
    .word .L800ACC60
    .word .L800ACC78
    .word .L800ACC88
    .word .L800ACC98

# @routine submar 800ACCA8 SeaBedCutToOne
# WHAT IT DOES: Draws what is left of a triangle of which only one corner is far enough from the eye.
# HOW: The two sides that begin at that corner are cut where they reach the near edge, by the depths. The colours of
#      the new corners are mixed with the same shares.
# Entry: the corner that stays, the two others; their depths in fast RAM. Exit: one packet in the order table.
.section .text.SeaBedCutToOne, "ax", @progbits
.globl SeaBedCutToOne
SeaBedCutToOne:
    lui $t4, %hi(D_1F8001F8)
    lw $t4, %lo(D_1F8001F8)($t4)
    lui $v1, %hi(D_1F800068)
    lw $v1, %lo(D_1F800068)($v1)
    lui $v0, %hi(D_1F8001FC)
    lw $v0, %lo(D_1F8001FC)($v0)
    subu $v1, $t4, $v1
    sll $t3, $v1, 12
    subu $v0, $t4, $v0
    div $zero, $t3, $v0
    bne $v0, $zero, .L800ACCDC
     nop
    break 7
.L800ACCDC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800ACCF4
     lui $at, 0x8000
    bne $t3, $at, .L800ACCF4
     nop
    break 6
.L800ACCF4:
    mflo $v0
    nop
    addu $v1, $v0, $zero
    sltiu $v0, $v1, 0x1001
    beq $v0, $zero, .L800ACF64
     addu $t2, $a0, $zero
    mtc2 $v1, $8
    lh $t0, 0x0($a1)
    lh $a3, 0x2($a1)
    lh $a0, 0x0($t2)
    lh $t1, 0x4($a1)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    subu $t0, $t0, $a0
    subu $a3, $a3, $v0
    subu $t1, $t1, $v1
    mtc2 $t0, $9
    mtc2 $a3, $10
    mtc2 $t1, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $t0, $9
    mfc2 $a3, $10
    mfc2 $t1, $11
    addu $t0, $t0, $a0
    addu $a3, $a3, $v0
    addu $t1, $t1, $v1
    sll $v1, $a3, 16
    andi $v0, $t0, 0xFFFF
    or $t0, $v1, $v0
    mtc2 $t0, $2
    mtc2 $t1, $3
    lw $a1, 0x8($a1)
    nop
    andi $v0, $a1, 0xFF
    sll $t0, $v0, 4
    srl $v0, $a1, 4
    andi $a3, $v0, 0xFF0
    srl $v0, $a1, 12
    andi $t1, $v0, 0xFF0
    .word 0x48C8A800         # ctc2 $t0, $21
    .word 0x48C7B000         # ctc2 $a3, $22
    .word 0x48C9B800         # ctc2 $t1, $23
    lw $t5, 0x8($t2)
    nop
    mtc2 $t5, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    mfc2 $a1, $22
    lui $v0, %hi(D_1F800200)
    lw $v0, %lo(D_1F800200)($v0)
    nop
    subu $v0, $t4, $v0
    div $zero, $t3, $v0
    bne $v0, $zero, .L800ACDE0
     nop
    break 7
.L800ACDE0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800ACDF8
     lui $at, 0x8000
    bne $t3, $at, .L800ACDF8
     nop
    break 6
.L800ACDF8:
    mflo $v0
    lui $at, %hi(D_1F80020C)
    sw $a1, %lo(D_1F80020C)($at)
    addu $v1, $v0, $zero
    sltiu $v0, $v1, 0x1001
    beq $v0, $zero, .L800ACF64
     nop
    mtc2 $v1, $8
    lh $t0, 0x0($a2)
    lh $a3, 0x2($a2)
    lh $a0, 0x0($t2)
    lh $t1, 0x4($a2)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    subu $t0, $t0, $a0
    subu $a3, $a3, $v0
    subu $t1, $t1, $v1
    mtc2 $t0, $9
    mtc2 $a3, $10
    mtc2 $t1, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $t0, $9
    mfc2 $a3, $10
    mfc2 $t1, $11
    addu $t0, $t0, $a0
    addu $a3, $a3, $v0
    addu $t1, $t1, $v1
    sll $v1, $a3, 16
    andi $v0, $t0, 0xFFFF
    or $t0, $v1, $v0
    mtc2 $t0, $4
    mtc2 $t1, $5
    lw $t1, 0x8($a2)
    nop
    andi $v0, $t1, 0xFF
    sll $t0, $v0, 4
    srl $v0, $t1, 4
    andi $a3, $v0, 0xFF0
    srl $v0, $t1, 12
    andi $t1, $v0, 0xFF0
    .word 0x48C8A800         # ctc2 $t0, $21
    .word 0x48C7B000         # ctc2 $a3, $22
    .word 0x48C9B800         # ctc2 $t1, $23
    lw $t5, 0x8($t2)
    nop
    mtc2 $t5, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    lwc2 $0, 0x0($t2)
    lwc2 $1, 0x4($t2)
    mfc2 $t1, $22
    nop
    lui $at, %hi(D_1F800210)
    sw $t1, %lo(D_1F800210)($at)
    .word 0x4A280030         # cop2 0x0280030
    lui $a2, 0x1F80
    ori $a2, $a2, 0x44
    lui $v1, %hi(D_1F80000C)
    lw $v1, %lo(D_1F80000C)($v1)
    lw $v0, 0x8($t2)
    lw $a0, 0x0($a2)
    or $a3, $v1, $v0
    sw $a3, 0x4($a0)
    sw $a1, 0xC($a0)
    sw $t1, 0x14($a0)
    mfc2 $a3, $12
    mfc2 $v0, $13
    mfc2 $v1, $14
    sw $a3, 0x8($a0)
    sw $v0, 0x10($a0)
    sw $v1, 0x18($a0)
    lui $v0, %hi(D_1F80004C)
    lw $v0, %lo(D_1F80004C)($v0)
    lui $a1, %hi(D_1F800040)
    lw $a1, %lo(D_1F800040)($a1)
    sll $v0, $v0, 2
    addu $a1, $a1, $v0
    lw $v0, 0x0($a1)
    lui $v1, 0x600
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    sll $v0, $a0, 8
    addiu $a0, $a0, 0x1C
    srl $v0, $v0, 8
    sw $v0, 0x0($a1)
    sw $a0, 0x0($a2)
.L800ACF64:
    jr $ra
     nop

# @routine submar 800ACF6C SeaBedCutToTwo
# WHAT IT DOES: Draws what is left of a triangle of which one corner is too near to the eye.
# HOW: The two sides that end at that corner are cut at the near edge, by the depths. What is left has four corners
#      and is drawn as two triangles. The colours of the new corners are mixed with the same shares.
# Entry: the corner that is cut off, the two others; their depths in fast RAM. Exit: the packets in the order table.
.section .text.SeaBedCutToTwo, "ax", @progbits
.globl SeaBedCutToTwo
SeaBedCutToTwo:
    addiu $sp, $sp, -0x10
    addu $t2, $a0, $zero
    lui $t9, 0x1F80
    ori $t9, $t9, 0x68
    sw $s0, 0x0($sp)
    lui $s0, 0x1F80
    lui $v1, %hi(D_1F8001FC)
    lw $v1, %lo(D_1F8001FC)($v1)
    ori $s0, $s0, 0x1F8
    sw $s2, 0x8($sp)
    sw $s1, 0x4($sp)
    lw $v0, 0x0($t9)
    lw $a0, 0x0($s0)
    subu $v0, $v1, $v0
    sll $v0, $v0, 12
    subu $v1, $v1, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800ACFBC
     nop
    break 7
.L800ACFBC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800ACFD4
     lui $at, 0x8000
    bne $v0, $at, .L800ACFD4
     nop
    break 6
.L800ACFD4:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x1001
    beq $v0, $zero, .L800AD318
     addu $a0, $v1, $zero
    mtc2 $a0, $8
    lui $t3, 0x1F80
    ori $t3, $t3, 0x204
    sw $v1, 0x0($t3)
    lh $a3, 0x0($t2)
    lh $t0, 0x2($t2)
    lh $a0, 0x0($a1)
    lh $t1, 0x4($t2)
    lh $v0, 0x2($a1)
    lh $v1, 0x4($a1)
    subu $a3, $a3, $a0
    subu $t0, $t0, $v0
    subu $t1, $t1, $v1
    mtc2 $a3, $9
    mtc2 $t0, $10
    mtc2 $t1, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    mfc2 $a3, $9
    mfc2 $t0, $10
    mfc2 $t1, $11
    addu $a3, $a3, $a0
    addu $t0, $t0, $v0
    addu $t1, $t1, $v1
    andi $v1, $a3, 0xFFFF
    sll $v0, $t0, 16
    or $a3, $v1, $v0
    mtc2 $a3, $0
    mtc2 $t1, $1
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $t4, 0x1F80
    ori $t4, $t4, 0x44
    lw $v1, 0x8($t2)
    lw $t1, 0x0($t4)
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    .word 0x48C2A800         # ctc2 $v0, $21
    srl $v0, $v1, 4
    andi $v0, $v0, 0xFF0
    .word 0x48C2B000         # ctc2 $v0, $22
    srl $v1, $v1, 12
    andi $v0, $v1, 0xFF0
    .word 0x48C2B800         # ctc2 $v0, $23
    mfc2 $v0, $12
    mfc2 $v1, $13
    mfc2 $a0, $14
    sw $v0, 0x8($t1)
    sw $v1, 0x10($t1)
    sw $a0, 0x18($t1)
    lw $v0, 0x8($a1)
    nop
    mtc2 $v0, $6
    sw $v0, 0xC($t1)
    lw $s2, 0x0($t3)
    nop
    mtc2 $s2, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    lw $v0, 0x8($a2)
    nop
    sw $v0, 0x14($t1)
    mfc2 $v1, $22
    lui $t5, 0x1F80
    ori $t5, $t5, 0x214
    lui $t6, 0x1F80
    ori $t6, $t6, 0xC
    lui $t8, 0x1F80
    ori $t8, $t8, 0x40
    lui $t7, 0x1F80
    ori $t7, $t7, 0x4C
    sw $v1, 0x0($t5)
    sll $v1, $v1, 8
    lw $v0, 0x0($t6)
    srl $v1, $v1, 8
    or $v0, $v0, $v1
    sw $v0, 0x4($t1)
    lw $v0, 0x0($t7)
    lw $v1, 0x0($t8)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    lui $s1, 0x600
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $s1
    sw $v0, 0x0($t1)
    sll $v0, $t1, 8
    srl $v0, $v0, 8
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_1F800200)
    lw $v1, %lo(D_1F800200)($v1)
    lw $v0, 0x0($t9)
    lw $a0, 0x0($s0)
    subu $v0, $v1, $v0
    sll $v0, $v0, 12
    subu $v1, $v1, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AD198
     nop
    break 7
.L800AD198:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AD1B0
     lui $at, 0x8000
    bne $v0, $at, .L800AD1B0
     nop
    break 6
.L800AD1B0:
    mflo $v1
    addiu $t1, $t1, 0x1C
    sw $t1, 0x0($t4)
    sltiu $v0, $v1, 0x1001
    beq $v0, $zero, .L800AD318
     addu $a0, $v1, $zero
    mtc2 $a0, $8
    sw $v1, 0x0($t3)
    lh $a1, 0x0($t2)
    lh $a3, 0x2($t2)
    lh $a0, 0x0($a2)
    lh $t0, 0x4($t2)
    lh $v0, 0x2($a2)
    lh $v1, 0x4($a2)
    subu $a1, $a1, $a0
    subu $a3, $a3, $v0
    subu $t0, $t0, $v1
    mtc2 $a1, $9
    mtc2 $a3, $10
    mtc2 $t0, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $a1, $9
    mfc2 $a3, $10
    mfc2 $t0, $11
    addu $a1, $a1, $a0
    addu $a3, $a3, $v0
    addu $t0, $t0, $v1
    andi $v1, $a1, 0xFFFF
    sll $v0, $a3, 16
    or $a1, $v1, $v0
    mtc2 $a1, $4
    mtc2 $t0, $5
    lwc2 $2, 0x0($a2)
    lwc2 $3, 0x4($a2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v1, 0x8($t2)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    .word 0x48C2A800         # ctc2 $v0, $21
    srl $v0, $v1, 4
    andi $v0, $v0, 0xFF0
    .word 0x48C2B000         # ctc2 $v0, $22
    srl $v1, $v1, 12
    andi $v0, $v1, 0xFF0
    .word 0x48C2B800         # ctc2 $v0, $23
    mfc2 $v0, $12
    mfc2 $v1, $13
    mfc2 $a0, $14
    sw $v0, 0x8($t1)
    sw $v1, 0x10($t1)
    sw $a0, 0x18($t1)
    lw $v1, 0x8($a2)
    nop
    mtc2 $v1, $6
    sw $v1, 0xC($t1)
    lw $t3, 0x0($t3)
    nop
    mtc2 $t3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    lw $v1, 0x0($t5)
    lw $v0, 0x0($t6)
    sll $v1, $v1, 8
    srl $v1, $v1, 8
    or $v0, $v0, $v1
    sw $v0, 0x4($t1)
    mfc2 $v1, $22
    nop
    sw $v1, 0x14($t1)
    lw $v0, 0x0($t7)
    lw $v1, 0x0($t8)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $s1
    sw $v0, 0x0($t1)
    sll $v0, $t1, 8
    srl $v0, $v0, 8
    sw $v0, 0x0($v1)
    addiu $v0, $t1, 0x1C
    sw $v0, 0x0($t4)
.L800AD318:
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x10
    jr $ra
     nop
