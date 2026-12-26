# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8003032C SoundDriverSlide
# WHAT IT DOES: Moves on, on every fourth tick, what commands of the game let slide.
# HOW: First the volume of the disc's sound, then the music's own volume, tempo and pitch if the music is
#      not stopped. An effect that has faded out is ended. While a song comes in, each voice of the old
#      one gets quieter; when one is silent the new song takes it and gets louder on it.
# Entry: the times and steps the commands have left. Exit: the values, and marks on the voices that
#      change.
.section .text.SoundDriverSlide, "ax", @progbits
.globl SoundDriverSlide
SoundDriverSlide:
    lui $v0, %hi(driver_tick_count)
    lhu $v0, %lo(driver_tick_count)($v0)
    addiu $sp, $sp, -0x50
    sw $ra, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(driver_tick_count)
    sh $v0, %lo(driver_tick_count)($at)
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L80030854
     nop
    lui $v0, %hi(disc_volume_time)
    lh $v0, %lo(disc_volume_time)($v0)
    nop
    beq $v0, $zero, .L800303B4
     addu $v1, $v0, $zero
    lui $v0, %hi(disc_volume)
    lw $v0, %lo(disc_volume)($v0)
    lui $a0, %hi(disc_volume_step)
    lw $a0, %lo(disc_volume_step)($a0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(disc_volume_time)
    sh $v1, %lo(disc_volume_time)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(disc_volume)
    sw $v0, %lo(disc_volume)($at)
    jal DiscVolumeWrite
     nop
.L800303B4:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L8003050C
     nop
    lui $v0, %hi(music_volume_time)
    lh $v0, %lo(music_volume_time)($v0)
    nop
    beq $v0, $zero, .L8003045C
     addu $a0, $v0, $zero
    lui $v1, %hi(music_volume)
    lw $v1, %lo(music_volume)($v1)
    lui $a1, %hi(music_volume_step)
    lw $a1, %lo(music_volume_step)($a1)
    addiu $v0, $a0, -0x1
    lui $at, %hi(music_volume_time)
    sh $v0, %lo(music_volume_time)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L80030430
     addu $s0, $v1, $a1
    lui $v0, 0x7F
    and $v0, $s0, $v0
    bne $v0, $zero, .L80030430
     nop
    bgez $a1, .L80030434
     lui $v0, 0x7F
    jal SongStopBoth
     nop
    j .L80030454
     nop
.L80030430:
    lui $v0, 0x7F
.L80030434:
    lui $v1, %hi(music_volume)
    lw $v1, %lo(music_volume)($v1)
    and $a0, $s0, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L80030454
     nop
    jal SongVolumeRenew
     nop
.L80030454:
    lui $at, %hi(music_volume)
    sw $s0, %lo(music_volume)($at)
.L8003045C:
    lui $v0, %hi(music_tempo_time)
    lh $v0, %lo(music_tempo_time)($v0)
    nop
    beq $v0, $zero, .L80030498
     addu $v1, $v0, $zero
    lui $v0, %hi(music_tempo_change)
    lw $v0, %lo(music_tempo_change)($v0)
    lui $a0, %hi(music_tempo_step)
    lw $a0, %lo(music_tempo_step)($a0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(music_tempo_time)
    sh $v1, %lo(music_tempo_time)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(music_tempo_change)
    sw $v0, %lo(music_tempo_change)($at)
.L80030498:
    lui $v0, %hi(music_pitch_time)
    lh $v0, %lo(music_pitch_time)($v0)
    nop
    beq $v0, $zero, .L8003050C
     addu $a1, $v0, $zero
    lui $v1, %hi(music_pitch_change)
    lw $v1, %lo(music_pitch_change)($v1)
    lui $a0, %hi(music_pitch_step)
    lw $a0, %lo(music_pitch_step)($a0)
    addiu $v0, $a1, -0x1
    lui $at, %hi(music_pitch_time)
    sh $v0, %lo(music_pitch_time)($at)
    lui $v0, 0xFF
    addu $s0, $v1, $a0
    and $a0, $s0, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L80030504
     nop
    ori $s1, $zero, 0x18
    lui $v1, %hi(D_80095D3C)
    addiu $v1, $v1, %lo(D_80095D3C)
.L800304EC:
    lw $v0, 0x0($v1)
    addiu $s1, $s1, -0x1
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    bne $s1, $zero, .L800304EC
     addiu $v1, $v1, 0x108
.L80030504:
    lui $at, %hi(music_pitch_change)
    sw $s0, %lo(music_pitch_change)($at)
.L8003050C:
    lui $a2, %hi(effect_player)
    lw $a2, %lo(effect_player)($a2)
    nop
    beq $a2, $zero, .L800306B0
     nop
    lui $s4, %hi(effect_tracks)
    addiu $s4, $s4, %lo(effect_tracks)
    lui $s1, 0x1
    ori $a3, $zero, 0xFFFF
    addiu $a1, $s4, 0x3C
.L80030534:
    and $v0, $a2, $s1
    beq $v0, $zero, .L800306A0
     nop
    lhu $v0, 0x22($a1)
    nop
    beq $v0, $zero, .L80030600
     nop
    lhu $v0, 0x22($a1)
    lh $v1, 0x8A($a1)
    lh $a0, 0x8C($a1)
    addu $v0, $v0, $a3
    sh $v0, 0x22($a1)
    lhu $v0, 0x22($a1)
    nop
    bne $v0, $zero, .L800305D8
     addu $s0, $v1, $a0
    andi $v0, $s0, 0xFF00
    bne $v0, $zero, .L800305D8
     nop
    bgez $a0, .L800305D8
     nor $v1, $zero, $s1
    lui $v0, %hi(D_8009962C)
    lw $v0, %lo(D_8009962C)($v0)
    nop
    or $v0, $s1, $v0
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
    lui $v0, %hi(D_80099624)
    lw $v0, %lo(D_80099624)($v0)
    lui $a0, %hi(D_80099628)
    lw $a0, %lo(D_80099628)($a0)
    and $v0, $v1, $v0
    and $v1, $v1, $a0
    lui $at, %hi(D_80099624)
    sw $v0, %lo(D_80099624)($at)
    lui $v0, %hi(track_end_script)
    addiu $v0, $v0, %lo(track_end_script)
    lui $at, %hi(D_80099628)
    sw $v1, %lo(D_80099628)($at)
    j .L800305FC
     sw $v0, 0x0($s4)
.L800305D8:
    lh $v0, 0x8A($a1)
    andi $v1, $s0, 0xFF00
    andi $v0, $v0, 0xFF00
    beq $v1, $v0, .L800305FC
     nop
    lw $v0, 0xA4($a1)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xA4($a1)
.L800305FC:
    sh $s0, 0x8A($a1)
.L80030600:
    lhu $v0, 0x26($a1)
    nop
    beq $v0, $zero, .L80030650
     nop
    lhu $v0, 0x26($a1)
    lhu $a0, 0x24($a1)
    lh $v1, 0x8E($a1)
    addu $v0, $v0, $a3
    addu $s0, $a0, $v1
    sh $v0, 0x26($a1)
    lhu $v0, 0x24($a1)
    andi $v1, $s0, 0xFF00
    andi $v0, $v0, 0xFF00
    beq $v1, $v0, .L8003064C
     nop
    lw $v0, 0xA4($a1)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xA4($a1)
.L8003064C:
    sh $s0, 0x24($a1)
.L80030650:
    lhu $v0, 0x1E($a1)
    nop
    beq $v0, $zero, .L8003069C
     nop
    lhu $v0, 0x1E($a1)
    lw $v1, 0x0($a1)
    lw $a0, 0x4($a1)
    addu $v0, $v0, $a3
    addu $s0, $v1, $a0
    sh $v0, 0x1E($a1)
    andi $v0, $s0, 0xFF00
    andi $v1, $v1, 0xFF00
    beq $v0, $v1, .L80030698
     nop
    lw $v0, 0xA4($a1)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0xA4($a1)
.L80030698:
    sw $s0, 0x0($a1)
.L8003069C:
    xor $a2, $a2, $s1
.L800306A0:
    sll $s1, $s1, 1
    addiu $a1, $a1, 0x108
    bne $a2, $zero, .L80030534
     addiu $s4, $s4, 0x108
.L800306B0:
    lui $v1, %hi(D_8009BBF8)
    addiu $v1, $v1, %lo(D_8009BBF8)
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80030854
     addiu $s6, $v1, -0x8
    lui $s4, %hi(D_8009751C)
    addiu $s4, $s4, %lo(D_8009751C)
    ori $s1, $zero, 0x1
    lui $s2, %hi(D_800997B8)
    addiu $s2, $s2, %lo(D_800997B8)
    addu $s0, $v1, $zero
    addiu $s3, $s4, -0x17E0
    addiu $s5, $s4, 0xE0
.L800306E8:
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L80030854
     nop
    lhu $v0, 0x0($s0)
    lw $v1, -0x4($s0)
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s0)
    lw $v0, 0x0($s6)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($s6)
    lw $v0, 0x0($s5)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0x0($s5)
    lw $v0, 0x0($s3)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0x0($s3)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L8003082C
     nop
    lui $a0, %hi(second_music_voices)
    lw $a0, %lo(second_music_voices)($a0)
    nop
    and $v0, $s1, $a0
    beq $v0, $zero, .L8003082C
     xor $v0, $s1, $a0
    lw $v1, 0x0($s2)
    lui $at, %hi(second_music_voices)
    sw $v0, %lo(second_music_voices)($at)
    and $v1, $s1, $v1
    beq $v1, $zero, .L800307AC
     addu $a0, $s4, $zero
    addiu $a1, $s2, -0x4
    jal OrderEnd
     addu $a2, $s1, $zero
    nor $v1, $zero, $s1
    lw $v0, 0x4($s2)
    lw $a0, 0x8($s2)
    and $v0, $v1, $v0
    sw $v0, 0x4($s2)
    lw $v0, 0xC($s2)
    and $v1, $v1, $a0
    sw $v1, 0x8($s2)
    or $v0, $s1, $v0
    sw $v0, 0xC($s2)
.L800307AC:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L800307E8
     lui $v1, 0x1
    lw $v0, 0x0($s3)
    ori $v1, $v1, 0xFF90
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
    lw $v0, -0x58($s2)
    lw $v1, -0x5C($s2)
    and $v0, $s1, $v0
    or $v0, $v0, $v1
    sw $v0, -0x5C($s2)
.L800307E8:
    lui $v0, 0x7F
    lui $v1, %hi(music_fade_ticks)
    lhu $v1, %lo(music_fade_ticks)($v1)
    ori $v0, $v0, 0x8000
    div $zero, $v0, $v1
    bne $v1, $zero, .L80030808
     nop
    break 7
.L80030808:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80030820
     lui $at, 0x8000
    bne $v0, $at, .L80030820
     nop
    break 6
.L80030820:
    mflo $v0
    sh $v1, 0x0($s0)
    sw $v0, -0x4($s0)
.L8003082C:
    sll $s1, $s1, 1
    addiu $s5, $s5, 0x108
    addiu $s4, $s4, 0x108
    addiu $s3, $s3, 0x108
    addiu $s0, $s0, 0xC
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    and $v0, $s1, $v0
    bne $v0, $zero, .L800306E8
     addiu $s6, $s6, 0xC
.L80030854:
    lw $ra, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine main 80030880 SoundDriverTick
# WHAT IT DOES: Runs the sound driver for one tick.
# HOW: Sends out what the last tick worked out. Then each player adds its tempo, with the change the game
#      asked for, to a counter; when that runs over 16 bits the player goes on by one step. In a step
#      each track counts the two times of its note down: at the end of the one the key goes up, at the
#      end of the other the script is read on. The music also counts beats and measures. At the end come
#      a waiting command and what slides.
# Entry: the players and their tracks. Exit: the same, one tick later.
.section .text.SoundDriverTick, "ax", @progbits
.globl SoundDriverTick
SoundDriverTick:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal VoicesUpdate
     sw $s0, 0x10($sp)
    lui $s3, %hi(music_active_voices)
    lw $s3, %lo(music_active_voices)($s3)
    nop
    beq $s3, $zero, .L80030AF8
     nop
    lui $v1, %hi(D_80062E7E)
    lbu $v1, %lo(D_80062E7E)($v1)
    lui $a0, %hi(D_8009976E)
    lhu $a0, %lo(D_8009976E)($a0)
    beq $v1, $zero, .L800308EC
     sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L800308E4
     mult $a0, $v1
    mflo $v0
    srl $v0, $v0, 7
    j .L800308EC
     addu $a0, $a0, $v0
.L800308E4:
    mflo $v0
    srl $a0, $v0, 8
.L800308EC:
    lui $v0, %hi(D_80099774)
    lw $v0, %lo(D_80099774)($v0)
    nop
    addu $v1, $a0, $v0
    lui $v0, 0xFFFF
    and $v0, $v1, $v0
    lui $at, %hi(D_80099774)
    sw $v1, %lo(D_80099774)($at)
    bne $v0, $zero, .L8003092C
     ori $s0, $zero, 0x1
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80030AF8
     nop
.L8003092C:
    lui $s2, %hi(sound_tracks)
    addiu $s2, $s2, %lo(sound_tracks)
    addiu $s1, $s2, 0x56
    andi $v0, $v1, 0xFFFF
    lui $at, %hi(D_80099774)
    sw $v0, %lo(D_80099774)($at)
    lui $at, %hi(second_music_runs)
    sw $zero, %lo(second_music_runs)($at)
.L8003094C:
    and $v0, $s3, $s0
    beq $v0, $zero, .L800309E0
     ori $v1, $zero, 0xFEFF
    lhu $v0, 0x0($s1)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L8003098C
     sh $v1, 0x0($s1)
    addu $a0, $s2, $zero
    lui $a1, %hi(music_player)
    addiu $a1, $a1, %lo(music_player)
    jal TrackReadNote
     addu $a2, $s0, $zero
    j .L800309CC
     addu $a0, $s2, $zero
.L8003098C:
    andi $v0, $v1, 0xFF00
    bne $v0, $zero, .L800309CC
     addu $a0, $s2, $zero
    ori $v0, $v1, 0x100
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_80099764)
    lw $v0, %lo(D_80099764)($v0)
    lui $v1, %hi(D_80099760)
    lw $v1, %lo(D_80099760)($v1)
    or $v0, $s0, $v0
    lui $at, %hi(D_80099764)
    sw $v0, %lo(D_80099764)($at)
    nor $v0, $zero, $s0
    and $v0, $v0, $v1
    lui $at, %hi(D_80099760)
    sw $v0, %lo(D_80099760)($at)
