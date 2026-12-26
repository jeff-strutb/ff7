# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A294C KeepRideAsGhost
# WHAT IT DOES: Keeps the present ride as the ghost of its course.
# HOW: Copies all 0x6800 words of the present ride's frames, however long it was, with the number of frames and the
#      time. The course's entry is marked as holding a ride.
# Entry: the course in saucer_course_number. Exit: the course's entry of saucer_ghost_rides.
.section .text.KeepRideAsGhost, "ax", @progbits
.globl KeepRideAsGhost
KeepRideAsGhost:
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    lui $v1, %hi(saucer_ghost_rides)
    addiu $v1, $v1, %lo(saucer_ghost_rides)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    lw $a1, 0x8($v0)
    ori $v1, $zero, 0x1
    sh $v1, 0x0($v0)
    lui $v1, %hi(D_800B83A6)
    lhu $v1, %lo(D_800B83A6)($v1)
    ori $a0, $zero, 0x67FF
    sh $v1, 0x4($v0)
    lui $v1, %hi(saucer_race_time)
    lw $v1, %lo(saucer_race_time)($v1)
    addiu $a2, $zero, -0x1
    sw $v1, 0xC($v0)
    lui $v1, %hi(D_800B83AC)
    lw $v1, %lo(D_800B83AC)($v1)
.L800A2998:
    nop
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a0, $a0, -0x1
    sw $v0, 0x0($a1)
    bne $a0, $a2, .L800A2998
     addiu $a1, $a1, 0x4
    jr $ra
     nop

# @routine snobo2 800A29BC RecordRide
# WHAT IT DOES: Writes a frame of the present ride down.
# HOW: 15 bytes a frame, up to 7088 frames: three values of the place without their last 8 bits, then the two tilts with
#      the way he looks between them.
# Entry: nothing. Exit: the first entry of saucer_ghost_rides has one more frame, once the rider is on one of the courses.
.section .text.RecordRide, "ax", @progbits
.globl RecordRide
RecordRide:
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    nop
    beq $v0, $zero, .L800A2AE0
     nop
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A2AE0
     nop
    lui $a2, %hi(D_800B83A6)
    addiu $a2, $a2, %lo(D_800B83A6)
    lh $a1, 0x0($a2)
    nop
    slti $v0, $a1, 0x1BB0
    beq $v0, $zero, .L800A2AE0
     sll $v1, $a1, 4
    subu $v1, $v1, $a1
    addiu $a0, $a1, 0x1
    lui $a1, %hi(kept_rider_place)
    lw $a1, %lo(kept_rider_place)($a1)
    lui $v0, %hi(D_800B83AC)
    lw $v0, %lo(D_800B83AC)($v0)
    sh $a0, 0x0($a2)
    addu $v1, $v1, $v0
    sra $v0, $a1, 24
    sb $v0, 0x0($v1)
    sra $v0, $a1, 16
    sb $v0, 0x1($v1)
    sra $v0, $a1, 8
    sb $v0, 0x2($v1)
    lui $a1, %hi(D_800DDE8C)
    lw $a1, %lo(D_800DDE8C)($a1)
    nop
    sra $v0, $a1, 24
    sb $v0, 0x3($v1)
    sra $v0, $a1, 16
    sb $v0, 0x4($v1)
    sra $v0, $a1, 8
    sb $v0, 0x5($v1)
    lui $a1, %hi(D_800DDE90)
    lw $a1, %lo(D_800DDE90)($a1)
    nop
    sra $v0, $a1, 24
    sb $v0, 0x6($v1)
    sra $v0, $a1, 16
    sb $v0, 0x7($v1)
    sra $v0, $a1, 8
    sb $v0, 0x8($v1)
    lui $v0, %hi(D_800DDEC8)
    lhu $v0, %lo(D_800DDEC8)($v0)
    nop
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    sra $v0, $v0, 24
    sb $v0, 0x9($v1)
    sb $a1, 0xA($v1)
    lui $v0, %hi(D_800DDEDA)
    lhu $v0, %lo(D_800DDEDA)($v0)
    nop
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    sra $v0, $v0, 24
    sb $v0, 0xB($v1)
    sb $a1, 0xC($v1)
    lui $v0, %hi(D_800DDECC)
    lhu $v0, %lo(D_800DDECC)($v0)
    nop
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    sra $v0, $v0, 24
    sb $v0, 0xD($v1)
    sb $a1, 0xE($v1)
