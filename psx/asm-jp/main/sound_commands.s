# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002B1A4 CommandSongPlay
# WHAT IT DOES: Command 16: plays a song.
# HOW: The battle song is kept if it plays. A song that was kept goes on where it was; any other starts
#      from the beginning.
# Entry: the song, its size, its number. Exit: the music.
.section .text.CommandSongPlay, "ax", @progbits
.globl CommandSongPlay
CommandSongPlay:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $a0, 0x4($s0)
    lw $a1, 0x8($s0)
    jal SongCopyIn
     nop
    lui $v1, %hi(D_8009979E)
    lhu $v1, %lo(D_8009979E)($v1)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L8002B208
     nop
    jal SongFindSounding
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    lui $a1, %hi(D_8007FB2C)
    addiu $a1, $a1, %lo(D_8007FB2C)
    lui $a2, %hi(music_player)
    addiu $a2, $a2, %lo(music_player)
    lui $a3, %hi(D_800829EC)
    addiu $a3, $a3, %lo(D_800829EC)
    jal SongStateCopy
     nop
.L8002B208:
    jal SongStop
     nop
    lui $v1, %hi(D_800829D6)
    lhu $v1, %lo(D_800829D6)($v1)
    nop
    beq $v1, $zero, .L8002B244
     nop
    lhu $v0, 0xC($s0)
    nop
    bne $v1, $v0, .L8002B244
     nop
    jal SongBringBack
     addu $a0, $zero, $zero
    j .L8002B280
     nop
.L8002B244:
    lui $v1, %hi(D_80082A36)
    lhu $v1, %lo(D_80082A36)($v1)
    nop
    beq $v1, $zero, .L8002B278
     nop
    lhu $v0, 0xC($s0)
    nop
    bne $v1, $v0, .L8002B278
     nop
    jal SongBringBack
     ori $a0, $zero, 0x1
    j .L8002B280
     nop
.L8002B278:
    jal SongStart
     nop
.L8002B280:
    lhu $v0, 0xC($s0)
    nop
    lui $at, %hi(D_8009979E)
    sh $v0, %lo(D_8009979E)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002B2A4 CommandSongPlayKeep
# WHAT IT DOES: Command 20: plays a song from its beginning and keeps the one before.
# HOW: The battle song has a place of its own, all others share one.
# Entry: the song, its size, its number. Exit: the music.
.section .text.CommandSongPlayKeep, "ax", @progbits
.globl CommandSongPlayKeep
CommandSongPlayKeep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $a0, 0x4($s0)
    lw $a1, 0x8($s0)
    jal SongCopyIn
     nop
    jal SongFindSounding
     nop
    lui $v1, %hi(D_8009979E)
    lhu $v1, %lo(D_8009979E)($v1)
    lui $a2, %hi(music_player)
    addiu $a2, $a2, %lo(music_player)
    beq $v1, $zero, .L8002B32C
     ori $v0, $zero, 0xE
    bne $v1, $v0, .L8002B30C
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    lui $a1, %hi(D_8007FB2C)
    addiu $a1, $a1, %lo(D_8007FB2C)
    lui $a3, %hi(D_800829EC)
    addiu $a3, $a3, %lo(D_800829EC)
    j .L8002B324
     nop
.L8002B30C:
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    lui $a1, %hi(kept_tracks)
    addiu $a1, $a1, %lo(kept_tracks)
    lui $a3, %hi(kept_music)
    addiu $a3, $a3, %lo(kept_music)
.L8002B324:
    jal SongStateCopy
     nop
.L8002B32C:
    jal SongStop
     nop
    jal SongStart
     nop
    lhu $v0, 0xC($s0)
    nop
    lui $at, %hi(D_8009979E)
    sh $v0, %lo(D_8009979E)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002B360 CommandSongSwap
# WHAT IT DOES: Command 21: keeps the song that plays and goes on with another one that was kept.
# HOW: The song that plays goes by way of the second music's place, as it may have to go where the other
#      one is taken from. If the song was not kept it starts from the beginning.
# Entry: the song, its size, its number. Exit: the music; the second music is empty.
.section .text.CommandSongSwap, "ax", @progbits
.globl CommandSongSwap
CommandSongSwap:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    addiu $v1, $zero, -0x101
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $a0, 0x4($s3)
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    lw $a1, 0x8($s3)
    and $v0, $v0, $v1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    jal SongCopyIn
     nop
    jal SongFindSounding
     nop
    lui $s2, %hi(D_800829D6)
    addiu $s2, $s2, %lo(D_800829D6)
    lhu $v0, 0x0($s2)
    lhu $v1, 0xC($s3)
    nop
    bne $v0, $v1, .L8002B418
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    addiu $s0, $a0, 0x18C0
    addu $a1, $s0, $zero
    lui $a2, %hi(music_player)
    addiu $a2, $a2, %lo(music_player)
    addiu $s1, $a2, 0x60
    jal SongStateCopy
     addu $a3, $s1, $zero
    jal SongStop
     nop
    jal SongBringBack
     addu $a0, $zero, $zero
    lui $v1, %hi(D_800997FE)
    lhu $v1, %lo(D_800997FE)($v1)
    ori $v0, $zero, 0xE
    beq $v1, $v0, .L8002B474
     addu $a0, $s0, $zero
    j .L8002B490
     nop
.L8002B418:
    lui $v0, %hi(D_80082A36)
    lhu $v0, %lo(D_80082A36)($v0)
    nop
    bne $v0, $v1, .L8002B4AC
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    addiu $s0, $a0, 0x18C0
    addu $a1, $s0, $zero
    lui $a2, %hi(music_player)
    addiu $a2, $a2, %lo(music_player)
    addiu $s1, $a2, 0x60
    jal SongStateCopy
     addu $a3, $s1, $zero
    jal SongStop
     nop
    jal SongBringBack
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_800997FE)
    lhu $v1, %lo(D_800997FE)($v1)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L8002B490
     addu $a0, $s0, $zero
.L8002B474:
    lui $a1, %hi(D_8007FB2C)
    addiu $a1, $a1, %lo(D_8007FB2C)
    addu $a2, $s1, $zero
    jal SongStateCopy
     addiu $a3, $s2, 0x16
    j .L8002B50C
     nop
.L8002B490:
    lui $a1, %hi(kept_tracks)
    addiu $a1, $a1, %lo(kept_tracks)
    addu $a2, $s1, $zero
    jal SongStateCopy
     addiu $a3, $s2, -0x4A
    j .L8002B50C
     nop
.L8002B4AC:
    lui $v1, %hi(D_8009979E)
    lhu $v1, %lo(D_8009979E)($v1)
    lui $a2, %hi(music_player)
    addiu $a2, $a2, %lo(music_player)
    beq $v1, $zero, .L8002B4FC
     ori $v0, $zero, 0xE
    bne $v1, $v0, .L8002B4E4
     addiu $a3, $s2, -0x4A
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    lui $a1, %hi(D_8007FB2C)
    addiu $a1, $a1, %lo(D_8007FB2C)
    j .L8002B4F4
     addiu $a3, $s2, 0x16
.L8002B4E4:
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    lui $a1, %hi(kept_tracks)
    addiu $a1, $a1, %lo(kept_tracks)
.L8002B4F4:
    jal SongStateCopy
     nop
.L8002B4FC:
    jal SongStop
     nop
    jal SongStart
     nop
.L8002B50C:
    lui $at, %hi(D_800997DC)
    sw $zero, %lo(D_800997DC)($at)
    lui $at, %hi(D_800997D8)
    sw $zero, %lo(D_800997D8)($at)
    lui $at, %hi(D_800997B8)
    sw $zero, %lo(D_800997B8)($at)
    lhu $v0, 0xC($s3)
    nop
    lui $at, %hi(D_8009979E)
    sh $v0, %lo(D_8009979E)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002B554 CommandSongPlayFade
