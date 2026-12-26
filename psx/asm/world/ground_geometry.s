# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves world 800BCA78 BendWorldBlock
# WHAT IT DOES: Copies the corners of a block to the fast RAM and bends the ground down at a distance.
# HOW: Written in assembly in the original. Projects each corner. What lies beyond the distance sinks by the square of the
#      rest, divided by 64, plus its way from the middle of the screen, divided by 32. The result of one corner is used
#      while the next is on its way, so the last of the 122 is not bent.
# Entry: the corners, the distance. Exit: the corners at 1F800000.
.section .text.BendWorldBlock, "ax", @progbits
.globl BendWorldBlock
BendWorldBlock:
    lui $t7, 0x1F80
    lui $t0, %hi(D_1F800008)
    ori $t7, $t7, 0x3D0
    mtc2 $zero, $9
    mtc2 $zero, $11
    ori $t4, $zero, 0x0
.L800BCA90:
    lw $t1, 0x0($a0)
    lw $t2, 0x4($a0)
    mtc2 $t1, $0
    mtc2 $t2, $1
    sw $t1, %lo(D_1F800000)($t0)
    sw $t2, %lo(D_1F800004)($t0)
    .word 0x4A180001         # cop2 0x0180001
    addiu $a0, $a0, 0x8
    subu $t4, $t4, $a1
    addiu $t0, $t0, %lo(D_1F800008)
    blez $t4, .L800BCB14
     subu $t3, $t0, $t7
    sll $t6, $t6, 16
    srl $t4, $t4, 6
    sra $t6, $t6, 16
    nop
    addiu $t6, $t6, -0xA0
    ori $t1, $zero, 0x0
    bgez $t6, .L800BCAE8
     nop
    subu $t6, $t1, $t6
    nop
.L800BCAE8:
    srl $t6, $t6, 5
    nop
    addu $t4, $t4, $t6
    nop
    multu $t4, $t4
    lh $t5, -0xE($t0)
    mflo $t4
    nop
    subu $t5, $t5, $t4
    nop
    sh $t5, -0xE($t0)
.L800BCB14:
    mfc2 $t4, $19
    mfc2 $t6, $14
    bltz $t3, .L800BCA90
     sra $t4, $t4, 2
    jr $ra
     nop

# @behaves world 800BCB2C ProjectWorldBlock
# WHAT IT DOES: Projects the corners of a block in the fast RAM.
# HOW: Written in assembly in the original. Takes three at a time, 126 in all, and writes the place on the screen and the depth
#      over each. While the next three are on their way it marks which of the last three lie on the screen from side to
#      side and from top to bottom; the last three get no marks.
# Entry: nothing. Exit: the points at 1F800000.
.section .text.ProjectWorldBlock, "ax", @progbits
.globl ProjectWorldBlock
ProjectWorldBlock:
    lui $t0, %hi(D_1F800018)
    ori $t1, $zero, 0x2A
.L800BCB34:
    lwc2 $0, %lo(D_1F800000)($t0)
    lwc2 $1, %lo(D_1F800004)($t0)
    lwc2 $2, %lo(D_1F800008)($t0)
    lwc2 $3, %lo(D_1F80000C)($t0)
    lwc2 $4, %lo(D_1F800010)($t0)
    lwc2 $5, %lo(D_1F800014)($t0)
    addiu $t1, $t1, -0x1
    andi $t2, $t0, 0xFFFF
    .word 0x4A280030         # cop2 0x0280030
    beq $t2, $zero, .L800BCBC0
     nop
    lw $t2, -0x18($t0)
    lw $t4, -0x10($t0)
    lw $t5, -0x8($t0)
    addu $t3, $t2, $zero
    andi $t2, $t2, 0xFFFF
    srl $t3, $t3, 16
    sltiu $t2, $t2, 0x140
    sltiu $t3, $t3, 0xF0
    sb $t2, -0x12($t0)
    sb $t3, -0x11($t0)
    addu $t3, $t4, $zero
    andi $t4, $t4, 0xFFFF
    srl $t3, $t3, 16
    sltiu $t4, $t4, 0x140
    sltiu $t3, $t3, 0xF0
    sb $t4, -0xA($t0)
    sb $t3, -0x9($t0)
    addu $t3, $t5, $zero
    andi $t5, $t5, 0xFFFF
    srl $t3, $t3, 16
    sltiu $t5, $t5, 0x140
    sltiu $t3, $t3, 0xF0
    sb $t5, -0x2($t0)
    sb $t3, -0x1($t0)