.L800309CC:
    lui $a1, %hi(music_player)
    addiu $a1, $a1, %lo(music_player)
    jal TrackSlideSong
     addu $a2, $s0, $zero
    xor $s3, $s3, $s0
.L800309E0:
    addiu $s1, $s1, 0x108
    addiu $s2, $s2, 0x108
    bne $s3, $zero, .L8003094C
     sll $s0, $s0, 1
    lui $v1, %hi(D_8009979C)
    lhu $v1, %lo(D_8009979C)($v1)
    nop
    beq $v1, $zero, .L80030A28
     addiu $v1, $v1, -0x1
    lui $v0, %hi(D_8009976C)
    lw $v0, %lo(D_8009976C)($v0)
    lui $a0, %hi(D_80099770)
    lw $a0, %lo(D_80099770)($a0)
    lui $at, %hi(D_8009979C)
    sh $v1, %lo(D_8009979C)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_8009976C)
    sw $v0, %lo(D_8009976C)($at)
.L80030A28:
    lui $v0, %hi(D_800997A4)
    lhu $v0, %lo(D_800997A4)($v0)
    nop
    beq $v0, $zero, .L80030A74
     addiu $v0, $v0, -0x1
    lui $at, %hi(D_800997A4)
    sh $v0, %lo(D_800997A4)($at)
    lui $v0, %hi(D_80099794)
    lw $v0, %lo(D_80099794)($v0)
    lui $a0, %hi(D_80099798)
    lw $a0, %lo(D_80099798)($a0)
    lui $v1, %hi(D_8009978C)
    lw $v1, %lo(D_8009978C)($v1)
    addu $v0, $v0, $a0
    ori $v1, $v1, 0x80
    lui $at, %hi(D_80099794)
    sw $v0, %lo(D_80099794)($at)
    lui $at, %hi(D_8009978C)
    sw $v1, %lo(D_8009978C)($at)
