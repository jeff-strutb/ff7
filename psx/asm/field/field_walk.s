# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A8600 FieldSine
# WHAT IT DOES: Gives the sine of an angle.
# HOW: Reads the table of 256 pairs.
# Entry: the angle, 256 to the turn. Exit: the sine, 4096 is one.
.section .text.FieldSine, "ax", @progbits
.globl FieldSine
FieldSine:
    andi $a0, $a0, 0xFF
    sll $a0, $a0, 2
    lui $at, %hi(sine_table)
    addiu $at, $at, %lo(sine_table)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    jr $ra
     nop

# @routine field 800A8620 FieldCosine
# WHAT IT DOES: Gives the cosine of an angle.
# HOW: Reads the table of 256 pairs.
# Entry: the angle, 256 to the turn. Exit: the cosine, 4096 is one.
.section .text.FieldCosine, "ax", @progbits
.globl FieldCosine
FieldCosine:
    andi $a0, $a0, 0xFF
    sll $a0, $a0, 2
    lui $at, %hi(D_800DF122)
    addiu $at, $at, %lo(D_800DF122)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    jr $ra
     nop

# @routine field 800A8640 GetFieldDirection
# WHAT IT DOES: Gives the direction from one point to another, and how far apart they are.
# HOW: Divides both sides by the distance, which gives 128 steps, and looks the shorter side up in a table of
#      angles; the signs say which eighth of the circle it is. Points in one place divide by zero.
# Entry: the two points, where the distance goes. Exit: the direction, 256 to the turn.
.section .text.GetFieldDirection, "ax", @progbits
.globl GetFieldDirection
GetFieldDirection:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($a1)
    lw $v0, 0x0($a0)
    nop
    subu $s2, $v1, $v0
    mult $s2, $s2
    lw $v1, 0x4($a1)
    lw $v0, 0x4($a0)
    mflo $a0
    subu $s1, $v1, $v0
    mult $s1, $s1
    addu $s0, $a2, $zero
    mflo $v0
    addu $a0, $a0, $v0
    jal SquareRoot0
     sw $a0, 0x0($s0)
    addu $a0, $v0, $zero
    sll $v0, $s2, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A86A8
     nop
    break 7
.L800A86A8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A86C0
     lui $at, 0x8000
    bne $v0, $at, .L800A86C0
     nop
    break 6
.L800A86C0:
    mflo $v1
    nop
    bgez $v1, .L800A86D4
     sw $a0, 0x0($s0)
    addiu $v1, $v1, 0x1F
.L800A86D4:
    sll $v0, $s1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A86E8
     nop
    break 7
.L800A86E8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A8700
     lui $at, 0x8000
    bne $v0, $at, .L800A8700
     nop
    break 6
.L800A8700:
    mflo $a0
    nop
    bgez $a0, .L800A8714
     sra $s2, $v1, 5
    addiu $a0, $a0, 0x1F
.L800A8714:
    mult $s2, $s2
    mflo $v1
    sra $s1, $a0, 5
    mult $s1, $s1
    mflo $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A87B4
     nop
    blez $s2, .L800A8778
     nop
    blez $s1, .L800A8760
     sll $v1, $s1, 1
    sll $v0, $s1, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800A8838
     addiu $v0, $v0, 0x40
.L800A8760:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A8834
     subu $v0, $zero, $v0
.L800A8778:
    blez $s1, .L800A879C
     sll $v1, $s1, 1
    sll $v0, $s1, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800A8830
     addiu $v0, $zero, -0x80
.L800A879C:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A8834
     addiu $v0, $v0, -0x80
.L800A87B4:
    blez $s1, .L800A87F8
     nop
    blez $s2, .L800A87E0
     sll $v1, $s2, 1
    sll $v0, $s2, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800A8830
     ori $v0, $zero, 0x40
.L800A87E0:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A8834
     addiu $v0, $v0, 0x40
.L800A87F8:
    blez $s2, .L800A8818
     sll $v0, $s2, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800A8834
     addiu $v0, $v0, -0x40
.L800A8818:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    sll $v1, $s2, 1
    subu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    addiu $v0, $zero, -0x40
.L800A8830:
    subu $v0, $v0, $v1
.L800A8834:
    addiu $v0, $v0, 0x40
