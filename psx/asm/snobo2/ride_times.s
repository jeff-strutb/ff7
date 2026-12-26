# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A20A0 ReadSnowboardTimes
# WHAT IT DOES: Takes the best times and points of the three courses over from the saved game.
# HOW: Each best time becomes the first of its course's five; the four others are empty.
# Entry: saved_saucer_snowboard_scores. Exit: saucer_best_times, saucer_best_points and saucer_ranked_times.
.section .text.ReadSnowboardTimes, "ax", @progbits
.globl ReadSnowboardTimes
ReadSnowboardTimes:
    addu $t0, $zero, $zero
    addiu $t6, $zero, -0x100
    lui $t5, 0xFFFF
    ori $t5, $t5, 0xFF
    lui $t4, 0xFF00
    ori $t4, $t4, 0xFFFF
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t1, %hi(saucer_best_times)
    addiu $t1, $t1, %lo(saucer_best_times)
    lui $t2, %hi(saved_saucer_snowboard_scores)
    addiu $t2, $t2, %lo(saved_saucer_snowboard_scores)
    addu $a3, $t2, $zero
.L800A20D4:
    and $a2, $a2, $t6
    lbu $a1, 0x0($a3)
    lbu $v0, 0x1($a3)
    lbu $v1, 0x2($a3)
    lbu $a0, 0x3($a3)
    addiu $a3, $a3, 0x4
    or $a2, $a2, $a1
    and $a2, $a2, $t5
    sll $v0, $v0, 8
    or $a2, $a2, $v0
    and $a2, $a2, $t4
    sll $v1, $v1, 16
    or $a2, $a2, $v1
    and $a2, $a2, $t3
    sll $a0, $a0, 24
    or $a2, $a2, $a0
    addu $v0, $t0, $t2
    sw $a2, 0x0($t1)
    lbu $v0, 0xC($v0)
    lui $at, %hi(saucer_best_points)
    addu $at, $at, $t0
    sb $v0, %lo(saucer_best_points)($at)
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x3
    bne $v0, $zero, .L800A20D4
     addiu $t1, $t1, 0x4
    addu $a1, $zero, $zero
    lui $a2, %hi(saucer_best_times)
    addiu $a2, $a2, %lo(saucer_best_times)
.L800A2148:
    ori $a0, $zero, 0x1
    lw $v0, 0x0($a2)
    addiu $v1, $a1, 0x4
    lui $at, %hi(saucer_ranked_times)
    addu $at, $at, $a1
    sw $v0, %lo(saucer_ranked_times)($at)