.L80030A74:
    lui $v1, %hi(D_800997AE)
    lhu $v1, %lo(D_800997AE)($v1)
    nop
    beq $v1, $zero, .L80030AF8
     nop
    lui $v0, %hi(D_800997B0)
    lhu $v0, %lo(D_800997B0)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800997B0)
    sh $v0, %lo(D_800997B0)($at)
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80030AF8
     nop
    lui $v0, %hi(music_beat)
    lhu $v0, %lo(music_beat)($v0)
    lui $v1, %hi(D_800997AA)
    lhu $v1, %lo(D_800997AA)($v1)
    lui $at, %hi(D_800997B0)
    sh $zero, %lo(D_800997B0)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(music_beat)
    sh $v0, %lo(music_beat)($at)
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80030AF8
     nop
    lui $v0, %hi(music_measure)
    lhu $v0, %lo(music_measure)($v0)
    lui $at, %hi(music_beat)
    sh $zero, %lo(music_beat)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(music_measure)
    sh $v0, %lo(music_measure)($at)
.L80030AF8:
    lui $s3, %hi(D_800997B8)
    lw $s3, %lo(D_800997B8)($s3)
    nop
    beq $s3, $zero, .L80030C7C
     nop
    lui $v1, %hi(D_80062E7E)
    lbu $v1, %lo(D_80062E7E)($v1)
    lui $a0, %hi(D_800997CE)
    lhu $a0, %lo(D_800997CE)($a0)
    beq $v1, $zero, .L80030B44
     sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L80030B3C
     mult $a0, $v1
    mflo $v0
    srl $v0, $v0, 7
    j .L80030B44
     addu $a0, $a0, $v0
.L80030B3C:
    mflo $v0
    srl $a0, $v0, 8
