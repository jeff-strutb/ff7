# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B7630 DoNothingForFort
# WHAT IT DOES: Nothing. Only its address is taken.
# HOW: Its body is empty. The two routines that load a file hand it to the disc driver as the routine to call when
#      the file is there.
# Entry: nothing. Exit: nothing.
.section .text.DoNothingForFort, "ax", @progbits
.globl DoNothingForFort
DoNothingForFort:
    jr $ra
     nop

# @routine condor 800B7638 BeginFortEnding
# WHAT IT DOES: Gets the battle ready for its ending.
# HOW: Ends the sounds on all four channels, lets the units wait, puts the message above the screen and dims the map.
# Entry: nothing. Exit: chosen_fort_unit is -1, fort_state_time is 0.
.section .text.BeginFortEnding, "ax", @progbits
.globl BeginFortEnding
BeginFortEnding:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0x28
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x40
    sw $ra, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, -0x1
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    addiu $v0, $zero, -0x20
    lui $at, %hi(fort_paused)
    sh $a1, %lo(fort_paused)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800B775C
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800B7768
     ori $v0, $zero, 0x2
.L800B775C:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
.L800B7768:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B779C BeginFortDefeat
# WHAT IT DOES: Starts the ending of a battle that is lost.
# HOW: Shows message 7 with one piece of music in the last battle, number 6, and with another in all others.
# Entry: nothing. Exit: fort_state is state 11.
.section .text.BeginFortDefeat, "ax", @progbits
.globl BeginFortDefeat
BeginFortDefeat:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginFortEnding
     nop
    lui $v1, %hi(fort_battle_number)
    lh $v1, %lo(fort_battle_number)($v1)
    ori $v0, $zero, 0x7
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800B7810
     lui $a0, 0x8018
    lui $v1, %hi(D_80188008)
    lw $v1, %lo(D_80188008)($v1)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B77F0
     ori $a0, $a0, 0x8000
    addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B77F0:
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addu $v0, $v1, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L800B7850
     nop
.L800B7810:
    lui $a0, %hi(D_80188010)
    lw $a0, %lo(D_80188010)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B7834
     lui $v1, 0x8018
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B7834:
    ori $v1, $v1, 0x8000
    ori $v0, $zero, 0x10
    addu $v1, $a0, $v1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
.L800B7850:
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B7874 BeginFortFrame
# WHAT IT DOES: Shows the frame that is drawn and starts the next one.
# HOW: Loads the digits of new damage numbers and the next message, whose lines stand in two sheets of 16. Waits for the
#      picture's end, shows one draw buffer while the packets of the other are drawn, and changes them over. The screen
#      is cleared when only the outlines of the ground are drawn, and behind the help.
# Entry: nothing. Exit: fort_current_buffer and fort_draw_buffer are the buffer to fill, next_fort_message is -1.
.section .text.BeginFortFrame, "ax", @progbits
.globl BeginFortFrame
BeginFortFrame:
    lui $v0, %hi(damage_number_added)
    lh $v0, %lo(damage_number_added)($v0)
    addiu $sp, $sp, -0x20
    beq $v0, $zero, .L800B78D4
     sw $ra, 0x18($sp)
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $a1, %hi(damage_number_pixels)
    addiu $a1, $a1, %lo(damage_number_pixels)
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xB0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(damage_number_added)
    sh $zero, %lo(damage_number_added)($at)
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
.L800B78D4:
    lui $a1, %hi(next_fort_message)
    lh $a1, %lo(next_fort_message)($a1)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800B7960
     addu $v1, $a1, $zero
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    slti $v0, $a1, 0x10
    beq $v0, $zero, .L800B7938
     lui $v0, 0x8019
    ori $v0, $v0, 0x40
    sll $a1, $a1, 11
    j .L800B794C
     addu $a1, $a1, $v0
.L800B7938:
    lui $v0, 0x801A
    ori $v0, $v0, 0x40
    andi $a1, $v1, 0xF
    sll $a1, $a1, 11
    or $a1, $a1, $v0
