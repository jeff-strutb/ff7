# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B6B58 SetupFortBattle
# WHAT IT DOES: Runs the whole game: loads it, shows frame after frame, and keeps the outcome in the saved game.
# HOW: The number of the battle and the party's gil come from the saved game. A battle number above 6 counts as 0. The
#      loop ends when a way out was set.
# Entry: nothing. Exit: the gil, the units left on both sides, the enemies beaten and whether the battle was lost.
.section .text.SetupFortBattle, "ax", @progbits
.globl SetupFortBattle
SetupFortBattle:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_8009D331)
    lbu $v1, %lo(D_8009D331)($v1)
    ori $v0, $zero, 0xA
    lui $at, %hi(fort_model_divisor)
    sh $v0, %lo(fort_model_divisor)($at)
    ori $v0, $zero, 0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(savedGame)
    addiu $s1, $s1, %lo(savedGame)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(fort_phase)
    sw $v0, %lo(fort_phase)($at)
    lui $at, %hi(fort_battle_number)
    sh $v1, %lo(fort_battle_number)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L800B6BAC
     ori $a0, $zero, 0xA0
    lui $at, %hi(fort_battle_number)
    sh $zero, %lo(fort_battle_number)($at)
.L800B6BAC:
    ori $a1, $zero, 0x78
    lui $v0, %hi(D_8009D33B)
    lbu $v0, %lo(D_8009D33B)($v0)
    lui $v1, %hi(party_gil)
    lw $v1, %lo(party_gil)($v1)
    lui $at, %hi(fort_way_out)
    sw $zero, %lo(fort_way_out)($at)
    lui $at, %hi(fort_hire_choice)
    sh $v0, %lo(fort_hire_choice)($at)
    lui $at, %hi(fort_money)
    sw $v1, %lo(fort_money)($at)
    jal LoadFortCamera
     ori $a2, $zero, 0x1
    jal LoadFortUnitData
     nop
    jal StartFortBattle
     nop
    lui $a0, %hi(D_8018800C)
    lw $a0, %lo(D_8018800C)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B6C14
     lui $v1, 0x8018
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B6C14:
    ori $v1, $v1, 0x8000
    ori $v0, $zero, 0x10
    addu $v1, $a0, $v1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x1
