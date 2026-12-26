# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A7954 FieldSine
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

# @routine field 800A7974 FieldCosine
# WHAT IT DOES: Gives the cosine of an angle.
# HOW: Reads the table of 256 pairs.
# Entry: the angle, 256 to the turn. Exit: the cosine, 4096 is one.
.section .text.FieldCosine, "ax", @progbits
.globl FieldCosine
FieldCosine:
    andi $a0, $a0, 0xFF
    sll $a0, $a0, 2
    lui $at, %hi(D_800D4DC2)
    addiu $at, $at, %lo(D_800D4DC2)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    jr $ra
     nop

# @routine field 800A7994 GetFieldDirection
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
    bne $a0, $zero, .L800A79FC
     nop
    break 7
.L800A79FC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A7A14
     lui $at, 0x8000
    bne $v0, $at, .L800A7A14
     nop
    break 6
.L800A7A14:
    mflo $v1
    nop
    bgez $v1, .L800A7A28
     sw $a0, 0x0($s0)
    addiu $v1, $v1, 0x1F
.L800A7A28:
    sll $v0, $s1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A7A3C
     nop
    break 7
.L800A7A3C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A7A54
     lui $at, 0x8000
    bne $v0, $at, .L800A7A54
     nop
    break 6
.L800A7A54:
    mflo $a0
    nop
    bgez $a0, .L800A7A68
     sra $s2, $v1, 5
    addiu $a0, $a0, 0x1F
.L800A7A68:
    mult $s2, $s2
    mflo $v1
    sra $s1, $a0, 5
    mult $s1, $s1
    mflo $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A7B08
     nop
    blez $s2, .L800A7ACC
     nop
    blez $s1, .L800A7AB4
     sll $v1, $s1, 1
    sll $v0, $s1, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800A7B8C
     addiu $v0, $v0, 0x40
.L800A7AB4:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A7B88
     subu $v0, $zero, $v0
.L800A7ACC:
    blez $s1, .L800A7AF0
     sll $v1, $s1, 1
    sll $v0, $s1, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800A7B84
     addiu $v0, $zero, -0x80
.L800A7AF0:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A7B88
     addiu $v0, $v0, -0x80
.L800A7B08:
    blez $s1, .L800A7B4C
     nop
    blez $s2, .L800A7B34
     sll $v1, $s2, 1
    sll $v0, $s2, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800A7B84
     ori $v0, $zero, 0x40
.L800A7B34:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    subu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    j .L800A7B88
     addiu $v0, $v0, 0x40
.L800A7B4C:
    blez $s2, .L800A7B6C
     sll $v0, $s2, 1
    lui $at, %hi(arctangent_table)
    addiu $at, $at, %lo(arctangent_table)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800A7B88
     addiu $v0, $v0, -0x40
.L800A7B6C:
    lui $v0, %hi(arctangent_table)
    addiu $v0, $v0, %lo(arctangent_table)
    sll $v1, $s2, 1
    subu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    addiu $v0, $zero, -0x40
.L800A7B84:
    subu $v0, $v0, $v1
.L800A7B88:
    addiu $v0, $v0, 0x40
.L800A7B8C:
    andi $v0, $v0, 0xFF
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800A7BAC AimFieldModelAtGoal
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
    beq $a1, $zero, .L800A7C44
     addiu $v0, $v0, 0x1000
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800A7CA8
     addu $v0, $zero, $zero
.L800A7C44:
    lhu $v0, 0x70($s0)
    nop
    mult $v0, $v0
    lw $v1, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A7C70
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L800A7C88
     addiu $a0, $sp, 0x10
.L800A7C70:
    lw $v1, 0x78($s0)
    lw $a0, 0x7C($s0)
    addu $v0, $zero, $zero
    sw $v1, 0xC($s0)
    j .L800A7CA8
     sw $a0, 0x10($s0)
.L800A7C88:
    addiu $a1, $sp, 0x20
    jal GetFieldDirection
     addiu $a2, $sp, 0x30
    lbu $v1, 0x35($s0)
    nop
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1
    sb $v1, 0x36($s0)
.L800A7CA8:
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine field 800A7CBC FollowWalkmeshToPoint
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
    bgez $v0, .L800A7D04
     lui $s0, %hi(D_1F800024)
    addiu $v0, $v0, 0xFFF
