# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A0874 DrawCoasterTarget
# WHAT IT DOES: Draws a target's model, and finds out whether the beams are on it.
# HOW: The node's matrix goes through its parent's, then relative to the camera and into the view, and the model's
#      triangles are drawn with it. The first six corners of the target are put on the screen, and the box around
#      them is worked out. It is hit when the sight lies in that box, the target lies between the two side planes of
#      the view and the beams are fired in this frame.
# Entry: the display, the target's node, a value added to its place in the ordering table, a value not used and the
#      target. Exit: the next packet stands in the display. The target's `hit` is set, but only when it is in view.
.section .text.DrawCoasterTarget, "ax", @progbits
.globl DrawCoasterTarget
DrawCoasterTarget:
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x4C($sp)
    lui $s1, %hi(coaster_work_matrix)
    addiu $s1, $s1, %lo(coaster_work_matrix)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    lw $a1, 0x0($s1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x2($a1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x4($a1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x8($a1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0xA($a1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0xC($a1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0xE($a1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x10($a1)
    lw $v0, 0x18($s0)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x1C($s0)
    addu $s2, $a0, $zero
    sw $v0, 0x18($a1)
    lw $v0, 0x20($s0)
    nop
    sw $v0, 0x1C($a1)
    lui $v0, %hi(coaster_root_node)
    addiu $v0, $v0, %lo(coaster_root_node)
    lw $a0, 0x24($s0)
    lw $s4, 0x70($sp)
    beq $a0, $v0, .L800A0954
     addu $s3, $a2, $zero
    addiu $a0, $a0, 0x4
    jal CompMatrix
     addu $a2, $a1, $zero
.L800A0954:
    lw $a0, 0x0($s1)
    lui $v1, %hi(coaster_camera)
    lw $v1, %lo(coaster_camera)($v1)
    lw $v0, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($a0)
    lw $v0, 0x18($a0)
    lui $v1, %hi(D_800A83AC)
    lw $v1, %lo(D_800A83AC)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($a0)
    lui $v1, %hi(D_800A83B0)
    lw $v1, %lo(D_800A83B0)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, %hi(coaster_view)
    addiu $v1, $v1, %lo(coaster_view)
    sw $v0, 0x1C($a0)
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
    lw $t1, 0x0($s1)
    nop
    addu $t4, $t1, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t1, 0x0($s1)
    nop
    addu $t4, $t1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x2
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x4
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $v1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x14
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lw $t1, 0x0($s1)
    nop
    addu $t4, $t1, $zero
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
    lw $s1, 0x0($s1)
    nop
    addu $t4, $s1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s0)
    nop
    lw $v0, 0xC($v0)
    nop
    sw $v0, 0x10($sp)
    sll $v0, $s3, 16
    sra $v0, $v0, 14
    addiu $v0, $v0, 0x70
    lw $v1, 0x4370($s2)
    addu $v0, $s2, $v0
    sw $v0, 0x18($sp)
    sw $v1, 0x14($sp)
    lw $v0, 0x0($s0)
    addiu $a0, $sp, 0x10
    jal CoasterDrawModelTriangles
     sw $v0, 0x1C($sp)
    addiu $a0, $s4, 0xDC
    addiu $a1, $s4, 0x11C
    jal CoasterProjectCorners
     sw $v0, 0x4370($s2)
    ori $a2, $zero, 0x1
    addiu $a3, $sp, 0x10
    lhu $v0, 0x11E($s4)
    lui $t0, 0xFFFF
    addu $s2, $v0, $zero
    sh $v0, 0x30($sp)
    lw $v0, 0x11C($s4)
    addu $s3, $s2, $zero
    addu $s0, $v0, $zero
    addu $s1, $s0, $zero
    sh $v0, 0x20($sp)
    sll $v1, $a2, 16
.L800A0C24:
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    lw $v0, 0x11C($v1)
    addu $a0, $a0, $a3
    and $v0, $v0, $t0
    srl $v0, $v0, 16
    sh $v0, 0x20($a0)
    sll $v0, $s0, 16
    lw $v1, 0x11C($v1)
    sra $v0, $v0, 16
    addu $a1, $v1, $zero
    sh $v1, 0x10($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A0C74
     sll $v0, $s1, 16
    addu $s0, $a1, $zero
.L800A0C74:
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A0C88
     sll $v0, $s2, 16
    addu $s1, $a1, $zero
.L800A0C88:
    lh $a0, 0x20($a0)
    sra $v0, $v0, 16
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A0CA0
     addu $v1, $a0, $zero
    addu $s2, $v1, $zero
.L800A0CA0:
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A0CB8
     addiu $v0, $a2, 0x1
    addu $s3, $v1, $zero
.L800A0CB8:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A0C24
     sll $v1, $a2, 16
    lui $a0, %hi(coaster_work_matrix)
    lw $a0, %lo(coaster_work_matrix)($a0)
    jal CoasterIsInView
     addiu $a0, $a0, 0x14
    beq $v0, $zero, .L800A0D54
     sll $v0, $s1, 16
    lui $v1, %hi(coaster_sight_x)
    lh $v1, %lo(coaster_sight_x)($v1)
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A0D54
     sw $zero, 0x2C($s4)
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A0D54
     sll $v0, $s3, 16
    lui $v1, %hi(coaster_sight_y)
    lh $v1, %lo(coaster_sight_y)($v1)
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A0D54
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A0D54
     ori $v0, $zero, 0x1
    lui $v1, %hi(coaster_is_firing)
    lbu $v1, %lo(coaster_is_firing)($v1)
    nop
    bne $v1, $v0, .L800A0D54
     nop
    sw $v1, 0x2C($s4)
.L800A0D54:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine jet 800A0D78 CoasterDrawCar
# WHAT IT DOES: Draws the car the player sits in, and finds the places on the screen its beams come from.
# HOW: The matrix is worked out as for a target. The car goes into the second ordering table, over the world. The
#      first two triangles of model 79 are put on the screen: the second and third corner of each are the ends of
#      the two guns.
# Entry: the display, the car's node, its place in the table, a value not used and the target the car is.
#      Exit: the next packet stands in the display, and the four points in coaster_left_gun_x to coaster_right_gun_end_y.
.section .text.CoasterDrawCar, "ax", @progbits
.globl CoasterDrawCar
CoasterDrawCar:
    addiu $sp, $sp, -0x88
    sw $s0, 0x70($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x74($sp)
    lui $s1, %hi(coaster_work_matrix)
    addiu $s1, $s1, %lo(coaster_work_matrix)
    sw $ra, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    lw $a1, 0x0($s1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x2($a1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x4($a1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x8($a1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0xA($a1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0xC($a1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0xE($a1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x10($a1)
    lw $v0, 0x18($s0)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x1C($s0)
    addu $s2, $a0, $zero
    sw $v0, 0x18($a1)
    lw $v0, 0x20($s0)
    nop
    sw $v0, 0x1C($a1)
    lw $a0, 0x24($s0)
    lui $v0, %hi(coaster_root_node)
    addiu $v0, $v0, %lo(coaster_root_node)
    beq $a0, $v0, .L800A0E50
     addu $s3, $a2, $zero
    addiu $a0, $a0, 0x4
    jal CompMatrix
     addu $a2, $a1, $zero
.L800A0E50:
    lw $a0, 0x0($s1)
    lui $v1, %hi(coaster_camera)
    lw $v1, %lo(coaster_camera)($v1)
    lw $v0, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($a0)
    lw $v0, 0x18($a0)
    lui $v1, %hi(D_800A83AC)
    lw $v1, %lo(D_800A83AC)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($a0)
    lui $v1, %hi(D_800A83B0)
    lw $v1, %lo(D_800A83B0)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, %hi(coaster_view)
    addiu $v1, $v1, %lo(coaster_view)
    sw $v0, 0x1C($a0)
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
    lw $a3, 0x0($s1)
    nop
    addu $t4, $a3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $a3, 0x0($s1)
    nop
    addu $t4, $a3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x2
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x4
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $v1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x14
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
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lw $a3, 0x0($s1)
    nop
    addu $t4, $a3, $zero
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
    lw $s1, 0x0($s1)
    nop
    addu $t4, $s1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s0)
    nop
    lw $v0, 0xC($v0)
    nop
    sw $v0, 0x10($sp)
    sll $v0, $s3, 16
    sra $v0, $v0, 14
    addiu $v0, $v0, 0x4098
    lw $v1, 0x4370($s2)
    addu $v0, $s2, $v0
    sw $v0, 0x18($sp)
    sw $v1, 0x14($sp)
    lw $v0, 0x0($s0)
    addiu $a0, $sp, 0x10
    jal CoasterDrawModelTriangles
     sw $v0, 0x1C($sp)
    lui $s1, %hi(D_800D186C)
    addiu $s1, $s1, %lo(D_800D186C)
    sw $v0, 0x4370($s2)
    lw $v0, 0x0($s1)
    addiu $s0, $sp, 0x40
    lw $a0, 0xC($v0)
    jal ProjectCoasterTriangle
     addu $a1, $s0, $zero
    lw $v1, 0x44($sp)
    nop
    srl $v0, $v1, 16
    lui $at, %hi(coaster_left_gun_y)
    sh $v0, %lo(coaster_left_gun_y)($at)
    lw $v0, 0x0($s1)
    addu $a1, $s0, $zero
    lui $at, %hi(coaster_left_gun_x)
    sh $v1, %lo(coaster_left_gun_x)($at)
    lw $v1, 0x48($sp)
    lw $a0, 0xC($v0)
    srl $v0, $v1, 16
    lui $at, %hi(coaster_left_gun_end_y)
    sh $v0, %lo(coaster_left_gun_end_y)($at)
    lui $at, %hi(coaster_left_gun_end_x)
    sh $v1, %lo(coaster_left_gun_end_x)($at)
    jal ProjectCoasterTriangle
     addiu $a0, $a0, 0x24
    lw $v1, 0x44($sp)
    lw $a0, 0x48($sp)
    srl $v0, $v1, 16
    lui $at, %hi(coaster_right_gun_y)
    sh $v0, %lo(coaster_right_gun_y)($at)
    srl $v0, $a0, 16
    lui $at, %hi(coaster_right_gun_x)
    sh $v1, %lo(coaster_right_gun_x)($at)
    lui $at, %hi(coaster_right_gun_end_y)
    sh $v0, %lo(coaster_right_gun_end_y)($at)
    lui $at, %hi(coaster_right_gun_end_x)
    sh $a0, %lo(coaster_right_gun_end_x)($at)
    lw $ra, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine jet 800A1198 CoasterDrawShotModel
# WHAT IT DOES: Draws the model that turns on the screen after a target was shot, with the points it gave.
# HOW: The node's matrix is used as it is, so the model stands before the camera wherever that is. The model goes into
#      the second ordering table, by a sixteenth of its depth.
# Entry: the display, the node, a value added to its place in the table and two values not used.
#      Exit: the next packet stands in the display.
.section .text.CoasterDrawShotModel, "ax", @progbits
.globl CoasterDrawShotModel
CoasterDrawShotModel:
    addiu $sp, $sp, -0x28
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(coaster_work_matrix)
    addiu $a0, $a0, %lo(coaster_work_matrix)
    sw $ra, 0x24($sp)
    lw $v1, 0x0($a0)
    lhu $v0, 0x4($a1)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x6($a1)
    nop
    sh $v0, 0x2($v1)
    lhu $v0, 0x8($a1)
    nop
    sh $v0, 0x4($v1)
    lhu $v0, 0xA($a1)
    nop
    sh $v0, 0x6($v1)
    lhu $v0, 0xC($a1)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0xE($a1)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x10($a1)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, 0x12($a1)
    nop
    sh $v0, 0xE($v1)
    lhu $v0, 0x14($a1)
    nop
    sh $v0, 0x10($v1)
    lw $v0, 0x18($a1)
    nop
    sw $v0, 0x14($v1)
    lw $v0, 0x1C($a1)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x20($a1)
    nop
    sw $v0, 0x1C($v1)
    lw $a3, 0x0($a0)
    nop
    addu $t4, $a3, $zero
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
    lw $a0, 0x0($a0)
    nop
    addu $t4, $a0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    sll $a2, $a2, 16
    lw $v0, 0x0($a1)
    sra $a2, $a2, 14
    lw $v0, 0xC($v0)
    addiu $a2, $a2, 0x4098
    sw $v0, 0x10($sp)
    lw $v0, 0x4370($s0)
    addu $a2, $s0, $a2
    sw $a2, 0x18($sp)
    sw $v0, 0x14($sp)
    lw $v0, 0x0($a1)
    addiu $a0, $sp, 0x10
    jal CoasterDrawShotTriangles
     sw $v0, 0x1C($sp)
    sw $v0, 0x4370($s0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine jet 800A12EC DrawCoasterScenery
# WHAT IT DOES: Draws the triangles of the track and the land that belong to this part of the ride.
# HOW: Follows the list of triangles from its first one. Each is drawn by itself.
# Entry: nothing. Exit: the next packet stands in the display.
.section .text.DrawCoasterScenery, "ax", @progbits
.globl DrawCoasterScenery
DrawCoasterScenery:
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $a1, 0x4370($v0)
    lui $v0, %hi(coaster_listed_triangles)
    lhu $v0, %lo(coaster_listed_triangles)($v0)
    lui $s1, %hi(coaster_land_triangles)
    lw $s1, %lo(coaster_land_triangles)($s1)
    beq $v0, $zero, .L800A137C
     nop
    lui $s0, %hi(coaster_first_triangle)
    lhu $s0, %lo(coaster_first_triangle)($s0)
    lui $s3, %hi(coaster_triangle_links)
    addiu $s3, $s3, %lo(coaster_triangle_links)
    ori $s2, $zero, 0xFFFF
.L800A133C:
    andi $s0, $s0, 0xFFFF
    sll $a0, $s0, 3
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $s1, $a0
    lui $a2, %hi(coaster_display)
    lw $a2, %lo(coaster_display)($a2)
    addu $a3, $a0, $zero
    jal CoasterDrawTriangle
     addiu $a2, $a2, 0x70
    sll $s0, $s0, 2
    addu $s0, $s0, $s3
    lhu $s0, 0x2($s0)
    nop
    bne $s0, $s2, .L800A133C
     addu $a1, $v0, $zero
.L800A137C:
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    nop
    sw $a1, 0x4370($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine jet 800A13AC DrawCoasterTrack
# WHAT IT DOES: Draws the pieces of the track the car runs on.
# HOW: Follows the list of pieces. A piece lies between two places of the left rail and the same two of the right one.
# Entry: nothing; the list is not empty. Exit: the next packet stands in the display.
.section .text.DrawCoasterTrack, "ax", @progbits
.globl DrawCoasterTrack
DrawCoasterTrack:
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(coaster_first_piece)
    lhu $s0, %lo(coaster_first_piece)($s0)
    sw $s1, 0x14($sp)
    lui $s1, %hi(coaster_piece_links)
    addiu $s1, $s1, %lo(coaster_piece_links)
    sw $ra, 0x18($sp)
    lw $a1, 0x437C($v0)
.L800A13D8:
    andi $s0, $s0, 0xFFFF
    sll $v0, $s0, 3
    lui $a0, %hi(coaster_left_rail)
    lw $a0, %lo(coaster_left_rail)($a0)
    lui $a2, %hi(coaster_display)
    lw $a2, %lo(coaster_display)($a2)
    lui $a3, %hi(coaster_right_rail)
    lw $a3, %lo(coaster_right_rail)($a3)
    addu $a0, $a0, $v0
    addiu $a2, $a2, 0x70
    jal CoasterDrawTrackPiece
     addu $a3, $a3, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $s1
    addu $a1, $v0, $zero
    lhu $s0, 0x2($s0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $s0, 0xFFFF
    bne $v1, $v0, .L800A13D8
     nop
    lui $v0, %hi(coaster_display)
    lw $v0, %lo(coaster_display)($v0)
    nop
    sw $a1, 0x437C($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A1450 CoasterSetTrackView
# WHAT IT DOES: Sets the view for the track, which has no matrix of its own.
# HOW: A matrix that turns nothing gets the camera's place with its sign changed, goes through the view's turn and is
#      set for the geometry processor.
# Entry: nothing. Exit: the matrix also stays in the fast RAM.
.section .text.CoasterSetTrackView, "ax", @progbits
.globl CoasterSetTrackView
CoasterSetTrackView:
    lui $a0, %hi(coaster_plain_matrix)
    addiu $a0, $a0, %lo(coaster_plain_matrix)
    lui $v0, %hi(coaster_camera)
    lw $v0, %lo(coaster_camera)($v0)
    lw $v1, 0x0($a0)
    subu $v0, $zero, $v0
    sw $v0, 0x14($v1)
    lui $v0, %hi(D_800A83AC)
    lw $v0, %lo(D_800A83AC)($v0)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x18($v1)
    lui $v0, %hi(D_800A83B0)
    lw $v0, %lo(D_800A83B0)($v0)
    lui $a1, %hi(coaster_view)
    addiu $a1, $a1, %lo(coaster_view)
    subu $v0, $zero, $v0
    sw $v0, 0x1C($v1)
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
    lw $a2, 0x0($a0)
    nop
    addu $t4, $a2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v1, %hi(coaster_work_matrix)
    addiu $v1, $v1, %lo(coaster_work_matrix)
    lw $a2, 0x0($v1)
    nop
    addu $t4, $a2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x2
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
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x4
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
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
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
    lw $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x14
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
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lw $a2, 0x0($v1)
    nop
    addu $t4, $a2, $zero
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
    lw $v1, 0x0($v1)
    nop
    addu $t4, $v1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    jr $ra
     nop
