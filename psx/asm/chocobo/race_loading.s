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
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80110000)
    sw $ra, 0x10($sp)
    lui $at, %hi(race_course)
    sw $v1, %lo(race_course)($at)
    lw $v1, %lo(D_80110000)($v1)
    lui $a0, %hi(D_80110008)
    lw $a0, %lo(D_80110008)($a0)
    addiu $v0, $zero, 0xFF
    lui $at, %hi(screen_darkness)
    sw $v0, %lo(screen_darkness)($at)
    addiu $v0, $zero, -0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(camera_view_begins_anew)
    sw $v0, %lo(camera_view_begins_anew)($at)
    lui $v0, %hi(savedVars)
    lbu $v0, %lo(savedVars)($v0)
    lui $at, %hi(course_length)
    sw $v1, %lo(course_length)($at)
    lui $v1, %hi(savedVarsHigh)
    lbu $v1, %lo(savedVarsHigh)($v1)
    lui $at, %hi(second_place_taken)
    sw $zero, %lo(second_place_taken)($at)
    lui $at, %hi(course_segments)
    sw $a0, %lo(course_segments)($at)
    sll $v1, $v1, 8
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x3E8
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $at, %hi(has_enough_gp)
    sw $v0, %lo(has_enough_gp)($at)
    jal PadReadBoth
     nop
    srl $a0, $v0, 16
    andi $v1, $a0, 0xF0
    addiu $v0, $zero, 0xF0
    bne $v1, $v0, .L800A16F8
     andi $v0, $a0, 0x8
    beq $v0, $zero, .L800A16E4
     addiu $v0, $zero, 0x1
    lui $at, %hi(D_8009D48E)
    sb $v0, %lo(D_8009D48E)($at)
.L800A16E4:
    andi $v0, $a0, 0x2
    beq $v0, $zero, .L800A16F8
     addiu $v0, $zero, 0x2
    lui $at, %hi(D_8009D48E)
    sb $v0, %lo(D_8009D48E)($at)
.L800A16F8:
    lui $v0, %hi(D_8009D490)
    lbu $v0, %lo(D_8009D490)($v0)
    nop
    beq $v0, $zero, .L800A1714
     addiu $v0, $zero, 0xFF
    lui $at, %hi(D_8009D491)
    sb $v0, %lo(D_8009D491)($at)
.L800A1714:
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    lui $v1, %hi(D_8009D49F)
    lbu $v1, %lo(D_8009D49F)($v1)
    lui $a0, %hi(D_8009D491)
    lbu $a0, %lo(D_8009D491)($a0)
    addiu $a1, $zero, -0x1
    lui $at, %hi(race_frames)
    sw $zero, %lo(race_frames)($at)
    lui $at, %hi(course_record)
    sw $zero, %lo(course_record)($at)
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    lui $at, %hi(race_unread_flag)
    sw $a1, %lo(race_unread_flag)($at)
    lui $at, %hi(course_camera_racer)
    sw $a1, %lo(course_camera_racer)($at)
    addiu $v0, $v0, 0x3
    sll $v0, $v0, 1
    lui $at, %hi(animation_divisor)
    sw $v0, %lo(animation_divisor)($at)
    lui $at, %hi(race_class)
    sw $v1, %lo(race_class)($at)
    beq $a0, $zero, .L800A1788
     addiu $v0, $zero, 0x1
    lui $at, %hi(player_takes_part)
    sw $a1, %lo(player_takes_part)($at)
    j .L800A1790
     nop
.L800A1788:
    lui $at, %hi(player_takes_part)
    sw $zero, %lo(player_takes_part)($at)
