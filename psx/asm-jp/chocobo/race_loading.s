# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A1630 ReadRaceSettings
# WHAT IT DOES: sets the race's globals to where they stand before the first frame.
# HOW: takes the class, the rider and whether the player takes part from the entry record. A second pad with 0xF0 held
#      down can choose the rider.
# Entry: nothing. Exit: nothing. The course has to be in memory for its two values to be right.
.section .text.ReadRaceSettings, "ax", @progbits
.globl ReadRaceSettings
ReadRaceSettings:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $fp, 0x18($sp)
    addu $fp, $sp, $zero
    lui $v0, 0x8011
    lui $at, %hi(race_course)
    sw $v0, %lo(race_course)($at)
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x0($v0)
    lui $at, %hi(course_length)
    sw $v1, %lo(course_length)($at)
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x8($v0)
    lui $at, %hi(course_segments)
    sw $v1, %lo(course_segments)($at)
    lui $at, %hi(second_place_taken)
    sw $zero, %lo(second_place_taken)($at)
    addiu $v0, $zero, 0xFF
    lui $at, %hi(screen_darkness)
    sw $v0, %lo(screen_darkness)($at)
    addiu $v0, $zero, -0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
    lui $v0, %hi(savedVars)
    lbu $v0, %lo(savedVars)($v0)
    lui $v1, %hi(savedVarsHigh)
    lbu $v1, %lo(savedVarsHigh)($v1)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 8
    addu $v0, $v0, $v1
    slti $v1, $v0, 0x3E8
    bne $v1, $zero, .L800A16D4
     nop
    addiu $v0, $zero, -0x1
    j .L800A16D8
     nop
.L800A16D4:
    addu $v0, $zero, $zero
.L800A16D8:
    lui $at, %hi(has_enough_gp)
    sw $v0, %lo(has_enough_gp)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(camera_view_begins_anew)
    sw $v0, %lo(camera_view_begins_anew)($at)
    jal PadReadBoth
     nop
    srl $v1, $v0, 16
    sw $v1, 0x10($fp)
    lw $v1, 0x10($fp)
    nop
    andi $v0, $v1, 0xF0
    addiu $v1, $zero, 0xF0
    bne $v0, $v1, .L800A1754
     nop
    lw $v1, 0x10($fp)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800A1734
     nop
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_8009CADE)
    sb $v0, %lo(D_8009CADE)($at)
.L800A1734:
    lw $v1, 0x10($fp)
    nop
    andi $v0, $v1, 0x2
    beq $v0, $zero, .L800A1754
     nop
    addiu $v0, $zero, 0x2
    lui $at, %hi(D_8009CADE)
    sb $v0, %lo(D_8009CADE)($at)
.L800A1754:
    lui $v0, %hi(D_8009CAE0)
    lbu $v0, %lo(D_8009CAE0)($v0)
    nop
    beq $v0, $zero, .L800A1774
     nop
    addiu $v0, $zero, 0xFF
    lui $at, %hi(D_8009CAE1)
    sb $v0, %lo(D_8009CAE1)($at)
.L800A1774:
    lui $v1, %hi(race_class)
    lw $v1, %lo(race_class)($v1)
    nop
    addiu $v0, $v1, 0x3
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    lui $at, %hi(animation_divisor)
    sw $v0, %lo(animation_divisor)($at)
    lui $v0, %hi(D_8009CAEF)
    lbu $v0, %lo(D_8009CAEF)($v0)
    lui $at, %hi(race_class)
    sw $v0, %lo(race_class)($at)
    lui $at, %hi(race_frames)
    sw $zero, %lo(race_frames)($at)
    lui $at, %hi(course_record)
    sw $zero, %lo(course_record)($at)
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(race_unread_flag)
    sw $v0, %lo(race_unread_flag)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(course_camera_racer)
    sw $v0, %lo(course_camera_racer)($at)
    lui $v0, %hi(D_8009CAE1)
    lbu $v0, %lo(D_8009CAE1)($v0)
    nop
    beq $v0, $zero, .L800A17FC
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(player_takes_part)
    sw $v0, %lo(player_takes_part)($at)
    j .L800A1804
     nop
.L800A17FC:
    lui $at, %hi(player_takes_part)
    sw $zero, %lo(player_takes_part)($at)
.L800A1804:
    lui $at, %hi(frames_since_start)
    sw $zero, %lo(frames_since_start)($at)
    lui $at, %hi(standing_racer_frames)
    sw $zero, %lo(standing_racer_frames)($at)
    lui $at, %hi(race_has_started)
    sw $zero, %lo(race_has_started)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(camera_seat_number)
    sw $v0, %lo(camera_seat_number)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(copied_racer)
    sw $v0, %lo(copied_racer)($at)
    lui $at, %hi(spurt_has_begun)
    sw $zero, %lo(spurt_has_begun)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(winning_racer)
    sw $v0, %lo(winning_racer)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(D_800B7FBC)
    sh $v0, %lo(D_800B7FBC)($at)
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    addu $sp, $fp, $zero
    lw $ra, 0x1C($sp)
    lw $fp, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine chocobo 800A1874 StopRaceSounds
