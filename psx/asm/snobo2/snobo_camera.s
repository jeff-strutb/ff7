# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A5C54 FindCameraTarget
# WHAT IT DOES: Finds the place the camera looks at.
# HOW: The place on the course's middle line beside the rider. Its height lies between the heights of the piece's
#      first and last row, by the way the rider has gone inside the piece. It is no more than 64 below the rider. In
#      the end only the height is used: the other two values are the rider's own.
# Entry: the rider's place within the piece, the piece, the fast RAM. Exit: saucer_camera.target.
.section .text.FindCameraTarget, "ax", @progbits
.globl FindCameraTarget
FindCameraTarget:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lui $a1, %hi(saucer_course_part)
    lw $a1, %lo(saucer_course_part)($a1)
    addu $a3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $s1, 0x4($s3)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    lw $v0, 0x8($a1)
    lw $a1, 0x1C($a1)
    addu $v0, $v0, $v1
    addu $a0, $a0, $a1
    lbu $v1, 0x0($v0)
    lw $a0, 0x4($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800B85E0)
    addiu $v1, $v1, %lo(D_800B85E0)
    addu $v0, $v0, $v1
    lh $v1, 0x32($v0)
    lui $a1, %hi(D_80106A64)
    lw $a1, %lo(D_80106A64)($a1)
    addu $v1, $a0, $v1
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    subu $s2, $v1, $a1
    lh $v1, 0x182($v0)
    lh $v0, 0x152($v0)
    addu $v1, $a0, $v1
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    beq $s1, $zero, .L800A5E00
     subu $s4, $a0, $a1
    lui $v0, %hi(angle_in_piece)
    lh $v0, %lo(angle_in_piece)($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    sh $zero, 0x12($s0)
    sh $zero, 0x14($s0)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s0)
    sh $a0, 0x50($s0)
    addiu $a0, $s0, 0x40
    blez $s1, .L800A5DA4
     sh $v1, 0x4C($s0)
    addiu $a1, $s0, 0x10
    lhu $v0, 0x20($s3)
    addu $a2, $a1, $zero
    addu $v0, $s1, $v0
    jal ApplyMatrixSV
     sh $v0, 0x10($s0)
    lhu $v0, 0x10($s0)
    nop
    subu $v0, $v0, $s1
    j .L800A5DD4
     sh $v0, 0x10($s0)
.L800A5DA4:
    addiu $a1, $s0, 0x10
    lh $v0, 0x20($s3)
    addu $a2, $a1, $zero
    subu $s1, $v0, $s1
    subu $v0, $zero, $s1
    jal ApplyMatrixSV
     sh $v0, 0x10($s0)
    lhu $v0, 0x20($s3)
    lhu $v1, 0x10($s0)
    addu $v0, $s1, $v0
    addu $v1, $v1, $v0
    sh $v1, 0x10($s0)
.L800A5DD4:
    lui $v0, %hi(angle_in_piece)
    lh $v0, %lo(angle_in_piece)($v0)
    subu $v1, $s4, $s2
    bgez $v0, .L800A5DEC
     nop
    subu $v0, $zero, $v0
.L800A5DEC:
    mult $v1, $v0
    mflo $v0
    lh $v1, 0x6($s3)
    j .L800A5E2C
     nop
.L800A5E00:
    lhu $v0, 0x20($s3)
    nop
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($a3)
    nop
    sh $v0, 0x14($s0)
    lh $v1, 0x4($a3)
    subu $v0, $s4, $s2
    mult $v0, $v1
    mflo $v0
    lh $v1, 0x36($s3)
.L800A5E2C:
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A5E40
     nop
    break 7
.L800A5E40:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5E58
     lui $at, 0x8000
    bne $v0, $at, .L800A5E58
     nop
    break 6