.L800A1790:
    lui $at, %hi(camera_seat_number)
    sw $v0, %lo(camera_seat_number)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(copied_racer)
    sw $v0, %lo(copied_racer)($at)
    lui $at, %hi(winning_racer)
    sw $v0, %lo(winning_racer)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(frames_since_start)
    sw $zero, %lo(frames_since_start)($at)
    lui $at, %hi(standing_racer_frames)
    sw $zero, %lo(standing_racer_frames)($at)
    lui $at, %hi(race_has_started)
    sw $zero, %lo(race_has_started)($at)
    lui $at, %hi(spurt_has_begun)
    sw $zero, %lo(spurt_has_begun)($at)
    lui $at, %hi(D_800B7660)
    sh $v0, %lo(D_800B7660)($at)
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine chocobo 800A17F0 StopRaceSounds
# WHAT IT DOES: silences the sounds a race can leave behind.
# HOW: one command puts a sound back to its middle, four more set volumes 0xA0 to 0xA3 to full.
# Entry: nothing. Exit: nothing.
.section .text.StopRaceSounds, "ax", @progbits
.globl StopRaceSounds
StopRaceSounds:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    addiu $v0, $zero, 0x23
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sh $v0, 0x0($s1)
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
     addiu $s0, $zero, 0x7F
    addiu $v0, $zero, 0xA0
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA1
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA2
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, 0xA3
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine chocobo 800A18BC LoadRace
# WHAT IT DOES: loads a race and gets the screen ready for it.
# HOW: clears the race's globals, sets up both pictures, loads the files and fills in the polygons that stay the same in
#      every frame: a mark for each racer, the panel, the bar, the sign and the sky.
# Entry: nothing. Exit: nothing.
.section .text.LoadRace, "ax", @progbits
.globl LoadRace
LoadRace:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_800A0018)
    addiu $a1, $a1, %lo(D_800A0018)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    lui $v0, %hi(race_cleared_start)
    addiu $v0, $v0, %lo(race_cleared_start)
    lui $v1, %hi(race_cleared_end)
    addiu $v1, $v1, %lo(race_cleared_end)
    beq $v0, $v1, .L800A1924
     addiu $a0, $zero, 0xA0
.L800A1914:
    sw $zero, 0x0($v0)
    addiu $v0, $v0, 0x4
    bne $v0, $v1, .L800A1914
     addiu $a0, $zero, 0xA0
.L800A1924:
    jal SetGeomOffset
     addiu $a1, $zero, 0x78
    jal SetGeomScreen
     addiu $a0, $zero, 0x10E
    jal SetDispMask
     addiu $a0, $zero, 0x1
    lui $s1, %hi(D_800D64D8)
    addiu $s1, $s1, %lo(D_800D64D8)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addiu $a3, $zero, 0x140
    addiu $s0, $zero, 0xE8
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    lui $s2, %hi(D_800F4FB8)
    addiu $s2, $s2, %lo(D_800F4FB8)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0xF0
    addiu $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    addiu $a1, $zero, 0x1
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $s1, $s1, 0x5C
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0xF0
    addiu $a3, $zero, 0x140
    lui $at, %hi(D_800D64EC)
    sh $v0, %lo(D_800D64EC)($at)
    lui $at, %hi(D_800F4FCC)
    sh $v0, %lo(D_800F4FCC)($at)
    lui $at, %hi(D_800D64F0)
    sb $zero, %lo(D_800D64F0)($at)
    lui $at, %hi(D_800F4FD0)
    sb $zero, %lo(D_800F4FD0)($at)
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800F5014)
    addiu $a0, $a0, %lo(D_800F5014)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addiu $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(race_frame_buffers)
    addiu $a0, $a0, %lo(race_frame_buffers)
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_800F4FCF)
    sb $v0, %lo(D_800F4FCF)($at)
    lui $at, %hi(D_800D64EF)
    sb $v0, %lo(D_800D64EF)($at)
    jal ClearOTagR
     addiu $a1, $zero, 0x1000
    lui $a0, %hi(D_800D6548)
    addiu $a0, $a0, %lo(D_800D6548)
    jal ClearOTagR
     addiu $a1, $zero, 0x1000
    lui $a0, %hi(D_800D4250)
    addiu $a0, $a0, %lo(D_800D4250)
    jal ClearOTag
     addiu $a1, $zero, 0x4
    lui $a0, %hi(D_800F2D30)
    addiu $a0, $a0, %lo(D_800F2D30)
    jal ClearOTag
     addiu $a1, $zero, 0x4
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $a0, $zero, 0x40
    addiu $a1, $zero, 0x40
    jal SetBackColor
     addiu $a2, $zero, 0x40
    jal SetDispMask
     addiu $a0, $zero, 0x1
    jal PutDispEnv
     addu $a0, $s1, $zero
    jal PutDrawEnv
     addu $a0, $s2, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    jal func_80042DB8
     addu $a0, $v0, $zero
    jal ReadRaceSettings
     nop
    lui $at, %hi(race_unread_vector)
    sh $zero, %lo(race_unread_vector)($at)
    lui $at, %hi(D_800F503A)
    sh $zero, %lo(D_800F503A)($at)
    lui $at, %hi(D_800F503C)
    sh $zero, %lo(D_800F503C)($at)
    jal LoadRaceMusic
     nop
    lui $a0, %hi(D_8009D48F)
    lbu $a0, %lo(D_8009D48F)($a0)
    lui $a1, %hi(D_8009D49F)
    lbu $a1, %lo(D_8009D49F)($a1)
    jal LoadRaceCourse
     nop
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    lui $t0, %hi(race_camera)
    addiu $t0, $t0, %lo(race_camera)
    lw $v0, 0x38($v0)
    lui $v1, %hi(player_takes_part)
    lw $v1, %lo(player_takes_part)($v1)
    lwl $a0, 0x3($v0)
    lwr $a0, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    lwl $a2, 0xB($v0)
    lwr $a2, 0x8($v0)
    lwl $a3, 0xF($v0)
    lwr $a3, 0xC($v0)
    swl $a0, 0x3($t0)
    swr $a0, 0x0($t0)
    swl $a1, 0x7($t0)
    swr $a1, 0x4($t0)
    swl $a2, 0xB($t0)
    swr $a2, 0x8($t0)
    swl $a3, 0xF($t0)
    swr $a3, 0xC($t0)
    lwl $a0, 0x13($v0)
    lwr $a0, 0x10($v0)
    nop
    swl $a0, 0x13($t0)
    beq $v1, $zero, .L800A1B48
     swr $a0, 0x10($t0)
    addiu $v0, $zero, -0x1
    sb $v0, 0x0($t0)
