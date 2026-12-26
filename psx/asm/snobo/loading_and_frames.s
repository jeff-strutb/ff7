# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A1300 PlaySnowboardSound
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
    beq $a2, $zero, .L800A1338
     sw $ra, 0x18($sp)
    addiu $v0, $s0, 0x9F
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a2, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A1338:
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

# @routine snobo 800A1378 ResetSnowboardSound
# WHAT IT DOES: Sets the sound driver back when the game ends.
# HOW: Hands the first piece of the sound file over again, then sets the volumes, the pitch and the four effect
#      channels back.
# Entry: nothing. Exit: nothing.
.section .text.ResetSnowboardSound, "ax", @progbits
.globl ResetSnowboardSound
ResetSnowboardSound:
    addiu $sp, $sp, -0x20
    lui $a0, 0x801F
    ori $a0, $a0, 0xC000
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $v0, %hi(first_sound_offset)
    lw $v0, %lo(first_sound_offset)($v0)
    ori $v1, $zero, 0x10
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sh $v1, 0x0($s0)
    addu $v0, $v0, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s1, $zero, 0x7F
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
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A1470 ReadSnowboardButtons
# WHAT IT DOES: Reads the buttons.
# HOW: Beside the held ones it keeps those that are new in this frame, and those that repeat: a new button counts at
#      once, then not for 15 frames, then in every frame.
# Entry: nothing. Exit: snowboard_buttons_held held, snowboard_buttons_before those before, snowboard_buttons_pressed new, snowboard_buttons_repeated
#      repeated, button_repeat_time for how many frames nothing changed.
.section .text.ReadSnowboardButtons, "ax", @progbits
.globl ReadSnowboardButtons
ReadSnowboardButtons:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    sw $ra, 0x10($sp)
    lui $at, %hi(snowboard_buttons_before)
    sw $v0, %lo(snowboard_buttons_before)($at)
    jal PadReadBoth
     addu $a0, $zero, $zero
    lui $v1, %hi(snowboard_buttons_before)
    lw $v1, %lo(snowboard_buttons_before)($v1)
    addu $a0, $v0, $zero
    lui $at, %hi(snowboard_buttons_held)
    sw $a0, %lo(snowboard_buttons_held)($at)
    xor $v0, $v1, $a0
    and $v0, $v0, $a0
    lui $at, %hi(snowboard_buttons_pressed)
    sw $v0, %lo(snowboard_buttons_pressed)($at)
    beq $v1, $a0, .L800A14C4
     nop
    lui $at, %hi(button_repeat_time)
    sw $zero, %lo(button_repeat_time)($at)
.L800A14C4:
    lui $v0, %hi(button_repeat_time)
    lw $v0, %lo(button_repeat_time)($v0)
    nop
    beq $v0, $zero, .L800A14F0
     addu $v1, $a0, $zero
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A14E8
     nop
    addu $v1, $zero, $zero
.L800A14E8:
    lui $v0, %hi(button_repeat_time)
    lw $v0, %lo(button_repeat_time)($v0)
.L800A14F0:
    lui $at, %hi(snowboard_buttons_repeated)
    sw $v1, %lo(snowboard_buttons_repeated)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(button_repeat_time)
    sw $v0, %lo(button_repeat_time)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A1514 LoadSnowboardSounds
# WHAT IT DOES: Loads the file with the sounds and waits for it.
# HOW: A table has the file's sector and size. The reading is started, and then the routine asks again and again
#      whether it is over; nothing else is done meanwhile.
# Entry: nothing. Exit: the file is at 801FC000.
.section .text.LoadSnowboardSounds, "ax", @progbits
.globl LoadSnowboardSounds
LoadSnowboardSounds:
    addiu $sp, $sp, -0x18
    lui $a2, 0x801F
    ori $a2, $a2, 0xC000
    lui $a0, %hi(snowboard_sound_file)
    lw $a0, %lo(snowboard_sound_file)($a0)
    lui $a1, %hi(D_800BFD78)
    lw $a1, %lo(D_800BFD78)($a1)
    sw $ra, 0x10($sp)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A153C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A153C
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A155C LoadSnowboardPictures
# WHAT IT DOES: Loads the file with the pictures and puts all seven into the video memory.
# HOW: A table gives where each picture begins. One with a palette sends that too.
# Entry: nothing. Exit: nothing.
.section .text.LoadSnowboardPictures, "ax", @progbits
.globl LoadSnowboardPictures
LoadSnowboardPictures:
    addiu $sp, $sp, -0x38
    lui $a2, 0x8012
    lui $a0, %hi(snowboard_picture_file)
    lw $a0, %lo(snowboard_picture_file)($a0)
    lui $a1, %hi(D_800BFD80)
    lw $a1, %lo(D_800BFD80)($a1)
    addu $a3, $zero, $zero
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal DiscReadPacked
     sw $s0, 0x28($sp)