.L800BCBC0:
    swc2 $12, %lo(D_1F800000)($t0)
    swc2 $17, %lo(D_1F800004)($t0)
    swc2 $13, %lo(D_1F800008)($t0)
    swc2 $18, %lo(D_1F80000C)($t0)
    swc2 $14, %lo(D_1F800010)($t0)
    swc2 $19, %lo(D_1F800014)($t0)
    bgtz $t1, .L800BCB34
     addiu $t0, $t0, %lo(D_1F800018)
    jr $ra
     nop

# @behaves world 800BCBE8 DrawWorldTriangles
# WHAT IT DOES: Draws the triangles of a block of ground.
# HOW: Written in assembly in the original. A triangle needs a corner between left and right, one between top and bottom, and has
#      to face the view. The farthest corner gives its place in the picture's list and, past a distance, a darker row of
#      its palette in steps of 64, at most 15. The light on the corners comes from the geometry processor. A near
#      triangle with corners on both sides of 160, across and down, says that the view is covered. The triangle that
#      world_path_triangle watches for is forgotten when it comes by. The packet takes over the list's whole word, not only
#      its address.
# Entry: the triangles, their end, the corners' normals, the packets. Exit: nothing.
.section .text.DrawWorldTriangles, "ax", @progbits
.globl DrawWorldTriangles
DrawWorldTriangles:
    addiu $a1, $a1, -0xC
    lw $t1, 0x0($a0)
.L800BCBF0:
    nop
    sll $t1, $t1, 3
    lui $t0, 0x1F80
    addu $t4, $t1, $zero
    srl $t1, $t1, 8
    andi $t4, $t4, 0x3F8
    addu $t5, $t1, $zero
    addu $t7, $t0, $t4
    srl $t1, $t1, 8
    lwc2 $12, 0x0($t7)
    andi $t5, $t5, 0x3F8
    addu $t6, $t1, $zero
    lw $t1, 0x4($t7)
    addu $t7, $t0, $t5
    andi $t6, $t6, 0x3F8
    lwc2 $13, 0x0($t7)
    addu $t8, $t0, $t6
    lw $t2, 0x4($t7)
    lwc2 $14, 0x0($t8)
    lw $t3, 0x4($t8)
    or $t7, $t1, $t2
    andi $t1, $t1, 0xFFFF
    or $t7, $t7, $t3
    .word 0x4B400006         # cop2 0x1400006
    srl $t7, $t7, 16
    andi $t2, $t2, 0xFFFF
    andi $t0, $t7, 0xFF
    andi $t8, $t7, 0xFF00
    beq $t0, $zero, .L800BCEB4
     andi $t3, $t3, 0xFFFF
    beq $t8, $zero, .L800BCEB4
     subu $t0, $t1, $t2
    mfc2 $t7, $24
    lui $t8, %hi(world_path_triangle)
    lw $t8, %lo(world_path_triangle)($t8)
    nop
    beq $t8, $zero, .L800BCC9C
     subu $t8, $t8, $a0
    nop
    bne $t8, $zero, .L800BCC9C
     nop
    lui $at, %hi(world_path_triangle)
    sw $zero, %lo(world_path_triangle)($at)
.L800BCC9C:
    subu $t8, $t1, $t3
    bltz $t7, .L800BCEB4
     addu $t4, $a2, $t4
    bltz $t0, .L800BCCC0
     addu $t5, $a2, $t5
    bltz $t8, .L800BCCD4
     addu $t6, $a2, $t6
    bgez $zero, .L800BCCD4
     addu $t3, $t1, $zero
.L800BCCC0:
    subu $t8, $t2, $t3
    addu $t6, $a2, $t6
    bltz $t8, .L800BCCD4
     nop
    addu $t3, $t2, $zero