.L800A1B48:
    addiu $v0, $zero, -0x1
    sb $v0, 0x0($t0)
    addu $s2, $zero, $zero
    addiu $s3, $zero, 0xFF
    lui $s1, %hi(D_800F2BF8)
    addiu $s1, $s1, %lo(D_800F2BF8)
    lui $s0, %hi(D_800D4118)
    addiu $s0, $s0, %lo(D_800D4118)
.L800A1B68:
    jal SetPolyF4
     addu $a0, $s0, $zero
    jal SetPolyF4
     addu $a0, $s1, $zero
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L800A1B8C
     nop
    j .L800A1B90
     sb $s3, 0x4($s0)
.L800A1B8C:
    sb $zero, 0x4($s0)
.L800A1B90:
    andi $v0, $s2, 0x4
    beq $v0, $zero, .L800A1BA4
     nop
    j .L800A1BA8
     sb $s3, 0x5($s0)
.L800A1BA4:
    sb $zero, 0x5($s0)
.L800A1BA8:
    andi $v0, $s2, 0x1
    beq $v0, $zero, .L800A1BBC
     nop
    j .L800A1BC0
     sb $s3, 0x6($s0)
.L800A1BBC:
    sb $zero, 0x6($s0)
.L800A1BC0:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L800A1BD4
     nop
    j .L800A1BD8
     sb $s3, 0x4($s1)
.L800A1BD4:
    sb $zero, 0x4($s1)
.L800A1BD8:
    andi $v0, $s2, 0x4
    beq $v0, $zero, .L800A1BEC
     nop
    j .L800A1BF0
     sb $s3, 0x5($s1)
.L800A1BEC:
    sb $zero, 0x5($s1)
.L800A1BF0:
    andi $v0, $s2, 0x1
    beq $v0, $zero, .L800A1C04
     nop
    j .L800A1C08
     sb $s3, 0x6($s1)
.L800A1C04:
    sb $zero, 0x6($s1)