.L800A8838:
    andi $v0, $v0, 0xFF
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800A8858 AimFieldModelAtGoal
# WHAT IT DOES: Turns a model toward the place a script sends it to, and says when it is there.
# HOW: Compares squares of distances. Within one step it is put on the place itself.
# Entry: the model, how much further off than its radius it may stop (0: go to the place).
# Exit: 1 while it still has to walk, 0 when it has arrived.
.section .text.AimFieldModelAtGoal, "ax", @progbits
.globl AimFieldModelAtGoal
AimFieldModelAtGoal:
    addiu $sp, $sp, -0x40
    sw $s0, 0x38($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x3C($sp)
    lw $v0, 0xC($s0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x10($sp)
    lw $a0, 0x10($s0)
    nop
    sra $a0, $a0, 12
    sw $a0, 0x14($sp)
    lw $v1, 0x78($s0)
    nop
    sra $v1, $v1, 12
    subu $v0, $v1, $v0
    mult $v0, $v0
    sw $v1, 0x20($sp)
    lw $v0, 0x7C($s0)
    mflo $a2
    sra $v0, $v0, 12
    subu $a0, $v0, $a0
    mult $a0, $a0
    sll $a1, $a1, 16
    sw $v0, 0x24($sp)
    lhu $v0, 0x6C($s0)
    mflo $v1
    sra $a1, $a1, 16
    addu $v0, $v0, $a1
    mult $v0, $v0
    addu $a2, $a2, $v1
    sw $a2, 0x30($sp)
    mflo $v0
    beq $a1, $zero, .L800A88F0
     addiu $v0, $v0, 0x1000
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800A8954
     addu $v0, $zero, $zero
.L800A88F0:
    lhu $v0, 0x70($s0)
    nop
    mult $v0, $v0
    lw $v1, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A891C
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L800A8934
     addiu $a0, $sp, 0x10
.L800A891C:
    lw $v1, 0x78($s0)
    lw $a0, 0x7C($s0)
    addu $v0, $zero, $zero
    sw $v1, 0xC($s0)
    j .L800A8954
     sw $a0, 0x10($s0)
.L800A8934:
    addiu $a1, $sp, 0x20
    jal GetFieldDirection
     addiu $a2, $sp, 0x30
    lbu $v1, 0x35($s0)
    nop
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1
    sb $v1, 0x36($s0)
.L800A8954:
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine field 800A8968 FollowWalkmeshToPoint
# WHAT IT DOES: Finds the triangle of the ground a point lies on, going from triangle to triangle.
# HOW: Tests the point against the three edges. Where it lies outside, it goes on in the neighbour there; no
#      neighbour, or one that is locked, is a wall. Then the edge and its number are kept.
# Entry: the triangle to start from, which is changed; the point, 20.12, which gets its height; the way the
#        model goes; where the wall's direction goes.
# Exit: 0 when there is no wall, else 8 or -8, the way to turn to slide along it.
.section .text.FollowWalkmeshToPoint, "ax", @progbits
.globl FollowWalkmeshToPoint
FollowWalkmeshToPoint:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a3, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s5)
    nop
    bgez $v0, .L800A89B0
     lui $s0, %hi(D_1F800024)
    addiu $v0, $v0, 0xFFF
.L800A89B0:
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    lw $v0, 0x4($s5)
    nop
    bgez $v0, .L800A89D0
     nop
    addiu $v0, $v0, 0xFFF
.L800A89D0:
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    ori $v0, $zero, 0xFFFF
    lui $at, %hi(D_1F800038)
    sw $zero, %lo(D_1F800038)($at)
    lui $at, %hi(blocked_triangle)
    sh $v0, %lo(blocked_triangle)($at)
.L800A89F0:
    lhu $v0, 0x0($s2)
    addu $a0, $s0, $zero
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    addiu $a1, $a2, 0x8
    addu $a1, $a1, $v0
    jal TriangleSide
     addu $a2, $a2, $v0
    lhu $v0, 0x0($s2)
    addiu $a0, $s0, %lo(D_1F800010)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    addiu $a1, $a2, 0x10
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    addiu $a2, $a2, 0x8
    addu $a1, $a1, $v0
    jal TriangleSide
     addu $a2, $a2, $v0
    lhu $v0, 0x0($s2)
    addiu $a0, $s0, %lo(D_1F800020)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    sll $a2, $a2, 3
    addu $a1, $a2, $v0
    addiu $a2, $a2, 0x10
    jal TriangleSide
     addu $a2, $a2, $v0
    lhu $v1, 0x0($s2)
    lw $a1, %lo(D_1F800030)($s0)
    sll $v0, $v1, 1
    addu $t3, $v0, $v1
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    sll $a0, $t3, 3
    addu $a0, $a0, $v0
    lh $v0, 0x0($a0)
    lw $v1, %lo(D_1F800004)($s0)
    subu $v0, $a1, $v0
    mult $v0, $v1
    lw $a2, %lo(D_1F800034)($s0)
    lh $v0, 0x2($a0)
    mflo $a3
    lw $v1, %lo(D_1F800000)($s0)
    subu $v0, $a2, $v0
    mult $v0, $v1
    lh $v0, 0x8($a0)
    mflo $t2
    lw $v1, %lo(D_1F800014)($s0)
    subu $v0, $a1, $v0
    mult $v0, $v1
    lh $v0, 0xA($a0)
    mflo $t1
    lw $v1, %lo(D_1F800010)($s0)
    subu $v0, $a2, $v0
    mult $v0, $v1
    lh $v1, 0x10($a0)
    mflo $t0
    lw $v0, %lo(D_1F800024)($s0)
    subu $a1, $a1, $v1
    mult $a1, $v0
    lh $v1, 0x12($a0)
    mflo $a0
    lw $v0, %lo(D_1F800020)($s0)
    subu $a2, $a2, $v1
    mult $a2, $v0
    subu $a3, $a3, $t2
    subu $t1, $t1, $t0
    mflo $v0
    bltz $a3, .L800A8B3C
     subu $a0, $a0, $v0
    bltz $t1, .L800A8C0C
     nop
    bgez $a0, .L800A8D98
     nop
    j .L800A8C04
     nop
.L800A8B3C:
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    sll $v0, $t3, 1
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A8B8C
     sra $v0, $v0, 19
    lui $at, %hi(D_8009ACA6)
    addiu $at, $at, %lo(D_8009ACA6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800A8D1C
     nop
.L800A8B8C:
    lw $v0, %lo(D_1F800000)($s0)
    nop
    sw $v0, 0x0($s1)
    lw $v0, %lo(D_1F800004)($s0)
    nop
    sw $v0, 0x4($s1)
    lw $v0, %lo(D_1F800008)($s0)
    nop
    sw $v0, 0x8($s1)
    lw $v1, %lo(D_1F800000)($s0)
    lw $v0, 0x0($s4)
    nop
    mult $v1, $v0
    lw $a0, %lo(D_1F800004)($s0)
    mflo $v1
    lw $v0, 0x4($s4)
    nop
    mult $a0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    bltz $v1, .L800A8BE8
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A8BE8:
    lhu $v0, 0x0($s2)
    lui $at, %hi(blocked_side)
    sh $zero, %lo(blocked_side)($at)
    lui $at, %hi(blocked_triangle)
    sh $v0, %lo(blocked_triangle)($at)
    j .L800A8D9C
     addu $a0, $s0, $zero
.L800A8C04:
    bgez $t1, .L800A8CC4
     nop
.L800A8C0C:
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    sll $v0, $t3, 1
    addu $v0, $v0, $v1
    lhu $a0, 0x2($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A8C5C
     sra $v0, $v0, 19
    lui $at, %hi(D_8009ACA6)
    addiu $at, $at, %lo(D_8009ACA6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800A8D1C
     nop
.L800A8C5C:
    lw $v0, %lo(D_1F800010)($s0)
    nop
    sw $v0, 0x0($s1)
    lw $v0, %lo(D_1F800014)($s0)
    nop
    sw $v0, 0x4($s1)
    lw $v0, %lo(D_1F800018)($s0)
    nop
    sw $v0, 0x8($s1)
    lw $v1, %lo(D_1F800010)($s0)
    lw $v0, 0x0($s4)
    nop
    mult $v1, $v0
    lw $a0, %lo(D_1F800014)($s0)
    mflo $v1
    lw $v0, 0x4($s4)
    nop
    mult $a0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    bltz $v1, .L800A8CB8
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A8CB8:
    lhu $v1, 0x0($s2)
    j .L800A8D88
     ori $v0, $zero, 0x1
.L800A8CC4:
    bgez $a0, .L800A89F0
     sll $v0, $t3, 1
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    nop
    addu $v0, $v0, $v1
    lhu $a0, 0x4($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A8D24
     sra $v0, $v0, 19
    lui $at, %hi(D_8009ACA6)
    addiu $at, $at, %lo(D_8009ACA6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L800A8D24
     nop
.L800A8D1C:
    j .L800A89F0
     sh $a0, 0x0($s2)
.L800A8D24:
    lw $v0, %lo(D_1F800020)($s0)
    nop
    sw $v0, 0x0($s1)
    lw $v0, %lo(D_1F800024)($s0)
    nop
    sw $v0, 0x4($s1)
    lw $v0, %lo(D_1F800028)($s0)
    nop
    sw $v0, 0x8($s1)
    lw $v1, %lo(D_1F800020)($s0)
    lw $v0, 0x0($s4)
    nop
    mult $v1, $v0
    lw $a0, %lo(D_1F800024)($s0)
    mflo $v1
    lw $v0, 0x4($s4)
    nop
    mult $a0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    bltz $v1, .L800A8D80
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A8D80:
    lhu $v1, 0x0($s2)
    ori $v0, $zero, 0x2
.L800A8D88:
    lui $at, %hi(blocked_side)
    sh $v0, %lo(blocked_side)($at)
    lui $at, %hi(blocked_triangle)
    sh $v1, %lo(blocked_triangle)($at)
.L800A8D98:
    addu $a0, $s0, $zero
.L800A8D9C:
    ori $a1, $s0, 0x10
    lhu $v0, 0x0($s2)
    ori $a2, $a0, 0x30
    sll $a3, $v0, 1
    addu $a3, $a3, $v0
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    sll $a3, $a3, 3
    jal TriangleHeight
     addu $a3, $a3, $v0
    sw $v0, 0x8($s5)
    addu $v0, $s3, $zero
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800A8DF4 TriangleSide
# WHAT IT DOES: Gives the way from one corner of a triangle to another.
# HOW: Subtracts part by part.
# Entry: where the result goes, the end, the start. Exit: nothing.
.section .text.TriangleSide, "ax", @progbits
.globl TriangleSide
TriangleSide:
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    jr $ra
     sw $v0, 0x8($a0)

# @routine field 800A8E34 TriangleHeight
# WHAT IT DOES: Gives the height of a triangle under a point.
# HOW: The product of two edges is upright on the triangle; the plane through its first corner gives the height.
#      The first edge is overwritten with that corner.
# Entry: two edges, the point, the first corner. Exit: the height.
.section .text.TriangleHeight, "ax", @progbits
.globl TriangleHeight
TriangleHeight:
    lw $v0, 0x4($a0)
    lw $v1, 0x8($a1)
    subu $v0, $zero, $v0
    mult $v0, $v1
    lw $t0, 0x4($a1)
    mflo $v1
    lw $v0, 0x8($a0)
    nop
    mult $t0, $v0
    addiu $sp, $sp, -0x10
    mflo $v0
    addu $v1, $v1, $v0
    sw $v1, 0x0($sp)
    lw $v0, 0x8($a0)
    lw $v1, 0x0($a1)
    subu $v0, $zero, $v0
    mult $v0, $v1
    lw $t0, 0x0($a0)
    mflo $v1
    lw $v0, 0x8($a1)
    nop
    mult $t0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    sw $v1, 0x4($sp)
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a1)
    subu $v0, $zero, $v0
    mult $v0, $v1
    lw $a1, 0x0($a1)
    mflo $v1
    lw $v0, 0x4($a0)
    nop
    mult $a1, $v0
    mflo $v0
    addu $v1, $v1, $v0
    sw $v1, 0x8($sp)
    lh $v0, 0x0($a3)
    nop
    sw $v0, 0x0($a0)
    lh $v0, 0x2($a3)
    nop
    sw $v0, 0x4($a0)
    lh $a1, 0x4($a3)
    lw $v0, 0x0($a0)
    sw $a1, 0x8($a0)
    lw $t0, 0x0($sp)
    nop
    mult $t0, $v0
    lw $v1, 0x4($a0)
    mflo $v0
    lw $t1, 0x4($sp)
    nop
    mult $t1, $v1
    mflo $t2
    lw $a0, 0x8($sp)
    nop
    mult $a0, $a1
    mflo $a3
    lw $v1, 0x0($a2)
    nop
    mult $t0, $v1
    mflo $a1
    lw $v1, 0x4($a2)
    nop
    mult $t1, $v1
    addu $v0, $v0, $t2
    addu $v0, $v0, $a3
    mflo $v1
    subu $v0, $v0, $a1
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A8F60
     nop
    break 7
.L800A8F60:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A8F78
     lui $at, 0x8000
    bne $v0, $at, .L800A8F78
     nop
    break 6
.L800A8F78:
    mflo $v0
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800A8F88 StepFieldModel
# WHAT IT DOES: Moves one model a step the way it faces, unless something is in the way.
# HOW: Takes the slope of the triangle it stands on, so that a step on a slope is shorter, and tries the step
#      straight on and 32 steps of angle to both sides. When only one side is blocked it turns the model by 8
#      and tries again, up to 16 times, twice for the player while playerSlideOff is 1. For the player it also
#      tests the lines, the gateways and the lines that switch layers.
# Entry: the model's number. Exit: 1 when it moved, else 0; the model's place and direction are changed.
.section .text.StepFieldModel, "ax", @progbits
.globl StepFieldModel
StepFieldModel:
    addiu $sp, $sp, -0x78
    addu $t0, $a0, $zero
    sw $s1, 0x54($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x40
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $s0, 0x1F80
    sh $v0, 0x10($sp)
    lhu $v1, 0x10($sp)
    ori $s0, $s0, 0x60
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v1, 0x8($v0)
    lh $a1, 0x0($v0)
    lui $a0, 0x1F80
    subu $v1, $v1, $a1
    sw $v1, 0x0($s1)
    lh $v1, 0xA($v0)
    lh $a1, 0x2($v0)
    ori $a0, $a0, 0x40
    subu $v1, $v1, $a1
    lui $at, %hi(D_1F800044)
    sw $v1, %lo(D_1F800044)($at)
    lh $v1, 0xC($v0)
    lh $a2, 0x4($v0)
    lui $a1, 0x1F80
    subu $v1, $v1, $a2
    lui $at, %hi(D_1F800048)
    sw $v1, %lo(D_1F800048)($at)
    lh $v1, 0x10($v0)
    lh $a2, 0x8($v0)
    ori $a1, $a1, 0x50
    subu $v1, $v1, $a2
    lui $at, %hi(D_1F800050)
    sw $v1, %lo(D_1F800050)($at)
    lh $v1, 0x12($v0)
    lh $a3, 0xA($v0)
    lui $a2, 0x1F80
    subu $v1, $v1, $a3
    lui $at, %hi(D_1F800054)
    sw $v1, %lo(D_1F800054)($at)
    lh $v1, 0x14($v0)
    lh $v0, 0xC($v0)
    sh $t0, 0x18($sp)
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F800058)
    sw $v1, %lo(D_1F800058)($at)
    jal OuterProduct0
     ori $a2, $a2, 0x60
    lw $v0, 0x0($s0)
    nop
    bgez $v0, .L800A90B4
     nop
    addiu $v0, $v0, 0xFF
.L800A90B4:
    lui $v1, %hi(D_1F800064)
    lw $v1, %lo(D_1F800064)($v1)
    sra $v0, $v0, 8
    bgez $v1, .L800A90CC
     sw $v0, 0x0($s0)
    addiu $v1, $v1, 0xFF
.L800A90CC:
    lui $a2, %hi(D_1F800068)
    lw $a2, %lo(D_1F800068)($a2)
    sra $v0, $v1, 8
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
    bgez $a2, .L800A90EC
     lui $a0, 0x1F80
    addiu $a2, $a2, 0xFF
.L800A90EC:
    ori $a0, $a0, 0x60
    lui $a1, 0x1F80
    sra $v0, $a2, 8
    lui $at, %hi(D_1F800068)
    sw $v0, %lo(D_1F800068)($at)
    jal func_8003A08C
     ori $a1, $a1, 0x60
    lw $v0, 0x0($s0)
    nop
    mult $v0, $v0
    mflo $v1
    bgez $v1, .L800A9124
     nop
    addiu $v1, $v1, 0xFFF
.L800A9124:
    lui $v0, %hi(D_1F800068)
    lw $v0, %lo(D_1F800068)($v0)
    nop
    mult $v0, $v0
    mflo $a0
    bgez $a0, .L800A9144
     sra $v0, $v1, 12
    addiu $a0, $a0, 0xFFF
.L800A9144:
    sra $a0, $a0, 12
    jal SquareRoot12
     addu $a0, $v0, $a0
    lui $a0, %hi(D_1F800068)
    lw $a0, %lo(D_1F800068)($a0)
    nop
    sll $v1, $a0, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A9170
     nop
    break 7
.L800A9170:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A9188
     lui $at, 0x8000
    bne $v1, $at, .L800A9188
     nop
    break 6
.L800A9188:
    mflo $v1
    lui $v0, %hi(D_1F800064)
    lw $v0, %lo(D_1F800064)($v0)
    nop
    mult $v0, $v0
    mflo $v0
    bgez $v0, .L800A91AC
     sw $v1, 0x0($s0)
    addiu $v0, $v0, 0xFFF
.L800A91AC:
    mult $a0, $a0
    mflo $a0
    bgez $a0, .L800A91C0
     sra $v0, $v0, 12
    addiu $a0, $a0, 0xFFF
.L800A91C0:
    sra $a0, $a0, 12
    jal SquareRoot12
     addu $a0, $v0, $a0
    lui $v1, %hi(D_1F800068)
    lw $v1, %lo(D_1F800068)($v1)
    nop
    sll $v1, $v1, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A91EC
     nop
    break 7
.L800A91EC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A9204
     lui $at, 0x8000
    bne $v1, $at, .L800A9204
     nop
    break 6
.L800A9204:
    mflo $v1
    lw $v0, 0x0($s0)
    nop
    slti $v0, $v0, 0x1001
    lui $at, %hi(D_1F800064)
    sw $v1, %lo(D_1F800064)($at)
    bne $v0, $zero, .L800A9228
     ori $v0, $zero, 0x1000
    sw $v0, 0x0($s0)
.L800A9228:
    lw $v0, 0x0($s0)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A9240
     addiu $v0, $zero, -0x1000
    sw $v0, 0x0($s0)
.L800A9240:
    slti $v0, $v1, 0x1001
    bne $v0, $zero, .L800A9254
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
.L800A9254:
    lw $v0, 0x24($s1)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A926C
     addiu $v0, $zero, -0x1000
    sw $v0, 0x24($s1)
.L800A926C:
    lw $v0, 0x28($s1)
    nop
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L800A9284
     ori $v0, $zero, 0x1000
    sw $v0, 0x28($s1)
.L800A9284:
    lw $v0, 0x28($s1)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A929C
     addiu $v0, $zero, -0x1000
    sw $v0, 0x28($s1)
.L800A929C:
    lw $t3, 0x20($s1)
    nop
    bgez $t3, .L800A92B4
     sw $t3, 0x38($sp)
    subu $t3, $zero, $t3
    sw $t3, 0x38($sp)
.L800A92B4:
    lw $t3, 0x24($s1)
    nop
    bgez $t3, .L800A92CC
     sw $t3, 0x40($sp)
    subu $t3, $zero, $t3
    sw $t3, 0x40($sp)
.L800A92CC:
    addu $s7, $zero, $zero
    lhu $t3, 0x18($sp)
    addiu $s2, $s1, 0x40
    sll $v0, $t3, 16
    sra $s3, $v0, 16
    sll $v0, $s3, 5
    addu $v0, $v0, $s3
    sll $s0, $v0, 2
    addiu $t3, $s1, 0x50
    sw $t3, 0x48($sp)
.L800A92F4:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s3, $v0, .L800A9338
     addiu $s7, $s7, 0x1
    lui $v1, %hi(playerSlideOff)
    lbu $v1, %lo(playerSlideOff)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A933C
     sltiu $v0, $s7, 0x11
    sltiu $v0, $s7, 0x3
    bne $v0, $zero, .L800A9344
     nop
    lui $at, %hi(playerSlideOff)
    sb $zero, %lo(playerSlideOff)($at)
    j .L800A98F0
     nop
.L800A9338:
    sltiu $v0, $s7, 0x11
.L800A933C:
    beq $v0, $zero, .L800A98F0
     nop
.L800A9344:
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldSine
     nop
    sll $v0, $v0, 16
    lw $t3, 0x38($sp)
    sra $v0, $v0, 16
    mult $v0, $t3
    mflo $v0
    bgez $v0, .L800A937C
     nop
    addiu $v0, $v0, 0xFFF
.L800A937C:
    sra $v0, $v0, 12
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldCosine
     nop
    sll $v0, $v0, 16
    lw $t3, 0x40($sp)
    sra $v0, $v0, 16
    mult $v0, $t3
    mflo $v0
    subu $v0, $zero, $v0
    bgez $v0, .L800A93C0
     nop
    addiu $v0, $v0, 0xFFF
.L800A93C0:
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074F14)
    addiu $at, $at, %lo(D_80074F14)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $v0, 0x30($s1)
    nop
    mult $v1, $v0
    mflo $v0
    bgez $v0, .L800A93F4
     nop
    addiu $v0, $v0, 0xFF
.L800A93F4:
    sra $v0, $v0, 8
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074F14)
    addiu $at, $at, %lo(D_80074F14)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $v0, 0x34($s1)
    nop
    mult $v1, $v0
    mflo $v0
    bgez $v0, .L800A9428
     nop
    addiu $v0, $v0, 0xFF
.L800A9428:
    sra $v0, $v0, 8
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lw $v1, 0x30($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lw $v1, 0x34($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x38($s1)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x20
    jal FieldSine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x20
    jal FieldCosine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addu $a1, $s2, $zero
    lw $a2, 0x48($sp)
    lw $t1, 0x50($s1)
    lw $t0, 0x38($s1)
    lw $v1, 0x34($s1)
    addiu $a3, $s1, 0x10
    sw $t0, 0x48($s1)
    mflo $v0
    sw $v0, 0x54($s1)
    lw $v0, 0x30($s1)
    lw $t2, 0x54($s1)
    addu $v0, $v0, $t1
    addu $v1, $v1, $t2
    sw $v0, 0x40($s1)
    jal FollowWalkmeshToPoint
     sw $v1, 0x44($s1)
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    jal TouchesOtherFieldModel
     sw $v0, 0x20($sp)
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x10($sp)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    sltu $v0, $zero, $v0
    sw $v0, 0x28($sp)
    addiu $a0, $a0, -0x20
    jal FieldSine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, -0x20
    jal FieldCosine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addu $a1, $s2, $zero
    lw $a2, 0x48($sp)
    lw $t1, 0x50($s1)
    lw $t0, 0x38($s1)
    lw $v1, 0x34($s1)
    addiu $a3, $s1, 0x20
    sw $t0, 0x48($s1)
    mflo $v0
    sw $v0, 0x54($s1)
    lw $v0, 0x30($s1)
    lw $t2, 0x54($s1)
    addu $v0, $v0, $t1
    addu $v1, $v1, $t2
    sw $v0, 0x40($s1)
    jal FollowWalkmeshToPoint
     sw $v1, 0x44($s1)
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    jal TouchesOtherFieldModel
     addu $fp, $v0, $zero
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x10($sp)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldSine
     sltu $s6, $zero, $v0
    sll $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldCosine
     addu $s4, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    addu $a1, $s2, $zero
    lw $a2, 0x48($sp)
    lw $t1, 0x50($s1)
    lw $t0, 0x38($s1)
    lw $v1, 0x34($s1)
    addu $a3, $s1, $zero
    sw $t0, 0x48($s1)
    mflo $v0
    sw $v0, 0x54($s1)
    lw $v0, 0x30($s1)
    lw $t2, 0x54($s1)
    addu $v0, $v0, $t1
    addu $v1, $v1, $t2
    sw $v0, 0x40($s1)
    jal FollowWalkmeshToPoint
     sw $v1, 0x44($s1)
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    jal TouchesOtherFieldModel
     addu $s5, $v0, $zero
    beq $v0, $zero, .L800A9740
     sltiu $v0, $s5, 0x1
    sll $s4, $v0, 3
.L800A9740:
    bne $s5, $zero, .L800A9780
     nop
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A9780
     nop
    bne $fp, $zero, .L800A9780
     nop
    bne $s4, $zero, .L800A9780
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A9780
     nop
    beq $s6, $zero, .L800A98F0
     nop
.L800A9780:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s3, $v0, .L800A97D0
     nop
    lui $v0, %hi(D_8009AC26)
    lbu $v0, %lo(D_8009AC26)($v0)
    nop
    bne $v0, $zero, .L800A97D0
     nop
    bne $s4, $zero, .L800A98F0
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A98F0
     nop
    bne $s6, $zero, .L800A98F0
     nop
    j .L800A9850
     nop
.L800A97D0:
    beq $s5, $zero, .L800A9808
     nop
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A9808
     nop
    bne $fp, $zero, .L800A9808
     nop
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    j .L800A9840
     subu $v0, $v0, $s5
.L800A9808:
    beq $s4, $zero, .L800A9850
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A9850
     nop
    bne $s6, $zero, .L800A9850
     nop
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    subu $v0, $v0, $s4
.L800A9840:
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800A9850:
    lw $t3, 0x20($sp)
    nop
    beq $t3, $zero, .L800A9870
     nop
    bne $fp, $zero, .L800A98F0
     nop
    j .L800A9880
     nop
.L800A9870:
    lw $t3, 0x28($sp)
    nop
    beq $t3, $zero, .L800A98B0
     nop
.L800A9880:
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xF8
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800A92F4
     nop
.L800A98B0:
    bne $fp, $zero, .L800A98C0
     nop
    beq $s6, $zero, .L800A92F4
     nop
.L800A98C0:
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(D_80074EDA)
    addiu $at, $at, %lo(D_80074EDA)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800A92F4
     nop
.L800A98F0:
    lui $s7, %hi(D_80074F16)
    addiu $s7, $s7, %lo(D_80074F16)
    addiu $s2, $s1, 0x30
    addu $a1, $s2, $zero
    addiu $a2, $s1, 0x50
    lhu $t3, 0x18($sp)
    addu $a3, $s1, $zero
    sll $s0, $t3, 16
    sra $s0, $s0, 16
    sll $v0, $s0, 5
    addu $v0, $v0, $s0
    sll $s3, $v0, 2
    jal FollowWalkmeshToPoint
     addu $a0, $s3, $s7
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    nop
    bne $s0, $v1, .L800A99AC
     sw $v0, 0x30($sp)
    lui $v0, %hi(D_8009AC26)
    lbu $v0, %lo(D_8009AC26)($v0)
    nop
    bne $v0, $zero, .L800A99AC
     addiu $v0, $s7, -0x72
    addu $s0, $s3, $v0
    addu $a0, $s0, $zero
    lui $a1, %hi(watch_lines)
    addiu $a1, $a1, %lo(watch_lines)
    jal TouchFieldLines
     addu $a2, $s2, $zero
    lui $v1, %hi(D_8009AC2A)
    lbu $v1, %lo(D_8009AC2A)($v1)
    lui $at, %hi(playerSlideOff)
    sb $v0, %lo(playerSlideOff)($at)
    bne $v1, $zero, .L800A9998
     addu $a0, $s0, $zero
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    addu $a2, $s2, $zero
    jal TouchFieldExits
     addiu $a1, $a1, 0x38
    addu $a0, $s0, $zero
.L800A9998:
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    addu $a2, $s2, $zero
    jal TouchBackgroundTriggers
     addiu $a1, $a1, 0x158
.L800A99AC:
    bne $s5, $zero, .L800A9B30
     addu $v0, $zero, $zero
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A9B30
     nop
    bne $fp, $zero, .L800A9B30
     nop
    bne $s4, $zero, .L800A9B30
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A9B30
     nop
    bne $s6, $zero, .L800A9B30
     nop
    lw $t3, 0x30($sp)
    nop
    bne $t3, $zero, .L800A9B30
     nop
    lhu $t3, 0x18($sp)
    nop
    sll $v0, $t3, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lw $v1, 0x30($s1)
    sll $a1, $v0, 2
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $a1
    sw $v1, 0x0($at)
    lw $v0, 0x34($s1)
    nop
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    lw $v0, 0x38($s1)
    lui $at, %hi(D_80074F01)
    addiu $at, $at, %lo(D_80074F01)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 12
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    bne $v1, $zero, .L800A9B30
     ori $v0, $zero, 0x1
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $a0, $v0, .L800A9B30
     ori $v0, $zero, 0x1
    lui $v0, %hi(buttons_held)
    lw $v0, %lo(buttons_held)($v0)
    ori $v1, $zero, 0x10
    lui $at, %hi(D_80074F04)
    addiu $at, $at, %lo(D_80074F04)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A9AC8
     sll $v0, $a0, 3
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    lui $a2, %hi(D_8009AC24)
    addiu $a2, $a2, %lo(D_8009AC24)
    j .L800A9ADC
     addu $v0, $v0, $v1
.L800A9AC8:
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    lui $a2, %hi(D_8009AC22)
    addiu $a2, $a2, %lo(D_8009AC22)
    addu $v0, $v0, $v1
.L800A9ADC:
    lbu $v1, 0x4($v0)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    lh $v0, 0x0($a2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A9B18
     addu $a0, $zero, $zero
    lbu $a0, 0x0($a2)
.L800A9B18:
    nop
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $a1
    sb $a0, 0x0($at)
    ori $v0, $zero, 0x1
.L800A9B30:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine field 800A9B64 TouchesOtherFieldModel
# WHAT IT DOES: Says whether another model stands where a model wants to go.
# HOW: Looks at every solid model within 127 of its height and compares the square of the distance with that
#      of the half sum of both radii. The ones the player bumps into are marked.
# Entry: the model's number, the point, 20.12 but for its height. Exit: 1 when one is in the way, else 0.
.section .text.TouchesOtherFieldModel, "ax", @progbits
.globl TouchesOtherFieldModel
TouchesOtherFieldModel:
    addiu $sp, $sp, -0x8
    addu $a3, $a1, $zero
    addu $t0, $zero, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a1, %hi(D_8009AC1C)
    addiu $a1, $a1, %lo(D_8009AC1C)
    lh $v1, 0x0($a1)
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $v0
    lhu $t3, 0x0($at)
    blez $v1, .L800A9CD8
     addu $t2, $zero, $zero
    addu $t1, $a0, $zero
    addu $t4, $a1, $zero
    sll $v0, $t0, 16
.L800A9BB4:
    sra $v1, $v0, 16
    beq $v1, $t1, .L800A9CBC
     addiu $v0, $t0, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a2, $v0, 2
    lui $at, %hi(D_80074EFD)
    addiu $at, $at, %lo(D_80074EFD)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A9CBC
     addiu $v0, $t0, 0x1
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    lw $v1, 0x8($a3)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7E
    sltiu $v0, $v0, 0xFE
    beq $v0, $zero, .L800A9CBC
     addiu $v0, $t0, 0x1
    lui $at, %hi(D_80074F10)
    addiu $at, $at, %lo(D_80074F10)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    nop
    addu $a0, $t3, $a0
    sra $a0, $a0, 1
    mult $a0, $a0
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    lw $v1, 0x0($a3)
    mflo $a0
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    lw $a1, 0x4($a3)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    mflo $v1
    subu $v0, $v0, $a1
    sra $v0, $v0, 12
    mult $v0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800A9CBC
     addiu $v0, $t0, 0x1
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $t1, $v0, .L800A9CB8
     ori $t2, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80074EFC)
    addiu $at, $at, %lo(D_80074EFC)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
.L800A9CB8:
    addiu $v0, $t0, 0x1
.L800A9CBC:
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    lh $v1, 0x0($t4)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A9BB4
     sll $v0, $t0, 16
.L800A9CD8:
    addu $v0, $t2, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