.L800BCCD4:
    lwc2 $6, 0x4($a3)
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lui $t0, %hi(world_near_depth)
    lw $t0, %lo(world_near_depth)($t0)
    lwc2 $4, 0x0($t6)
    subu $t0, $t3, $t0
    lwc2 $5, 0x4($t6)
    bgtz $t0, .L800BCDB8
     ori $t0, $zero, 0xA0
    mfc2 $t1, $12
    mfc2 $t6, $13
    mfc2 $t8, $14
    sll $t1, $t1, 16
    sll $t6, $t6, 16
    sll $t8, $t8, 16
    sra $t1, $t1, 16
    sra $t6, $t6, 16
    sra $t8, $t8, 16
    slt $t4, $t1, $t0
    slt $t5, $t0, $t1
    slt $t2, $t6, $t0
    slt $t7, $t0, $t6
    or $t4, $t4, $t2
    or $t5, $t5, $t7
    slt $t2, $t8, $t0
    slt $t7, $t0, $t8
    or $t4, $t4, $t2
    or $t5, $t5, $t7
    mfc2 $t1, $12
    and $t4, $t4, $t5
    mfc2 $t6, $13
    beq $t4, $zero, .L800BCDB8
     ori $t0, $zero, 0xA0
    mfc2 $t8, $14
    sra $t1, $t1, 16
    sra $t6, $t6, 16
    sra $t8, $t8, 16
    slt $t4, $t1, $t0
    slt $t5, $t0, $t1
    slt $t2, $t6, $t0
    slt $t7, $t0, $t6
    or $t4, $t4, $t2
    or $t5, $t5, $t7
    slt $t2, $t8, $t0
    slt $t7, $t0, $t8
    or $t4, $t4, $t2
    or $t5, $t5, $t7
    nop
    and $t4, $t4, $t5
    ori $t0, $zero, 0x1
    beq $t4, $zero, .L800BCDB8
     nop
    lui $at, %hi(worldViewBlocked)
    sw $t0, %lo(worldViewBlocked)($at)
.L800BCDB8:
    swc2 $12, 0x8($a3)
    swc2 $13, 0x14($a3)
    swc2 $14, 0x20($a3)
    .word 0x4AD80420         # cop2 0x0D80420
    lui $t0, %hi(world_fog_start)
    lw $t0, %lo(world_fog_start)($t0)
    ori $t6, $zero, 0x0
    beq $t0, $zero, .L800BCE14
     addu $t1, $t3, $zero
    nop
    subu $t1, $t1, $t0
    nop
    blez $t1, .L800BCE14
     srl $t1, $t1, 3
    nop
    andi $t1, $t1, 0xFFC0
    nop
    addu $t6, $t1, $zero
    addiu $t1, $t1, -0x3C0
    nop
    blez $t1, .L800BCE14
     nop
    ori $t6, $zero, 0x3C0
.L800BCE14:
    lw $t1, 0x8($a0)
    lw $t0, 0x4($a0)
    lui $t4, 0x800B
    srl $t2, $t1, 14
    ori $t4, $t4, 0xD148
    andi $t2, $t2, 0x7FC
    addu $t7, $t0, $zero
    addu $t2, $t2, $t4
    andi $t7, $t7, 0xFFFF
    lw $t2, 0x0($t2)
    srl $t0, $t0, 16
    addu $t4, $t2, $zero
    srl $t2, $t2, 16
    addu $t4, $t4, $t6
    sll $t2, $t2, 16
    sll $t4, $t4, 16
    or $t2, $t2, $t0
    sw $t1, 0x24($a3)
    or $t7, $t7, $t4
    sw $t2, 0x18($a3)
    sw $t7, 0xC($a3)
    srl $t7, $t3, 2
    ori $t4, $zero, 0xFFFC
    lui $t2, %hi(world_ordering_table)
    lw $t2, %lo(world_ordering_table)($t2)
    and $t3, $t7, $t4
    lui $t5, 0xFF00
    addu $t3, $t3, $t2
    lw $t2, 0x0($a3)
    lw $t1, 0x0($t3)
    nor $t6, $t5, $t5
    and $t2, $t2, $t5
    and $t7, $a3, $t6
    or $t1, $t1, $t2
    sw $t7, 0x0($t3)
    sw $t1, 0x0($a3)
    swc2 $20, 0x4($a3)
    swc2 $21, 0x10($a3)
    swc2 $22, 0x1C($a3)
    addiu $a3, $a3, 0x28
.L800BCEB4:
    subu $t2, $a0, $a1
    lw $t1, 0xC($a0)
    bltz $t2, .L800BCBF0
     addiu $a0, $a0, 0xC
    jr $ra
     nop