.L800A1C08:
    addiu $s1, $s1, 0x18
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L800A1B68
     addiu $s0, $s0, 0x18
    lui $s0, %hi(D_800D5DC0)
    addiu $s0, $s0, %lo(D_800D5DC0)
    addiu $s1, $s0, -0x8
    addiu $v0, $zero, 0x140
    lui $at, %hi(D_800D5DC6)
    sh $zero, %lo(D_800D5DC6)($at)
    lui $at, %hi(D_800D5DC2)
    sh $zero, %lo(D_800D5DC2)($at)
    lui $at, %hi(D_800D5DC8)
    sh $zero, %lo(D_800D5DC8)($at)
    sh $zero, 0x0($s0)
    lui $at, %hi(D_800D5DCC)
    sh $v0, %lo(D_800D5DCC)($at)
    lui $at, %hi(D_800D5DC4)
    sh $v0, %lo(D_800D5DC4)($at)
    addiu $v0, $zero, 0xE8
    lui $at, %hi(D_800D5DCE)
    sh $v0, %lo(D_800D5DCE)($at)
    lui $at, %hi(D_800D5DCA)
    sh $v0, %lo(D_800D5DCA)($at)
    jal SetPolyF4
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addiu $a1, $zero, 0x1
    lui $a1, %hi(D_800F4898)
    addiu $a1, $a1, %lo(D_800F4898)
    lw $v0, -0x8($s0)
    lw $v1, -0x4($s0)
    lw $a0, 0x0($s0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x4($s0)
    lw $v1, 0x8($s0)
    lw $a0, 0xC($s0)
    sw $v0, 0xC($a1)
    sw $v1, 0x10($a1)
    sw $a0, 0x14($a1)
    addiu $s0, $s0, -0x1C18
    lui $a2, %hi(race_panel_packet)
    addiu $a2, $a2, %lo(race_panel_packet)
    addiu $a3, $a2, 0x20
.L800A1CC8:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    sw $a1, 0xC($s0)
    addiu $a2, $a2, 0x10
    bne $a2, $a3, .L800A1CC8
     addiu $s0, $s0, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    lui $s0, %hi(D_800D41A8)
    addiu $s0, $s0, %lo(D_800D41A8)
    jal SetPolyFT4
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     addiu $a1, $zero, 0x1
    addiu $a0, $zero, 0x240
    jal GetClut
     addiu $a1, $zero, 0x80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x180
    lui $at, %hi(D_800D41B6)
    sh $v0, %lo(D_800D41B6)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    lui $a2, %hi(D_800F2C88)
    addiu $a2, $a2, %lo(D_800F2C88)
    addiu $a3, $s0, 0x20
    lui $at, %hi(D_800D41BE)
    sh $v0, %lo(D_800D41BE)($at)
.L800A1D5C:
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    lw $a0, 0x8($s0)
    lw $a1, 0xC($s0)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    sw $a1, 0xC($a2)
    addiu $s0, $s0, 0x10
    bne $s0, $a3, .L800A1D5C
     addiu $a2, $a2, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    lui $a3, %hi(D_800D4228)
    addiu $a3, $a3, %lo(D_800D4228)
    lui $a2, %hi(race_sign_packet)
    addiu $a2, $a2, %lo(race_sign_packet)
    addiu $t0, $a2, 0x20
.L800A1DAC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A1DAC
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    lui $s0, %hi(D_800D4228)
    addiu $s0, $s0, %lo(D_800D4228)
    jal SetPolyFT4
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     addiu $a1, $zero, 0x1
    addiu $a0, $zero, 0x240
    jal GetClut
     addiu $a1, $zero, 0x81
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x180
    lui $at, %hi(D_800D4236)
    sh $v0, %lo(D_800D4236)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    lui $a2, %hi(D_800F2D08)
    addiu $a2, $a2, %lo(D_800F2D08)
    addiu $a3, $s0, 0x20
    lui $at, %hi(D_800D423E)
    sh $v0, %lo(D_800D423E)($at)
.L800A1E40:
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    lw $a0, 0x8($s0)
    lw $a1, 0xC($s0)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    sw $a1, 0xC($a2)
    addiu $s0, $s0, 0x10
    bne $s0, $a3, .L800A1E40
     addiu $a2, $a2, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    lui $s0, %hi(D_800D41E8)
    addiu $s0, $s0, %lo(D_800D41E8)
    jal SetPolyF4
     addu $a0, $s0, $zero
    lui $a0, %hi(race_models)
    lw $a0, %lo(race_models)($a0)
    lui $a1, %hi(D_8009D48F)
    lbu $a1, %lo(D_8009D48F)($a1)
    addiu $v0, $zero, 0x19
    lui $at, %hi(D_800D41F8)
    sh $v0, %lo(D_800D41F8)($at)
    lui $at, %hi(D_800D41F0)
    sh $v0, %lo(D_800D41F0)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(D_800D41FC)
    sh $v0, %lo(D_800D41FC)($at)
    lui $at, %hi(D_800D41F4)
    sh $v0, %lo(D_800D41F4)($at)
    addiu $v0, $zero, 0xD1
    lui $at, %hi(D_800D41FE)
    sh $v0, %lo(D_800D41FE)($at)
    lui $at, %hi(D_800D41FA)
    sh $v0, %lo(D_800D41FA)($at)
    lui $a3, %hi(D_800F2CC8)
    addiu $a3, $a3, %lo(D_800F2CC8)
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    lw $a2, 0x8($s0)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a2, 0x8($a3)
    lw $v0, 0xC($s0)
    lw $v1, 0x10($s0)
    lw $a2, 0x14($s0)
    sw $v0, 0xC($a3)
    sw $v1, 0x10($a3)
    sw $a2, 0x14($a3)
    jal ColourRaceModels
     nop
    jal LoadRaceStandingsPalettes
     nop
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine chocobo 800A1F40 ColourRaceModels
# WHAT IT DOES: builds the polygons of all models of a race and gives the chocobos their colours.
# HOW: models 0 to 5 are the chocobos. The rival's is black, the player's has the colour of the entry record, the others
#      take theirs from a table; each is tinted for both pictures. Models 6 to 11 are riders the entry chooses among, 12 to
#      15 the riders of racers 2 to 5, the rest belongs to the course. Standing models with the flag for it are made
#      see-through at the end.
# Entry: the list of models and the number of the course. Exit: nothing.
.section .text.ColourRaceModels, "ax", @progbits
.globl ColourRaceModels
ColourRaceModels:
    addiu $sp, $sp, -0x58
    sw $s5, 0x44($sp)
    addu $s5, $a0, $zero
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    beq $a1, $zero, .L800A1F80
     sw $s0, 0x30($sp)
    lui $v0, 0x801A
    j .L800A1F88
     ori $v0, $v0, 0xE000
.L800A1F80:
    lui $v0, 0x801A
    ori $v0, $v0, 0xE800
.L800A1F88:
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    addu $s2, $zero, $zero
    addiu $fp, $zero, 0x1
    lui $s3, %hi(D_800B125A)
    addiu $s3, $s3, %lo(D_800B125A)
    addiu $s6, $s3, -0x1
    addiu $s4, $s3, -0x2
    addu $s7, $zero, $zero
    addiu $v0, $zero, 0x3
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    addiu $v0, $zero, 0x1
    sw $zero, 0x20($sp)
    sw $zero, 0x28($sp)
    lui $at, %hi(D_1F800200)
    sw $v0, %lo(D_1F800200)($at)
.L800A1FCC:
    lw $a3, 0x28($sp)
    addu $a2, $s2, $zero
    lui $at, %hi(D_800B765E)
    addu $at, $at, $a3
    sh $s2, %lo(D_800B765E)($at)
    lw $v0, 0x4($s5)
    lw $a3, 0x20($sp)
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $s1, $v0, $a3
    addu $a0, $s1, $zero
    addiu $v0, $zero, 0x280
    jal ModelMemoryGive
     sh $v0, 0x16($s1)
    lui $v1, %hi(D_8009D49E)
    lbu $v1, %lo(D_8009D49E)($v1)
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    beq $v1, $zero, .L800A20E8
     nop
    bne $s2, $fp, .L800A20E8
     addiu $a3, $zero, 0x9C
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    nop
    sb $a3, 0x0($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $a3, $zero, 0xFF
    sb $a3, 0x1($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $a3, $zero, 0x9C
    sb $a3, 0x2($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $a3, $zero, 0xFF
    sb $a3, 0x3($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $a3, $zero, 0x9C
    sb $a3, 0x4($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    addiu $a3, $zero, 0xFF
    sb $a3, 0x5($v0)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    nop
    sb $s2, 0x6($v0)
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    jal ModelTint
     addu $a0, $s1, $zero
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    lui $at, %hi(picture_number)
    sb $s2, %lo(picture_number)($at)
    jal ModelTint
     addu $a0, $s1, $zero
    addiu $v0, $zero, 0x40
    lui $at, %hi(D_800B751E)
    sb $v0, %lo(D_800B751E)($at)
    lui $at, %hi(D_800B751D)
    sb $v0, %lo(D_800B751D)($at)
    lui $at, %hi(D_800B751C)
    sb $v0, %lo(D_800B751C)($at)
    j .L800A2450
     addiu $s3, $s3, 0x4
.L800A20E8:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A22C4
     nop
    bne $s2, $zero, .L800A22C4
     nop
    lui $s0, %hi(D_8009D499)
    lbu $s0, %lo(D_8009D499)($s0)
    nop
    sll $s0, $s0, 2
    lui $a1, %hi(race_colours)
    addiu $a1, $a1, %lo(race_colours)
    lui $at, %hi(D_800B1273)
    addu $at, $at, $s0
    lwl $v0, %lo(D_800B1273)($at)
    lui $at, %hi(player_colours)
    addu $at, $at, $s0
    lwr $v0, %lo(player_colours)($at)
    nop
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(player_colours)
    addu $at, $at, $s0
    lbu $v0, %lo(player_colours)($at)
    nop
    sb $v0, 0x0($v1)
    lui $at, %hi(player_colours)
    addu $at, $at, $s0
    lbu $v0, %lo(player_colours)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x1($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(D_800B1271)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1271)($at)
    nop
    sb $v0, 0x2($v1)
    lui $at, %hi(D_800B1271)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1271)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x3($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(D_800B1272)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1272)($at)
    nop
    sb $v0, 0x4($v1)
    lui $at, %hi(D_800B1272)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1272)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x5($v1)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    nop
    sb $fp, 0x6($v0)
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    jal ModelTint
     addu $a0, $s1, $zero
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(player_colours_second)
    addu $at, $at, $s0
    lbu $v0, %lo(player_colours_second)($at)
    nop
    sb $v0, 0x0($v1)
    lui $at, %hi(player_colours_second)
    addu $at, $at, $s0
    lbu $v0, %lo(player_colours_second)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x1($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(D_800B1285)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1285)($at)
    nop
    sb $v0, 0x2($v1)
    lui $at, %hi(D_800B1285)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1285)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x3($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lui $at, %hi(D_800B1286)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1286)($at)
    nop
    sb $v0, 0x4($v1)
    lui $at, %hi(D_800B1286)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800B1286)($at)
    j .L800A2410
     nop
.L800A22C4:
    lui $at, %hi(D_800B125B)
    addu $at, $at, $s7
    lwl $v0, %lo(D_800B125B)($at)
    lui $at, %hi(racer_colours)
    addu $at, $at, $s7
    lwr $v0, %lo(racer_colours)($at)
    lui $at, %hi(D_800B751B)
    addu $at, $at, $s7
    swl $v0, %lo(D_800B751B)($at)
    lui $at, %hi(race_colours)
    addu $at, $at, $s7
    swr $v0, %lo(race_colours)($at)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s4)
    nop
    sb $v0, 0x0($v1)
    lbu $v0, 0x0($s4)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x1($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s6)
    nop
    sb $v0, 0x2($v1)
    lbu $v0, 0x0($s6)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x3($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s3)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, 0x0($s3)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x5($v1)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    nop
    sb $fp, 0x6($v0)
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    lui $at, %hi(picture_number)
    sb $zero, %lo(picture_number)($at)
    jal ModelTint
     addu $a0, $s1, $zero
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s4)
    nop
    sb $v0, 0x0($v1)
    lbu $v0, 0x0($s4)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x1($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s6)
    nop
    sb $v0, 0x2($v1)
    lbu $v0, 0x0($s6)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x3($v1)
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    lbu $v0, 0x0($s3)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, 0x0($s3)
.L800A2410:
    lui $v1, %hi(model_tint)
    lw $v1, %lo(model_tint)($v1)
    sll $v0, $v0, 24
    sra $v0, $v0, 31
    sb $v0, 0x5($v1)
    lui $v0, %hi(model_tint)
    lw $v0, %lo(model_tint)($v0)
    nop
    sb $fp, 0x6($v0)
    lui $a1, %hi(model_tint)
    lw $a1, %lo(model_tint)($a1)
    lui $at, %hi(picture_number)
    sb $fp, %lo(picture_number)($at)
    jal ModelTint
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x4
.L800A2450:
    addiu $s6, $s6, 0x4
    addiu $s4, $s4, 0x4
    addiu $s7, $s7, 0x4
    lw $a3, 0x20($sp)
    addiu $s2, $s2, 0x1
    addiu $a3, $a3, 0x24
    sw $a3, 0x20($sp)
    lw $a3, 0x28($sp)
    sltiu $v0, $s2, 0x6
    addiu $a3, $a3, 0xA4
    bne $v0, $zero, .L800A1FCC
     sw $a3, 0x28($sp)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A24C8
     addiu $s0, $zero, 0x6
    lui $v1, %hi(D_8009D48E)
    lbu $v1, %lo(D_8009D48E)($v1)
    nop
    addiu $v0, $v1, 0x6
    lui $at, %hi(D_800B765C)
    sh $v0, %lo(D_800B765C)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, 0x4($s5)
    addiu $v0, $v0, 0xD8
    j .L800A24E0
     addu $s1, $v1, $v0
