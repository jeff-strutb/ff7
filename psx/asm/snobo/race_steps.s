# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A0390 RunSnowboardGame
# WHAT IT DOES: The snowboard game: sets it up, runs it to its end and stops it again.
# HOW: Quiets the sound, loads the files, puts the rider on the first piece of the course and then runs one frame
#      after another: buttons, a new frame, the present step, the effects, the drawing. The effects are drawn with
#      the stack in the fast RAM. A step ends the loop by clearing is_game_running.
# Entry: nothing. Exit: the course's end is left in saved_snowboard_course_end.
.section .text.RunSnowboardGame, "ax", @progbits
.globl RunSnowboardGame
RunSnowboardGame:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xBA
    sw $ra, 0x14($sp)
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB8
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xBC
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    jal LoadSnowboardSounds
     nop
    jal LoadSnowboardPictures
     nop
    jal LoadSnowboardEffects
     nop
    addu $a0, $zero, $zero
    jal SetGeomOffset
     addu $a1, $zero, $zero
    jal SetGeomScreen
     ori $a0, $zero, 0xA0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal StartRace
     ori $a2, $zero, 0x10
    jal ResetRiderEffects
     nop
    jal InitFigurePage
     nop
    lui $a0, %hi(snowboard_screen_rect)
    addiu $a0, $a0, %lo(snowboard_screen_rect)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(snowboard_buffer)
    sw $zero, %lo(snowboard_buffer)($at)
    lui $at, %hi(is_game_running)
    sb $v0, %lo(is_game_running)($at)
    jal ClearImage
     addu $a3, $zero, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $v1, %hi(is_game_running)
    lbu $v1, %lo(is_game_running)($v1)
    lui $v0, %hi(StepWhiteFadeIn)
    addiu $v0, $v0, %lo(StepWhiteFadeIn)
    lui $at, %hi(path_angle)
    sh $zero, %lo(path_angle)($at)
    lui $at, %hi(piece_angle)
    sh $zero, %lo(piece_angle)($at)
    lui $at, %hi(step_timers)
    sw $zero, %lo(step_timers)($at)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
    beq $v1, $zero, .L800A0550
     nop
.L800A04B4:
    jal ReadSnowboardButtons
     nop
    jal OpenSnowboardFrame
     nop
    lui $v0, %hi(snowboard_step)
    lw $v0, %lo(snowboard_step)($v0)
    nop
    jalr $v0
     nop
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    lui $a2, %hi(snowboard_packet)
    lw $a2, %lo(snowboard_packet)($a2)
    lui $at, %hi(kept_stack)
    sw $v0, %lo(kept_stack)($at)
    jal DrawSlopeThings
     lui $a0, 0x8018
    lui $a0, %hi(kept_stack)
    lw $a0, %lo(kept_stack)($a0)
    lui $at, %hi(snowboard_packet)
    sw $v0, %lo(snowboard_packet)($at)
    jal SetSp
     nop
    jal CloseSnowboardFrame
     nop
    jal DiscStep
     nop
    lui $v0, %hi(snowboard_frame)
    lhu $v0, %lo(snowboard_frame)($v0)
    lui $v1, %hi(is_game_running)
    lbu $v1, %lo(is_game_running)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(snowboard_frame)
    sh $v0, %lo(snowboard_frame)($at)
    bne $v1, $zero, .L800A04B4
     nop
