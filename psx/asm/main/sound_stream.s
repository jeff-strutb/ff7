# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002CFC0 StreamStart
# WHAT IT DOES: Starts a streamed sound.
# HOW: The sound begins with its size, its bits (1 stereo, 2 it starts over; the pitch in the upper half)
#      and the place to start over from; the samples follow at 0x10. The voices are set up, both buffers
#      are filled, and the keys go down when the samples have arrived.
# Entry: the sound, the pan, the volume. Exit: stream_voices has the voices.
.section .text.StreamStart, "ax", @progbits
.globl StreamStart
StreamStart:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    lui $v1, %hi(stream_voices)
    lw $v1, %lo(stream_voices)($v1)
    sw $ra, 0x14($sp)
    or $v0, $v0, $v1
    lui $at, %hi(D_80099FD8)
    sw $v0, %lo(D_80099FD8)($at)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    jal SpuSetIRQCallback
     addu $a0, $zero, $zero
    lw $a0, 0x4($s0)
    lw $v0, 0xC($s0)
    lw $v1, 0x8($s0)
    sll $v0, $v0, 7
    lui $at, %hi(stream_data)
    sw $a0, %lo(stream_data)($at)
    lui $at, %hi(stream_pan)
    sw $v1, %lo(stream_pan)($at)
    lui $at, %hi(stream_volume)
    sw $v0, %lo(stream_volume)($at)
    lw $v0, 0x0($a0)
    nop
    lui $at, %hi(stream_left)
    sw $v0, %lo(stream_left)($at)
    beq $v0, $zero, .L8002D180
     addiu $v0, $a0, 0x4
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    addiu $v0, $a0, 0x8
    lw $a1, 0x4($a0)
    addiu $v1, $a0, 0x10
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    lui $at, %hi(stream_flags)
    sw $a1, %lo(stream_flags)($at)
    lw $a2, 0x8($a0)
    andi $v0, $a1, 0x2
    lui $at, %hi(stream_data)
    sw $v1, %lo(stream_data)($at)
    beq $v0, $zero, .L8002D090
     addu $v0, $a2, $v1
    lui $at, %hi(stream_loop_data)
    sw $v0, %lo(stream_loop_data)($at)
    j .L8002D09C
     andi $v0, $a1, 0x2
.L8002D090:
    lui $at, %hi(stream_loop_data)
    sw $zero, %lo(stream_loop_data)($at)
    andi $v0, $a1, 0x2
.L8002D09C:
    beq $v0, $zero, .L8002D0C4
     andi $v0, $a1, 0x1
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    subu $v0, $v0, $a2
    lui $at, %hi(stream_loop_size)
    sw $v0, %lo(stream_loop_size)($at)
    j .L8002D0CC
     andi $v0, $a1, 0x1
.L8002D0C4:
    lui $at, %hi(stream_loop_size)
    sw $zero, %lo(stream_loop_size)($at)
.L8002D0CC:
    beq $v0, $zero, .L8002D0F4
     nop
    jal StreamVoicesStereo
     nop
    lui $a0, %hi(StreamBeginStereo)
    addiu $a0, $a0, %lo(StreamBeginStereo)
    jal SpuSetTransferCallback
     nop
    j .L8002D110
     lui $v0, 0x3
.L8002D0F4:
    jal StreamVoiceMono
     nop
    lui $a0, %hi(StreamBeginMono)
    addiu $a0, $a0, %lo(StreamBeginMono)
    jal SpuSetTransferCallback
     nop
    lui $v0, 0x1
.L8002D110:
    lui $at, %hi(stream_voices)
    sw $v0, %lo(stream_voices)($at)
    jal SpuSetTransferMode
     addu $a0, $zero, $zero
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(stream_data)
    lw $a0, %lo(stream_data)($a0)
    jal SpuWrite
     ori $a1, $zero, 0x2000
    lui $v1, %hi(stream_left)
    lw $v1, %lo(stream_left)($v1)
    nop
    sltiu $v0, $v1, 0x2001
    bne $v0, $zero, .L8002D178
     addiu $v1, $v1, -0x2000
    lui $v0, %hi(stream_data)
    lw $v0, %lo(stream_data)($v0)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    addiu $v0, $v0, 0x2000
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    j .L8002D180
     nop
