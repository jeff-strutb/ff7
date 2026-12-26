# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A5BA8 StartRoad
# WHAT IT DOES: makes ready to lay the road from its beginning.
# HOW: takes the story's or the arcade's course and picture patterns and clears all that the laying keeps.
# Entry: chase_in_arcade = the kind of chase. Exit: the globals of LayRoadPiece.
.section .text.StartRoad, "ax", @progbits
.globl StartRoad
StartRoad:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetUpThingRows
     nop
    lui $v1, %hi(chase_in_arcade)
    lbu $v1, %lo(chase_in_arcade)($v1)
    nop
    bne $v1, $zero, .L800A5BE0
     ori $a0, $zero, 0x1
    lui $v0, %hi(story_course)
    lw $v0, %lo(story_course)($v0)
    nop
    lui $at, %hi(next_course_step)
    sw $v0, %lo(next_course_step)($at)
.L800A5BE0:
    bne $v1, $a0, .L800A5C00
     ori $v0, $zero, 0x1
    lui $v0, %hi(arcade_course)
    lw $v0, %lo(arcade_course)($v0)
    nop
    lui $at, %hi(next_course_step)
    sw $v0, %lo(next_course_step)($at)
    ori $v0, $zero, 0x1
.L800A5C00:
    lui $at, %hi(road_heading)
    sw $zero, %lo(road_heading)($at)
    lui $at, %hi(step_turn_gained)
    sw $zero, %lo(step_turn_gained)($at)
    lui $at, %hi(road_end_pos)
    sw $zero, %lo(road_end_pos)($at)
    lui $at, %hi(D_8010FDAC)
    sw $zero, %lo(D_8010FDAC)($at)
    lui $at, %hi(D_8010FDB0)
    sw $zero, %lo(D_8010FDB0)($at)
    lui $at, %hi(new_step_due)
    sb $v0, %lo(new_step_due)($at)
    lui $at, %hi(course_steps_begun)
    sh $zero, %lo(course_steps_begun)($at)
    lui $at, %hi(turn_per_piece)
    sw $zero, %lo(turn_per_piece)($at)
    lui $at, %hi(road_heading)
    sw $zero, %lo(road_heading)($at)
    lui $at, %hi(step_end_pitch)
    sw $zero, %lo(step_end_pitch)($at)
    lui $at, %hi(step_start_pitch)
    sw $zero, %lo(step_start_pitch)($at)
    lui $at, %hi(pitch_per_piece)
    sw $zero, %lo(pitch_per_piece)($at)
    lui $at, %hi(step_pitch_gained)
    sw $zero, %lo(step_pitch_gained)($at)
    lui $at, %hi(step_end_roll)
    sw $zero, %lo(step_end_roll)($at)
    lui $at, %hi(step_start_roll)
    sw $zero, %lo(step_start_roll)($at)
    lui $at, %hi(roll_per_piece)
    sw $zero, %lo(roll_per_piece)($at)
    lui $at, %hi(step_roll_gained)
    sw $zero, %lo(step_roll_gained)($at)
    bne $v1, $zero, .L800A5CA4
     nop
    lui $v0, %hi(story_road_patterns)
    lw $v0, %lo(story_road_patterns)($v0)
    nop
    lui $at, %hi(road_patterns)
    sw $v0, %lo(road_patterns)($at)
.L800A5CA4:
    bne $v1, $a0, .L800A5CC0
     addu $a1, $zero, $zero
    lui $v0, %hi(arcade_road_patterns)
    lw $v0, %lo(arcade_road_patterns)($v0)
    nop
    lui $at, %hi(road_patterns)
    sw $v0, %lo(road_patterns)($at)
.L800A5CC0:
    lui $a0, %hi(D_800BE59E)
    addiu $a0, $a0, %lo(D_800BE59E)
    lui $at, %hi(pattern_length)
    sb $zero, %lo(pattern_length)($at)
    lui $at, %hi(pattern_length_copy)
    sb $zero, %lo(pattern_length_copy)($at)
    lui $at, %hi(pattern_place)
    sb $zero, %lo(pattern_place)($at)
    lui $at, %hi(pattern_place_copy)
    sb $zero, %lo(pattern_place_copy)($at)
.L800A5CE8:
    ori $v1, $zero, 0x9
    addiu $v0, $a0, 0x12
.L800A5CF0:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A5CF0
     addiu $v0, $v0, -0x2
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x50
    bne $v0, $zero, .L800A5CE8
     addiu $a0, $a0, 0x144
    addu $v1, $zero, $zero
.L800A5D14:
    lui $at, %hi(row_places)
    addiu $at, $at, %lo(row_places)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BD59C)
    addiu $at, $at, %lo(D_800BD59C)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BD5A0)
    addiu $at, $at, %lo(D_800BD5A0)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    addiu $v1, $v1, 0x10
    slti $v0, $v1, 0xA0
    bne $v0, $zero, .L800A5D14
     nop
    lui $at, %hi(tunnel_laid)
    sb $zero, %lo(tunnel_laid)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A5D6C LayRoadPiece
