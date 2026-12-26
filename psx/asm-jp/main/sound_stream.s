# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002CF6C StreamStart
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
    lui $v0, %hi(D_8009962C)
    lw $v0, %lo(D_8009962C)($v0)
    lui $v1, %hi(stream_voices)
    lw $v1, %lo(stream_voices)($v1)
    sw $ra, 0x14($sp)
    or $v0, $v0, $v1
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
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
    beq $v0, $zero, .L8002D12C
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
    beq $v0, $zero, .L8002D03C
     addu $v0, $a2, $v1
    lui $at, %hi(stream_loop_data)
    sw $v0, %lo(stream_loop_data)($at)
    j .L8002D048
     andi $v0, $a1, 0x2
.L8002D03C:
    lui $at, %hi(stream_loop_data)
    sw $zero, %lo(stream_loop_data)($at)
    andi $v0, $a1, 0x2
.L8002D048:
    beq $v0, $zero, .L8002D070
     andi $v0, $a1, 0x1
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    nop
    subu $v0, $v0, $a2
    lui $at, %hi(stream_loop_size)
    sw $v0, %lo(stream_loop_size)($at)
    j .L8002D078
     andi $v0, $a1, 0x1
.L8002D070:
    lui $at, %hi(stream_loop_size)
    sw $zero, %lo(stream_loop_size)($at)
.L8002D078:
    beq $v0, $zero, .L8002D0A0
     nop
    jal StreamVoicesStereo
     nop
    lui $a0, %hi(StreamBeginStereo)
    addiu $a0, $a0, %lo(StreamBeginStereo)
    jal SpuSetTransferCallback
     nop
    j .L8002D0BC
     lui $v0, 0x3
.L8002D0A0:
    jal StreamVoiceMono
     nop
    lui $a0, %hi(StreamBeginMono)
    addiu $a0, $a0, %lo(StreamBeginMono)
    jal SpuSetTransferCallback
     nop
    lui $v0, 0x1
.L8002D0BC:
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
    bne $v0, $zero, .L8002D124
     addiu $v1, $v1, -0x2000
    lui $v0, %hi(stream_data)
    lw $v0, %lo(stream_data)($v0)
    lui $at, %hi(stream_left)
    sw $v1, %lo(stream_left)($at)
    addiu $v0, $v0, 0x2000
    lui $at, %hi(stream_data)
    sw $v0, %lo(stream_data)($at)
    j .L8002D12C
     nop
.L8002D124:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
.L8002D12C:
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_80099648)
    lw $v1, %lo(D_80099648)($v1)
    lui $a0, %hi(D_80099640)
    lw $a0, %lo(D_80099640)($a0)
    nor $v0, $zero, $v0
    and $v1, $v0, $v1
    and $v0, $v0, $a0
    lui $at, %hi(D_80099648)
    sw $v1, %lo(D_80099648)($at)
    lui $at, %hi(D_80099640)
    sw $v0, %lo(D_80099640)($at)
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

