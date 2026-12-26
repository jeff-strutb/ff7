# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A71F0 CountRidePoints
# WHAT IT DOES: Works out the points of a race.
# HOW: 30 for a race without a mistake, one less for every three. 30 for a time as short as the course asks for, one
#      less for every two seconds more. One for each point from the balloons, up to 40. The time holds a digit in every
#      four bits; its ten minutes are counted as 3600 seconds each.
# Entry: the race's counts. Exit: the four values of saucer_points.
.section .text.CountRidePoints, "ax", @progbits
.globl CountRidePoints
CountRidePoints:
    lui $a0, 0x5555
    lui $v1, %hi(saucer_mistake_count)
    lhu $v1, %lo(saucer_mistake_count)($v1)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    ori $a2, $zero, 0x1E
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $a0, $a2, $v0
    bgez $a0, .L800A7234
     nop
    addu $a0, $zero, $zero
.L800A7234:
    lui $a1, %hi(saucer_race_time)
    lw $a1, %lo(saucer_race_time)($a1)
    lui $at, %hi(saucer_points)
    sh $a0, %lo(saucer_points)($at)
    srl $a0, $a1, 16
    andi $a0, $a0, 0xF
    srl $v1, $a1, 20
    andi $v1, $v1, 0xF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
    srl $v1, $a1, 24
    andi $v1, $v1, 0xF
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    srl $a1, $a1, 28
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $a1
    lui $v1, %hi(saucer_course_number)
    lh $v1, %lo(saucer_course_number)($v1)
    sll $v0, $v0, 4
    sll $v1, $v1, 1
    lui $at, %hi(D_800B8522)
    addu $at, $at, $v1
    lh $v1, %lo(D_800B8522)($at)
    addu $a0, $a0, $v0
    subu $a0, $a0, $v1
    sra $a0, $a0, 1
    subu $a0, $a2, $a0
    slti $v0, $a0, 0x1F
    bne $v0, $zero, .L800A72D0
     nop
    j .L800A72DC
     ori $a0, $zero, 0x1E
.L800A72D0:
    bgez $a0, .L800A72DC
     nop
    addu $a0, $zero, $zero
.L800A72DC:
    lui $v1, %hi(saucer_balloon_points_taken)
    lh $v1, %lo(saucer_balloon_points_taken)($v1)
    lui $at, %hi(D_80105362)
    sh $a0, %lo(D_80105362)($at)
    slti $v0, $v1, 0x29
    bne $v0, $zero, .L800A72FC
     nop
    ori $v1, $zero, 0x28
.L800A72FC:
    lui $v0, %hi(saucer_points)
    lhu $v0, %lo(saucer_points)($v0)
    lui $at, %hi(D_80105364)
    sh $v1, %lo(D_80105364)($at)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_80105366)
    sh $v0, %lo(D_80105366)($at)
    jr $ra
     nop