.L800B6C38:
    lui $a0, %hi(fort_camera)
    addiu $a0, $a0, %lo(fort_camera)
    lui $a1, %hi(fort_view)
    addiu $a1, $a1, %lo(fort_view)
    jal ControlFortBattle
     nop
    sll $v0, $v0, 16
    jal RunFortRequest
     sra $a0, $v0, 16
    lui $v0, %hi(fort_way_out)
    lw $v0, %lo(fort_way_out)($v0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800B6C78
     nop
    addu $s0, $zero, $zero
.L800B6C78:
    bne $s0, $zero, .L800B6C38
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $a0, %hi(fort_enemy_count)
    addiu $a0, $a0, %lo(fort_enemy_count)
    lui $v0, %hi(fort_ally_count)
    lbu $v0, %lo(fort_ally_count)($v0)
    lbu $v1, 0x0($a0)
    sb $v0, 0xC4E($s1)
    sb $v1, 0xC53($s1)
    lui $v0, %hi(fort_enemies_sent)
    lbu $v0, %lo(fort_enemies_sent)($v0)
    lbu $a0, 0x0($a0)
    lui $v1, %hi(fort_way_out)
    lw $v1, %lo(fort_way_out)($v1)
    subu $v0, $v0, $a0
    xori $v1, $v1, 0x4
    sb $v0, 0xC4F($s1)
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    sltiu $v1, $v1, 0x1
    sb $v1, 0xC50($s1)
    sw $v0, 0xB7C($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B6CF8 RunFortRequest
# WHAT IT DOES: Does what the frame loop asks for.
# HOW: 0 goes on with the battle. 1 starts it again, 2 changes between the lesson and the battle, 3 starts it again with
#      the own units where they stood. In front of each of these the music ends and the screen goes dark. Anything else
#      only ends the music.
# Entry: the request. Exit: nothing.
.section .text.RunFortRequest, "ax", @progbits
.globl RunFortRequest
RunFortRequest:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    beq $a0, $s0, .L800B6D64
     sw $s1, 0x14($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L800B6D38
     nop
    beq $a0, $zero, .L800B6D54
     nop
    j .L800B7088
     nop
.L800B6D38:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800B6E4C
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L800B6F54
     nop
    j .L800B7088
     nop
.L800B6D54:
    jal UpdateFortBattle
     nop
    j .L800B70A4
     nop
.L800B6D64:
    jal DrawSync
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xF0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    jal SetDispMask
     addu $a0, $zero, $zero
.L800B6D88:
    jal PadReadBoth
     nop
    beq $v0, $zero, .L800B6DA8
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800B6D88
     nop
.L800B6DA8:
    jal StartFortBattle
     nop
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B6E04
     lui $a0, 0x8018
    ori $a0, $a0, 0x8000
    lw $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B6DE4
     addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B6DE4:
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addu $v0, $v1, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L800B709C
     nop
.L800B6E04:
    lui $a0, %hi(D_8018800C)
    lw $a0, %lo(D_8018800C)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B6E28
     lui $v1, 0x8018
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B6E28:
    ori $v1, $v1, 0x8000
    ori $v0, $zero, 0x10
    addu $v1, $a0, $v1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    j .L800B709C
     nop
.L800B6E4C:
    jal DrawSync
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xF0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    nop
    bne $v0, $s0, .L800B6E94
     nop
    lui $at, %hi(fort_phase)
    sw $zero, %lo(fort_phase)($at)
    j .L800B6E9C
     nop
.L800B6E94:
    lui $at, %hi(fort_phase)
    sw $s0, %lo(fort_phase)($at)
.L800B6E9C:
    jal StartFortBattle
     nop
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B6F00
     lui $a0, 0x8018
    lui $a0, %hi(D_8018800C)
    lw $a0, %lo(D_8018800C)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B6EDC
     lui $v1, 0x8018
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B6EDC:
    ori $v1, $v1, 0x8000
    ori $v0, $zero, 0x10
    addu $v1, $a0, $v1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    j .L800B6F38
     nop
.L800B6F00:
    ori $a0, $a0, 0x8000
    lw $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B6F20
     addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B6F20:
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addu $v0, $v1, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
.L800B6F38:
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    j .L800B70A4
     nop
.L800B6F54:
    jal DrawSync
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xF0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $a2, %hi(fort_units)
    addiu $a2, $a2, %lo(fort_units)
    lui $a1, %hi(kept_fort_units)
    addiu $a1, $a1, %lo(kept_fort_units)
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x400
    addiu $v1, $a2, 0x34
    addiu $a0, $a1, 0x6
.L800B6F98:
    lhu $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B6FE0
     addiu $a2, $a2, 0x78
    lhu $v0, 0x14($v1)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, 0x16($v1)
    nop
    subu $v0, $t0, $v0
    sh $v0, -0x4($a0)
    lhu $v0, -0x2E($v1)
    nop
    sh $v0, -0x2($a0)
    lhu $v0, 0x0($v1)
    addiu $a1, $a1, 0x8
    sh $v0, 0x0($a0)
    addiu $a0, $a0, 0x8
.L800B6FE0:
    addiu $v0, $a3, 0x1
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L800B6F98
     addiu $v1, $v1, 0x78
    lui $s0, 0x8018
    ori $s0, $s0, 0x8000
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
    lw $v1, 0x0($s0)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B702C
     ori $s1, $zero, 0x10
    addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B702C:
    lui $s2, %hi(sound_command)
    addiu $s2, $s2, %lo(sound_command)
    addu $v0, $v1, $s0
    sh $s1, 0x0($s2)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    jal StartFortBattle
     nop
    lw $v1, 0x0($s0)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B7074
     sh $s1, 0x0($s2)
    addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B7074:
    addu $v0, $v1, $s0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L800B709C
     nop
.L800B7088:
    jal DrawSync
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xF0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800B709C:
    jal RunSoundCommand
     nop
.L800B70A4:
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B70C8 StartFortBattle
# WHAT IT DOES: Sets the battle up from its beginning.
# HOW: Clears all counters, states and camera values, sets the two buffers up with their drawing and display areas, puts
#      the first units and the pictures of the panels in place and makes the markers. The whole picture memory that is
#      shown is cleared once in front of that.
# Entry: nothing. Exit: the state is FORT_OPENS, the screen is on.
.section .text.StartFortBattle, "ax", @progbits
.globl StartFortBattle
StartFortBattle:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(fort_way_out)
    lw $v1, %lo(fort_way_out)($v1)
    ori $v0, $zero, 0x3
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v1, $v0, .L800B70FC
     sw $s0, 0x18($sp)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_phase)
    sw $v0, %lo(fort_phase)($at)
.L800B70FC:
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x2
    addiu $a0, $zero, -0x1
    lui $at, %hi(next_enemy_time)
    sh $zero, %lo(next_enemy_time)($at)
    lui $at, %hi(fort_start_zero_third)
    sw $zero, %lo(fort_start_zero_third)($at)
    lui $at, %hi(fort_shown_frames)
    sw $zero, %lo(fort_shown_frames)($at)
    lui $at, %hi(fort_blink_time)
    sh $zero, %lo(fort_blink_time)($at)
    lui $at, %hi(fort_minute_frames)
    sh $zero, %lo(fort_minute_frames)($at)
    lui $at, %hi(fort_minutes)
    sh $zero, %lo(fort_minutes)($at)
    lui $at, %hi(fort_wave_time)
    sw $zero, %lo(fort_wave_time)($at)
    lui $at, %hi(fort_way_out)
    sw $zero, %lo(fort_way_out)($at)
    lui $at, %hi(fort_outcome)
    sh $zero, %lo(fort_outcome)($at)
    lui $at, %hi(fort_start_zero_fourth)
    sw $zero, %lo(fort_start_zero_fourth)($at)
    lui $at, %hi(fort_warning_time)
    sw $zero, %lo(fort_warning_time)($at)
    lui $at, %hi(fort_target_mark_time)
    sh $zero, %lo(fort_target_mark_time)($at)
    lui $at, %hi(fort_speed)
    sh $v0, %lo(fort_speed)($at)
    lui $at, %hi(fort_unit_fading)
    sh $zero, %lo(fort_unit_fading)($at)
    lui $at, %hi(fort_hire_request)
    sh $zero, %lo(fort_hire_request)($at)
    lui $at, %hi(fort_colour_change_count)
    sw $zero, %lo(fort_colour_change_count)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $zero, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $zero, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_fade)
    sh $zero, %lo(fort_fade)($at)
    lui $at, %hi(last_fort_fade)
    sh $zero, %lo(last_fort_fade)($at)
    lui $at, %hi(fort_aim_range)
    sh $zero, %lo(fort_aim_range)($at)
    lui $at, %hi(damage_number_added)
    sh $zero, %lo(damage_number_added)($at)
    lui $at, %hi(next_fort_message)
    sh $a0, %lo(next_fort_message)($at)
    lui $at, %hi(fort_cursor_hold_time)
    sh $zero, %lo(fort_cursor_hold_time)($at)
    lui $at, %hi(fort_enemies_sent)
    sw $zero, %lo(fort_enemies_sent)($at)
    lui $at, %hi(fort_enemy_count)
    sw $zero, %lo(fort_enemy_count)($at)
    lui $at, %hi(fort_ally_count)
    sw $zero, %lo(fort_ally_count)($at)
    lui $at, %hi(fort_next_sprite)
    sh $zero, %lo(fort_next_sprite)($at)
    lui $at, %hi(fort_limit_glow)
    sh $zero, %lo(fort_limit_glow)($at)
    lui $at, %hi(fort_enemy_advance)
    sw $zero, %lo(fort_enemy_advance)($at)
    lui $at, %hi(fort_camera_turn)
    sh $zero, %lo(fort_camera_turn)($at)
    lui $at, %hi(D_8012C6DE)
    sh $zero, %lo(D_8012C6DE)($at)
    lui $at, %hi(D_8012C6E0)
    sh $zero, %lo(D_8012C6E0)($at)
    lui $at, %hi(fort_second_turn)
    sh $zero, %lo(fort_second_turn)($at)
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    ori $a3, $zero, 0x1
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B723C
     nop
    break 7
.L800B723C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B7254
     lui $at, 0x8000
    bne $v1, $at, .L800B7254
     nop
    break 6
.L800B7254:
    mflo $v1
    ori $a1, $zero, 0x100
    lui $at, %hi(D_8012C6E6)
    sh $zero, %lo(D_8012C6E6)($at)
    lui $at, %hi(D_8012C6E8)
    sh $zero, %lo(D_8012C6E8)($at)
    lui $at, %hi(fort_camera_place)
    sw $zero, %lo(fort_camera_place)($at)
    lui $at, %hi(D_8012C6F0)
    sw $zero, %lo(D_8012C6F0)($at)
    lui $at, %hi(D_8012C6F4)
    sw $zero, %lo(D_8012C6F4)($at)
    lui $at, %hi(fort_unread_vector)
    sw $zero, %lo(fort_unread_vector)($at)
    lui $at, %hi(D_8012C700)
    sw $zero, %lo(D_8012C700)($at)
    lui $at, %hi(D_8012C704)
    sw $a1, %lo(D_8012C704)($at)
    lui $at, %hi(fort_aim_angle)
    sh $zero, %lo(fort_aim_angle)($at)
    lui $at, %hi(fort_unread_angle)
    sh $zero, %lo(fort_unread_angle)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_notice)
    sh $zero, %lo(fort_notice)($at)
    lui $at, %hi(last_fort_buttons)
    sw $zero, %lo(last_fort_buttons)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(fort_start_minus_one)
    sh $a0, %lo(fort_start_minus_one)($at)
    lui $at, %hi(fort_target_unit)
    sh $a0, %lo(fort_target_unit)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $a0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $zero, %lo(fort_cursor_moved)($at)
    lui $at, %hi(fort_ground_view)
    sw $zero, %lo(fort_ground_view)($at)
    lui $at, %hi(fort_no_choice_first)
    sw $a1, %lo(fort_no_choice_first)($at)
    lui $at, %hi(fort_no_choice_second)
    sw $zero, %lo(fort_no_choice_second)($at)
    lui $at, %hi(fort_chosen_ground)
    sw $zero, %lo(fort_chosen_ground)($at)
    lui $at, %hi(fort_start_zero_second)
    sw $zero, %lo(fort_start_zero_second)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(fort_unread_size)
    sh $v0, %lo(fort_unread_size)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(fort_button_wait)
    sh $v0, %lo(fort_button_wait)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $at, %hi(fort_unread_scale)
    sw $v1, %lo(fort_unread_scale)($at)
    lui $at, %hi(D_8012C718)
    sw $v1, %lo(D_8012C718)($at)
    lui $at, %hi(D_8012C71C)
    sw $v1, %lo(D_8012C71C)($at)
    lui $at, %hi(fort_start_zero_first)
    sw $zero, %lo(fort_start_zero_first)($at)
    lui $at, %hi(fort_target_allowed)
    sh $zero, %lo(fort_target_allowed)($at)
    lui $at, %hi(hire_first_kind)
    sh $zero, %lo(hire_first_kind)($at)
    lui $at, %hi(fort_unit_too_dear)
    sh $zero, %lo(fort_unit_too_dear)($at)
    sll $v0, $a2, 16