.L800A158C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A158C
     addu $s1, $zero, $zero
    lui $s2, 0x8012
    lui $s0, %hi(snowboard_picture_offsets)
    addiu $s0, $s0, %lo(snowboard_picture_offsets)
.L800A15A8:
    lw $a0, 0x0($s0)
    jal OpenTIM
     addu $a0, $a0, $s2
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $a0, 0x1C($sp)
    lw $a1, 0x20($sp)
    jal LoadImage
     nop
    lw $a0, 0x14($sp)
    nop
    beq $a0, $zero, .L800A15E8
     addiu $s0, $s0, 0x4
    lw $a1, 0x18($sp)
    jal LoadImage
     nop
.L800A15E8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L800A15A8
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo 800A1624 LoadSnowboardEffects
# WHAT IT DOES: Loads the file with the models, waits for it and hands it to their setup.
# HOW: A table has the file's sector and size, and the routine asks until the reading is over. The file holds models,
#      whose addresses the setup turns into real ones.
# Entry: nothing. Exit: the file is at 80180000.
.section .text.LoadSnowboardEffects, "ax", @progbits
.globl LoadSnowboardEffects
LoadSnowboardEffects:
    addiu $sp, $sp, -0x18
    lui $a2, 0x8018
    lui $a0, %hi(snowboard_effect_file)
    lw $a0, %lo(snowboard_effect_file)($a0)
    lui $a1, %hi(D_800BFD88)
    lw $a1, %lo(D_800BFD88)($a1)
    sw $ra, 0x10($sp)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A1648:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1648
     nop
    jal PrepareSnowboardModels
     lui $a0, 0x8018
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A1670 OpenSnowboardFrame
# WHAT IT DOES: Opens a new frame: changes over to the other ordering table and the other packets.
# HOW: The frame's number changes between 0 and 1. It chooses one of two ordering tables with 4096 entries, which is
#      emptied, and one of two stores for packets, which is filled from its start again.
# Entry: nothing. Exit: snowboard_order_table and snowboard_packet.
.section .text.OpenSnowboardFrame, "ax", @progbits
.globl OpenSnowboardFrame
OpenSnowboardFrame:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(snowboard_order_tables)
    addiu $v0, $v0, %lo(snowboard_order_tables)
    lui $a0, %hi(snowboard_buffer)
    lw $a0, %lo(snowboard_buffer)($a0)
    sw $ra, 0x10($sp)
    xori $a0, $a0, 0x1
    lui $at, %hi(snowboard_buffer)
    sw $a0, %lo(snowboard_buffer)($at)
    sll $a0, $a0, 14
    addu $a0, $a0, $v0
    lui $at, %hi(snowboard_order_table)
    sw $a0, %lo(snowboard_order_table)($at)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lui $v1, %hi(snowboard_buffer)
    lw $v1, %lo(snowboard_buffer)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(snowboard_packets)
    addiu $v1, $v1, %lo(snowboard_packets)
    addu $v0, $v0, $v1
    lui $at, %hi(snowboard_packet)
    sw $v0, %lo(snowboard_packet)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A16F0 CloseSnowboardFrame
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
    lui $a0, %hi(is_race_paused)
    lh $a0, %lo(is_race_paused)($a0)
    nop
    sltu $a0, $zero, $a0
    jal VSync
     sll $a0, $a0, 1
    lui $v0, %hi(snowboard_buffer)
    lw $v0, %lo(snowboard_buffer)($v0)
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
    lui $v0, %hi(snowboard_buffer)
    lw $v0, %lo(snowboard_buffer)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(snowboard_display_environments)
    addiu $v0, $v0, %lo(snowboard_display_environments)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(snowboard_buffer)
    lw $a0, %lo(snowboard_buffer)($a0)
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
