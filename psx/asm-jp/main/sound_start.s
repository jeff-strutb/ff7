# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002937C SamplesArrived
# WHAT IT DOES: Notes that the samples have arrived in the sound memory.
# HOW: The sound library calls it when a transfer ends.
# Entry: nothing. Exit: samples_under_way is 0.
.section .text.SamplesArrived, "ax", @progbits
.globl SamplesArrived
SamplesArrived:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    sh $zero, %gp_rel(samples_under_way)($gp)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800293A0 SamplesUnderWay
# WHAT IT DOES: Notes that samples are on their way.
# HOW: Asks for SamplesArrived to be called at the end.
# Entry: nothing. Exit: samples_under_way is 1.
.section .text.SamplesUnderWay, "ax", @progbits
.globl SamplesUnderWay
SamplesUnderWay:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    lui $a0, %hi(SamplesArrived)
    addiu $a0, $a0, %lo(SamplesArrived)
    sw $ra, 0x10($sp)
    sh $v0, %gp_rel(samples_under_way)($gp)
    jal SpuSetTransferCallback
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800293D0 SamplesSend
# WHAT IT DOES: Sends samples to the sound memory.
# HOW: The place there has been set before; SamplesWait waits for the end.
# Entry: the data and its size. Exit: the transfer runs.
.section .text.SamplesSend, "ax", @progbits
.globl SamplesSend
SamplesSend:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal SamplesUnderWay
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    jal SpuWrite
     addu $a1, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80029410 SamplesReadBack
# WHAT IT DOES: Reads samples back from the sound memory. Nothing is known to call it.
# HOW: As SamplesSend, the other way.
# Entry: where the data goes and its size. Exit: the transfer runs.
.section .text.SamplesReadBack, "ax", @progbits
.globl SamplesReadBack
SamplesReadBack:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal SamplesUnderWay
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    jal SpuRead
     addu $a1, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80029450 SamplesWait
# WHAT IT DOES: Waits until the samples have arrived.
# HOW: Looks at samples_under_way until it is 0.
# Entry: nothing. Exit: nothing.
.section .text.SamplesWait, "ax", @progbits
.globl SamplesWait
SamplesWait:
.L80029450:
    lhu $v0, %gp_rel(samples_under_way)($gp)
    nop
    bne $v0, $zero, .L80029450
     nop
    jr $ra
     nop