# WHAT IT DOES: silences the sounds a race can leave behind.
# HOW: one command puts a sound back to its middle, four more set volumes 0xA0 to 0xA3 to full.
# Entry: nothing. Exit: nothing.
.section .text.StopRaceSounds, "ax", @progbits
.globl StopRaceSounds
StopRaceSounds:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $fp, 0x10($sp)
    addu $fp, $sp, $zero
    addiu $v0, $zero, 0x23
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_fifth_value)
    sw $zero, %lo(sound_fifth_value)($at)
    lui $at, %hi(sound_fourth_value)
    sw $zero, %lo(sound_fourth_value)($at)
    lui $at, %hi(sound_third_value)
    sw $zero, %lo(sound_third_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA2
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA3
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addu $sp, $fp, $zero
    lw $ra, 0x14($sp)
    lw $fp, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine chocobo 800A195C LoadRace
# WHAT IT DOES: loads a race and gets the screen ready for it.
# HOW: clears the race's globals, sets up both pictures, loads the files and fills in the polygons that stay the same in
#      every frame: a mark for each racer, the panel, the bar, the sign and the sky.
# Entry: nothing. Exit: nothing.
.section .text.LoadRace, "ax", @progbits
.globl LoadRace
LoadRace:
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    addu $fp, $sp, $zero
    addiu $v0, $fp, 0x20
    lui $v1, %hi(D_800A0018)
    addiu $v1, $v1, %lo(D_800A0018)
    lwl $t0, 0x3($v1)
    lwr $t0, 0x0($v1)
    lwl $t1, 0x7($v1)
    lwr $t1, 0x4($v1)
    swl $t0, 0x3($v0)
    swr $t0, 0x0($v0)
    swl $t1, 0x7($v0)
    swr $t1, 0x4($v0)
    lui $v0, %hi(race_cleared_start)
    addiu $v0, $v0, %lo(race_cleared_start)
    sw $v0, 0x28($fp)
.L800A19A4:
    lw $v0, 0x28($fp)
    lui $v1, %hi(race_cleared_end)
    addiu $v1, $v1, %lo(race_cleared_end)
    bne $v0, $v1, .L800A19C0
     nop
    j .L800A19DC
     nop
.L800A19C0:
    lw $v0, 0x28($fp)
    nop
    addiu $v1, $v0, 0x4
    sw $v1, 0x28($fp)
    sw $zero, 0x0($v0)
    j .L800A19A4
     nop
.L800A19DC:
    addiu $a0, $zero, 0xA0
    addiu $a1, $zero, 0x78
    jal SetGeomOffset
     nop
    addiu $a0, $zero, 0x10E
    jal SetGeomScreen
     nop
    addiu $a0, $zero, 0x1
    jal SetDispMask
     nop
    addiu $v0, $zero, 0xE8
    sw $v0, 0x10($sp)
    lui $a0, %hi(D_800D6E34)
    addiu $a0, $a0, %lo(D_800D6E34)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addiu $a3, $zero, 0x140
    jal SetDefDrawEnv
     nop
    addiu $v0, $zero, 0xE8
    sw $v0, 0x10($sp)
    lui $a0, %hi(D_800F5914)
    addiu $a0, $a0, %lo(D_800F5914)
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0xF0
    addiu $a3, $zero, 0x140
    jal SetDefDrawEnv
     nop
    addu $a0, $zero, $zero
    addiu $a1, $zero, 0x1
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    jal GetTPage
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_800D6E48)
    sh $v1, %lo(D_800D6E48)($at)
    lui $at, %hi(D_800F5928)
    sh $v1, %lo(D_800F5928)($at)
    lui $at, %hi(D_800D6E4C)
    sb $zero, %lo(D_800D6E4C)($at)
    lui $at, %hi(D_800F592C)
    sb $zero, %lo(D_800F592C)($at)
    addiu $v0, $zero, 0xE8
    sw $v0, 0x10($sp)
    lui $a0, %hi(D_800D6E90)
    addiu $a0, $a0, %lo(D_800D6E90)
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0xF0
    addiu $a3, $zero, 0x140
    jal SetDefDispEnv
     nop
    addiu $v0, $zero, 0xE8
    sw $v0, 0x10($sp)
    lui $a0, %hi(D_800F5970)
    addiu $a0, $a0, %lo(D_800F5970)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addiu $a3, $zero, 0x140
    jal SetDefDispEnv
     nop
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_800F592B)
    sb $v0, %lo(D_800F592B)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_800D6E4B)
    sb $v0, %lo(D_800D6E4B)($at)
    lui $a0, %hi(race_frame_buffers)
    addiu $a0, $a0, %lo(race_frame_buffers)
    addiu $a1, $zero, 0x1000
    jal ClearOTagR
     nop
    lui $a0, %hi(D_800D6EA4)
    addiu $a0, $a0, %lo(D_800D6EA4)
    addiu $a1, $zero, 0x1000
    jal ClearOTagR
     nop
    lui $a0, %hi(D_800D4BAC)
    addiu $a0, $a0, %lo(D_800D4BAC)
    addiu $a1, $zero, 0x4
    jal ClearOTag
     nop
    lui $a0, %hi(D_800F368C)
    addiu $a0, $a0, %lo(D_800F368C)
    addiu $a1, $zero, 0x4
    jal ClearOTag
     nop
    addiu $v0, $fp, 0x20
    addu $a0, $v0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    jal ClearImage
     nop
    addiu $a0, $zero, 0x40
    addiu $a1, $zero, 0x40
    addiu $a2, $zero, 0x40
    jal SetBackColor
     nop
    addiu $a0, $zero, 0x1
    jal SetDispMask
     nop
    lui $a0, %hi(D_800D6E90)
    addiu $a0, $a0, %lo(D_800D6E90)
    jal PutDispEnv
     nop
    lui $a0, %hi(D_800F5914)
    addiu $a0, $a0, %lo(D_800F5914)
    jal PutDrawEnv
     nop
    addiu $a0, $zero, -0x1
    jal VSync
     nop
    addu $a0, $v0, $zero
    jal func_80042BF0
     nop
    jal ReadRaceSettings
     nop
    lui $at, %hi(race_unread_vector)
    sh $zero, %lo(race_unread_vector)($at)
    lui $at, %hi(D_800F5996)
    sh $zero, %lo(D_800F5996)($at)
    lui $at, %hi(D_800F5998)
    sh $zero, %lo(D_800F5998)($at)
    jal LoadRaceMusic
     nop
    lui $v0, %hi(D_8009CADF)
    lbu $v0, %lo(D_8009CADF)($v0)
    lui $v1, %hi(D_8009CAEF)
    lbu $v1, %lo(D_8009CAEF)($v1)
    addu $a0, $v0, $zero
    addu $a1, $v1, $zero
    jal LoadRaceCourse
     nop
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x38($v0)
    lui $v0, %hi(race_camera)
    addiu $v0, $v0, %lo(race_camera)
    lwl $t0, 0x3($v1)
    lwr $t0, 0x0($v1)
    lwl $t1, 0x7($v1)
    lwr $t1, 0x4($v1)
    lwl $t2, 0xB($v1)
    lwr $t2, 0x8($v1)
    lwl $t3, 0xF($v1)
    lwr $t3, 0xC($v1)
    swl $t0, 0x3($v0)
    swr $t0, 0x0($v0)
    swl $t1, 0x7($v0)
    swr $t1, 0x4($v0)
    swl $t2, 0xB($v0)
    swr $t2, 0x8($v0)
    swl $t3, 0xF($v0)
    swr $t3, 0xC($v0)
    lwl $t0, 0x13($v1)
    lwr $t0, 0x10($v1)
    nop
    swl $t0, 0x13($v0)
    swr $t0, 0x10($v0)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A1C80
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(race_camera)
    sb $v0, %lo(race_camera)($at)