.L800A2160:
    lui $at, %hi(saucer_ranked_times)
    addu $at, $at, $v1
    sw $zero, %lo(saucer_ranked_times)($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800A2160
     addiu $v1, $v1, 0x4
    addiu $a1, $a1, 0x14
    slti $v0, $a1, 0x3C
    bne $v0, $zero, .L800A2148
     addiu $a2, $a2, 0x4
    jr $ra
     nop

# @routine snobo2 800A2194 WriteSnowboardTimes
# WHAT IT DOES: Writes the best times and points of the three courses into the saved game.
# HOW: For each course the four bytes of the time, the lowest first, and one byte for the points.
# Entry: saucer_best_times and saucer_best_points. Exit: saved_saucer_snowboard_scores.
.section .text.WriteSnowboardTimes, "ax", @progbits
.globl WriteSnowboardTimes
WriteSnowboardTimes:
    addu $a1, $zero, $zero
    lui $a3, %hi(saved_saucer_snowboard_scores)
    addiu $a3, $a3, %lo(saved_saucer_snowboard_scores)
    addu $a0, $a3, $zero
    lui $a2, %hi(saucer_best_times)
    addiu $a2, $a2, %lo(saucer_best_times)
.L800A21AC:
    lw $v1, 0x0($a2)
    addiu $a2, $a2, 0x4
    srl $v0, $v1, 8
    sb $v0, 0x1($a0)
    srl $v0, $v1, 16
    sb $v1, 0x0($a0)
    srl $v1, $v1, 24
    sb $v0, 0x2($a0)
    sb $v1, 0x3($a0)
    addu $v1, $a1, $a3
    lui $at, %hi(saucer_best_points)
    addu $at, $at, $a1
    lbu $v0, %lo(saucer_best_points)($at)
    addiu $a1, $a1, 0x1
    sb $v0, 0xC($v1)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A21AC
     addiu $a0, $a0, 0x4
    jr $ra
     nop

# @routine snobo2 800A21FC KeepBestScore
# WHAT IT DOES: Keeps the race's time and points if they are the best ones of the course.
# HOW: The two are looked at one by one, so they may come from different rides. A time counts when it is shorter or
#      when there was none yet, points when they are more.
# Entry: the course in saucer_course_number. Exit: saucer_best_times and saucer_best_points.
.section .text.KeepBestScore, "ax", @progbits
.globl KeepBestScore
KeepBestScore:
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    nop
    addiu $a0, $v0, -0x1
    sll $a1, $a0, 2
    lui $at, %hi(saucer_best_times)
    addu $at, $at, $a1
    lw $v1, %lo(saucer_best_times)($at)
    nop
    beq $v1, $zero, .L800A2240
     nop
    lui $v0, %hi(saucer_race_time)
    lw $v0, %lo(saucer_race_time)($v0)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A2254
     nop
.L800A2240:
    lui $v0, %hi(saucer_race_time)
    lw $v0, %lo(saucer_race_time)($v0)
    lui $at, %hi(saucer_best_times)
    addu $at, $at, $a1
    sw $v0, %lo(saucer_best_times)($at)
.L800A2254:
    lui $a1, %hi(D_80105396)
    addiu $a1, $a1, %lo(D_80105396)
    lui $at, %hi(saucer_best_points)
    addu $at, $at, $a0
    lbu $v0, %lo(saucer_best_points)($at)
    lh $v1, 0x0($a1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A228C
     nop
    lbu $v0, 0x0($a1)
    lui $at, %hi(saucer_best_points)
    addu $at, $at, $a0
    sb $v0, %lo(saucer_best_points)($at)
.L800A228C:
    jr $ra
     nop

# @routine snobo2 800A2294 EnterRaceTime
# WHAT IT DOES: Puts the race's time among the five best ones of the course.
# HOW: Looks for the first one that is empty or worse, and moves it and those behind it down by one. A first place is
#      also the course's best time.
# Entry: the course in saucer_course_number. Exit: the place, 0 to 4, or 5 when the time is not among them.
.section .text.EnterRaceTime, "ax", @progbits
.globl EnterRaceTime
EnterRaceTime:
    addu $a2, $zero, $zero
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    lui $a3, %hi(saucer_race_time)
    lw $a3, %lo(saucer_race_time)($a3)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_best_points)
    addiu $v0, $v0, %lo(saucer_best_points)
    addu $v1, $v1, $v0
    addu $a0, $v1, $zero
.L800A22C4:
    lw $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800A22EC
     sltu $v0, $a3, $v0
    bne $v0, $zero, .L800A22F0
     slti $v0, $a2, 0x5
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x5
    bne $v0, $zero, .L800A22C4
     addiu $a0, $a0, 0x4
.L800A22EC:
    slti $v0, $a2, 0x5
.L800A22F0:
    beq $v0, $zero, .L800A2354
     nop
    ori $a1, $zero, 0x3
    slt $v0, $a1, $a2
    bne $v0, $zero, .L800A2328
     sll $v0, $a2, 2
    addiu $a0, $v1, 0xC
.L800A230C:
    lw $v0, 0x0($a0)
    addiu $a1, $a1, -0x1
    sw $v0, 0x4($a0)
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A230C
     addiu $a0, $a0, -0x4
    sll $v0, $a2, 2
.L800A2328:
    addu $v0, $v0, $v1
    bne $a2, $zero, .L800A2354
     sw $a3, 0x0($v0)
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    nop
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 2
    lui $at, %hi(saucer_best_times)
    addu $at, $at, $v0
    sw $a3, %lo(saucer_best_times)($at)
.L800A2354:
    jr $ra
     addu $v0, $a2, $zero

# @routine snobo2 800A2664 GetRiderPlace
# WHAT IT DOES: Counts the race's time on and draws the clock and the speed.
# HOW: The clock runs only in the race and not in the pause; the time one frame ago is kept for the finish. The speed
#      shown is renewed in every other frame.
# Entry: nothing. Exit: saucer_race_time, saucer_race_time_before and saucer_shown_speed.
.section .text.GetRiderPlace, "ax", @progbits
.globl GetRiderPlace
GetRiderPlace:
    lui $v0, %hi(saucer_is_race_moving)
    lh $v0, %lo(saucer_is_race_moving)($v0)
    addiu $sp, $sp, -0x20
    beq $v0, $zero, .L800A2708
     sw $ra, 0x18($sp)
    lui $v0, %hi(saucer_is_race_timed)
    lbu $v0, %lo(saucer_is_race_timed)($v0)
    nop
    beq $v0, $zero, .L800A26B0
     addiu $a0, $sp, 0x10
    lui $a1, %hi(saucer_race_time)
    lw $a1, %lo(saucer_race_time)($a1)
    lui $at, %hi(saucer_race_time_before)
    sw $a1, %lo(saucer_race_time_before)($at)
    jal AdvanceSaucerClock
     ori $a2, $zero, 0x167
    lw $v0, 0x10($sp)
    lui $at, %hi(saucer_race_time)
    sw $v0, %lo(saucer_race_time)($at)
.L800A26B0:
    lui $v0, %hi(saucer_frame)
    lhu $v0, %lo(saucer_frame)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A270C
     addiu $a1, $zero, -0x98
    lui $v0, %hi(D_800DDE78)
    lh $v0, %lo(D_800DDE78)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    bgez $v0, .L800A26F4
     nop
    addiu $v0, $v0, 0x7FF
.L800A26F4:
    srl $a0, $v0, 11
    jal ConvertToDecimal
     andi $a0, $a0, 0xFFFF
    lui $at, %hi(saucer_shown_speed)
    sh $v0, %lo(saucer_shown_speed)($at)
.L800A2708:
    addiu $a1, $zero, -0x98
.L800A270C:
    lui $a0, %hi(saucer_race_time)
    lw $a0, %lo(saucer_race_time)($a0)
    jal DrawSaucerRaceClock
     addiu $a2, $zero, -0x60
    ori $a1, $zero, 0x32
    lui $a0, %hi(saucer_shown_speed)
    lhu $a0, %lo(saucer_shown_speed)($a0)
    jal DrawRiderSpeed
     addiu $a2, $zero, -0x60
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A2740 TellSaucerRideSpeed
# WHAT IT DOES: Tells the sound driver the speed of the ride, with command 208, in every 16th frame.
# HOW: The frame counter tells which frame it is. The value given is the speed divided by 32.
# Entry: nothing. Exit: nothing.
.section .text.TellSaucerRideSpeed, "ax", @progbits
.globl TellSaucerRideSpeed
TellSaucerRideSpeed:
    lui $v0, %hi(saucer_frame)
    lhu $v0, %lo(saucer_frame)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0xF
    bne $v0, $zero, .L800A2784
     sw $ra, 0x10($sp)
    lui $v0, %hi(D_800DDE78)
    lhu $v0, %lo(D_800DDE78)($v0)
    ori $v1, $zero, 0xD0
    lui $at, %hi(sound_command)
    sh $v1, %lo(sound_command)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 21
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A2784:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