# @routine snobo2 800A7324 MeasureFinishStride
# WHAT IT DOES: Works out the race's time to less than a frame.
# HOW: The rider's place before his last step and the one behind it are both turned into the piece of the finish. How
#      much of the step lay before the finish is the share of a frame that is added to the time one frame ago. The last
#      digit is not exact and is set to 0.
# Entry: the rider's two places, the time one frame ago in saucer_race_time_before. Exit: the time in saucer_race_time.
.section .text.MeasureFinishStride, "ax", @progbits
.globl MeasureFinishStride
MeasureFinishStride:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x14
    lui $a0, 0x1F80
    ori $a0, $a0, 0x14
    sw $s2, 0x20($sp)
    lui $s2, %hi(saucer_course_pieces)
    addiu $s2, $s2, %lo(saucer_course_pieces)
    lui $v0, %hi(saucer_course_part_number)
    lhu $v0, %lo(saucer_course_part_number)($v0)
    lui $a2, %hi(saucer_piece_in_part)
    lhu $a2, %lo(saucer_piece_in_part)($a2)
    lui $t0, %hi(saucer_course_part)
    lw $t0, %lo(saucer_course_part)($t0)
    lui $v1, %hi(D_80106B2C)
    lw $v1, %lo(D_80106B2C)($v1)
    lui $a1, 0x1F80
    sw $s1, 0x1C($sp)
    lui $s1, %hi(sin_cos_rows)
    addiu $s1, $s1, %lo(sin_cos_rows)
    sw $ra, 0x28($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(D_1F800000)
    sh $v0, %lo(D_1F800000)($at)
    lui $v0, %hi(saucer_kept_rider_place)
    lw $v0, %lo(saucer_kept_rider_place)($v0)
    sra $v1, $v1, 12
    lui $at, %hi(D_1F800002)
    sh $a2, %lo(D_1F800002)($at)
    sll $a2, $a2, 16
    lui $at, %hi(D_1F800010)
    sw $t0, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F800048)
    sw $v1, %lo(D_1F800048)($at)
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lw $v0, 0x8($t0)
    sra $a2, $a2, 16
    addu $v0, $v0, $a2
    lbu $v1, 0x0($v0)
    ori $a1, $a1, 0x34
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    lw $v0, 0x18($t0)
    sll $a3, $a2, 1
    addu $v0, $a3, $v0
    lh $v0, 0x0($v0)
    ori $s0, $zero, 0x1000
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    addu $a3, $a3, $a2
    lui $at, %hi(D_1F800016)
    sh $zero, %lo(D_1F800016)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s0, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001E)
    sh $zero, %lo(D_1F80001E)($at)
    lui $at, %hi(D_1F800022)
    sh $zero, %lo(D_1F800022)($at)
    sh $v0, 0x0($s3)
    lui $at, %hi(D_1F800018)
    sh $v1, %lo(D_1F800018)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(D_1F800020)
    sh $v1, %lo(D_1F800020)($at)
    lui $at, %hi(D_1F800024)
    sh $v0, %lo(D_1F800024)($at)
    lw $v0, 0x1C($t0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lui $v0, %hi(D_1F800040)
    lhu $v0, %lo(D_1F800040)($v0)
    lhu $v1, 0x0($a3)
    lui $a2, 0x1F80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800034)
    sh $v0, %lo(D_1F800034)($at)
    lui $v0, %hi(D_1F800048)
    lhu $v0, %lo(D_1F800048)($v0)
    lhu $v1, 0x8($a3)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800038)
    sh $v0, %lo(D_1F800038)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x34
    lui $v0, %hi(D_1F800038)
    lh $v0, %lo(D_1F800038)($v0)
    lui $v1, %hi(D_800DDE50)
    lw $v1, %lo(D_800DDE50)($v1)
    lui $t0, %hi(D_1F800010)
    lw $t0, %lo(D_1F800010)($t0)
    lui $a2, %hi(D_1F800002)
    lh $a2, %lo(D_1F800002)($a2)
    lui $a0, 0x1F80
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    sra $v1, $v1, 12
    lui $at, %hi(D_1F800048)
    sw $v1, %lo(D_1F800048)($at)
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lw $v0, 0x8($t0)
    ori $a0, $a0, 0x14
    addu $v0, $v0, $a2
    lbu $v1, 0x0($v0)
    lui $a1, 0x1F80
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    lw $v0, 0x18($t0)
    sll $a3, $a2, 1
    addu $v0, $a3, $v0
    lh $v0, 0x0($v0)
    ori $a1, $a1, 0x34
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    addu $a3, $a3, $a2
    lui $at, %hi(D_1F800016)
    sh $zero, %lo(D_1F800016)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s0, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001E)
    sh $zero, %lo(D_1F80001E)($at)
    lui $at, %hi(D_1F800022)
    sh $zero, %lo(D_1F800022)($at)
    sh $v0, 0x0($s3)
    lui $at, %hi(D_1F800018)
    sh $v1, %lo(D_1F800018)($at)
    subu $v1, $zero, $v1
    lui $at, %hi(D_1F800020)
    sh $v1, %lo(D_1F800020)($at)
    lui $at, %hi(D_1F800024)
    sh $v0, %lo(D_1F800024)($at)
    lw $v0, 0x1C($t0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lui $v0, %hi(D_1F800040)
    lhu $v0, %lo(D_1F800040)($v0)
    lhu $v1, 0x0($a3)
    lui $a2, 0x1F80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800034)
    sh $v0, %lo(D_1F800034)($at)
    lui $v0, %hi(D_1F800048)
    lhu $v0, %lo(D_1F800048)($v0)
    lhu $v1, 0x8($a3)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800038)
    sh $v0, %lo(D_1F800038)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x34
    lui $v0, %hi(D_1F800038)
    lh $v0, %lo(D_1F800038)($v0)
    lui $v1, %hi(D_1F800064)
    lw $v1, %lo(D_1F800064)($v1)
    lui $at, %hi(D_1F800068)
    sw $v0, %lo(D_1F800068)($at)
    subu $v0, $v1, $v0
    bgez $v0, .L800A7630
     nop
    subu $v0, $zero, $v0