.L800A5E58:
    mflo $v0
    nop
    addu $s2, $s2, $v0
    addu $a0, $s2, $zero
    lui $v0, %hi(D_800DDE8C)
    lw $v0, %lo(D_800DDE8C)($v0)
    lui $v1, %hi(D_80106A64)
    lw $v1, %lo(D_80106A64)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    addiu $s4, $v0, 0x40
    slt $v0, $s4, $a0
    beq $v0, $zero, .L800A5E94
     nop
    addu $a0, $s4, $zero
.L800A5E94:
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    lui $at, %hi(D_80103D0E)
    sh $a0, %lo(D_80103D0E)($at)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80103D0C)
    sh $v0, %lo(D_80103D0C)($at)
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lui $v1, %hi(D_80106A68)
    lhu $v1, %lo(D_80106A68)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80103D10)
    sh $v0, %lo(D_80103D10)($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A66D0 AimSlopeCamera
# WHAT IT DOES: Sets the camera behind the rider at once.
# HOW: The turns are those of saucer_camera_place with the piece's angle taken off, the place is its place.
# Entry: the fast RAM. Exit: the view's matrix saucer_view.
.section .text.AimSlopeCamera, "ax", @progbits
.globl AimSlopeCamera
AimSlopeCamera:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80103D0C)
    addiu $s1, $s1, %lo(D_80103D0C)
    addiu $a0, $s1, -0x8
    sw $s2, 0x18($sp)
    addiu $s2, $s0, 0x40
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $a2, %hi(saucer_piece_origin)
    lhu $a2, %lo(saucer_piece_origin)($a2)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    lui $t0, %hi(saucer_piece_angle)
    lhu $t0, %lo(saucer_piece_angle)($t0)
    sw $ra, 0x1C($sp)
    sra $v0, $v0, 12
    subu $v0, $v0, $a2
    sra $v1, $v1, 12
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_80106A64)
    lhu $v0, %lo(D_80106A64)($v0)
    lui $a2, %hi(D_800DDE90)
    lw $a2, %lo(D_800DDE90)($a2)
    lui $a3, %hi(saucer_camera_place)
    lhu $a3, %lo(saucer_camera_place)($a3)
    subu $v1, $v1, $v0
    sra $a2, $a2, 12
    lui $at, %hi(D_80103D0E)
    sh $v1, %lo(D_80103D0E)($at)
    lui $v1, %hi(D_80106A68)
    lhu $v1, %lo(D_80106A68)($v1)
    lui $v0, %hi(D_800B8386)
    lhu $v0, %lo(D_800B8386)($v0)
    subu $a2, $a2, $v1
    subu $v0, $v0, $t0
    lui $at, %hi(D_80103D10)
    sh $a2, %lo(D_80103D10)($at)
    sh $a3, -0x8($s1)
    lui $v1, %hi(D_800B8388)
    lhu $v1, %lo(D_800B8388)($v1)
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_80103D06)
    sh $v0, %lo(D_80103D06)($at)
    lui $at, %hi(D_80103D08)
    sh $v1, %lo(D_80103D08)($at)
    jal RotMatrix
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addiu $a2, $s0, 0x10
    lui $v0, %hi(D_800B838C)
    lh $v0, %lo(D_800B838C)($v0)
    lh $v1, 0x10($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x54($s0)
    lui $v0, %hi(D_800B838E)
    lh $v0, %lo(D_800B838E)($v0)
    lh $v1, 0x12($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x58($s0)
    lui $v0, %hi(D_800B8390)
    lh $v0, %lo(D_800B8390)($v0)
    lh $v1, 0x14($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x5C($s0)
    lui $a1, %hi(saucer_view)
    addiu $a1, $a1, %lo(saucer_view)
    lw $v0, 0x40($s0)
    lw $v1, 0x44($s0)
    lw $a0, 0x48($s0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x4C($s0)
    lw $v1, 0x50($s0)
    lw $a0, 0x54($s0)
    sw $v0, 0xC($a1)
    sw $v1, 0x10($a1)
    sw $a0, 0x14($a1)
    lw $v0, 0x58($s0)
    lw $v1, 0x5C($s0)
    sw $v0, 0x18($a1)
    sw $v1, 0x1C($a1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