.L800A0550:
    jal SetDispMask
     ori $a0, $zero, 0x1
    jal ResetSnowboardSound
     nop
    jal ReportCourseTaken
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A057C StepWhiteFadeIn
# WHAT IT DOES: The first step: the empty screen gets white.
# HOW: The timer goes up by 4 a frame and is all three parts of the colour. At 252 the next step follows.
# Entry: nothing. Exit: snowboard_step is StepRaceIntro at the end.
.section .text.StepWhiteFadeIn, "ax", @progbits
.globl StepWhiteFadeIn
StepWhiteFadeIn:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(step_timers)
    addiu $s0, $s0, %lo(step_timers)
    sw $ra, 0x14($sp)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x4
    sw $v0, 0x0($s0)
    lbu $v1, 0x0($s0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    sll $a0, $v1, 16
    sll $v0, $v1, 8
    or $a0, $a0, $v0
    jal FillSnowboardScreen
     or $a0, $a0, $v1
    lw $v0, 0x0($s0)
    nop
    slti $v0, $v0, 0xFC
    bne $v0, $zero, .L800A05E8
     nop
    lui $v0, %hi(StepRaceIntro)
    addiu $v0, $v0, %lo(StepRaceIntro)
    sw $zero, 0x0($s0)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
.L800A05E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A05FC StepRaceIntro
# WHAT IT DOES: The second step: the camera flies to its place behind the rider, who waits at the start.
# HOW: The white fades away in the first 128 frames. For 256 frames the camera's place is worked out from the
#      timer, then it is the fixed one. The race begins after that, once the rider's own step is no longer 16.
# Entry: nothing. Exit: snowboard_step is StepRace and is_race_timed is set at the end.
.section .text.StepRaceIntro, "ax", @progbits
.globl StepRaceIntro
StepRaceIntro:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(step_timers)
    addiu $v0, $v0, %lo(step_timers)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($v0)
    nop
    addiu $s0, $v1, 0x1
    sw $s0, 0x0($v0)
    slti $v0, $s0, 0x80
    beq $v0, $zero, .L800A0640
     sll $v0, $s0, 1
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    ori $a0, $zero, 0x100
    jal ShadeSnowboardScreen
     subu $a0, $a0, $v0
.L800A0640:
    slti $v0, $s0, 0x100
    beq $v0, $zero, .L800A06C4
     sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 5
    sra $v0, $v0, 8
    addiu $v0, $v0, -0x20
    sll $v1, $s0, 11
    sra $v1, $v1, 8
    lui $at, %hi(camera_place)
    sh $v0, %lo(camera_place)($at)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_800BFE92)
    sh $v0, %lo(D_800BFE92)($at)
    sll $v0, $s0, 6
    sra $v0, $v0, 8
    addiu $v0, $v0, 0x40
    lui $at, %hi(D_800BFE9A)
    sh $v0, %lo(D_800BFE9A)($at)
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 5
    sra $v0, $v0, 8
    addiu $v0, $v0, 0x60
    lui $at, %hi(D_800BFE94)
    sh $zero, %lo(D_800BFE94)($at)
    lui $at, %hi(D_800BFE98)
    sh $zero, %lo(D_800BFE98)($at)
    lui $at, %hi(D_800BFE9C)
    sh $v0, %lo(D_800BFE9C)($at)
    j .L800A0714
     nop
.L800A06C4:
    lui $a1, %hi(camera_start_place)
    addiu $a1, $a1, %lo(camera_start_place)
    lui $a0, %hi(camera_place)
    addiu $a0, $a0, %lo(camera_place)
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
.L800A0714:
    lui $s0, %hi(D_800DB1F8)
    addiu $s0, $s0, %lo(D_800DB1F8)
    addu $a0, $s0, $zero
    jal FollowRiderPlace
     addu $a1, $s0, $zero
    jal SetPieceOrigin
     nop
    jal SetCameraBehindRider
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    jal DrawSlope
     ori $a2, $zero, 0x2
    lui $a0, %hi(intro_rider_spot)
    addiu $a0, $a0, %lo(intro_rider_spot)
    lui $a1, 0x1F80
    ori $a2, $zero, 0x1
    lw $v0, 0x0($s0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800FF772)
    sh $v0, %lo(D_800FF772)($at)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800FF774)
    sh $v0, %lo(D_800FF774)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    jal DrawSnowboardSky
     nop
    jal DrawRaceClock
     nop
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L800A080C
     nop
    lui $v0, %hi(step_timers)
    lw $v0, %lo(step_timers)($v0)
    nop
    slti $v0, $v0, 0x101
    bne $v0, $zero, .L800A080C
     ori $v0, $zero, 0x1
    lui $at, %hi(is_race_timed)
    sb $v0, %lo(is_race_timed)($at)
    lui $v0, %hi(StepRace)
    addiu $v0, $v0, %lo(StepRace)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
