# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B6348 ResetWorldMusic
# WHAT IT DOES: Keeps the pieces of music that came with the map's first file.
# HOW: Copies 32 KB from the place its word 5 names, and works out where each of the seven pieces starts. No piece
#      plays yet and the music is held.
# Entry: the file. Exit: nothing.
.section .text.ResetWorldMusic, "ax", @progbits
.globl ResetWorldMusic
ResetWorldMusic:
    addu $a1, $zero, $zero
    lw $v0, 0x14($a0)
    lui $a2, %hi(world_music_data)
    addiu $a2, $a2, %lo(world_music_data)
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v1, $a0, $v0
.L800B6364:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a2)
    slti $v0, $a1, 0x2000
    bne $v0, $zero, .L800B6364
     addiu $a2, $a2, 0x4
    addu $a1, $zero, $zero
    lui $t0, %hi(world_music_data)
    addiu $t0, $t0, %lo(world_music_data)
    lui $a3, %hi(world_music_pieces)
    addiu $a3, $a3, %lo(world_music_pieces)
    addu $a2, $a0, $zero
.L800B6398:
    lw $v0, 0x14($a2)
    addiu $a2, $a2, 0x4
    lw $v1, 0x14($a0)
    addiu $a1, $a1, 0x1
    subu $v0, $v0, $v1
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    sw $v0, 0x0($a3)
    slti $v0, $a1, 0x7
    bne $v0, $zero, .L800B6398
     addiu $a3, $a3, 0x4
    lui $at, %hi(world_music_may_change)
    sw $zero, %lo(world_music_may_change)($at)
    lui $at, %hi(world_music)
    sw $zero, %lo(world_music)($at)
    jr $ra
     nop

# @routine world 800B63E0 SetWorldMusicChangeOn
# WHAT IT DOES: Lets the music change with the place, or holds it.
# HOW: Keeps the switch.
# Entry: 1 or 0. Exit: nothing.
.section .text.SetWorldMusicChangeOn, "ax", @progbits
.globl SetWorldMusicChangeOn
SetWorldMusicChangeOn:
    lui $at, %hi(world_music_may_change)
    sw $a0, %lo(world_music_may_change)($at)
    jr $ra
     nop

# @routine world 800B63F0 PlayWorldMusic
# WHAT IT DOES: Starts a piece of music of the world map.
# HOW: Unless the music is held, sends command 24 for piece 1, 20 for another piece after piece 1, and 16
#      otherwise. The number is kept in any case, and the one before it too.
# Entry: the piece, 1 to 7. Exit: nothing.
.section .text.PlayWorldMusic, "ax", @progbits
.globl PlayWorldMusic
PlayWorldMusic:
    lui $v0, %hi(world_music_may_change)
    lw $v0, %lo(world_music_may_change)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $v0, $zero, .L800B6474
     sw $ra, 0x14($sp)
    lui $a1, %hi(sound_command)
    addiu $a1, $a1, %lo(sound_command)
    ori $a0, $zero, 0x1
    beq $s0, $a0, .L800B6440
     ori $v0, $zero, 0x18
    lui $v0, %hi(world_music)
    lw $v0, %lo(world_music)($v0)
    nop
    bne $v0, $a0, .L800B6438
     ori $v1, $zero, 0x10
    ori $v1, $zero, 0x14
.L800B6438:
    j .L800B6444
     sh $v1, 0x0($a1)
.L800B6440:
    sh $v0, 0x0($a1)
.L800B6444:
    sll $v0, $s0, 2
    lui $at, %hi(D_801159BC)
    addiu $at, $at, %lo(D_801159BC)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800B6474:
    lui $v0, %hi(world_music)
    lw $v0, %lo(world_music)($v0)
    lui $at, %hi(world_music)
    sw $s0, %lo(world_music)($at)
    lui $at, %hi(previous_world_music)
    sw $v0, %lo(previous_world_music)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B64A0 RestartWorldMusic
# WHAT IT DOES: Starts the present piece of music again.
# HOW: Hands its number to PlayWorldMusic.
# Entry: nothing. Exit: nothing.
.section .text.RestartWorldMusic, "ax", @progbits
.globl RestartWorldMusic
RestartWorldMusic:
    lui $a0, %hi(world_music)
    lw $a0, %lo(world_music)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlayWorldMusic
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B64C8 GetWorldMusic
# WHAT IT DOES: Gives the piece of music that plays.
# HOW: Reads world_music.
# Entry: nothing. Exit: the piece's number.
.section .text.GetWorldMusic, "ax", @progbits
.globl GetWorldMusic
GetWorldMusic:
    lui $v0, %hi(world_music)
    lw $v0, %lo(world_music)($v0)
    jr $ra
     nop

# @routine world 800B64D8 PlayWorldSound
# WHAT IT DOES: Plays a sound effect.
# HOW: Sound command 48.
# Entry: the sound's number. Exit: nothing.
.section .text.PlayWorldSound, "ax", @progbits
.globl PlayWorldSound
PlayWorldSound:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B650C EndWorldSounds
# WHAT IT DOES: Ends the sounds of the world map.
# HOW: Sound commands 241, 228 and 188, the last two with 0.
# Entry: nothing. Exit: nothing.
.section .text.EndWorldSounds, "ax", @progbits
.globl EndWorldSounds
EndWorldSounds:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xF1
    sw $ra, 0x14($sp)
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0xE4
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xBC
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6570 SetWorldMusicVolume
# WHAT IT DOES: Sets the volume of the music.
# HOW: Sound command 192.
# Entry: the volume. Exit: nothing.
.section .text.SetWorldMusicVolume, "ax", @progbits
.globl SetWorldMusicVolume
SetWorldMusicVolume:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xC0
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B65A4 SlideWorldVehiclePitch
# WHAT IT DOES: Sends sound command 189 with two numbers.
# HOW: Fills the command and calls the driver.
# Entry: the two numbers. Exit: nothing.
.section .text.SlideWorldVehiclePitch, "ax", @progbits
.globl SlideWorldVehiclePitch
SlideWorldVehiclePitch:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xBD
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B65E0 SetWorldVehicleSound
# WHAT IT DOES: Plays the lasting sound of a vehicle, or stops it.
# HOW: A sound starts only when its number is above that of the one that plays. The negative of the one that plays
#      stops it, with commands 241 and 188.
# Entry: the sound's number, or its negative. Exit: nothing.
.section .text.SetWorldVehicleSound, "ax", @progbits
.globl SetWorldVehicleSound
SetWorldVehicleSound:
    lui $v1, %hi(world_vehicle_sound)
    lw $v1, %lo(world_vehicle_sound)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800B662C
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x20
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(world_vehicle_sound)
    sw $a0, %lo(world_vehicle_sound)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    j .L800B6660
     nop
.L800B662C:
    subu $v0, $zero, $v1
    bne $a0, $v0, .L800B6668
     ori $v0, $zero, 0xF1
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $at, %hi(world_vehicle_sound)
    sw $zero, %lo(world_vehicle_sound)($at)
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0xBC
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
.L800B6660:
    jal RunSoundCommand
     nop
.L800B6668:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
