# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A1CC4 ResetSnowboardSound
# WHAT IT DOES: Sets the sound driver back, before a race and at the end of the game.
# HOW: Hands the first piece of the sound file over, then sets the volumes, the pitch and the four effect channels
#      back.
# Entry: nothing. Exit: nothing.
.section .text.ResetSnowboardSound, "ax", @progbits
.globl ResetSnowboardSound
ResetSnowboardSound:
    addiu $sp, $sp, -0x20
    lui $a0, 0x801F
    ori $a0, $a0, 0x8000
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $v0, %hi(saucer_quiet_sound_offset)
    lw $v0, %lo(saucer_quiet_sound_offset)($v0)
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

# @routine snobo2 800A1DBC FadeSnowboardSounds
# WHAT IT DOES: Lets the sound effects and the music fade out in 30 frames.
# HOW: Two commands for the sound driver, 185 for the effects and 193 for the music, each with 30 frames and the
#      volume 0.
# Entry: nothing. Exit: nothing.
.section .text.FadeSnowboardSounds, "ax", @progbits
.globl FadeSnowboardSounds
FadeSnowboardSounds:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xB9
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1E
    sw $ra, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC1
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A1E30 PlaySnowboardSong
# WHAT IT DOES: Starts the race's music, which gets loud in 300 frames.
# HOW: Command 16 plays the second of the three pieces of the sound file; command 194 brings its volume from 0 to
#      127.
# Entry: nothing. Exit: nothing.
.section .text.PlaySnowboardSong, "ax", @progbits
.globl PlaySnowboardSong
PlaySnowboardSong:
    addiu $sp, $sp, -0x18
    lui $a0, 0x801F
    ori $a0, $a0, 0x8000
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $v0, %hi(saucer_race_music_offset)
    lw $v0, %lo(saucer_race_music_offset)($v0)
    ori $v1, $zero, 0x10
    sw $ra, 0x14($sp)
    sh $v1, 0x0($s0)
    addu $v0, $v0, $a0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC2
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x12C
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1F58 LoadSaucerSounds
# WHAT IT DOES: Loads the file with the sounds and waits for it.
# HOW: Starts the reading with no routine to call at its end, then asks the disc driver again and again until it is
#      done.
# Entry: nothing. Exit: the file is at 801F8000.
.section .text.LoadSaucerSounds, "ax", @progbits
.globl LoadSaucerSounds
LoadSaucerSounds:
    addiu $sp, $sp, -0x18
    lui $a2, 0x801F
    ori $a2, $a2, 0x8000
    lui $a0, %hi(saucer_sound_file)
    lw $a0, %lo(saucer_sound_file)($a0)
    lui $a1, %hi(D_800B8264)
    lw $a1, %lo(D_800B8264)($a1)
    sw $ra, 0x10($sp)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A1F80:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1F80
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A1FA0 LoadSaucerPictures
# WHAT IT DOES: Loads the file with the pictures and puts all of them (18, or 17 in the Japanese release) with their palettes into the video memory.
# HOW: A table gives where each picture begins.
# Entry: nothing. Exit: nothing.
.section .text.LoadSaucerPictures, "ax", @progbits
.globl LoadSaucerPictures
LoadSaucerPictures:
    addiu $sp, $sp, -0x38
    lui $a2, 0x8012
    lui $a0, %hi(saucer_picture_file)
    lw $a0, %lo(saucer_picture_file)($a0)
    lui $a1, %hi(D_800B826C)
    lw $a1, %lo(D_800B826C)($a1)
    addu $a3, $zero, $zero
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal DiscReadPacked
     sw $s0, 0x28($sp)
.L800A1FD0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1FD0
     addu $s1, $zero, $zero
    lui $s2, 0x8012
    lui $s0, %hi(saucer_picture_offsets)
    addiu $s0, $s0, %lo(saucer_picture_offsets)
.L800A1FEC:
    lw $a0, 0x0($s0)
    jal OpenTIM
     addu $a0, $a0, $s2
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $a0, 0x1C($sp)
    lw $a1, 0x20($sp)
    jal LoadImage
     addiu $s0, $s0, 0x4
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    jal LoadImage
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x12
    bne $v0, $zero, .L800A1FEC
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800A2050 LoadSaucerEffects
# WHAT IT DOES: Loads the file with the effects, waits for it and hands it to their setup.
# HOW: Starts the reading with no routine to call at its end, then asks the disc driver again and again until it is
#      done. The setup turns the offsets in the file into addresses.
# Entry: nothing. Exit: the file is at 80178000.
.section .text.LoadSaucerEffects, "ax", @progbits
.globl LoadSaucerEffects
LoadSaucerEffects:
    addiu $sp, $sp, -0x18
    lui $a2, 0x8017
    ori $a2, $a2, 0x8000
    lui $a0, %hi(saucer_effect_file)
    lw $a0, %lo(saucer_effect_file)($a0)
    lui $a1, %hi(D_800B8274)
    lw $a1, %lo(D_800B8274)($a1)
    sw $ra, 0x10($sp)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A2078:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2078
     lui $a0, 0x8017
    jal PrepareSnowboardModels
     ori $a0, $a0, 0x8000
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
