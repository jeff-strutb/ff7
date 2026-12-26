# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A0448 RunSaucerSnowboard
# WHAT IT DOES: The snowboard game: sets it up, runs it to its end and stops it again.
# HOW: Loads the files and the best times, chooses the rider by the character, and then runs one frame after another:
#      buttons, a new frame, the present step, the effects, the drawing. The effects are drawn with the stack in the
#      fast RAM. A step ends the loop by clearing saucer_is_game_running.
# Entry: nothing. Exit: the best times and points are back in the saved game.
.section .text.RunSaucerSnowboard, "ax", @progbits
.globl RunSaucerSnowboard
RunSaucerSnowboard:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal LoadSaucerSounds
     nop
    jal LoadSaucerPictures
     nop
    jal LoadSaucerEffects
     nop
    jal ReadSnowboardTimes
     nop
    addu $a0, $zero, $zero
    lui $at, %hi(saucer_buffer)
    sw $zero, %lo(saucer_buffer)($at)
    jal SetGeomOffset
     addu $a1, $zero, $zero
    jal SetGeomScreen
     ori $a0, $zero, 0xA0
    lui $a0, %hi(saucer_screen_rect)
    addiu $a0, $a0, %lo(saucer_screen_rect)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $v1, %hi(saved_saucer_rider)
    lbu $v1, %lo(saved_saucer_rider)($v1)
    ori $a0, $zero, 0x1
    lui $at, %hi(saucer_is_game_running)
    sb $v0, %lo(saucer_is_game_running)($at)
    lui $v0, %hi(BeginSnowboardStep)
    addiu $v0, $v0, %lo(BeginSnowboardStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(saucer_is_slope_flat)
    sh $a0, %lo(saucer_is_slope_flat)($at)
    beq $v1, $v0, .L800A0500
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L800A0510
     ori $v0, $zero, 0x2
    j .L800A0520
     nop
.L800A0500:
    lui $at, %hi(saucer_rider_number)
    sh $a0, %lo(saucer_rider_number)($at)
    j .L800A0528
     nop
.L800A0510:
    lui $at, %hi(saucer_rider_number)
    sh $v0, %lo(saucer_rider_number)($at)
    j .L800A0528
     nop
.L800A0520:
    lui $at, %hi(saucer_rider_number)
    sh $zero, %lo(saucer_rider_number)($at)
.L800A0528:
    lui $v0, %hi(saucer_is_game_running)
    lbu $v0, %lo(saucer_is_game_running)($v0)
    nop
    beq $v0, $zero, .L800A05DC
     nop
.L800A053C:
    jal ReadSnowboardButtons
     nop
    jal OpenSnowboardFrame
     nop
    lui $v0, %hi(saucer_step)
    lw $v0, %lo(saucer_step)($v0)
    nop
    jalr $v0
     nop
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    lui $a0, 0x8017
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    lui $a2, %hi(saucer_packet)
    lw $a2, %lo(saucer_packet)($a2)
    lui $at, %hi(saucer_kept_stack)
    sw $v0, %lo(saucer_kept_stack)($at)
    jal DrawSlopeThings
     ori $a0, $a0, 0x8000
    lui $a0, %hi(saucer_kept_stack)
    lw $a0, %lo(saucer_kept_stack)($a0)
    lui $at, %hi(saucer_packet)
    sw $v0, %lo(saucer_packet)($at)
    jal SetSp
     nop
    jal CloseSnowboardFrame
     nop
    jal DiscStep
     nop
    lui $v0, %hi(saucer_frame)
    lhu $v0, %lo(saucer_frame)($v0)
    lui $v1, %hi(saucer_is_game_running)
    lbu $v1, %lo(saucer_is_game_running)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_frame)
    sh $v0, %lo(saucer_frame)($at)
    bne $v1, $zero, .L800A053C
     nop
.L800A05DC:
    jal WriteSnowboardTimes
     nop
    jal ResetSnowboardSound
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A05FC BeginSnowboardStep
# WHAT IT DOES: The first step: starts the music and puts the rider at the start, on a black screen.
# HOW: Sets the sound back and starts the music, puts the rider on the first piece of the first part in his step 16,
#      and fills the picture with black.
# Entry: nothing. Exit: saucer_step is FadeInSnowboardStep.
.section .text.BeginSnowboardStep, "ax", @progbits
.globl BeginSnowboardStep
BeginSnowboardStep:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ResetSnowboardSound
     nop
    jal PlaySnowboardSong
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal ResetRide
     ori $a2, $zero, 0x10
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal FillSnowboardScreen
     addu $a0, $zero, $zero
    lui $v0, %hi(FadeInSnowboardStep)
    addiu $v0, $v0, %lo(FadeInSnowboardStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A0654 FadeInSnowboardStep
# WHAT IT DOES: The second step: the black screen gets white.
# HOW: The time goes up by 4 a frame and is all three parts of the colour.
# Entry: nothing. Exit: saucer_step is ShowStartStep at the end.
.section .text.FadeInSnowboardStep, "ax", @progbits
.globl FadeInSnowboardStep
FadeInSnowboardStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_step_state)
    addiu $s0, $s0, %lo(saucer_step_state)
    sw $ra, 0x14($sp)
    lbu $v1, 0x0($s0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    sll $a0, $v1, 16
    sll $v0, $v1, 8
    or $a0, $a0, $v0
    jal FillSnowboardScreen
     or $a0, $a0, $v1
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x4
    sw $v0, 0x0($s0)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A06B8
     nop
    lui $v0, %hi(ShowStartStep)
    addiu $v0, $v0, %lo(ShowStartStep)
    sw $zero, 0x0($s0)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A06B8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A06CC ShowStartStep
# WHAT IT DOES: The third step: the camera flies to its place behind the rider, who waits at the start.
# HOW: The white fades away in the first 128 frames. For 256 frames the camera's place is worked out from the time,
#      then it is the fixed one. Start ends the flight at once. The race begins after it, once the rider's own step is
#      no longer 16.
# Entry: nothing. Exit: saucer_step is RaceStep at the end.
.section .text.ShowStartStep, "ax", @progbits
.globl ShowStartStep
ShowStartStep:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A06FC
     sw $s0, 0x10($sp)
    jal ReportRiderEvent
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xFF
    lui $at, %hi(saucer_step_state)
    sw $v0, %lo(saucer_step_state)($at)
.L800A06FC:
    lui $v0, %hi(saucer_step_state)
    addiu $v0, $v0, %lo(saucer_step_state)
    lw $v1, 0x0($v0)
    nop
    addiu $s0, $v1, 0x1
    sw $s0, 0x0($v0)
    slti $v0, $s0, 0x80
    beq $v0, $zero, .L800A0734
     sll $v0, $s0, 1
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    ori $a0, $zero, 0x100
    jal ShadeSnowboardScreen
     subu $a0, $a0, $v0
.L800A0734:
    slti $v0, $s0, 0x100
    beq $v0, $zero, .L800A07B8
     sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 5
    sra $v0, $v0, 8
    addiu $v0, $v0, -0x20
    sll $v1, $s0, 11
    sra $v1, $v1, 8
    lui $at, %hi(saucer_camera_place)
    sh $v0, %lo(saucer_camera_place)($at)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_800B833E)
    sh $v0, %lo(D_800B833E)($at)
    sll $v0, $s0, 6
    sra $v0, $v0, 8
    addiu $v0, $v0, 0x40
    lui $at, %hi(D_800B8346)
    sh $v0, %lo(D_800B8346)($at)
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 5
    sra $v0, $v0, 8
    addiu $v0, $v0, 0x60
    lui $at, %hi(D_800B8340)
    sh $zero, %lo(D_800B8340)($at)
    lui $at, %hi(D_800B8344)
    sh $zero, %lo(D_800B8344)($at)
    lui $at, %hi(D_800B8348)
    sh $v0, %lo(D_800B8348)($at)
    j .L800A0808
     nop
