# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A17A4 KeepRiderPlace
# WHAT IT DOES: Keeps the rider's place, so that a step off the slope can be undone.
# HOW: Beside the place it notes three numbers: the piece within the part, the piece within the whole course, and the
#      triangle. The part itself is not noted, nor the movement.
# Entry: nothing. Exit: kept_rider_place.
.section .text.KeepRiderPlace, "ax", @progbits
.globl KeepRiderPlace
KeepRiderPlace:
    lui $v0, %hi(piece_in_part)
    lhu $v0, %lo(piece_in_part)($v0)
    lui $v1, %hi(piece_in_course)
    lhu $v1, %lo(piece_in_course)($v1)
    lui $a0, %hi(face_number)
    lhu $a0, %lo(face_number)($a0)
    lui $t0, %hi(D_800DB1F8)
    addiu $t0, $t0, %lo(D_800DB1F8)
    lui $a3, %hi(kept_rider_place)
    addiu $a3, $a3, %lo(kept_rider_place)
    lw $a1, 0x0($t0)
    lw $a2, 0x4($t0)
    sw $a1, 0x0($a3)
    sw $a2, 0x4($a3)
    lw $a1, 0x8($t0)
    lw $a2, 0xC($t0)
    sw $a1, 0x8($a3)
    sw $a2, 0xC($a3)
    lui $at, %hi(D_80102908)
    sh $v0, %lo(D_80102908)($at)
    lui $at, %hi(D_8010290A)
    sh $v1, %lo(D_8010290A)($at)
    lui $at, %hi(D_8010290C)
    sh $a0, %lo(D_8010290C)($at)
    jr $ra
     nop

# @routine snobo 800A180C RestoreRiderPlace
# WHAT IT DOES: Puts the rider back to the place he was kept at.
# HOW: Copies the place, the two numbers of the piece and the triangle back. His movement and the part of the course
#      stay as they are.
# Entry: kept_rider_place. Exit: nothing.
.section .text.RestoreRiderPlace, "ax", @progbits
.globl RestoreRiderPlace
RestoreRiderPlace:
    lui $v0, %hi(D_80102908)
    lhu $v0, %lo(D_80102908)($v0)
    lui $v1, %hi(D_8010290A)
    lhu $v1, %lo(D_8010290A)($v1)
    lui $a0, %hi(D_8010290C)
    lhu $a0, %lo(D_8010290C)($a0)
    lui $t0, %hi(kept_rider_place)
    addiu $t0, $t0, %lo(kept_rider_place)
    lui $a3, %hi(D_800DB1F8)
    addiu $a3, $a3, %lo(D_800DB1F8)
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

