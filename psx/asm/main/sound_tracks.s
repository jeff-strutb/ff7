# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80029A50 StreamStop
# WHAT IT DOES: Ends the streamed sound.
# HOW: Takes the library's routines off the interrupts, lets the keys go and has the voices 16 and 17
#      written anew, as the stream changed them behind the driver's back.
# Entry: nothing. Exit: stream_voices is 0.
.section .text.StreamStop, "ax", @progbits
.globl StreamStop
StreamStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    jal SpuSetIRQCallback
     addu $a0, $zero, $zero
    lui $a1, %hi(stream_voices)
    lw $a1, %lo(stream_voices)($a1)
    jal SpuSetKey
     addu $a0, $zero, $zero
    lui $v1, %hi(stream_voices)
    lw $v1, %lo(stream_voices)($v1)
    lui $v0, 0x1
    and $v0, $v1, $v0
    beq $v0, $zero, .L80029AA4
     lui $v0, 0x1
    ori $v0, $v0, 0xFF93
    lui $at, %hi(D_80097768)
    sw $v0, %lo(D_80097768)($at)
.L80029AA4:
    lui $v0, 0x2
    and $v0, $v1, $v0
    beq $v0, $zero, .L80029AC0
     lui $v0, 0x1
    ori $v0, $v0, 0xFF93
    lui $at, %hi(D_80097870)
    sw $v0, %lo(D_80097870)($at)
.L80029AC0:
    lui $at, %hi(stream_voices)
    sw $zero, %lo(stream_voices)($at)
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    jal VoicesNoiseWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80029AF0 ReverbTypeSet
# WHAT IT DOES: Sets the kind of reverb that a song wants.
# HOW: Ends the streamed sound first. Does nothing more if the kind is set already.
# Entry: the kind. Exit: the sound chip's reverb.
.section .text.ReverbTypeSet, "ax", @progbits
.globl ReverbTypeSet
ReverbTypeSet:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal StreamStop
     sw $s1, 0x14($sp)
    lui $s1, %hi(reverb_attributes)
    addiu $s1, $s1, %lo(reverb_attributes)
    jal SpuGetReverbModeParam
     addu $a0, $s1, $zero
    lui $v0, %hi(D_8009C568)
    lw $v0, %lo(D_8009C568)($v0)
    nop
    beq $v0, $s0, .L80029B60
     nop
    lui $at, %hi(D_8009A140)
    sw $s0, %lo(D_8009A140)($at)
    jal SpuSetReverb
     addu $a0, $zero, $zero
    addu $a0, $s1, $zero
    ori $v0, $s0, 0x100
    lui $at, %hi(D_8009C568)
    sw $v0, %lo(D_8009C568)($at)
    ori $v0, $zero, 0x1
    jal SpuSetReverbModeParam
     sw $v0, 0x0($a0)
    jal SpuSetReverb
     ori $a0, $zero, 0x1
.L80029B60:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80029B78 SongCopyIn
# WHAT IT DOES: Copies a song into the driver's own memory.
# HOW: Word by word.
# Entry: the song, its size. Exit: song_data.
.section .text.SongCopyIn, "ax", @progbits
.globl SongCopyIn
SongCopyIn:
    srl $a1, $a1, 2
    lui $v1, %hi(song_data)
    addiu $v1, $v1, %lo(song_data)
    beq $a1, $zero, .L80029BA4
     nop
.L80029B8C:
    addiu $a1, $a1, -0x1
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    sw $v0, 0x0($v1)
    bne $a1, $zero, .L80029B8C
     addiu $v1, $v1, 0x4
.L80029BA4:
    jr $ra
     nop