.L800A07B8:
    lui $a1, %hi(saucer_camera_start_place)
    addiu $a1, $a1, %lo(saucer_camera_start_place)
    lui $a0, %hi(saucer_camera_place)
    addiu $a0, $a0, %lo(saucer_camera_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    lwl $v0, 0xB($a1)
    lwr $v0, 0x8($a1)
    lwl $v1, 0xF($a1)
    lwr $v1, 0xC($a1)
    swl $v0, 0xB($a0)
    swr $v0, 0x8($a0)
    swl $v1, 0xF($a0)
    swr $v1, 0xC($a0)
.L800A0808:
    lui $s0, %hi(kept_rider_place)
    addiu $s0, $s0, %lo(kept_rider_place)
    addu $a0, $s0, $zero
    jal FollowRiderPlace
     addu $a1, $s0, $zero
    jal TakePiecePlace
     nop
    jal AimSlopeCamera
     lui $a0, 0x1F80
    ori $a0, $zero, 0x1
    jal DrawSlope
     ori $a1, $zero, 0x2
    lui $a0, %hi(saucer_intro_rider_spot)
    addiu $a0, $a0, %lo(saucer_intro_rider_spot)
    lui $a1, 0x1F80
    ori $a2, $zero, 0x1
    lw $v0, 0x0($s0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_800DDE4C)
    lw $v0, %lo(D_800DDE4C)($v0)
    lui $v1, %hi(D_80106A34)
    lhu $v1, %lo(D_80106A34)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80103946)
    sh $v0, %lo(D_80103946)($at)
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lui $v1, %hi(D_80106A38)
    lhu $v1, %lo(D_80106A38)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80103948)
    sh $v0, %lo(D_80103948)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    jal DrawSaucerSky
     nop
    jal GetRiderPlace
     nop
    lui $v1, %hi(D_800DDE30)
    lbu $v1, %lo(D_800DDE30)($v1)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L800A08FC
     nop
    lui $v1, %hi(saucer_step_state)
    addiu $v1, $v1, %lo(saucer_step_state)
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x101
    bne $v0, $zero, .L800A08FC
     nop
    lui $v0, %hi(RaceStep)
    addiu $v0, $v0, %lo(RaceStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
    sw $zero, 0x0($v1)
.L800A08FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A0910 RaceStep
# WHAT IT DOES: The step of the race itself.
# HOW: While there is no pause the rider is moved. Then slope, rider, spray, ghost, sky, clock and speed are drawn. In
#      the race against the clock there is no spray over a slope of flat triangles. A piece with flag 0x80 ends the
#      race: the clock stops, a new best time is noted, and the finish has its own music.
# Entry: nothing. Exit: saucer_step is StopRiderStep at the end of the race.
.section .text.RaceStep, "ax", @progbits
.globl RaceStep
RaceStep:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal KeepRiderPlace
     sw $s0, 0x10($sp)
    jal RunSnowboardPause
     nop
    lui $v0, %hi(saucer_is_race_paused)
    lh $v0, %lo(saucer_is_race_paused)($v0)
    nop
    sltiu $v0, $v0, 0x1
    lui $at, %hi(saucer_is_race_moving)
    sh $v0, %lo(saucer_is_race_moving)($at)
    beq $v0, $zero, .L800A0954
     nop
    jal MoveRiderOnSlope
     nop
.L800A0954:
    lui $s0, %hi(saucer_race_rider_spot)
    addiu $s0, $s0, %lo(saucer_race_rider_spot)
    lui $s1, %hi(kept_rider_place)
    addiu $s1, $s1, %lo(kept_rider_place)
    lw $v0, 0x0($s1)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_800DDE4C)
    lw $v0, %lo(D_800DDE4C)($v0)
    lui $v1, %hi(D_80106A34)
    lhu $v1, %lo(D_80106A34)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18C6)
    sh $v0, %lo(D_800E18C6)($at)
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lui $v1, %hi(D_80106A38)
    lhu $v1, %lo(D_80106A38)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18C8)
    sh $v0, %lo(D_800E18C8)($at)
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0x10($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    ori $a0, $zero, 0x1
    jal DrawSlope
     addiu $a1, $a1, 0x1
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A0A04
     nop
    jal EaseRiderTilt
     nop
.L800A0A04:
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, %hi(saucer_is_race_moving)
    lh $a2, %lo(saucer_is_race_moving)($a2)
    lui $at, %hi(saucer_kept_stack)
    sw $v0, %lo(saucer_kept_stack)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    lui $a0, %hi(saucer_kept_stack)
    lw $a0, %lo(saucer_kept_stack)($a0)
    jal SetSp
     nop
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A0AE4
     nop
    lui $v0, %hi(saucer_spray_wait)
    lhu $v0, %lo(saucer_spray_wait)($v0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    lui $at, %hi(saucer_spray_wait)
    sh $v1, %lo(saucer_spray_wait)($at)
    bgez $v0, .L800A0AA4
     nop
    lui $v0, %hi(D_800DDE36)
    lh $v0, %lo(D_800DDE36)($v0)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800A0AA4
     nop
    jal AddSnowPuff
     addiu $a0, $s1, -0x24
    ori $v0, $zero, 0x8
    lui $at, %hi(saucer_spray_wait)
    sh $v0, %lo(saucer_spray_wait)($at)
.L800A0AA4:
    lui $v0, %hi(saucer_is_race_against_clock)
    lhu $v0, %lo(saucer_is_race_against_clock)($v0)
    lui $v1, %hi(saucer_is_slope_flat)
    lhu $v1, %lo(saucer_is_slope_flat)($v1)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A0AE4
     nop
    lui $a0, %hi(saucer_rider)
    addiu $a0, $a0, %lo(saucer_rider)
    lui $a1, %hi(saucer_view)
    addiu $a1, $a1, %lo(saucer_view)
    lui $a3, %hi(saucer_is_race_moving)
    lh $a3, %lo(saucer_is_race_moving)($a3)
    jal DrawSaucerSnowSpray
     lui $a2, 0x1F80
.L800A0AE4:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800A0B10
     nop
    jal TellSaucerRideSpeed
     nop
    jal RecordRide
     nop
    jal DrawGhost
     nop
.L800A0B10:
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A0C1C
     addu $a0, $zero, $zero
    lui $v0, %hi(saucer_step_state)
    addiu $v0, $v0, %lo(saucer_step_state)
    lui $v1, %hi(saucer_is_race_against_clock)
    lh $v1, %lo(saucer_is_race_against_clock)($v1)
    addiu $a1, $v0, 0x4
    lui $at, %hi(saucer_is_race_timed)
    sb $zero, %lo(saucer_is_race_timed)($at)
    beq $v1, $zero, .L800A0BA0
     sw $zero, 0x0($v0)
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    nop
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 2
    lui $at, %hi(saucer_best_times)
    addu $at, $at, $v0
    lw $v1, %lo(saucer_best_times)($at)
    nop
    beq $v1, $zero, .L800A0BA0
     nop
    lui $v0, %hi(saucer_race_time)
    lw $v0, %lo(saucer_race_time)($v0)
    nop
    sltu $a0, $v0, $v1
.L800A0BA0:
    jal MeasureFinishStride
     sw $a0, 0x0($a1)
    ori $v0, $zero, 0x10
    lui $at, %hi(saucer_record_sign_time)
    sw $v0, %lo(saucer_record_sign_time)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_was_race_finished)
    sb $v0, %lo(saucer_was_race_finished)($at)
    lui $v0, %hi(StopRiderStep)
    addiu $v0, $v0, %lo(StopRiderStep)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
    ori $v0, $zero, 0xD8
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, 0x801F
    ori $a0, $a0, 0x8000
    lui $v0, %hi(saucer_finish_music_offset)
    lw $v0, %lo(saucer_finish_music_offset)($v0)
    ori $v1, $zero, 0x10
    sh $v1, 0x0($s0)
    addu $v0, $v0, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A0C1C:
    jal DrawSaucerSky
     nop
    jal GetRiderPlace
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A0C44 RunSnowboardPause
# WHAT IT DOES: Begins the pause, runs its menus and ends it.
# HOW: Start begins it. The first menu has the lines to go on, begin again and leave; against the clock it has one
#      line more before them, which leads to the settings: the ghost's look and the way the slope is drawn. Some looks
#      of the ghost can only be chosen once the best time of the first course is good enough. Sound commands 153 and
#      152 hold the music and let it go on.
# Entry: nothing. Exit: saucer_is_race_paused tells whether there is a pause; saucer_step may be another step.
.section .text.RunSnowboardPause, "ax", @progbits
.globl RunSnowboardPause
RunSnowboardPause:
    lui $v0, %hi(saucer_is_race_paused)
    lh $v0, %lo(saucer_is_race_paused)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800A0CB8
     sw $ra, 0x10($sp)
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A0FB0
     ori $v1, $zero, 0x1
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    lui $at, %hi(saucer_is_race_paused)
    sh $v1, %lo(saucer_is_race_paused)($at)
    beq $v0, $zero, .L800A0CA0
     ori $v0, $zero, 0x99
    lui $at, %hi(saucer_pause_menu)
    sh $v1, %lo(saucer_pause_menu)($at)
    lui $at, %hi(saucer_pause_choice)
    sh $v1, %lo(saucer_pause_choice)($at)
    j .L800A0FA0
     nop
.L800A0CA0:
    lui $at, %hi(saucer_pause_menu)
    sh $zero, %lo(saucer_pause_menu)($at)
    lui $at, %hi(saucer_pause_choice)
    sh $zero, %lo(saucer_pause_choice)($at)
    j .L800A0FA0
     nop
.L800A0CB8:
    lui $v1, %hi(saucer_buttons_pressed)
    lw $v1, %lo(saucer_buttons_pressed)($v1)
    nop
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L800A0CEC
     andi $v0, $v1, 0x4000
    lui $v0, %hi(saucer_pause_choice)
    lhu $v0, %lo(saucer_pause_choice)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(saucer_pause_choice)
    sh $v0, %lo(saucer_pause_choice)($at)
    andi $v0, $v1, 0x4000
.L800A0CEC:
    beq $v0, $zero, .L800A0D0C
     nop
    lui $v0, %hi(saucer_pause_choice)
    lhu $v0, %lo(saucer_pause_choice)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_pause_choice)
    sh $v0, %lo(saucer_pause_choice)($at)