# WHAT IT DOES: Command 24: as command 16, and the song before fades out under the new one.
# HOW: The song that plays moves to the second place first.
# Entry: the song, its size, its number, the ticks one voice fades longer than the next (16 if it is 0).
#      Exit: the music and the second music.
.section .text.CommandSongPlayFade, "ax", @progbits
.globl CommandSongPlayFade
CommandSongPlayFade:
    lui $v0, %hi(D_8009979E)
    lhu $v0, %lo(D_8009979E)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $v0, $zero, .L8002B598
     sw $ra, 0x14($sp)
    lw $v0, 0x10($s0)
    nop
    beq $v0, $zero, .L8002B584
     ori $v1, $zero, 0x10
    lhu $v1, 0x10($s0)
.L8002B584:
    nop
    lui $at, %hi(music_fade_ticks)
    sh $v1, %lo(music_fade_ticks)($at)
    jal SongMoveToFadeOut
     nop
.L8002B598:
    jal CommandSongPlay
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002B5B4 CommandSongPlayKeepFade
# WHAT IT DOES: Command 25: as command 20, and the song before fades out under the new one.
# HOW: The song that plays moves to the second place first.
# Entry: the song, its size, its number, the ticks one voice fades longer than the next (16 if it is 0).
#      Exit: the music and the second music.
.section .text.CommandSongPlayKeepFade, "ax", @progbits
.globl CommandSongPlayKeepFade
CommandSongPlayKeepFade:
    lui $v0, %hi(D_8009979E)
    lhu $v0, %lo(D_8009979E)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $v0, $zero, .L8002B5F8
     sw $ra, 0x14($sp)
    lw $v0, 0x10($s0)
    nop
    beq $v0, $zero, .L8002B5E4
     ori $v1, $zero, 0x10
    lhu $v1, 0x10($s0)
.L8002B5E4:
    nop
    lui $at, %hi(music_fade_ticks)
    sh $v1, %lo(music_fade_ticks)($at)
    jal SongMoveToFadeOut
     nop