.L800B738C:
    sra $v0, $v0, 16
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    sb $a3, 0x0($at)
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800B738C
     sll $v0, $a2, 16
    lui $s2, %hi(fort_buffers)
    addiu $s2, $s2, %lo(fort_buffers)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    ori $s1, $zero, 0x1E0
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    ori $s0, $zero, 0x1
    lui $at, %hi(D_8011CBD4)
    sb $s0, %lo(D_8011CBD4)($at)
    lui $at, %hi(D_8011CBD5)
    sb $zero, %lo(D_8011CBD5)($at)
    lui $at, %hi(D_8011CBD6)
    sb $zero, %lo(D_8011CBD6)($at)
    lui $at, %hi(D_8011CBD7)
    sb $zero, %lo(D_8011CBD7)($at)
    jal PutDrawEnv
     addu $a0, $s2, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    addiu $s3, $s2, 0x69BC
    addu $a0, $s3, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    lui $at, %hi(D_80123590)
    sb $s0, %lo(D_80123590)($at)
    lui $at, %hi(D_80123591)
    sb $zero, %lo(D_80123591)($at)
    lui $at, %hi(D_80123592)
    sb $zero, %lo(D_80123592)($at)
    lui $at, %hi(D_80123593)
    sb $zero, %lo(D_80123593)($at)
    jal PutDrawEnv
     addu $a0, $s3, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    ori $s1, $zero, 0xDC
    lui $at, %hi(D_8011CBD4)
    sb $zero, %lo(D_8011CBD4)($at)
    lui $at, %hi(D_80123590)
    sb $zero, %lo(D_80123590)($at)
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s2, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    ori $s0, $zero, 0xF0
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    addu $a0, $s3, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s2, 0x6A18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3C0
    ori $t0, $zero, 0x8
    ori $v1, $zero, 0x100
    ori $v0, $zero, 0xD8
    lui $at, %hi(D_8011CC20)
    sh $zero, %lo(D_8011CC20)($at)
    lui $at, %hi(D_8011CC22)
    sh $t0, %lo(D_8011CC22)($at)
    lui $at, %hi(D_8011CC24)
    sh $v1, %lo(D_8011CC24)($at)
    lui $at, %hi(D_8011CC26)
    sh $v0, %lo(D_8011CC26)($at)
    lui $at, %hi(D_801235DC)
    sh $zero, %lo(D_801235DC)($at)
    lui $at, %hi(D_801235DE)
    sh $t0, %lo(D_801235DE)($at)
    lui $at, %hi(D_801235E0)
    sh $v1, %lo(D_801235E0)($at)
    lui $at, %hi(D_801235E2)
    sh $v0, %lo(D_801235E2)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x3C0
    ori $a1, $zero, 0xF0
    jal GetClut
     addu $s0, $v0, $zero
    addu $a0, $s2, $zero
    andi $s0, $s0, 0xFFFF
    addu $a1, $s0, $zero
    andi $s1, $v0, 0xFFFF
    addu $a2, $s1, $zero
    lui $at, %hi(fort_current_buffer)
    sw $s3, %lo(fort_current_buffer)($at)
    jal SetupFortPackets
     addu $a3, $zero, $zero
    addu $a0, $s3, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal SetupFortPackets
     ori $a3, $zero, 0x1
    jal PlaceFirstFortUnits
     nop
    jal SetupFortPictures
     nop
    jal CreateFortMarkers
     nop
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    nop
    bne $v0, $s2, .L800B75C4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_current_buffer)
    sw $s3, %lo(fort_current_buffer)($at)
    lui $at, %hi(fort_draw_buffer)
    sw $v0, %lo(fort_draw_buffer)($at)
    j .L800B75D4
     nop
.L800B75C4:
    lui $at, %hi(fort_current_buffer)
    sw $s2, %lo(fort_current_buffer)($at)
    lui $at, %hi(fort_draw_buffer)
    sw $zero, %lo(fort_draw_buffer)($at)
.L800B75D4:
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    ori $a1, $zero, 0x1000
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B7608
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0xC
.L800B7608:
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