# @routine snobo 800A1874 SetPieceOrigin
# WHAT IT DOES: Takes over the place at which the rider's piece of the course begins.
# HOW: The present part has a table with the place of each of its pieces, in whole pixels. The three values are
#      copied from there.
# Entry: the piece in piece_in_part. Exit: piece_origin.
.section .text.SetPieceOrigin, "ax", @progbits
.globl SetPieceOrigin
SetPieceOrigin:
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lui $a0, %hi(course_part)
    lw $a0, %lo(course_part)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x1C($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($v0)
    lui $at, %hi(piece_origin)
    sw $v1, %lo(piece_origin)($at)
    lw $v1, 0x4($v0)
    lui $at, %hi(D_80102850)
    sw $v1, %lo(D_80102850)($at)
    lw $v0, 0x8($v0)
    lui $at, %hi(D_80102854)
    sw $v0, %lo(D_80102854)($at)
    jr $ra
     nop

# @routine snobo 800A18C4 FollowSlopeTilt
# WHAT IT DOES: Lets the rider's shown tilt follow the slope slowly.
# HOW: Sideways it takes an eighth of what is missing, forwards a quarter, and at least 1.
# Entry: nothing. Exit: the rider's tilt.
.section .text.FollowSlopeTilt, "ax", @progbits
.globl FollowSlopeTilt
FollowSlopeTilt:
    lui $v0, %hi(D_800DB234)
    lh $v0, %lo(D_800DB234)($v0)
    lui $v1, %hi(D_800DB23C)
    lh $v1, %lo(D_800DB23C)($v1)
    nop
    subu $a0, $v0, $v1
    beq $a0, $zero, .L800A1918
     addiu $sp, $sp, -0x10
    bgez $a0, .L800A18F0
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A18F0:
    sra $v0, $v0, 3
    bne $v0, $zero, .L800A1900
     nop
    ori $v0, $zero, 0x1
.L800A1900:
    bgez $a0, .L800A190C
     nop
    subu $v0, $zero, $v0
.L800A190C:
    addu $v0, $v1, $v0
    lui $at, %hi(D_800DB23C)
    sh $v0, %lo(D_800DB23C)($at)
.L800A1918:
    lui $v0, %hi(D_800DB230)
    lh $v0, %lo(D_800DB230)($v0)
    lui $v1, %hi(D_800DB238)
    lh $v1, %lo(D_800DB238)($v1)
    nop
    subu $a0, $v0, $v1
    beq $a0, $zero, .L800A196C
     nop
    bgez $a0, .L800A1944
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
.L800A1944:
    sra $v0, $v0, 2
    bne $v0, $zero, .L800A1954
     nop
    ori $v0, $zero, 0x1
.L800A1954:
    bgez $a0, .L800A1960
     nop
    subu $v0, $zero, $v0
.L800A1960:
    addu $v0, $v1, $v0
    lui $at, %hi(D_800DB238)
    sh $v0, %lo(D_800DB238)($at)
.L800A196C:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo 800A1978 DrawRaceClock
# WHAT IT DOES: Counts the race's time on and draws the clock and the speed.
# HOW: The clock runs only in the race and not in the pause. The speed shown is renewed in every other frame. In the
#      pause its own sign is drawn too.
# Entry: nothing. Exit: race_time and shown_speed.
.section .text.DrawRaceClock, "ax", @progbits
.globl DrawRaceClock
DrawRaceClock:
    lui $v0, %hi(is_race_moving)
    lh $v0, %lo(is_race_moving)($v0)
    addiu $sp, $sp, -0x20
    beq $v0, $zero, .L800A1A14
     sw $ra, 0x18($sp)
    lui $v0, %hi(is_race_timed)
    lbu $v0, %lo(is_race_timed)($v0)
    nop
    beq $v0, $zero, .L800A19BC
     nop
    lui $a1, %hi(race_time)
    lw $a1, %lo(race_time)($a1)
    jal AdvanceRaceTime
     addiu $a0, $sp, 0x10
    lw $v0, 0x10($sp)
    lui $at, %hi(race_time)
    sw $v0, %lo(race_time)($at)
.L800A19BC:
    lui $v0, %hi(snowboard_frame)
    lhu $v0, %lo(snowboard_frame)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A1A18
     addiu $a1, $zero, -0x98
    lui $v0, %hi(D_800DB1E8)
    lh $v0, %lo(D_800DB1E8)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    bgez $v0, .L800A1A00
     nop
    addiu $v0, $v0, 0x7FF
.L800A1A00:
    srl $a0, $v0, 11
    jal ConvertToDecimal
     andi $a0, $a0, 0xFFFF
    lui $at, %hi(shown_speed)
    sh $v0, %lo(shown_speed)($at)
.L800A1A14:
    addiu $a1, $zero, -0x98
.L800A1A18:
    lui $a0, %hi(race_time)
    lw $a0, %lo(race_time)($a0)
    jal DrawClockFigures
     addiu $a2, $zero, -0x60
    ori $a1, $zero, 0x5C
    lui $a0, %hi(shown_speed)
    lhu $a0, %lo(shown_speed)($a0)
    jal DrawRaceSpeed
     addiu $a2, $zero, -0x60
    lui $v0, %hi(is_race_paused)
    lh $v0, %lo(is_race_paused)($v0)
    nop
    beq $v0, $zero, .L800A1A58
     nop
    jal DrawRacePause
     nop
.L800A1A58:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A1A68 MuffleSlopeMusic
# WHAT IT DOES: Sends the sound driver command 193 when the rider comes to pieces of another kind, or leaves them.
# HOW: Bit 4 of the piece's flags tells the kinds apart. The command's values are 30 and 1, or 8 and 127.
# Entry: nothing. Exit: is_other_piece_sound holds the present state.
.section .text.MuffleSlopeMusic, "ax", @progbits
.globl MuffleSlopeMusic
MuffleSlopeMusic:
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $a0, $v0, 0x4
    lui $v0, %hi(is_other_piece_sound)
    lbu $v0, %lo(is_other_piece_sound)($v0)
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800A1AF8
     nop
    lui $at, %hi(is_other_piece_sound)
    sb $a0, %lo(is_other_piece_sound)($at)
    beq $v1, $zero, .L800A1ACC
     ori $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L800A1ADC
     ori $v0, $zero, 0x1
.L800A1ACC:
    ori $v0, $zero, 0x8
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7F
.L800A1ADC:
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0xC1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800A1AF8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A1B08 FollowSlopePath
# WHAT IT DOES: Works out the course's direction at the rider and sets the camera.
# HOW: Makes the turns of the way and of the piece, then the camera's own height and angle, and then the view: from
#      behind for mode 0, else one of the others.
# Entry: the camera's mode. Exit: path_angle, piece_angle and their matrices, and the view.
.section .text.FollowSlopePath, "ax", @progbits
.globl FollowSlopePath
FollowSlopePath:
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x8($v0)
    lui $s1, %hi(rider_in_piece)
    addiu $s1, $s1, %lo(rider_in_piece)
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
    lui $v0, %hi(course_pieces)
    addiu $v0, $v0, %lo(course_pieces)
    addu $s0, $s0, $v0
    jal GetPathAngle
     addu $a1, $s0, $zero
    andi $v0, $v0, 0xFFF
    lui $at, %hi(path_angle)
    sh $v0, %lo(path_angle)($at)
    sll $v0, $v0, 2
    lui $a2, %hi(sin_cos_rows)
    addiu $a2, $a2, %lo(sin_cos_rows)
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    lui $v0, %hi(piece_in_part)
    lh $v0, %lo(piece_in_part)($v0)
    ori $a3, $zero, 0x1000
    lui $at, %hi(D_801027D4)
    sh $v1, %lo(D_801027D4)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(D_801027DC)
    sh $v1, %lo(D_801027DC)($at)
    lui $v1, %hi(course_part)
    lw $v1, %lo(course_part)($v1)
    addu $a0, $s1, $zero
    lui $at, %hi(D_801027D2)
    sh $zero, %lo(D_801027D2)($at)
    lui $at, %hi(D_801027D6)
    sh $zero, %lo(D_801027D6)($at)
    lui $at, %hi(D_801027D8)
    sh $a3, %lo(D_801027D8)($at)
    lui $at, %hi(D_801027DA)
    sh $zero, %lo(D_801027DA)($at)
    lui $at, %hi(D_801027DE)
    sh $zero, %lo(D_801027DE)($at)
    lui $at, %hi(D_801027E0)
    sh $a1, %lo(D_801027E0)($at)
    lw $v1, 0x18($v1)
    sll $v0, $v0, 1
    lui $at, %hi(path_matrix)
    sh $a1, %lo(path_matrix)($at)
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    addu $a1, $s0, $zero
    lui $at, %hi(piece_angle)
    sh $v0, %lo(piece_angle)($at)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    lui $at, %hi(D_80102822)
    sh $zero, %lo(D_80102822)($at)
    lui $at, %hi(D_80102826)
    sh $zero, %lo(D_80102826)($at)
    lui $at, %hi(D_80102828)
    sh $a3, %lo(D_80102828)($at)
    lui $at, %hi(D_8010282A)
    sh $zero, %lo(D_8010282A)($at)
    lui $at, %hi(D_8010282E)
    sh $zero, %lo(D_8010282E)($at)
    lui $at, %hi(D_80102824)
    sh $v1, %lo(D_80102824)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(piece_matrix)
    sh $v0, %lo(piece_matrix)($at)
    lui $at, %hi(D_8010282C)
    sh $v1, %lo(D_8010282C)($at)
    lui $at, %hi(D_80102830)
    sh $v0, %lo(D_80102830)($at)
    jal FindCameraTarget
     lui $a2, 0x1F80
    beq $s2, $zero, .L800A1C9C
     lui $a0, 0x1F80
    jal MoveCameraFromPlace
     addu $a1, $s2, $zero
    j .L800A1CA4
     nop
.L800A1C9C:
    jal MoveRaceCamera
     lui $a0, 0x1F80
.L800A1CA4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A1CC0 StartRace
# WHAT IT DOES: Starts a race: clears its counters and puts the rider on a piece of the course.
# HOW: He stands in the middle of the piece's first row, whose ends lie in the spare values of the corners, and looks
#      along the piece. His face of the piece is looked up. Then the effects are set up and the music starts.
# Entry: the part of the course, the piece in it, the rider's first step. Exit: all of the race's state.
.section .text.StartRace, "ax", @progbits
.globl StartRace
StartRace:
    addiu $sp, $sp, -0x50
    sw $s1, 0x3C($sp)
    addu $s1, $a1, $zero
    sw $s4, 0x48($sp)
    addu $s4, $a2, $zero
    sll $v1, $a0, 5
    lui $v0, %hi(course_parts)
    addiu $v0, $v0, %lo(course_parts)
    addu $v1, $v1, $v0
    sw $ra, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    lui $at, %hi(race_time)
    sw $zero, %lo(race_time)($at)
    lw $v0, 0x8($v1)
    sll $s2, $s1, 1
    lui $at, %hi(is_race_timed)
    sb $zero, %lo(is_race_timed)($at)
    lui $at, %hi(shown_speed)
    sh $zero, %lo(shown_speed)($at)
    lui $at, %hi(is_race_paused)
    sh $zero, %lo(is_race_paused)($at)
    lui $at, %hi(spray_wait)
    sh $zero, %lo(spray_wait)($at)
    lui $at, %hi(mistake_count)
    sh $zero, %lo(mistake_count)($at)
    lui $at, %hi(balloon_count)
    sh $zero, %lo(balloon_count)($at)
    lui $at, %hi(are_points_counted)
    sh $zero, %lo(are_points_counted)($at)
    lui $at, %hi(are_points_counted_copy)
    sh $zero, %lo(are_points_counted_copy)($at)
    lui $at, %hi(is_other_piece_sound)
    sb $zero, %lo(is_other_piece_sound)($at)
    lui $at, %hi(is_past_course)
    sb $zero, %lo(is_past_course)($at)
    lui $at, %hi(course_part_number)
    sh $a0, %lo(course_part_number)($at)
    lui $at, %hi(course_part)
    sw $v1, %lo(course_part)($at)
    lui $at, %hi(piece_in_part)
    sh $s1, %lo(piece_in_part)($at)
    addu $v0, $v0, $s1
    lbu $a0, 0x0($v0)
    lui $a2, %hi(camera_start_place)
    addiu $a2, $a2, %lo(camera_start_place)
    lui $a1, %hi(camera_place)
    addiu $a1, $a1, %lo(camera_place)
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
    lui $v1, %hi(course_part)
    lw $v1, %lo(course_part)($v1)
    ori $v0, $zero, 0x800
    lui $at, %hi(rider_camera)
    sh $zero, %lo(rider_camera)($at)
    lui $at, %hi(D_800FFAF6)
    sh $v0, %lo(D_800FFAF6)($at)
    lui $at, %hi(D_800FFAF8)
    sh $zero, %lo(D_800FFAF8)($at)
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
    lui $v0, %hi(course_pieces)
    addiu $v0, $v0, %lo(course_pieces)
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
    sll $s1, $s1, 2
    lui $s3, 0x801F
    lui $a0, %hi(course_part)
    lw $a0, %lo(course_part)($a0)
    ori $s3, $s3, 0xC000
    lw $v0, 0x1C($a0)
    lh $a3, 0x10($sp)
    addu $v0, $s1, $v0
    lw $v1, 0x0($v0)
    lh $a2, 0x12($sp)
    addu $a3, $a3, $v1
    lui $at, %hi(piece_origin)
    sw $v1, %lo(piece_origin)($at)
    lw $v0, 0x1C($a0)
    sll $a3, $a3, 12
    addu $v0, $s1, $v0
    lw $a1, 0x4($v0)
    lh $v1, 0x14($sp)
    addu $a2, $a2, $a1
    lui $at, %hi(D_80102850)
    sw $a1, %lo(D_80102850)($at)
    lw $v0, 0x1C($a0)
    sll $a2, $a2, 12
    addu $s1, $s1, $v0
    lw $v0, 0x8($s1)
    addu $a1, $s0, $zero
    lui $at, %hi(D_800DB1F8)
    sw $a3, %lo(D_800DB1F8)($at)
    sra $a3, $a3, 12
    lui $at, %hi(D_800DB1FC)
    sw $a2, %lo(D_800DB1FC)($at)
    sra $a2, $a2, 12
    lui $at, %hi(D_800DB208)
    sw $zero, %lo(D_800DB208)($at)
    lui $at, %hi(D_800DB20C)
    sw $zero, %lo(D_800DB20C)($at)
    lui $at, %hi(D_800DB210)
    sw $zero, %lo(D_800DB210)($at)
    lui $at, %hi(D_800DB248)
    sh $zero, %lo(D_800DB248)($at)
    addu $v1, $v1, $v0
    sll $v1, $v1, 12
    lui $at, %hi(D_80102854)
    sw $v0, %lo(D_80102854)($at)
    lui $at, %hi(D_800DB200)
    sw $v1, %lo(D_800DB200)($at)
    lw $v0, 0x18($a0)
    addiu $a0, $sp, 0x10
    addu $s2, $s2, $v0
    lhu $v0, 0x0($s2)
    sra $v1, $v1, 12
    lui $at, %hi(D_800DB24C)
    sh $zero, %lo(D_800DB24C)($at)
    lui $at, %hi(D_800DB238)
    sh $zero, %lo(D_800DB238)($at)
    lui $at, %hi(D_800DB230)
    sh $zero, %lo(D_800DB230)($at)
    lui $at, %hi(D_800DB23A)
    sh $zero, %lo(D_800DB23A)($at)
    lui $at, %hi(D_800DB232)
    sh $zero, %lo(D_800DB232)($at)
    lui $at, %hi(D_800DB23C)
    sh $zero, %lo(D_800DB23C)($at)
    lui $at, %hi(D_800DB234)
    sh $zero, %lo(D_800DB234)($at)
    lui $at, %hi(D_800DB1E0)
    sh $s4, %lo(D_800DB1E0)($at)
    sh $a3, 0x10($sp)
    sh $a2, 0x12($sp)
    lui $at, %hi(D_800DB24A)
    sh $v0, %lo(D_800DB24A)($at)
    jal FindSlopeFace
     sh $v1, 0x14($sp)
    lui $at, %hi(face_number)
    sh $v0, %lo(face_number)($at)
    jal ClearSnowPuffs
     ori $s2, $zero, 0x10
    jal ClearStoryPieces
     ori $s1, $zero, 0x7F
    jal ClearStoryActors
     nop
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $v0, %hi(first_sound_offset)
    lw $v0, %lo(first_sound_offset)($v0)
    sh $s2, 0x0($s0)
    addu $v0, $v0, $s3
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC0
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xD8
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x23
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    lui $at, %hi(sound_third_value)
    sw $zero, %lo(sound_third_value)($at)
    lui $at, %hi(sound_fourth_value)
    sw $zero, %lo(sound_fourth_value)($at)
    lui $at, %hi(sound_fifth_value)
    sw $zero, %lo(sound_fifth_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB8
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xBC
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(second_sound_offset)
    lw $v0, %lo(second_sound_offset)($v0)
    sh $s2, 0x0($s0)
    addu $v0, $v0, $s3
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC2
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x12C
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    lui $at, %hi(sound_third_value)
    sw $s1, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