.L800A1C80:
    addiu $v0, $zero, -0x1
    lui $at, %hi(race_camera)
    sb $v0, %lo(race_camera)($at)
    sw $zero, 0x18($fp)
.L800A1C90:
    lw $v0, 0x18($fp)
    nop
    slti $v1, $v0, 0x6
    bne $v1, $zero, .L800A1CAC
     nop
    j .L800A1EF0
     nop
.L800A1CAC:
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800D4A74)
    addiu $v1, $v1, %lo(D_800D4A74)
    addu $v0, $v0, $v1
    addu $a0, $v0, $zero
    jal SetPolyF4
     nop
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800F3554)
    addiu $v1, $v1, %lo(D_800F3554)
    addu $v0, $v0, $v1
    addu $a0, $v0, $zero
    jal SetPolyF4
     nop
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800D4A74)
    addiu $v1, $v1, %lo(D_800D4A74)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x2
    beq $v1, $zero, .L800A1D50
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1D54
     nop
.L800A1D50:
    addu $v1, $zero, $zero
.L800A1D54:
    sb $v1, 0x4($v0)
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800D4A74)
    addiu $v1, $v1, %lo(D_800D4A74)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x4
    beq $v1, $zero, .L800A1D9C
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1DA0
     nop
.L800A1D9C:
    addu $v1, $zero, $zero
.L800A1DA0:
    sb $v1, 0x5($v0)
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800D4A74)
    addiu $v1, $v1, %lo(D_800D4A74)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x1
    beq $v1, $zero, .L800A1DE8
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1DEC
     nop
.L800A1DE8:
    addu $v1, $zero, $zero
.L800A1DEC:
    sb $v1, 0x6($v0)
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800F3554)
    addiu $v1, $v1, %lo(D_800F3554)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x2
    beq $v1, $zero, .L800A1E34
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1E38
     nop
.L800A1E34:
    addu $v1, $zero, $zero
.L800A1E38:
    sb $v1, 0x4($v0)
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800F3554)
    addiu $v1, $v1, %lo(D_800F3554)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x4
    beq $v1, $zero, .L800A1E80
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1E84
     nop
.L800A1E80:
    addu $v1, $zero, $zero
.L800A1E84:
    sb $v1, 0x5($v0)
    lw $v0, 0x18($fp)
    nop
    addu $a0, $v0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    lui $v1, %hi(D_800F3554)
    addiu $v1, $v1, %lo(D_800F3554)
    addu $v0, $v0, $v1
    lw $a0, 0x18($fp)
    nop
    andi $v1, $a0, 0x1
    beq $v1, $zero, .L800A1ECC
     nop
    addiu $v1, $zero, 0xFF
    j .L800A1ED0
     nop
.L800A1ECC:
    addu $v1, $zero, $zero