# @routine main 80029BAC TrackResetForEffect
# WHAT IT DOES: Makes a track ready to play the script of a sound effect.
# HOW: Instrument 5, octave 2, a middling volume, and nothing that slides or swings.
# Entry: the track, the script. Exit: the track.
.section .text.TrackResetForEffect, "ax", @progbits
.globl TrackResetForEffect
TrackResetForEffect:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x78
    sw $ra, 0x14($sp)
    sw $a1, 0x0($s0)
    ori $a1, $zero, 0x5
    jal TrackSetInstrument
     sw $v0, 0x2C($s0)
    ori $v0, $zero, 0x2
    sh $v0, 0x66($s0)
    lui $v0, 0x3200
    sh $zero, 0xCE($s0)
    sh $zero, 0xCC($s0)
    sh $zero, 0x6C($s0)
    sw $zero, 0x34($s0)
    sh $zero, 0xD2($s0)
    sh $zero, 0xC4($s0)
    sh $zero, 0xC2($s0)
    sh $zero, 0x64($s0)
    sw $v0, 0x44($s0)
    sh $zero, 0x5C($s0)
    sw $zero, 0x38($s0)
    sh $zero, 0xB8($s0)
    sh $zero, 0x6E($s0)
    sh $zero, 0xDA($s0)
    sh $zero, 0x9E($s0)
    sh $zero, 0x90($s0)
    sh $zero, 0x7E($s0)
    sh $zero, 0xA0($s0)
    sh $zero, 0x92($s0)
    sh $zero, 0x80($s0)
    sh $zero, 0xA6($s0)
    sh $zero, 0xA4($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80029C48 SongStart
# WHAT IT DOES: Starts the song that lies in the driver's memory.
# HOW: The song begins with the set of its voices. For each voice follows how far away its script is,
#      counted from behind that number. The player's values start afresh. If the music is stopped for a
#      while, the song waits.
# Entry: nothing. Exit: the tracks and music_player.
.section .text.SongStart, "ax", @progbits
.globl SongStart
SongStart:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    lui $s2, %hi(song_data)
    addiu $s2, $s2, %lo(song_data)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($s2)
    addiu $s2, $s2, 0x4
    lui $s3, %hi(sound_tracks)
    addiu $s3, $s3, %lo(sound_tracks)
    lui $v0, %hi(D_8009A114)
    lw $v0, %lo(D_8009A114)($v0)
    and $s1, $v1, $a0
    or $v0, $v0, $a0
    lui $at, %hi(D_8009A114)
    sw $v0, %lo(D_8009A114)($at)
    lui $at, %hi(music_active_voices)
    sw $s1, %lo(music_active_voices)($at)
    beq $s1, $zero, .L80029D7C
     ori $s4, $zero, 0x1
    ori $s5, $zero, 0x4000
    addiu $s0, $s3, 0xA4
.L80029CB8:
    and $v0, $s1, $s4
    beq $v0, $zero, .L80029D6C
     addu $a0, $s3, $zero
    lhu $v0, 0x0($s2)
    addiu $s2, $s2, 0x2
    xor $s1, $s1, $s4
    ori $a1, $zero, 0x14
    addu $v0, $v0, $s2
    sw $v0, 0x0($s3)
    ori $v0, $zero, 0x103
    sh $v0, -0x4E($s0)
    ori $v0, $zero, 0x7F
    jal TrackSetInstrument
     sw $v0, -0x78($s0)
    lui $v0, 0x3FFF
    sw $v0, -0x60($s0)
    lui $v0, %hi(song_data)
    addiu $v0, $v0, %lo(song_data)
    sh $s5, 0x22($s0)
    sh $s5, -0x44($s0)
    sw $v0, -0x90($s0)
    sh $zero, 0x2A($s0)
    sh $zero, 0x28($s0)
    sw $zero, -0x70($s0)
    sh $zero, 0x2E($s0)
    sh $zero, -0x40($s0)
    sh $zero, -0x38($s0)
    sh $zero, 0x20($s0)
    sh $zero, 0x1E($s0)
    sh $zero, -0x46($s0)
    sh $zero, -0x48($s0)
    sh $zero, -0x42($s0)
    sh $zero, -0x38($s0)
    sw $zero, -0x6C($s0)
    sh $zero, 0x14($s0)
    sh $zero, -0x36($s0)
    sh $zero, 0x36($s0)
    sh $zero, -0x6($s0)
    sh $zero, -0x14($s0)
    sh $zero, -0x26($s0)
    sh $zero, -0x4($s0)
    sh $zero, -0x12($s0)
    sh $zero, -0x24($s0)
    sh $zero, 0x2($s0)
    sh $zero, 0x0($s0)
.L80029D6C:
    addiu $s0, $s0, 0x108
    addiu $s3, $s3, 0x108
    bne $s1, $zero, .L80029CB8
     sll $s4, $s4, 1
.L80029D7C:
    lui $v1, %hi(sound_driver_flags)
    lw $v1, %lo(sound_driver_flags)($v1)
    lui $v0, 0xFFFF
    lui $at, %hi(D_8009A11C)
    sw $v0, %lo(D_8009A11C)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009A124)
    sw $v0, %lo(D_8009A124)($at)
    lui $at, %hi(D_8009A14C)
    sh $zero, %lo(D_8009A14C)($at)
    lui $at, %hi(D_8009A144)
    sw $zero, %lo(D_8009A144)($at)
    lui $at, %hi(D_8009A154)
    sh $zero, %lo(D_8009A154)($at)
    lui $at, %hi(D_8009A148)
    sw $zero, %lo(D_8009A148)($at)
    lui $at, %hi(D_8009A13C)
    sw $zero, %lo(D_8009A13C)($at)
    lui $at, %hi(D_8009A160)
    sh $zero, %lo(D_8009A160)($at)
    lui $at, %hi(D_8009A15E)
    sh $zero, %lo(D_8009A15E)($at)
    lui $at, %hi(music_beat)
    sh $zero, %lo(music_beat)($at)
    lui $at, %hi(music_measure)
    sh $zero, %lo(music_measure)($at)
    lui $at, %hi(D_8009A130)
    sw $zero, %lo(D_8009A130)($at)
    lui $at, %hi(D_8009A134)
    sw $zero, %lo(D_8009A134)($at)
    lui $at, %hi(D_8009A138)
    sw $zero, %lo(D_8009A138)($at)
    lui $at, %hi(D_8009A152)
    sh $zero, %lo(D_8009A152)($at)
    lui $at, %hi(D_8009A150)
    sh $zero, %lo(D_8009A150)($at)
    lui $at, %hi(D_8009A158)
    sh $zero, %lo(D_8009A158)($at)
    lui $at, %hi(D_8009A110)
    sw $zero, %lo(D_8009A110)($at)
    lui $at, %hi(D_8009A10C)
    sw $zero, %lo(D_8009A10C)($at)
    lui $at, %hi(D_8009A12C)
    sw $zero, %lo(D_8009A12C)($at)
    lui $at, %hi(D_8009A128)
    sw $zero, %lo(D_8009A128)($at)
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L80029E58
     nop
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    lui $at, %hi(music_active_voices)
    sw $zero, %lo(music_active_voices)($at)
    lui $at, %hi(D_8009A118)
    sw $v0, %lo(D_8009A118)($at)
.L80029E58:
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80029E98 SongStop
# WHAT IT DOES: Stops the music.
# HOW: Lets the keys of all its voices go and gives their tracks a script that ends at once.
# Entry: nothing. Exit: the tracks and music_player.
.section .text.SongStop, "ax", @progbits
.globl SongStop
SongStop:
    lui $a0, %hi(music_active_voices)
    lw $a0, %lo(music_active_voices)($a0)
    nop
    beq $a0, $zero, .L80029F3C
     nop
    lui $a2, %hi(sound_tracks)
    addiu $a2, $a2, %lo(sound_tracks)
    ori $a1, $zero, 0x1
    ori $t0, $zero, 0x204
    lui $v0, %hi(D_8009A128)
    lw $v0, %lo(D_8009A128)($v0)
    lui $v1, %hi(D_8009A12C)
    lw $v1, %lo(D_8009A12C)($v1)
    lui $a3, %hi(track_end_script)
    addiu $a3, $a3, %lo(track_end_script)
    lui $at, %hi(D_8009A12C)
    sw $zero, %lo(D_8009A12C)($at)
    lui $at, %hi(D_8009A128)
    sw $zero, %lo(D_8009A128)($at)
    lui $at, %hi(D_8009A110)
    sw $zero, %lo(D_8009A110)($at)
    lui $at, %hi(D_8009A10C)
    sw $zero, %lo(D_8009A10C)($at)
    or $v0, $v0, $v1
    lui $v1, %hi(D_8009A114)
    lw $v1, %lo(D_8009A114)($v1)
    or $a0, $a0, $v0
    lui $at, %hi(music_active_voices)
    sw $a0, %lo(music_active_voices)($at)
    or $v1, $a0, $v1
    lui $at, %hi(D_8009A114)
    sw $v1, %lo(D_8009A114)($at)
.L80029F18:
    and $v0, $a0, $a1
    beq $v0, $zero, .L80029F30
     nop
    xor $a0, $a0, $a1
    sh $t0, 0x56($a2)
    sw $a3, 0x0($a2)
.L80029F30:
    sll $a1, $a1, 1
    bne $a0, $zero, .L80029F18
     addiu $a2, $a2, 0x108
.L80029F3C:
    jr $ra
     nop

# @routine main 80029F44 SongStopBoth
# WHAT IT DOES: Stops the music and the second music that is fading out under it.
# HOW: The same as SongStop, once for each.
# Entry: nothing. Exit: the tracks and both players.
.section .text.SongStopBoth, "ax", @progbits
.globl SongStopBoth
SongStopBoth:
    lui $a0, %hi(music_active_voices)
    lw $a0, %lo(music_active_voices)($a0)
    nop
    beq $a0, $zero, .L80029FE8
     nop
    lui $a2, %hi(sound_tracks)
    addiu $a2, $a2, %lo(sound_tracks)
    ori $a1, $zero, 0x1
    ori $t0, $zero, 0x204
    lui $v0, %hi(D_8009A128)
    lw $v0, %lo(D_8009A128)($v0)
    lui $v1, %hi(D_8009A12C)
    lw $v1, %lo(D_8009A12C)($v1)
    lui $a3, %hi(track_end_script)
    addiu $a3, $a3, %lo(track_end_script)
    lui $at, %hi(D_8009A12C)
    sw $zero, %lo(D_8009A12C)($at)
    lui $at, %hi(D_8009A128)
    sw $zero, %lo(D_8009A128)($at)
    lui $at, %hi(D_8009A110)
    sw $zero, %lo(D_8009A110)($at)
    lui $at, %hi(D_8009A10C)
    sw $zero, %lo(D_8009A10C)($at)
    or $v0, $v0, $v1
    lui $v1, %hi(D_8009A114)
    lw $v1, %lo(D_8009A114)($v1)
    or $a0, $a0, $v0
    lui $at, %hi(music_active_voices)
    sw $a0, %lo(music_active_voices)($at)
    or $v1, $a0, $v1
    lui $at, %hi(D_8009A114)
    sw $v1, %lo(D_8009A114)($at)