# @routine main 80029468 SoundStateReset
# WHAT IT DOES: Gives everything in the driver its first value: full volume, stereo, no song, no effect.
# HOW: The players first, then the library's common record, then the 24 voices and the 8 effect tracks.
# Entry: nothing. Exit: the driver's records; the sound chip's volume.
.section .text.SoundStateReset, "ax", @progbits
.globl SoundStateReset
SoundStateReset:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(sound_chip_attributes)
    addiu $a0, $a0, %lo(sound_chip_attributes)
    ori $v1, $zero, 0x1
    lui $v0, 0x7F
    sw $v0, %gp_rel(music_volume)($gp)
    lui $v0, 0x7FFF
    sw $v0, %gp_rel(disc_volume)($gp)
    ori $v0, $zero, 0x3FCF
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(music_player)
    sw $v1, %lo(music_player)($at)
    lui $at, %hi(D_80082A36)
    sh $zero, %lo(D_80082A36)($at)
    lui $at, %hi(D_800829D6)
    sh $zero, %lo(D_800829D6)($at)
    lui $at, %hi(D_800997FE)
    sh $zero, %lo(D_800997FE)($at)
    lui $at, %hi(D_8009979E)
    sh $zero, %lo(D_8009979E)($at)
    lui $at, %hi(D_800829F0)
    sw $zero, %lo(D_800829F0)($at)
    lui $at, %hi(kept_music_voices)
    sw $zero, %lo(kept_music_voices)($at)
    lui $at, %hi(effect_player)
    sw $zero, %lo(effect_player)($at)
    lui $at, %hi(D_800997B8)
    sw $zero, %lo(D_800997B8)($at)
    lui $at, %hi(music_active_voices)
    sw $zero, %lo(music_active_voices)($at)
    sw $zero, %gp_rel(second_music_voices)($gp)
    sw $zero, %gp_rel(stream_voices)($gp)
    lui $at, %hi(D_80099630)
    sw $zero, %lo(D_80099630)($at)
    lui $at, %hi(D_80099768)
    sw $zero, %lo(D_80099768)($at)
    sh $zero, %gp_rel(disc_volume_time)($gp)
    sh $zero, %gp_rel(music_volume_time)($gp)
    sh $zero, %gp_rel(music_pitch_time)($gp)
    sw $zero, %gp_rel(music_pitch_change)($gp)
    sh $zero, %gp_rel(music_tempo_time)($gp)
    sw $zero, %gp_rel(music_tempo_change)($gp)
    lui $at, %hi(D_80099648)
    sw $zero, %lo(D_80099648)($at)
    lui $at, %hi(D_80099788)
    sw $zero, %lo(D_80099788)($at)
    lui $at, %hi(D_80099644)
    sw $zero, %lo(D_80099644)($at)
    lui $at, %hi(D_80099784)
    sw $zero, %lo(D_80099784)($at)
    lui $at, %hi(D_80099640)
    sw $zero, %lo(D_80099640)($at)
    lui $at, %hi(D_80099780)
    sw $zero, %lo(D_80099780)($at)
    lui $at, %hi(sound_queue)
    sh $zero, %lo(sound_queue)($at)
    lui $at, %hi(D_800997AE)
    sh $zero, %lo(D_800997AE)($at)
    lui $at, %hi(music_beat)
    sh $zero, %lo(music_beat)($at)
    lui $at, %hi(D_800997AA)
    sh $zero, %lo(D_800997AA)($at)
    lui $at, %hi(music_measure)
    sh $zero, %lo(music_measure)($at)
    lui $at, %hi(D_800997A4)
    sh $zero, %lo(D_800997A4)($at)
    lui $at, %hi(D_80099794)
    sw $zero, %lo(D_80099794)($at)
    lui $at, %hi(D_80099790)
    sw $zero, %lo(D_80099790)($at)
    sw $v0, 0x0($a0)
    ori $v0, $zero, 0x3FFF
    lui $at, %hi(D_8009BBCE)
    sh $v0, %lo(D_8009BBCE)($at)
    lui $at, %hi(D_8009BBCC)
    sh $v0, %lo(D_8009BBCC)($at)
    ori $v0, $zero, 0x7FFF
    lui $at, %hi(D_8009BBD0)
    sh $zero, %lo(D_8009BBD0)($at)
    lui $at, %hi(D_8009BBD2)
    sh $zero, %lo(D_8009BBD2)($at)
    lui $at, %hi(D_8009BBDA)
    sh $v0, %lo(D_8009BBDA)($at)
    lui $at, %hi(D_8009BBD8)
    sh $v0, %lo(D_8009BBD8)($at)
    lui $at, %hi(D_8009BBDC)
    sw $zero, %lo(D_8009BBDC)($at)
    lui $at, %hi(D_8009BBE0)
    sw $v1, %lo(D_8009BBE0)($at)
    lui $at, %hi(D_8009BBE6)
    sh $zero, %lo(D_8009BBE6)($at)
    lui $at, %hi(D_8009BBE4)
    sh $zero, %lo(D_8009BBE4)($at)
    lui $at, %hi(D_8009BBE8)
    sw $zero, %lo(D_8009BBE8)($at)
    lui $at, %hi(D_8009BBEC)
    sw $zero, %lo(D_8009BBEC)($at)
    jal SpuSetCommonAttr
     addu $s0, $zero, $zero
    lui $s3, %hi(voice_fades)
    addiu $s3, $s3, %lo(voice_fades)
    lui $s4, 0x7F
    addiu $s2, $s3, 0x4
    lui $s1, %hi(D_80095CB0)
    addiu $s1, $s1, %lo(D_80095CB0)
    ori $v0, $zero, 0x40
    sh $zero, %gp_rel(reverb_amount)($gp)
    sh $zero, %gp_rel(driver_last_frame)($gp)
    sw $zero, %gp_rel(sound_queue_locked)($gp)
    sw $zero, %gp_rel(sound_queue_count)($gp)
    sw $zero, %gp_rel(muted_voices)($gp)
    sw $zero, %gp_rel(second_music_voices)($gp)
    sw $zero, %gp_rel(sound_driver_flags)($gp)
    sh $v0, %gp_rel(reverb_balance)($gp)