.L80030B44:
    lui $a1, %hi(D_800997D4)
    addiu $a1, $a1, %lo(D_800997D4)
    lw $v0, 0x0($a1)
    nop
    addu $v1, $a0, $v0
    lui $v0, 0xFFFF
    and $v0, $v1, $v0
    bne $v0, $zero, .L80030B80
     sw $v1, 0x0($a1)
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80030C7C
     nop
.L80030B80:
    ori $s0, $zero, 0x1
    lui $s2, %hi(D_8009751C)
    addiu $s2, $s2, %lo(D_8009751C)
    addiu $s4, $a1, -0x10
    addiu $s1, $s2, 0x56
    andi $v0, $v1, 0xFFFF
    sw $v0, 0x0($a1)
    ori $v0, $zero, 0x1
    lui $at, %hi(second_music_runs)
    sw $v0, %lo(second_music_runs)($at)
.L80030BA8:
    and $v0, $s3, $s0
    beq $v0, $zero, .L80030C2C
     ori $v1, $zero, 0xFEFF
    lhu $v0, 0x0($s1)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L80030BE8
     sh $v1, 0x0($s1)
    addu $a0, $s2, $zero
    lui $a1, %hi(D_800997B4)
    addiu $a1, $a1, %lo(D_800997B4)
    jal TrackReadNote
     addu $a2, $s0, $zero
    j .L80030C18
     addu $a0, $s2, $zero
.L80030BE8:
    andi $v0, $v1, 0xFF00
    bne $v0, $zero, .L80030C18
     addu $a0, $s2, $zero
    ori $v0, $v1, 0x100
    sh $v0, 0x0($s1)
    lw $v0, 0x0($s4)
    lw $v1, -0x4($s4)
    or $v0, $s0, $v0
    sw $v0, 0x0($s4)
    nor $v0, $zero, $s0
    and $v0, $v0, $v1
    sw $v0, -0x4($s4)
.L80030C18:
    lui $a1, %hi(D_800997B4)
    addiu $a1, $a1, %lo(D_800997B4)
    jal TrackSlideSong
     addu $a2, $s0, $zero
    xor $s3, $s3, $s0
.L80030C2C:
    addiu $s1, $s1, 0x108
    addiu $s2, $s2, 0x108
    bne $s3, $zero, .L80030BA8
     sll $s0, $s0, 1
    lui $a1, %hi(D_800997FC)
    addiu $a1, $a1, %lo(D_800997FC)
    lhu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L80030C7C
     nop
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_800997CC)
    lw $v1, %lo(D_800997CC)($v1)
    lui $a0, %hi(D_800997D0)
    lw $a0, %lo(D_800997D0)($a0)
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $a0
    sh $v0, 0x0($a1)
    lui $at, %hi(D_800997CC)
    sw $v1, %lo(D_800997CC)($at)
.L80030C7C:
    lui $s3, %hi(effect_player)
    lw $s3, %lo(effect_player)($s3)
    nop
    beq $s3, $zero, .L80030DC0
     nop
    lui $v1, %hi(D_80099636)
    lhu $v1, %lo(D_80099636)($v1)
    lui $v0, %hi(D_8009963C)
    lw $v0, %lo(D_8009963C)($v0)
    nop
    addu $v1, $v1, $v0
    lui $v0, 0xFFFF
    and $v0, $v1, $v0
    lui $at, %hi(D_8009963C)
    sw $v1, %lo(D_8009963C)($at)
    bne $v0, $zero, .L80030CD8
     andi $v0, $v1, 0xFFFF
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80030DC0
     andi $v0, $v1, 0xFFFF
.L80030CD8:
    lui $at, %hi(D_8009963C)
    sw $v0, %lo(D_8009963C)($at)
    lui $s0, 0x1
    lui $s2, %hi(effect_tracks)
    addiu $s2, $s2, %lo(effect_tracks)
    addiu $s1, $s2, 0x56
.L80030CF0:
    and $v0, $s3, $s0
    beq $v0, $zero, .L80030DB0
     nop
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L80030D24
     ori $v0, $zero, 0x2
    lhu $v1, -0x2($s1)
    nop
    bne $v1, $v0, .L80030DAC
     nop
.L80030D24:
    lw $v0, -0x6($s1)
    lhu $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
    sw $v0, -0x6($s1)
    ori $v0, $zero, 0xFEFF
    addu $v1, $v1, $v0
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L80030D64
     sh $v1, 0x0($s1)
    addu $a0, $s2, $zero
    lui $a1, %hi(music_player)
    addiu $a1, $a1, %lo(music_player)
    jal TrackReadNote
     addu $a2, $s0, $zero
    j .L80030DA4
     addu $a0, $s2, $zero
.L80030D64:
    andi $v0, $v1, 0xFF00
    bne $v0, $zero, .L80030DA4
     addu $a0, $s2, $zero
    ori $v0, $v1, 0x100
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_8009962C)
    lw $v0, %lo(D_8009962C)($v0)
    lui $v1, %hi(D_80099628)
    lw $v1, %lo(D_80099628)($v1)
    or $v0, $s0, $v0
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
    nor $v0, $zero, $s0
    and $v0, $v0, $v1
    lui $at, %hi(D_80099628)
    sw $v0, %lo(D_80099628)($at)
.L80030DA4:
    jal TrackSlideEffect
     addu $a1, $s0, $zero
.L80030DAC:
    xor $s3, $s3, $s0
.L80030DB0:
    addiu $s1, $s1, 0x108
    addiu $s2, $s2, 0x108
    bne $s3, $zero, .L80030CF0
     sll $s0, $s0, 1
.L80030DC0:
    lui $v0, %hi(D_800997A8)
    lhu $v0, %lo(D_800997A8)($v0)
    nop
    beq $v0, $zero, .L80030DEC
     nop
    lui $a0, %hi(sound_command)
    addiu $a0, $a0, %lo(sound_command)
    jal CommandSongPause
     nop
    lui $at, %hi(D_800997A8)
    sh $zero, %lo(D_800997A8)($at)
.L80030DEC:
    jal CommandQueueRun
     nop
    jal SoundDriverSlide
     nop
    jal VoicesKeyUp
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