.L80029FC4:
    and $v0, $a0, $a1
    beq $v0, $zero, .L80029FDC
     nop
    xor $a0, $a0, $a1
    sh $t0, 0x56($a2)
    sw $a3, 0x0($a2)
.L80029FDC:
    sll $a1, $a1, 1
    bne $a0, $zero, .L80029FC4
     addiu $a2, $a2, 0x108
.L80029FE8:
    lui $a3, %hi(D_8009A168)
    addiu $a3, $a3, %lo(D_8009A168)
    lw $a0, 0x0($a3)
    nop
    beq $a0, $zero, .L8002A08C
     nop
    lui $a2, %hi(D_80097EC8)
    addiu $a2, $a2, %lo(D_80097EC8)
    ori $a1, $zero, 0x1
    ori $t1, $zero, 0x204
    lui $v0, %hi(D_8009A188)
    lw $v0, %lo(D_8009A188)($v0)
    lui $v1, %hi(D_8009A18C)
    lw $v1, %lo(D_8009A18C)($v1)
    lui $t0, %hi(track_end_script)
    addiu $t0, $t0, %lo(track_end_script)
    lui $at, %hi(D_8009A18C)
    sw $zero, %lo(D_8009A18C)($at)
    lui $at, %hi(D_8009A188)
    sw $zero, %lo(D_8009A188)($at)
    lui $at, %hi(D_8009A170)
    sw $zero, %lo(D_8009A170)($at)
    lui $at, %hi(D_8009A16C)
    sw $zero, %lo(D_8009A16C)($at)
    or $v0, $v0, $v1
    lui $v1, %hi(D_8009A174)
    lw $v1, %lo(D_8009A174)($v1)
    or $a0, $a0, $v0
    sw $a0, 0x0($a3)
    or $v1, $a0, $v1
    lui $at, %hi(D_8009A174)
    sw $v1, %lo(D_8009A174)($at)
.L8002A068:
    and $v0, $a0, $a1
    beq $v0, $zero, .L8002A080
     nop
    xor $a0, $a0, $a1
    sh $t1, 0x56($a2)
    sw $t0, 0x0($a2)
.L8002A080:
    sll $a1, $a1, 1
    bne $a0, $zero, .L8002A068
     addiu $a2, $a2, 0x108
.L8002A08C:
    jr $ra
     nop

# @routine main 8002A094 EffectStart
# WHAT IT DOES: Starts a sound effect on two voices side by side.
# HOW: The tracks are counted from the second music's end, so 48 is voice 16. An effect may have a script
#      for only one of the two. If the effects are stopped for a while, only the menu's sound on.
# Entry: the pan, the first track, the two scripts or 0. Exit: the tracks and effect_player.
.section .text.EffectStart, "ax", @progbits
.globl EffectStart
EffectStart:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    andi $a0, $a0, 0x7F
    sw $s3, 0x1C($sp)
    sll $s3, $a0, 8
    sw $s2, 0x18($sp)
    andi $s2, $a1, 0xFFFF
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    lui $v1, %hi(sound_tracks)
    addiu $v1, $v1, %lo(sound_tracks)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x101
    sw $ra, 0x24($sp)
    sh $v0, 0x56($s0)
    sh $v0, 0x15E($s0)
    lui $v0, %hi(track_end_script)
    addiu $v0, $v0, %lo(track_end_script)
    sw $v0, 0x0($s0)
    sw $v0, 0x108($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x54($s0)
    sh $v0, 0x15C($s0)
    addiu $v0, $zero, -0x1
    sw $v0, 0x50($s0)
    beq $a2, $zero, .L8002A12C
     sw $v0, 0x158($s0)
    ori $s1, $zero, 0x1
    addu $a0, $s0, $zero
    jal TrackResetForEffect
     addu $a1, $a2, $zero
    sh $s3, 0x60($s0)
    sh $zero, 0x62($s0)
.L8002A12C:
    beq $s4, $zero, .L8002A14C
     addiu $s0, $s0, 0x108
    ori $s1, $s1, 0x2
    addu $a0, $s0, $zero
    jal TrackResetForEffect
     addu $a1, $s4, $zero
    sh $s3, 0x60($s0)
    sh $zero, 0x62($s0)
.L8002A14C:
    addiu $v1, $s2, -0x20
    lui $a1, %hi(effect_player)
    addiu $a1, $a1, %lo(effect_player)
    lw $v0, 0x0($a1)
    sllv $s1, $s1, $v1
    or $a0, $s1, $v0
    ori $v0, $zero, 0x3
    sllv $v0, $v0, $v1
    lui $v1, %hi(D_80099FD8)
    lw $v1, %lo(D_80099FD8)($v1)
    and $s1, $v0, $a0
    sw $a0, 0x0($a1)
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    or $v1, $s1, $v1
    nor $s1, $zero, $s1
    lui $at, %hi(D_80099FD8)
    sw $v1, %lo(D_80099FD8)($at)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    and $v0, $s1, $v0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FEC)
    lw $v0, %lo(D_80099FEC)($v0)
    and $v1, $s1, $v1
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    lui $v1, %hi(D_80099FF0)
    lw $v1, %lo(D_80099FF0)($v1)
    and $v0, $s1, $v0
    lui $at, %hi(D_80099FEC)
    sw $v0, %lo(D_80099FEC)($at)
    lui $v0, %hi(D_80099FF4)
    lw $v0, %lo(D_80099FF4)($v0)
    and $v1, $s1, $v1
    lui $at, %hi(D_80099FF0)
    sw $v1, %lo(D_80099FF0)($at)
    lui $v1, %hi(sound_driver_flags)
    lw $v1, %lo(sound_driver_flags)($v1)
    and $v0, $s1, $v0
    lui $at, %hi(D_80099FF4)
    sw $v0, %lo(D_80099FF4)($at)
    andi $v1, $v1, 0x2
    beq $v1, $zero, .L8002A250
     ori $v0, $zero, 0x2
    lui $v1, %hi(D_80099E0C)
    lhu $v1, %lo(D_80099E0C)($v1)
    nop
    bne $v1, $v0, .L8002A234
     addu $s1, $a0, $zero
    lui $v0, 0xC0
    and $v0, $s1, $v0
    sw $v0, 0x0($a1)
    lui $v0, 0xFF3F
    ori $v0, $v0, 0xFFFF
    j .L8002A238
     and $s1, $s1, $v0