# WHAT IT DOES: lays the next piece of road.
# HOW: when a course step is over it begins the next: a bend's turn for each piece comes from the step's length
#      number, and pitch and roll go evenly from their old value to the step's. The piece's picture comes from the
#      step's pattern, which repeats; from picture 4 on, the tunnel's mouth, all pieces have the tunnel's mark. The road
#      goes on by 256 in its new direction, and the things beside it are made.
# Entry: next_road_piece = the piece, next_course_step = the next course step. Exit: the piece; next_road_piece is one further.
.section .text.LayRoadPiece, "ax", @progbits
.globl LayRoadPiece
LayRoadPiece:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(D_800A0000)
    addiu $v0, $v0, %lo(D_800A0000)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x13($sp)
    swr $v1, 0x10($sp)
    swl $a0, 0x17($sp)
    swr $a0, 0x14($sp)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x1B($sp)
    swr $v1, 0x18($sp)
    swl $a0, 0x1F($sp)
    swr $a0, 0x1C($sp)
    lui $a1, %hi(D_800A0008)
    addiu $a1, $a1, %lo(D_800A0008)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    addiu $s4, $sp, 0x10
    addiu $s5, $sp, 0x18
    lui $v0, %hi(new_step_due)
    lbu $v0, %lo(new_step_due)($v0)
    nop
    beq $v0, $zero, .L800A601C
     addiu $s1, $sp, 0x20
    lui $v0, %hi(next_course_step)
    lw $v0, %lo(next_course_step)($v0)
    lui $v1, %hi(step_end_pitch)
    lw $v1, %lo(step_end_pitch)($v1)
    lui $a1, %hi(step_end_roll)
    lw $a1, %lo(step_end_roll)($a1)
    lhu $a0, 0x2($v0)
    lhu $a2, 0x8($v0)
    lui $at, %hi(step_start_pitch)
    sw $v1, %lo(step_start_pitch)($at)
    lh $v1, 0x6($v0)
    lui $at, %hi(step_start_roll)
    sw $a1, %lo(step_start_roll)($at)
    lhu $a1, 0xA($v0)
    lui $at, %hi(step_roll_gained)
    sw $zero, %lo(step_roll_gained)($at)
    lui $at, %hi(step_pitch_gained)
    sw $zero, %lo(step_pitch_gained)($at)
    lui $at, %hi(step_pieces_left)
    sh $a0, %lo(step_pieces_left)($at)
    lbu $a3, 0x0($v0)
    lh $a0, 0x4($v0)
    lui $at, %hi(step_width)
    sh $a2, %lo(step_width)($at)
    lui $at, %hi(step_end_pitch)
    sw $v1, %lo(step_end_pitch)($at)
    lui $at, %hi(step_pattern)
    sh $a1, %lo(step_pattern)($at)
    lui $at, %hi(step_end_roll)
    sw $a0, %lo(step_end_roll)($at)
    lui $at, %hi(step_bend)
    sb $a3, %lo(step_bend)($at)
    lbu $s0, 0x1($v0)
    nop
    mult $s0, $s0
    mflo $a0
    sll $a0, $a0, 12
    jal csqrt
     addiu $a0, $a0, -0x400
    lui $a2, %hi(step_end_pitch)
    lw $a2, %lo(step_end_pitch)($a2)
    lui $v1, %hi(step_start_pitch)
    lw $v1, %lo(step_start_pitch)($v1)
    lui $a1, %hi(step_pieces_left)
    lh $a1, %lo(step_pieces_left)($a1)
    subu $a2, $a2, $v1
    sll $a2, $a2, 16
    div $zero, $a2, $a1
    bne $a1, $zero, .L800A5EE4
     nop
    break 7
.L800A5EE4:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A5EFC
     lui $at, 0x8000
    bne $a2, $at, .L800A5EFC
     nop
    break 6
.L800A5EFC:
    mflo $a2
    lui $a0, %hi(step_start_roll)
    lw $a0, %lo(step_start_roll)($a0)
    lui $v1, %hi(step_end_roll)
    lw $v1, %lo(step_end_roll)($v1)
    nop
    subu $v1, $v1, $a0
    sll $v1, $v1, 16
    div $zero, $v1, $a1
    bne $a1, $zero, .L800A5F2C
     nop
    break 7
.L800A5F2C:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A5F44
     lui $at, 0x8000
    bne $v1, $at, .L800A5F44
     nop
    break 6
