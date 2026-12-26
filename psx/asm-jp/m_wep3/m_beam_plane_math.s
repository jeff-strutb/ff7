# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B0074 AngleBetweenVectors
# WHAT IT DOES: Finds the axis and the angle that turn one direction into another.
# HOW: The dot product gives the cosine; the cross product is the axis and its length the sine. The
#      axis is brought to length one in place.
# Entry: the two directions, where the axis goes. Exit: the angle.
.section .text.AngleBetweenVectors, "ax", @progbits
.globl AngleBetweenVectors
AngleBetweenVectors:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a1)
    nop
    mult $v1, $v0
    lw $v1, 0x4($a0)
    mflo $a3
    lw $v0, 0x4($a1)
    nop
    mult $v1, $v0
    addu $s1, $a2, $zero
    lw $v1, 0x8($a0)
    mflo $a2
    lw $v0, 0x8($a1)
    nop
    mult $v1, $v0
    addu $s0, $a3, $a2
    addu $a2, $s1, $zero
    mflo $v1
    addu $s0, $s0, $v1
    jal OuterProduct12
     sra $s0, $s0, 12
    lw $v0, 0x0($s1)
    nop
    mult $v0, $v0
    mflo $a0
    lw $v0, 0x4($s1)
    nop
    mult $v0, $v0
    mflo $v1
    lw $v0, 0x8($s1)
    nop
    mult $v0, $v0
    addu $a0, $a0, $v1
    mflo $a3
    addu $a0, $a0, $a3
    jal SquareRoot12
     sra $a0, $a0, 12
    addu $a0, $v0, $zero
    jal ratan2
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $a0, $zero
    jal func_80039EC4
     addu $s0, $v0, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_wep3 801B0150 BuildAxisAngleMatrix
# WHAT IT DOES: Makes the matrix that turns by an angle round any axis.
# HOW: Rodrigues' formula: the squares and products of the axis, weighed with the angle's sine and cosine.
# Entry: angle, the matrix to fill, the axis at length one. Exit: the matrix's nine numbers.
.section .text.BuildAxisAngleMatrix, "ax", @progbits
.globl BuildAxisAngleMatrix
BuildAxisAngleMatrix:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x20($sp)
    jal rsin
     sw $s3, 0x1C($sp)
    addu $a0, $s1, $zero
    jal rcos
     addu $s1, $v0, $zero
    lw $t2, 0x0($s0)
    nop
    mult $t2, $t2
    mflo $v1
    lw $a1, 0x4($s0)
    nop
    mult $a1, $a1
    mflo $t0
    lw $a0, 0x8($s0)
    nop
    mult $a0, $a0
    mflo $t9
    mult $t2, $a1
    ori $t1, $zero, 0x1000
    mflo $t4
    sra $a3, $v1, 12
    subu $v1, $t1, $a3
    mult $v1, $v0
    mflo $t3
    subu $a2, $t1, $v0
    sra $v1, $t4, 12
    mult $v1, $a2
    mflo $t4
    mult $t2, $a0
    mflo $v1
    mult $a0, $s1
    mflo $t5
    sra $v1, $v1, 12
    mult $v1, $a2
    mflo $t6
    mult $a1, $s1
    mflo $t7
    mult $a1, $a0
    mflo $t8
    sra $t0, $t0, 12
    subu $v1, $t1, $t0
    mult $v1, $v0
    mflo $s0
    sra $v1, $t8, 12
    mult $v1, $a2
    mflo $t8
    sra $a0, $t4, 12
    sra $a1, $t5, 12
    mult $t2, $s1
    sra $v1, $t3, 12
    addu $a3, $a3, $v1
    subu $v1, $a0, $a1
    sra $a2, $t6, 12
    sh $a3, 0x0($s2)
    sra $a3, $t7, 12
    sh $v1, 0x2($s2)
    addu $v1, $a2, $a3
    addu $a0, $a0, $a1
    sh $a0, 0x6($s2)
    sra $a0, $t9, 12
    mflo $t2
    subu $t1, $t1, $a0
    subu $a2, $a2, $a3
    mult $t1, $v0
    sh $v1, 0x4($s2)
    sh $a2, 0xC($s2)
    sra $v1, $t8, 12
    sra $v0, $s0, 12
    addu $t0, $t0, $v0
    sra $a1, $t2, 12
    subu $v0, $v1, $a1
    addu $v1, $v1, $a1
    sh $t0, 0x8($s2)
    sh $v0, 0xA($s2)
    sh $v1, 0xE($s2)
    mflo $t1
    sra $v0, $t1, 12
    addu $a0, $a0, $v0
    sh $a0, 0x10($s2)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_wep3 801B02CC ProjectPointOntoPlane