.L8002A234:
    sw $zero, 0x0($a1)
.L8002A238:
    lui $v0, %hi(D_80099FDC)
    lw $v0, %lo(D_80099FDC)($v0)
    nop
    or $v0, $s1, $v0
    lui $at, %hi(D_80099FDC)
    sw $v0, %lo(D_80099FDC)($at)
.L8002A250:
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002A28C EffectStartMenu
# WHAT IT DOES: Starts a sound of the menu on the last two voices.
# HOW: Its tracks are marked, so that a stop of the other effects leaves them alone.
# Entry: the two scripts or 0. Exit: the tracks and effect_player.
.section .text.EffectStartMenu, "ax", @progbits
.globl EffectStartMenu
EffectStartMenu:
    addiu $sp, $sp, -0x20
    addu $v1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    sw $s1, 0x14($sp)
    lui $s1, %hi(menu_effect_tracks)
    addiu $s1, $s1, %lo(menu_effect_tracks)
    ori $v0, $zero, 0x101
    lui $at, %hi(D_80099E0E)
    sh $v0, %lo(D_80099E0E)($at)
    lui $at, %hi(D_80099F16)
    sh $v0, %lo(D_80099F16)($at)
    lui $v0, %hi(track_end_script)
    addiu $v0, $v0, %lo(track_end_script)
    sw $ra, 0x1C($sp)
    sw $v0, 0x0($s1)
    lui $at, %hi(D_80099EC0)
    sw $v0, %lo(D_80099EC0)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80099E0C)
    sh $v0, %lo(D_80099E0C)($at)
    lui $at, %hi(D_80099F14)
    sh $v0, %lo(D_80099F14)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_80099E08)
    sw $v0, %lo(D_80099E08)($at)
    lui $at, %hi(D_80099F10)
    sw $v0, %lo(D_80099F10)($at)
    beq $v1, $zero, .L8002A32C
     addu $s0, $zero, $zero
    ori $s0, $zero, 0x1
    addu $a0, $s1, $zero
    jal TrackResetForEffect
     addu $a1, $v1, $zero
    ori $v0, $zero, 0x4000
    lui $at, %hi(D_80099E18)
    sh $v0, %lo(D_80099E18)($at)
    lui $at, %hi(D_80099E1A)
    sh $zero, %lo(D_80099E1A)($at)
.L8002A32C:
    beq $s2, $zero, .L8002A354
     addiu $a0, $s1, 0x108
    ori $s0, $s0, 0x2
    jal TrackResetForEffect
     addu $a1, $s2, $zero
    ori $v0, $zero, 0x4000
    lui $at, %hi(D_80099F20)
    sh $v0, %lo(D_80099F20)($at)
    lui $at, %hi(D_80099F22)
    sh $zero, %lo(D_80099F22)($at)
.L8002A354:
    lui $a1, %hi(effect_player)
    addiu $a1, $a1, %lo(effect_player)
    sll $s0, $s0, 22
    lw $a0, 0x0($a1)
    lui $v1, %hi(D_80099FD8)
    lw $v1, %lo(D_80099FD8)($v1)
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    or $a0, $s0, $a0
    lui $s0, 0xC0
    or $v1, $v1, $s0
    lui $s0, 0xFF3F
    ori $s0, $s0, 0xFFFF
    and $v0, $v0, $s0
    sw $a0, 0x0($a1)
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD4)
    lw $v0, %lo(D_80099FD4)($v0)
    lui $at, %hi(D_80099FD8)
    sw $v1, %lo(D_80099FD8)($at)
    lui $v1, %hi(D_80099FEC)
    lw $v1, %lo(D_80099FEC)($v1)
    and $v0, $v0, $s0
    lui $at, %hi(D_80099FD4)
    sw $v0, %lo(D_80099FD4)($at)
    lui $v0, %hi(D_80099FF0)
    lw $v0, %lo(D_80099FF0)($v0)
    and $v1, $v1, $s0
    lui $at, %hi(D_80099FEC)
    sw $v1, %lo(D_80099FEC)($at)
    lui $v1, %hi(D_80099FF4)
    lw $v1, %lo(D_80099FF4)($v1)
    and $v0, $v0, $s0
    and $v1, $v1, $s0
    lui $at, %hi(D_80099FF0)
    sw $v0, %lo(D_80099FF0)($at)
    lui $at, %hi(D_80099FF4)
    sw $v1, %lo(D_80099FF4)($at)
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lui $v0, %hi(D_80099FDC)
    lw $v0, %lo(D_80099FDC)($v0)
    nop
    and $v0, $v0, $s0
    lui $at, %hi(D_80099FDC)
    sw $v0, %lo(D_80099FDC)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002A43C EffectsStop
# WHAT IT DOES: Stops all sound effects but the menu's.
# HOW: Their tracks get a script that ends at once, and their keys go up.
# Entry: nothing. Exit: the tracks and effect_player.
.section .text.EffectsStop, "ax", @progbits
.globl EffectsStop
EffectsStop:
    lui $a0, %hi(effect_tracks)
    addiu $a0, $a0, %lo(effect_tracks)
    ori $a1, $zero, 0x30
    ori $t0, $zero, 0x2
    ori $a3, $zero, 0x204
    lui $a2, %hi(track_end_script)
    addiu $a2, $a2, %lo(track_end_script)
    addiu $v1, $a0, 0x56
.L8002A45C:
    lhu $v0, -0x2($v1)
    nop
    beq $v0, $t0, .L8002A474
     addiu $a1, $a1, 0x1
    sh $a3, 0x0($v1)
    sw $a2, 0x0($a0)
.L8002A474:
    addiu $v1, $v1, 0x108
    andi $v0, $a1, 0xFFFF
    sltiu $v0, $v0, 0x38
    bne $v0, $zero, .L8002A45C
     addiu $a0, $a0, 0x108
    lui $v1, %hi(D_80099E0C)
    lhu $v1, %lo(D_80099E0C)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L8002A4E8
     lui $a1, 0xFF3F
    ori $a1, $a1, 0xFFFF
    lui $a0, 0xC0
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    and $v1, $v1, $a0
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    and $v0, $v0, $a1
    j .L8002A500
     and $v0, $v0, $v1
.L8002A4E8:
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    lui $at, %hi(D_80099FD0)
    sw $zero, %lo(D_80099FD0)($at)
    lui $at, %hi(D_80099FD4)
    sw $zero, %lo(D_80099FD4)($at)
.L8002A500:
    lui $at, %hi(D_80099FD8)
    sw $v0, %lo(D_80099FD8)($at)
    jr $ra
     nop