.L80029644:
    andi $a0, $s0, 0xFFFF
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sh $zero, 0x4($s2)
    sw $zero, 0x0($s2)
    sw $zero, -0x4($s1)
    sw $zero, -0x1C($s1)
    sw $a0, 0x88($s1)
    sh $zero, 0x0($s1)
    jal SpuSetVoiceVolumeAttr
     sw $zero, 0x10($sp)
    addiu $s0, $s0, 0x1
    addiu $s1, $s1, 0x108
    addiu $s2, $s2, 0xC
    sw $s4, 0x0($s3)
    andi $v0, $s0, 0xFFFF
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L80029644
     addiu $s3, $s3, 0xC
    ori $s0, $zero, 0x10
    ori $a1, $zero, 0x1
    ori $a0, $zero, 0x7F00
    lui $v1, %hi(D_80098EA2)
    addiu $v1, $v1, %lo(D_80098EA2)
.L800296A8:
    andi $v0, $s0, 0xFFFF
    addiu $s0, $s0, 0x1
    sh $zero, -0x6C($v1)
    sw $zero, -0x8A($v1)
    sh $zero, -0x68($v1)
    sw $zero, -0x76($v1)
    sw $zero, -0x8E($v1)
    sw $v0, -0x9E($v1)
    sw $v0, 0x16($v1)
    sh $a1, -0x72($v1)
    sh $a0, 0x0($v1)
    andi $v0, $s0, 0xFFFF
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L800296A8
     addiu $v1, $v1, 0x108
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009963C)
    sw $v0, %lo(D_8009963C)($at)
    lui $v0, 0x66A8
    lui $at, %hi(D_8009962C)
    sw $zero, %lo(D_8009962C)($at)
    lui $at, %hi(D_80099628)
    sw $zero, %lo(D_80099628)($at)
    lui $at, %hi(D_80099624)
    sw $zero, %lo(D_80099624)($at)
    lui $at, %hi(D_80099764)
    sw $zero, %lo(D_80099764)($at)
    lui $at, %hi(D_80099760)
    sw $zero, %lo(D_80099760)($at)
    lui $at, %hi(D_8009975C)
    sw $zero, %lo(D_8009975C)($at)
    lui $at, %hi(D_80099634)
    sw $v0, %lo(D_80099634)($at)
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80029750 InstrumentsLoad
# WHAT IT DOES: Loads the samples of the instruments and the table that describes them.
# HOW: The samples' file begins with their place in the sound memory and their size; they follow at
#      0x10. The table is 128 instruments of 64 bytes.
# Entry: the samples' file, the table. Exit: the sound memory and instrument_table.
.section .text.InstrumentsLoad, "ax", @progbits
.globl InstrumentsLoad
InstrumentsLoad:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    lw $a0, 0x0($s0)
    jal SpuSetTransferStartAddr
     addiu $s0, $s0, 0x4
    lw $a1, 0x0($s0)
    jal SamplesSend
     addiu $a0, $s0, 0xC
    lui $v1, %hi(instrument_table)
    addiu $v1, $v1, %lo(instrument_table)
    ori $a1, $zero, 0x800
.L8002978C:
    addiu $a1, $a1, -0x1
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    sw $v0, 0x0($v1)
    bne $a1, $zero, .L8002978C
     addiu $v1, $v1, 0x4
    jal SamplesWait
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800297C4 InstrumentsLoadMore
# WHAT IT DOES: Loads another set of samples for the instruments from the 53rd on.
# HOW: As InstrumentsLoad, with a table of 75 instruments.
# Entry: the samples' file, the table. Exit: the sound memory and instrument_table_second.
.section .text.InstrumentsLoadMore, "ax", @progbits
.globl InstrumentsLoadMore
InstrumentsLoadMore:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    lw $a0, 0x0($s0)
    jal SpuSetTransferStartAddr
     addiu $s0, $s0, 0x4
    lw $a1, 0x0($s0)
    jal SamplesSend
     addiu $a0, $s0, 0xC
    lui $v1, %hi(instrument_table_second)
    addiu $v1, $v1, %lo(instrument_table_second)
    ori $a1, $zero, 0x4B0