# @routine main 80030E28 TrackReadNote
# WHAT IT DOES: Reads the script of a track up to the next note, tie or rest and starts it.
# HOW: Bytes from 0xA0 are orders and have a routine each; 0xA0 itself ends the track. A smaller byte is
#      a note with its length: 11 lengths for each of 12 notes, then the same for ties and rests. The key
#      goes up two ticks before the end of a note, but not if a tie follows or the notes are joined. With
#      drums each note is a drum with its own instrument, volume and pan. A note that is reached by
#      sliding gets the step of the slide at the end.
# Entry: the track, its player, its voice's bit. Exit: the track, and the voice in the player's sets.
.section .text.TrackReadNote, "ax", @progbits
.globl TrackReadNote
TrackReadNote:
    addiu $sp, $sp, -0x40
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a2, $zero
    sw $s6, 0x38($sp)
    lui $s6, %hi(track_order_table)
    addiu $s6, $s6, %lo(track_order_table)
    sw $s4, 0x30($sp)
    ori $s4, $zero, 0xA0
    sw $ra, 0x3C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
.L80030E64:
    lw $v0, 0x0($s0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($s0)
    lbu $s2, 0x0($v0)
    nop
    andi $s1, $s2, 0xFF
    sltiu $v0, $s1, 0xA0
    bne $v0, $zero, .L80030EAC
     addu $a0, $s0, $zero
    sll $v0, $s1, 2
    addu $v0, $v0, $s6
    lw $v0, 0x0($v0)
    addu $a1, $s3, $zero
    jalr $v0
     addu $a2, $s5, $zero
    bne $s1, $s4, .L80030E64
     nop
.L80030EAC:
    ori $v0, $zero, 0xA0
    beq $s1, $v0, .L800317A0
     nop
    jal TrackPeekNote
     addu $a0, $s0, $zero
    lh $v1, 0xC4($s0)
    andi $a0, $v0, 0xFF
    beq $v1, $zero, .L80030EDC
     addu $a1, $v1, $zero
    sll $v0, $a1, 8
    addu $v0, $v0, $a1
    sh $v0, 0x56($s0)
.L80030EDC:
    lhu $v1, 0x56($s0)
    nop
    andi $v0, $v1, 0xFF
    beq $v0, $zero, .L80030F20
     sltiu $v0, $a0, 0x8F
    beq $v0, $zero, .L80030F14
     sltiu $v0, $a0, 0x84
    beq $v0, $zero, .L80030F8C
     nop
    lhu $v0, 0x6E($s0)
    nop
    andi $v0, $v0, 0x5
    bne $v0, $zero, .L80030F8C
     nop
.L80030F14:
    addiu $v0, $v1, -0x200
    j .L80030F8C
     sh $v0, 0x56($s0)
.L80030F20:
    lui $v0, 0xBA2E
    ori $v0, $v0, 0x8BA3
    multu $s1, $v0
    mfhi $v1
    srl $v1, $v1, 3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $v0, $s1, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 1
    lui $at, %hi(note_lengths)
    addiu $at, $at, %lo(note_lengths)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    addiu $v0, $a0, -0x84
    sltiu $v0, $v0, 0xB
    bne $v0, $zero, .L80030F88
     nop
    lhu $v0, 0x6E($s0)
    nop
    andi $v0, $v0, 0x5
    bne $v0, $zero, .L80030F88
     nop
    addiu $v1, $v1, -0x200
.L80030F88:
    sh $v1, 0x56($s0)
.L80030F8C:
    lbu $v0, 0x56($s0)
    andi $v1, $s2, 0xFF
    sh $v0, 0xC2($s0)
    sltiu $v0, $v1, 0x8F
    bne $v0, $zero, .L80030FC0
     sltiu $v0, $v1, 0x84
    lhu $v0, 0x6E($s0)
    sh $zero, 0x6C($s0)
    sh $zero, 0xD6($s0)
    sh $zero, 0xD8($s0)
    andi $v0, $v0, 0xFFFD
    j .L800317A0
     sh $v0, 0x6E($s0)
.L80030FC0:
    beq $v0, $zero, .L800315C8
     lui $v0, 0xBA2E
    ori $v0, $v0, 0x8BA3
    multu $v1, $v0
    mfhi $v0
    srl $a0, $v0, 3
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800312B4
     addu $s2, $a0, $zero
    lhu $v0, 0x54($s0)
    nop
    bne $v0, $zero, .L80031010
     nop
    lw $v0, 0x8($s3)
    nop
    or $v0, $s5, $v0
    j .L80031028
     sw $v0, 0x8($s3)
.L80031010:
    lui $v0, %hi(D_80099624)
    lw $v0, %lo(D_80099624)($v0)
    nop
    or $v0, $s5, $v0
    lui $at, %hi(D_80099624)
    sw $v0, %lo(D_80099624)($at)
.L80031028:
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    andi $a0, $s2, 0xFF
    multu $a0, $v0
    lw $a2, 0x14($s0)
    mfhi $v1
    srl $v1, $v1, 3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    addu $a2, $a2, $v0
    lbu $v1, 0x0($a2)
    lhu $v0, 0x58($s0)
    nop
    beq $v1, $v0, .L80031210
     lui $v0, 0xAAAA
    sh $v1, 0x58($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(instrument_table)
    addiu $at, $at, %lo(instrument_table)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0xE4($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D90)
    addiu $at, $at, %lo(D_80075D90)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0xE8($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D94)
    addiu $at, $at, %lo(D_80075D94)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0xFA($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D95)
    addiu $at, $at, %lo(D_80075D95)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0xFC($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D96)
    addiu $at, $at, %lo(D_80075D96)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0xFE($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D97)
    addiu $at, $at, %lo(D_80075D97)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0x100($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D99)
    addiu $at, $at, %lo(D_80075D99)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sw $v0, 0xEC($s0)
    lbu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D9A)
    addiu $at, $at, %lo(D_80075D9A)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800311F8
     sw $v1, 0xF0($s0)
    lbu $v0, 0x0($a2)
    lui $a0, 0x1
    sll $v0, $v0, 6
    lui $at, %hi(D_80075D98)
    addiu $at, $at, %lo(D_80075D98)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a0, $a0, 0xFF80
    sh $v0, 0x102($s0)
    lbu $v1, 0x0($a2)
    lw $v0, 0xE0($s0)
    sll $v1, $v1, 6
    lui $at, %hi(D_80075D9B)
    addiu $at, $at, %lo(D_80075D9B)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    or $v0, $v0, $a0
    sw $v0, 0xE0($s0)
    j .L8003120C
     sw $v1, 0xF4($s0)
.L800311F8:
    lui $v1, 0x1
    lw $v0, 0xE0($s0)
    ori $v1, $v1, 0xBB80
    or $v0, $v0, $v1
    sw $v0, 0xE0($s0)
.L8003120C:
    lui $v0, 0xAAAA
.L80031210:
    lbu $v1, 0x1($a2)
    ori $v0, $v0, 0xAAAB
    multu $v1, $v0
    lbu $a0, 0x0($a2)
    nop
    sll $a0, $a0, 6
    mfhi $a1
    srl $a1, $a1, 3
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    andi $v1, $v1, 0xFF
    lui $v0, %hi(D_80075D9C)
    addiu $v0, $v0, %lo(D_80075D9C)
    sll $v1, $v1, 2
    addu $a0, $a0, $v0
    addu $v1, $v1, $a0
    andi $a1, $a1, 0xFF
    sltiu $v0, $a1, 0x7
    lw $a0, 0x0($v1)
    bne $v0, $zero, .L80031278
     sltiu $v0, $a1, 0x6
    addiu $v0, $a1, -0x6
    j .L80031288
     sllv $a0, $a0, $v0
.L80031278:
    beq $v0, $zero, .L80031288
     ori $v0, $zero, 0x6
    subu $v0, $v0, $a1
    srlv $a0, $a0, $v0
.L80031288:
    lbu $v1, 0x3($a2)
    lbu $v0, 0x2($a2)
    sll $v1, $v1, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 16
    sw $v0, 0x44($s0)
    lbu $v0, 0x4($a2)
    nop
    sll $v0, $v0, 8
    j .L80031450
     sh $v0, 0x60($s0)
.L800312B4:
    lhu $v0, 0x66($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x6C($s0)
    nop
    beq $v0, $zero, .L80031338
     addu $s2, $a0, $v1
    lhu $v0, 0x6A($s0)
    nop
    beq $v0, $zero, .L80031338
     andi $v0, $s2, 0xFF
    lbu $v1, 0x6A($s0)
    lbu $a0, 0xD4($s0)
    lhu $a1, 0xCC($s0)
    addu $v1, $v1, $a0
    addu $s2, $v1, $zero
    addu $v0, $v0, $a1
    lhu $v1, 0x6A($s0)
    lhu $a0, 0x6C($s0)
    subu $v0, $v0, $v1
    sh $a0, 0x68($s0)
    lhu $a0, 0xD4($s0)
    lhu $v1, 0xCC($s0)
    subu $v0, $v0, $a0
    lhu $a0, 0xD4($s0)
    sh $v0, 0xD2($s0)
    lhu $v0, 0x6A($s0)
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    j .L8003134C
     sh $v0, 0xD0($s0)
.L80031338:
    lbu $v0, 0xCC($s0)
    andi $v1, $s2, 0xFF
    sh $v1, 0xD0($s0)
    addu $v0, $s2, $v0
    addu $s2, $v0, $zero
.L8003134C:
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    andi $a0, $s2, 0xFF
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s2, $a0, $v0
    lhu $v0, 0x6E($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L80031400
     andi $a1, $v1, 0xFF
    lhu $v0, 0x54($s0)
    nop
    bne $v0, $zero, .L800313E4
     nop
    lw $v0, 0x8($s3)
    nop
    or $a0, $s5, $v0
    sw $a0, 0x8($s3)
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800313FC
     nop
    lw $v0, 0x24($s0)
    lhu $v1, 0x24($s0)
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L800313D4
     ori $v0, $zero, 0x1
    addiu $v1, $v1, -0x18
.L800313D4:
    sllv $v0, $v0, $v1
    or $v0, $v0, $a0
    j .L800313FC
     sw $v0, 0x8($s3)
.L800313E4:
    lui $v0, %hi(D_80099624)
    lw $v0, %lo(D_80099624)($v0)
    nop
    or $v0, $s5, $v0
    lui $at, %hi(D_80099624)
    sw $v0, %lo(D_80099624)($at)
.L800313FC:
    sh $zero, 0x64($s0)
.L80031400:
    andi $v0, $s2, 0xFF
    lui $a0, %hi(D_80075D9C)
    addiu $a0, $a0, %lo(D_80075D9C)
    lhu $v1, 0x58($s0)
    sll $v0, $v0, 2
    sll $v1, $v1, 6
    addu $v1, $v1, $a0
    addu $v0, $v0, $v1
    andi $v1, $a1, 0xFFFF
    lw $a0, 0x0($v0)
    sltiu $v0, $v1, 0x7
    bne $v0, $zero, .L80031440
     sltiu $v0, $v1, 0x6
    addiu $v0, $v1, -0x6
    j .L80031450
     sllv $a0, $a0, $v0
.L80031440:
    beq $v0, $zero, .L80031450
     ori $v0, $zero, 0x6
    subu $v0, $v0, $v1
    srlv $a0, $a0, $v0
.L80031450:
    lhu $v0, 0x54($s0)
    nop
    bne $v0, $zero, .L80031474
     nop
    lw $v0, 0xC($s3)
    nop
    or $v0, $s5, $v0
    j .L8003148C
     sw $v0, 0xC($s3)
.L80031474:
    lui $v0, %hi(D_80099628)
    lw $v0, %lo(D_80099628)($v0)
    nop
    or $v0, $s5, $v0
    lui $at, %hi(D_80099628)
    sw $v0, %lo(D_80099628)($at)
.L8003148C:
    lw $v0, 0xE0($s0)
    lh $v1, 0xCE($s0)
    ori $v0, $v0, 0x13
    beq $v1, $zero, .L800314C4
     sw $v0, 0xE0($s0)
    blez $v1, .L800314B4
     mult $a0, $v1
    mflo $v0
    j .L800314BC
     srl $v0, $v0, 7
.L800314B4:
    mflo $v0
    srl $v0, $v0, 8
.L800314BC:
    addu $a0, $a0, $v0
    andi $a0, $a0, 0xFFFF
.L800314C4:
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80031540
     sw $a0, 0x30($s0)
    lhu $v0, 0x7E($s0)
    nop
    andi $v1, $v0, 0x7F00
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800314F8
     srl $v1, $v1, 8
    j .L80031508
     mult $v1, $a0
.L800314F8:
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    srl $v0, $v0, 8
    mult $v1, $v0
.L80031508:
    mflo $v0
    srl $v1, $v0, 7
    lhu $v0, 0x7A($s0)
    sh $v1, 0x7C($s0)
    lhu $v1, 0x72($s0)
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v1, 0x74($s0)
    sh $v0, 0x78($s0)
    sw $a0, 0x18($s0)
.L80031540:
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L80031580
     nop
    lhu $v0, 0x8E($s0)
    lhu $v1, 0x86($s0)
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v1, 0x88($s0)
    sh $v0, 0x8C($s0)
    sw $a0, 0x1C($s0)
.L80031580:
    lw $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800315BC
     nop
    lhu $v0, 0x9C($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v0, 0x9A($s0)
    sw $v1, 0x20($s0)
.L800315BC:
    sh $zero, 0xD6($s0)
    sh $zero, 0xD8($s0)
    sw $zero, 0x34($s0)
.L800315C8:
    lhu $v0, 0x6E($s0)
    lh $a0, 0xD2($s0)
    andi $v1, $v0, 0xFFFD
    andi $v0, $v0, 0x1
    sll $v0, $v0, 1
    or $v1, $v1, $v0
    sh $v1, 0x6E($s0)
    beq $a0, $zero, .L80031790
     addu $v1, $a0, $zero
    lhu $v0, 0xD0($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xD0($s0)
    lbu $v0, 0xD0($s0)
    lbu $v1, 0xCC($s0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x54($s0)
    nop
    bne $v1, $zero, .L800316A0
     addu $s2, $v0, $zero
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    andi $a0, $s2, 0xFF
    multu $a0, $v0
    mfhi $v0
    srl $v0, $v0, 3
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $a0, $a0, $v1
    andi $a0, $a0, 0xFF
    lui $v1, %hi(D_80075D9C)
    addiu $v1, $v1, %lo(D_80075D9C)
    lhu $v0, 0x58($s0)
    sll $a0, $a0, 2
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lh $v0, 0xCE($s0)
    lw $a0, 0x0($a0)
    beq $v0, $zero, .L80031698
     nop
    blez $v0, .L80031688
     mult $a0, $v0
    mflo $v0
    j .L80031690
     srl $v0, $v0, 7
.L80031688:
    mflo $v0
    srl $v0, $v0, 8
.L80031690:
    addu $a0, $a0, $v0
    andi $a0, $a0, 0xFFFF
.L80031698:
    j .L800316F4
     sll $a0, $a0, 16
.L800316A0:
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    andi $a0, $s2, 0xFF
    multu $a0, $v0
    mfhi $v0
    srl $v0, $v0, 3
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $a0, $a0, $v1
    andi $a0, $a0, 0xFF
    lui $v1, %hi(D_80075D9C)
    addiu $v1, $v1, %lo(D_80075D9C)
    lhu $v0, 0x58($s0)
    sll $a0, $a0, 2
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $a0, $v0, 16
.L800316F4:
    lui $v1, 0xAAAA
    ori $v1, $v1, 0xAAAB
    andi $v0, $s2, 0xFF
    multu $v0, $v1
    mfhi $v0
    srl $s2, $v0, 3
    andi $v1, $s2, 0xFF
    sltiu $v0, $v1, 0x7
    bne $v0, $zero, .L80031728
     sltiu $v0, $v1, 0x6
    addiu $v0, $v1, -0x6
    j .L80031738
     sllv $a0, $a0, $v0
.L80031728:
    beq $v0, $zero, .L80031738
     ori $v0, $zero, 0x6
    subu $v0, $v0, $v1
    srlv $a0, $a0, $v0
.L80031738:
    lhu $v0, 0x68($s0)
    nop
    sh $v0, 0x64($s0)
    lw $v0, 0x30($s0)
    lw $v1, 0x34($s0)
    sll $v0, $v0, 16
    addu $v0, $v0, $v1
    lhu $v1, 0x64($s0)
    subu $v0, $a0, $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L8003176C
     nop
    break 7
.L8003176C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80031784
     lui $at, 0x8000
    bne $v0, $at, .L80031784
     nop
    break 6
.L80031784:
    mflo $v0
    sh $zero, 0xD2($s0)
    sw $v0, 0x4C($s0)
.L80031790:
    lhu $v0, 0xD0($s0)
    lhu $v1, 0xCC($s0)
    sh $v0, 0x6A($s0)
    sh $v1, 0xD4($s0)
.L800317A0:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 800317CC TrackSetInstrument
# WHAT IT DOES: Gives a track an instrument.
# HOW: Copies its sound and its envelope to the voice and marks them as changed. The pitch is not touched.
# Entry: the track, the instrument. Exit: the track's voice.
.section .text.TrackSetInstrument, "ax", @progbits
.globl TrackSetInstrument
TrackSetInstrument:
    sh $a1, 0x58($a0)
    andi $a1, $a1, 0xFFFF
    sll $a1, $a1, 6
    lui $v0, %hi(instrument_table)
    addiu $v0, $v0, %lo(instrument_table)
    addu $a1, $a1, $v0
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xE4($a0)
    lw $v0, 0x4($a1)
    nop
    sw $v0, 0xE8($a0)
    lbu $v0, 0xD($a1)
    nop
    sw $v0, 0xEC($a0)
    lbu $v0, 0xE($a1)
    nop
    sw $v0, 0xF0($a0)
    lbu $v0, 0xF($a1)
    nop
    sw $v0, 0xF4($a0)
    lbu $v0, 0x8($a1)
    nop
    sh $v0, 0xFA($a0)
    lbu $v0, 0x9($a1)
    nop
    sh $v0, 0xFC($a0)
    lbu $v0, 0xA($a1)
    lui $a2, 0x1
    sh $v0, 0xFE($a0)
    lbu $v0, 0xB($a1)
    ori $a2, $a2, 0xFF80
    sh $v0, 0x100($a0)
    lw $v0, 0xE0($a0)
    lbu $v1, 0xC($a1)
    or $v0, $v0, $a2
    sw $v0, 0xE0($a0)
    jr $ra
     sh $v1, 0x102($a0)

# @routine main 80031868 TrackPeekNote
# WHAT IT DOES: Finds the next note of a track without playing up to it.
# HOW: Most orders are skipped by their size. Loops and jumps are followed with a depth of its own, so the
#      track's loops stay as they are. If a rest comes next, or an order that ends the joining of notes,
#      the joining is taken off now.
# Entry: the track. Exit: the note's byte, or 0xA0 if there is none.
.section .text.TrackPeekNote, "ax", @progbits
.globl TrackPeekNote
TrackPeekNote:
    ori $t0, $zero, 0xFFFF
    lw $a1, 0x0($a0)
    lhu $a3, 0xB8($a0)
.L80031874:
    lbu $v1, 0x0($a1)
    nop
    sltiu $v0, $v1, 0x9A
    beq $v0, $zero, .L800318AC
     sltiu $v0, $v1, 0x8F
    bne $v0, $zero, .L800318A0
     nop
    lhu $v0, 0x6E($a0)
    sh $zero, 0x6C($a0)
    andi $v0, $v0, 0xFFFA
    sh $v0, 0x6E($a0)
.L800318A0:
    lbu $v0, 0x0($a1)
    j .L80031A14
     nop
.L800318AC:
    sltiu $v0, $v1, 0xA0
    bne $v0, $zero, .L80031A14
     ori $v0, $zero, 0xA0
    lui $at, %hi(order_sizes_to_note)
    addiu $at, $at, %lo(order_sizes_to_note)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800318DC
     addiu $v1, $v1, -0xC9
    j .L80031874
     addu $a1, $a1, $v0
.L800318DC:
    sltiu $v0, $v1, 0x29
    beq $v0, $zero, .L80031A00
     sll $v0, $v1, 2
    lui $at, %hi(D_80010394)
    addiu $at, $at, %lo(D_80010394)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80031904:
    addiu $a1, $a1, 0x1
    andi $a2, $a3, 0xFFFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a0
    lhu $v0, 0xBA($v0)
    lbu $v1, 0x0($a1)
    addiu $v0, $v0, 0x1
    bne $v1, $v0, .L8003193C
     sll $v0, $a2, 2
    addiu $a1, $a1, 0x1
    addu $v0, $a3, $t0
    j .L80031874
     andi $a3, $v0, 0x3
.L80031938:
    sll $v0, $a3, 2
.L8003193C:
    addu $v0, $v0, $a0
    lw $a1, 0x4($v0)
    j .L80031874
     nop
.L8003194C:
    addiu $a1, $a1, 0x1
    sll $v0, $a3, 1
    addu $v0, $v0, $a0
    lhu $v0, 0xBA($v0)
    lbu $v1, 0x0($a1)
    addiu $v0, $v0, 0x1
    bne $v1, $v0, .L80031988
     addu $v1, $a3, $t0
    addiu $a1, $a1, 0x1
    lbu $a2, 0x0($a1)
    addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    j .L800319E0
     andi $a3, $v1, 0x3
.L80031988:
    j .L80031874
     addiu $a1, $a1, 0x3
.L80031990:
    lhu $v0, 0x6E($a0)
    addiu $a1, $a1, 0x1
    sh $zero, 0x6C($a0)
    andi $v0, $v0, 0xFFFA
    j .L80031874
     sh $v0, 0x6E($a0)
.L800319A8:
    j .L800319D0
     addiu $a1, $a1, 0x1
.L800319B0:
    addiu $a1, $a1, 0x1
    lbu $a2, 0x0($a1)
    lui $v0, %hi(D_800997A2)
    lhu $v0, %lo(D_800997A2)($v0)
    nop
    sltu $v0, $v0, $a2
    bne $v0, $zero, .L800319F8
     addiu $a1, $a1, 0x1
.L800319D0:
    lbu $a2, 0x0($a1)
    addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
.L800319E0:
    sll $v0, $v0, 8
    addu $v0, $a2, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    j .L80031874
     addu $a1, $a1, $v0
.L800319F8:
    j .L80031874
     addiu $a1, $a1, 0x2
.L80031A00:
    lhu $v1, 0x6E($a0)
    ori $v0, $zero, 0xA0
    sh $zero, 0x6C($a0)
    andi $v1, $v1, 0xFFFA
    sh $v1, 0x6E($a0)
.L80031A14:
    jr $ra
     nop

# @table main 80010394 D_80010394
.section .rodata.D_80010394, "a", @progbits
.globl D_80010394
D_80010394:
    .word .L80031904
    .word .L80031938
    .word .L80031990
    .word .L80031A00
    .word .L80031990
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031990
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031990
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L80031A00
    .word .L800319A8
    .word .L800319B0
    .word .L8003194C
    .word .L8003194C

# @routine main 80031A1C TrackIsEndless
# WHAT IT DOES: Tells whether a track goes round for ever.
# HOW: Skips notes and orders by their size up to the first order that has none in the table: that ends
#      the script or sends it back.
# Entry: the track. Exit: 202, the order for a loop without end, or 0xA0.
.section .text.TrackIsEndless, "ax", @progbits
.globl TrackIsEndless
TrackIsEndless:
    lw $a0, 0x0($a0)
    ori $a1, $zero, 0xCA
.L80031A24:
    lbu $v1, 0x0($a0)
    nop
    lui $at, %hi(order_sizes_to_end)
    addiu $at, $at, %lo(order_sizes_to_end)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L80031A24
     addu $a0, $a0, $v0
    bne $v1, $a1, .L80031A54
     ori $v0, $zero, 0xA0
    ori $v0, $zero, 0xCA
.L80031A54:
    jr $ra
     nop