# @routine main 8002A510 EffectsMakeRoom
# WHAT IT DOES: Ends the effects on some of the voices to make room for a new one.
# HOW: One pair may lie anywhere. Two, three and four pairs are always the same voices. The tracks get a
#      script that ends at once, from the last down.
# Entry: the first of the last pair's voices, counted from 16; how many pairs. Exit: effect_player and the
#      tracks.
.section .text.EffectsMakeRoom, "ax", @progbits
.globl EffectsMakeRoom
EffectsMakeRoom:
    andi $a0, $a0, 0xFFFF
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(D_80099890)
    addiu $v1, $v1, %lo(D_80099890)
    addu $a2, $v0, $v1
    sll $a3, $a1, 1
    andi $a1, $a1, 0xFFFF
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L8002A5C4
     slti $v0, $a1, 0x3
    beq $v0, $zero, .L8002A558
     ori $v0, $zero, 0x1
    beq $a1, $v0, .L8002A574
     addiu $v0, $a0, 0x10
    j .L8002A68C
     andi $v0, $a3, 0xFFFF
.L8002A558:
    ori $v0, $zero, 0x3
    beq $a1, $v0, .L8002A604
     ori $v0, $zero, 0x4
    beq $a1, $v0, .L8002A644
     lui $a0, 0xFF00
    j .L8002A68C
     andi $v0, $a3, 0xFFFF
.L8002A574:
    ori $a0, $zero, 0x3
    sllv $a0, $a0, $v0
    nor $v1, $zero, $a0
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $a1, %hi(D_80099FD8)
    lw $a1, %lo(D_80099FD8)($a1)
    and $v0, $v1, $v0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD4)
    lw $v0, %lo(D_80099FD4)($v0)
    or $a0, $a0, $a1
    lui $at, %hi(D_80099FD8)
    sw $a0, %lo(D_80099FD8)($at)
    and $v1, $v1, $v0
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    j .L8002A68C
     andi $v0, $a3, 0xFFFF
.L8002A5C4:
    lui $a0, 0xFFC3
    ori $a0, $a0, 0xFFFF
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    and $v1, $v1, $a0
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    j .L8002A67C
     lui $v1, 0x3C
.L8002A604:
    lui $a0, 0xFFC0
    ori $a0, $a0, 0xFFFF
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    and $v1, $v1, $a0
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    j .L8002A67C
     lui $v1, 0x3F
.L8002A644:
    ori $a0, $a0, 0xFFFF
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    and $v1, $v1, $a0
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
    lui $v1, 0xFF
.L8002A67C:
    or $v0, $v0, $v1
    lui $at, %hi(D_80099FD8)
    sw $v0, %lo(D_80099FD8)($at)
    andi $v0, $a3, 0xFFFF
.L8002A68C:
    beq $v0, $zero, .L8002A6BC
     nop
    ori $a1, $zero, 0x204
    lui $a0, %hi(track_end_script)
    addiu $a0, $a0, %lo(track_end_script)
    ori $v1, $zero, 0xFFFF
.L8002A6A4:
    addu $a3, $a3, $v1
    sh $a1, 0x56($a2)
    sw $a0, 0x0($a2)
    andi $v0, $a3, 0xFFFF
    bne $v0, $zero, .L8002A6A4
     addiu $a2, $a2, -0x108
.L8002A6BC:
    jr $ra
     nop

# @routine main 8002A6C4 EffectFindScripts
# WHAT IT DOES: Finds the two scripts of a sound effect.
# HOW: The table has two offsets for each effect; 0xFFFF means that there is no script.
# Entry: where the scripts go, the effect. Exit: two pointers, 0 for none.
.section .text.EffectFindScripts, "ax", @progbits
.globl EffectFindScripts
EffectFindScripts:
    andi $a2, $a2, 0x3FF
    sll $a2, $a2, 1
    lui $v1, %hi(effect_offsets)
    lw $v1, %lo(effect_offsets)($v1)
    sll $v0, $a2, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L8002A6FC
     nop
    lui $v0, %hi(effect_scripts)
    lw $v0, %lo(effect_scripts)($v0)
    j .L8002A700
     addu $v0, $v1, $v0
.L8002A6FC:
    addu $v0, $zero, $zero
.L8002A700:
    addiu $a2, $a2, 0x1
    sw $v0, 0x0($a0)
    andi $v0, $a2, 0xFFFF
    lui $v1, %hi(effect_offsets)
    lw $v1, %lo(effect_offsets)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L8002A73C
     nop
    lui $v0, %hi(effect_scripts)
    lw $v0, %lo(effect_scripts)($v0)
    j .L8002A740
     addu $v0, $v1, $v0
.L8002A73C:
    addu $v0, $zero, $zero
.L8002A740:
    jr $ra
     sw $v0, 0x0($a1)

# @routine main 8002A748 SongVolumeRenew
# WHAT IT DOES: Has the volume of all music voices worked out again.
# HOW: Marks it as changed.
# Entry: nothing. Exit: the masks of the tracks' voices.
.section .text.SongVolumeRenew, "ax", @progbits
.globl SongVolumeRenew
SongVolumeRenew:
    lui $a1, %hi(music_active_voices)
    lw $a1, %lo(music_active_voices)($a1)
    lui $v0, %hi(sound_tracks)
    addiu $v0, $v0, %lo(sound_tracks)
    beq $a1, $zero, .L8002A790
     nop
    ori $a0, $zero, 0x1
    addiu $v1, $v0, 0xE0
.L8002A768:
    and $v0, $a1, $a0
    beq $v0, $zero, .L8002A784
     nop
    lw $v0, 0x0($v1)
    xor $a1, $a1, $a0
    ori $v0, $v0, 0x3
    sw $v0, 0x0($v1)
.L8002A784:
    addiu $v1, $v1, 0x108
    bne $a1, $zero, .L8002A768
     sll $a0, $a0, 1
.L8002A790:
    jr $ra
     nop

# @routine main 8002A798 EffectsVolumeRenew
# WHAT IT DOES: Has the volume of all effect voices worked out again.
# HOW: Marks it as changed.
# Entry: nothing. Exit: the masks of the tracks' voices.
.section .text.EffectsVolumeRenew, "ax", @progbits
.globl EffectsVolumeRenew
EffectsVolumeRenew:
    lui $a1, %hi(effect_player)
    lw $a1, %lo(effect_player)($a1)
    lui $v0, %hi(effect_tracks)
    addiu $v0, $v0, %lo(effect_tracks)
    beq $a1, $zero, .L8002A7E0
     nop
    lui $a0, 0x1
    addiu $v1, $v0, 0xE0
.L8002A7B8:
    and $v0, $a1, $a0
    beq $v0, $zero, .L8002A7D4
     nop
    lw $v0, 0x0($v1)
    xor $a1, $a1, $a0
    ori $v0, $v0, 0x3
    sw $v0, 0x0($v1)
.L8002A7D4:
    addiu $v1, $v1, 0x108
    bne $a1, $zero, .L8002A7B8
     sll $a0, $a0, 1
.L8002A7E0:
    jr $ra
     nop