.L800A24C8:
    addiu $v0, $zero, 0xA
    lui $at, %hi(D_800B765C)
    sh $v0, %lo(D_800B765C)($at)
    lw $v0, 0x4($s5)
    nop
    addiu $s1, $v0, 0x168
.L800A24E0:
    addu $a0, $s1, $zero
    addu $a2, $s0, $zero
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addiu $v0, $zero, 0x280
    jal ModelMemoryGive
     sh $v0, 0x16($a0)
    lui $v1, %hi(D_8009D49E)
    lbu $v1, %lo(D_8009D49E)($v1)
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    beq $v1, $zero, .L800A252C
     addiu $s0, $s0, 0x1
    addiu $v0, $zero, 0x9
    lui $at, %hi(D_800B7700)
    sh $v0, %lo(D_800B7700)($at)
    lw $v0, 0x4($s5)
    j .L800A2544
     addiu $s1, $v0, 0x144
.L800A252C:
    addiu $v0, $zero, 0xB
    lui $at, %hi(D_800B7700)
    sh $v0, %lo(D_800B7700)($at)
    lw $v0, 0x4($s5)
    nop
    addiu $s1, $v0, 0x18C
.L800A2544:
    addu $a2, $s0, $zero
    addiu $s0, $s0, 0x1
    addu $a0, $s1, $zero
    addiu $s2, $zero, 0xC
    addiu $s6, $zero, 0x280
    addiu $s4, $zero, 0x1B0
    addiu $s3, $zero, 0x148
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addiu $v0, $zero, 0x280
    jal ModelMemoryGive
     sh $v0, 0x16($a0)
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
.L800A257C:
    addu $a2, $s0, $zero
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_800B765C)
    addu $at, $at, $s3
    sh $s2, %lo(D_800B765C)($at)
    addiu $s3, $s3, 0xA4
    addiu $s2, $s2, 0x1
    lw $v0, 0x4($s5)
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $s1, $v0, $s4
    addu $a0, $s1, $zero
    jal ModelMemoryGive
     sh $s6, 0x16($a0)
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    sltiu $v0, $s2, 0x10
    bne $v0, $zero, .L800A257C
     addiu $s4, $s4, 0x24
    lbu $v0, 0x0($s5)
    addiu $s2, $zero, 0x10
    sltu $v0, $s2, $v0
    beq $v0, $zero, .L800A2628
     nop
    addiu $s4, $zero, 0x280
    addiu $s3, $zero, 0x240