.L8002D178:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
.L8002D180:
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_80099FF4)
    lw $v1, %lo(D_80099FF4)($v1)
    lui $a0, %hi(D_80099FEC)
    lw $a0, %lo(D_80099FEC)($a0)
    nor $v0, $zero, $v0
    and $v1, $v0, $v1
    and $v0, $v0, $a0
    lui $at, %hi(D_80099FF4)
    sw $v1, %lo(D_80099FF4)($at)
    lui $at, %hi(D_80099FEC)
    sw $v0, %lo(D_80099FEC)($at)
    jal VoicesModulationWrite
     nop
    jal VoicesNoiseWrite
     nop
    addu $a0, $zero, $zero
    jal EffectsMakeRoom
     ori $a1, $zero, 0x1
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D1E4 StreamVoiceMono
# WHAT IT DOES: Sets up the voice of a mono stream.
# HOW: It plays round and round over the first buffer; the pan shares the volume between the sides.
# Entry: stream_pan, stream_volume and stream_flags. Exit: voice 16.
.section .text.StreamVoiceMono, "ax", @progbits
.globl StreamVoiceMono
StreamVoiceMono:
    addiu $sp, $sp, -0x18
    lui $v1, 0x1
    lui $a1, %hi(stream_pan)
    lw $a1, %lo(stream_pan)($a1)
    lui $a0, %hi(stream_volume)
    lw $a0, %lo(stream_volume)($a0)
    ori $v1, $v1, 0xFF93
    sw $ra, 0x10($sp)
    xori $v0, $a1, 0x7F
    mult $v0, $a0
    lui $at, %hi(D_8007EBE8)
    sw $v1, %lo(D_8007EBE8)($at)
    lui $at, %hi(D_8007EC02)
    sh $zero, %lo(D_8007EC02)($at)
    lui $v0, 0x7
    ori $v0, $v0, 0x7000
    lui $at, %hi(D_8007EBEC)
    sw $v0, %lo(D_8007EBEC)($at)
    lui $at, %hi(D_8007EBF0)
    sw $v0, %lo(D_8007EBF0)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_8007EC04)
    sh $v0, %lo(D_8007EC04)($at)
    lui $at, %hi(D_8007EC06)
    sh $v0, %lo(D_8007EC06)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8007EC08)
    sh $v0, %lo(D_8007EC08)($at)
    mflo $v1
    ori $v0, $zero, 0x6
    lui $at, %hi(D_8007EC0A)
    sh $v0, %lo(D_8007EC0A)($at)
    mult $a0, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007EBF4)
    sw $v0, %lo(D_8007EBF4)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8007EBF8)
    sw $v0, %lo(D_8007EBF8)($at)
    lui $at, %hi(D_8007EBFC)
    sw $v0, %lo(D_8007EBFC)($at)
    sra $v1, $v1, 7
    lui $a0, %hi(D_80062F1E)
    lhu $a0, %lo(D_80062F1E)($a0)
    lui $a1, %hi(loose_voice)
    addiu $a1, $a1, %lo(loose_voice)
    lui $at, %hi(D_8007EC0C)
    sh $v1, %lo(D_8007EC0C)($at)
    lui $at, %hi(D_8007EC00)
    sh $a0, %lo(D_8007EC00)($at)
    mflo $v0
    sra $v0, $v0, 7
    lui $at, %hi(D_8007EC0E)
    sh $v0, %lo(D_8007EC0E)($at)
    jal VoiceWrite
     ori $a0, $zero, 0x10
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D2D4 StreamVoicesStereo
# WHAT IT DOES: Sets up the two voices of a stereo stream.
# HOW: Voice 16 is the left side and 17 the right; the right side's samples are the second half of each
#      buffer. The pan is not used.
# Entry: stream_volume and stream_flags. Exit: voices 16 and 17.
.section .text.StreamVoicesStereo, "ax", @progbits
.globl StreamVoicesStereo
StreamVoicesStereo:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, 0x1
    ori $s1, $s1, 0xFF93
    lui $v1, 0x7
    ori $v1, $v1, 0x7000
    lui $v0, 0x7
    ori $v0, $v0, 0x8000
    lui $at, %hi(D_8007EBF0)
    sw $v0, %lo(D_8007EBF0)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_8007EC04)
    sh $v0, %lo(D_8007EC04)($at)
    lui $at, %hi(D_8007EC06)
    sh $v0, %lo(D_8007EC06)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8007EC08)
    sh $v0, %lo(D_8007EC08)($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_8007EC0A)
    sh $v0, %lo(D_8007EC0A)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007EBF4)
    sw $v0, %lo(D_8007EBF4)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8007EBF8)
    sw $v0, %lo(D_8007EBF8)($at)
    lui $at, %hi(D_8007EBFC)
    sw $v0, %lo(D_8007EBFC)($at)
    lui $v0, %hi(stream_volume)
    lw $v0, %lo(stream_volume)($v0)
    ori $a0, $zero, 0x10
    sw $s0, 0x10($sp)
    lui $s0, %hi(loose_voice)
    addiu $s0, $s0, %lo(loose_voice)
    lui $at, %hi(D_8007EBEC)
    sw $v1, %lo(D_8007EBEC)($at)
    lui $v1, %hi(D_80062F1E)
    lhu $v1, %lo(D_80062F1E)($v1)
    sw $ra, 0x18($sp)
    lui $at, %hi(D_8007EBE8)
    sw $s1, %lo(D_8007EBE8)($at)
    lui $at, %hi(D_8007EC0E)
    sh $zero, %lo(D_8007EC0E)($at)
    lui $at, %hi(D_8007EC02)
    sh $zero, %lo(D_8007EC02)($at)
    sra $v0, $v0, 1
    lui $at, %hi(D_8007EC0C)
    sh $v0, %lo(D_8007EC0C)($at)
    lui $at, %hi(D_8007EC00)
    sh $v1, %lo(D_8007EC00)($at)
    jal VoiceWrite
     addu $a1, $s0, $zero
    lui $a2, 0x7
    ori $a2, $a2, 0x7800
    lui $v1, 0x7
    ori $v1, $v1, 0x8800
    ori $a0, $zero, 0x11
    lui $v0, %hi(stream_volume)
    lw $v0, %lo(stream_volume)($v0)
    lui $at, %hi(D_8007EBE8)
    sw $s1, %lo(D_8007EBE8)($at)
    lui $at, %hi(D_8007EC0C)
    sh $zero, %lo(D_8007EC0C)($at)
    lui $at, %hi(D_8007EBEC)
    sw $a2, %lo(D_8007EBEC)($at)
    lui $at, %hi(D_8007EBF0)
    sw $v1, %lo(D_8007EBF0)($at)
    sra $v0, $v0, 1
    lui $at, %hi(D_8007EC0E)
    sh $v0, %lo(D_8007EC0E)($at)
    jal VoiceWrite
     addu $a1, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002D410 StreamBeginMono