# @routine main 8002D190 StreamVoiceMono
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
    lui $at, %hi(D_8007E244)
    sw $v1, %lo(D_8007E244)($at)
    lui $at, %hi(D_8007E25E)
    sh $zero, %lo(D_8007E25E)($at)
    lui $v0, 0x7
    ori $v0, $v0, 0x7000
    lui $at, %hi(D_8007E248)
    sw $v0, %lo(D_8007E248)($at)
    lui $at, %hi(D_8007E24C)
    sw $v0, %lo(D_8007E24C)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_8007E260)
    sh $v0, %lo(D_8007E260)($at)
    lui $at, %hi(D_8007E262)
    sh $v0, %lo(D_8007E262)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8007E264)
    sh $v0, %lo(D_8007E264)($at)
    mflo $v1
    ori $v0, $zero, 0x6
    lui $at, %hi(D_8007E266)
    sh $v0, %lo(D_8007E266)($at)
    mult $a0, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007E250)
    sw $v0, %lo(D_8007E250)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8007E254)
    sw $v0, %lo(D_8007E254)($at)
    lui $at, %hi(D_8007E258)
    sw $v0, %lo(D_8007E258)($at)
    sra $v1, $v1, 7
    lui $a0, %hi(D_80062D9E)
    lhu $a0, %lo(D_80062D9E)($a0)
    lui $a1, %hi(loose_voice)
    addiu $a1, $a1, %lo(loose_voice)
    lui $at, %hi(D_8007E268)
    sh $v1, %lo(D_8007E268)($at)
    lui $at, %hi(D_8007E25C)
    sh $a0, %lo(D_8007E25C)($at)
    mflo $v0
    sra $v0, $v0, 7
    lui $at, %hi(D_8007E26A)
    sh $v0, %lo(D_8007E26A)($at)
    jal VoiceWrite
     ori $a0, $zero, 0x10
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D280 StreamVoicesStereo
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
    lui $at, %hi(D_8007E24C)
    sw $v0, %lo(D_8007E24C)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_8007E260)
    sh $v0, %lo(D_8007E260)($at)
    lui $at, %hi(D_8007E262)
    sh $v0, %lo(D_8007E262)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8007E264)
    sh $v0, %lo(D_8007E264)($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_8007E266)
    sh $v0, %lo(D_8007E266)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007E250)
    sw $v0, %lo(D_8007E250)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8007E254)
    sw $v0, %lo(D_8007E254)($at)
    lui $at, %hi(D_8007E258)
    sw $v0, %lo(D_8007E258)($at)
    lui $v0, %hi(stream_volume)
    lw $v0, %lo(stream_volume)($v0)
    ori $a0, $zero, 0x10
    sw $s0, 0x10($sp)
    lui $s0, %hi(loose_voice)
    addiu $s0, $s0, %lo(loose_voice)
    lui $at, %hi(D_8007E248)
    sw $v1, %lo(D_8007E248)($at)
    lui $v1, %hi(D_80062D9E)
    lhu $v1, %lo(D_80062D9E)($v1)
    sw $ra, 0x18($sp)
    lui $at, %hi(D_8007E244)
    sw $s1, %lo(D_8007E244)($at)
    lui $at, %hi(D_8007E26A)
    sh $zero, %lo(D_8007E26A)($at)
    lui $at, %hi(D_8007E25E)
    sh $zero, %lo(D_8007E25E)($at)
    sra $v0, $v0, 1
    lui $at, %hi(D_8007E268)
    sh $v0, %lo(D_8007E268)($at)
    lui $at, %hi(D_8007E25C)
    sh $v1, %lo(D_8007E25C)($at)
    jal VoiceWrite
     addu $a1, $s0, $zero
    lui $a2, 0x7
    ori $a2, $a2, 0x7800
    lui $v1, 0x7
    ori $v1, $v1, 0x8800
    ori $a0, $zero, 0x11
    lui $v0, %hi(stream_volume)
    lw $v0, %lo(stream_volume)($v0)
    lui $at, %hi(D_8007E244)
    sw $s1, %lo(D_8007E244)($at)
    lui $at, %hi(D_8007E268)
    sh $zero, %lo(D_8007E268)($at)
    lui $at, %hi(D_8007E248)
    sw $a2, %lo(D_8007E248)($at)
    lui $at, %hi(D_8007E24C)
    sw $v1, %lo(D_8007E24C)($at)
    sra $v0, $v0, 1
    lui $at, %hi(D_8007E26A)
    sh $v0, %lo(D_8007E26A)($at)
    jal VoiceWrite
     addu $a1, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002D3BC StreamBeginMono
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
    beq $v0, $zero, .L8002D40C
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
.L8002D40C:
    lui $a1, %hi(stream_voices)
    lw $a1, %lo(stream_voices)($a1)
    jal SpuSetKey
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_8009962C)
    lw $v1, %lo(D_8009962C)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D44C StreamBeginStereo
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
    beq $v0, $zero, .L8002D49C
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
.L8002D49C:
    lui $a1, %hi(stream_voices)
    lw $a1, %lo(stream_voices)($a1)
    jal SpuSetKey
     ori $a0, $zero, 0x1
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $v1, %hi(D_8009962C)
    lw $v1, %lo(D_8009962C)($v1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    lui $at, %hi(D_8009962C)
    sw $v0, %lo(D_8009962C)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D4DC StreamFillFirstMono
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
    beq $v0, $zero, .L8002D604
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
    bne $v0, $zero, .L8002D57C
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
    j .L8002D604
     nop
.L8002D57C:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D5DC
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
    j .L8002D604
     nop
.L8002D5DC:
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
.L8002D604:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D614 StreamFillSecondMono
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
    beq $v0, $zero, .L8002D73C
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
    bne $v0, $zero, .L8002D6B4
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
    j .L8002D73C
     nop
.L8002D6B4:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D714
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
    j .L8002D73C
     nop
.L8002D714:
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
.L8002D73C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D74C StreamFillFirstStereo
# WHAT IT DOES: Fills the first buffer of a stereo stream while the other one plays.
# HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillFirstStereo, "ax", @progbits
.globl StreamFillFirstStereo
StreamFillFirstStereo:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002D884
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
    bne $v0, $zero, .L8002D804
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
    j .L8002D87C
     nop
.L8002D804:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D85C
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
    j .L8002D87C
     nop
.L8002D85C:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x7000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
.L8002D87C:
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D884:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002D894 StreamFillSecondStereo
# WHAT IT DOES: Fills the second buffer of a stereo stream while the other one plays.
# HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
# Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
.section .text.StreamFillSecondStereo, "ax", @progbits
.globl StreamFillSecondStereo
StreamFillSecondStereo:
    lui $v0, %hi(stream_left)
    lw $v0, %lo(stream_left)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8002D9CC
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
    bne $v0, $zero, .L8002D94C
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
    j .L8002D9C4
     nop
.L8002D94C:
    lui $v0, %hi(stream_loop_data)
    lw $v0, %lo(stream_loop_data)($v0)
    nop
    beq $v0, $zero, .L8002D9A4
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
    j .L8002D9C4
     nop
.L8002D9A4:
    lui $at, %hi(stream_left)
    sw $zero, %lo(stream_left)($at)
    jal SpuSetIRQAddr
     ori $a0, $a0, 0x8000
    lui $a0, %hi(StreamStop)
    addiu $a0, $a0, %lo(StreamStop)
    jal SpuSetIRQCallback
     nop
.L8002D9C4:
    jal SpuSetIRQ
     ori $a0, $zero, 0x1
.L8002D9CC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