.L800A080C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A0820 StepRace
# WHAT IT DOES: The step of the race itself.
# HOW: Start stops and starts the race again, with a sound command for each. While it runs, the rider is moved
#      and his place on the slope is looked up; the ground's height under him is worked out from the three corners
#      of his face. Corners in a piece's first row take their height from the row's own ends of the piece before.
#      In the air for more than 8 frames he is laid straight. Then slope, rider, spray, sky, clock and speed are
#      drawn. Behind the finish the camera stops and RunOffStep takes over.
# Entry: nothing. Exit: snowboard_step is RunOffStep at the end of the race.
.section .text.StepRace, "ax", @progbits
.globl StepRace
StepRace:
    addiu $sp, $sp, -0x48
    sw $ra, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal KeepRiderPlace
     sw $s0, 0x38($sp)
    lui $v0, %hi(snowboard_buttons_pressed)
    lw $v0, %lo(snowboard_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A0898
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800A0898
     nop
    lui $v0, %hi(is_race_paused)
    lhu $v0, %lo(is_race_paused)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(is_race_paused)
    sh $v0, %lo(is_race_paused)($at)
    bne $v0, $zero, .L800A0888
     ori $v0, $zero, 0x99
    ori $v0, $zero, 0x98
.L800A0888:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800A0898:
    lui $v0, %hi(is_race_paused)
    lh $v0, %lo(is_race_paused)($v0)
    nop
    sltiu $v0, $v0, 0x1
    lui $at, %hi(is_race_moving)
    sh $v0, %lo(is_race_moving)($at)
    beq $v0, $zero, .L800A0AEC
     nop
    lui $s0, %hi(D_800DB240)
    addiu $s0, $s0, %lo(D_800DB240)
    addu $a2, $s0, $zero
    lui $a0, %hi(piece_in_part)
    lh $a0, %lo(piece_in_part)($a0)
    lui $a1, %hi(face_number)
    lh $a1, %lo(face_number)($a1)
    jal GetFaceUpright
     lui $a3, 0x1F80
    addiu $a0, $s0, -0x6C
    jal AccelerateRider
     lui $a1, 0x1F80
    lui $a1, %hi(kept_rider_place)
    addiu $a1, $a1, %lo(kept_rider_place)
    jal FollowRiderPlace
     addiu $a0, $s0, -0x48
    lui $v0, %hi(course_part_number)
    lh $v0, %lo(course_part_number)($v0)
    lui $v1, %hi(piece_in_part)
    lhu $v1, %lo(piece_in_part)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(part_first_pieces)
    addu $at, $at, $v0
    lhu $v0, %lo(part_first_pieces)($at)
    nop
    addu $v0, $v1, $v0
    lui $at, %hi(piece_in_course)
    sh $v0, %lo(piece_in_course)($at)
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    sll $v1, $v1, 16
    lw $v0, 0x8($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    lui $s1, %hi(course_pieces)
    addiu $s1, $s1, %lo(course_pieces)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal SetPieceOrigin
     addu $s0, $v0, $s1
    lui $a0, %hi(camera_mode)
    lh $a0, %lo(camera_mode)($a0)
    jal FollowSlopePath
     nop
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    nop
    blez $v1, .L800A09D8
     addiu $t3, $s0, 0x8
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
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
    addiu $t3, $v0, 0x158
.L800A09D8:
    addu $t2, $zero, $zero
    addiu $t1, $sp, 0x10
.L800A09E0:
    lui $v0, %hi(face_number)
    lh $v0, %lo(face_number)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    addu $v0, $v0, $t2
    lbu $v1, 0x254($v0)
    nop
    sll $t0, $v1, 3
    addu $v0, $t0, $s0
    lwl $a0, 0xB($v0)
    lwr $a0, 0x8($v0)
    lwl $a1, 0xF($v0)
    lwr $a1, 0xC($v0)
    swl $a0, 0x3($t1)
    swr $a0, 0x0($t1)
    swl $a1, 0x7($t1)
    swr $a1, 0x4($t1)
    slti $v1, $v1, 0x7
    beq $v1, $zero, .L800A0A4C
     addiu $t2, $t2, 0x1
    addu $v0, $t0, $t3
    lhu $v0, 0x2($v0)
    lhu $v1, 0x2($t3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($t1)
.L800A0A4C:
    slti $v0, $t2, 0x3
    bne $v0, $zero, .L800A09E0
     addiu $t1, $t1, 0x8
    lui $a0, %hi(rider_in_piece)
    addiu $a0, $a0, %lo(rider_in_piece)
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x18
    jal HeightOnFace
     addiu $a3, $sp, 0x20
    lui $s0, %hi(D_800DB1EC)
    addiu $s0, $s0, %lo(D_800DB1EC)
    lui $a1, %hi(piece_in_part)
    lh $a1, %lo(piece_in_part)($a1)
    lui $a0, %hi(course_part)
    lw $a0, %lo(course_part)($a0)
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
    lui $v0, %hi(D_800DB1E6)
    lh $v0, %lo(D_800DB1E6)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A0AE4
     addiu $a0, $s0, 0x54
    lui $at, %hi(D_800DB234)
    sh $zero, %lo(D_800DB234)($at)
    lui $at, %hi(D_800DB230)
    sh $zero, %lo(D_800DB230)($at)
    j .L800A0AEC
     nop
.L800A0AE4:
    jal GetSlopeAngles
     addiu $a1, $s0, 0x44
.L800A0AEC:
    lui $s0, %hi(race_rider_spot)
    addiu $s0, $s0, %lo(race_rider_spot)
    lui $s1, %hi(D_800DB1F8)
    addiu $s1, $s1, %lo(D_800DB1F8)
    lw $v0, 0x0($s1)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800DD72E)
    sh $v0, %lo(D_800DD72E)($at)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800DD730)
    sh $v0, %lo(D_800DD730)($at)
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lw $v0, 0x10($v0)
    addu $a0, $zero, $zero
    addu $v0, $v0, $v1
    lbu $a2, 0x0($v0)
    ori $a1, $zero, 0x1
    jal DrawSlope
     addiu $a2, $a2, 0x1
    lui $v0, %hi(is_race_moving)
    lh $v0, %lo(is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A0B9C
     nop
    jal FollowSlopeTilt
     nop
.L800A0B9C:
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, %hi(is_race_moving)
    lh $a2, %lo(is_race_moving)($a2)
    lui $at, %hi(kept_stack)
    sw $v0, %lo(kept_stack)($at)
    jal UpdateRider
     ori $a3, $zero, 0x1
    lui $a0, %hi(kept_stack)
    lw $a0, %lo(kept_stack)($a0)
    jal SetSp
     nop
    lui $v0, %hi(is_race_moving)
    lh $v0, %lo(is_race_moving)($v0)
    nop
    beq $v0, $zero, .L800A0C5C
     nop
    lui $v0, %hi(spray_wait)
    lhu $v0, %lo(spray_wait)($v0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    lui $at, %hi(spray_wait)
    sh $v1, %lo(spray_wait)($at)
    bgez $v0, .L800A0C3C
     nop
    lui $v0, %hi(D_800DB1E6)
    lh $v0, %lo(D_800DB1E6)($v0)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800A0C3C
     nop
    jal AddSnowPuff
     addiu $a0, $s1, -0x24
    ori $v0, $zero, 0x8
    lui $at, %hi(spray_wait)
    sh $v0, %lo(spray_wait)($at)
.L800A0C3C:
    lui $a0, %hi(story_rider)
    addiu $a0, $a0, %lo(story_rider)
    lui $a1, %hi(snowboard_view)
    addiu $a1, $a1, %lo(snowboard_view)
    lui $a3, %hi(is_race_moving)
    lh $a3, %lo(is_race_moving)($a3)
    jal DrawSnowSpray
     lui $a2, 0x1F80
.L800A0C5C:
    jal DrawSnowboardSky
     nop
    jal DrawRaceClock
     nop
    jal CheckRacePoints
     nop
    jal MuffleSlopeMusic
     nop
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A0CC4
     nop
    jal SetLastPieceView
     lui $a0, 0x1F80
    lui $v0, %hi(RunOffStep)
    addiu $v0, $v0, %lo(RunOffStep)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
.L800A0CC4:
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine snobo 800A0CDC RunOffStep
# WHAT IT DOES: The step behind the finish: the rider goes on by himself to the course's last piece.
# HOW: The buttons count for nothing. From face 60 of the last piece on, a rider who stands upright or brakes
#      (steps 1, 17 and 18) starts step 3. Once he is past the end the next step follows.
# Entry: nothing. Exit: snowboard_step is LeapOffStep at the end.
.section .text.RunOffStep, "ax", @progbits
.globl RunOffStep
RunOffStep:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(snowboard_buttons_pressed)
    sw $zero, %lo(snowboard_buttons_pressed)($at)
    lui $at, %hi(snowboard_buttons_held)
    sw $zero, %lo(snowboard_buttons_held)($at)
    jal MoveOnLastSlope
     ori $a1, $zero, 0x1
    lui $v0, %hi(course_part_number)
    lh $v0, %lo(course_part_number)($v0)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(part_last_pieces)
    addu $at, $at, $v0
    lh $v0, %lo(part_last_pieces)($at)
    nop
    bne $v1, $v0, .L800A0DB0
     nop
    lui $v0, %hi(face_number)
    lh $v0, %lo(face_number)($v0)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L800A0D7C
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800DB1E0)
    addiu $a0, $a0, %lo(D_800DB1E0)
    lbu $v1, 0x0($a0)
    nop
    beq $v1, $v0, .L800A0D74
     nop
    beq $v1, $zero, .L800A0D7C
     slti $v0, $v1, 0x13
    beq $v0, $zero, .L800A0D7C
     slti $v0, $v1, 0x11
    bne $v0, $zero, .L800A0D7C
     nop
.L800A0D74:
    ori $v0, $zero, 0x3
    sh $v0, 0x0($a0)
.L800A0D7C:
    lui $v0, %hi(is_past_course)
    lbu $v0, %lo(is_past_course)($v0)
    nop
    beq $v0, $zero, .L800A0DB0
     nop
    lui $v0, %hi(LeapOffStep)
    addiu $v0, $v0, %lo(LeapOffStep)
    lui $at, %hi(D_800FF754)
    sw $zero, %lo(D_800FF754)($at)
    lui $at, %hi(step_timers)
    sw $zero, %lo(step_timers)($at)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
.L800A0DB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A0DC0 LeapOffStep
# WHAT IT DOES: The step in which the rider flies away past the end of the course.
# HOW: He is lifted each frame. In the steps 3 to 6, those of a jump, the jump's button counts as held. After 60
#      frames the screen gets white, by 2 a frame.
# Entry: nothing. Exit: snowboard_step is WhiteToBlackStep at the end.
.section .text.LeapOffStep, "ax", @progbits
.globl LeapOffStep
LeapOffStep:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_800DB20C)
    addiu $v0, $v0, %lo(D_800DB20C)
    sw $ra, 0x10($sp)
    lw $v1, 0x0($v0)
    lui $a0, %hi(D_800DB1E0)
    lbu $a0, %lo(D_800DB1E0)($a0)
    addiu $v1, $v1, -0xC00
    addiu $a0, $a0, -0x3
    sltiu $a0, $a0, 0x4
    beq $a0, $zero, .L800A0E14
     sw $v1, 0x0($v0)
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    lui $at, %hi(snowboard_buttons_pressed)
    sw $zero, %lo(snowboard_buttons_pressed)($at)
    ori $v0, $v0, 0x40
    lui $at, %hi(snowboard_buttons_held)
    sw $v0, %lo(snowboard_buttons_held)($at)
    j .L800A0E28
     ori $a0, $zero, 0x1
.L800A0E14:
    lui $at, %hi(snowboard_buttons_pressed)
    sw $zero, %lo(snowboard_buttons_pressed)($at)
    lui $at, %hi(snowboard_buttons_held)
    sw $zero, %lo(snowboard_buttons_held)($at)
    ori $a0, $zero, 0x1
.L800A0E28:
    jal MoveOnLastSlope
     ori $a1, $zero, 0x1
    lui $v1, %hi(step_timers)
    addiu $v1, $v1, %lo(step_timers)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800A0EA0
     nop
    lui $a0, %hi(D_800FF754)
    lw $a0, %lo(D_800FF754)($a0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    addiu $a0, $a0, 0x2
    lui $at, %hi(D_800FF754)
    sw $a0, %lo(D_800FF754)($at)
    jal ShadeSnowboardScreen
     nop
    lui $v0, %hi(D_800FF754)
    lw $v0, %lo(D_800FF754)($v0)
    nop
    slti $v0, $v0, 0xFC
    bne $v0, $zero, .L800A0EA0
     nop
    lui $v0, %hi(WhiteToBlackStep)
    addiu $v0, $v0, %lo(WhiteToBlackStep)
    lui $at, %hi(snowboard_step)
    sw $v0, %lo(snowboard_step)($at)
.L800A0EA0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A0EB0 WhiteToBlackStep
# WHAT IT DOES: The last step: the white screen gets black.
# HOW: The shade goes down by 4 a frame and is all three parts of the colour. At 0 the game's loop ends.
# Entry: nothing. Exit: is_game_running is 0 at the end.
.section .text.WhiteToBlackStep, "ax", @progbits
.globl WhiteToBlackStep
WhiteToBlackStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800FF754)
    addiu $s0, $s0, %lo(D_800FF754)
    sw $ra, 0x14($sp)
    lw $a0, 0x0($s0)
    lui $a1, %hi(snowboard_order_table)
    lw $a1, %lo(snowboard_order_table)($a1)
    addiu $a0, $a0, -0x4
    sw $a0, 0x0($s0)
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    jal FillSnowboardScreen
     or $a0, $v0, $a0
    lw $v0, 0x0($s0)
    nop
    bgtz $v0, .L800A0F08
     nop
    lui $at, %hi(is_game_running)
    sb $zero, %lo(is_game_running)($at)
.L800A0F08:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A0F1C MoveOnLastSlope
# WHAT IT DOES: One frame of the steps behind the finish: the rider goes on while the camera stands still.
# HOW: As in StepRace, without pause, spray, sky and points. Past the end of the course his place is no longer
#      looked up and the ground lies as deep as can be.
# Entry: whether he moves, whether the slope is drawn. Exit: nothing.
.section .text.MoveOnLastSlope, "ax", @progbits
.globl MoveOnLastSlope
MoveOnLastSlope:
    addiu $sp, $sp, -0x40
    sw $s2, 0x30($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x38($sp)
    sw $s1, 0x2C($sp)
    jal KeepRiderPlace
     sw $s0, 0x28($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(is_race_moving)
    sh $v0, %lo(is_race_moving)($at)
    beq $s2, $zero, .L800A0F84
     nop
    lui $s0, %hi(D_800DB240)
    addiu $s0, $s0, %lo(D_800DB240)
    addu $a2, $s0, $zero
    lui $a0, %hi(piece_in_part)
    lh $a0, %lo(piece_in_part)($a0)
    lui $a1, %hi(face_number)
    lh $a1, %lo(face_number)($a1)
    jal GetFaceUpright
     lui $a3, 0x1F80
    addiu $a0, $s0, -0x6C
    jal AccelerateRider
     lui $a1, 0x1F80
.L800A0F84:
    lui $v0, %hi(is_past_course)
    lbu $v0, %lo(is_past_course)($v0)
    nop
    bne $v0, $zero, .L800A0FE0
     nop
    lui $a0, %hi(D_800DB1F8)
    addiu $a0, $a0, %lo(D_800DB1F8)
    lui $a1, %hi(kept_rider_place)
    addiu $a1, $a1, %lo(kept_rider_place)
    jal FollowRiderPlace
     nop
    lui $v0, %hi(course_part_number)
    lh $v0, %lo(course_part_number)($v0)
    lui $v1, %hi(piece_in_part)
    lhu $v1, %lo(piece_in_part)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(part_first_pieces)
    addu $at, $at, $v0
    lhu $v0, %lo(part_first_pieces)($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(piece_in_course)
    sh $v1, %lo(piece_in_course)($at)
.L800A0FE0:
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lw $v0, 0x8($v0)
    lui $a0, 0x1F80
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    lui $s1, %hi(course_pieces)
    addiu $s1, $s1, %lo(course_pieces)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal AimStillCamera
     addu $s0, $v0, $s1
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    nop
    blez $v1, .L800A1084
     addiu $t3, $s0, 0x8
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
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
    addiu $t3, $v0, 0x158
.L800A1084:
    addu $t2, $zero, $zero
    addiu $t1, $sp, 0x10
.L800A108C:
    lui $v0, %hi(face_number)
    lh $v0, %lo(face_number)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    addu $v0, $v0, $t2
    lbu $v1, 0x254($v0)
    nop
    sll $t0, $v1, 3
    addu $v0, $t0, $s0
    lwl $a0, 0xB($v0)
    lwr $a0, 0x8($v0)
    lwl $a1, 0xF($v0)
    lwr $a1, 0xC($v0)
    swl $a0, 0x3($t1)
    swr $a0, 0x0($t1)
    swl $a1, 0x7($t1)
    swr $a1, 0x4($t1)
    slti $v1, $v1, 0x7
    beq $v1, $zero, .L800A10F8
     addiu $t2, $t2, 0x1
    addu $v0, $t0, $t3
    lhu $v0, 0x2($v0)
    lhu $v1, 0x2($t3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($t1)
.L800A10F8:
    slti $v0, $t2, 0x3
    bne $v0, $zero, .L800A108C
     addiu $t1, $t1, 0x8
    lui $v0, %hi(is_past_course)
    lbu $v0, %lo(is_past_course)($v0)
    nop
    bne $v0, $zero, .L800A1164
     addiu $a1, $sp, 0x10
    lui $a0, %hi(rider_in_piece)
    addiu $a0, $a0, %lo(rider_in_piece)
    addiu $a2, $sp, 0x18
    jal HeightOnFace
     addiu $a3, $sp, 0x20
    lui $a0, %hi(piece_in_part)
    lh $a0, %lo(piece_in_part)($a0)
    lui $a1, %hi(course_part)
    lw $a1, %lo(course_part)($a1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, 0x1C($a1)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    lw $v1, 0x4($v1)
    nop
    addu $v0, $v0, $v1
    j .L800A116C
     sll $v0, $v0, 12
.L800A1164:
    lui $v0, 0x7FFF
    ori $v0, $v0, 0xFFFF
.L800A116C:
    lui $at, %hi(D_800DB1EC)
    sw $v0, %lo(D_800DB1EC)($at)
    beq $s2, $zero, .L800A118C
     nop
    lui $a0, %hi(story_rider)
    addiu $a0, $a0, %lo(story_rider)
    jal LandRider
     nop
.L800A118C:
    lui $a1, %hi(D_800DB1E6)
    addiu $a1, $a1, %lo(D_800DB1E6)
    lh $v0, 0x0($a1)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A11C0
     addiu $a0, $a1, 0x5A
    lui $at, %hi(D_800DB234)
    sh $zero, %lo(D_800DB234)($at)
    lui $at, %hi(D_800DB230)
    sh $zero, %lo(D_800DB230)($at)
    j .L800A11C8
     nop
.L800A11C0:
    jal GetSlopeAngles
     addiu $a1, $a1, 0x4A
.L800A11C8:
    lui $s0, %hi(finish_rider_spot)
    addiu $s0, $s0, %lo(finish_rider_spot)
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800DD736)
    sh $v0, %lo(D_800DD736)($at)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800DD738)
    sh $v0, %lo(D_800DD738)($at)
    beq $s3, $zero, .L800A1268
     ori $a2, $zero, 0x8
    addu $a0, $zero, $zero
    lui $v0, %hi(course_part_number)
    lh $v0, %lo(course_part_number)($v0)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(part_last_pieces)
    addu $at, $at, $v0
    lh $v0, %lo(part_last_pieces)($at)
    ori $a1, $zero, 0x7
    subu $v0, $v0, $v1
    jal DrawSlope
     subu $a1, $a1, $v0
.L800A1268:
    jal FollowSlopeTilt
     nop
    lui $a0, 0x1F80
    jal SetSp
     ori $a0, $a0, 0x3FC
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, %hi(is_race_moving)
    lh $a2, %lo(is_race_moving)($a2)
    lui $at, %hi(kept_stack)
    sw $v0, %lo(kept_stack)($at)
    jal UpdateRider
     addu $a3, $zero, $zero
    lui $a0, %hi(kept_stack)
    lw $a0, %lo(kept_stack)($a0)
    jal SetSp
     nop
    jal DrawRaceClock
     nop
    jal MuffleSlopeMusic
     nop
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine snobo 800A12DC ReportCourseTaken
# WHAT IT DOES: Tells the rest of the game which way the rider took down the mountain.
# HOW: A table gives a number for each part of the course.
# Entry: the part he is on in course_part_number. Exit: the number in saved_snowboard_course_end.
.section .text.ReportCourseTaken, "ax", @progbits
.globl ReportCourseTaken
ReportCourseTaken:
    lui $v0, %hi(course_part_number)
    lh $v0, %lo(course_part_number)($v0)
    lui $at, %hi(course_numbers)
    addu $at, $at, $v0
    lbu $v0, %lo(course_numbers)($at)
    lui $at, %hi(saved_snowboard_course_end)
    sb $v0, %lo(saved_snowboard_course_end)($at)
    jr $ra
     nop
