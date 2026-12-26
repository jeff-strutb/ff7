# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A2860 StartCoasterSounds
# WHAT IT DOES: Starts the ride's music, and the noise of the car without any volume.
# HOW: Six commands to the sound driver: the loaded song, three settings of the music, then the volume of the channel of
#      sound 375 before that sound is started on it.
# Entry: nothing. Exit: nothing.
.section .text.StartCoasterSounds, "ax", @progbits
.globl StartCoasterSounds
StartCoasterSounds:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    lui $v1, %hi(coaster_song)
    lw $v1, %lo(coaster_song)($v1)
    ori $v0, $zero, 0x10
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x7F
    ori $v0, $zero, 0xC0
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB8
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xBC
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA2
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x177
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A29AC PlayCoasterSound
# WHAT IT DOES: Plays a sound of the ride.
# HOW: Two channels take turns, so that a sound does not cut off the one before it.
# Entry: the number of the sound. Exit: coaster_sound_channel is the channel that was used.
.section .text.PlayCoasterSound, "ax", @progbits
.globl PlayCoasterSound
PlayCoasterSound:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(coaster_sound_channel)
    addiu $s1, $s1, %lo(coaster_sound_channel)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($s1)
    addu $s2, $a0, $zero
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A2A2C
     sb $v0, 0x0($s1)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xB0
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x28
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800A2A2C:
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A2A84
     ori $v0, $zero, 0xB1
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800A2A84:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A2AA0 SetBeamSound
# WHAT IT DOES: Makes the noise of the beams: it starts it, sets how loud it is, and stops it.
# HOW: Sound 555 is started when there was no volume before. A volume of 0 plays sound 0 in its place, which ends it.
# Entry: the volume, 0 when the beams are off. Exit: coaster_last_beam_volume is the volume for the next call.
.section .text.SetBeamSound, "ax", @progbits
.globl SetBeamSound
SetBeamSound:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(coaster_last_beam_volume)
    addiu $s1, $s1, %lo(coaster_last_beam_volume)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L800A2AFC
     addu $s0, $a0, $zero
    andi $v0, $s0, 0xFF
    beq $v0, $zero, .L800A2B30
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x22B
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800A2AFC:
    andi $s0, $s0, 0xFF
    beq $s0, $zero, .L800A2B30
     ori $v0, $zero, 0xB3
    lui $at, %hi(coaster_beam_volume)
    sw $s0, %lo(coaster_beam_volume)($at)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    j .L800A2B60
     sw $s0, 0x0($s1)
.L800A2B30:
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $at, %hi(coaster_last_beam_volume)
    sw $zero, %lo(coaster_last_beam_volume)($at)
.L800A2B60:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A2B78 SetCoasterVolumes
# WHAT IT DOES: Sends the volumes of the car's noise and of the beams to the sound driver, once a frame.
# HOW: Two commands, one for each channel.
# Entry: nothing. Exit: nothing.
.section .text.SetCoasterVolumes, "ax", @progbits
.globl SetCoasterVolumes
SetCoasterVolumes:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $v1, %hi(coaster_car_volume)
    lw $v1, %lo(coaster_car_volume)($v1)
    ori $v0, $zero, 0xA2
    sw $ra, 0x14($sp)
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(coaster_beam_volume)
    lw $v1, %lo(coaster_beam_volume)($v1)
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