.L800A2AE0:
    jr $ra
     nop

# @routine snobo2 800A2AE8 DrawGhost
# WHAT IT DOES: Lets the ghost of the course ride along.
# HOW: Takes the next of its frames, unless the race stands still or it has none left, and makes its matrix as for the
#      rider. Two things are put on the slope, one on the other. With the third look the second of them changes from
#      frame to frame.
# Entry: the course in saucer_course_number, the look in saucer_ghost_look. Exit: saucer_slope_things has two more things.
.section .text.DrawGhost, "ax", @progbits
.globl DrawGhost
DrawGhost:
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    beq $v0, $zero, .L800A2ED4
     sw $s0, 0x18($sp)
    sll $v0, $v0, 4
    lui $v1, %hi(saucer_ghost_rides)
    addiu $v1, $v1, %lo(saucer_ghost_rides)
    addu $a1, $v0, $v1
    lh $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800A2ED4
     nop
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    lh $a3, 0x2($a1)
    beq $v0, $zero, .L800A2B58
     lui $s2, %hi(D_1F80005C)
    lh $v0, 0x4($a1)
    addiu $v1, $a3, 0x1
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A2B58
     nop
    addu $a3, $v1, $zero
    sh $v1, 0x2($a1)
.L800A2B58:
    bltz $a3, .L800A2ED4
     nop
    lui $v0, %hi(saucer_ghost_look)
    lh $v0, %lo(saucer_ghost_look)($v0)
    nop
    beq $v0, $zero, .L800A2ED4
     ori $a0, $s2, 0x10
    sll $s0, $a3, 4
    subu $s0, $s0, $a3
    lw $v0, 0x8($a1)
    addiu $s1, $s2, %lo(D_1F800040)
    addu $s0, $s0, $v0
    lbu $v0, 0x9($s0)
    lbu $v1, 0xA($s0)
    addu $a1, $s1, $zero
    sh $zero, %lo(D_1F800012)($s2)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, %lo(D_1F800010)($s2)
    lbu $v0, 0xD($s0)
    lbu $v1, 0xE($s0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    jal RotMatrixYXZ
     sh $v1, %lo(D_1F800014)($s2)
    addu $a0, $s1, $zero
    ori $a1, $s2, 0x60
    addu $a2, $s1, $zero
    lbu $v0, 0xB($s0)
    lbu $v1, 0xC($s0)
    sll $v0, $v0, 8
    or $v0, $v0, $v1
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, %lo(D_1F800062)($s2)
    sh $zero, %lo(D_1F800066)($s2)
    sh $v0, %lo(D_1F800068)($s2)
    sh $zero, %lo(D_1F80006A)($s2)
    sh $zero, %lo(D_1F80006E)($s2)
    sh $v1, %lo(D_1F800064)($s2)
    subu $v1, $zero, $v1
    sh $a3, %lo(D_1F800060)($s2)
    sh $v1, %lo(D_1F80006C)($s2)
    jal MulMatrix0
     sh $a3, %lo(D_1F800070)($s2)
    lui $a0, %hi(saucer_view)
    addiu $a0, $a0, %lo(saucer_view)
    addu $a1, $s1, $zero
    addu $a2, $a1, $zero
    lbu $a3, 0x0($s0)
    lbu $v1, 0x1($s0)
    lbu $v0, 0x2($s0)
    sll $a3, $a3, 24
    sll $v1, $v1, 16
    or $a3, $a3, $v1
    sll $v0, $v0, 8
    or $a3, $a3, $v0
    lui $v1, %hi(saucer_piece_origin)
    lw $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $a3, 12
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800054)($s2)
    lbu $a3, 0x3($s0)
    lbu $v1, 0x4($s0)
    lbu $v0, 0x5($s0)
    sll $a3, $a3, 24
    sll $v1, $v1, 16
    or $a3, $a3, $v1
    sll $v0, $v0, 8
    or $a3, $a3, $v0
    lui $v1, %hi(D_80106A64)
    lw $v1, %lo(D_80106A64)($v1)
    sra $v0, $a3, 12
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800058)($s2)
    lbu $a3, 0x6($s0)
    lbu $v1, 0x7($s0)
    lbu $v0, 0x8($s0)
    sll $a3, $a3, 24
    sll $v1, $v1, 16
    or $a3, $a3, $v1
    sll $v0, $v0, 8
    or $a3, $a3, $v0
    lui $v1, %hi(D_80106A68)
    lw $v1, %lo(D_80106A68)($v1)
    sra $v0, $a3, 12
    subu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, %lo(D_1F80005C)($s2)
    lui $t0, %hi(saucer_ghost_look)
    lh $t0, %lo(saucer_ghost_look)($t0)
    nop
    slti $v0, $t0, 0x3
    beq $v0, $zero, .L800A2DE0
     nop
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    lui $a3, %hi(saucer_slope_things)
    addiu $a3, $a3, %lo(saucer_slope_things)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v1, %lo(D_1F800040)($s2)
    lw $a0, %lo(D_1F800044)($s2)
    lw $a1, %lo(D_1F800048)($s2)
    lw $a2, %lo(D_1F80004C)($s2)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, %lo(D_1F800050)($s2)
    lw $a0, %lo(D_1F800054)($s2)
    lw $a1, %lo(D_1F800058)($s2)
    lw $a2, %lo(D_1F80005C)($s2)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    addiu $a1, $t0, -0x1
    sll $a1, $a1, 2
    sh $zero, 0x20($v0)
    lui $at, %hi(saucer_ghost_models)
    addu $at, $at, $a1
    lhu $v1, %lo(saucer_ghost_models)($at)
    lui $a0, %hi(saucer_slope_thing_count)
    lhu $a0, %lo(saucer_slope_thing_count)($a0)
    ori $a2, $zero, 0x3
    sw $a2, 0x24($v0)
    sw $zero, 0x28($v0)
    sh $v1, 0x22($v0)
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    ori $v1, $zero, 0x2
    sh $v1, 0x20($v0)
    lui $at, %hi(D_800B843A)
    addu $at, $at, $a1
    lhu $v1, %lo(D_800B843A)($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(saucer_slope_thing_count)
    sh $a0, %lo(saucer_slope_thing_count)($at)
    j .L800A2ECC
     sw $a2, 0x24($v0)
.L800A2DE0:
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    lui $a0, %hi(saucer_slope_things)
    addiu $a0, $a0, %lo(saucer_slope_things)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v1, %lo(D_1F800040)($s2)
    lw $a1, %lo(D_1F800044)($s2)
    lw $a2, %lo(D_1F800048)($s2)
    lw $a3, %lo(D_1F80004C)($s2)
    sw $v1, 0x0($v0)
    sw $a1, 0x4($v0)
    sw $a2, 0x8($v0)
    sw $a3, 0xC($v0)
    lw $v1, %lo(D_1F800050)($s2)
    lw $a1, %lo(D_1F800054)($s2)
    lw $a2, %lo(D_1F800058)($s2)
    lw $a3, %lo(D_1F80005C)($s2)
    sw $v1, 0x10($v0)
    sw $a1, 0x14($v0)
    sw $a2, 0x18($v0)
    sw $a3, 0x1C($v0)
    ori $v1, $zero, 0x118
    lui $a1, %hi(saucer_slope_thing_count)
    lhu $a1, %lo(saucer_slope_thing_count)($a1)
    ori $a2, $zero, 0x3
    sh $zero, 0x20($v0)
    sh $v1, 0x22($v0)
    sw $a2, 0x24($v0)
    sw $zero, 0x28($v0)
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(saucer_frame)
    lhu $v1, %lo(saucer_frame)($v1)
    ori $a0, $zero, 0x2
    sh $a0, 0x20($v0)
    andi $v1, $v1, 0x6
    lui $at, %hi(saucer_third_ghost_models)
    addu $at, $at, $v1
    lhu $v1, %lo(saucer_third_ghost_models)($at)
    addiu $a1, $a1, 0x1
    lui $at, %hi(saucer_slope_thing_count)
    sh $a1, %lo(saucer_slope_thing_count)($at)
    sw $a2, 0x24($v0)
.L800A2ECC:
    sw $zero, 0x28($v0)
    sh $v1, 0x22($v0)
.L800A2ED4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