.L800A0D0C:
    lui $v1, %hi(saucer_pause_menu)
    lh $v1, %lo(saucer_pause_menu)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800A0D94
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0000)($at)
    nop
    jr $v0
     nop
.L800A0D3C:
    ori $a0, $zero, 0x1
    j .L800A0D94
     ori $a1, $zero, 0x2
.L800A0D48:
    ori $a0, $zero, 0x2
    j .L800A0D94
     ori $a1, $zero, 0x3
.L800A0D54:
    lui $v0, 0x52
    lui $v1, %hi(saucer_best_times)
    lw $v1, %lo(saucer_best_times)($v1)
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A0D78
     ori $a0, $zero, 0x3
    j .L800A0D94
     ori $a1, $zero, 0x2
.L800A0D78:
    ori $a0, $zero, 0x4
    j .L800A0D94
     ori $a1, $zero, 0x3
.L800A0D84:
    j .L800A0D90
     ori $a0, $zero, 0x5
.L800A0D8C:
    ori $a0, $zero, 0x6
.L800A0D90:
    ori $a1, $zero, 0x1
.L800A0D94:
    lui $v0, %hi(saucer_pause_choice)
    lh $v0, %lo(saucer_pause_choice)($v0)
    nop
    bgez $v0, .L800A0DB0
     nop
    lui $at, %hi(saucer_pause_choice)
    sh $zero, %lo(saucer_pause_choice)($at)
