# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A70D4 CoasterMakeViewPlanes
# WHAT IT DOES: Works out the two planes at the left and the right side of the view.
# HOW: Each goes through two corners of the screen, 256 before the eye, and the eye itself. The normal is the product
#      of the two lines. For each plane the value of a corner on the other side is kept: a point with the same sign
#      is on the inner side.
# Entry: nothing. Exit: the normals, their lengths and the values of both planes.
.section .text.CoasterMakeViewPlanes, "ax", @progbits
.globl CoasterMakeViewPlanes
CoasterMakeViewPlanes:
    addiu $sp, $sp, -0xB0
    sw $ra, 0xAC($sp)
    sw $s6, 0xA8($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    lui $a1, %hi(D_800A0410)
    addiu $a1, $a1, %lo(D_800A0410)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x50($sp)
    sw $v1, 0x54($sp)
    sw $a0, 0x58($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x5C($sp)
    lui $a1, %hi(D_800A0420)
    addiu $a1, $a1, %lo(D_800A0420)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x60($sp)
    sw $v1, 0x64($sp)
    sw $a0, 0x68($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x6C($sp)
    lui $a1, %hi(D_800A0430)
    addiu $a1, $a1, %lo(D_800A0430)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x70($sp)
    sw $v1, 0x74($sp)
    sw $a0, 0x78($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x7C($sp)
    lui $a1, %hi(D_800A0440)
    addiu $a1, $a1, %lo(D_800A0440)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x80($sp)
    sw $v1, 0x84($sp)
    sw $a0, 0x88($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x8C($sp)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x20
    lui $s1, %hi(coaster_first_normal)
    addiu $s1, $s1, %lo(coaster_first_normal)
    addu $a2, $s1, $zero
    lw $v0, 0x70($sp)
    lw $v1, 0x74($sp)
    sra $v0, $v0, 2
    sw $v0, 0x10($sp)
    lw $v0, 0x78($sp)
    sra $v1, $v1, 2
    sw $v1, 0x14($sp)
    lw $v1, 0x50($sp)
    sra $v0, $v0, 2
    sw $v0, 0x18($sp)
    lw $v0, 0x54($sp)
    sra $v1, $v1, 2
    sw $v1, 0x20($sp)
    lw $v1, 0x58($sp)
    sra $v0, $v0, 2
    sw $v0, 0x24($sp)
    lw $v0, 0x80($sp)
    sra $v1, $v1, 2
    sw $v1, 0x28($sp)
    lw $v1, 0x84($sp)
    sra $v0, $v0, 2
    sw $v0, 0x30($sp)
    lw $v0, 0x88($sp)
    sra $v1, $v1, 2
    sw $v1, 0x34($sp)
    lw $v1, 0x60($sp)
    sra $v0, $v0, 2
    sw $v0, 0x38($sp)
    lw $v0, 0x64($sp)
    sra $v1, $v1, 2
    sw $v1, 0x40($sp)
    lw $v1, 0x68($sp)
    sra $v0, $v0, 2
    sra $v1, $v1, 2
    sw $v0, 0x44($sp)
    jal OuterProduct0
     sw $v1, 0x48($sp)
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x40
    lui $s0, %hi(coaster_second_normal)
    addiu $s0, $s0, %lo(coaster_second_normal)
    jal OuterProduct0
     addu $a2, $s0, $zero
    lw $t1, 0x70($sp)
    lw $t4, 0x0($s1)
    sra $t1, $t1, 2
    mult $t4, $t1
    lw $t0, 0x74($sp)
    mflo $a2
    lui $t2, %hi(D_800A8930)
    lw $t2, %lo(D_800A8930)($t2)
    sra $t0, $t0, 2
    mult $t2, $t0
    lw $a3, 0x78($sp)
    mflo $s6
    lui $t3, %hi(D_800A8934)
    lw $t3, %lo(D_800A8934)($t3)
    sra $a3, $a3, 2
    mult $t3, $a3
    lw $v1, 0x80($sp)
    mflo $s5
    lw $t7, 0x0($s0)
    sra $v1, $v1, 2
    mult $t7, $v1
    lw $a0, 0x84($sp)
    mflo $a1
    lui $t6, %hi(D_800A8940)
    lw $t6, %lo(D_800A8940)($t6)
    sra $a0, $a0, 2
    mult $t6, $a0
    lw $v0, 0x88($sp)
    mflo $s4
    lui $t5, %hi(D_800A8944)
    lw $t5, %lo(D_800A8944)($t5)
    sra $v0, $v0, 2
    mult $t5, $v0
    mflo $s3
    mult $t4, $v1
    mflo $v1
    mult $t2, $a0
    mflo $s2
    mult $t3, $v0
    mflo $s1
    mult $t7, $t1
    mflo $v0
    mult $t6, $t0
    mflo $t1
    mult $t5, $a3
    mflo $t0
    mult $t4, $t4
    mflo $a3
    mult $t2, $t2
    subu $a2, $zero, $a2
    subu $a2, $a2, $s6
    subu $a2, $a2, $s5
    lui $at, %hi(coaster_first_offset)
    sw $a2, %lo(coaster_first_offset)($at)
    mflo $a0
    subu $a1, $zero, $a1
    subu $a1, $a1, $s4
    mult $t3, $t3
    subu $a1, $a1, $s3
    lui $at, %hi(coaster_second_offset)
    sw $a1, %lo(coaster_second_offset)($at)
    addu $v1, $v1, $s2
    addu $v1, $v1, $s1
    addu $v1, $v1, $a2
    lui $at, %hi(coaster_first_inside)
    sw $v1, %lo(coaster_first_inside)($at)
    addu $v0, $v0, $t1
    addu $v0, $v0, $t0
    addu $v0, $v0, $a1
    lui $at, %hi(coaster_second_inside)
    sw $v0, %lo(coaster_second_inside)($at)
    addu $a3, $a3, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a3, $a0
    lw $v1, 0x0($s0)
    nop
    mult $v1, $v1
    mflo $a1
    lui $v1, %hi(D_800A8940)
    lw $v1, %lo(D_800A8940)($v1)
    nop
    mult $v1, $v1
    mflo $a0
    lui $v1, %hi(D_800A8944)
    lw $v1, %lo(D_800A8944)($v1)
    nop
    mult $v1, $v1
    lui $at, %hi(coaster_first_normal_length)
    sw $v0, %lo(coaster_first_normal_length)($at)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $at, %hi(coaster_second_normal_length)
    sw $v0, %lo(coaster_second_normal_length)($at)
    lw $ra, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop

# @routine jet 800A7414 CoasterIsInView
# WHAT IT DOES: Says whether a point lies between the two side planes of the view.
# HOW: For both planes the point must be on the same side as the corner of the screen kept for it.
# Entry: the point, relative to the camera. Exit: 1 when it does, 0 when it does not.
.section .text.CoasterIsInView, "ax", @progbits
.globl CoasterIsInView
CoasterIsInView:
    lw $a2, 0x0($a0)
    lui $v0, %hi(coaster_first_normal)
    lw $v0, %lo(coaster_first_normal)($v0)
    sra $a2, $a2, 2
    mult $v0, $a2
    lw $a1, 0x4($a0)
    mflo $a3
    lui $v0, %hi(D_800A8930)
    lw $v0, %lo(D_800A8930)($v0)
    sra $a1, $a1, 2
    mult $v0, $a1
    lw $v1, 0x8($a0)
    mflo $t1
    lui $v0, %hi(D_800A8934)
    lw $v0, %lo(D_800A8934)($v0)
    sra $v1, $v1, 2
    mult $v0, $v1
    mflo $t0
    lui $v0, %hi(coaster_second_normal)
    lw $v0, %lo(coaster_second_normal)($v0)
    nop
    mult $v0, $a2
    mflo $a0
    lui $v0, %hi(D_800A8940)
    lw $v0, %lo(D_800A8940)($v0)
    nop
    mult $v0, $a1
    mflo $a1
    lui $v0, %hi(D_800A8944)
    lw $v0, %lo(D_800A8944)($v0)
    nop
    mult $v0, $v1
    addu $t2, $zero, $zero
    addu $a3, $a3, $t1
    addu $a2, $zero, $zero
    addu $a3, $a3, $t0
    addu $a0, $a0, $a1
    lui $v0, %hi(coaster_first_offset)
    lw $v0, %lo(coaster_first_offset)($v0)
    lui $v1, %hi(coaster_second_offset)
    lw $v1, %lo(coaster_second_offset)($v1)
    addu $a3, $a3, $v0
    mflo $v0
    addu $a0, $a0, $v0
    blez $a3, .L800A74DC
     addu $a0, $a0, $v1
    lui $v0, %hi(coaster_first_inside)
    lw $v0, %lo(coaster_first_inside)($v0)
    nop
    slt $t2, $zero, $v0
.L800A74DC:
    bgez $a3, .L800A74FC
     nop
    lui $v0, %hi(coaster_first_inside)
    lw $v0, %lo(coaster_first_inside)($v0)
    nop
    bgez $v0, .L800A74FC
     nop
    ori $t2, $zero, 0x1
.L800A74FC:
    blez $a0, .L800A751C
     nop
    lui $v0, %hi(coaster_second_inside)
    lw $v0, %lo(coaster_second_inside)($v0)
    nop
    blez $v0, .L800A751C
     nop
    ori $a2, $zero, 0x1
.L800A751C:
    bgez $a0, .L800A753C
     nop
    lui $v0, %hi(coaster_second_inside)
    lw $v0, %lo(coaster_second_inside)($v0)
    nop
    bgez $v0, .L800A753C
     nop
    ori $a2, $zero, 0x1
.L800A753C:
    jr $ra
     and $v0, $t2, $a2

# @routine jet 800A7544 CoasterIsShortPointInView
# WHAT IT DOES: Says whether a point lies between the two side planes of the view. The point has short values. Nothing
#      calls it.
# HOW: For both planes the point must be on the same side as the corner of the screen kept for it.
# Entry: the point, relative to the camera. Exit: 1 when it does, 0 when it does not.
.section .text.CoasterIsShortPointInView, "ax", @progbits
.globl CoasterIsShortPointInView
CoasterIsShortPointInView:
    lhu $a2, 0x0($a0)
    lui $v0, %hi(coaster_first_normal)
    lw $v0, %lo(coaster_first_normal)($v0)
    sll $a2, $a2, 16
    sra $a2, $a2, 18
    mult $v0, $a2
    lhu $a1, 0x2($a0)
    nop
    sll $a1, $a1, 16
    mflo $a3
    lui $v0, %hi(D_800A8930)
    lw $v0, %lo(D_800A8930)($v0)
    sra $a1, $a1, 18
    mult $v0, $a1
    lhu $v1, 0x4($a0)
    nop
    sll $v1, $v1, 16
    mflo $t1
    lui $v0, %hi(D_800A8934)
    lw $v0, %lo(D_800A8934)($v0)
    sra $v1, $v1, 18
    mult $v0, $v1
    mflo $t0
    lui $v0, %hi(coaster_second_normal)
    lw $v0, %lo(coaster_second_normal)($v0)
    nop
    mult $v0, $a2
    mflo $a0
    lui $v0, %hi(D_800A8940)
    lw $v0, %lo(D_800A8940)($v0)
    nop
    mult $v0, $a1
    mflo $a1
    lui $v0, %hi(D_800A8944)
    lw $v0, %lo(D_800A8944)($v0)
    nop
    mult $v0, $v1
    addu $t2, $zero, $zero
    addu $a3, $a3, $t1
    addu $a2, $zero, $zero
    addu $a3, $a3, $t0
    addu $a0, $a0, $a1
    lui $v0, %hi(coaster_first_offset)
    lw $v0, %lo(coaster_first_offset)($v0)
    lui $v1, %hi(coaster_second_offset)
    lw $v1, %lo(coaster_second_offset)($v1)
    addu $a3, $a3, $v0
    mflo $v0
    addu $a0, $a0, $v0
    blez $a3, .L800A7620
     addu $a0, $a0, $v1
    lui $v0, %hi(coaster_first_inside)
    lw $v0, %lo(coaster_first_inside)($v0)
    nop
    slt $t2, $zero, $v0
.L800A7620:
    bgez $a3, .L800A7640
     nop
    lui $v0, %hi(coaster_first_inside)
    lw $v0, %lo(coaster_first_inside)($v0)
    nop
    bgez $v0, .L800A7640
     nop
    ori $t2, $zero, 0x1
.L800A7640:
    blez $a0, .L800A7660
     nop
    lui $v0, %hi(coaster_second_inside)
    lw $v0, %lo(coaster_second_inside)($v0)
    nop
    blez $v0, .L800A7660
     nop
    ori $a2, $zero, 0x1
.L800A7660:
    bgez $a0, .L800A7680
     nop
    lui $v0, %hi(coaster_second_inside)
    lw $v0, %lo(coaster_second_inside)($v0)
    nop
    bgez $v0, .L800A7680
     nop
    ori $a2, $zero, 0x1
.L800A7680:
    jr $ra
     and $v0, $t2, $a2

# @routine jet 800A7688 CoasterFirstPlaneSide
# WHAT IT DOES: Says on which side of the first plane a point lies. Nothing calls it.
# HOW: The product of the point and the plane's normal, and the plane's own value.
# Entry: the point, relative to the camera. Exit: 0 on the plane, above or below it to the sides.
.section .text.CoasterFirstPlaneSide, "ax", @progbits
.globl CoasterFirstPlaneSide
CoasterFirstPlaneSide:
    lui $v0, %hi(coaster_first_normal)
    lw $v0, %lo(coaster_first_normal)($v0)
    sra $a0, $a0, 2
    mult $v0, $a0
    mflo $v0
    lui $v1, %hi(D_800A8930)
    lw $v1, %lo(D_800A8930)($v1)
    sra $a1, $a1, 2
    mult $v1, $a1
    mflo $a0
    lui $v1, %hi(D_800A8934)
    lw $v1, %lo(D_800A8934)($v1)
    sra $a2, $a2, 2
    mult $v1, $a2
    addu $v0, $v0, $a0
    lui $a0, %hi(coaster_first_offset)
    lw $a0, %lo(coaster_first_offset)($a0)
    mflo $v1
    addu $v0, $v0, $v1
    jr $ra
     addu $v0, $v0, $a0

# @routine jet 800A76DC CoasterSecondPlaneSide
# WHAT IT DOES: Says on which side of the second plane a point lies. Nothing calls it.
# HOW: The product of the point and the plane's normal, and the plane's own value.
# Entry: the point, relative to the camera. Exit: 0 on the plane, above or below it to the sides.
.section .text.CoasterSecondPlaneSide, "ax", @progbits
.globl CoasterSecondPlaneSide
CoasterSecondPlaneSide:
    lui $v0, %hi(coaster_second_normal)
    lw $v0, %lo(coaster_second_normal)($v0)
    sra $a0, $a0, 2
    mult $v0, $a0
    mflo $v0
    lui $v1, %hi(D_800A8940)
    lw $v1, %lo(D_800A8940)($v1)
    sra $a1, $a1, 2
    mult $v1, $a1
    mflo $a0
    lui $v1, %hi(D_800A8944)
    lw $v1, %lo(D_800A8944)($v1)
    sra $a2, $a2, 2
    mult $v1, $a2
    addu $v0, $v0, $a0
    lui $a0, %hi(coaster_second_offset)
    lw $a0, %lo(coaster_second_offset)($a0)
    mflo $v1
    addu $v0, $v0, $v1
    jr $ra
     addu $v0, $v0, $a0

# @routine jet 800A7730 CoasterIsNearView
# WHAT IT DOES: Says whether a point lies between the two side planes of the view, or near to them. Nothing calls it.
# HOW: As CoasterIsNearFirstPlane, for both planes.
# Entry: the point, relative to the camera, and the margin. Exit: 1 when it does, 0 when it does not.
.section .text.CoasterIsNearView, "ax", @progbits
.globl CoasterIsNearView
CoasterIsNearView:
    addu $a3, $a0, $zero
    lw $v0, 0x0($a3)
    lui $v1, %hi(coaster_first_normal)
    lw $v1, %lo(coaster_first_normal)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    lw $v0, 0x4($a3)
    mflo $a0
    lui $v1, %hi(D_800A8930)
    lw $v1, %lo(D_800A8930)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    lw $v0, 0x8($a3)
    mflo $a2
    lui $v1, %hi(D_800A8934)
    lw $v1, %lo(D_800A8934)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    addu $t0, $zero, $zero
    addu $t1, $zero, $zero
    addu $t2, $a1, $zero
    addu $a0, $a0, $a2
    mflo $v0
    addu $a0, $a0, $v0
    lui $v0, %hi(coaster_first_offset)
    lw $v0, %lo(coaster_first_offset)($v0)
    lui $v1, %hi(coaster_first_inside)
    lw $v1, %lo(coaster_first_inside)($v1)
    nop
    blez $v1, .L800A77B4
     addu $a0, $a0, $v0
    nor $v0, $zero, $a0
    srl $t0, $v0, 31
.L800A77B4:
    bgez $v1, .L800A77C8
     nop
    bgtz $a0, .L800A77C8
     nop
    ori $t0, $zero, 0x1
.L800A77C8:
    bne $t0, $zero, .L800A7828
     nop
    lui $v1, %hi(coaster_first_normal_length)
    lw $v1, %lo(coaster_first_normal_length)($v1)
    bgez $a0, .L800A77E4
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A77E4:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A77F4
     nop
    break 7
.L800A77F4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A780C
     lui $at, 0x8000
    bne $v0, $at, .L800A780C
     nop
    break 6
.L800A780C:
    mflo $v1
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A7828
     nop
    ori $t0, $zero, 0x1
.L800A7828:
    lw $v0, 0x0($a3)
    lui $v1, %hi(coaster_second_normal)
    lw $v1, %lo(coaster_second_normal)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    lw $v0, 0x4($a3)
    mflo $a0
    lui $v1, %hi(D_800A8940)
    lw $v1, %lo(D_800A8940)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    lw $v0, 0x8($a3)
    mflo $a1
    lui $v1, %hi(D_800A8944)
    lw $v1, %lo(D_800A8944)($v1)
    sra $v0, $v0, 2
    mult $v1, $v0
    addu $a0, $a0, $a1
    mflo $v0
    addu $a0, $a0, $v0
    lui $v0, %hi(coaster_second_offset)
    lw $v0, %lo(coaster_second_offset)($v0)
    lui $v1, %hi(coaster_second_inside)
    lw $v1, %lo(coaster_second_inside)($v1)
    nop
    blez $v1, .L800A78A0
     addu $a0, $a0, $v0
    bltz $a0, .L800A78A0
     nop
    ori $t1, $zero, 0x1
.L800A78A0:
    lui $v0, %hi(coaster_second_inside)
    lw $v0, %lo(coaster_second_inside)($v0)
    nop
    bgez $v0, .L800A78C0
     nop
    bgtz $a0, .L800A78C0
     nop
    ori $t1, $zero, 0x1
.L800A78C0:
    bne $t1, $zero, .L800A7920
     nop
    lui $v1, %hi(coaster_second_normal_length)
    lw $v1, %lo(coaster_second_normal_length)($v1)
    bgez $a0, .L800A78DC
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A78DC:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A78EC
     nop
    break 7
.L800A78EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A7904
     lui $at, 0x8000
    bne $v0, $at, .L800A7904
     nop
    break 6
.L800A7904:
    mflo $v1
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A7920
     nop
    ori $t1, $zero, 0x1
.L800A7920:
    jr $ra
     and $v0, $t0, $t1

# @routine jet 800A7928 CoasterIsNearFirstPlane
# WHAT IT DOES: Says whether a point is on the inner side of the first plane, or near to it. Nothing calls it.
# HOW: A point on the outer side counts when its distance, the plane's value by the length of the normal, is below the
#      margin.
# Entry: the point, relative to the camera, and the margin. Exit: 1 when it is, 0 when it is not.
.section .text.CoasterIsNearFirstPlane, "ax", @progbits
.globl CoasterIsNearFirstPlane
CoasterIsNearFirstPlane:
    lui $v0, %hi(coaster_first_normal)
    lw $v0, %lo(coaster_first_normal)($v0)
    sra $a0, $a0, 2
    mult $v0, $a0
    mflo $v1
    lui $v0, %hi(D_800A8930)
    lw $v0, %lo(D_800A8930)($v0)
    sra $a1, $a1, 2
    mult $v0, $a1
    mflo $a0
    lui $v0, %hi(D_800A8934)
    lw $v0, %lo(D_800A8934)($v0)
    sra $a2, $a2, 2
    mult $v0, $a2
    addu $a1, $zero, $zero
    addu $v1, $v1, $a0
    mflo $v0
    addu $v1, $v1, $v0
    lui $v0, %hi(coaster_first_offset)
    lw $v0, %lo(coaster_first_offset)($v0)
    lui $a0, %hi(coaster_first_inside)
    lw $a0, %lo(coaster_first_inside)($a0)
    nop
    blez $a0, .L800A7994
     addu $v1, $v1, $v0
    nor $v0, $zero, $v1
    srl $a1, $v0, 31
.L800A7994:
    bgez $a0, .L800A79A8
     nop
    bgtz $v1, .L800A79A8
     nop
    ori $a1, $zero, 0x1
.L800A79A8:
    bne $a1, $zero, .L800A7A08
     nop
    lui $v0, %hi(coaster_first_normal_length)
    lw $v0, %lo(coaster_first_normal_length)($v0)
    bgez $v1, .L800A79C4
     nop
    subu $v1, $zero, $v1
.L800A79C4:
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A79D4
     nop
    break 7
.L800A79D4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A79EC
     lui $at, 0x8000
    bne $v1, $at, .L800A79EC
     nop
    break 6
.L800A79EC:
    mflo $v1
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A7A08
     nop
    ori $a1, $zero, 0x1
.L800A7A08:
    jr $ra
     addu $v0, $a1, $zero

# @routine jet 800A7A10 CoasterIsNearSecondPlane
# WHAT IT DOES: Says whether a point is on the inner side of the second plane, or near to it. Nothing calls it.
# HOW: A point on the outer side counts when its distance, the plane's value by the length of the normal, is below the
#      margin.
# Entry: the point, relative to the camera, and the margin. Exit: 1 when it is, 0 when it is not.
.section .text.CoasterIsNearSecondPlane, "ax", @progbits
.globl CoasterIsNearSecondPlane
CoasterIsNearSecondPlane:
    lui $v0, %hi(coaster_second_normal)
    lw $v0, %lo(coaster_second_normal)($v0)
    sra $a0, $a0, 2
    mult $v0, $a0
    mflo $v1
    lui $v0, %hi(D_800A8940)
    lw $v0, %lo(D_800A8940)($v0)
    sra $a1, $a1, 2
    mult $v0, $a1
    mflo $a0
    lui $v0, %hi(D_800A8944)
    lw $v0, %lo(D_800A8944)($v0)
    sra $a2, $a2, 2
    mult $v0, $a2
    addu $a1, $zero, $zero
    addu $v1, $v1, $a0
    mflo $v0
    addu $v1, $v1, $v0
    lui $v0, %hi(coaster_second_offset)
    lw $v0, %lo(coaster_second_offset)($v0)
    lui $a0, %hi(coaster_second_inside)
    lw $a0, %lo(coaster_second_inside)($a0)
    nop
    blez $a0, .L800A7A7C
     addu $v1, $v1, $v0
    nor $v0, $zero, $v1
    srl $a1, $v0, 31
.L800A7A7C:
    bgez $a0, .L800A7A90
     nop
    bgtz $v1, .L800A7A90
     nop
    ori $a1, $zero, 0x1
.L800A7A90:
    bne $a1, $zero, .L800A7AF0
     nop
    lui $v0, %hi(coaster_second_normal_length)
    lw $v0, %lo(coaster_second_normal_length)($v0)
    bgez $v1, .L800A7AAC
     nop
    subu $v1, $zero, $v1
.L800A7AAC:
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A7ABC
     nop
    break 7
.L800A7ABC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A7AD4
     lui $at, 0x8000
    bne $v1, $at, .L800A7AD4
     nop
    break 6
.L800A7AD4:
    mflo $v1
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A7AF0
     nop
    ori $a1, $zero, 0x1
.L800A7AF0:
    jr $ra
     addu $v0, $a1, $zero