.L800A25E4:
    addu $a2, $s0, $zero
    addiu $s0, $s0, 0x1
    addiu $s2, $s2, 0x1
    lw $v0, 0x4($s5)
    lui $a1, %hi(model_packets)
    lw $a1, %lo(model_packets)($a1)
    addu $s1, $v0, $s3
    addu $a0, $s1, $zero
    jal ModelMemoryGive
     sh $s4, 0x16($a0)
    lui $at, %hi(model_packets)
    sw $v0, %lo(model_packets)($at)
    lbu $v0, 0x0($s5)
    nop
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A25E4
     addiu $s3, $s3, 0x24
.L800A2628:
    lbu $v0, 0x0($s5)
    nop
    beq $v0, $zero, .L800A2670
     addu $s2, $zero, $zero
    addiu $a1, $zero, 0xC0
    addiu $a0, $zero, 0x80
    addu $v1, $zero, $zero
.L800A2644:
    lw $v0, 0x4($s5)
    addiu $s2, $s2, 0x1
    addu $s1, $v0, $v1
    sb $a1, 0x5($s1)
    sw $zero, 0xC($s1)
    sb $a0, 0x7($s1)
    lbu $v0, 0x0($s5)
    nop
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A2644
     addiu $v1, $v1, 0x24
.L800A2670:
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    nop
    lw $v0, 0x3C($v1)
    nop
    beq $v0, $zero, .L800A26F8
     addu $s2, $zero, $zero
    addiu $s0, $zero, 0xFF
