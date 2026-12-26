# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A2EF0 ResetRide
# WHAT IT DOES: Starts a race: clears its counters and puts the rider on a piece of the course.
# HOW: He stands in the middle of the piece's first row, whose ends lie in the spare values of the corners, and looks
#      along the piece. His triangle is looked up. Then the effects and the ghosts are set up. The ways to the second
#      and to the third course are closed as long as the course before has fewer than 70 points.
# Entry: the part of the course, the piece in it, the rider's first step. Exit: all of the race's state.
.section .text.ResetRide, "ax", @progbits
.globl ResetRide
ResetRide:
    addiu $sp, $sp, -0x50
    sw $s1, 0x3C($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a2, $zero
    sll $v1, $a0, 5
    lui $v0, %hi(saucer_course_parts)
    addiu $v0, $v0, %lo(saucer_course_parts)
    addu $v1, $v1, $v0
    sw $ra, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    lui $at, %hi(saucer_race_time)
    sw $zero, %lo(saucer_race_time)($at)
    lui $at, %hi(saucer_race_time_before)
    sw $zero, %lo(saucer_race_time_before)($at)
    lw $v0, 0x8($v1)
    sll $s2, $s1, 1
    lui $at, %hi(saucer_is_race_against_clock)
    sh $zero, %lo(saucer_is_race_against_clock)($at)
    lui $at, %hi(saucer_is_race_timed)
    sb $zero, %lo(saucer_is_race_timed)($at)
    lui $at, %hi(saucer_shown_speed)
    sh $zero, %lo(saucer_shown_speed)($at)
    lui $at, %hi(saucer_is_race_paused)
    sh $zero, %lo(saucer_is_race_paused)($at)
    lui $at, %hi(saucer_spray_wait)
    sh $zero, %lo(saucer_spray_wait)($at)
    lui $at, %hi(saucer_mistake_count)
    sh $zero, %lo(saucer_mistake_count)($at)
    lui $at, %hi(saucer_balloon_points_taken)
    sh $zero, %lo(saucer_balloon_points_taken)($at)
    lui $at, %hi(saucer_has_boost)
    sh $zero, %lo(saucer_has_boost)($at)
    lui $at, %hi(saucer_course_number)
    sh $zero, %lo(saucer_course_number)($at)
    lui $at, %hi(saucer_course_part_number)
    sh $a0, %lo(saucer_course_part_number)($at)
    lui $at, %hi(saucer_course_part)
    sw $v1, %lo(saucer_course_part)($at)
    lui $at, %hi(saucer_piece_in_part)
    sh $s1, %lo(saucer_piece_in_part)($at)
    addu $v0, $v0, $s1
    lbu $a0, 0x0($v0)
    lui $a2, %hi(saucer_camera_start_place)
    addiu $a2, $a2, %lo(saucer_camera_start_place)
    lui $a1, %hi(saucer_camera_place)
    addiu $a1, $a1, %lo(saucer_camera_place)
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lwl $v0, 0xB($a2)
    lwr $v0, 0x8($a2)
    lwl $v1, 0xF($a2)
    lwr $v1, 0xC($a2)
    swl $v0, 0xB($a1)
    swr $v0, 0x8($a1)
    swl $v1, 0xF($a1)
    swr $v1, 0xC($a1)
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    ori $v0, $zero, 0x800
    lui $at, %hi(saucer_camera)
    sh $zero, %lo(saucer_camera)($at)
    lui $at, %hi(D_80103CD6)
    sh $v0, %lo(D_80103CD6)($at)
    lui $at, %hi(D_80103CD8)
    sh $zero, %lo(D_80103CD8)($at)
    lw $v0, 0x18($v1)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    sll $s0, $a0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    addu $s0, $s0, $a0
    addu $v0, $s2, $v0
    lh $v0, 0x0($v0)
    sll $s0, $s0, 2
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x1A($sp)
    sh $zero, 0x1E($sp)
    sh $v0, 0x20($sp)
    lui $v0, %hi(saucer_course_pieces)
    addiu $v0, $v0, %lo(saucer_course_pieces)
    addu $s0, $s0, $v0
    sh $zero, 0x22($sp)
    sh $v1, 0x1C($sp)
    subu $v1, $zero, $v1
    sh $a1, 0x18($sp)
    sh $v1, 0x24($sp)
    sh $zero, 0x26($sp)
    sh $a1, 0x28($sp)
    lh $v0, 0xE($s0)
    lh $v1, 0x1E($s0)
    addiu $a0, $sp, 0x18
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x10($sp)
    lh $v0, 0x22($s0)
    lh $v1, 0x172($s0)
    addiu $a1, $sp, 0x10
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x12($sp)
    lh $v0, 0x26($s0)
    lh $v1, 0x36($s0)
    addu $a2, $a1, $zero
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal ApplyMatrixSV
     sh $v0, 0x14($sp)
    addu $s1, $s2, $s1
    lui $a0, %hi(saucer_course_part)
    lw $a0, %lo(saucer_course_part)($a0)
    sll $s1, $s1, 2
    lw $v0, 0x1C($a0)
    lh $a3, 0x10($sp)
    addu $v0, $s1, $v0
    lw $v1, 0x0($v0)
    lh $a2, 0x12($sp)
    addu $a3, $a3, $v1
    lui $at, %hi(saucer_piece_origin)
    sw $v1, %lo(saucer_piece_origin)($at)
    lw $v0, 0x1C($a0)
    sll $a3, $a3, 12
    addu $v0, $s1, $v0
    lw $a1, 0x4($v0)
    lh $v1, 0x14($sp)
    addu $a2, $a2, $a1
    lui $at, %hi(D_80106A34)
    sw $a1, %lo(D_80106A34)($at)
    lw $v0, 0x1C($a0)
    sll $a2, $a2, 12
    addu $s1, $s1, $v0
    lw $v0, 0x8($s1)
    addu $a1, $s0, $zero
    lui $at, %hi(kept_rider_place)
    sw $a3, %lo(kept_rider_place)($at)
    sra $a3, $a3, 12
    lui $at, %hi(D_800DDE4C)
    sw $a2, %lo(D_800DDE4C)($at)
    sra $a2, $a2, 12
    lui $at, %hi(D_800DDE58)
    sw $zero, %lo(D_800DDE58)($at)
    lui $at, %hi(D_800DDE5C)
    sw $zero, %lo(D_800DDE5C)($at)
    lui $at, %hi(D_800DDE60)
    sw $zero, %lo(D_800DDE60)($at)
    lui $at, %hi(D_800DDE98)
    sh $zero, %lo(D_800DDE98)($at)
    addu $v1, $v1, $v0
    sll $v1, $v1, 12
    lui $at, %hi(D_80106A38)
    sw $v0, %lo(D_80106A38)($at)
    lui $at, %hi(D_800DDE50)
    sw $v1, %lo(D_800DDE50)($at)
    lw $v0, 0x18($a0)
    addiu $a0, $sp, 0x10
    addu $s2, $s2, $v0
    lhu $v0, 0x0($s2)
    sra $v1, $v1, 12
    lui $at, %hi(D_800DDE9C)
    sh $zero, %lo(D_800DDE9C)($at)
    lui $at, %hi(D_800DDE88)
    sh $zero, %lo(D_800DDE88)($at)
    lui $at, %hi(D_800DDE80)
    sh $zero, %lo(D_800DDE80)($at)
    lui $at, %hi(D_800DDE8A)
    sh $zero, %lo(D_800DDE8A)($at)
    lui $at, %hi(D_800DDE82)
    sh $zero, %lo(D_800DDE82)($at)
    lui $at, %hi(D_800DDE8C)
    sh $zero, %lo(D_800DDE8C)($at)
    lui $at, %hi(D_800DDE84)
    sh $zero, %lo(D_800DDE84)($at)
    lui $at, %hi(D_800DDE30)
    sh $s3, %lo(D_800DDE30)($at)
    lui $at, %hi(D_800DDE38)
    sh $zero, %lo(D_800DDE38)($at)
    sh $a3, 0x10($sp)
    lui $at, %hi(D_800DDE9A)
    sh $v0, %lo(D_800DDE9A)($at)
    sh $a2, 0x12($sp)
    jal FindSlopeFace
     sh $v1, 0x14($sp)
    lui $at, %hi(saucer_face_number)
    sh $v0, %lo(saucer_face_number)($at)
    jal ClearSnowPuffs
     nop
    jal ClearSlopePieces
     nop
    jal ClearSlopeActors
     nop
    jal ResetRiderModelAndSound
     nop
    jal InitFigurePage
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_800B836E)
    sh $v0, %lo(D_800B836E)($at)
    lui $at, %hi(D_800B837E)
    sh $v0, %lo(D_800B837E)($at)
    lui $at, %hi(D_800B838E)
    sh $v0, %lo(D_800B838E)($at)
    lui $v0, %hi(saucer_best_points)
    lbu $v0, %lo(saucer_best_points)($v0)
    lui $v1, %hi(D_80106AC5)
    lbu $v1, %lo(D_80106AC5)($v1)
    lui $at, %hi(D_800B835E)
    sh $zero, %lo(D_800B835E)($at)
    lui $at, %hi(D_800B8360)
    sh $zero, %lo(D_800B8360)($at)
    lui $at, %hi(saucer_path_angle)
    sh $zero, %lo(saucer_path_angle)($at)
    lui $at, %hi(saucer_piece_angle)
    sh $zero, %lo(saucer_piece_angle)($at)
    lui $at, %hi(saucer_was_race_finished)
    sb $zero, %lo(saucer_was_race_finished)($at)
    lui $at, %hi(saucer_step_state)
    sw $zero, %lo(saucer_step_state)($at)
    sltiu $v0, $v0, 0x46
    sltiu $v1, $v1, 0x46
    lui $at, %hi(D_800C824E)
    sb $v0, %lo(D_800C824E)($at)
    lui $at, %hi(D_800C828E)
    sb $v1, %lo(D_800C828E)($at)
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