# WHAT IT DOES: Lets a mono stream begin, once the first samples have arrived.
# HOW: If there is more to come it asks for an interrupt at the second buffer. Then the keys go down.
# Entry: called by the sound library. Exit: the stream plays.
.section .text.StreamBeginMono, "ax", @progbits
.globl StreamBeginMono
StreamBeginMono:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    beq $v0, $zero, .L8002D460
     nop
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstMono)
    addiu $a0, $a0, %lo(StreamFillFirstMono)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D460:
    lui $a1, %hi(stream_voices)
    lw $a1, %lo(stream_voices)($a1)
    jal SpuSetKey
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_80099FD8)
    lw $v1, %lo(D_80099FD8)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    lui $at, %hi(D_80099FD8)
    sw $v0, %lo(D_80099FD8)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D4A0 StreamBeginStereo
# WHAT IT DOES: Lets a stereo stream begin, once the first samples have arrived.
# HOW: If there is more to come it asks for an interrupt at the second buffer. Then the keys go down.
# Entry: called by the sound library. Exit: the stream plays.
.section .text.StreamBeginStereo, "ax", @progbits
.globl StreamBeginStereo
StreamBeginStereo:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SpuSetTransferCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    beq $v0, $zero, .L8002D4F0
     nop
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstStereo)
    addiu $a0, $a0, %lo(StreamFillFirstStereo)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D4F0:
    lui $a1, %hi(stream_voices)
    lw $a1, %lo(stream_voices)($a1)
    jal SpuSetKey
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_80099FD8)
    lw $v1, %lo(D_80099FD8)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    lui $at, %hi(D_80099FD8)
    sw $v0, %lo(D_80099FD8)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D530 StreamFillFirstMono