# WHAT IT DOES: Puts a point onto a plane.
# HOW: Takes the point's height over the plane along the normal and goes back by that much.
#      Nothing here is known to call it.
# Entry: the point, any point of the plane, the plane's normal. Exit: the point is changed.
.section .text.ProjectPointOntoPlane, "ax", @progbits
.globl ProjectPointOntoPlane
ProjectPointOntoPlane:
    lh $t0, 0x0($a0)
    lh $v0, 0x0($a1)
    addiu $sp, $sp, -0x10
    subu $t0, $t0, $v0
    sw $t0, 0x0($sp)
    lh $a3, 0x2($a0)
    lh $v0, 0x2($a1)
    nop
    subu $a3, $a3, $v0
    sw $a3, 0x4($sp)
    lh $v1, 0x4($a0)
    lh $v0, 0x4($a1)
    nop
    subu $v1, $v1, $v0
    sw $v1, 0x8($sp)
    lw $t1, 0x0($a2)
    nop
    mult $t1, $t0
    mflo $t0
    lw $v0, 0x4($a2)
    nop
    mult $v0, $a3
    mflo $a1
    lw $v0, 0x8($a2)
    nop
    mult $v0, $v1
    addu $a1, $t0, $a1
    mflo $v0
    addu $a1, $a1, $v0
    sra $a1, $a1, 12
    mult $a1, $t1
    lhu $v0, 0x0($a0)
    mflo $v1
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lw $v0, 0x4($a2)
    nop
    mult $a1, $v0
    lhu $v0, 0x2($a0)
    mflo $v1
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lw $v0, 0x8($a2)
    nop
    mult $a1, $v0
    lhu $v0, 0x4($a0)
    mflo $v1
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine m_wep3 801B03A8 DistanceDownToPlane
# WHAT IT DOES: Tells how far a point must go straight up to reach a plane.
# HOW: The distance along the normal, divided by how much of the normal points up. Nothing here is
#      known to call it.
# Entry: the point, any point of the plane, the plane's normal. Exit: the way.
.section .text.DistanceDownToPlane, "ax", @progbits
.globl DistanceDownToPlane
DistanceDownToPlane:
    addiu $sp, $sp, -0x10
    addiu $t0, $zero, -0x1000
    sw $zero, 0x0($sp)
    sw $t0, 0x4($sp)
    sw $zero, 0x8($sp)
    lh $v0, 0x0($a0)
    lw $a3, 0x0($a2)
    nop
    mult $v0, $a3
    lw $v1, 0x4($a2)
    mflo $t3
    lh $v0, 0x2($a0)
    nop
    mult $v0, $v1
    lh $v0, 0x4($a0)
    mflo $t2
    lw $a0, 0x8($a2)
    nop
    mult $v0, $a0
    mflo $t1
    lh $v0, 0x0($a1)
    nop
    mult $v0, $a3
    mflo $a3
    lh $v0, 0x2($a1)
    nop
    mult $v0, $v1
    mflo $a2
    lh $v0, 0x4($a1)
    nop
    mult $v0, $a0
    mflo $t5
    mult $v1, $t0
    addu $v0, $a3, $a2
    addu $v1, $t3, $t2
    addu $v1, $v1, $t1
    addu $v0, $v0, $t5
    mflo $a0
    subu $v0, $v0, $v1
    sra $a0, $a0, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0458
     nop
    break 7
.L801B0458:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0470
     lui $at, 0x8000
    bne $v0, $at, .L801B0470
     nop
    break 6
.L801B0470:
    mflo $v0
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $sp, $sp, 0x10
    jr $ra
     nop