.L800A2690:
    lw $v1, 0x40($v1)
    sll $v0, $s2, 4
    addu $v1, $v0, $v1
    lhu $v0, 0x6($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A26D8
     lui $a1, 0x1F80
    lbu $v0, 0xF($v1)
    ori $a1, $a1, 0x200
    lui $at, %hi(D_1F800200)
    sb $s0, %lo(D_1F800200)($at)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($s5)
    sll $a0, $a0, 2
    jal ModelSeeThroughSet
     addu $a0, $v0, $a0
.L800A26D8:
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    nop
    lw $v0, 0x3C($v1)
    addiu $s2, $s2, 0x1
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A2690
     nop
.L800A26F8:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine chocobo 800A272C LoadRaceCourse
# WHAT IT DOES: loads the files of a course from the disc.
# HOW: the course's pictures, the models, the pictures for the class of the race and the course itself. The pictures go
#      through the memory at 80110000 into the video memory, so the course has to come last.
# Entry: the number of the course and the class of the race. Exit: nothing.
.section .text.LoadRaceCourse, "ax", @progbits
.globl LoadRaceCourse
LoadRaceCourse:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x28($sp)
    lui $a1, %hi(D_800A0020)
    addiu $a1, $a1, %lo(D_800A0020)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lui $a1, %hi(D_800A0028)
    addiu $a1, $a1, %lo(D_800A0028)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    beq $s1, $zero, .L800A27A0
     addiu $a0, $zero, 0x32C
    addiu $a0, $zero, 0x3C1
.L800A27A0:
    lui $a1, 0x2
    lui $a2, 0x8011
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A27B0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A27B0
     addiu $a0, $sp, 0x10
    jal LoadImage
     lui $a1, 0x8011
    jal DrawSync
     addu $a0, $zero, $zero
    beq $s1, $zero, .L800A27E4
     addiu $a0, $zero, 0x3F1
    lui $a1, 0x1
    j .L800A27F0
     ori $a1, $a1, 0xE000
.L800A27E4:
    addiu $a0, $zero, 0x3CE
    lui $a1, 0x1
    ori $a1, $a1, 0xE800
.L800A27F0:
    lui $a2, 0x8019
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A27FC:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A27FC
     addiu $v0, $zero, 0x1
    beq $s0, $v0, .L800A2848
     slti $v0, $s0, 0x2
    beq $v0, $zero, .L800A282C
     nop
    beq $s0, $zero, .L800A2854
     addiu $a0, $zero, 0x459
    j .L800A2864
     nop
.L800A282C:
    addiu $v0, $zero, 0x2
    beq $s0, $v0, .L800A2850
     addiu $v0, $zero, 0x3
    beq $s0, $v0, .L800A2854
     addiu $a0, $zero, 0x49C
    j .L800A2864
     nop
.L800A2848:
    j .L800A2854
     addiu $a0, $zero, 0x433
.L800A2850:
    addiu $a0, $zero, 0x417
.L800A2854:
    lui $a1, 0x3
    lui $a2, 0x8011
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A2864:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2864
     addiu $a0, $sp, 0x18
    jal LoadImage
     lui $a1, 0x8011
    jal DrawSync
     addu $a0, $zero, $zero
    beq $s1, $zero, .L800A2898
     addiu $a0, $zero, 0x33E
    lui $a1, 0x6
    j .L800A28A4
     ori $a1, $a1, 0xA000
.L800A2898:
    addiu $a0, $zero, 0x293
    lui $a1, 0x7
    ori $a1, $a1, 0xD000
.L800A28A4:
    lui $a2, 0x8011
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A28B0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A28B0
     nop
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine chocobo 800A28D8 LoadRaceMusic
# WHAT IT DOES: loads the four pieces of music of a race from the disc.
# HOW: one after the other, each time waiting for the disc.
# Entry: nothing. Exit: nothing.
.section .text.LoadRaceMusic, "ax", @progbits
.globl LoadRaceMusic
LoadRaceMusic:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $a0, $zero, 0x4C9
    addiu $a1, $zero, 0x1000
    lui $a2, %hi(race_song)
    addiu $a2, $a2, %lo(race_song)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A28F8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A28F8
     addiu $a0, $zero, 0x4CA
    addiu $a1, $zero, 0x1000
    lui $a2, %hi(betting_song)
    addiu $a2, $a2, %lo(betting_song)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A291C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A291C
     addiu $a0, $zero, 0x4C8
    addiu $a1, $zero, 0x800
    lui $a2, %hi(race_won_song)
    addiu $a2, $a2, %lo(race_won_song)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A2940:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2940
     addiu $a0, $zero, 0x4C7
    addiu $a1, $zero, 0x800
    lui $a2, %hi(race_lost_song)
    addiu $a2, $a2, %lo(race_lost_song)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A2964:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2964
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