.L800A1ED0:
    sb $v1, 0x6($v0)
    lw $v1, 0x18($fp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sw $v1, 0x18($fp)
    j .L800A1C90
     nop
.L800A1EF0:
    lui $at, %hi(D_800D6722)
    sh $zero, %lo(D_800D6722)($at)
    lui $at, %hi(D_800D671E)
    sh $zero, %lo(D_800D671E)($at)
    lui $at, %hi(D_800D6724)
    sh $zero, %lo(D_800D6724)($at)
    lui $at, %hi(D_800D671C)
    sh $zero, %lo(D_800D671C)($at)
    addiu $v0, $zero, 0x140
    lui $at, %hi(D_800D6728)
    sh $v0, %lo(D_800D6728)($at)
    addiu $v0, $zero, 0x140
    lui $at, %hi(D_800D6720)
    sh $v0, %lo(D_800D6720)($at)
    addiu $v0, $zero, 0xE8
    lui $at, %hi(D_800D672A)
    sh $v0, %lo(D_800D672A)($at)
    addiu $v0, $zero, 0xE8
    lui $at, %hi(D_800D6726)
    sh $v0, %lo(D_800D6726)($at)
    lui $a0, %hi(D_800D6714)
    addiu $a0, $a0, %lo(D_800D6714)
    jal SetPolyF4
     nop
    lui $a0, %hi(D_800D6714)
    addiu $a0, $a0, %lo(D_800D6714)
    addiu $a1, $zero, 0x1
    jal SetSemiTrans
     nop
    lui $v0, %hi(D_800F51F4)
    addiu $v0, $v0, %lo(D_800F51F4)
    lui $v1, %hi(D_800D6714)
    addiu $v1, $v1, %lo(D_800D6714)
    lw $t0, 0x0($v1)
    lw $t1, 0x4($v1)
    lw $t2, 0x8($v1)
    lw $t3, 0xC($v1)
    sw $t0, 0x0($v0)
    sw $t1, 0x4($v0)
    sw $t2, 0x8($v0)
    sw $t3, 0xC($v0)
    lw $t0, 0x10($v1)
    lw $t1, 0x14($v1)
    sw $t0, 0x10($v0)
    sw $t1, 0x14($v0)
    lui $v0, %hi(D_800D4B04)
    addiu $v0, $v0, %lo(D_800D4B04)
    lui $v1, %hi(race_panel_packet)
    addiu $v1, $v1, %lo(race_panel_packet)
    addu $a0, $v0, $zero
    addu $a1, $v1, $zero
    addiu $a2, $zero, 0x28
    jal memcpy
     nop
    lui $a0, %hi(D_800D4B04)
    addiu $a0, $a0, %lo(D_800D4B04)
    jal SetPolyFT4
     nop
    lui $a0, %hi(D_800D4B04)
    addiu $a0, $a0, %lo(D_800D4B04)
    addiu $a1, $zero, 0x1
    jal SetSemiTrans
     nop
    addiu $a0, $zero, 0x240
    addiu $a1, $zero, 0x80
    jal GetClut
     nop
    lui $at, %hi(D_800D4B12)
    sh $v0, %lo(D_800D4B12)($at)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x180
    addu $a3, $zero, $zero
    jal GetTPage
     nop
    lui $at, %hi(D_800D4B1A)
    sh $v0, %lo(D_800D4B1A)($at)
    lui $v0, %hi(D_800F35E4)
    addiu $v0, $v0, %lo(D_800F35E4)
    lui $v1, %hi(D_800D4B04)
    addiu $v1, $v1, %lo(D_800D4B04)
    addu $a0, $v0, $zero
    addu $a1, $v1, $zero
    addiu $a2, $zero, 0x28
    jal memcpy
     nop
    lui $v0, %hi(D_800D4B84)
    addiu $v0, $v0, %lo(D_800D4B84)
    lui $v1, %hi(race_sign_packet)
    addiu $v1, $v1, %lo(race_sign_packet)
    addu $a0, $v0, $zero
    addu $a1, $v1, $zero
    addiu $a2, $zero, 0x28
    jal memcpy
     nop
    lui $a0, %hi(D_800D4B84)
    addiu $a0, $a0, %lo(D_800D4B84)
    jal SetPolyFT4
     nop
    lui $a0, %hi(D_800D4B84)
    addiu $a0, $a0, %lo(D_800D4B84)
    addiu $a1, $zero, 0x1
    jal SetSemiTrans
     nop
    addiu $a0, $zero, 0x240
    addiu $a1, $zero, 0x81
    jal GetClut
     nop
    lui $at, %hi(D_800D4B92)
    sh $v0, %lo(D_800D4B92)($at)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x180
    addu $a3, $zero, $zero
    jal GetTPage
     nop
    lui $at, %hi(D_800D4B9A)
    sh $v0, %lo(D_800D4B9A)($at)
    lui $v0, %hi(D_800F3664)
    addiu $v0, $v0, %lo(D_800F3664)
    lui $v1, %hi(D_800D4B84)
    addiu $v1, $v1, %lo(D_800D4B84)
    addu $a0, $v0, $zero
    addu $a1, $v1, $zero
    addiu $a2, $zero, 0x28
    jal memcpy
     nop
    lui $a0, %hi(D_800D4B44)
    addiu $a0, $a0, %lo(D_800D4B44)
    jal SetPolyF4
     nop
    addiu $v0, $zero, 0x19
    lui $at, %hi(D_800D4B54)
    sh $v0, %lo(D_800D4B54)($at)
    addiu $v0, $zero, 0x19
    lui $at, %hi(D_800D4B4C)
    sh $v0, %lo(D_800D4B4C)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(D_800D4B58)
    sh $v0, %lo(D_800D4B58)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(D_800D4B50)
    sh $v0, %lo(D_800D4B50)($at)
    addiu $v0, $zero, 0xD1
    lui $at, %hi(D_800D4B5A)
    sh $v0, %lo(D_800D4B5A)($at)
    addiu $v0, $zero, 0xD1
    lui $at, %hi(D_800D4B56)
    sh $v0, %lo(D_800D4B56)($at)
    lui $v0, %hi(D_800F3624)
    addiu $v0, $v0, %lo(D_800F3624)
    lui $v1, %hi(D_800D4B44)
    addiu $v1, $v1, %lo(D_800D4B44)
    lw $t0, 0x0($v1)
    lw $t1, 0x4($v1)
    lw $t2, 0x8($v1)
    lw $t3, 0xC($v1)
    sw $t0, 0x0($v0)
    sw $t1, 0x4($v0)
    sw $t2, 0x8($v0)
    sw $t3, 0xC($v0)
    lw $t0, 0x10($v1)
    lw $t1, 0x14($v1)
    sw $t0, 0x10($v0)
    sw $t1, 0x14($v0)
    lui $v0, %hi(D_8009CADF)
    lbu $v0, %lo(D_8009CADF)($v0)
    lui $a0, %hi(race_models)
    lw $a0, %lo(race_models)($a0)
    addu $a1, $v0, $zero
    jal ColourRaceModels
     nop
    jal LoadRaceStandingsPalettes
     nop
    addu $sp, $fp, $zero
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine chocobo 800A21C0 ColourRaceModels
# WHAT IT DOES: builds the polygons of all models of a race and gives the chocobos their colours.
# HOW: models 0 to 5 are the chocobos. The rival's is black, the player's has the colour of the entry record, the others
#      take theirs from a table; each is tinted for both pictures. Models 6 to 11 are riders the entry chooses among, 12 to
#      15 the riders of racers 2 to 5, the rest belongs to the course. Standing models with the flag for it are made
#      see-through at the end.
# Entry: the list of models and the number of the course. Exit: nothing.
.section .text.ColourRaceModels, "ax", @progbits
.globl ColourRaceModels
ColourRaceModels:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $fp, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    addu $fp, $sp, $zero
    sw $a0, 0x30($fp)
    sw $a1, 0x34($fp)
    lw $v0, 0x34($fp)
    nop
    beq $v0, $zero, .L800A220C
     nop
    lui $v0, 0x801A
    ori $v0, $v0, 0xE000
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    j .L800A221C
     nop
.L800A220C:
    lui $v0, 0x801A
    ori $v0, $v0, 0xE800
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
.L800A221C:
    addiu $v0, $zero, 0x3
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_1F800200)
    sw $v0, %lo(D_1F800200)($at)
    addu $s0, $zero, $zero