# @behaves world 800BCECC GetTriangleHeight
# WHAT IT DOES: Says whether a point lies above a triangle of the ground, and how high the ground is there.
# HOW: Written in assembly in the original, with the products from the geometry processor. The point must not lie outside of
#      any side. The height then comes from the triangle's plane; when that stands upright it is the mean of the three
#      corners.
# Entry: the triangle, the point, where the height goes. Its corners lie at 1F800000. Exit: 1 with the height, or 0.
.section .text.GetTriangleHeight, "ax", @progbits
.globl GetTriangleHeight
GetTriangleHeight:
    lw $t2, 0x0($a0)
    lui $t7, 0x1F80
    sll $t2, $t2, 3
    ori $t6, $zero, 0x3F8
    addu $t0, $t2, $zero
    srl $t2, $t2, 8
    and $t0, $t0, $t6
    addu $t1, $t2, $zero
    addu $t0, $t0, $t7
    srl $t2, $t2, 8
    and $t1, $t1, $t6
    and $t2, $t2, $t6
    addu $t1, $t1, $t7
    addu $t2, $t2, $t7
    .word 0x48C01000         # ctc2 $zero, $2
    mtc2 $zero, $10
    lh $t3, 0x0($t1)
    lh $t4, 0x0($t0)
    lh $t5, 0x4($t1)
    lh $t6, 0x4($t0)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    .word 0x48CB0000         # ctc2 $t3, $0
    .word 0x48CD2000         # ctc2 $t5, $4
    lh $t3, 0x4($a1)
    lh $t4, 0x4($t0)
    lh $t5, 0x0($a1)
    lh $t6, 0x0($t0)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    mtc2 $t3, $11
    mtc2 $t5, $9
    lh $t3, 0x0($t2)
    lh $t4, 0x0($t1)
    .word 0x4B70000C         # cop2 0x170000C
    lh $t5, 0x4($t2)
    mfc2 $t7, $26
    lh $t6, 0x4($t1)
    bgtz $t7, .L800BD124
     subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    .word 0x48CB0000         # ctc2 $t3, $0
    .word 0x48CD2000         # ctc2 $t5, $4
    lh $t3, 0x4($a1)
    lh $t4, 0x4($t1)
    lh $t5, 0x0($a1)
    lh $t6, 0x0($t1)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    mtc2 $t3, $11
    mtc2 $t5, $9
    lh $t3, 0x0($t0)
    lh $t4, 0x0($t2)
    .word 0x4B70000C         # cop2 0x170000C
    lh $t5, 0x4($t0)
    mfc2 $t7, $26
    lh $t6, 0x4($t2)
    bgtz $t7, .L800BD124
     subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    .word 0x48CB0000         # ctc2 $t3, $0
    .word 0x48CD2000         # ctc2 $t5, $4
    lh $t3, 0x4($a1)
    lh $t4, 0x4($t2)
    lh $t5, 0x0($a1)
    lh $t6, 0x0($t2)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    mtc2 $t3, $11
    mtc2 $t5, $9
    nop
    nop
    .word 0x4B70000C         # cop2 0x170000C
    mfc2 $t3, $26
    nop
    bgtz $t3, .L800BD124
     nop
    lh $t3, 0x0($t1)
    lh $t4, 0x0($t0)
    lh $t5, 0x2($t1)
    lh $t6, 0x2($t0)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    .word 0x48CB0000         # ctc2 $t3, $0
    .word 0x48CD1000         # ctc2 $t5, $2
    lh $t3, 0x0($t2)
    lh $t5, 0x2($t2)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t6
    mtc2 $t3, $9
    mtc2 $t5, $10
    lh $t3, 0x4($t1)
    lh $t4, 0x4($t0)
    lh $t5, 0x4($t2)
    subu $t3, $t3, $t4
    subu $t5, $t5, $t4
    .word 0x48CB2000         # ctc2 $t3, $4
    mtc2 $t5, $11
    nop
    nop
    .word 0x4B70000C         # cop2 0x170000C
    nop
    mfc2 $t3, $26
    nop
    sra $t3, $t3, 8
    beq $t3, $zero, .L800BD0F4
     nop
    lh $t4, 0x2($t0)
    nop
    mult $t3, $t4
    mfc2 $t4, $25
    nop
    sra $t4, $t4, 8
    lh $t5, 0x0($t0)
    mflo $t7
    lh $t6, 0x0($a1)
    nop
    subu $t5, $t5, $t6
    mult $t4, $t5
    nop
    mfc2 $t4, $27
    nop
    sra $t4, $t4, 8
    lh $t5, 0x4($t0)
    mflo $t2
    lh $t6, 0x4($a1)
    nop
    subu $t5, $t5, $t6
    nop
    mult $t4, $t5
    addu $t7, $t7, $t2
    mflo $t2
    nop
    addu $t7, $t7, $t2
    nop
    div $zero, $t7, $t3
    bgez $zero, .L800BD110
     nop
.L800BD0F4:
    lh $t3, 0x2($t0)
    lh $t4, 0x2($t1)
    lh $t5, 0x2($t2)
    addu $t3, $t3, $t4
    addu $t3, $t3, $t5
    ori $t4, $zero, 0x3
    div $zero, $t3, $t4
.L800BD110:
    mflo $t7
    sw $t7, 0x0($a2)
    ori $v0, $zero, 0x1
    jr $ra
     nop
.L800BD124:
    addu $v0, $zero, $zero
    jr $ra
     nop