.L80029800:
    addiu $a1, $a1, -0x1
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    sw $v0, 0x0($v1)
    bne $a1, $zero, .L80029800
     addiu $v1, $v1, 0x4
    jal SamplesWait
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80029838 SoundDriverStart
# WHAT IT DOES: Starts the sound driver.
# HOW: Keeps the streams' buffers free in the sound memory, loads the instruments, sets the first values
#      and lets the third counter call SoundDriverTimer again and again. Each step is tried until it works.
# Entry: the samples' file, the table of instruments. Exit: the driver runs.
.section .text.SoundDriverStart, "ax", @progbits
.globl SoundDriverStart
SoundDriverStart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a1, %hi(sound_memory_table)
    addiu $a1, $a1, %lo(sound_memory_table)
    lui $v0, %hi(effect_file)
    addiu $v0, $v0, %lo(effect_file)
    sw $v0, %gp_rel(effect_offsets)($gp)
    addiu $v0, $v0, 0x1000
    sw $ra, 0x18($sp)
    sw $v0, %gp_rel(effect_scripts)($gp)
    jal SpuInitMalloc
     ori $a0, $zero, 0x4
    lui $a0, 0x7
    ori $a0, $a0, 0x7000
    jal SpuMalloc
     ori $a1, $zero, 0x2000
    jal SpuSetTransferMode
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    jal InstrumentsLoad
     addu $a1, $s1, $zero
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x6FE0
    lui $a0, %hi(silent_samples)
    addiu $a0, $a0, %lo(silent_samples)
    jal SamplesSend
     ori $a1, $zero, 0x20
    jal SamplesWait
     addiu $s0, $zero, -0x1
    jal SoundStateReset
     nop
    lui $a0, 0xF200
.L800298C8:
    ori $a0, $a0, 0x2
    ori $a1, $zero, 0x2
    lui $a3, %hi(SoundDriverTimer)
    addiu $a3, $a3, %lo(SoundDriverTimer)
    jal OpenEvent
     ori $a2, $zero, 0x1000
    sw $v0, %gp_rel(driver_timer_event)($gp)
    beq $v0, $s0, .L800298C8
     lui $a0, 0xF200
.L800298EC:
    lw $a0, %gp_rel(driver_timer_event)($gp)
    jal EnableEvent
     nop
    beq $v0, $zero, .L800298EC
     nop
    lui $a0, 0xF200
.L80029904:
    ori $a0, $a0, 0x2
    ori $a1, $zero, 0x43D1
    jal SetRCnt
     ori $a2, $zero, 0x1000
    beq $v0, $zero, .L80029904
     lui $a0, 0xF200
.L8002991C:
    jal StartRCnt
     ori $a0, $a0, 0x2
    beq $v0, $zero, .L8002991C
     lui $a0, 0xF200
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80029944 EffectScriptsLoad
# WHAT IT DOES: Takes over the file with the scripts of all sound effects.
# HOW: A plain copy of 0xC800 bytes.
# Entry: the file. Exit: the table at effect_offsets and the scripts behind it.
.section .text.EffectScriptsLoad, "ax", @progbits
.globl EffectScriptsLoad
EffectScriptsLoad:
    lw $a1, %gp_rel(effect_offsets)($gp)
    ori $v1, $zero, 0x3200
    ori $a2, $zero, 0xFFFF
.L80029950:
    addu $v1, $v1, $a2
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    sw $v0, 0x0($a1)
    andi $v0, $v1, 0xFFFF
    bne $v0, $zero, .L80029950
     addiu $a1, $a1, 0x4
    jr $ra
     nop

# @routine main 80029974 SoundDriverStop
# WHAT IT DOES: Stops the sound driver.
# HOW: Undoes the steps of SoundDriverStart and lets all keys go.
# Entry: nothing. Exit: the sound chip is silent.
.section .text.SoundDriverStop, "ax", @progbits
.globl SoundDriverStop
SoundDriverStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, 0xF200
.L80029980:
    jal StopRCnt
     ori $a0, $a0, 0x2
    beq $v0, $zero, .L80029980
     lui $a0, 0xF200
    ori $a0, $a0, 0x2
    jal UnDeliverEvent
     ori $a1, $zero, 0x2
.L8002999C:
    lw $a0, %gp_rel(driver_timer_event)($gp)
    jal DisableEvent
     nop
    beq $v0, $zero, .L8002999C
     nop
.L800299B0:
    lw $a0, %gp_rel(driver_timer_event)($gp)
    jal CloseEvent
     nop
    beq $v0, $zero, .L800299B0
     nop
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    jal SpuSetIRQCallback
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    lui $a1, 0xFF
    jal SpuSetKey
     ori $a1, $a1, 0xFFFF
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