.L800A0DB0:
    lui $v1, %hi(saucer_pause_choice)
    lh $v1, %lo(saucer_pause_choice)($v1)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A0DD4
     sll $a0, $a0, 16
    lui $at, %hi(saucer_pause_choice)
    sh $a1, %lo(saucer_pause_choice)($at)
.L800A0DD4:
    lui $a1, %hi(saucer_pause_choice)
    lh $a1, %lo(saucer_pause_choice)($a1)
    jal DrawPanelMenu
     sra $a0, $a0, 16
    lui $v1, %hi(saucer_pause_menu)
    lh $v1, %lo(saucer_pause_menu)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800A0F8C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0018)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0018)($at)
    nop
    jr $v0
     nop
.L800A0E14:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x820
    beq $v0, $zero, .L800A0F8C
     nop
    lui $v0, %hi(saucer_pause_menu)
    lh $v0, %lo(saucer_pause_menu)($v0)
    nop
    beq $v0, $zero, .L800A0E58
     nop
    lui $v0, %hi(saucer_pause_choice)
    lhu $v0, %lo(saucer_pause_choice)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(saucer_pause_choice)
    sh $v0, %lo(saucer_pause_choice)($at)
.L800A0E58:
    lui $v1, %hi(saucer_pause_choice)
    lh $v1, %lo(saucer_pause_choice)($v1)
    nop
    beq $v1, $zero, .L800A0ED8
     nop
    bgtz $v1, .L800A0E88
     ori $v0, $zero, 0x1
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A0EA0
     ori $v0, $zero, 0x4
    j .L800A0F8C
     nop
.L800A0E88:
    beq $v1, $v0, .L800A0EB8
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A0EC8
     nop
    j .L800A0F8C
     nop
.L800A0EA0:
    lui $at, %hi(saucer_pause_menu)
    sh $v0, %lo(saucer_pause_menu)($at)
    lui $at, %hi(saucer_pause_choice)
    sh $zero, %lo(saucer_pause_choice)($at)
    j .L800A0F8C
     nop
.L800A0EB8:
    lui $v0, %hi(RetryFadeStep)
    addiu $v0, $v0, %lo(RetryFadeStep)
    j .L800A0ED0
     nop
.L800A0EC8:
    lui $v0, %hi(LeaveFadeStep)
    addiu $v0, $v0, %lo(LeaveFadeStep)
.L800A0ED0:
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A0ED8:
    lui $at, %hi(saucer_is_race_paused)
    sh $zero, %lo(saucer_is_race_paused)($at)
    j .L800A0F8C
     nop
.L800A0EE8:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    lui $v1, %hi(saucer_pause_choice)
    lhu $v1, %lo(saucer_pause_choice)($v1)
    lui $at, %hi(saucer_ghost_look)
    sh $v1, %lo(saucer_ghost_look)($at)
    j .L800A0F24
     andi $v0, $v0, 0x820
.L800A0F08:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    lui $v1, %hi(saucer_pause_choice)
    lhu $v1, %lo(saucer_pause_choice)($v1)
    andi $v0, $v0, 0x820
    lui $at, %hi(saucer_is_slope_flat)
    sh $v1, %lo(saucer_is_slope_flat)($at)
.L800A0F24:
    beq $v0, $zero, .L800A0F8C
     nop
    j .L800A0ED8
     nop
.L800A0F34:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x820
    beq $v0, $zero, .L800A0F8C
     nop
    lui $v0, %hi(saucer_pause_choice)
    lh $v0, %lo(saucer_pause_choice)($v0)
    nop
    beq $v0, $zero, .L800A0F70
     ori $v0, $zero, 0x3
    lui $v1, %hi(saucer_is_slope_flat)
    lhu $v1, %lo(saucer_is_slope_flat)($v1)
    j .L800A0F7C
     nop
.L800A0F70:
    lui $v1, %hi(saucer_ghost_look)
    lhu $v1, %lo(saucer_ghost_look)($v1)
    ori $v0, $zero, 0x2
.L800A0F7C:
    lui $at, %hi(saucer_pause_menu)
    sh $v0, %lo(saucer_pause_menu)($at)
    lui $at, %hi(saucer_pause_choice)
    sh $v1, %lo(saucer_pause_choice)($at)
.L800A0F8C:
    lui $v0, %hi(saucer_is_race_paused)
    lh $v0, %lo(saucer_is_race_paused)($v0)
    nop
    bne $v0, $zero, .L800A0FB0
     ori $v0, $zero, 0x98
.L800A0FA0:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800A0FB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table snobo2 800A0000 D_800A0000
.section .rodata.D_800A0000, "a", @progbits
.globl D_800A0000
D_800A0000:
    .word .L800A0D3C
    .word .L800A0D48
    .word .L800A0D54
    .word .L800A0D84
    .word .L800A0D8C

# @table snobo2 800A0018 D_800A0018
.section .rodata.D_800A0018, "a", @progbits
.globl D_800A0018
D_800A0018:
    .word .L800A0E14
    .word .L800A0E14
    .word .L800A0EE8
    .word .L800A0F08
    .word .L800A0F34

# @routine snobo2 800A0FC0 StopRiderStep
# WHAT IT DOES: The step behind the finish: the rider comes to a stop by himself.
# HOW: The buttons count for nothing. A rider who rides, turns or brakes gets step 28, in which he stops; one who
#      stands or spins gets step 0. Once he is in step 0 the points are counted.
# Entry: nothing. Exit: saucer_step is CircleRiderStep at the end.
.section .text.StopRiderStep, "ax", @progbits
.globl StopRiderStep
StopRiderStep:
    lui $v0, %hi(D_800DDE30)
    lbu $v0, %lo(D_800DDE30)($v0)
    addiu $sp, $sp, -0x18
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x19
    beq $v0, $zero, .L800A1014
     sw $ra, 0x10($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0030)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0030)($at)
    nop
    jr $v0
     nop