# @routine main 8002A7E8 SongFindSounding
# WHAT IT DOES: Finds out which voices of the music still sound, before the song is kept or replaced.
# HOW: Asks the sound chip. A voice that takes turns with another counts as sounding if the other does.
# Entry: nothing. Exit: music_player with the keys that must go down again when the song comes back.
.section .text.SongFindSounding, "ax", @progbits
.globl SongFindSounding
SongFindSounding:
    lui $v1, %hi(music_active_voices)
    lw $v1, %lo(music_active_voices)($v1)
    lui $a1, %hi(D_8009A128)
    lw $a1, %lo(D_8009A128)($a1)
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    or $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $v0, $zero, $v0
    and $s2, $v1, $v0
    beq $s2, $zero, .L8002A938
     sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1
    ori $s3, $zero, 0x1
    lui $v0, %hi(D_8009A110)
    lw $v0, %lo(D_8009A110)($v0)
    lui $s1, %hi(D_80096630)
    addiu $s1, $s1, %lo(D_80096630)
    lui $at, %hi(D_8009A10C)
    sw $v0, %lo(D_8009A10C)($at)
.L8002A854:
    and $v0, $s2, $s0
    beq $v0, $zero, .L8002A92C
     nop
    jal SpuGetKeyStatus
     addu $a0, $s0, $zero
    bne $v0, $s3, .L8002A88C
     ori $v1, $zero, 0x600
    lw $v1, 0x10($s1)
    nop
    andi $v0, $v1, 0x200
    beq $v0, $zero, .L8002A8E0
     ori $v0, $v1, 0x400
    j .L8002A8E0
     sw $v0, 0x10($s1)
.L8002A88C:
    lw $v0, 0x10($s1)
    nop
    andi $v0, $v0, 0x600
    bne $v0, $v1, .L8002A900
     nor $v0, $zero, $s0
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    lui $v1, %hi(stream_voices)
    lw $v1, %lo(stream_voices)($v1)
    nop
    or $v0, $v0, $v1
    lw $v1, 0x0($s1)
    nor $v0, $zero, $v0
    sllv $a0, $s3, $v1
    and $v0, $v0, $a0
    beq $v0, $zero, .L8002A900
     nor $v0, $zero, $s0
    jal SpuGetKeyStatus
     nop
    bne $v0, $s3, .L8002A900
     nor $v0, $zero, $s0
.L8002A8E0:
    lui $v0, %hi(D_8009A10C)
    lw $v0, %lo(D_8009A10C)($v0)
    nop
    or $v0, $s0, $v0
    lui $at, %hi(D_8009A10C)
    sw $v0, %lo(D_8009A10C)($at)
    j .L8002A92C
     xor $s2, $s2, $s0
.L8002A900:
    lui $v1, %hi(D_8009A10C)
    lw $v1, %lo(D_8009A10C)($v1)
    lui $a0, %hi(D_8009A110)
    lw $a0, %lo(D_8009A110)($a0)
    and $v1, $v0, $v1
    and $v0, $v0, $a0
    lui $at, %hi(D_8009A10C)
    sw $v1, %lo(D_8009A10C)($at)
    lui $at, %hi(D_8009A110)
    sw $v0, %lo(D_8009A110)($at)
    xor $s2, $s2, $s0
.L8002A92C:
    addiu $s1, $s1, 0x108
    bne $s2, $zero, .L8002A854
     sll $s0, $s0, 1
.L8002A938:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002A958 EffectsFindSounding
# WHAT IT DOES: Finds out which sound effects are worth keeping when they are put aside.
# HOW: Only effects whose script goes round for ever are kept, and the menu's. For the others the voice
#      is given up.
# Entry: nothing. Exit: effect_player.
.section .text.EffectsFindSounding, "ax", @progbits
.globl EffectsFindSounding
EffectsFindSounding:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(effect_player)
    addiu $v0, $v0, %lo(effect_player)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s2, 0x0($v0)
    nop
    beq $s2, $zero, .L8002AA98
     lui $s0, 0x1
    lui $s3, %hi(effect_tracks)
    addiu $s3, $s3, %lo(effect_tracks)
    addu $s4, $v0, $zero
    lui $v0, %hi(D_80099FD4)
    lw $v0, %lo(D_80099FD4)($v0)
    addiu $s1, $s3, 0x54
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
.L8002A9AC:
    and $v0, $s2, $s0
    beq $v0, $zero, .L8002AA88
     nop
    jal TrackIsEndless
     addu $a0, $s3, $zero
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xCA
    bne $v0, $v1, .L8002AA3C
     ori $v0, $zero, 0x2
    jal SpuGetKeyStatus
     addu $a0, $s0, $zero
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L8002AA04
     nor $v0, $zero, $s0
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    nop
    or $v0, $s0, $v0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    j .L8002AA30
     lui $v0, 0x1
.L8002AA04:
    lui $v1, %hi(D_80099FD0)
    lw $v1, %lo(D_80099FD0)($v1)
    lui $a0, %hi(D_80099FD4)
    lw $a0, %lo(D_80099FD4)($a0)
    and $v1, $v0, $v1
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FD0)
    sw $v1, %lo(D_80099FD0)($at)
    lui $at, %hi(D_80099FD4)
    sw $v0, %lo(D_80099FD4)($at)
    lui $v0, 0x1
.L8002AA30:
    ori $v0, $v0, 0xFF93
    j .L8002AA84
     sw $v0, 0x8C($s1)
.L8002AA3C:
    lhu $v1, 0x0($s1)
    nop
    beq $v1, $v0, .L8002AA84
     nor $v1, $zero, $s0
    lw $v0, 0x0($s4)
    nop
    and $v0, $v1, $v0
    sw $v0, 0x0($s4)
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $a0, %hi(D_80099FD4)
    lw $a0, %lo(D_80099FD4)($a0)
    and $v0, $v1, $v0
    and $v1, $v1, $a0
    lui $at, %hi(D_80099FD0)
    sw $v0, %lo(D_80099FD0)($at)
    lui $at, %hi(D_80099FD4)
    sw $v1, %lo(D_80099FD4)($at)
.L8002AA84:
    xor $s2, $s2, $s0
.L8002AA88:
    addiu $s1, $s1, 0x108
    addiu $s3, $s3, 0x108
    bne $s2, $zero, .L8002A9AC
     sll $s0, $s0, 1