.L800B794C:
    jal LoadImage
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
.L800B7960:
    jal VSync
     ori $a0, $zero, 0x1
    lui $at, %hi(fort_work_time)
    sw $v0, %lo(fort_work_time)($at)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v1, %hi(fort_shown_frames)
    lw $v1, %lo(fort_shown_frames)($v1)
    lui $a0, %hi(D_80123578)
    addiu $a0, $a0, %lo(D_80123578)
    lui $at, %hi(fort_frame_time)
    sw $v0, %lo(fort_frame_time)($at)
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800B79A8
     nop
    addiu $a0, $a0, -0x69BC
.L800B79A8:
    jal PutDrawEnv
     nop
    lui $v0, %hi(fort_shown_frames)
    lw $v0, %lo(fort_shown_frames)($v0)
    lui $a0, %hi(D_801235D4)
    addiu $a0, $a0, %lo(D_801235D4)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B79D0
     nop
    addiu $a0, $a0, -0x69BC
.L800B79D0:
    jal PutDispEnv
     nop
    lui $v1, %hi(fort_ground_view)
    lw $v1, %lo(fort_ground_view)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B7A00
     ori $v0, $zero, 0xE
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    bne $v1, $v0, .L800B7A2C
     nop
.L800B7A00:
    lui $v0, %hi(fort_shown_frames)
    lw $v0, %lo(fort_shown_frames)($v0)
    lui $a0, %hi(D_80123578)
    addiu $a0, $a0, %lo(D_80123578)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B7A20
     addu $a1, $zero, $zero
    addiu $a0, $a0, -0x69BC
.L800B7A20:
    addu $a2, $zero, $zero
    jal ClearImage
     ori $a3, $zero, 0x30
.L800B7A2C:
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    jal DrawOTag
     addiu $a0, $a0, 0x406C
    lui $v1, %hi(fort_blink_time)
    lhu $v1, %lo(fort_blink_time)($v1)
    lui $v0, %hi(fort_shown_frames)
    lw $v0, %lo(fort_shown_frames)($v0)
    lui $a0, %hi(fort_ground_view)
    lw $a0, %lo(fort_ground_view)($a0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_shown_frames)
    sw $v0, %lo(fort_shown_frames)($at)
    lui $at, %hi(fort_blink_time)
    sh $v1, %lo(fort_blink_time)($at)
    beq $a0, $zero, .L800B7A7C
     nop
    jal ChooseFortGround
     nop
.L800B7A7C:
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    lui $v1, %hi(fort_buffers)
    addiu $v1, $v1, %lo(fort_buffers)
    bne $v0, $v1, .L800B7AB0
     addiu $v0, $v1, 0x69BC
    lui $at, %hi(fort_current_buffer)
    sw $v0, %lo(fort_current_buffer)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_draw_buffer)
    sw $v0, %lo(fort_draw_buffer)($at)
    j .L800B7AC0
     nop
.L800B7AB0:
    lui $at, %hi(fort_current_buffer)
    sw $v1, %lo(fort_current_buffer)($at)
    lui $at, %hi(fort_draw_buffer)
    sw $zero, %lo(fort_draw_buffer)($at)
.L800B7AC0:
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    ori $a1, $zero, 0x1000
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    jal UpdateFortBrightness
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B7AEC UpdateFortBattle
# WHAT IT DOES: Runs one frame of the battle: the enemies, the units, the end of the battle and the panels.
# HOW: In the states in which the cursor walks to a unit or a unit is placed or aimed, nothing moves. Else, while no
#      menu is open, the time runs, enemies come and the ring of units can open. The units and the shots move on; in the
#      first part of the battle only their animations do. The battle is won when no enemy is left, and lost when no own
#      unit is left and the money is below 400.
# Entry: nothing. Exit: fort_outcome is 1 when the battle is won and 2 when it is lost.
.section .text.UpdateFortBattle, "ax", @progbits
.globl UpdateFortBattle
UpdateFortBattle:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal BeginFortFrame
     sw $s0, 0x10($sp)
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800B7B38
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0340)
    addiu $at, $at, %lo(D_800A0340)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B7B38:
    lui $v0, %hi(fort_paused)
    lh $v0, %lo(fort_paused)($v0)
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800B7CBC
     ori $v0, $zero, 0x9
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B7CBC
     ori $v0, $zero, 0x9
    lui $v0, %hi(fort_minute_frames)
    lhu $v0, %lo(fort_minute_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_minute_frames)
    sh $v0, %lo(fort_minute_frames)($at)
    lui $v0, %hi(fort_minute_frames)
    lhu $v0, %lo(fort_minute_frames)($v0)
    nop
    sltiu $v0, $v0, 0xE10
    bne $v0, $zero, .L800B7BBC
     nop
    lui $v0, %hi(fort_minutes)
    lhu $v0, %lo(fort_minutes)($v0)
    lui $at, %hi(fort_minute_frames)
    sh $zero, %lo(fort_minute_frames)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_minutes)
    sh $v0, %lo(fort_minutes)($at)
