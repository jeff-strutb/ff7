# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A1C4C PlaySnowboardSound
# WHAT IT DOES: Plays a sound effect on one of four channels.
# HOW: Sets the channel's volume first when one is given (commands 159 and up), then plays the sound in the middle
#      (commands 39 and up).
# Entry: the channel, the sound, the volume or 0. Exit: nothing.
.section .text.PlaySnowboardSound, "ax", @progbits
.globl PlaySnowboardSound
PlaySnowboardSound:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    beq $a2, $zero, .L800A1C84
     sw $ra, 0x18($sp)
    addiu $v0, $s0, 0x9F
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a2, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A1C84:
    addiu $v0, $s0, 0x27
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A1EB4 ReadSnowboardButtons
# WHAT IT DOES: Reads the buttons.
# HOW: Beside the held ones it keeps those that are new in this frame, and those that repeat: a new button counts at
#      once, then not for 15 frames, then in every frame.
# Entry: nothing. Exit: saucer_buttons_held held, snowboard_buttons_before those before, saucer_buttons_pressed new, snowboard_buttons_repeated
#      repeated, button_repeat_time for how many frames nothing changed.
.section .text.ReadSnowboardButtons, "ax", @progbits
.globl ReadSnowboardButtons
ReadSnowboardButtons:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    sw $ra, 0x10($sp)
    lui $at, %hi(snowboard_buttons_before)
    sw $v0, %lo(snowboard_buttons_before)($at)
    jal PadReadBoth
     addu $a0, $zero, $zero
    lui $v1, %hi(snowboard_buttons_before)
    lw $v1, %lo(snowboard_buttons_before)($v1)
    addu $a0, $v0, $zero
    lui $at, %hi(saucer_buttons_held)
    sw $a0, %lo(saucer_buttons_held)($at)
    xor $v0, $v1, $a0
    and $v0, $v0, $a0
    lui $at, %hi(saucer_buttons_pressed)
    sw $v0, %lo(saucer_buttons_pressed)($at)
    beq $v1, $a0, .L800A1F08
     nop
    lui $at, %hi(button_repeat_time)
    sw $zero, %lo(button_repeat_time)($at)
.L800A1F08:
    lui $v0, %hi(button_repeat_time)
    lw $v0, %lo(button_repeat_time)($v0)
    nop
    beq $v0, $zero, .L800A1F34
     addu $v1, $a0, $zero
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A1F2C
     nop
    addu $v1, $zero, $zero
.L800A1F2C:
    lui $v0, %hi(button_repeat_time)
    lw $v0, %lo(button_repeat_time)($v0)
.L800A1F34:
    lui $at, %hi(snowboard_buttons_repeated)
    sw $v1, %lo(snowboard_buttons_repeated)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(button_repeat_time)
    sw $v0, %lo(button_repeat_time)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A235C OpenSnowboardFrame
# WHAT IT DOES: Opens a new frame: changes over to the other ordering table and the other packets.
# HOW: The frame's number changes between 0 and 1. It chooses one of two ordering tables with 4096 entries, which is
#      emptied, and one of two stores for packets, which is filled from its start again.
# Entry: nothing. Exit: saucer_order_table and saucer_packet.
.section .text.OpenSnowboardFrame, "ax", @progbits
.globl OpenSnowboardFrame
OpenSnowboardFrame:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(snowboard_order_tables)
    addiu $v0, $v0, %lo(snowboard_order_tables)
    lui $a0, %hi(saucer_buffer)
    lw $a0, %lo(saucer_buffer)($a0)
    sw $ra, 0x10($sp)
    xori $a0, $a0, 0x1
    lui $at, %hi(saucer_buffer)
    sw $a0, %lo(saucer_buffer)($at)
    sll $a0, $a0, 14
    addu $a0, $a0, $v0
    lui $at, %hi(saucer_order_table)
    sw $a0, %lo(saucer_order_table)($at)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lui $v1, %hi(saucer_buffer)
    lw $v1, %lo(saucer_buffer)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(snowboard_packets)
    addiu $v1, $v1, %lo(snowboard_packets)
    addu $v0, $v0, $v1
    lui $at, %hi(saucer_packet)
    sw $v0, %lo(saucer_packet)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A23DC CloseSnowboardFrame
# WHAT IT DOES: Closes the frame: waits for the drawing and the screen, shows the frame before and draws this one.
# HOW: In the pause it waits for two screens. The table is drawn from its last entry, the deepest one.
# Entry: nothing. Exit: nothing.
.section .text.CloseSnowboardFrame, "ax", @progbits
.globl CloseSnowboardFrame
CloseSnowboardFrame:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(saucer_is_race_paused)
    lh $a0, %lo(saucer_is_race_paused)($a0)
    nop
    sltu $a0, $zero, $a0
    jal VSync
     sll $a0, $a0, 1
    lui $v0, %hi(saucer_buffer)
    lw $v0, %lo(saucer_buffer)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(snowboard_draw_environments)
    addiu $v0, $v0, %lo(snowboard_draw_environments)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(saucer_buffer)
    lw $v0, %lo(saucer_buffer)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(snowboard_display_environments)
    addiu $v0, $v0, %lo(snowboard_display_environments)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(saucer_buffer)
    lw $a0, %lo(saucer_buffer)($a0)
    lui $v0, %hi(snowboard_order_table_ends)
    addiu $v0, $v0, %lo(snowboard_order_table_ends)
    sll $a0, $a0, 14
    jal DrawOTag
     addu $a0, $a0, $v0
    lui $at, %hi(snowboard_frame_unread)
    sh $zero, %lo(snowboard_frame_unread)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