.L800A5F44:
    mflo $v1
    ori $a0, $zero, 0x800
    lui $at, %hi(pitch_per_piece)
    sw $a2, %lo(pitch_per_piece)($at)
    lui $at, %hi(roll_per_piece)
    sw $v1, %lo(roll_per_piece)($at)
    jal ratan2
     addu $a1, $v0, $zero
    lui $a0, %hi(step_pattern)
    lh $a0, %lo(step_pattern)($a0)
    lui $a2, %hi(road_patterns)
    lw $a2, %lo(road_patterns)($a2)
    lui $a1, %hi(course_steps_begun)
    lhu $a1, %lo(course_steps_begun)($a1)
    sll $v0, $v0, 1
    lui $at, %hi(turn_per_piece)
    sw $v0, %lo(turn_per_piece)($at)
    lui $at, %hi(new_step_due)
    sb $zero, %lo(new_step_due)($at)
    lui $at, %hi(step_turn_gained)
    sw $zero, %lo(step_turn_gained)($at)
    lui $at, %hi(course_step_length)
    sw $s0, %lo(course_step_length)($at)
    lui $at, %hi(pattern_place)
    sb $zero, %lo(pattern_place)($at)
    lui $at, %hi(pattern_place_copy)
    sb $zero, %lo(pattern_place_copy)($at)
    addu $v1, $a2, $a0
    lbu $v0, 0x1($v1)
    nop
    lui $at, %hi(pattern_length)
    sb $v0, %lo(pattern_length)($at)
    lbu $v0, 0x1($v1)
    nop
    lui $at, %hi(pattern_length_copy)
    sb $v0, %lo(pattern_length_copy)($at)
    lbu $v0, 0x0($a2)
    sll $a0, $a0, 1
    addu $v0, $a2, $v0
    addu $a0, $a0, $v0
    lui $v0, %hi(next_course_step)
    lw $v0, %lo(next_course_step)($v0)
    lbu $v1, 0x1($a0)
    addiu $a1, $a1, 0x1
    lui $at, %hi(course_steps_begun)
    sh $a1, %lo(course_steps_begun)($at)
    addiu $v0, $v0, 0xC
    addu $v1, $v1, $a2
    lui $at, %hi(next_course_step)
    sw $v0, %lo(next_course_step)($at)
    lui $at, %hi(step_road_pattern)
    sw $v1, %lo(step_road_pattern)($at)
    lui $at, %hi(step_road_pattern_copy)
    sw $v1, %lo(step_road_pattern_copy)($at)
.L800A601C:
    lui $v0, %hi(pattern_place)
    lbu $v0, %lo(pattern_place)($v0)
    lui $v1, %hi(pattern_length)
    lbu $v1, %lo(pattern_length)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(pattern_place)
    sb $v0, %lo(pattern_place)($at)
    lui $v0, %hi(pattern_place)
    lbu $v0, %lo(pattern_place)($v0)
    nop
    divu $zero, $v0, $v1
    bne $v1, $zero, .L800A6054
     nop
    break 7
.L800A6054:
    mfhi $a1
    lui $v0, %hi(pattern_place_copy)
    lbu $v0, %lo(pattern_place_copy)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(pattern_place_copy)
    sb $v0, %lo(pattern_place_copy)($at)
    lui $v0, %hi(pattern_place_copy)
    lbu $v0, %lo(pattern_place_copy)($v0)
    nop
    divu $zero, $v0, $v1
    bne $v1, $zero, .L800A608C
     nop
    break 7