.L800A2238:
    sltiu $v0, $s0, 0x6
    bne $v0, $zero, .L800A224C
     nop
    j .L800A2A34
     nop
.L800A224C:
    addu $v1, $s0, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $s0
    sll $v1, $v0, 3
    addu $v1, $v1, $s0
    sll $v0, $v1, 2
    lui $at, %hi(D_800B7FBA)
    addu $at, $at, $v0
    sh $s0, %lo(D_800B7FBA)($at)
    lw $v0, 0x30($fp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 3
    addu $v1, $v1, $s0
    sll $a0, $v1, 2
    lw $v0, 0x4($v0)
    nop
    addu $s1, $a0, $v0
    addiu $v0, $zero, 0x280
    sh $v0, 0x16($s1)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $a2, $s0, $zero
    jal ModelMemoryGive
     nop
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    lui $v0, %hi(D_8009CAEE)
    lbu $v0, %lo(D_8009CAEE)($v0)
    nop
    beq $v0, $zero, .L800A240C
     nop
    addiu $v0, $zero, 0x1
    bne $s0, $v0, .L800A240C
     nop
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $v1, $zero, 0x9C
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x1
    addiu $v1, $zero, 0xFF
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x2
    addiu $v1, $zero, 0x9C
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x3
    addiu $v1, $zero, 0xFF
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x4
    addiu $v1, $zero, 0x9C
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x5
    addiu $v1, $zero, 0xFF
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x6
    addiu $v1, $zero, 0x1
    sb $v1, 0x0($v0)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
    addiu $v0, $zero, 0x1
    lui $at, %hi(picture_number)
    sb $v0, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
    addu $v1, $s0, $zero
    sll $v0, $v1, 2
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $a1, %hi(race_colours)
    addiu $a1, $a1, %lo(race_colours)
    addu $v1, $a0, $a1
    addu $a0, $s0, $zero
    sll $a1, $a0, 2
    lui $a2, %hi(race_colours)
    addiu $a2, $a2, %lo(race_colours)
    addu $a0, $a1, $a2
    addiu $a1, $zero, 0x40
    sb $a1, 0x2($a0)
    addiu $a0, $zero, 0x40
    sb $a0, 0x1($v1)
    addiu $v1, $zero, 0x40
    lui $at, %hi(race_colours)
    addu $at, $at, $v0
    sb $v1, %lo(race_colours)($at)
    j .L800A2A28
     nop
.L800A240C:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A2768
     nop
    bne $s0, $zero, .L800A2768
     nop
    lui $v0, %hi(D_8009CAE9)
    lbu $v0, %lo(D_8009CAE9)($v0)
    nop
    sw $v0, 0x10($fp)
    addu $v0, $s0, $zero
    sll $v1, $v0, 2
    lui $a0, %hi(race_colours)
    addiu $a0, $a0, %lo(race_colours)
    addu $v0, $v1, $a0
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $a0, %hi(player_colours)
    addiu $a0, $a0, %lo(player_colours)
    addu $v1, $v1, $a0
    lwl $a3, 0x3($v1)
    lwr $a3, 0x0($v1)
    nop
    swl $a3, 0x3($v0)
    swr $a3, 0x0($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(player_colours)
    addu $at, $at, $v1
    lbu $a0, %lo(player_colours)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x1
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(player_colours)
    addu $at, $at, $v1
    lb $a0, %lo(player_colours)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x2
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C29)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800B1C29)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x3
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C29)
    addu $at, $at, $v1
    lb $a0, %lo(D_800B1C29)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x4
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C2A)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800B1C2A)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x5
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C2A)
    addu $at, $at, $v1
    lb $a0, %lo(D_800B1C2A)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x6
    addiu $v1, $zero, 0x1
    sb $v1, 0x0($v0)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(player_colours_second)
    addu $at, $at, $v1
    lbu $a0, %lo(player_colours_second)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x1
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(player_colours_second)
    addu $at, $at, $v1
    lb $a0, %lo(player_colours_second)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x2
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C3D)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800B1C3D)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x3
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C3D)
    addu $at, $at, $v1
    lb $a0, %lo(D_800B1C3D)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x4
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C3E)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800B1C3E)($at)
    nop
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x5
    lw $v1, 0x10($fp)
    nop
    addu $a0, $v1, $zero
    sll $v1, $a0, 2
    lui $at, %hi(D_800B1C3E)
    addu $at, $at, $v1
    lb $a0, %lo(D_800B1C3E)($at)
    nop
    sra $v1, $a0, 8
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x6
    addiu $v1, $zero, 0x1
    sb $v1, 0x0($v0)
    addiu $v0, $zero, 0x1
    lui $at, %hi(picture_number)
    sb $v0, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
    j .L800A2A28
     nop
