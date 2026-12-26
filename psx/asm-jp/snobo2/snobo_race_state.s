# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A2490 KeepRiderPlace
# WHAT IT DOES: Keeps the rider's place, so that a step off the slope can be undone.
# HOW: Beside the place it notes three numbers: the piece within the part, the piece within the whole course, and the
#      triangle. The part itself is not noted, nor the movement.
# Entry: nothing. Exit: saucer_kept_rider_place.
.section .text.KeepRiderPlace, "ax", @progbits
.globl KeepRiderPlace
KeepRiderPlace:
    lui $v0, %hi(saucer_piece_in_part)
    lhu $v0, %lo(saucer_piece_in_part)($v0)
    lui $v1, %hi(saucer_piece_in_course)
    lhu $v1, %lo(saucer_piece_in_course)($v1)
    lui $a0, %hi(saucer_face_number)
    lhu $a0, %lo(saucer_face_number)($a0)
    lui $t0, %hi(kept_rider_place)
    addiu $t0, $t0, %lo(kept_rider_place)
    lui $a3, %hi(saucer_kept_rider_place)
    addiu $a3, $a3, %lo(saucer_kept_rider_place)
    lw $a1, 0x0($t0)
    lw $a2, 0x4($t0)
    sw $a1, 0x0($a3)
    sw $a2, 0x4($a3)
    lw $a1, 0x8($t0)
    lw $a2, 0xC($t0)
    sw $a1, 0x8($a3)
    sw $a2, 0xC($a3)
    lui $at, %hi(piece_in_part)
    sh $v0, %lo(piece_in_part)($at)
    lui $at, %hi(piece_in_course)
    sh $v1, %lo(piece_in_course)($at)
    lui $at, %hi(face_number)
    sh $a0, %lo(face_number)($at)
    jr $ra
     nop