.L800B7BBC:
    jal SendFortEnemies
     nop
    lui $v0, %hi(fort_hire_request)
    lh $v0, %lo(fort_hire_request)($v0)
    nop
    beq $v0, $zero, .L800B7CB0
     nop
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    lui $at, %hi(fort_hire_request)
    sh $zero, %lo(fort_hire_request)($at)
    bne $v0, $zero, .L800B7CB0
     nop
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800B7CB0
     nop
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    slti $v0, $v0, 0x15
    beq $v0, $zero, .L800B7C84
     ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    jal OpenHireWheel
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800B7CB0
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    j .L800B7CB0
     nop
.L800B7C84:
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800B7CB0:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x9
.L800B7CBC:
    beq $v1, $v0, .L800B7D30
     nop
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800B7D30
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    beq $v1, $v0, .L800B7D04
     addu $s1, $zero, $zero
    jal UpdateFortUnits
     nop
    jal UpdateFortEffects
     nop
    j .L800B7D30
     nop
.L800B7D04:
    lui $s0, %hi(fort_units)
    addiu $s0, $s0, %lo(fort_units)
.L800B7D0C:
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800B7D24
     addiu $s1, $s1, 0x1
    jal AnimateFortUnit
     addu $a0, $s0, $zero
.L800B7D24:
    slti $v0, $s1, 0x28
    bne $v0, $zero, .L800B7D0C
     addiu $s0, $s0, 0x78
.L800B7D30:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800B7EA0
     nop
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800B7DE4
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    beq $v1, $v0, .L800B7DE4
     nop
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    nop
    bne $v0, $zero, .L800B7D9C
     nop
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800B7D9C
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_outcome)
    sh $v0, %lo(fort_outcome)($at)
.L800B7D9C:
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    bne $v0, $zero, .L800B7DE4
     nop
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800B7DE4
     nop
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    nop
    sltiu $v0, $v0, 0x190
    beq $v0, $zero, .L800B7DE4
     ori $v0, $zero, 0x2
    lui $at, %hi(fort_outcome)
    sh $v0, %lo(fort_outcome)($at)
.L800B7DE4:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800B7EA0
     nop
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800B7EA0
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_outcome)
    lh $v1, %lo(fort_outcome)($v1)
    nop
    bne $v1, $v0, .L800B7E90
     ori $v0, $zero, 0x2
    jal BeginFortEnding
     nop
    lui $a0, 0x8018
    lui $v1, %hi(D_80188004)
    lw $v1, %lo(D_80188004)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800B7E58
     ori $a0, $a0, 0x8000
    addiu $v0, $zero, -0x4
    and $v1, $v1, $v0
    addiu $v1, $v1, 0x4
.L800B7E58:
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addu $v0, $v1, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $v1, %hi(fort_outcome)
    lh $v1, %lo(fort_outcome)($v1)
    ori $v0, $zero, 0x2
.L800B7E90:
    bne $v1, $v0, .L800B7EA0
     nop
    jal BeginFortDefeat
     nop
.L800B7EA0:
    jal DrawFortPanels
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table condor 800A0340 D_800A0340
.section .rodata.D_800A0340, "a", @progbits
.globl D_800A0340
D_800A0340:
    .word .L800B7D30
    .word .L800B7D30
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7D30
    .word .L800B7D30
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7B38
    .word .L800B7D30