.L800A7630:
    lui $at, %hi(D_1F80006C)
    sw $v0, %lo(D_1F80006C)($at)
    beq $v0, $zero, .L800A76B8
     sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A7664
     nop
    break 7
.L800A7664:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A767C
     lui $at, 0x8000
    bne $a0, $at, .L800A767C
     nop
    break 6
.L800A767C:
    mflo $a0
    jal ConvertToDecimal
     andi $a0, $a0, 0xFFFF
    lui $a1, %hi(saucer_race_time_before)
    lw $a1, %lo(saucer_race_time_before)($a1)
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(D_1F800064)
    sw $v0, %lo(D_1F800064)($at)
    lui $a2, %hi(D_1F800064)
    lhu $a2, %lo(D_1F800064)($a2)
    jal AdvanceSaucerClock
     addiu $a0, $sp, 0x10
    lw $v0, 0x10($sp)
    lui $at, %hi(saucer_race_time)
    sw $v0, %lo(saucer_race_time)($at)
.L800A76B8:
    lui $v0, %hi(saucer_race_time)
    addiu $v0, $v0, %lo(saucer_race_time)
    lw $v1, 0x0($v0)
    addiu $a0, $zero, -0x10
    and $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine snobo2 800A76F0 ChooseResultPicture
# WHAT IT DOES: Chooses the picture that tells how good the ride was.
# HOW: By the points: 100, 70 and 30 are the borders. Against the clock the course has a list of times instead. In the
#      Japanese release 100 points on the third course have a picture of their own.
# Entry: the points in saucer_points, or the time and the course. Exit: the picture's number, 8 to 11 with points (to 12
#        in the Japanese release), or the place in the list of times.
.section .text.ChooseResultPicture, "ax", @progbits
.globl ChooseResultPicture
ChooseResultPicture:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800A775C
     nop
    lui $a1, %hi(D_80105366)
    lh $a1, %lo(D_80105366)($a1)
    nop
    sltiu $v0, $a1, 0x64
    bne $v0, $zero, .L800A7738
     ori $v1, $zero, 0x3
    lui $a0, %hi(saucer_course_number)
    lh $a0, %lo(saucer_course_number)($a0)
    nop
    bne $a0, $v1, .L800A77B4
     ori $v0, $zero, 0x9
    j .L800A77B4
     ori $v0, $zero, 0xC
.L800A7738:
    sltiu $v0, $a1, 0x46
    bne $v0, $zero, .L800A774C
     sltiu $v1, $a1, 0x1E
    j .L800A77B4
     ori $v0, $zero, 0xA
.L800A774C:
    bne $v1, $zero, .L800A77B4
     ori $v0, $zero, 0x8
    j .L800A77B4
     ori $v0, $zero, 0xB
.L800A775C:
    lui $a0, %hi(D_800B8508)
    addiu $a0, $a0, %lo(D_800B8508)
    lui $v1, %hi(saucer_course_number)
    lh $v1, %lo(saucer_course_number)($v1)
    lui $a1, %hi(saucer_race_time)
    lw $a1, %lo(saucer_race_time)($a1)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v1, $v0, $a0
    lw $v0, 0x0($v1)
    nop
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L800A77B0
     addu $a0, $zero, $zero
.L800A7798:
    addiu $v1, $v1, 0x4
    lw $v0, 0x0($v1)
    nop
    sltu $v0, $a1, $v0
    beq $v0, $zero, .L800A7798
     addiu $a0, $a0, 0x1
.L800A77B0:
    addu $v0, $a0, $zero
.L800A77B4:
    jr $ra
     nop

# @routine snobo2 800A77BC RestartRideStep
# WHAT IT DOES: The step that begins the race again, behind the white screen.
# HOW: Sets the sound back and starts the music, puts the rider on the first piece of the first part in his step 16,
#      and fills the picture with white. The next step is the one in which the white fades and the camera flies in.
# Entry: nothing. Exit: saucer_step is ShowStartStep.
.section .text.RestartRideStep, "ax", @progbits
.globl RestartRideStep
RestartRideStep:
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
    lui $a0, 0xFF
    lui $a1, %hi(saucer_order_table)
    lw $a1, %lo(saucer_order_table)($a1)
    jal FillSnowboardScreen
     ori $a0, $a0, 0xFFFF
    lui $v0, %hi(ShowStartStep)
    addiu $v0, $v0, %lo(ShowStartStep)
    lui $at, %hi(saucer_step)
    sw $v0, %lo(saucer_step)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