.L800A2768:
    addu $v0, $s0, $zero
    sll $v1, $v0, 2
    lui $a0, %hi(race_colours)
    addiu $a0, $a0, %lo(race_colours)
    addu $v0, $v1, $a0
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $a1, %hi(racer_colours)
    addiu $a1, $a1, %lo(racer_colours)
    addu $v1, $a0, $a1
    lwl $a3, 0x3($v1)
    lwr $a3, 0x0($v1)
    nop
    swl $a3, 0x3($v0)
    swr $a3, 0x0($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(racer_colours)
    addu $at, $at, $a0
    lbu $v1, %lo(racer_colours)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(racer_colours)
    addu $at, $at, $a0
    lb $v1, %lo(racer_colours)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x2
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C11)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800B1C11)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x3
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C11)
    addu $at, $at, $a0
    lb $v1, %lo(D_800B1C11)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x4
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C12)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800B1C12)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x5
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C12)
    addu $at, $at, $a0
    lb $v1, %lo(D_800B1C12)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x6
    addiu $v1, $zero, 0x1
    sb $v1, 0x0($v0)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(racer_colours)
    addu $at, $at, $a0
    lbu $v1, %lo(racer_colours)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(racer_colours)
    addu $at, $at, $a0
    lb $v1, %lo(racer_colours)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x2
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C11)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800B1C11)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x3
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C11)
    addu $at, $at, $a0
    lb $v1, %lo(D_800B1C11)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x4
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C12)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800B1C12)($at)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x5
    addu $v1, $s0, $zero
    sll $a0, $v1, 2
    lui $at, %hi(D_800B1C12)
    addu $at, $at, $a0
    lb $v1, %lo(D_800B1C12)($at)
    nop
    sra $a0, $v1, 8
    sb $a0, 0x0($v0)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    nop
    addiu $v0, $v1, 0x6
    addiu $v1, $zero, 0x1
    sb $v1, 0x0($v0)
    addiu $v0, $zero, 0x1
    lui $at, %hi(picture_number)
    sb $v0, %lo(picture_number)($at)
    addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    jal ModelTint
     nop
.L800A2A28:
    addiu $s0, $s0, 0x1
    j .L800A2238
     nop
.L800A2A34:
    addiu $s2, $zero, 0x6
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A2A9C
     nop
    lui $v0, %hi(D_8009CADE)
    lbu $v0, %lo(D_8009CADE)($v0)
    nop
    addiu $v1, $v0, 0x6
    lui $at, %hi(D_800B7FB8)
    sh $v1, %lo(D_800B7FB8)($at)
    lw $v0, 0x30($fp)
    lui $v1, %hi(D_8009CADE)
    lbu $v1, %lo(D_8009CADE)($v1)
    nop
    addu $a1, $v1, $zero
    sll $a0, $a1, 3
    addu $a0, $a0, $v1
    sll $v1, $a0, 2
    addiu $a0, $v1, 0xD8
    lw $v0, 0x4($v0)
    nop
    addu $s1, $a0, $v0
    j .L800A2ABC
     nop
.L800A2A9C:
    addiu $v0, $zero, 0xA
    lui $at, %hi(D_800B7FB8)
    sh $v0, %lo(D_800B7FB8)($at)
    lw $v0, 0x30($fp)
    nop
    lw $v1, 0x4($v0)
    nop
    addiu $s1, $v1, 0x168
.L800A2ABC:
    addiu $v0, $zero, 0x280
    sh $v0, 0x16($s1)
    addu $v0, $s2, $zero
    addiu $s2, $s2, 0x1
    addu $a0, $s1, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $a2, $v0, $zero
    jal ModelMemoryGive
     nop
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    lui $v0, %hi(D_8009CAEE)
    lbu $v0, %lo(D_8009CAEE)($v0)
    nop
    beq $v0, $zero, .L800A2B28
     nop
    addiu $v0, $zero, 0x9
    lui $at, %hi(D_800B805C)
    sh $v0, %lo(D_800B805C)($at)
    lw $v0, 0x30($fp)
    nop
    lw $v1, 0x4($v0)
    nop
    addiu $s1, $v1, 0x144
    j .L800A2B48
     nop
.L800A2B28:
    addiu $v0, $zero, 0xB
    lui $at, %hi(D_800B805C)
    sh $v0, %lo(D_800B805C)($at)
    lw $v0, 0x30($fp)
    nop
    lw $v1, 0x4($v0)
    nop
    addiu $s1, $v1, 0x18C
.L800A2B48:
    addiu $v0, $zero, 0x280
    sh $v0, 0x16($s1)
    addu $v0, $s2, $zero
    addiu $s2, $s2, 0x1
    addu $a0, $s1, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $a2, $v0, $zero
    jal ModelMemoryGive
     nop
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    addiu $s0, $zero, 0xC
.L800A2B7C:
    sltiu $v0, $s0, 0x10
    bne $v0, $zero, .L800A2B90
     nop
    j .L800A2C14
     nop