.L800A7D04:
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    lw $v0, 0x4($s5)
    nop
    bgez $v0, .L800A7D24
     nop
    addiu $v0, $v0, 0xFFF
.L800A7D24:
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    ori $v0, $zero, 0xFFFF
    lui $at, %hi(D_1F800038)
    sw $zero, %lo(D_1F800038)($at)
    lui $at, %hi(blocked_triangle)
    sh $v0, %lo(blocked_triangle)($at)
.L800A7D44:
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
    bltz $a3, .L800A7E90
     subu $a0, $a0, $v0
    bltz $t1, .L800A7F60
     nop
    bgez $a0, .L800A80EC
     nop
    j .L800A7F58
     nop
.L800A7E90:
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    sll $v0, $t3, 1
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A7EE0
     sra $v0, $v0, 19
    lui $at, %hi(D_8009A2F6)
    addiu $at, $at, %lo(D_8009A2F6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800A8070
     nop
.L800A7EE0:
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
    bltz $v1, .L800A7F3C
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A7F3C:
    lhu $v0, 0x0($s2)
    lui $at, %hi(blocked_side)
    sh $zero, %lo(blocked_side)($at)
    lui $at, %hi(blocked_triangle)
    sh $v0, %lo(blocked_triangle)($at)
    j .L800A80F0
     addu $a0, $s0, $zero
.L800A7F58:
    bgez $t1, .L800A8018
     nop
.L800A7F60:
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    sll $v0, $t3, 1
    addu $v0, $v0, $v1
    lhu $a0, 0x2($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A7FB0
     sra $v0, $v0, 19
    lui $at, %hi(D_8009A2F6)
    addiu $at, $at, %lo(D_8009A2F6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800A8070
     nop
.L800A7FB0:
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
    bltz $v1, .L800A800C
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A800C:
    lhu $v1, 0x0($s2)
    j .L800A80DC
     ori $v0, $zero, 0x1
.L800A8018:
    bgez $a0, .L800A7D44
     sll $v0, $t3, 1
    lui $v1, %hi(ground_neighbours)
    lw $v1, %lo(ground_neighbours)($v1)
    nop
    addu $v0, $v0, $v1
    lhu $a0, 0x4($v0)
    nop
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    bltz $a1, .L800A8078
     sra $v0, $v0, 19
    lui $at, %hi(D_8009A2F6)
    addiu $at, $at, %lo(D_8009A2F6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L800A8078
     nop
.L800A8070:
    j .L800A7D44
     sh $a0, 0x0($s2)
.L800A8078:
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
    bltz $v1, .L800A80D4
     addiu $s3, $zero, -0x8
    ori $s3, $zero, 0x8
.L800A80D4:
    lhu $v1, 0x0($s2)
    ori $v0, $zero, 0x2
.L800A80DC:
    lui $at, %hi(blocked_side)
    sh $v0, %lo(blocked_side)($at)
    lui $at, %hi(blocked_triangle)
    sh $v1, %lo(blocked_triangle)($at)
.L800A80EC:
    addu $a0, $s0, $zero
.L800A80F0:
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

# @routine field 800A8148 TriangleSide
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

# @routine field 800A8188 TriangleHeight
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
    bne $a0, $zero, .L800A82B4
     nop
    break 7
.L800A82B4:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A82CC
     lui $at, 0x8000
    bne $v0, $at, .L800A82CC
     nop
    break 6
.L800A82CC:
    mflo $v0
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800A82DC StepFieldModel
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
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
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
    bgez $v0, .L800A8408
     nop
    addiu $v0, $v0, 0xFF
.L800A8408:
    lui $v1, %hi(D_1F800064)
    lw $v1, %lo(D_1F800064)($v1)
    sra $v0, $v0, 8
    bgez $v1, .L800A8420
     sw $v0, 0x0($s0)
    addiu $v1, $v1, 0xFF
.L800A8420:
    lui $a2, %hi(D_1F800068)
    lw $a2, %lo(D_1F800068)($a2)
    sra $v0, $v1, 8
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
    bgez $a2, .L800A8440
     lui $a0, 0x1F80
    addiu $a2, $a2, 0xFF
.L800A8440:
    ori $a0, $a0, 0x60
    lui $a1, 0x1F80
    sra $v0, $a2, 8
    lui $at, %hi(D_1F800068)
    sw $v0, %lo(D_1F800068)($at)
    jal func_80039EC4
     ori $a1, $a1, 0x60
    lw $v0, 0x0($s0)
    nop
    mult $v0, $v0
    mflo $v1
    bgez $v1, .L800A8478
     nop
    addiu $v1, $v1, 0xFFF
.L800A8478:
    lui $v0, %hi(D_1F800068)
    lw $v0, %lo(D_1F800068)($v0)
    nop
    mult $v0, $v0
    mflo $a0
    bgez $a0, .L800A8498
     sra $v0, $v1, 12
    addiu $a0, $a0, 0xFFF
.L800A8498:
    sra $a0, $a0, 12
    jal SquareRoot12
     addu $a0, $v0, $a0
    lui $a0, %hi(D_1F800068)
    lw $a0, %lo(D_1F800068)($a0)
    nop
    sll $v1, $a0, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A84C4
     nop
    break 7
.L800A84C4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A84DC
     lui $at, 0x8000
    bne $v1, $at, .L800A84DC
     nop
    break 6
.L800A84DC:
    mflo $v1
    lui $v0, %hi(D_1F800064)
    lw $v0, %lo(D_1F800064)($v0)
    nop
    mult $v0, $v0
    mflo $v0
    bgez $v0, .L800A8500
     sw $v1, 0x0($s0)
    addiu $v0, $v0, 0xFFF
.L800A8500:
    mult $a0, $a0
    mflo $a0
    bgez $a0, .L800A8514
     sra $v0, $v0, 12
    addiu $a0, $a0, 0xFFF
.L800A8514:
    sra $a0, $a0, 12
    jal SquareRoot12
     addu $a0, $v0, $a0
    lui $v1, %hi(D_1F800068)
    lw $v1, %lo(D_1F800068)($v1)
    nop
    sll $v1, $v1, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A8540
     nop
    break 7
.L800A8540:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A8558
     lui $at, 0x8000
    bne $v1, $at, .L800A8558
     nop
    break 6
.L800A8558:
    mflo $v1
    lw $v0, 0x0($s0)
    nop
    slti $v0, $v0, 0x1001
    lui $at, %hi(D_1F800064)
    sw $v1, %lo(D_1F800064)($at)
    bne $v0, $zero, .L800A857C
     ori $v0, $zero, 0x1000
    sw $v0, 0x0($s0)
.L800A857C:
    lw $v0, 0x0($s0)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A8594
     addiu $v0, $zero, -0x1000
    sw $v0, 0x0($s0)
.L800A8594:
    slti $v0, $v1, 0x1001
    bne $v0, $zero, .L800A85A8
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
.L800A85A8:
    lw $v0, 0x24($s1)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A85C0
     addiu $v0, $zero, -0x1000
    sw $v0, 0x24($s1)
.L800A85C0:
    lw $v0, 0x28($s1)
    nop
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L800A85D8
     ori $v0, $zero, 0x1000
    sw $v0, 0x28($s1)
.L800A85D8:
    lw $v0, 0x28($s1)
    nop
    slti $v0, $v0, -0x1000
    beq $v0, $zero, .L800A85F0
     addiu $v0, $zero, -0x1000
    sw $v0, 0x28($s1)
.L800A85F0:
    lw $t3, 0x20($s1)
    nop
    bgez $t3, .L800A8608
     sw $t3, 0x38($sp)
    subu $t3, $zero, $t3
    sw $t3, 0x38($sp)
.L800A8608:
    lw $t3, 0x24($s1)
    nop
    bgez $t3, .L800A8620
     sw $t3, 0x40($sp)
    subu $t3, $zero, $t3
    sw $t3, 0x40($sp)
.L800A8620:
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
.L800A8648:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s3, $v0, .L800A868C
     addiu $s7, $s7, 0x1
    lui $v1, %hi(playerSlideOff)
    lbu $v1, %lo(playerSlideOff)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A8690
     sltiu $v0, $s7, 0x11
    sltiu $v0, $s7, 0x3
    bne $v0, $zero, .L800A8698
     nop
    lui $at, %hi(playerSlideOff)
    sb $zero, %lo(playerSlideOff)($at)
    j .L800A8C44
     nop
.L800A868C:
    sltiu $v0, $s7, 0x11
.L800A8690:
    beq $v0, $zero, .L800A8C44
     nop
.L800A8698:
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldSine
     nop
    sll $v0, $v0, 16
    lw $t3, 0x38($sp)
    sra $v0, $v0, 16
    mult $v0, $t3
    mflo $v0
    bgez $v0, .L800A86D0
     nop
    addiu $v0, $v0, 0xFFF
.L800A86D0:
    sra $v0, $v0, 12
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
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
    bgez $v0, .L800A8714
     nop
    addiu $v0, $v0, 0xFFF
.L800A8714:
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074D7C)
    addiu $at, $at, %lo(D_80074D7C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $v0, 0x30($s1)
    nop
    mult $v1, $v0
    mflo $v0
    bgez $v0, .L800A8748
     nop
    addiu $v0, $v0, 0xFF
.L800A8748:
    sra $v0, $v0, 8
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074D7C)
    addiu $at, $at, %lo(D_80074D7C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $v0, 0x34($s1)
    nop
    mult $v1, $v0
    mflo $v0
    bgez $v0, .L800A877C
     nop
    addiu $v0, $v0, 0xFF
.L800A877C:
    sra $v0, $v0, 8
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lw $v1, 0x30($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x30($s1)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lw $v1, 0x34($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($s1)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x38($s1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x20
    jal FieldSine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x20
    jal FieldCosine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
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
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x10($sp)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    sltu $v0, $zero, $v0
    sw $v0, 0x28($sp)
    addiu $a0, $a0, -0x20
    jal FieldSine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $a0, $a0, -0x20
    jal FieldCosine
     andi $a0, $a0, 0xFF
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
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
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x10($sp)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldSine
     sltu $s6, $zero, $v0
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v0
    sw $v0, 0x50($s1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FieldCosine
     addu $s4, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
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
    beq $v0, $zero, .L800A8A94
     sltiu $v0, $s5, 0x1
    sll $s4, $v0, 3
.L800A8A94:
    bne $s5, $zero, .L800A8AD4
     nop
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A8AD4
     nop
    bne $fp, $zero, .L800A8AD4
     nop
    bne $s4, $zero, .L800A8AD4
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A8AD4
     nop
    beq $s6, $zero, .L800A8C44
     nop
.L800A8AD4:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s3, $v0, .L800A8B24
     nop
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A8B24
     nop
    bne $s4, $zero, .L800A8C44
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A8C44
     nop
    bne $s6, $zero, .L800A8C44
     nop
    j .L800A8BA4
     nop
.L800A8B24:
    beq $s5, $zero, .L800A8B5C
     nop
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A8B5C
     nop
    bne $fp, $zero, .L800A8B5C
     nop
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    j .L800A8B94
     subu $v0, $v0, $s5
.L800A8B5C:
    beq $s4, $zero, .L800A8BA4
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A8BA4
     nop
    bne $s6, $zero, .L800A8BA4
     nop
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    subu $v0, $v0, $s4
.L800A8B94:
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800A8BA4:
    lw $t3, 0x20($sp)
    nop
    beq $t3, $zero, .L800A8BC4
     nop
    bne $fp, $zero, .L800A8C44
     nop
    j .L800A8BD4
     nop
.L800A8BC4:
    lw $t3, 0x28($sp)
    nop
    beq $t3, $zero, .L800A8C04
     nop
.L800A8BD4:
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xF8
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800A8648
     nop
.L800A8C04:
    bne $fp, $zero, .L800A8C14
     nop
    beq $s6, $zero, .L800A8648
     nop
.L800A8C14:
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800A8648
     nop
.L800A8C44:
    lui $s7, %hi(D_80074D7E)
    addiu $s7, $s7, %lo(D_80074D7E)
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
    bne $s0, $v1, .L800A8D00
     sw $v0, 0x30($sp)
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A8D00
     addiu $v0, $s7, -0x72
    addu $s0, $s3, $v0
    addu $a0, $s0, $zero
    lui $a1, %hi(watch_lines)
    addiu $a1, $a1, %lo(watch_lines)
    jal TouchFieldLines
     addu $a2, $s2, $zero
    lui $v1, %hi(D_8009A27A)
    lbu $v1, %lo(D_8009A27A)($v1)
    lui $at, %hi(playerSlideOff)
    sb $v0, %lo(playerSlideOff)($at)
    bne $v1, $zero, .L800A8CEC
     addu $a0, $s0, $zero
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    addu $a2, $s2, $zero
    jal TouchFieldExits
     addiu $a1, $a1, 0x38
    addu $a0, $s0, $zero
.L800A8CEC:
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    addu $a2, $s2, $zero
    jal TouchBackgroundTriggers
     addiu $a1, $a1, 0x158
.L800A8D00:
    bne $s5, $zero, .L800A8E84
     addu $v0, $zero, $zero
    lw $t3, 0x20($sp)
    nop
    bne $t3, $zero, .L800A8E84
     nop
    bne $fp, $zero, .L800A8E84
     nop
    bne $s4, $zero, .L800A8E84
     nop
    lw $t3, 0x28($sp)
    nop
    bne $t3, $zero, .L800A8E84
     nop
    bne $s6, $zero, .L800A8E84
     nop
    lw $t3, 0x30($sp)
    nop
    bne $t3, $zero, .L800A8E84
     nop
    lhu $t3, 0x18($sp)
    nop
    sll $v0, $t3, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lw $v1, 0x30($s1)
    sll $a1, $v0, 2
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $a1
    sw $v1, 0x0($at)
    lw $v0, 0x34($s1)
    nop
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    lw $v0, 0x38($s1)
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    bne $v1, $zero, .L800A8E84
     ori $v0, $zero, 0x1
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $a0, $v0, .L800A8E84
     ori $v0, $zero, 0x1
    lui $v0, %hi(buttons_held)
    lw $v0, %lo(buttons_held)($v0)
    ori $v1, $zero, 0x10
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A8E1C
     sll $v0, $a0, 3
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    lui $a2, %hi(D_8009A274)
    addiu $a2, $a2, %lo(D_8009A274)
    j .L800A8E30
     addu $v0, $v0, $v1
.L800A8E1C:
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    lui $a2, %hi(D_8009A272)
    addiu $a2, $a2, %lo(D_8009A272)
    addu $v0, $v0, $v1
.L800A8E30:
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
    beq $v0, $zero, .L800A8E6C
     addu $a0, $zero, $zero
    lbu $a0, 0x0($a2)
.L800A8E6C:
    nop
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $a1
    sb $a0, 0x0($at)
    ori $v0, $zero, 0x1
.L800A8E84:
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

# @routine field 800A8EB8 TouchesOtherFieldModel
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
    lui $a1, %hi(D_8009A26C)
    addiu $a1, $a1, %lo(D_8009A26C)
    lh $v1, 0x0($a1)
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $v0
    lhu $t3, 0x0($at)
    blez $v1, .L800A902C
     addu $t2, $zero, $zero
    addu $t1, $a0, $zero
    addu $t4, $a1, $zero
    sll $v0, $t0, 16
.L800A8F08:
    sra $v1, $v0, 16
    beq $v1, $t1, .L800A9010
     addiu $v0, $t0, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a2, $v0, 2
    lui $at, %hi(D_80074D65)
    addiu $at, $at, %lo(D_80074D65)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A9010
     addiu $v0, $t0, 0x1
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    lw $v1, 0x8($a3)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7E
    sltiu $v0, $v0, 0xFE
    beq $v0, $zero, .L800A9010
     addiu $v0, $t0, 0x1
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    nop
    addu $a0, $t3, $a0
    sra $a0, $a0, 1
    mult $a0, $a0
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    lw $v1, 0x0($a3)
    mflo $a0
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    lw $a1, 0x4($a3)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    mflo $v1
    subu $v0, $v0, $a1
    sra $v0, $v0, 12
    mult $v0, $v0
    mflo $v0
    addu $v1, $v1, $v0
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800A9010
     addiu $v0, $t0, 0x1
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $t1, $v0, .L800A900C
     ori $t2, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80074D64)
    addiu $at, $at, %lo(D_80074D64)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
.L800A900C:
    addiu $v0, $t0, 0x1
.L800A9010:
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    lh $v1, 0x0($t4)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8F08
     sll $v0, $t0, 16
.L800A902C:
    addu $v0, $t2, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