.L800A608C:
    mfhi $v1
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    nop
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lui $at, %hi(pattern_place)
    sb $a1, %lo(pattern_place)($at)
    lui $a1, %hi(pattern_place)
    lbu $a1, %lo(pattern_place)($a1)
    sll $a0, $v0, 2
    lui $at, %hi(pattern_place_copy)
    sb $v1, %lo(pattern_place_copy)($at)
    lui $v1, %hi(step_road_pattern)
    lw $v1, %lo(step_road_pattern)($v1)
    lui $v0, %hi(tunnel_laid)
    lbu $v0, %lo(tunnel_laid)($v0)
    addu $v1, $v1, $a1
    lbu $v1, 0x0($v1)
    ori $a2, $zero, 0x1
    lui $at, %hi(D_800BE59E)
    addiu $at, $at, %lo(D_800BE59E)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    bne $v0, $a2, .L800A610C
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800BE5B0)
    addiu $at, $at, %lo(D_800BE5B0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800A610C:
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE59E)
    addiu $at, $at, %lo(D_800BE59E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800A6150
     ori $v0, $zero, 0x1
    lui $at, %hi(tunnel_laid)
    sb $v0, %lo(tunnel_laid)($at)
.L800A6150:
    lui $a1, %hi(step_bend)
    lbu $a1, %lo(step_bend)($a1)
    nop
    bne $a1, $a2, .L800A6198
     ori $v0, $zero, 0x2
    lui $v0, %hi(road_heading)
    lw $v0, %lo(road_heading)($v0)
    lui $a0, %hi(turn_per_piece)
    lw $a0, %lo(turn_per_piece)($a0)
    lui $v1, %hi(step_turn_gained)
    lw $v1, %lo(step_turn_gained)($v1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a0
    lui $at, %hi(road_heading)
    sw $v0, %lo(road_heading)($at)
    lui $at, %hi(step_turn_gained)
    sw $v1, %lo(step_turn_gained)($at)
    ori $v0, $zero, 0x2
.L800A6198:
    bne $a1, $v0, .L800A61D0
     nop
    lui $v0, %hi(road_heading)
    lw $v0, %lo(road_heading)($v0)
    lui $a0, %hi(turn_per_piece)
    lw $a0, %lo(turn_per_piece)($a0)
    lui $v1, %hi(step_turn_gained)
    lw $v1, %lo(step_turn_gained)($v1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $a0
    lui $at, %hi(road_heading)
    sw $v0, %lo(road_heading)($at)
    lui $at, %hi(step_turn_gained)
    sw $v1, %lo(step_turn_gained)($at)
.L800A61D0:
    lui $v0, %hi(step_pieces_left)
    lhu $v0, %lo(step_pieces_left)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(step_pieces_left)
    sh $v0, %lo(step_pieces_left)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A61FC
     ori $v0, $zero, 0x1
    lui $at, %hi(new_step_due)
    sb $v0, %lo(new_step_due)($at)
.L800A61FC:
    lui $v0, %hi(road_heading)
    lw $v0, %lo(road_heading)($v0)
    nop
    bgez $v0, .L800A621C
     nop
    addiu $v0, $v0, 0x1000
    lui $at, %hi(road_heading)
    sw $v0, %lo(road_heading)($at)
.L800A621C:
    lui $v1, %hi(road_heading)
    lw $v1, %lo(road_heading)($v1)
    nop
    bgez $v1, .L800A6234
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0xFFF
.L800A6234:
    addu $a0, $s1, $zero
    addiu $s2, $sp, 0x28
    addu $a1, $s2, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    lui $s0, %hi(step_roll_gained)
    lw $s0, %lo(step_roll_gained)($s0)
    subu $v0, $v1, $v0
    lui $at, %hi(road_heading)
    sw $v0, %lo(road_heading)($at)
    lui $v0, %hi(roll_per_piece)
    lw $v0, %lo(roll_per_piece)($v0)
    lui $s1, %hi(step_pitch_gained)
    lw $s1, %lo(step_pitch_gained)($s1)
    lui $v1, %hi(pitch_per_piece)
    lw $v1, %lo(pitch_per_piece)($v1)
    lui $s3, %hi(road_heading)
    addiu $s3, $s3, %lo(road_heading)
    sh $zero, 0x24($sp)
    addu $s0, $s0, $v0
    lui $v0, %hi(step_start_pitch)
    lw $v0, %lo(step_start_pitch)($v0)
    addu $s1, $s1, $v1
    lui $at, %hi(step_pitch_gained)
    sw $s1, %lo(step_pitch_gained)($at)
    sra $s1, $s1, 16
    lui $at, %hi(step_roll_gained)
    sw $s0, %lo(step_roll_gained)($at)
    lhu $v1, 0x0($s3)
    addu $s1, $s1, $v0
    lui $v0, %hi(step_start_roll)
    lw $v0, %lo(step_start_roll)($v0)
    sra $s0, $s0, 16
    sh $s1, 0x20($sp)
    sh $v1, 0x22($sp)
    jal RotMatrixYXZ
     addu $s0, $s0, $v0
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    jal ApplyMatrixSV
     addu $a2, $s5, $zero
    lui $a2, %hi(road_end_pos)
    addiu $a2, $a2, %lo(road_end_pos)
    lh $a1, 0x18($sp)
    lw $v1, 0x0($a2)
    lh $v0, 0x1A($sp)
    lui $a0, %hi(D_8010FDAC)
    lw $a0, %lo(D_8010FDAC)($a0)
    lui $a3, %hi(step_width)
    lhu $a3, %lo(step_width)($a3)
    addu $a1, $a1, $v1
    addu $v0, $v0, $a0
    sw $a1, 0x0($a2)
    lui $at, %hi(D_8010FDAC)
    sw $v0, %lo(D_8010FDAC)($at)
    lh $v0, 0x1C($sp)
    lui $a0, %hi(D_8010FDB0)
    lw $a0, %lo(D_8010FDB0)($a0)
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    lui $a2, %hi(step_bend)
    lbu $a2, %lo(step_bend)($a2)
    addu $v0, $v0, $a0
    lui $at, %hi(D_8010FDB0)
    sw $v0, %lo(D_8010FDB0)($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(road_pieces)
    addiu $at, $at, %lo(road_pieces)
    addu $at, $at, $v0
    sw $a1, 0x0($at)
    lui $a1, %hi(D_800BE568)
    addiu $a1, $a1, %lo(D_800BE568)
    lui $v1, %hi(D_8010FDAC)
    lw $v1, %lo(D_8010FDAC)($v1)
    addu $a0, $v0, $a1
    lui $at, %hi(D_800BE55C)
    addiu $at, $at, %lo(D_800BE55C)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $t0, %hi(D_8010FDB0)
    lw $t0, %lo(D_8010FDB0)($t0)
    lui $v1, %hi(course_step_length)
    lw $v1, %lo(course_step_length)($v1)
    addiu $a1, $a1, 0x8
    lui $at, %hi(D_800BE598)
    addiu $at, $at, %lo(D_800BE598)
    addu $at, $at, $v0
    sw $a2, 0x0($at)
    lui $at, %hi(D_800BE59C)
    addiu $at, $at, %lo(D_800BE59C)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    lui $at, %hi(D_800BE568)
    addiu $at, $at, %lo(D_800BE568)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800BE594)
    addiu $at, $at, %lo(D_800BE594)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $at, %hi(D_800BE560)
    addiu $at, $at, %lo(D_800BE560)
    addu $at, $at, $v0
    sw $t0, 0x0($at)
    lhu $v1, 0x0($s3)
    lui $at, %hi(D_800BE56C)
    addiu $at, $at, %lo(D_800BE56C)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lui $at, %hi(D_800BE56A)
    addiu $at, $at, %lo(D_800BE56A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal RotMatrix
     addu $a1, $v0, $a1
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE568)
    addiu $at, $at, %lo(D_800BE568)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    jal MakeRoadThings
     nop
    lui $v0, 0x6666
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    ori $v0, $v0, 0x6667
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    lui $at, %hi(next_road_piece)
    sw $a0, %lo(next_road_piece)($at)
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine highway 800A64B0 RemoveRoadThings
# WHAT IT DOES: takes away the things beside the piece of road that is laid anew next.
# HOW: gives each object back.
# Entry: next_road_piece = the piece. Exit: it has no things.
.section .text.RemoveRoadThings, "ax", @progbits
.globl RemoveRoadThings
RemoveRoadThings:
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE698)
    addiu $at, $at, %lo(D_800BE698)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    blez $v0, .L800A656C
     addu $s0, $zero, $zero
    lui $s1, %hi(D_800BE648)
    addiu $s1, $s1, %lo(D_800BE648)
    sll $v0, $v1, 2
.L800A6504:
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sll $v1, $s0, 2
    addu $v0, $v0, $s1
    addu $v1, $v1, $v0
    lw $a0, 0x0($v1)
    jal RemoveChaseObject
     addiu $s0, $s0, 0x1
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE698)
    addiu $at, $at, %lo(D_800BE698)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A6504
     sll $v0, $v1, 2
.L800A656C:
    lui $v1, %hi(next_road_piece)
    lw $v1, %lo(next_road_piece)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE698)
    addiu $at, $at, %lo(D_800BE698)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A65B4 FindRoadPlace