.L800A0FF8:
    ori $v0, $zero, 0x1C
    lui $at, %hi(D_800DDE30)
    sh $v0, %lo(D_800DDE30)($at)
    j .L800A1014
     nop
.L800A100C:
    lui $at, %hi(D_800DDE30)
    sh $zero, %lo(D_800DDE30)($at)
.L800A1014:
    lui $v0, %hi(D_80103928)
    lw $v0, %lo(D_80103928)($v0)
    nop
    beq $v0, $zero, .L800A1048
     nop
    lui $a0, %hi(saucer_record_sign_time)
    lw $a0, %lo(saucer_record_sign_time)($a0)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(saucer_record_sign_time)
    sw $v0, %lo(saucer_record_sign_time)($at)
    jal DrawNewRecordTitle
     nop
.L800A1048:
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    jal RideOnStep
     nop
    lui $v0, %hi(saucer_step_state)
    lw $v0, %lo(saucer_step_state)($v0)
    lui $v1, %hi(D_800DDE30)
    lbu $v1, %lo(D_800DDE30)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_step_state)
    sw $v0, %lo(saucer_step_state)($at)
    bne $v1, $zero, .L800A10A4
     nop
    lui $at, %hi(D_80103CDA)
    sh $zero, %lo(D_80103CDA)($at)
    jal CountRidePoints
     nop
    lui $v0, %hi(CircleRiderStep)
    addiu $v0, $v0, %lo(CircleRiderStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A10A4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table snobo2 800A0030 D_800A0030
.section .rodata.D_800A0030, "a", @progbits
.globl D_800A0030
D_800A0030:
    .word .L800A0FF8
    .word .L800A0FF8
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A1014
    .word .L800A0FF8
    .word .L800A0FF8
    .word .L800A100C
    .word .L800A100C
    .word .L800A100C
    .word .L800A0FF8
    .word .L800A1014
    .word .L800A1014
    .word .L800A100C

# @routine snobo2 800A10B4 CircleRiderStep
# WHAT IT DOES: The step in which the camera goes round the rider for 241 frames.
# HOW: At its end the time is put among the five best ones, or, in a race for points, the best time and the best
#      points of the course are kept.
# Entry: nothing. Exit: saucer_step is ShowRecordStep against the clock, else ShowScoreStep.
.section .text.CircleRiderStep, "ax", @progbits
.globl CircleRiderStep
CircleRiderStep:
    lui $v0, %hi(D_80103928)
    lw $v0, %lo(D_80103928)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800A10E8
     sw $ra, 0x10($sp)
    lui $a0, %hi(saucer_record_sign_time)
    lw $a0, %lo(saucer_record_sign_time)($a0)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(saucer_record_sign_time)
    sw $v0, %lo(saucer_record_sign_time)($at)
    jal DrawNewRecordTitle
     nop
.L800A10E8:
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    jal CircleOnStep
     nop
    lui $v0, %hi(saucer_step_state)
    lw $v0, %lo(saucer_step_state)($v0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v0, 0xF1
    lui $at, %hi(saucer_step_state)
    sw $v1, %lo(saucer_step_state)($at)
    bne $v0, $zero, .L800A1184
     nop
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    lui $at, %hi(saucer_step_state)
    sw $zero, %lo(saucer_step_state)($at)
    beq $v0, $zero, .L800A1154
     nop
    jal EnterRaceTime
     nop
    lui $at, %hi(saucer_time_rank)
    sw $v0, %lo(saucer_time_rank)($at)
    j .L800A115C
     nop
.L800A1154:
    jal KeepBestScore
     nop
.L800A115C:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    lui $v1, %hi(ShowScoreStep)
    addiu $v1, $v1, %lo(ShowScoreStep)
    beq $v0, $zero, .L800A117C
     nop
    lui $v1, %hi(ShowRecordStep)
    addiu $v1, $v1, %lo(ShowRecordStep)
.L800A117C:
    lui $at, %hi(saucer_step)
    sw $v1, %lo(saucer_step)($at)
.L800A1184:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1194 ShowScoreStep
# WHAT IT DOES: The step that shows the points of a race.
# HOW: After 81 frames the rider gets a step that goes with the points: joy, or none.
# Entry: nothing. Exit: saucer_step is EndMenuStep at the end.
.section .text.ShowScoreStep, "ax", @progbits
.globl ShowScoreStep
ShowScoreStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_step_state)
    addiu $s0, $s0, %lo(saucer_step_state)
    lui $a2, %hi(saucer_order_table)
    lw $a2, %lo(saucer_order_table)($a2)
    lui $a0, 0x1F80
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    jal DrawScorePanel
     addiu $a2, $a2, 0x4
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    jal CircleOnStep
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L800A126C
     sw $v1, 0x0($s0)
    lui $a0, %hi(D_80105366)
    lh $a0, %lo(D_80105366)($a0)
    nop
    slti $v0, $a0, 0x64
    beq $v0, $zero, .L800A1238
     slti $v0, $a0, 0x46
    beq $v0, $zero, .L800A1230
     slti $v0, $a0, 0x32
    beq $v0, $zero, .L800A1228
     slti $v0, $a0, 0x1E
    bne $v0, $zero, .L800A123C
     ori $v1, $zero, 0x1F
    j .L800A123C
     ori $v1, $zero, 0x1D
.L800A1228:
    j .L800A123C
     addu $v1, $zero, $zero
.L800A1230:
    j .L800A123C
     ori $v1, $zero, 0x1E
.L800A1238:
    ori $v1, $zero, 0x1B
.L800A123C:
    lui $at, %hi(D_800DDE30)
    sh $v1, %lo(D_800DDE30)($at)
    lui $at, %hi(saucer_end_menu)
    sw $zero, %lo(saucer_end_menu)($at)
    jal ChooseResultPicture
     nop
    lui $at, %hi(saucer_result_picture)
    sw $v0, %lo(saucer_result_picture)($at)
    lui $v0, %hi(EndMenuStep)
    addiu $v0, $v0, %lo(EndMenuStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A126C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1280 ShowRecordStep
# WHAT IT DOES: The step that shows the course's best times after a race against the clock.
# HOW: A record has its own sound. After 36 frames the rider gets a step that goes with the time.
# Entry: nothing. Exit: saucer_step is EndMenuStep at the end.
.section .text.ShowRecordStep, "ax", @progbits
.globl ShowRecordStep
ShowRecordStep:
    lui $a1, %hi(saucer_time_rank)
    lw $a1, %lo(saucer_time_rank)($a1)
    lui $a0, %hi(saucer_course_number)
    lh $a0, %lo(saucer_course_number)($a0)
    lui $a2, %hi(saucer_step_state)
    lw $a2, %lo(saucer_step_state)($a2)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DrawRecordPanel
     addiu $a0, $a0, -0x1
    lui $v0, %hi(D_80103928)
    lw $v0, %lo(D_80103928)($v0)
    nop
    beq $v0, $zero, .L800A12DC
     nop
    lui $v0, %hi(saucer_step_state)
    lw $v0, %lo(saucer_step_state)($v0)
    nop
    bne $v0, $zero, .L800A12DC
     ori $a0, $zero, 0x4
    ori $a1, $zero, 0x1B9
    jal PlaySnowboardSound
     ori $a2, $zero, 0x7F
.L800A12DC:
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    jal CircleOnStep
     nop
    lui $v1, %hi(saucer_step_state)
    addiu $v1, $v1, %lo(saucer_step_state)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x25
    bne $v0, $zero, .L800A13B8
     nop
    lui $v0, %hi(D_80103928)
    lw $v0, %lo(D_80103928)($v0)
    nop
    bne $v0, $zero, .L800A135C
     nop
    lui $a0, %hi(D_80105362)
    lh $a0, %lo(D_80105362)($a0)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L800A1354
     slti $v0, $a0, 0xF
    bne $v0, $zero, .L800A1360
     ori $v1, $zero, 0x1F
    j .L800A1360
     ori $v1, $zero, 0x1D
.L800A1354:
    j .L800A1360
     addu $v1, $zero, $zero
.L800A135C:
    ori $v1, $zero, 0x1E
.L800A1360:
    ori $v0, $zero, 0xA7
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_800DDE30)
    sh $v1, %lo(D_800DDE30)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $at, %hi(saucer_end_menu)
    sw $zero, %lo(saucer_end_menu)($at)
    jal ChooseResultPicture
     nop
    lui $at, %hi(saucer_result_picture)
    sw $v0, %lo(saucer_result_picture)($at)
    lui $v0, %hi(EndMenuStep)
    addiu $v0, $v0, %lo(EndMenuStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A13B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A13C8 EndMenuStep
# WHAT IT DOES: The step with the menu at the end: once more, or leave.
# HOW: The picture for the result and the points or times stay on the screen. The buttons are put away while the rider
#      is drawn, so that they do not reach him.
# Entry: nothing. Exit: saucer_step is RetryFadeStep or LeaveFadeStep when a line was chosen.
.section .text.EndMenuStep, "ax", @progbits
.globl EndMenuStep
EndMenuStep:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(saucer_end_menu)
    addiu $v1, $v1, %lo(saucer_end_menu)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800A140C
     nop
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A1428
     nop
    j .L800A1428
     sw $zero, 0x0($v1)
.L800A140C:
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800A1428
     ori $v0, $zero, 0x1
    sw $v0, 0x0($v1)
.L800A1428:
    lui $a1, %hi(saucer_end_menu)
    lw $a1, %lo(saucer_end_menu)($a1)
    jal DrawPanelMenu
     addu $a0, $zero, $zero
    lui $a0, %hi(saucer_result_picture)
    lw $a0, %lo(saucer_result_picture)($a0)
    jal DrawResultPicture
     nop
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800A1484
     lui $a0, 0x1F80
    lui $a1, %hi(saucer_time_rank)
    lw $a1, %lo(saucer_time_rank)($a1)
    lui $a0, %hi(saucer_course_number)
    lh $a0, %lo(saucer_course_number)($a0)
    lui $a2, %hi(saucer_step_state)
    lw $a2, %lo(saucer_step_state)($a2)
    jal DrawRecordPanel
     addiu $a0, $a0, -0x1
    j .L800A149C
     nop
.L800A1484:
    lui $a2, %hi(saucer_order_table)
    lw $a2, %lo(saucer_order_table)($a2)
    lui $a1, %hi(saucer_step_state)
    lw $a1, %lo(saucer_step_state)($a1)
    jal DrawScorePanel
     addiu $a2, $a2, 0x4
.L800A149C:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    lui $v1, %hi(saucer_buttons_pressed)
    lw $v1, %lo(saucer_buttons_pressed)($v1)
    lui $s0, %hi(saucer_kept_buttons)
    addiu $s0, $s0, %lo(saucer_kept_buttons)
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    sw $v0, 0x0($s0)
    lui $at, %hi(D_80103940)
    sw $v1, %lo(D_80103940)($at)
    jal CircleOnStep
     nop
    lui $v0, %hi(D_80103940)
    lw $v0, %lo(D_80103940)($v0)
    lw $v1, 0x0($s0)
    lui $at, %hi(saucer_buttons_pressed)
    sw $v0, %lo(saucer_buttons_pressed)($at)
    andi $v0, $v0, 0x860
    lui $at, %hi(saucer_buttons_held)
    sw $v1, %lo(saucer_buttons_held)($at)
    beq $v0, $zero, .L800A1530
     nop
    lui $v0, %hi(saucer_end_menu)
    lw $v0, %lo(saucer_end_menu)($v0)
    lui $v1, %hi(RetryFadeStep)
    addiu $v1, $v1, %lo(RetryFadeStep)
    lui $at, %hi(saucer_step_state)
    sw $zero, %lo(saucer_step_state)($at)
    beq $v0, $zero, .L800A1528
     nop
    lui $v1, %hi(LeaveFadeStep)
    addiu $v1, $v1, %lo(LeaveFadeStep)
.L800A1528:
    lui $at, %hi(saucer_step)
    sw $v1, %lo(saucer_step)($at)
.L800A1530:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1544 RetryFadeStep
# WHAT IT DOES: The step that fades to white to begin the race again.
# HOW: The shade grows by 8 a frame, and the sounds fade with it. At the end a ride against the clock that is better
#      than the kept one is kept as the course's ghost, if it was not too long to be written down.
# Entry: nothing. Exit: saucer_step is RestartRideStep at the end.
.section .text.RetryFadeStep, "ax", @progbits
.globl RetryFadeStep
RetryFadeStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_step_state)
    addiu $s0, $s0, %lo(saucer_step_state)
    sw $ra, 0x14($sp)
    lw $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A157C
     addiu $a0, $v0, 0x8
    jal FadeSnowboardSounds
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $a0, $v0, 0x8
.L800A157C:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L800A15C0
     sw $a0, 0x0($s0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal ShadeSnowboardScreen
     nop
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    lui $at, %hi(saucer_is_race_moving)
    sh $zero, %lo(saucer_is_race_moving)($at)
    jal RideOnStep
     nop
    j .L800A165C
     nop
.L800A15C0:
    lui $v0, %hi(saucer_was_race_finished)
    lbu $v0, %lo(saucer_was_race_finished)($v0)
    nop
    beq $v0, $zero, .L800A163C
     lui $a0, 0xFF
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800A163C
     nop
    lui $v0, %hi(D_800B835E)
    lh $v0, %lo(D_800B835E)($v0)
    nop
    slti $v0, $v0, 0x1BB0
    beq $v0, $zero, .L800A163C
     nop
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    lui $v1, %hi(saucer_race_time)
    lw $v1, %lo(saucer_race_time)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_800B8368)
    addu $at, $at, $v0
    lw $v0, %lo(D_800B8368)($at)
    nop
    sltu $v1, $v1, $v0
    beq $v1, $zero, .L800A163C
     nop
    jal KeepRideAsGhost
     nop
    lui $a0, 0xFF
.L800A163C:
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal FillSnowboardScreen
     ori $a0, $a0, 0xFFFF
    lui $v0, %hi(RestartRideStep)
    addiu $v0, $v0, %lo(RestartRideStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
.L800A165C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1670 LeaveFadeStep
# WHAT IT DOES: The step that fades to black to leave the game.
# HOW: The shade grows by 8 a frame, and the sounds fade with it.
# Entry: nothing. Exit: saucer_is_game_running is 0 at the end.
.section .text.LeaveFadeStep, "ax", @progbits
.globl LeaveFadeStep
LeaveFadeStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(saucer_step_state)
    addiu $s0, $s0, %lo(saucer_step_state)
    sw $ra, 0x14($sp)
    lw $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A16A8
     addiu $a0, $v0, 0x8
    jal FadeSnowboardSounds
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $a0, $v0, 0x8
.L800A16A8:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L800A16EC
     sw $a0, 0x0($s0)
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal DarkenSaucerScreen
     nop
    lui $at, %hi(saucer_buttons_pressed)
    sw $zero, %lo(saucer_buttons_pressed)($at)
    lui $at, %hi(saucer_buttons_held)
    sw $zero, %lo(saucer_buttons_held)($at)
    lui $at, %hi(saucer_is_race_moving)
    sh $zero, %lo(saucer_is_race_moving)($at)
    jal RideOnStep
     nop
    j .L800A1704
     nop
.L800A16EC:
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal FillSnowboardScreen
     addu $a0, $zero, $zero
    lui $at, %hi(saucer_is_game_running)
    sb $zero, %lo(saucer_is_game_running)($at)
.L800A1704:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1718 RideOnStep
# WHAT IT DOES: One frame of the steps behind the finish and of the fades: the ride goes on without pause and spray.
# HOW: Keeps the rider's place, moves him if he moves, and draws the slope from one piece behind him to as far ahead
#      as his piece says. Then come his tilt, the rider himself, with the stack in the fast RAM, the sky and the
#      clock. Against the clock the ride is written down and the ghost drawn too.
# Entry: whether the rider moves in saucer_is_race_moving. Exit: nothing.
.section .text.RideOnStep, "ax", @progbits
.globl RideOnStep
RideOnStep:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal KeepRiderPlace
     sw $s0, 0x10($sp)
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A1744
     nop
    jal MoveRiderOnSlope
     nop
.L800A1744:
    lui $s0, %hi(saucer_finish_rider_spot)
    addiu $s0, $s0, %lo(saucer_finish_rider_spot)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_800DDE4C)
    lw $v0, %lo(D_800DDE4C)($v0)
    lui $v1, %hi(D_80106A34)
    lhu $v1, %lo(D_80106A34)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18D6)
    sh $v0, %lo(D_800E18D6)($at)
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lui $v1, %hi(D_80106A38)
    lhu $v1, %lo(D_80106A38)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18D8)
    sh $v0, %lo(D_800E18D8)($at)
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0x10($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    ori $a0, $zero, 0x1
    jal DrawSlope
     addiu $a1, $a1, 0x1
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A17F0
     nop
    jal EaseRiderTilt
     nop
.L800A17F0:
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, %hi(saucer_is_race_moving)
    lh $a2, %lo(saucer_is_race_moving)($a2)
    lui $at, %hi(saucer_kept_stack)
    sw $v0, %lo(saucer_kept_stack)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    lui $a0, %hi(saucer_kept_stack)
    lw $a0, %lo(saucer_kept_stack)($a0)
    jal SetSp
     nop
    jal DrawSaucerSky
     nop
    jal GetRiderPlace
     nop
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800A1860
     nop
    jal RecordRide
     nop
    jal DrawGhost
     nop
.L800A1860:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1874 CircleOnStep
# WHAT IT DOES: One frame of the steps in which the camera goes round the rider.
# HOW: As the frame of the other steps behind the finish, with three differences: the camera is moved on its round
#      before the slope is drawn, the place is not kept for a hit, and the ride is not written down. Against the
#      clock the ghost is drawn.
# Entry: whether the rider moves in saucer_is_race_moving. Exit: nothing.
.section .text.CircleOnStep, "ax", @progbits
.globl CircleOnStep
CircleOnStep:
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L800A1894
     sw $s0, 0x10($sp)
    jal MoveRiderOnSlope
     nop
.L800A1894:
    lui $s0, %hi(saucer_circle_rider_spot)
    addiu $s0, $s0, %lo(saucer_circle_rider_spot)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_800DDE4C)
    lw $v0, %lo(D_800DDE4C)($v0)
    lui $v1, %hi(D_80106A34)
    lhu $v1, %lo(D_80106A34)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18E2)
    sh $v0, %lo(D_800E18E2)($at)
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lui $v1, %hi(D_80106A38)
    lhu $v1, %lo(D_80106A38)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18E4)
    sh $v0, %lo(D_800E18E4)($at)
    jal CircleSlopeCamera
     lui $a0, 0x1F80
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0x10($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    ori $a0, $zero, 0x1
    jal DrawSlope
     addiu $a1, $a1, 0x1
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A1948
     nop
    jal EaseRiderTilt
     nop
.L800A1948:
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, %hi(saucer_is_race_moving)
    lh $a2, %lo(saucer_is_race_moving)($a2)
    lui $at, %hi(saucer_kept_stack)
    sw $v0, %lo(saucer_kept_stack)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    lui $a0, %hi(saucer_kept_stack)
    lw $a0, %lo(saucer_kept_stack)($a0)
    jal SetSp
     nop
    jal DrawSaucerSky
     nop
    jal GetRiderPlace
     nop
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800A19B0
     nop
    jal DrawGhost
     nop
.L800A19B0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A19C4 MoveRiderOnSlope
# WHAT IT DOES: Moves the rider by a frame and puts him on the slope.
# HOW: He is moved and his triangle is looked up; the ground's height under him is worked out from its three corners.
#      Corners in a piece's first row take their height from the last row of the piece before. In the air for more
#      than 8 frames he is laid straight.
# Entry: nothing. Exit: the rider's place, his piece and triangle, the camera.
.section .text.MoveRiderOnSlope, "ax", @progbits
.globl MoveRiderOnSlope
MoveRiderOnSlope:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800DDE90)
    addiu $s0, $s0, %lo(D_800DDE90)
    addu $a2, $s0, $zero
    lui $a0, %hi(saucer_piece_in_part)
    lh $a0, %lo(saucer_piece_in_part)($a0)
    lui $a1, %hi(saucer_face_number)
    lh $a1, %lo(saucer_face_number)($a1)
    lui $a3, 0x1F80
    sw $ra, 0x18($sp)
    jal GetFaceUpright
     sw $s1, 0x14($sp)
    addiu $a0, $s0, -0x6C
    jal AccelerateRider
     lui $a1, 0x1F80
    lui $a1, %hi(saucer_kept_rider_place)
    addiu $a1, $a1, %lo(saucer_kept_rider_place)
    jal FollowRiderPlace
     addiu $a0, $s0, -0x48
    lui $v0, %hi(saucer_course_part_number)
    lh $v0, %lo(saucer_course_part_number)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lhu $v1, %lo(saucer_piece_in_part)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(saucer_part_first_pieces)
    addu $at, $at, $v0
    lhu $v0, %lo(saucer_part_first_pieces)($at)
    nop
    addu $v0, $v1, $v0
    lui $at, %hi(saucer_piece_in_course)
    sh $v0, %lo(saucer_piece_in_course)($at)
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    sll $v1, $v1, 16
    lw $v0, 0x8($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    lui $s1, %hi(saucer_course_pieces)
    addiu $s1, $s1, %lo(saucer_course_pieces)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal TakePiecePlace
     addu $s0, $v0, $s1
    jal FollowSlopePath
     addu $a0, $zero, $zero
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    nop
    blez $v1, .L800A1AF0
     nop
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    nop
    lw $v0, 0x8($v0)
    nop
    addu $v0, $v1, $v0
    lbu $v1, -0x1($v0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $s1, $v0
    j .L800A1AF4
     addiu $v0, $v0, 0x158
.L800A1AF0:
    addiu $v0, $s0, 0x8
.L800A1AF4:
    lui $at, %hi(saucer_first_row_corners)
    sw $v0, %lo(saucer_first_row_corners)($at)
    addu $t1, $zero, $zero
    lui $t3, %hi(saucer_rider_corners)
    addiu $t3, $t3, %lo(saucer_rider_corners)
    addu $t2, $zero, $zero
.L800A1B0C:
    lui $v0, %hi(saucer_face_number)
    lh $v0, %lo(saucer_face_number)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    addu $v0, $v0, $t1
    lbu $v1, 0x254($v0)
    nop
    sll $t0, $v1, 3
    addu $v0, $t0, $s0
    lwl $a0, 0xB($v0)
    lwr $a0, 0x8($v0)
    lwl $a1, 0xF($v0)
    lwr $a1, 0xC($v0)
    swl $a0, 0x3($t3)
    swr $a0, 0x0($t3)
    swl $a1, 0x7($t3)
    swr $a1, 0x4($t3)
    slti $v1, $v1, 0x7
    beq $v1, $zero, .L800A1B8C
     addiu $t3, $t3, 0x8
    lui $v1, %hi(saucer_first_row_corners)
    lw $v1, %lo(saucer_first_row_corners)($v1)
    nop
    addu $v0, $t0, $v1
    lhu $v0, 0x2($v0)
    lhu $v1, 0x2($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_800E18EA)
    addu $at, $at, $t2
    sh $v0, %lo(D_800E18EA)($at)
.L800A1B8C:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x3
    bne $v0, $zero, .L800A1B0C
     addiu $t2, $t2, 0x8
    lui $a0, %hi(saucer_rider_in_piece)
    addiu $a0, $a0, %lo(saucer_rider_in_piece)
    lui $a1, %hi(saucer_rider_corners)
    addiu $a1, $a1, %lo(saucer_rider_corners)
    addiu $a2, $a1, 0x8
    jal HeightOnFace
     addiu $a3, $a1, 0x10
    lui $s0, %hi(D_800DDE3C)
    addiu $s0, $s0, %lo(D_800DDE3C)
    lui $a1, %hi(saucer_piece_in_part)
    lh $a1, %lo(saucer_piece_in_part)($a1)
    lui $a0, %hi(saucer_course_part)
    lw $a0, %lo(saucer_course_part)($a0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lw $a0, 0x1C($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    lw $v1, 0x4($v1)
    addiu $a0, $s0, -0x18
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    jal LandRider
     sw $v0, 0x0($s0)
    lui $v0, %hi(D_800DDE36)
    lh $v0, %lo(D_800DDE36)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A1C2C
     addiu $a0, $s0, 0x54
    lui $at, %hi(D_800DDE84)
    sh $zero, %lo(D_800DDE84)($at)
    lui $at, %hi(D_800DDE80)
    sh $zero, %lo(D_800DDE80)($at)
    j .L800A1C34
     nop
.L800A1C2C:
    jal GetSlopeAngles
     addiu $a1, $s0, 0x44
.L800A1C34:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