# WHAT IT DOES: Fills the first buffer of a mono stream while the other one plays.
# HOW: The next interrupt comes when this buffer begins to play. At the end of the sound it starts over,
#      or the stream ends with that interrupt.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillFirstMono, "ax", @progbits
.globl StreamFillFirstMono
StreamFillFirstMono:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002D658
     sw $ra, 0x10($sp)
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(stream_data)
    lw $a0, %lo(stream_data)($a0)
    jal SpuWrite
     ori $a1, $zero, 0x1000
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    sltiu $v0, $v0, 0x1001
    bne $v0, $zero, .L8002D5D0
     lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamFillSecondMono)
    addiu $a0, $a0, %lo(StreamFillSecondMono)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    lui $v1, %hi(stream_data)
    lw $v1, %lo(stream_data)($v1)
    addiu $v0, $v0, -0x1000
    addiu $v1, $v1, 0x1000
    lui $at, %hi(stream_left)
    sw $v0, %lo(stream_left)($at)
    lui $at, %hi(stream_data)
    sw $v1, %lo(stream_data)($at)
    j .L8002D658
     nop
.L8002D5D0:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D630
     nop
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamFillSecondMono)
    addiu $a0, $a0, %lo(StreamFillSecondMono)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    lui $v1, %hi(stream_loop_size)
    lw $v1, %lo(stream_loop_size)($v1)
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    j .L8002D658
     nop
.L8002D630:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D658:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D668 StreamFillSecondMono
# WHAT IT DOES: Fills the second buffer of a mono stream while the other one plays.
# HOW: The next interrupt comes when this buffer begins to play. At the end of the sound it starts over,
#      or the stream ends with that interrupt.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillSecondMono, "ax", @progbits
.globl StreamFillSecondMono
StreamFillSecondMono:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002D790
     sw $ra, 0x10($sp)
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(stream_data)
    lw $a0, %lo(stream_data)($a0)
    jal SpuWrite
     ori $a1, $zero, 0x1000
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    sltiu $v0, $v0, 0x1001
    bne $v0, $zero, .L8002D708
     lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstMono)
    addiu $a0, $a0, %lo(StreamFillFirstMono)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    lui $v1, %hi(stream_data)
    lw $v1, %lo(stream_data)($v1)
    addiu $v0, $v0, -0x1000
    addiu $v1, $v1, 0x1000
    lui $at, %hi(stream_left)
    sw $v0, %lo(stream_left)($at)
    lui $at, %hi(stream_data)
    sw $v1, %lo(stream_data)($at)
    j .L8002D790
     nop
.L8002D708:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D768
     nop
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstMono)
    addiu $a0, $a0, %lo(StreamFillFirstMono)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    lui $v1, %hi(stream_loop_size)
    lw $v1, %lo(stream_loop_size)($v1)
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    j .L8002D790
     nop