# WHAT IT DOES: finds the place in the world of a place on the road.
# HOW: turns the way to the side with the piece and with the next one and goes between the two as far as the place
#      says. The side is multiplied by 0x40000 for the turn, to lose less.
# Entry: place = the place along the road, 0x100 for a piece, side = the way from its middle, pos = room for the
#        result. Exit: pos.
.section .text.FindRoadPlace, "ax", @progbits
.globl FindRoadPlace
FindRoadPlace:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $t0, 0x6666
    ori $t0, $t0, 0x6667
    sra $a0, $s2, 8
    sll $v1, $a1, 18
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    mult $a0, $t0
    lui $v0, %hi(chase_work_ram)
    lw $v0, %lo(chase_work_ram)($v0)
    addiu $a3, $a0, 0x1
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $a1, $v0, 0x30
    addiu $a2, $v0, 0x40
    sw $v1, 0x30($v0)
    sw $zero, 0x34($v0)
    sw $zero, 0x38($v0)
    sra $v0, $s2, 31
    andi $s2, $s2, 0xFF
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    mult $a3, $t0
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    sll $s0, $a0, 2
    addu $s0, $s0, $a0
    sll $s0, $s0, 4
    addu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $t0, %hi(road_pieces)
    addiu $t0, $t0, %lo(road_pieces)
    addu $s0, $s0, $t0
    addiu $a0, $s0, 0x18
    sra $v0, $a3, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $a3, $a3, $v0
    sll $s1, $a3, 2
    addu $s1, $s1, $a3
    sll $s1, $s1, 4
    addu $s1, $s1, $a3
    sll $s1, $s1, 2
    jal ApplyMatrixLV
     addu $s1, $s1, $t0
    lui $a2, %hi(chase_work_ram)
    lw $a2, %lo(chase_work_ram)($a2)
    addiu $a0, $s1, 0x18
    addiu $a1, $a2, 0x30
    jal ApplyMatrixLV
     addiu $a2, $a2, 0x50
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x40($v1)
    lw $a0, 0x0($s0)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x60($v1)
    lw $v0, 0x44($v1)
    lw $a0, 0x4($s0)
    lw $a1, 0x60($v1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x64($v1)
    lw $v0, 0x48($v1)
    lw $a0, 0x8($s0)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x68($v1)
    lw $v0, 0x50($v1)
    lw $a0, 0x0($s1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x70($v1)
    lw $v0, 0x70($v1)
    nop
    subu $v0, $v0, $a1
    mult $v0, $s2
    lw $v0, 0x54($v1)
    lw $a0, 0x4($s1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x74($v1)
    lw $v0, 0x58($v1)
    lw $a0, 0x8($s1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x78($v1)
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $a1
    sw $v0, 0x0($s3)
    lw $v0, 0x74($v1)
    lw $a0, 0x64($v1)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $a0
    sw $v0, 0x4($s3)
    lw $v0, 0x78($v1)
    lw $v1, 0x68($v1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x8($s3)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A67B8 FindRoadPlaceAndTurn
# WHAT IT DOES: finds the place in the world and the three angles of a place on the road.
# HOW: as FindRoadPlace; each angle goes the short way from the piece's to the next one's.
# Entry: place, side, pos as there, turn = room for the angles. Exit: pos, turn.
.section .text.FindRoadPlaceAndTurn, "ax", @progbits
.globl FindRoadPlaceAndTurn
FindRoadPlaceAndTurn:
    addiu $sp, $sp, -0x58
    addu $t1, $a0, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
    sra $a0, $t1, 8
    sll $v1, $a1, 18
    sw $s0, 0x40($sp)
    addu $s0, $a2, $zero
    addiu $t0, $a0, 0x1
    sw $s3, 0x4C($sp)
    addu $s3, $a3, $zero
    lui $v0, %hi(chase_work_ram)
    lw $v0, %lo(chase_work_ram)($v0)
    mult $a0, $t2
    sw $s4, 0x50($sp)
    andi $s4, $t1, 0xFF
    sw $ra, 0x54($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    addiu $a1, $v0, 0x30
    addiu $a2, $v0, 0x40
    sw $v1, 0x30($v0)
    sw $zero, 0x34($v0)
    sw $zero, 0x38($v0)
    sra $v0, $t1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    mult $t0, $t2
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $t2, %hi(road_pieces)
    addiu $t2, $t2, %lo(road_pieces)
    addu $s1, $v0, $t2
    addiu $a0, $s1, 0x18
    sra $v0, $t0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $t0, $t0, $v0
    sll $v0, $t0, 2
    addu $v0, $v0, $t0
    sll $v0, $v0, 4
    addu $v0, $v0, $t0
    sll $v0, $v0, 2
    jal ApplyMatrixLV
     addu $s2, $v0, $t2
    lui $a2, %hi(chase_work_ram)
    lw $a2, %lo(chase_work_ram)($a2)
    addiu $a0, $s2, 0x18
    addiu $a1, $a2, 0x30
    jal ApplyMatrixLV
     addiu $a2, $a2, 0x50
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x40($v1)
    lw $a0, 0x0($s1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x60($v1)
    lw $v0, 0x44($v1)
    lw $a0, 0x4($s1)
    lw $a1, 0x60($v1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x64($v1)
    lw $v0, 0x48($v1)
    lw $a0, 0x8($s1)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x68($v1)
    lw $v0, 0x50($v1)
    lw $a0, 0x0($s2)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x70($v1)
    lw $v0, 0x70($v1)
    nop
    subu $v0, $v0, $a1
    mult $v0, $s4
    lw $v0, 0x54($v1)
    lw $a0, 0x4($s2)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x74($v1)
    lw $v0, 0x58($v1)
    lw $a0, 0x8($s2)
    sra $v0, $v0, 18
    addu $v0, $v0, $a0
    sw $v0, 0x78($v1)
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $a1
    sw $v0, 0x0($s0)
    lw $v0, 0x74($v1)
    lw $a0, 0x64($v1)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $a0
    sw $v0, 0x4($s0)
    lw $v0, 0x78($v1)
    lw $v1, 0x68($v1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x8($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x0($s3)
    lhu $v0, 0x12($s1)
    nop
    sh $v0, 0x2($s3)
    lhu $v0, 0x14($s1)
    nop
    sh $v0, 0x4($s3)
    lhu $v1, 0x10($s1)
    lh $a0, 0x10($s2)
    lh $v0, 0x10($s1)
    nop
    subu $v0, $a0, $v0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A69EC
     addu $a1, $a0, $zero
    addiu $v1, $v1, 0x1000
.L800A69EC:
    sll $v0, $v1, 16
    sra $v1, $v0, 16
    subu $v0, $v1, $a0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6A0C
     sll $v0, $a1, 16
    addiu $a1, $a1, 0x1000
    sll $v0, $a1, 16
.L800A6A0C:
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    mult $v0, $s4
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x0($s3)
    lhu $v1, 0x12($s1)
    lh $a0, 0x12($s2)
    lh $v0, 0x12($s1)
    nop
    subu $v0, $a0, $v0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6A50
     addu $a1, $a0, $zero
    addiu $v1, $v1, 0x1000
.L800A6A50:
    sll $v0, $v1, 16
    sra $v1, $v0, 16
    subu $v0, $v1, $a0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6A70
     sll $v0, $a1, 16
    addiu $a1, $a1, 0x1000
    sll $v0, $a1, 16
.L800A6A70:
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    mult $v0, $s4
    lhu $v1, 0x2($s3)
    mflo $v0
    sra $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x2($s3)
    lhu $v1, 0x14($s1)
    lh $a0, 0x14($s2)
    lh $v0, 0x14($s1)
    nop
    subu $v0, $a0, $v0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6AB4
     addu $a1, $a0, $zero
    addiu $v1, $v1, 0x1000
.L800A6AB4:
    sll $v0, $v1, 16
    sra $v1, $v0, 16
    subu $v0, $v1, $a0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6AD4
     sll $v0, $a1, 16
    addiu $a1, $a1, 0x1000
    sll $v0, $a1, 16
.L800A6AD4:
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    mult $v0, $s4
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x4($s3)
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine highway 800A6B18 FindRoadPlaceAndHeading
# WHAT IT DOES: finds the place in the world of a place on the road, its pitch and its direction, without the roll.
# HOW: as FindRoadPlaceAndTurn, with the side multiplied by 0x10000 for the turn, so that it may lie further out.
# Entry: as there. Exit: pos, turn with vz 0.
.section .text.FindRoadPlaceAndHeading, "ax", @progbits
.globl FindRoadPlaceAndHeading
FindRoadPlaceAndHeading:
    addiu $sp, $sp, -0x48
    addu $t1, $a0, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
    sra $a0, $t1, 8
    sll $v1, $a1, 16
    sw $s0, 0x30($sp)
    addu $s0, $a2, $zero
    addiu $t0, $a0, 0x1
    sw $s2, 0x38($sp)
    addu $s2, $a3, $zero
    lui $v0, %hi(chase_work_ram)
    lw $v0, %lo(chase_work_ram)($v0)
    mult $a0, $t2
    sw $s4, 0x40($sp)
    andi $s4, $t1, 0xFF
    sw $ra, 0x44($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    addiu $a1, $v0, 0x30
    addiu $a2, $v0, 0x40
    sw $v1, 0x30($v0)
    sw $zero, 0x34($v0)
    sw $zero, 0x38($v0)
    sra $v0, $t1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    mult $t0, $t2
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $t2, %hi(road_pieces)
    addiu $t2, $t2, %lo(road_pieces)
    addu $s1, $v0, $t2
    addiu $a0, $s1, 0x18
    sra $v0, $t0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $t0, $t0, $v0
    sll $v0, $t0, 2
    addu $v0, $v0, $t0
    sll $v0, $v0, 4
    addu $v0, $v0, $t0
    sll $v0, $v0, 2
    jal ApplyMatrixLV
     addu $s3, $v0, $t2
    lui $a2, %hi(chase_work_ram)
    lw $a2, %lo(chase_work_ram)($a2)
    addiu $a0, $s3, 0x18
    addiu $a1, $a2, 0x30
    jal ApplyMatrixLV
     addiu $a2, $a2, 0x50
    lui $a0, %hi(chase_work_ram)
    lw $a0, %lo(chase_work_ram)($a0)
    lw $v1, 0x0($s1)
    lh $v0, 0x42($a0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x60($a0)
    lh $v0, 0x46($a0)
    lw $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x64($a0)
    lh $v0, 0x4A($a0)
    lw $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($a0)
    lh $v0, 0x52($a0)
    lw $v1, 0x0($s3)
    lw $a1, 0x60($a0)
    addu $v0, $v0, $v1
    sw $v0, 0x70($a0)
    lw $v0, 0x70($a0)
    nop
    subu $v0, $v0, $a1
    mult $v0, $s4
    lw $v1, 0x4($s3)
    lh $v0, 0x56($a0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x74($a0)
    lh $v0, 0x5A($a0)
    lw $v1, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x78($a0)
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $a1
    sw $v0, 0x0($s0)
    lw $v0, 0x74($a0)
    lw $v1, 0x64($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x4($s0)
    lw $v0, 0x78($a0)
    lw $v1, 0x68($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x8($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($s1)
    sh $zero, 0x4($s2)
    sh $v0, 0x2($s2)
    lhu $a1, 0x10($s1)
    lh $a0, 0x10($s3)
    lh $v0, 0x10($s1)
    nop
    subu $v0, $a0, $v0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6D38
     addu $a2, $a0, $zero
    addiu $a1, $a1, 0x1000
.L800A6D38:
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    subu $v0, $v1, $a0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6D58
     sll $v0, $a2, 16
    addiu $a2, $a2, 0x1000
    sll $v0, $a2, 16
.L800A6D58:
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    mult $v0, $s4
    lhu $v1, 0x0($s2)
    mflo $v0
    sra $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    lhu $a1, 0x12($s1)
    lh $v1, 0x12($s3)
    lh $v0, 0x12($s1)
    nop
    subu $v0, $v1, $v0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6D9C
     addu $a2, $v1, $zero
    addiu $a1, $a1, 0x1000
.L800A6D9C:
    sll $v0, $a1, 16
    sra $a1, $v0, 16
    subu $v0, $a1, $v1
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A6DBC
     sll $v0, $a2, 16
    addiu $a2, $a2, 0x1000
    sll $v0, $a2, 16
.L800A6DBC:
    sra $v0, $v0, 16
    subu $v0, $v0, $a1
    mult $v0, $s4
    lhu $v1, 0x2($s2)
    mflo $v0
    sra $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x2($s2)
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine highway 800A6E00 MakeRoadThings
# WHAT IT DOES: makes the things that stand beside the piece of road that is being laid.
# HOW: ten rows of things each say what they have for the piece: a model, the way to the side, the way down, an angle
#      and flags. Flag 2 without a model only notes the place; flag 1 takes the height that was noted, so that a row of
#      pillars does not follow the road up and down. Rows 0 to 5 stand upright, the others lean with the road.
# Entry: next_road_piece = the piece. Exit: its things.
.section .text.MakeRoadThings, "ax", @progbits
.globl MakeRoadThings
MakeRoadThings:
    addiu $sp, $sp, -0x68
    sw $s3, 0x54($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lui $a1, %hi(D_800A0008)
    addiu $a1, $a1, %lo(D_800A0008)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x33($sp)
    swr $v0, 0x30($sp)
    swl $v1, 0x37($sp)
    swr $v1, 0x34($sp)
    addu $s0, $zero, $zero
    lui $s4, %hi(D_800BE648)
    addiu $s4, $s4, %lo(D_800BE648)
    addiu $s5, $s4, -0xF0
    lui $s2, %hi(D_800BD59C)
    addiu $s2, $s2, %lo(D_800BD59C)
    addu $s1, $zero, $zero
.L800A6E68:
    andi $a0, $s0, 0xFF
    addiu $a1, $sp, 0x38
    addiu $a2, $sp, 0x3A
    addiu $a3, $sp, 0x3C
    addiu $v0, $sp, 0x3E
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x40
    jal StepThingRow
     sw $v0, 0x14($sp)
    lbu $v0, 0x38($sp)
    nop
    bne $v0, $zero, .L800A6F14
     slti $v0, $s0, 0x6
    lhu $v0, 0x3E($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A6F04
     addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x28
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    lh $a1, 0x3A($sp)
    jal FindRoadPlaceAndHeading
     sll $a0, $a0, 8
    lw $v0, 0x18($sp)
    nop
    lui $at, %hi(row_places)
    addiu $at, $at, %lo(row_places)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    lw $v0, 0x1C($sp)
    nop
    sw $v0, 0x0($s2)
    lw $v0, 0x20($sp)
    nop
    lui $at, %hi(D_800BD5A0)
    addiu $at, $at, %lo(D_800BD5A0)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
.L800A6F04:
    lbu $v0, 0x38($sp)
    nop
    beq $v0, $zero, .L800A7014
     slti $v0, $s0, 0x6
.L800A6F14:
    beq $v0, $zero, .L800A6F48
     addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x28
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    lh $a1, 0x3A($sp)
    jal FindRoadPlaceAndHeading
     sll $a0, $a0, 8
    lhu $v0, 0x2A($sp)
    lhu $v1, 0x40($sp)
    sh $zero, 0x28($sp)
    j .L800A6F68
     sh $zero, 0x2C($sp)
.L800A6F48:
    addiu $a3, $sp, 0x28
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    lh $a1, 0x3A($sp)
    jal FindRoadPlaceAndTurn
     sll $a0, $a0, 8
    lhu $v0, 0x2A($sp)
    lhu $v1, 0x40($sp)
.L800A6F68:
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2A($sp)
    lhu $v0, 0x3E($sp)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A6F98
     nop
    lh $v1, 0x3C($sp)
    lw $v0, 0x0($s2)
    j .L800A6FA8
     subu $v0, $v0, $v1
.L800A6F98:
    lh $v1, 0x3C($sp)
    lw $v0, 0x1C($sp)
    nop
    subu $v0, $v0, $v1
.L800A6FA8:
    sw $v0, 0x1C($sp)
    lui $a1, %hi(chase_root_object)
    addiu $a1, $a1, %lo(chase_root_object)
    addiu $a2, $sp, 0x18
    lbu $a0, 0x38($sp)
    jal MakeChaseObjectFromVectors
     addiu $a3, $sp, 0x28
    lui $a0, %hi(next_road_piece)
    lw $a0, %lo(next_road_piece)($a0)
    nop
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $a0, $s3, 2
    addu $a1, $v1, $s4
    addu $a0, $a0, $a1
    addiu $s3, $s3, 0x1
    sw $v0, 0x0($a0)
    lui $at, %hi(D_800BE698)
    addiu $at, $at, %lo(D_800BE698)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $v1, $s5, $v1
    addiu $v0, $v0, 0x1
    sb $v0, 0x140($v1)
.L800A7014:
    addiu $s2, $s2, 0x10
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A6E68
     addiu $s1, $s1, 0x10
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