.L8002AA98:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8002AABC SongBringBack
# WHAT IT DOES: Goes on with a song that was kept.
# HOW: Takes back the player and its tracks, ends the tracks without a voice, and has all voices written
#      anew. If no volume is on its way already, the music comes in from a volume of 10 within a second.
# Entry: the place, 0 or 1. Exit: the tracks and music_player; the place is free.
.section .text.SongBringBack, "ax", @progbits
.globl SongBringBack
SongBringBack:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    andi $a1, $s0, 0xFFFF
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    sw $ra, 0x14($sp)
    lui $at, %hi(kept_music_voices)
    addiu $at, $at, %lo(kept_music_voices)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(music_active_voices)
    sw $v0, %lo(music_active_voices)($at)
    lui $at, %hi(D_8008333C)
    addiu $at, $at, %lo(D_8008333C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A10C)
    sw $v0, %lo(D_8009A10C)($at)
    lui $at, %hi(D_80083340)
    addiu $at, $at, %lo(D_80083340)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A110)
    sw $v0, %lo(D_8009A110)($at)
    lui $at, %hi(D_8008334C)
    addiu $at, $at, %lo(D_8008334C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A11C)
    sw $v0, %lo(D_8009A11C)($at)
    lui $at, %hi(D_80083350)
    addiu $at, $at, %lo(D_80083350)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A120)
    sw $v0, %lo(D_8009A120)($at)
    lui $at, %hi(D_8008337C)
    addiu $at, $at, %lo(D_8008337C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A14C)
    sh $v0, %lo(D_8009A14C)($at)
    lui $at, %hi(D_80083354)
    addiu $at, $at, %lo(D_80083354)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A124)
    sw $v0, %lo(D_8009A124)($at)
    lui $at, %hi(D_80083358)
    addiu $at, $at, %lo(D_80083358)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A128)
    sw $v0, %lo(D_8009A128)($at)
    lui $at, %hi(D_8008335C)
    addiu $at, $at, %lo(D_8008335C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A12C)
    sw $v0, %lo(D_8009A12C)($at)
    lui $at, %hi(D_8008337E)
    addiu $at, $at, %lo(D_8008337E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A14E)
    sh $v0, %lo(D_8009A14E)($at)
    lui $at, %hi(D_80083380)
    addiu $at, $at, %lo(D_80083380)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A150)
    sh $v0, %lo(D_8009A150)($at)
    lui $at, %hi(D_80083382)
    addiu $at, $at, %lo(D_80083382)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A152)
    sh $v0, %lo(D_8009A152)($at)
    lui $at, %hi(D_80083374)
    addiu $at, $at, %lo(D_80083374)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A144)
    sw $v0, %lo(D_8009A144)($at)
    lui $at, %hi(D_80083378)
    addiu $at, $at, %lo(D_80083378)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A148)
    sw $v0, %lo(D_8009A148)($at)
    lui $at, %hi(D_80083384)
    addiu $at, $at, %lo(D_80083384)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A154)
    sh $v0, %lo(D_8009A154)($at)
    lui $at, %hi(D_80083386)
    addiu $at, $at, %lo(D_80083386)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A156)
    sh $v0, %lo(D_8009A156)($at)
    lui $at, %hi(D_80083360)
    addiu $at, $at, %lo(D_80083360)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A130)
    sw $v0, %lo(D_8009A130)($at)
    lui $at, %hi(D_80083364)
    addiu $at, $at, %lo(D_80083364)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A134)
    sw $v0, %lo(D_8009A134)($at)
    lui $at, %hi(D_80083368)
    addiu $at, $at, %lo(D_80083368)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A138)
    sw $v0, %lo(D_8009A138)($at)
    lui $at, %hi(D_80083388)
    addiu $at, $at, %lo(D_80083388)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A158)
    sh $v0, %lo(D_8009A158)($at)
    lui $at, %hi(D_8008336C)
    addiu $at, $at, %lo(D_8008336C)
    addu $at, $at, $v1
    lw $a0, 0x0($at)
    nop
    lui $at, %hi(D_8009A13C)
    sw $a0, %lo(D_8009A13C)($at)
    lui $at, %hi(D_8008338A)
    addiu $at, $at, %lo(D_8008338A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A15A)
    sh $v0, %lo(D_8009A15A)($at)
    lui $at, %hi(D_8008338C)
    addiu $at, $at, %lo(D_8008338C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(music_beat)
    sh $v0, %lo(music_beat)($at)
    lui $at, %hi(D_8008338E)
    addiu $at, $at, %lo(D_8008338E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009A15E)
    sh $v0, %lo(D_8009A15E)($at)
    lui $at, %hi(D_80083390)
    addiu $at, $at, %lo(D_80083390)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a2, %hi(D_800804D0)
    addiu $a2, $a2, %lo(D_800804D0)
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_8009A160)
    sh $v0, %lo(D_8009A160)($at)
    lui $at, %hi(D_80083392)
    addiu $at, $at, %lo(D_80083392)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    ori $a0, $a0, 0x80
    lui $at, %hi(D_8009A13C)
    sw $a0, %lo(D_8009A13C)($at)
    lui $at, %hi(music_measure)
    sh $v0, %lo(music_measure)($at)
    bne $a1, $zero, .L8002ADD0
     ori $v1, $zero, 0x630
    addiu $a2, $a2, -0x18C0
.L8002ADD0:
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    ori $a1, $zero, 0xFFFF
.L8002ADDC:
    addu $v1, $v1, $a1
    lw $v0, 0x0($a2)
    addiu $a2, $a2, 0x4
    sw $v0, 0x0($a0)
    andi $v0, $v1, 0xFFFF
    bne $v0, $zero, .L8002ADDC
     addiu $a0, $a0, 0x4
    lui $a3, %hi(music_active_voices)
    lw $a3, %lo(music_active_voices)($a3)
    nop
    beq $a3, $zero, .L8002AE4C
     ori $v1, $zero, 0x18
    lui $a2, %hi(sound_tracks)
    addiu $a2, $a2, %lo(sound_tracks)
    ori $a1, $zero, 0x1
    ori $t1, $zero, 0x204
    lui $t0, %hi(track_end_script)
    addiu $t0, $t0, %lo(track_end_script)
    ori $a0, $zero, 0xFFFF
.L8002AE28:
    and $v0, $a3, $a1
    bne $v0, $zero, .L8002AE3C
     addu $v1, $v1, $a0
    sh $t1, 0x56($a2)
    sw $t0, 0x0($a2)
.L8002AE3C:
    addiu $a2, $a2, 0x108
    andi $v0, $v1, 0xFFFF
    bne $v0, $zero, .L8002AE28
     sll $a1, $a1, 1
.L8002AE4C:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, %hi(sound_tracks)
    addiu $a2, $a2, %lo(sound_tracks)
    lui $v1, %hi(D_8009A128)
    lw $v1, %lo(D_8009A128)($v1)
    lui $v0, %hi(D_8009A10C)
    lw $v0, %lo(D_8009A10C)($v0)
    or $a3, $a3, $v1
    nor $v0, $zero, $v0
    and $v0, $v0, $a0
    lui $at, %hi(D_8009A114)
    sw $v0, %lo(D_8009A114)($at)
    beq $a3, $zero, .L8002AEC8
     ori $a1, $zero, 0x1
    lui $t0, 0x1
    ori $t0, $t0, 0xFF93
    addiu $a0, $a2, 0xE0
.L8002AE94:
    and $v0, $a3, $a1
    beq $v0, $zero, .L8002AEBC
     nop
    xor $a3, $a3, $a1
    lhu $v0, -0x8A($a0)
    lw $v1, 0x0($a0)
    addiu $v0, $v0, 0x202
    or $v1, $v1, $t0
    sh $v0, -0x8A($a0)
    sw $v1, 0x0($a0)
.L8002AEBC:
    addiu $a0, $a0, 0x108
    bne $a3, $zero, .L8002AE94
     sll $a1, $a1, 1