# @routine snobo2 800A2560 TakePiecePlace
# WHAT IT DOES: Takes over the place at which the rider's piece of the course begins.
# HOW: The present part has a table with the place of each of its pieces, in whole pixels. The three values are
#      copied from there.
# Entry: the piece in saucer_piece_in_part. Exit: saucer_piece_origin.
.section .text.TakePiecePlace, "ax", @progbits
.globl TakePiecePlace
TakePiecePlace:
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lui $a0, %hi(saucer_course_part)
    lw $a0, %lo(saucer_course_part)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x1C($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($v0)
    lui $at, %hi(saucer_piece_origin)
    sw $v1, %lo(saucer_piece_origin)($at)
    lw $v1, 0x4($v0)
    lui $at, %hi(D_80106A34)
    sw $v1, %lo(D_80106A34)($at)
    lw $v0, 0x8($v0)
    lui $at, %hi(D_80106A38)
    sw $v0, %lo(D_80106A38)($at)
    jr $ra
     nop

# @routine snobo2 800A25B0 EaseRiderTilt
# WHAT IT DOES: Lets the rider's shown tilt follow the slope slowly.
# HOW: Sideways it takes an eighth of what is missing, forwards a quarter, and at least 1.
# Entry: nothing. Exit: the rider's tilt.
.section .text.EaseRiderTilt, "ax", @progbits
.globl EaseRiderTilt
EaseRiderTilt:
    lui $v0, %hi(D_800DDE84)
    lh $v0, %lo(D_800DDE84)($v0)
    lui $v1, %hi(D_800DDE8C)
    lh $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $a0, $v0, $v1
    beq $a0, $zero, .L800A2604
     addiu $sp, $sp, -0x10
    bgez $a0, .L800A25DC
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A25DC:
    sra $v0, $v0, 3
    bne $v0, $zero, .L800A25EC
     nop
    ori $v0, $zero, 0x1
.L800A25EC:
    bgez $a0, .L800A25F8
     nop
    subu $v0, $zero, $v0
.L800A25F8:
    addu $v0, $v1, $v0
    lui $at, %hi(D_800DDE8C)
    sh $v0, %lo(D_800DDE8C)($at)
.L800A2604:
    lui $v0, %hi(D_800DDE80)
    lh $v0, %lo(D_800DDE80)($v0)
    lui $v1, %hi(D_800DDE88)
    lh $v1, %lo(D_800DDE88)($v1)
    nop
    subu $a0, $v0, $v1
    beq $a0, $zero, .L800A2658
     nop
    bgez $a0, .L800A2630
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A2630:
    sra $v0, $v0, 2
    bne $v0, $zero, .L800A2640
     nop
    ori $v0, $zero, 0x1
.L800A2640:
    bgez $a0, .L800A264C
     nop
    subu $v0, $zero, $v0
.L800A264C:
    addu $v0, $v1, $v0
    lui $at, %hi(D_800DDE88)
    sh $v0, %lo(D_800DDE88)($at)
.L800A2658:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo2 800A2794 FollowSlopePath
# WHAT IT DOES: Works out the course's direction at the rider and sets the camera.
# HOW: Makes the turns of the way and of the piece, then the camera's own height and angle, and then the view: from
#      behind for mode 0, else one of the others.
# Entry: the camera's mode. Exit: saucer_path_angle, saucer_piece_angle and their matrices, and the view.
.section .text.FollowSlopePath, "ax", @progbits
.globl FollowSlopePath
FollowSlopePath:
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x8($v0)
    lui $s1, %hi(saucer_rider_in_piece)
    addiu $s1, $s1, %lo(saucer_rider_in_piece)
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    addu $a0, $s1, $zero
    sll $s0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    lui $v0, %hi(saucer_course_pieces)
    addiu $v0, $v0, %lo(saucer_course_pieces)
    addu $s0, $s0, $v0
    jal GetPathAngle
     addu $a1, $s0, $zero
    andi $v0, $v0, 0xFFF
    lui $at, %hi(saucer_path_angle)
    sh $v0, %lo(saucer_path_angle)($at)
    sll $v0, $v0, 2
    lui $a2, %hi(sin_cos_rows)
    addiu $a2, $a2, %lo(sin_cos_rows)
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    lui $v0, %hi(saucer_piece_in_part)
    lh $v0, %lo(saucer_piece_in_part)($v0)
    ori $a3, $zero, 0x1000
    lui $at, %hi(D_801069AC)
    sh $v1, %lo(D_801069AC)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(D_801069B4)
    sh $v1, %lo(D_801069B4)($at)
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    addu $a0, $s1, $zero
    lui $at, %hi(D_801069AA)
    sh $zero, %lo(D_801069AA)($at)
    lui $at, %hi(D_801069AE)
    sh $zero, %lo(D_801069AE)($at)
    lui $at, %hi(D_801069B0)
    sh $a3, %lo(D_801069B0)($at)
    lui $at, %hi(D_801069B2)
    sh $zero, %lo(D_801069B2)($at)
    lui $at, %hi(D_801069B6)
    sh $zero, %lo(D_801069B6)($at)
    lui $at, %hi(D_801069B8)
    sh $a1, %lo(D_801069B8)($at)
    lw $v1, 0x18($v1)
    sll $v0, $v0, 1
    lui $at, %hi(path_matrix)
    sh $a1, %lo(path_matrix)($at)
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    addu $a1, $s0, $zero
    lui $at, %hi(saucer_piece_angle)
    sh $v0, %lo(saucer_piece_angle)($at)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    lui $at, %hi(D_80106A06)
    sh $zero, %lo(D_80106A06)($at)
    lui $at, %hi(D_80106A0A)
    sh $zero, %lo(D_80106A0A)($at)
    lui $at, %hi(D_80106A0C)
    sh $a3, %lo(D_80106A0C)($at)
    lui $at, %hi(D_80106A0E)
    sh $zero, %lo(D_80106A0E)($at)
    lui $at, %hi(D_80106A12)
    sh $zero, %lo(D_80106A12)($at)
    lui $at, %hi(D_80106A08)
    sh $v1, %lo(D_80106A08)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(piece_matrix)
    sh $v0, %lo(piece_matrix)($at)
    lui $at, %hi(D_80106A10)
    sh $v1, %lo(D_80106A10)($at)
    lui $at, %hi(D_80106A14)
    sh $v0, %lo(D_80106A14)($at)
    jal FindCameraTarget
     lui $a2, 0x1F80
    beq $s2, $zero, .L800A2928
     lui $a0, 0x1F80
    jal MoveSaucerCameraFromPlace
     addu $a1, $s2, $zero
    j .L800A2930
     nop
.L800A2928:
    jal MoveSaucerRaceCamera
     lui $a0, 0x1F80
.L800A2930:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