.L800A2B90:
    addiu $v0, $s0, -0xA
    addu $a0, $v0, $zero
    sll $v1, $a0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 3
    addu $a0, $a0, $v0
    sll $v0, $a0, 2
    lui $at, %hi(D_800B7FB8)
    addu $at, $at, $v0
    sh $s0, %lo(D_800B7FB8)($at)
    lw $v0, 0x30($fp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 3
    addu $v1, $v1, $s0
    sll $a0, $v1, 2
    lw $v0, 0x4($v0)
    nop
    addu $s1, $a0, $v0
    addiu $v0, $zero, 0x280
    sh $v0, 0x16($s1)
    addu $v0, $s2, $zero
    addiu $s2, $s2, 0x1
    addu $a0, $s1, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $a2, $v0, $zero
    jal ModelMemoryGive
     nop
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    addiu $s0, $s0, 0x1
    j .L800A2B7C
     nop
.L800A2C14:
    nop
    addiu $s0, $zero, 0x10
.L800A2C1C:
    lw $v0, 0x30($fp)
    nop
    lbu $v1, 0x0($v0)
    nop
    sltu $v0, $s0, $v1
    bne $v0, $zero, .L800A2C40
     nop
    j .L800A2C9C
     nop
.L800A2C40:
    lw $v0, 0x30($fp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 3
    addu $v1, $v1, $s0
    sll $a0, $v1, 2
    lw $v0, 0x4($v0)
    nop
    addu $s1, $a0, $v0
    addiu $v0, $zero, 0x280
    sh $v0, 0x16($s1)
    addu $v0, $s2, $zero
    addiu $s2, $s2, 0x1
    addu $a0, $s1, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $a2, $v0, $zero
    jal ModelMemoryGive
     nop
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    addiu $s0, $s0, 0x1
    j .L800A2C1C
     nop
.L800A2C9C:
    nop
    addu $s0, $zero, $zero
.L800A2CA4:
    lw $v0, 0x30($fp)
    nop
    lbu $v1, 0x0($v0)
    nop
    sltu $v0, $s0, $v1
    bne $v0, $zero, .L800A2CC8
     nop
    j .L800A2D08
     nop
.L800A2CC8:
    lw $v0, 0x30($fp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 3
    addu $v1, $v1, $s0
    sll $a0, $v1, 2
    lw $v0, 0x4($v0)
    nop
    addu $s1, $a0, $v0
    addiu $v0, $zero, 0xC0
    sb $v0, 0x5($s1)
    sw $zero, 0xC($s1)
    addiu $v0, $zero, 0x80
    sb $v0, 0x7($s1)
    addiu $s0, $s0, 0x1
    j .L800A2CA4
     nop
.L800A2D08:
    nop
    addu $s0, $zero, $zero
.L800A2D10:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x3C($v0)
    nop
    sltu $v0, $s0, $v1
    bne $v0, $zero, .L800A2D38
     nop
    j .L800A2DFC
     nop
.L800A2D38:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    addu $v1, $s0, $zero
    sll $a0, $v1, 4
    lw $v1, 0x40($v0)
    nop
    addu $v0, $a0, $v1
    lhu $v1, 0x6($v0)
    nop
    andi $v0, $v1, 0x1
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    bne $v0, $zero, .L800A2D78
     nop
    j .L800A2DF0
     nop
.L800A2D78:
    lw $v0, 0x30($fp)
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    addu $a0, $s0, $zero
    sll $a1, $a0, 4
    lw $v1, 0x40($v1)
    nop
    addu $a0, $a1, $v1
    lbu $v1, 0xF($a0)
    nop
    addu $a1, $v1, $zero
    sll $a0, $a1, 3
    addu $a0, $a0, $v1
    sll $v1, $a0, 2
    lw $v0, 0x4($v0)
    nop
    addu $s1, $v1, $v0
    lhu $v0, 0x18($s1)
    lw $v1, 0x1C($s1)
    nop
    addu $v0, $v1, $v0
    sw $v0, 0x10($fp)
    addiu $v0, $zero, 0xFF
    lui $at, %hi(D_1F800200)
    sb $v0, %lo(D_1F800200)($at)
    addu $a0, $s1, $zero
    lui $a1, 0x1F80
    ori $a1, $a1, 0x200
    jal ModelSeeThroughSet
     nop
.L800A2DF0:
    addiu $s0, $s0, 0x1
    j .L800A2D10
     nop
.L800A2DFC:
    addu $sp, $fp, $zero
    lw $ra, 0x28($sp)
    lw $fp, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine chocobo 800A2E20 LoadRaceCourse
# WHAT IT DOES: loads the files of a course from the disc.
# HOW: the course's pictures, the models, the pictures for the class of the race and the course itself. The pictures go
#      through the memory at 80110000 into the video memory, so the course has to come last.
# Entry: the number of the course and the class of the race. Exit: nothing.
.section .text.LoadRaceCourse, "ax", @progbits
.globl LoadRaceCourse
LoadRaceCourse:
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $fp, 0x28($sp)
    addu $fp, $sp, $zero
    sw $a0, 0x30($fp)
    sw $a1, 0x34($fp)
    addiu $v0, $fp, 0x18
    lui $v1, %hi(D_800A0020)
    addiu $v1, $v1, %lo(D_800A0020)
    lwl $t0, 0x3($v1)
    lwr $t0, 0x0($v1)
    lwl $t1, 0x7($v1)
    lwr $t1, 0x4($v1)
    swl $t0, 0x3($v0)
    swr $t0, 0x0($v0)
    swl $t1, 0x7($v0)
    swr $t1, 0x4($v0)
    addiu $v0, $fp, 0x20
    lui $v1, %hi(D_800A0028)
    addiu $v1, $v1, %lo(D_800A0028)
    lwl $t0, 0x3($v1)
    lwr $t0, 0x0($v1)
    lwl $t1, 0x7($v1)
    lwr $t1, 0x4($v1)
    swl $t0, 0x3($v0)
    swr $t0, 0x0($v0)
    swl $t1, 0x7($v0)
    swr $t1, 0x4($v0)
    lw $v0, 0x30($fp)
    nop
    beq $v0, $zero, .L800A2EC0
     nop
    addiu $a0, $zero, 0x3C8
    lui $a1, 0x2
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A2ED8
     nop
.L800A2EC0:
    addiu $a0, $zero, 0x333
    lui $a1, 0x2
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A2ED8:
    nop
.L800A2EDC:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2EF4
     nop
    j .L800A2EFC
     nop
.L800A2EF4:
    j .L800A2EDC
     nop
.L800A2EFC:
    addiu $v0, $fp, 0x18
    addu $a0, $v0, $zero
    lui $a1, 0x8011
    jal LoadImage
     nop
    addu $a0, $zero, $zero
    jal DrawSync
     nop
    lw $v0, 0x30($fp)
    nop
    beq $v0, $zero, .L800A2F50
     nop
    addiu $a0, $zero, 0x3F8
    lui $a1, 0x1
    ori $a1, $a1, 0xE000
    lui $a2, 0x8019
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A2F6C
     nop
.L800A2F50:
    addiu $a0, $zero, 0x3D5
    lui $a1, 0x1
    ori $a1, $a1, 0xE800
    lui $a2, 0x8019
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A2F6C:
    nop
.L800A2F70:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2F88
     nop
    j .L800A2F90
     nop
.L800A2F88:
    j .L800A2F70
     nop
.L800A2F90:
    lw $v0, 0x34($fp)
    addiu $v1, $zero, 0x1
    beq $v0, $v1, .L800A2FFC
     nop
    slti $v1, $v0, 0x2
    beq $v1, $zero, .L800A2FBC
     nop
    beq $v0, $zero, .L800A2FDC
     nop
    j .L800A305C
     nop
.L800A2FBC:
    addiu $v1, $zero, 0x2
    beq $v0, $v1, .L800A301C
     nop
    addiu $v1, $zero, 0x3
    beq $v0, $v1, .L800A303C
     nop
    j .L800A305C
     nop
.L800A2FDC:
    addiu $a0, $zero, 0x460
    lui $a1, 0x3
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A305C
     nop
.L800A2FFC:
    addiu $a0, $zero, 0x43A
    lui $a1, 0x3
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A305C
     nop
.L800A301C:
    addiu $a0, $zero, 0x41E
    lui $a1, 0x3
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A305C
     nop
.L800A303C:
    addiu $a0, $zero, 0x4A3
    lui $a1, 0x3
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A305C
     nop
.L800A305C:
    nop
.L800A3060:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A3078
     nop
    j .L800A3080
     nop
.L800A3078:
    j .L800A3060
     nop
.L800A3080:
    addiu $v0, $fp, 0x20
    addu $a0, $v0, $zero
    lui $a1, 0x8011
    jal LoadImage
     nop
    addu $a0, $zero, $zero
    jal DrawSync
     nop
    lw $v0, 0x30($fp)
    nop
    beq $v0, $zero, .L800A30D4
     nop
    addiu $a0, $zero, 0x345
    lui $a1, 0x6
    ori $a1, $a1, 0xA000
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
    j .L800A30F0
     nop
.L800A30D4:
    addiu $a0, $zero, 0x29A
    lui $a1, 0x7
    ori $a1, $a1, 0xD000
    lui $a2, 0x8011
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A30F0:
    nop
.L800A30F4:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A310C
     nop
    j .L800A3114
     nop
.L800A310C:
    j .L800A30F4
     nop
.L800A3114:
    addu $sp, $fp, $zero
    lw $ra, 0x2C($sp)
    lw $fp, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine chocobo 800A312C LoadRaceMusic
# WHAT IT DOES: loads the four pieces of music of a race from the disc.
# HOW: one after the other, each time waiting for the disc.
# Entry: nothing. Exit: nothing.
.section .text.LoadRaceMusic, "ax", @progbits
.globl LoadRaceMusic
LoadRaceMusic:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $fp, 0x10($sp)
    addu $fp, $sp, $zero
    addiu $a0, $zero, 0x4D0
    addiu $a1, $zero, 0x1000
    lui $a2, %hi(race_song)
    addiu $a2, $a2, %lo(race_song)
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A3158:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A3170
     nop
    j .L800A3178
     nop
.L800A3170:
    j .L800A3158
     nop
.L800A3178:
    addiu $a0, $zero, 0x4D1
    addiu $a1, $zero, 0x1000
    lui $a2, %hi(betting_song)
    addiu $a2, $a2, %lo(betting_song)
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A3194:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A31AC
     nop
    j .L800A31B4
     nop
.L800A31AC:
    j .L800A3194
     nop
.L800A31B4:
    addiu $a0, $zero, 0x4CF
    addiu $a1, $zero, 0x800
    lui $a2, %hi(race_won_song)
    addiu $a2, $a2, %lo(race_won_song)
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A31D0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A31E8
     nop
    j .L800A31F0
     nop
.L800A31E8:
    j .L800A31D0
     nop
.L800A31F0:
    addiu $a0, $zero, 0x4CE
    addiu $a1, $zero, 0x800
    lui $a2, %hi(race_lost_song)
    addiu $a2, $a2, %lo(race_lost_song)
    addu $a3, $zero, $zero
    jal DiscReadPacked
     nop
.L800A320C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A3224
     nop
    j .L800A322C
     nop
.L800A3224:
    j .L800A320C
     nop
.L800A322C:
    addu $sp, $fp, $zero
    lw $ra, 0x14($sp)
    lw $fp, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