.L8002AEC8:
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lui $v0, %hi(music_volume_time)
    lh $v0, %lo(music_volume_time)($v0)
    nop
    bne $v0, $zero, .L8002AF5C
     andi $v0, $s0, 0xFFFF
    lui $v0, %hi(D_8009C5A8)
    lhu $v0, %lo(D_8009C5A8)($v0)
    nop
    bne $v0, $zero, .L8002AF5C
     andi $v0, $s0, 0xFFFF
    lui $a0, 0x8888
    ori $a0, $a0, 0x8889
    lui $v1, %hi(music_volume)
    lw $v1, %lo(music_volume)($v1)
    lui $v0, 0xFFF6
    addu $v1, $v1, $v0
    mult $v1, $a0
    ori $v0, $zero, 0x3C
    lui $at, %hi(music_volume_time)
    sh $v0, %lo(music_volume_time)($at)
    lui $v0, 0xA
    lui $at, %hi(music_volume)
    sw $v0, %lo(music_volume)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(music_volume_step)
    sw $v0, %lo(music_volume_step)($at)
    andi $v0, $s0, 0xFFFF
.L8002AF5C:
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    sll $v1, $v1, 5
    lui $at, %hi(D_8008337E)
    addiu $at, $at, %lo(D_8008337E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L8002AFA4
     nop
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    lui $at, %hi(music_active_voices)
    sw $zero, %lo(music_active_voices)($at)
    lui $at, %hi(D_8009A118)
    sw $v0, %lo(D_8009A118)($at)
.L8002AFA4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002AFB8 SongMoveToFadeOut
# WHAT IT DOES: Moves the music to the second place, where it will fade out under the next song.
# HOW: Copies the tracks, the player and the song itself, and turns all pointers into the song to the
#      copy. All voices begin to fade at once: the lower a voice, the longer it takes.
# Entry: music_fade_ticks, the ticks one voice takes longer than the next. Exit: the second music and voice_fades.
.section .text.SongMoveToFadeOut, "ax", @progbits
.globl SongMoveToFadeOut
SongMoveToFadeOut:
    ori $a1, $zero, 0x630
    lui $v1, %hi(sound_tracks)
    addiu $v1, $v1, %lo(sound_tracks)
    addiu $a0, $v1, 0x18C0
    ori $a2, $zero, 0xFFFF
.L8002AFCC:
    addu $a1, $a1, $a2
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a0)
    andi $v0, $a1, 0xFFFF
    bne $v0, $zero, .L8002AFCC
     addiu $a0, $a0, 0x4
    ori $a1, $zero, 0x18
    lui $v1, %hi(music_player)
    addiu $v1, $v1, %lo(music_player)
    addiu $a0, $v1, 0x60
    ori $a2, $zero, 0xFFFF
.L8002AFFC:
    addu $a1, $a1, $a2
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a0)
    andi $v0, $a1, 0xFFFF
    bne $v0, $zero, .L8002AFFC
     addiu $a0, $a0, 0x4
    lui $v1, %hi(song_data)
    addiu $v1, $v1, %lo(song_data)
    addiu $a0, $v1, 0x3000
    ori $a1, $zero, 0xC00
    ori $a2, $zero, 0xFFFF
.L8002B02C:
    addu $a1, $a1, $a2
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    sw $v0, 0x0($a0)
    andi $v0, $a1, 0xFFFF
    bne $v0, $zero, .L8002B02C
     addiu $a0, $a0, 0x4
    lui $a2, %hi(D_80097EC8)
    addiu $a2, $a2, %lo(D_80097EC8)
    ori $a1, $zero, 0x18
    ori $a3, $zero, 0xFFFF
    addiu $a0, $a2, 0x24
.L8002B05C:
    lw $v0, 0x0($a2)
    addu $a1, $a1, $a3
    addiu $v0, $v0, 0x3000
    sw $v0, 0x0($a2)
    addiu $a2, $a2, 0x108
    lw $v0, -0x10($a0)
    lw $v1, -0x20($a0)
    addiu $v0, $v0, 0x3000
    sw $v0, -0x10($a0)
    lw $v0, -0x1C($a0)
    addiu $v1, $v1, 0x3000
    sw $v1, -0x20($a0)
    lw $v1, -0x18($a0)
    addiu $v0, $v0, 0x3000
    sw $v0, -0x1C($a0)
    lw $v0, -0x14($a0)
    addiu $v1, $v1, 0x3000
    sw $v1, -0x18($a0)
    lw $v1, 0x0($a0)
    addiu $v0, $v0, 0x3000
    addiu $v1, $v1, 0x18
    sw $v0, -0x14($a0)
    sw $v1, 0x0($a0)
    andi $v0, $a1, 0xFFFF
    bne $v0, $zero, .L8002B05C
     addiu $a0, $a0, 0x108
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x18
    lui $a3, 0x7F
    ori $a3, $a3, 0x8000
    lui $t0, %hi(music_fade_ticks)
    lhu $t0, %lo(music_fade_ticks)($t0)
    ori $t1, $zero, 0xFFFF
.L8002B0E0:
    andi $v0, $a2, 0xFFFF
    mult $t0, $v0
    mflo $a0
    div $zero, $a3, $a0
    bne $a0, $zero, .L8002B0FC
     nop
    break 7
.L8002B0FC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L8002B114
     lui $at, 0x8000
    bne $a3, $at, .L8002B114
     nop
    break 6
.L8002B114:
    mflo $a0
    mult $a2, $t0
    andi $v1, $a1, 0xFFFF
    addiu $a1, $a1, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(voice_fades)
    addiu $at, $at, %lo(voice_fades)
    addu $at, $at, $v0
    sw $a3, 0x0($at)
    mflo $v1
    lui $at, %hi(D_8009C5A8)
    addiu $at, $at, %lo(D_8009C5A8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    subu $a0, $zero, $a0
    lui $at, %hi(D_8009C5A4)
    addiu $at, $at, %lo(D_8009C5A4)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    andi $v0, $a1, 0xFFFF
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L8002B0E0
     addu $a2, $a2, $t1
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $at, %hi(second_music_voices)
    sw $v0, %lo(second_music_voices)($at)
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    addiu $v1, $zero, -0x101
    and $v0, $v0, $v1
    lui $at, %hi(sound_driver_flags)
    sw $v0, %lo(sound_driver_flags)($at)
    jr $ra
     nop

# @routine main 8002B1A8 SongStateCopy
# WHAT IT DOES: Copies a player of music with its 24 tracks.
# HOW: Word by word.
# Entry: the tracks, where they go, the player, where it goes. Exit: the copies.
.section .text.SongStateCopy, "ax", @progbits
.globl SongStateCopy
SongStateCopy:
    ori $v1, $zero, 0x630
    ori $t0, $zero, 0xFFFF
.L8002B1B0:
    addu $v1, $v1, $t0
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    sw $v0, 0x0($a1)
    andi $v0, $v1, 0xFFFF
    bne $v0, $zero, .L8002B1B0
     addiu $a1, $a1, 0x4
    ori $v1, $zero, 0x18
    ori $a0, $zero, 0xFFFF
.L8002B1D4:
    addu $v1, $v1, $a0
    lw $v0, 0x0($a2)
    addiu $a2, $a2, 0x4
    sw $v0, 0x0($a3)
    andi $v0, $v1, 0xFFFF
    bne $v0, $zero, .L8002B1D4
     addiu $a3, $a3, 0x4
    jr $ra
     nop