.L8002B5F8:
    jal CommandSongPlayKeep
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002B614 CommandEffectOfScripts
# WHAT IT DOES: Command 52: plays an effect from scripts that the game hands over.
# HOW: Channel 1, in the middle.
# Entry: the two scripts. Exit: the effect's tracks.
.section .text.CommandEffectOfScripts, "ax", @progbits
.globl CommandEffectOfScripts
CommandEffectOfScripts:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x4
    sw $ra, 0x14($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    ori $a0, $zero, 0x40
    lw $a2, 0x4($s0)
    lw $a3, 0x8($s0)
    jal EffectStart
     ori $a1, $zero, 0x34
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002B658 CommandEffectTwo
# WHAT IT DOES: Command 33: plays two effects as one, on the channels 2 and 1.
# HOW: Each effect has a pair of voices.
# Entry: the pan, the two effects. Exit: the effects' tracks.
.section .text.CommandEffectTwo, "ax", @progbits
.globl CommandEffectTwo
CommandEffectTwo:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x2
    sw $ra, 0x20($sp)
    jal EffectsMakeRoom
     sw $s1, 0x1C($sp)
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x14
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x32
    addiu $a0, $sp, 0x10
    lhu $a2, 0xC($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x34
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002B6DC CommandEffectThree
# WHAT IT DOES: Command 34: plays three effects as one, on the channels 3, 2 and 1.
# HOW: Channel 3 has the voices of the streamed sound, so that ends.
# Entry: the pan, the three effects. Exit: the effects' tracks.
.section .text.CommandEffectThree, "ax", @progbits
.globl CommandEffectThree
CommandEffectThree:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x3
    sw $ra, 0x20($sp)
    jal EffectsMakeRoom
     sw $s1, 0x1C($sp)
    jal StreamStop
     nop
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x14
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x30
    addiu $a0, $sp, 0x10
    lhu $a2, 0xC($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x32
    addiu $a0, $sp, 0x10
    lhu $a2, 0x10($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x34
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002B78C CommandEffectFour
# WHAT IT DOES: Command 35: plays four effects as one, on all channels.
# HOW: Channel 3 has the voices of the streamed sound, so that ends.
# Entry: the pan, the four effects. Exit: the effects' tracks.
.section .text.CommandEffectFour, "ax", @progbits
.globl CommandEffectFour
CommandEffectFour:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0x4
    sw $ra, 0x20($sp)
    jal EffectsMakeRoom
     sw $s1, 0x1C($sp)
    jal StreamStop
     nop
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x14
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x30
    addiu $a0, $sp, 0x10
    lhu $a2, 0xC($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x32
    addiu $a0, $sp, 0x10
    lhu $a2, 0x10($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x34
    addiu $a0, $sp, 0x10
    lhu $a2, 0x14($s0)
    jal EffectFindScripts
     addu $a1, $s1, $zero
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x36
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002B860 CommandEffectMenu
# WHAT IT DOES: Command 48: plays a sound of the menu.
# HOW: It has channel 4 for itself and goes on when the other effects stop.
# Entry: the effect. Exit: the effect's tracks.
.section .text.CommandEffectMenu, "ax", @progbits
.globl CommandEffectMenu
CommandEffectMenu:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x6
    sw $ra, 0x1C($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    addiu $a0, $sp, 0x10
    lhu $a2, 0x4($s0)
    jal EffectFindScripts
     addiu $a1, $sp, 0x14
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    jal EffectStartMenu
     nop
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002B8B0 CommandEffectChannel1
# WHAT IT DOES: Command 32 and 40: plays an effect on channel 1.
# HOW: Whatever the channel played ends.
# Entry: the pan, the effect. Exit: the effects' tracks.
.section .text.CommandEffectChannel1, "ax", @progbits
.globl CommandEffectChannel1
CommandEffectChannel1:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x4
    sw $ra, 0x1C($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    addiu $a0, $sp, 0x10
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addiu $a1, $sp, 0x14
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x34
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002B904 CommandEffectChannel2
# WHAT IT DOES: Command 41: plays an effect on channel 2.
# HOW: Whatever the channel played ends.
# Entry: the pan, the effect. Exit: the effects' tracks.
.section .text.CommandEffectChannel2, "ax", @progbits
.globl CommandEffectChannel2
CommandEffectChannel2:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x2
    sw $ra, 0x1C($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    addiu $a0, $sp, 0x10
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addiu $a1, $sp, 0x14
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x32
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002B958 CommandEffectChannel3
# WHAT IT DOES: Command 42: plays an effect on channel 3.
# HOW: The streamed sound has the same voices, so that ends too.
# Entry: the pan, the effect. Exit: the effects' tracks.
.section .text.CommandEffectChannel3, "ax", @progbits
.globl CommandEffectChannel3
CommandEffectChannel3:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    sw $ra, 0x1C($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    jal StreamStop
     nop
    addiu $a0, $sp, 0x10
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addiu $a1, $sp, 0x14
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x30
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002B9B4 CommandEffectChannel4
# WHAT IT DOES: Command 43: plays an effect on channel 4.
# HOW: Whatever the channel played ends.
# Entry: the pan, the effect. Exit: the effects' tracks.
.section .text.CommandEffectChannel4, "ax", @progbits
.globl CommandEffectChannel4
CommandEffectChannel4:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x6
    sw $ra, 0x1C($sp)
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    addiu $a0, $sp, 0x10
    lhu $a2, 0x8($s0)
    jal EffectFindScripts
     addiu $a1, $sp, 0x14
    lhu $a0, 0x4($s0)
    lw $a2, 0x10($sp)
    lw $a3, 0x14($sp)
    jal EffectStart
     ori $a1, $zero, 0x36
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002BA08 CommandSongVolume
# WHAT IT DOES: Command 192: sets the volume of the music.
# HOW: A fade that is on its way ends.
# Entry: the volume, 0 to 127. Exit: music_volume.
.section .text.CommandSongVolume, "ax", @progbits
.globl CommandSongVolume
CommandSongVolume:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x4($a0)
    lui $at, %hi(music_volume_time)
    sh $zero, %lo(music_volume_time)($at)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 16
    lui $at, %hi(music_volume)
    sw $v0, %lo(music_volume)($at)
    jal SongVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BA44 CommandSongVolumeSlide
# WHAT IT DOES: Command 193: fades the music to another volume.
# HOW: Works out how much the volume changes with every tick.
# Entry: the ticks, the volume. Exit: music_volume_step and music_volume_time.
.section .text.CommandSongVolumeSlide, "ax", @progbits
.globl CommandSongVolumeSlide
CommandSongVolumeSlide:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002BA60
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002BA60:
    lw $v0, 0x8($a0)
    lui $v1, %hi(music_volume)
    lw $v1, %lo(music_volume)($v1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002BA88
     nop
    break 7
.L8002BA88:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002BAA0
     lui $at, 0x8000
    bne $v0, $at, .L8002BAA0
     nop
    break 6
.L8002BAA0:
    mflo $v0
    lui $at, %hi(music_volume_time)
    sh $a1, %lo(music_volume_time)($at)
    lui $at, %hi(music_volume_step)
    sw $v0, %lo(music_volume_step)($at)
    jal SongVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BACC CommandSongVolumeFromTo
# WHAT IT DOES: Command 194: fades the music from one volume to another.
# HOW: As CommandSongVolumeSlide.
# Entry: the ticks, the first volume, the last. Exit: music_volume, music_volume_step and music_volume_time.
.section .text.CommandSongVolumeFromTo, "ax", @progbits
.globl CommandSongVolumeFromTo
CommandSongVolumeFromTo:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002BAE8
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002BAE8:
    lw $v0, 0xC($a0)
    lw $v1, 0x8($a0)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 16
    andi $v1, $v1, 0x7F
    sll $v1, $v1, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002BB14
     nop
    break 7
.L8002BB14:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002BB2C
     lui $at, 0x8000
    bne $v0, $at, .L8002BB2C
     nop
    break 6
.L8002BB2C:
    mflo $v0
    lui $at, %hi(music_volume_time)
    sh $a1, %lo(music_volume_time)($at)
    lui $at, %hi(music_volume)
    sw $v1, %lo(music_volume)($at)
    lui $at, %hi(music_volume_step)
    sw $v0, %lo(music_volume_step)($at)
    jal SongVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BB60 CommandDiscVolume
# WHAT IT DOES: Command 200: sets the volume of the disc's own sound.
# HOW: A fade that is on its way ends.
# Entry: the volume. Exit: disc_volume and the sound chip.
.section .text.CommandDiscVolume, "ax", @progbits
.globl CommandDiscVolume
CommandDiscVolume:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x4($a0)
    lui $at, %hi(disc_volume_time)
    sh $zero, %lo(disc_volume_time)($at)
    sll $v0, $v0, 16
    lui $at, %hi(disc_volume)
    sw $v0, %lo(disc_volume)($at)
    jal DiscVolumeWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BB98 CommandDiscVolumeSlide
# WHAT IT DOES: Command 201: fades the disc's own sound to another volume.
# HOW: Works out how much the volume changes with every tick.
# Entry: the ticks, the volume. Exit: disc_volume_step and disc_volume_time.
.section .text.CommandDiscVolumeSlide, "ax", @progbits
.globl CommandDiscVolumeSlide
CommandDiscVolumeSlide:
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002BBAC
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002BBAC:
    lhu $v0, 0x8($a0)
    lui $v1, %hi(disc_volume)
    lw $v1, %lo(disc_volume)($v1)
    sll $v0, $v0, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002BBD0
     nop
    break 7
.L8002BBD0:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002BBE8
     lui $at, 0x8000
    bne $v0, $at, .L8002BBE8
     nop
    break 6
.L8002BBE8:
    mflo $v0
    lui $at, %hi(disc_volume_time)
    sh $a1, %lo(disc_volume_time)($at)
    lui $at, %hi(disc_volume_step)
    sw $v0, %lo(disc_volume_step)($at)
    jr $ra
     nop

# @routine main 8002BC04 CommandDiscVolumeFromTo
# WHAT IT DOES: Command 202: fades the disc's own sound from one volume to another.
# HOW: As CommandDiscVolumeSlide.
# Entry: the ticks, the first volume, the last. Exit: disc_volume, disc_volume_step and disc_volume_time.
.section .text.CommandDiscVolumeFromTo, "ax", @progbits
.globl CommandDiscVolumeFromTo
CommandDiscVolumeFromTo:
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002BC18
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002BC18:
    lhu $v0, 0xC($a0)
    lhu $v1, 0x8($a0)
    sll $v0, $v0, 16
    sll $v1, $v1, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002BC3C
     nop
    break 7
.L8002BC3C:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002BC54
     lui $at, 0x8000
    bne $v0, $at, .L8002BC54
     nop
    break 6
.L8002BC54:
    mflo $v0
    lui $at, %hi(disc_volume_time)
    sh $a1, %lo(disc_volume_time)($at)
    lui $at, %hi(disc_volume)
    sw $v1, %lo(disc_volume)($at)
    lui $at, %hi(disc_volume_step)
    sw $v0, %lo(disc_volume_step)($at)
    jr $ra
     nop

# @routine main 8002BC78 ChannelVolumeSet
# WHAT IT DOES: Sets the volume of one effect channel.
# HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
# Entry: the command with the value, 0 to 127; the channel's first track. Exit: the two tracks.
.section .text.ChannelVolumeSet, "ax", @progbits
.globl ChannelVolumeSet
ChannelVolumeSet:
    lhu $v0, 0x4($a0)
    lw $v1, 0x1E8($a1)
    sh $zero, 0x166($a1)
    sh $zero, 0x5E($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    sh $v0, 0x1CE($a1)
    sh $v0, 0xC6($a1)
    lw $v0, 0xE0($a1)
    ori $v1, $v1, 0x3
    sw $v1, 0x1E8($a1)
    ori $v0, $v0, 0x3
    jr $ra
     sw $v0, 0xE0($a1)

# @routine main 8002BCB0 ChannelVolumeSlide
# WHAT IT DOES: Lets the volume of one effect channel slide to another value.
# HOW: Works out how much it changes with every tick, for each track of the pair.
# Entry: the command with the ticks and the value; the channel's first track. Exit: the two tracks.
.section .text.ChannelVolumeSlide, "ax", @progbits
.globl ChannelVolumeSlide
ChannelVolumeSlide:
    addu $a2, $a0, $zero
    lw $v0, 0x4($a2)
    nop
    beq $v0, $zero, .L8002BCC8
     ori $a3, $zero, 0x1
    lhu $a3, 0x4($a2)
.L8002BCC8:
    lhu $v0, 0x8($a2)
    lhu $v1, 0xC6($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L8002BCFC
     nop
    break 7
.L8002BCFC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L8002BD14
     lui $at, 0x8000
    bne $v0, $at, .L8002BD14
     nop
    break 6
.L8002BD14:
    mflo $v0
    nop
    sh $v0, 0xC8($a1)
    lhu $v0, 0x8($a2)
    lhu $a0, 0x1CE($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L8002BD4C
     nop
    break 7
.L8002BD4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L8002BD64
     lui $at, 0x8000
    bne $v0, $at, .L8002BD64
     nop
    break 6
.L8002BD64:
    mflo $v0
    sh $a3, 0x166($a1)
    sh $a3, 0x5E($a1)
    jr $ra
     sh $v0, 0x1D0($a1)

# @routine main 8002BD78 CommandVolumeAll
# WHAT IT DOES: Command 184: sets the volume of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandVolumeAll, "ax", @progbits
.globl CommandVolumeAll
CommandVolumeAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelVolumeSet
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelVolumeSet
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelVolumeSet
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelVolumeSet
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002BDD8 CommandVolumeSlideAll
# WHAT IT DOES: Command 185: fades the volume of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandVolumeSlideAll, "ax", @progbits
.globl CommandVolumeSlideAll
CommandVolumeSlideAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelVolumeSlide
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelVolumeSlide
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelVolumeSlide
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelVolumeSlide
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002BE38 CommandVolume1
# WHAT IT DOES: Command 160: sets the volume of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolume1, "ax", @progbits
.globl CommandVolume1
CommandVolume1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelVolumeSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BE60 CommandVolumeSlide1
# WHAT IT DOES: Command 164: fades the volume of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolumeSlide1, "ax", @progbits
.globl CommandVolumeSlide1
CommandVolumeSlide1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelVolumeSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BE88 CommandVolume2
# WHAT IT DOES: Command 161: sets the volume of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolume2, "ax", @progbits
.globl CommandVolume2
CommandVolume2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelVolumeSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BEB0 CommandVolumeSlide2
# WHAT IT DOES: Command 165: fades the volume of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolumeSlide2, "ax", @progbits
.globl CommandVolumeSlide2
CommandVolumeSlide2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelVolumeSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BED8 CommandVolume3
# WHAT IT DOES: Command 162: sets the volume of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolume3, "ax", @progbits
.globl CommandVolume3
CommandVolume3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelVolumeSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BF00 CommandVolumeSlide3
# WHAT IT DOES: Command 166: fades the volume of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolumeSlide3, "ax", @progbits
.globl CommandVolumeSlide3
CommandVolumeSlide3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelVolumeSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BF28 CommandVolume4
# WHAT IT DOES: Command 163: sets the volume of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolume4, "ax", @progbits
.globl CommandVolume4
CommandVolume4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelVolumeSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BF50 CommandVolumeSlide4
# WHAT IT DOES: Command 167: fades the volume of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandVolumeSlide4, "ax", @progbits
.globl CommandVolumeSlide4
CommandVolumeSlide4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelVolumeSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002BF78 ChannelPanSet
# WHAT IT DOES: Sets the pan of one effect channel.
# HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
# Entry: the command with the value, 0 to 127; the channel's first track. Exit: the two tracks.
.section .text.ChannelPanSet, "ax", @progbits
.globl ChannelPanSet
ChannelPanSet:
    lhu $v0, 0x4($a0)
    lw $v1, 0x1E8($a1)
    sh $zero, 0x16A($a1)
    sh $zero, 0x62($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    sh $v0, 0x168($a1)
    sh $v0, 0x60($a1)
    lw $v0, 0xE0($a1)
    ori $v1, $v1, 0x3
    sw $v1, 0x1E8($a1)
    ori $v0, $v0, 0x3
    jr $ra
     sw $v0, 0xE0($a1)

# @routine main 8002BFB0 ChannelPanSlide
# WHAT IT DOES: Lets the pan of one effect channel slide to another value.
# HOW: Works out how much it changes with every tick, for each track of the pair.
# Entry: the command with the ticks and the value; the channel's first track. Exit: the two tracks.
.section .text.ChannelPanSlide, "ax", @progbits
.globl ChannelPanSlide
ChannelPanSlide:
    addu $a2, $a0, $zero
    lw $v0, 0x4($a2)
    nop
    beq $v0, $zero, .L8002BFC8
     ori $a3, $zero, 0x1
    lhu $a3, 0x4($a2)
.L8002BFC8:
    lhu $v0, 0x8($a2)
    lhu $v1, 0x60($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L8002BFFC
     nop
    break 7
.L8002BFFC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L8002C014
     lui $at, 0x8000
    bne $v0, $at, .L8002C014
     nop
    break 6
.L8002C014:
    mflo $v0
    nop
    sh $v0, 0xCA($a1)
    lhu $v0, 0x8($a2)
    lhu $a0, 0x168($a1)
    andi $v0, $v0, 0x7F
    sll $v0, $v0, 8
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L8002C04C
     nop
    break 7
.L8002C04C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L8002C064
     lui $at, 0x8000
    bne $v0, $at, .L8002C064
     nop
    break 6
.L8002C064:
    mflo $v0
    sh $a3, 0x16A($a1)
    sh $a3, 0x62($a1)
    jr $ra
     sh $v0, 0x1D2($a1)

# @routine main 8002C078 CommandPanAll
# WHAT IT DOES: Command 186: sets the pan of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandPanAll, "ax", @progbits
.globl CommandPanAll
CommandPanAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelPanSet
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelPanSet
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelPanSet
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelPanSet
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002C0D8 CommandPanSlideAll
# WHAT IT DOES: Command 187: moves the pan of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandPanSlideAll, "ax", @progbits
.globl CommandPanSlideAll
CommandPanSlideAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelPanSlide
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelPanSlide
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelPanSlide
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelPanSlide
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002C138 CommandPan1
# WHAT IT DOES: Command 168: sets the pan of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPan1, "ax", @progbits
.globl CommandPan1
CommandPan1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelPanSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C160 CommandPanSlide1
# WHAT IT DOES: Command 172: moves the pan of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPanSlide1, "ax", @progbits
.globl CommandPanSlide1
CommandPanSlide1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelPanSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C188 CommandPan2
# WHAT IT DOES: Command 169: sets the pan of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPan2, "ax", @progbits
.globl CommandPan2
CommandPan2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelPanSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C1B0 CommandPanSlide2
# WHAT IT DOES: Command 173: moves the pan of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPanSlide2, "ax", @progbits
.globl CommandPanSlide2
CommandPanSlide2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelPanSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C1D8 CommandPan3
# WHAT IT DOES: Command 170: sets the pan of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPan3, "ax", @progbits
.globl CommandPan3
CommandPan3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelPanSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C200 CommandPanSlide3
# WHAT IT DOES: Command 174: moves the pan of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPanSlide3, "ax", @progbits
.globl CommandPanSlide3
CommandPanSlide3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelPanSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C228 CommandPan4
# WHAT IT DOES: Command 171: sets the pan of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPan4, "ax", @progbits
.globl CommandPan4
CommandPan4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelPanSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C250 CommandPanSlide4
# WHAT IT DOES: Command 175: moves the pan of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPanSlide4, "ax", @progbits
.globl CommandPanSlide4
CommandPanSlide4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelPanSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C278 ChannelPitchSet
# WHAT IT DOES: Shifts the pitch of one effect channel.
# HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
# Entry: the command with the shift, -128 to 127; the channel's first track. Exit: the two tracks.
.section .text.ChannelPitchSet, "ax", @progbits
.globl ChannelPitchSet
ChannelPitchSet:
    lb $v0, 0x4($a0)
    lw $v1, 0x1E8($a1)
    sh $zero, 0x162($a1)
    sh $zero, 0x5A($a1)
    sll $v0, $v0, 8
    sw $v0, 0x144($a1)
    sw $v0, 0x3C($a1)
    lw $v0, 0xE0($a1)
    ori $v1, $v1, 0x10
    sw $v1, 0x1E8($a1)
    ori $v0, $v0, 0x10
    jr $ra
     sw $v0, 0xE0($a1)

# @routine main 8002C2AC ChannelPitchSlide
# WHAT IT DOES: Lets the pitch of one effect channel slide to another shift.
# HOW: Works out how much it changes with every tick, for each track of the pair.
# Entry: the command with the ticks and the shift; the channel's first track. Exit: the two tracks.
.section .text.ChannelPitchSlide, "ax", @progbits
.globl ChannelPitchSlide
ChannelPitchSlide:
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002C2C0
     ori $a2, $zero, 0x1
    addu $a2, $v0, $zero
.L8002C2C0:
    lb $v0, 0x8($a0)
    lw $v1, 0x3C($a1)
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    div $zero, $v0, $a2
    bne $a2, $zero, .L8002C2E0
     nop
    break 7
.L8002C2E0:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L8002C2F8
     lui $at, 0x8000
    bne $v0, $at, .L8002C2F8
     nop
    break 6
.L8002C2F8:
    mflo $v0
    nop
    sw $v0, 0x40($a1)
    lb $v0, 0x8($a0)
    lw $v1, 0x144($a1)
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    div $zero, $v0, $a2
    bne $a2, $zero, .L8002C324
     nop
    break 7
.L8002C324:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L8002C33C
     lui $at, 0x8000
    bne $v0, $at, .L8002C33C
     nop
    break 6
.L8002C33C:
    mflo $v1
    addu $v0, $a2, $zero
    sh $v0, 0x162($a1)
    sh $v0, 0x5A($a1)
    jr $ra
     sw $v1, 0x148($a1)

# @routine main 8002C354 CommandPitchAll
# WHAT IT DOES: Command 188: shifts the pitch of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandPitchAll, "ax", @progbits
.globl CommandPitchAll
CommandPitchAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelPitchSet
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelPitchSet
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelPitchSet
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelPitchSet
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002C3B4 CommandPitchSlideAll
# WHAT IT DOES: Command 189: slides the pitch of all effects.
# HOW: Channel by channel, the last first.
# Entry: the command. Exit: the eight effect tracks.
.section .text.CommandPitchSlideAll, "ax", @progbits
.globl CommandPitchSlideAll
CommandPitchSlideAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(menu_effect_tracks)
    addiu $s0, $s0, %lo(menu_effect_tracks)
    sw $ra, 0x18($sp)
    jal ChannelPitchSlide
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal ChannelPitchSlide
     addiu $a1, $s0, -0x210
    addu $a0, $s1, $zero
    jal ChannelPitchSlide
     addiu $a1, $s0, -0x420
    addu $a0, $s1, $zero
    jal ChannelPitchSlide
     addiu $a1, $s0, -0x630
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002C414 CommandPitch1
# WHAT IT DOES: Command 176: shifts the pitch of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitch1, "ax", @progbits
.globl CommandPitch1
CommandPitch1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelPitchSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C43C CommandPitchSlide1
# WHAT IT DOES: Command 180: slides the pitch of effect channel 1.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitchSlide1, "ax", @progbits
.globl CommandPitchSlide1
CommandPitchSlide1:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_800991FC)
    addiu $a1, $a1, %lo(D_800991FC)
    jal ChannelPitchSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C464 CommandPitch2
# WHAT IT DOES: Command 177: shifts the pitch of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitch2, "ax", @progbits
.globl CommandPitch2
CommandPitch2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelPitchSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C48C CommandPitchSlide2
# WHAT IT DOES: Command 181: slides the pitch of effect channel 2.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitchSlide2, "ax", @progbits
.globl CommandPitchSlide2
CommandPitchSlide2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(D_80098FEC)
    addiu $a1, $a1, %lo(D_80098FEC)
    jal ChannelPitchSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C4B4 CommandPitch3
# WHAT IT DOES: Command 178: shifts the pitch of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitch3, "ax", @progbits
.globl CommandPitch3
CommandPitch3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelPitchSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C4DC CommandPitchSlide3
# WHAT IT DOES: Command 182: slides the pitch of effect channel 3.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitchSlide3, "ax", @progbits
.globl CommandPitchSlide3
CommandPitchSlide3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(effect_tracks)
    addiu $a1, $a1, %lo(effect_tracks)
    jal ChannelPitchSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C504 CommandPitch4
# WHAT IT DOES: Command 179: shifts the pitch of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitch4, "ax", @progbits
.globl CommandPitch4
CommandPitch4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelPitchSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C52C CommandPitchSlide4
# WHAT IT DOES: Command 183: slides the pitch of effect channel 4.
# HOW: Names the channel's tracks.
# Entry: the command. Exit: the channel's two tracks.
.section .text.CommandPitchSlide4, "ax", @progbits
.globl CommandPitchSlide4
CommandPitchSlide4:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a1, %hi(menu_effect_tracks)
    addiu $a1, $a1, %lo(menu_effect_tracks)
    jal ChannelPitchSlide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C554 CommandSongTempo
# WHAT IT DOES: Command 208: changes the tempo of the music at once.
# HOW: The value is added to what the song asks for. A slide that is on its way ends.
# Entry: the change, -128 to 127. Exit: music_tempo_change.
.section .text.CommandSongTempo, "ax", @progbits
.globl CommandSongTempo
CommandSongTempo:
    lb $v0, 0x4($a0)
    lui $at, %hi(music_tempo_time)
    sh $zero, %lo(music_tempo_time)($at)
    sll $v0, $v0, 16
    lui $at, %hi(music_tempo_change)
    sw $v0, %lo(music_tempo_change)($at)
    jr $ra
     nop

# @routine main 8002C574 CommandSongTempoSlide
# WHAT IT DOES: Command 209: lets the tempo of the music slide to another change.
# HOW: Works out the step of every tick.
# Entry: the ticks, the change. Exit: music_tempo_step and music_tempo_time.
.section .text.CommandSongTempoSlide, "ax", @progbits
.globl CommandSongTempoSlide
CommandSongTempoSlide:
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002C588
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002C588:
    lb $v0, 0x8($a0)
    lui $v1, %hi(music_tempo_change)
    lw $v1, %lo(music_tempo_change)($v1)
    sll $v0, $v0, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002C5AC
     nop
    break 7
.L8002C5AC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002C5C4
     lui $at, 0x8000
    bne $v0, $at, .L8002C5C4
     nop
    break 6
.L8002C5C4:
    mflo $v0
    lui $at, %hi(music_tempo_time)
    sh $a1, %lo(music_tempo_time)($at)
    lui $at, %hi(music_tempo_step)
    sw $v0, %lo(music_tempo_step)($at)
    jr $ra
     nop

# @routine main 8002C5E0 CommandSongTempoFromTo
# WHAT IT DOES: Command 210: lets the tempo of the music slide from one change to another.
# HOW: As CommandSongTempoSlide. Here the ticks are the second value, not the first.
# Entry: the first change, the ticks, the last change. Exit: music_tempo_change, music_tempo_step and music_tempo_time.
.section .text.CommandSongTempoFromTo, "ax", @progbits
.globl CommandSongTempoFromTo
CommandSongTempoFromTo:
    lb $v0, 0x4($a0)
    lw $v1, 0x8($a0)
    sll $a2, $v0, 16
    lui $at, %hi(music_tempo_change)
    sw $a2, %lo(music_tempo_change)($at)
    beq $v1, $zero, .L8002C600
     ori $a1, $zero, 0x1
    addu $a1, $v1, $zero
.L8002C600:
    lb $v0, 0xC($a0)
    nop
    sll $v0, $v0, 16
    subu $v0, $v0, $a2
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002C620
     nop
    break 7
.L8002C620:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002C638
     lui $at, 0x8000
    bne $v0, $at, .L8002C638
     nop
    break 6
.L8002C638:
    mflo $v0
    lui $at, %hi(music_tempo_time)
    sh $a1, %lo(music_tempo_time)($at)
    lui $at, %hi(music_tempo_step)
    sw $v0, %lo(music_tempo_step)($at)
    jr $ra
     nop

# @routine main 8002C654 CommandSongPitch
# WHAT IT DOES: Command 212: changes the pitch of the music at once.
# HOW: The value is added to what the song asks for. A slide that is on its way ends.
# Entry: the change, -128 to 127. Exit: music_pitch_change.
.section .text.CommandSongPitch, "ax", @progbits
.globl CommandSongPitch
CommandSongPitch:
    lb $v0, 0x4($a0)
    lui $at, %hi(music_pitch_time)
    sh $zero, %lo(music_pitch_time)($at)
    sll $v0, $v0, 16
    lui $at, %hi(music_pitch_change)
    sw $v0, %lo(music_pitch_change)($at)
    jr $ra
     nop

# @routine main 8002C674 CommandSongPitchSlide
# WHAT IT DOES: Command 213: lets the pitch of the music slide to another change.
# HOW: Works out the step of every tick.
# Entry: the ticks, the change. Exit: music_pitch_step and music_pitch_time.
.section .text.CommandSongPitchSlide, "ax", @progbits
.globl CommandSongPitchSlide
CommandSongPitchSlide:
    lw $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L8002C688
     ori $a1, $zero, 0x1
    addu $a1, $v0, $zero
.L8002C688:
    lb $v0, 0x8($a0)
    lui $v1, %hi(music_pitch_change)
    lw $v1, %lo(music_pitch_change)($v1)
    sll $v0, $v0, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002C6AC
     nop
    break 7
.L8002C6AC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002C6C4
     lui $at, 0x8000
    bne $v0, $at, .L8002C6C4
     nop
    break 6
.L8002C6C4:
    mflo $v0
    lui $at, %hi(music_pitch_time)
    sh $a1, %lo(music_pitch_time)($at)
    lui $at, %hi(music_pitch_step)
    sw $v0, %lo(music_pitch_step)($at)
    jr $ra
     nop

# @routine main 8002C6E0 CommandSongPitchFromTo
# WHAT IT DOES: Command 214: lets the pitch of the music slide from one change to another.
# HOW: As CommandSongPitchSlide. Here the ticks are the second value, not the first.
# Entry: the first change, the ticks, the last change. Exit: music_pitch_change, music_pitch_step and music_pitch_time.
.section .text.CommandSongPitchFromTo, "ax", @progbits
.globl CommandSongPitchFromTo
CommandSongPitchFromTo:
    lb $v0, 0x4($a0)
    lw $v1, 0x8($a0)
    sll $a2, $v0, 16
    lui $at, %hi(music_pitch_change)
    sw $a2, %lo(music_pitch_change)($at)
    beq $v1, $zero, .L8002C700
     ori $a1, $zero, 0x1
    addu $a1, $v1, $zero
.L8002C700:
    lb $v0, 0xC($a0)
    nop
    sll $v0, $v0, 16
    subu $v0, $v0, $a2
    div $zero, $v0, $a1
    bne $a1, $zero, .L8002C720
     nop
    break 7
.L8002C720:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8002C738
     lui $at, 0x8000
    bne $v0, $at, .L8002C738
     nop
    break 6
.L8002C738:
    mflo $v0
    lui $at, %hi(music_pitch_time)
    sh $a1, %lo(music_pitch_time)($at)
    lui $at, %hi(music_pitch_step)
    sw $v0, %lo(music_pitch_step)($at)
    jr $ra
     nop

# @routine main 8002C754 CommandSongStop
# WHAT IT DOES: Command 240: stops the music.
# HOW: Also one that is fading out.
# Entry: nothing. Exit: the music's tracks.
.section .text.CommandSongStop, "ax", @progbits
.globl CommandSongStop
CommandSongStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SongStopBoth
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C774 CommandEffectsStop
# WHAT IT DOES: Command 241: stops the sound effects.
# HOW: Not those of the menu.
# Entry: nothing. Exit: the effects' tracks.
.section .text.CommandEffectsStop, "ax", @progbits
.globl CommandEffectsStop
CommandEffectsStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal EffectsStop
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C794 CommandStereo
# WHAT IT DOES: Command 128: switches to stereo.
# HOW: Has all volumes worked out again.
# Entry: nothing. Exit: music_player.
.section .text.CommandStereo, "ax", @progbits
.globl CommandStereo
CommandStereo:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(music_player)
    sw $v0, %lo(music_player)($at)
    jal SongVolumeRenew
     nop
    jal EffectsVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C7C8 CommandSurround
# WHAT IT DOES: Command 130: switches to surround sound: some voices have one side upside down.
# HOW: Has all volumes worked out again.
# Entry: nothing. Exit: music_player.
.section .text.CommandSurround, "ax", @progbits
.globl CommandSurround
CommandSurround:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x4
    sw $ra, 0x10($sp)
    lui $at, %hi(music_player)
    sw $v0, %lo(music_player)($at)
    jal SongVolumeRenew
     nop
    jal EffectsVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C7FC CommandMono
# WHAT IT DOES: Command 129: switches to mono.
# HOW: Has all volumes worked out again.
# Entry: nothing. Exit: music_player.
.section .text.CommandMono, "ax", @progbits
.globl CommandMono
CommandMono:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x2
    sw $ra, 0x10($sp)
    lui $at, %hi(music_player)
    sw $v0, %lo(music_player)($at)
    jal SongVolumeRenew
     nop
    jal EffectsVolumeRenew
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002C830 CommandMuteVoices
# WHAT IT DOES: Command 144: mutes some of the voices.
# HOW: Has the volume of all 24 worked out again.
# Entry: the voices. Exit: muted_voices.
.section .text.CommandMuteVoices, "ax", @progbits
.globl CommandMuteVoices
CommandMuteVoices:
    addu $a1, $zero, $zero
    lw $v0, 0x4($a0)
    lui $v1, %hi(D_80095D3C)
    addiu $v1, $v1, %lo(D_80095D3C)
    lui $at, %hi(muted_voices)
    sw $v0, %lo(muted_voices)($at)
.L8002C848:
    lw $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    ori $v0, $v0, 0x3
    sw $v0, 0x0($v1)
    andi $v0, $a1, 0xFFFF
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L8002C848
     addiu $v1, $v1, 0x108
    jr $ra
     nop

# @routine main 8002C870 CommandSongCondition
# WHAT IT DOES: Command 146: sets the number that a song's script can branch on.
# HOW: So the game can have a song go on in another way.
# Entry: the number. Exit: music_player.
.section .text.CommandSongCondition, "ax", @progbits
.globl CommandSongCondition
CommandSongCondition:
    lhu $v0, 0x4($a0)
    nop
    lui $at, %hi(D_800997A2)
    sh $v0, %lo(D_800997A2)($at)
    jr $ra
     nop

# @routine main 8002C888 CommandSongPause
# WHAT IT DOES: Command 155: stops the music for a while.
# HOW: Turns down its voices, but those that an effect has taken, and puts the set of its tracks aside.
# Entry: nothing. Exit: music_player and sound_driver_flags.
.section .text.CommandSongPause, "ax", @progbits
.globl CommandSongPause
CommandSongPause:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L8002C958
     sw $s0, 0x10($sp)
    lui $v1, %hi(D_80099778)
    lw $v1, %lo(D_80099778)($v1)
    lui $a1, %hi(D_8009977C)
    lw $a1, %lo(D_8009977C)($a1)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v1, $v0, $v1
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    or $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $v0, $zero, $v0
    and $s1, $v1, $v0
    beq $s1, $zero, .L8002C940
     ori $v0, $zero, 0x7F
    ori $s0, $zero, 0x1
    addu $s2, $zero, $zero
    ori $s3, $zero, 0x2203
    lui $at, %hi(D_8007E26A)
    sh $zero, %lo(D_8007E26A)($at)
    lui $at, %hi(D_8007E268)
    sh $zero, %lo(D_8007E268)($at)
    lui $at, %hi(D_8007E264)
    sh $v0, %lo(D_8007E264)($at)
.L8002C90C:
    and $v0, $s1, $s0
    beq $v0, $zero, .L8002C934
     nop
    lui $at, %hi(D_8007E244)
    sw $s3, %lo(D_8007E244)($at)
    lui $a1, %hi(loose_voice)
    addiu $a1, $a1, %lo(loose_voice)
    jal VoiceWrite
     andi $a0, $s2, 0xFFFF
    xor $s1, $s1, $s0
.L8002C934:
    sll $s0, $s0, 1
    bne $s1, $zero, .L8002C90C
     addiu $s2, $s2, 0x1
.L8002C940:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    lui $at, %hi(music_active_voices)
    sw $zero, %lo(music_active_voices)($at)
    lui $at, %hi(D_80099768)
    sw $v0, %lo(D_80099768)($at)
.L8002C958:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002C990 CommandSongGoOn
# WHAT IT DOES: Command 154: lets the music go on.
# HOW: Has the voices that were turned down written again and takes back the set of tracks.
# Entry: nothing. Exit: music_player and sound_driver_flags.
.section .text.CommandSongGoOn, "ax", @progbits
.globl CommandSongGoOn
CommandSongGoOn:
    lui $a1, %hi(D_80099768)
    lw $a1, %lo(D_80099768)($a1)
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L8002CA08
     sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    lui $v1, %hi(D_80095D3C)
    addiu $v1, $v1, %lo(D_80095D3C)
.L8002C9B0:
    and $v0, $a1, $a0
    beq $v0, $zero, .L8002C9CC
     nop
    lw $v0, 0x0($v1)
    xor $a1, $a1, $a0
    ori $v0, $v0, 0x2203
    sw $v0, 0x0($v1)
.L8002C9CC:
    sll $a0, $a0, 1
    bne $a1, $zero, .L8002C9B0
     addiu $v1, $v1, 0x108
    lui $v0, %hi(D_80099768)
    lw $v0, %lo(D_80099768)($v0)
    lui $at, %hi(D_80099768)
    sw $zero, %lo(D_80099768)($at)
    lui $at, %hi(music_active_voices)
    sw $v0, %lo(music_active_voices)($at)
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
.L8002CA08:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    addiu $v1, $zero, -0x2
    and $v0, $v0, $v1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CA30 CommandEffectsPause
# WHAT IT DOES: Command 157: stops the sound effects for a while, but not the menu's.
# HOW: As CommandSongPause does it with the music.
# Entry: nothing. Exit: effect_player and sound_driver_flags.
.section .text.CommandEffectsPause, "ax", @progbits
.globl CommandEffectsPause
CommandEffectsPause:
    addiu $sp, $sp, -0x28
    lui $a1, %hi(effect_player)
    addiu $a1, $a1, %lo(effect_player)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($a1)
    nop
    beq $s0, $zero, .L8002CAEC
     addu $a0, $s0, $zero
    lui $v1, %hi(D_80099460)
    lhu $v1, %lo(D_80099460)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L8002CA80
     lui $s1, 0x1
    lui $v0, 0xFF3F
    ori $v0, $v0, 0xFFFF
    and $s0, $s0, $v0
.L8002CA80:
    xor $v0, $s0, $a0
    lui $at, %hi(D_80099630)
    sw $s0, %lo(D_80099630)($at)
    sw $v0, 0x0($a1)
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8007E26A)
    sh $zero, %lo(D_8007E26A)($at)
    lui $at, %hi(D_8007E268)
    sh $zero, %lo(D_8007E268)($at)
    lui $at, %hi(D_8007E264)
    sh $v0, %lo(D_8007E264)($at)
    beq $s0, $zero, .L8002CAEC
     ori $s2, $zero, 0x10
    ori $s3, $zero, 0x2203
.L8002CAB8:
    and $v0, $s0, $s1
    beq $v0, $zero, .L8002CAE0
     nop
    lui $at, %hi(D_8007E244)
    sw $s3, %lo(D_8007E244)($at)
    lui $a1, %hi(loose_voice)
    addiu $a1, $a1, %lo(loose_voice)
    jal VoiceWrite
     andi $a0, $s2, 0xFFFF
    xor $s0, $s0, $s1
.L8002CAE0:
    sll $s1, $s1, 1
    bne $s0, $zero, .L8002CAB8
     addiu $s2, $s2, 0x1
.L8002CAEC:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002CB24 CommandEffectsGoOn
# WHAT IT DOES: Command 156: lets the sound effects go on.
# HOW: As CommandSongGoOn does it with the music.
# Entry: nothing. Exit: effect_player and sound_driver_flags.
.section .text.CommandEffectsGoOn, "ax", @progbits
.globl CommandEffectsGoOn
CommandEffectsGoOn:
    lui $a1, %hi(D_80099630)
    lw $a1, %lo(D_80099630)($a1)
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L8002CB9C
     sw $ra, 0x10($sp)
    lui $a0, 0x1
    lui $v1, %hi(D_80098EBC)
    addiu $v1, $v1, %lo(D_80098EBC)
.L8002CB44:
    and $v0, $a1, $a0
    beq $v0, $zero, .L8002CB60
     nop
    lw $v0, 0x0($v1)
    xor $a1, $a1, $a0
    ori $v0, $v0, 0x2203
    sw $v0, 0x0($v1)
.L8002CB60:
    sll $a0, $a0, 1
    bne $a1, $zero, .L8002CB44
     addiu $v1, $v1, 0x108
    lui $v0, %hi(D_80099630)
    lw $v0, %lo(D_80099630)($v0)
    lui $at, %hi(D_80099630)
    sw $zero, %lo(D_80099630)($at)
    lui $at, %hi(effect_player)
    sw $v0, %lo(effect_player)($at)
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
.L8002CB9C:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    addiu $v1, $zero, -0x3
    and $v0, $v0, $v1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CBC4 CommandReverbBalance
# WHAT IT DOES: Command 224: sets on which side the reverb is louder.
# HOW: Has the reverb's depth written again.
# Entry: the balance, 64 for the middle. Exit: reverb_balance.
.section .text.CommandReverbBalance, "ax", @progbits
.globl CommandReverbBalance
CommandReverbBalance:
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_8009978C)
    lw $v1, %lo(D_8009978C)($v1)
    andi $v0, $v0, 0x7F
    ori $v1, $v1, 0x80
    lui $at, %hi(reverb_balance)
    sh $v0, %lo(reverb_balance)($at)
    lui $at, %hi(D_8009978C)
    sw $v1, %lo(D_8009978C)($at)
    jr $ra
     nop

# @routine main 8002CBF0 CommandReverbAmount
# WHAT IT DOES: Command 228: sets how much reverb the game adds to all voices.
# HOW: Any value but 0 gives every voice reverb, whatever the song says.
# Entry: the amount. Exit: reverb_amount and sound_driver_flags.
.section .text.CommandReverbAmount, "ax", @progbits
.globl CommandReverbAmount
CommandReverbAmount:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x4($a0)
    nop
    lui $at, %hi(reverb_amount)
    sh $v0, %lo(reverb_amount)($at)
    beq $v0, $zero, .L8002CC20
     addiu $v1, $zero, -0x11
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    j .L8002CC30
     ori $v0, $v0, 0x10
.L8002CC20:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    and $v0, $v0, $v1
.L8002CC30:
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    jal VoicesReverbWrite
     nop
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x80
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CC68 CommandForgetSong
# WHAT IT DOES: Command 242: forgets the song that was kept.
# HOW: The place counts as free when its song's number is 0.
# Entry: nothing. Exit: kept_music.
.section .text.CommandForgetSong, "ax", @progbits
.globl CommandForgetSong
CommandForgetSong:
    lui $at, %hi(D_800829D6)
    sh $zero, %lo(D_800829D6)($at)
    jr $ra
     nop

# @routine main 8002CC78 CommandForgetBattleSong
# WHAT IT DOES: Command 243: forgets the battle song that was kept.
# HOW: As CommandForgetSong.
# Entry: nothing. Exit: kept_music.
.section .text.CommandForgetBattleSong, "ax", @progbits
.globl CommandForgetBattleSong
CommandForgetBattleSong:
    lui $at, %hi(D_80082A36)
    sh $zero, %lo(D_80082A36)($at)
    jr $ra
     nop

# @routine main 8002CC88 CommandEffectsPutAside
# WHAT IT DOES: Command 244: puts the sound effects aside, for a battle.
# HOW: Copies their tracks and their player to where the second music has its tracks, without the menu's
#      effect. Then it stops the effects and sets all channels to full volume and normal pitch.
# Entry: the command's record, which is used again for the volume and the pitch. Exit: sound_driver_flags.
.section .text.CommandEffectsPutAside, "ax", @progbits
.globl CommandEffectsPutAside
CommandEffectsPutAside:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal EffectsFindSounding
     addu $s0, $a0, $zero
    lui $v1, %hi(effect_tracks)
    addiu $v1, $v1, %lo(effect_tracks)
    addiu $a1, $v1, -0x18C0
    ori $a0, $zero, 0x210
    ori $a2, $zero, 0xFFFF
.L8002CCB0:
    addu $a0, $a0, $a2
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a1)
    andi $v0, $a0, 0xFFFF
    bne $v0, $zero, .L8002CCB0
     addiu $a1, $a1, 0x4
    ori $a0, $zero, 0xC
    lui $v1, %hi(effect_player)
    addiu $v1, $v1, %lo(effect_player)
    addu $a2, $a1, $zero
    ori $a3, $zero, 0xFFFF
.L8002CCE0:
    addu $a0, $a0, $a3
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a1)
    andi $v0, $a0, 0xFFFF
    bne $v0, $zero, .L8002CCE0
     addiu $a1, $a1, 0x4
    lui $v1, %hi(D_80099460)
    lhu $v1, %lo(D_80099460)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L8002CD2C
     lui $v0, 0xFF3F
    ori $v0, $v0, 0xFFFF
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    and $v1, $v1, $v0
    and $a0, $a0, $v0
    sw $v1, 0x0($a2)
    sw $a0, 0x4($a2)
.L8002CD2C:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    ori $v0, $v0, 0x100
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    jal EffectsStop
     nop
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x7F
    jal CommandVolumeAll
     sw $v0, 0x4($s0)
    addu $a0, $s0, $zero
    jal CommandPitchAll
     sw $zero, 0x4($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CD7C CommandEffectsBringBack
# WHAT IT DOES: Command 245: brings back the sound effects that were put aside.
# HOW: Copies tracks and player back and lets the keys of the voices go that are no longer in use.
# Entry: nothing. Exit: the effects; sound_driver_flags.
.section .text.CommandEffectsBringBack, "ax", @progbits
.globl CommandEffectsBringBack
CommandEffectsBringBack:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L8002CE5C
     sw $ra, 0x10($sp)
    lui $a1, %hi(D_8009751C)
    addiu $a1, $a1, %lo(D_8009751C)
    addiu $v1, $a1, 0x18C0
    ori $a0, $zero, 0x210
    ori $a2, $zero, 0xFFFF
.L8002CDA8:
    addu $a0, $a0, $a2
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0xFFFF
    bne $v0, $zero, .L8002CDA8
     addiu $v1, $v1, 0x4
    lui $v0, %hi(effect_player)
    addiu $v0, $v0, %lo(effect_player)
    lw $a3, 0x0($v0)
    ori $a0, $zero, 0xC
    addu $v1, $v0, $zero
    ori $a2, $zero, 0xFFFF
.L8002CDDC:
    addu $a0, $a0, $a2
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0xFFFF
    bne $v0, $zero, .L8002CDDC
     addiu $v1, $v1, 0x4
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    nop
    nor $v0, $zero, $v0
    and $v0, $a3, $v0
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    addiu $v1, $zero, -0x101
    and $v0, $v0, $v1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
.L8002CE5C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CE6C CommandStreamPlay
# WHAT IT DOES: Command 248: plays a long sound as a stream, without reverb.
# HOW: The voices it takes are no longer the effects'.
# Entry: the sound, the pan, the volume. Exit: the stream runs.
.section .text.CommandStreamPlay, "ax", @progbits
.globl CommandStreamPlay
CommandStreamPlay:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StreamStart
     nop
    lui $a1, %hi(effect_player)
    addiu $a1, $a1, %lo(effect_player)
    lui $v1, %hi(stream_voices)
    lw $v1, %lo(stream_voices)($v1)
    lw $v0, 0x0($a1)
    lui $a0, %hi(D_80099644)
    lw $a0, %lo(D_80099644)($a0)
    nor $v1, $zero, $v1
    and $v0, $v1, $v0
    and $v1, $v1, $a0
    sw $v0, 0x0($a1)
    lui $at, %hi(D_80099644)
    sw $v1, %lo(D_80099644)($at)
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CEC8 CommandStreamPlayReverb
# WHAT IT DOES: Command 249: plays a long sound as a stream, with reverb.
# HOW: As CommandStreamPlay.
# Entry: the sound, the pan, the volume. Exit: the stream runs.
.section .text.CommandStreamPlayReverb, "ax", @progbits
.globl CommandStreamPlayReverb
CommandStreamPlayReverb:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StreamStart
     nop
    lui $a1, %hi(effect_player)
    addiu $a1, $a1, %lo(effect_player)
    lui $a2, %hi(stream_voices)
    lw $a2, %lo(stream_voices)($a2)
    lw $a0, 0x0($a1)
    lui $v1, %hi(D_80099644)
    lw $v1, %lo(D_80099644)($v1)
    nor $v0, $zero, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $a2
    sw $v0, 0x0($a1)
    lui $at, %hi(D_80099644)
    sw $v1, %lo(D_80099644)($at)
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CF24 CommandStreamStop
# WHAT IT DOES: Command 250: ends the streamed sound.
# HOW: Leaves it to StreamStop.
# Entry: nothing. Exit: the stream's voices are free.
.section .text.CommandStreamStop, "ax", @progbits
.globl CommandStreamStop
CommandStreamStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StreamStop
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002CF44 CommandNothing
# WHAT IT DOES: Nothing. It stands in the table for all numbers without a command.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.CommandNothing, "ax", @progbits
.globl CommandNothing
CommandNothing:
    jr $ra
     nop