.L8002D768:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D790:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D7A0 StreamFillFirstStereo
# WHAT IT DOES: Fills the first buffer of a stereo stream while the other one plays.
# HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillFirstStereo, "ax", @progbits
.globl StreamFillFirstStereo
StreamFillFirstStereo:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002D8D8
     sw $ra, 0x10($sp)
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(stream_data)
    lw $a0, %lo(stream_data)($a0)
    jal SpuWrite
     ori $a1, $zero, 0x1000
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x10
    lui $a1, 0x7
    jal SpuSetVoiceLoopStartAddr
     ori $a1, $a1, 0x7000
    ori $a0, $zero, 0x11
    lui $a1, 0x7
    jal SpuSetVoiceLoopStartAddr
     ori $a1, $a1, 0x7800
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    sltiu $v0, $v0, 0x1001
    bne $v0, $zero, .L8002D858
     lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamFillSecondStereo)
    addiu $a0, $a0, %lo(StreamFillSecondStereo)
    jal SpuSetIRQCallback
     nop
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    lui $v1, %hi(stream_data)
    lw $v1, %lo(stream_data)($v1)
    addiu $v0, $v0, -0x1000
    addiu $v1, $v1, 0x1000
    lui $at, %hi(stream_left)
    sw $v0, %lo(stream_left)($at)
    lui $at, %hi(stream_data)
    sw $v1, %lo(stream_data)($at)
    j .L8002D8D0
     nop
.L8002D858:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D8B0
     nop
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamFillSecondStereo)
    addiu $a0, $a0, %lo(StreamFillSecondStereo)
    jal SpuSetIRQCallback
     nop
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    lui $v1, %hi(stream_loop_size)
    lw $v1, %lo(stream_loop_size)($v1)
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    j .L8002D8D0
     nop
.L8002D8B0:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
.L8002D8D0:
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D8D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D8E8 StreamFillSecondStereo
# WHAT IT DOES: Fills the second buffer of a stereo stream while the other one plays.
# HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillSecondStereo, "ax", @progbits
.globl StreamFillSecondStereo
StreamFillSecondStereo:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002DA20
     sw $ra, 0x10($sp)
    lui $a0, 0x7
    jal SpuSetTransferStartAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(stream_data)
    lw $a0, %lo(stream_data)($a0)
    jal SpuWrite
     ori $a1, $zero, 0x1000
    jal SpuSetIRQ
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x10
    lui $a1, 0x7
    jal SpuSetVoiceLoopStartAddr
     ori $a1, $a1, 0x8000
    ori $a0, $zero, 0x11
    lui $a1, 0x7
    jal SpuSetVoiceLoopStartAddr
     ori $a1, $a1, 0x8800
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    sltiu $v0, $v0, 0x1001
    bne $v0, $zero, .L8002D9A0
     lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstStereo)
    addiu $a0, $a0, %lo(StreamFillFirstStereo)
    jal SpuSetIRQCallback
     nop
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    lui $v1, %hi(stream_data)
    lw $v1, %lo(stream_data)($v1)
    addiu $v0, $v0, -0x1000
    addiu $v1, $v1, 0x1000
    lui $at, %hi(stream_left)
    sw $v0, %lo(stream_left)($at)
    lui $at, %hi(stream_data)
    sw $v1, %lo(stream_data)($at)
    j .L8002DA18
     nop
.L8002D9A0:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D9F8
     nop
    lui $a0, 0x7
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamFillFirstStereo)
    addiu $a0, $a0, %lo(StreamFillFirstStereo)
    jal SpuSetIRQCallback
     nop
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    lui $v1, %hi(stream_loop_size)
    lw $v1, %lo(stream_loop_size)($v1)
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    j .L8002DA18
     nop
.L8002D9F8:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
.L8002DA18:
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002DA20:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
