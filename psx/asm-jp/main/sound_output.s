# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002F1F8 VoiceWorkOutEffect
# WHAT IT DOES: Works out the volume and the pitch of a voice of the effects.
# HOW: The three waves go on first. The volume is the script's, the instrument's, the tremolo's and the
#      one a command gave; sounds of the menu leave that out and stay in the middle. The pan shares it
#      between the sides; in surround sound one side is turned upside down. The pitch is the note's with
#      vibrato and slide, changed by a command's shift. The voice before may give volume or pitch.
# Entry: the track, the voice's bit. Exit: the track's voice.
.section .text.VoiceWorkOutEffect, "ax", @progbits
.globl VoiceWorkOutEffect
VoiceWorkOutEffect:
    addu $a2, $a0, $zero
    lh $v1, 0x46($a2)
    lw $v0, 0x2C($a2)
    nop
    mult $v1, $v0
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x1
    mflo $v1
    beq $v0, $zero, .L8002F2D0
     srl $t0, $v1, 7
    lhu $v0, 0x78($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x78($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F2D0
     nop
    lhu $v0, 0x76($a2)
    lw $v1, 0x18($a2)
    sh $v0, 0x78($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F280
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F280
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x18($a2)
.L8002F280:
    lw $v1, 0x18($a2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x18($a2)
    lh $a3, 0x0($v1)
    lhu $v0, 0x7C($a2)
    nop
    mult $v0, $a3
    lh $v1, 0xD6($a2)
    mflo $v0
    sra $a0, $v0, 16
    beq $a0, $v1, .L8002F2D0
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xD6($a2)
    ori $v0, $v0, 0x10
    bltz $a0, .L8002F2D0
     sw $v0, 0xE0($a2)
    sll $v0, $a0, 1
    sh $v0, 0xD6($a2)
.L8002F2D0:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L8002F398
     nop
    lhu $v0, 0x8C($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x8C($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F398
     nop
    lhu $v0, 0x8A($a2)
    lw $v1, 0x1C($a2)
    sh $v0, 0x8C($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F340
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F340
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x1C($a2)
.L8002F340:
    lhu $v0, 0x90($a2)
    nop
    srl $v0, $v0, 8
    mult $t0, $v0
    lw $v1, 0x1C($a2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x1C($a2)
    lh $a3, 0x0($v1)
    mflo $v0
    sll $v0, $v0, 9
    sra $a0, $v0, 16
    mult $a0, $a3
    lh $v1, 0xD8($a2)
    mflo $v0
    sra $a0, $v0, 15
    beq $a0, $v1, .L8002F398
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xD8($a2)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a2)
.L8002F398:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L8002F44C
     nop
    lhu $v0, 0x9A($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x9A($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F44C
     nop
    lhu $v0, 0x98($a2)
    lw $v1, 0x20($a2)
    sh $v0, 0x9A($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F408
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F408
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x20($a2)
.L8002F408:
    lw $v1, 0x20($a2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x20($a2)
    lhu $v0, 0x9E($a2)
    lh $a3, 0x0($v1)
    srl $v0, $v0, 8
    mult $v0, $a3
    lh $v1, 0xDA($a2)
    mflo $v0
    sra $a0, $v0, 15
    beq $a0, $v1, .L8002F44C
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xDA($a2)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a2)
.L8002F44C:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L8002F48C
     nop
    lhu $v0, -0x10($a2)
    lw $v1, 0x2C($a2)
    sll $v0, $v0, 17
    sra $v0, $v0, 16
    mult $v0, $v1
    lw $v0, 0xE0($a2)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a2)
    mflo $v0
    srl $t0, $v0, 7
.L8002F48C:
    lw $v0, 0xE0($a2)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8002F5EC
     nop
    lh $v0, 0xD8($a2)
    lhu $v1, 0x54($a2)
    addu $t0, $t0, $v0
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F4E8
     ori $a0, $zero, 0x40
    lhu $v0, 0xC6($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    mult $t0, $v0
    lhu $v0, 0x60($a2)
    lh $v1, 0xDA($a2)
    srl $v0, $v0, 8
    addu $v0, $v0, $v1
    andi $a0, $v0, 0xFF
    mflo $v0
    sra $t0, $v0, 7
.L8002F4E8:
    lui $v1, %hi(music_player)
    lw $v1, %lo(music_player)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002F50C
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L8002F55C
     sll $v1, $a0, 1
    j .L8002F5CC
     nop
.L8002F50C:
    sll $v1, $a0, 1
    lui $at, %hi(pan_left)
    addiu $at, $at, %lo(pan_left)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $t0, $v0
    mflo $v0
    sra $v0, $v0, 15
    sh $v0, 0x104($a2)
    lui $at, %hi(pan_right)
    addiu $at, $at, %lo(pan_right)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $t0, $v0
    mflo $v0
    sra $v0, $v0, 15
    j .L8002F5EC
     sh $v0, 0x106($a2)
.L8002F55C:
    lui $at, %hi(pan_left)
    addiu $at, $at, %lo(pan_left)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $t0, $v0
    mflo $v0
    sra $v0, $v0, 15
    sh $v0, 0x104($a2)
    lui $at, %hi(pan_right)
    addiu $at, $at, %lo(pan_right)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $t0, $v0
    lui $v1, 0xAA
    ori $v1, $v1, 0xAAAA
    and $v1, $a1, $v1
    mflo $v0
    sra $v0, $v0, 15
    beq $v1, $zero, .L8002F5C0
     sh $v0, 0x106($a2)
    nor $v0, $zero, $v0
    j .L8002F5EC
     sh $v0, 0x106($a2)
.L8002F5C0:
    lhu $v0, 0x104($a2)
    j .L8002F5E8
     nor $v0, $zero, $v0
.L8002F5CC:
    lui $v0, %hi(D_80049B14)
    lh $v0, %lo(D_80049B14)($v0)
    nop
    mult $t0, $v0
    mflo $v0
    srl $v0, $v0, 15
    sh $v0, 0x106($a2)
.L8002F5E8:
    sh $v0, 0x104($a2)
.L8002F5EC:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F66C
     nop
    lhu $v0, -0x10($a2)
    lh $v1, 0xD6($a2)
    lh $a0, 0x36($a2)
    addu $v0, $v0, $v1
    addu $a3, $v0, $a0
    lhu $v1, 0x54($a2)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F654
     nop
    lbu $a0, 0x3D($a2)
    nop
    beq $a0, $zero, .L8002F654
     slti $v0, $a0, 0x80
    beq $v0, $zero, .L8002F64C
     mult $a3, $a0
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F654
     addu $a3, $a3, $v0
.L8002F64C:
    mflo $v0
    sra $a3, $v0, 8
.L8002F654:
    lw $v0, 0xE0($a2)
    andi $v1, $a3, 0x3FFF
    sh $v1, 0xF8($a2)
    ori $v0, $v0, 0x10
    j .L8002F6DC
     sw $v0, 0xE0($a2)
.L8002F66C:
    lw $v0, 0xE0($a2)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F6DC
     nop
    lh $v0, 0xD6($a2)
    lw $v1, 0x30($a2)
    lh $a0, 0x36($a2)
    addu $v0, $v0, $v1
    addu $a3, $v0, $a0
    lhu $v1, 0x54($a2)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F6D4
     nop
    lbu $a0, 0x3D($a2)
    nop
    beq $a0, $zero, .L8002F6D4
     slti $v0, $a0, 0x80
    beq $v0, $zero, .L8002F6CC
     mult $a3, $a0
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F6D4
     addu $a3, $a3, $v0
.L8002F6CC:
    mflo $v0
    sra $a3, $v0, 8
.L8002F6D4:
    andi $v0, $a3, 0x3FFF
    sh $v0, 0xF8($a2)
.L8002F6DC:
    jr $ra
     nop

# @routine main 8002F6E4 VoiceWriteOverlaid
# WHAT IT DOES: Shares the volume of a track between its voice and a second voice that sounds with it.
# HOW: The balance says how much the second voice gets. It takes the pitch and all marks of the first.
# Entry: the track, the voices that are free, the number of the second voice. Exit: both voices are
#      written to the sound chip, the second one only if it is free.
.section .text.VoiceWriteOverlaid, "ax", @progbits
.globl VoiceWriteOverlaid
VoiceWriteOverlaid:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    ori $a1, $zero, 0x7F
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0xC6($a3)
    lh $a0, 0x104($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    subu $a1, $a1, $v0
    andi $a1, $a1, 0xFFFF
    mult $a0, $a1
    mflo $v1
    lh $v0, 0xC6($a3)
    nop
    mult $a0, $v0
    lw $a0, 0x24($a3)
    sra $v1, $v1, 8
    sh $v1, 0x104($a3)
    lui $v1, %hi(sound_tracks)
    addiu $v1, $v1, %lo(sound_tracks)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $s1, $v0, $v1
    mflo $v0
    sra $v0, $v0, 16
    sh $v0, 0x104($s1)
    lh $a0, 0x106($a3)
    nop
    mult $a0, $a1
    mflo $v0
    lh $v1, 0xC6($a3)
    nop
    mult $a0, $v1
    sra $v0, $v0, 8
    sh $v0, 0x106($a3)
    mflo $v0
    sra $v0, $v0, 16
    sh $v0, 0x106($s1)
    lhu $v0, 0xF8($a3)
    nop
    sh $v0, 0xF8($s1)
    lw $v0, 0xE0($s1)
    lw $v1, 0xE0($a3)
    addu $s2, $a2, $zero
    or $v0, $v0, $v1
    sw $v0, 0xE0($s1)
    lw $a0, 0xDC($a3)
    jal VoiceWrite
     addiu $a1, $a3, 0xDC
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s2
    and $s0, $s0, $v0
    beq $s0, $zero, .L8002F7D8
     addu $a0, $s2, $zero
    jal VoiceWrite
     addiu $a1, $s1, 0xDC
.L8002F7D8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002F7F4 VoicesUpdate
# WHAT IT DOES: Brings the sound chip up to date with all tracks, then lets the new keys go down.
# HOW: First the depth of the reverb, with the change the game asked for, and the speed of the noise.
#      Then the second music, the music and the effects. A voice the effects use is left alone. A track
#      with two voices that take turns changes over when its key goes down.
# Entry: the tracks and the players. Exit: the sound chip; no key waits any more.
.section .text.VoicesUpdate, "ax", @progbits
.globl VoicesUpdate
VoicesUpdate:
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    addiu $sp, $sp, -0x38
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L8002F8FC
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_80099796)
    lh $a0, %lo(D_80099796)($a0)
    lui $v1, %hi(reverb_amount)
    lhu $v1, %lo(reverb_amount)($v1)
    ori $v0, $zero, 0x6
    lui $at, %hi(reverb_attributes)
    sw $v0, %lo(reverb_attributes)($at)
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L8002F868
     mult $a0, $v1
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F870
     addu $a0, $a0, $v0
.L8002F868:
    mflo $v0
    sra $a0, $v0, 8
.L8002F870:
    lui $v1, %hi(reverb_balance)
    lhu $v1, %lo(reverb_balance)($v1)
    nop
    sltiu $v0, $v1, 0x40
    beq $v0, $zero, .L8002F8B0
     xori $v0, $v1, 0x3F
    mult $a0, $v0
    lui $at, %hi(D_8009BBBC)
    sh $a0, %lo(D_8009BBBC)($at)
    mflo $v0
    sra $v0, $v0, 6
    subu $v0, $a0, $v0
    lui $at, %hi(D_8009BBBE)
    sh $v0, %lo(D_8009BBBE)($at)
    j .L8002F8D4
     nop
.L8002F8B0:
    andi $v0, $v1, 0x3F
    mult $a0, $v0
    lui $at, %hi(D_8009BBBE)
    sh $a0, %lo(D_8009BBBE)($at)
    mflo $v0
    sra $v0, $v0, 6
    subu $v0, $a0, $v0
    lui $at, %hi(D_8009BBBC)
    sh $v0, %lo(D_8009BBBC)($at)
.L8002F8D4:
    lui $a0, %hi(reverb_attributes)
    addiu $a0, $a0, %lo(reverb_attributes)
    jal SpuSetReverbDepth
     nop
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    xori $v0, $v0, 0x80
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
.L8002F8FC:
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F960
     nop
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    nop
    beq $v0, $zero, .L8002F938
     nop
    lui $a0, %hi(D_8009964E)
    lhu $a0, %lo(D_8009964E)($a0)
    j .L8002F940
     nop
.L8002F938:
    lui $a0, %hi(D_800997A6)
    lhu $a0, %lo(D_800997A6)($a0)
.L8002F940:
    jal SpuSetNoiseClock
     nop
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    xori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
.L8002F960:
    lui $s2, %hi(D_800997B8)
    lw $s2, %lo(D_800997B8)($s2)
    nop
    beq $s2, $zero, .L8002FAE4
     nop
    ori $s1, $zero, 0x1
    addu $s6, $zero, $zero
    lui $s3, %hi(D_8009751C)
    addiu $s3, $s3, %lo(D_8009751C)
    ori $s7, $zero, 0x1
    addiu $s0, $s3, 0xDC
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    lui $v0, %hi(stream_voices)
    lw $v0, %lo(stream_voices)($v0)
    lui $a0, %hi(second_music_voices)
    lw $a0, %lo(second_music_voices)($a0)
    or $v1, $v1, $v0
    nor $v1, $zero, $v1
    and $s5, $v1, $a0
    lui $v0, %hi(D_800997C0)
    lw $v0, %lo(D_800997C0)($v0)
    lui $v1, %hi(D_800997BC)
    lw $v1, %lo(D_800997BC)($v1)
    and $v0, $s5, $v0
    and $s2, $s2, $v0
    and $s4, $s5, $v1
.L8002F9CC:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FAC8
     addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal VoiceWorkOutSong
     andi $a2, $s6, 0xFFFF
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FAC4
     nop
    lw $a1, -0xA4($s0)
    nop
    andi $v0, $a1, 0x100
    beq $v0, $zero, .L8002FA20
     addu $a0, $s3, $zero
    lw $a2, -0xB8($s0)
    addu $a1, $s5, $zero
    jal VoiceWriteOverlaid
     addiu $a2, $a2, -0x18
    j .L8002FAC8
     xor $s2, $s2, $s1
.L8002FA20:
    andi $v0, $a1, 0x200
    beq $v0, $zero, .L8002FAB8
     nop
    lui $v0, %hi(D_800997BC)
    lw $v0, %lo(D_800997BC)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FA5C
     lui $a0, 0x1
    ori $a0, $a0, 0xFF93
    lw $v1, 0x4($s0)
    xori $v0, $a1, 0x400
    sw $v0, -0xA4($s0)
    or $v1, $v1, $a0
    sw $v1, 0x4($s0)
.L8002FA5C:
    lw $v0, -0xA4($s0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L8002FAB8
     nop
    lw $a0, -0xB4($s0)
    nop
    sllv $v0, $s7, $a0
    and $v0, $s5, $v0
    beq $v0, $zero, .L8002FAC4
     nop
    jal VoiceWrite
     addu $a1, $s0, $zero
    and $v0, $s4, $s1
    beq $v0, $zero, .L8002FAC4
     nop
    lw $v0, -0xB4($s0)
    nop
    sllv $v0, $s7, $v0
    or $s4, $s4, $v0
    nor $v0, $zero, $s1
    j .L8002FAC4
     and $s4, $s4, $v0
.L8002FAB8:
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FAC4:
    xor $s2, $s2, $s1
.L8002FAC8:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    addiu $s3, $s3, 0x108
    bne $s2, $zero, .L8002F9CC
     addiu $s6, $s6, 0x1
    lui $at, %hi(D_800997BC)
    sw $zero, %lo(D_800997BC)($at)
.L8002FAE4:
    lui $s2, %hi(music_active_voices)
    lw $s2, %lo(music_active_voices)($s2)
    nop
    beq $s2, $zero, .L8002FC88
     nop
    ori $s1, $zero, 0x1
    addu $s6, $zero, $zero
    lui $s3, %hi(sound_tracks)
    addiu $s3, $s3, %lo(sound_tracks)
    ori $s7, $zero, 0x1
    addiu $s0, $s3, 0xDC
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    nor $s5, $zero, $v0
    lui $v1, %hi(D_80099760)
    lw $v1, %lo(D_80099760)($v1)
    lui $v0, %hi(D_8009975C)
    lw $v0, %lo(D_8009975C)($v0)
    and $v1, $s5, $v1
    and $s2, $s2, $v1
    and $v0, $s5, $v0
    or $s4, $s4, $v0
.L8002FB54:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FC6C
     addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal VoiceWorkOutSong
     andi $a2, $s6, 0xFFFF
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FC68
     nop
    lui $v0, %hi(muted_voices)
    lw $v0, %lo(muted_voices)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FB9C
     nop
    sh $zero, 0x2A($s0)
    sh $zero, 0x28($s0)
.L8002FB9C:
    lw $a1, -0xA4($s0)
    nop
    andi $v0, $a1, 0x100
    beq $v0, $zero, .L8002FBC4
     addu $a0, $s3, $zero
    lw $a2, -0xB8($s0)
    jal VoiceWriteOverlaid
     addu $a1, $s5, $zero
    j .L8002FC6C
     xor $s2, $s2, $s1
.L8002FBC4:
    andi $v0, $a1, 0x200
    beq $v0, $zero, .L8002FC5C
     nop
    lui $v0, %hi(D_8009975C)
    lw $v0, %lo(D_8009975C)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FC00
     lui $a0, 0x1
    ori $a0, $a0, 0xFF93
    lw $v1, 0x4($s0)
    xori $v0, $a1, 0x400
    sw $v0, -0xA4($s0)
    or $v1, $v1, $a0
    sw $v1, 0x4($s0)
.L8002FC00:
    lw $v0, -0xA4($s0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L8002FC5C
     nop
    lw $a0, -0xB4($s0)
    nop
    sllv $v0, $s7, $a0
    and $v0, $s5, $v0
    beq $v0, $zero, .L8002FC5C
     nop
    jal VoiceWrite
     addu $a1, $s0, $zero
    and $v0, $s4, $s1
    beq $v0, $zero, .L8002FC68
     nop
    lw $v0, -0xB4($s0)
    nop
    sllv $v0, $s7, $v0
    or $s4, $s4, $v0
    nor $v0, $zero, $s1
    j .L8002FC68
     and $s4, $s4, $v0
.L8002FC5C:
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FC68:
    xor $s2, $s2, $s1
.L8002FC6C:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    addiu $s3, $s3, 0x108
    bne $s2, $zero, .L8002FB54
     addiu $s6, $s6, 0x1
    lui $at, %hi(D_8009975C)
    sw $zero, %lo(D_8009975C)($at)
.L8002FC88:
    lui $s2, %hi(effect_player)
    lw $s2, %lo(effect_player)($s2)
    nop
    beq $s2, $zero, .L8002FD0C
     nop
    lui $s1, 0x1
    lui $s3, %hi(effect_tracks)
    addiu $s3, $s3, %lo(effect_tracks)
    addiu $s0, $s3, 0xDC
    lui $v0, %hi(D_80099624)
    lw $v0, %lo(D_80099624)($v0)
    lui $v1, %hi(D_80099628)
    lw $v1, %lo(D_80099628)($v1)
    or $s4, $s4, $v0
    and $s2, $s2, $v1
.L8002FCC4:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FCF4
     addu $a0, $s3, $zero
    jal VoiceWorkOutEffect
     addu $a1, $s1, $zero
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FCF4
     xor $s2, $s2, $s1
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FCF4:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    bne $s2, $zero, .L8002FCC4
     addiu $s3, $s3, 0x108
    lui $at, %hi(D_80099624)
    sw $zero, %lo(D_80099624)($at)
.L8002FD0C:
    beq $s4, $zero, .L8002FD1C
     ori $a0, $zero, 0x1
    jal SpuSetKey
     addu $a1, $s4, $zero
.L8002FD1C:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 8002FD4C VoicesAddSecond
# WHAT IT DOES: Adds the second voices of some tracks to a set of voices.
# HOW: A second voice sounds with the first or takes turns with it. It is added only if it is free. The
#      second music counts its second voices from 24.
# Entry: the tracks, the set to add to, the voices of the tracks, those that are free. Exit: the set.
.section .text.VoicesAddSecond, "ax", @progbits
.globl VoicesAddSecond
VoicesAddSecond:
    lw $v0, 0x0($a1)
    ori $t0, $zero, 0x1
    or $v0, $a2, $v0
    beq $a2, $zero, .L8002FDEC
     sw $v0, 0x0($a1)
    ori $t2, $zero, 0xFFE8
    ori $t1, $zero, 0x1
    addiu $a0, $a0, 0x28
.L8002FD6C:
    and $v0, $a2, $t0
    beq $v0, $zero, .L8002FDE0
     nop
    lw $v1, 0x10($a0)
    nop
    andi $v0, $v1, 0x100
    beq $v0, $zero, .L8002FDAC
     andi $v0, $v1, 0x200
    lw $v0, -0x4($a0)
    lhu $v1, -0x4($a0)
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L8002FDA4
     nop
    addu $v1, $v1, $t2
.L8002FDA4:
    j .L8002FDC0
     sllv $v1, $t1, $v1
.L8002FDAC:
    beq $v0, $zero, .L8002FDDC
     nop
    lw $v0, 0x0($a0)
    nop
    sllv $v1, $t1, $v0
.L8002FDC0:
    and $v0, $a3, $v1
    beq $v0, $zero, .L8002FDDC
     nop
    lw $v0, 0x0($a1)
    nop
    or $v0, $v1, $v0
    sw $v0, 0x0($a1)
.L8002FDDC:
    xor $a2, $a2, $t0
.L8002FDE0:
    sll $t0, $t0, 1
    bne $a2, $zero, .L8002FD6C
     addiu $a0, $a0, 0x108
.L8002FDEC:
    jr $ra
     nop

# @routine main 8002FDF4 VoicesKeyUp
# WHAT IT DOES: Lets go all keys that are to go up.
# HOW: Gathers them from the second music, the music and the effects, with their second voices. Voices
#      that another player has taken over are left out.
# Entry: the three players. Exit: no key waits any more.
.section .text.VoicesKeyUp, "ax", @progbits
.globl VoicesKeyUp
VoicesKeyUp:
    lui $v0, %hi(D_800997B8)
    lw $v0, %lo(D_800997B8)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    beq $v0, $zero, .L8002FE5C
     sw $zero, 0x10($sp)
    lui $v1, %hi(D_800997C4)
    lw $v1, %lo(D_800997C4)($v1)
    lui $a1, %hi(second_music_voices)
    lw $a1, %lo(second_music_voices)($a1)
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    and $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $a3, $zero, $v0
    and $a2, $v1, $a3
    beq $a2, $zero, .L8002FE54
     nop
    lui $a0, %hi(D_8009751C)
    addiu $a0, $a0, %lo(D_8009751C)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FE54:
    lui $at, %hi(D_800997C4)
    sw $zero, %lo(D_800997C4)($at)
.L8002FE5C:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    nop
    beq $v0, $zero, .L8002FEC0
     nop
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_80099764)
    lw $v1, %lo(D_80099764)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L8002FEB8
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FEB8:
    lui $at, %hi(D_80099764)
    sw $zero, %lo(D_80099764)($at)
.L8002FEC0:
    lw $v1, 0x10($sp)
    lui $v0, %hi(D_8009962C)
    lw $v0, %lo(D_8009962C)($v0)
    lui $at, %hi(D_8009962C)
    sw $zero, %lo(D_8009962C)($at)
    or $a1, $v1, $v0
    beq $a1, $zero, .L8002FEE8
     sw $a1, 0x10($sp)
    jal SpuSetKey
     addu $a0, $zero, $zero
.L8002FEE8:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002FEF8 VoicesNoiseWrite
# WHAT IT DOES: Tells the sound chip which voices give noise.
# HOW: Gathers them as VoicesKeyUp does the keys, turns them on and all others off.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesNoiseWrite, "ax", @progbits
.globl VoicesNoiseWrite
VoicesNoiseWrite:
    lui $v1, %hi(D_800997E0)
    lw $v1, %lo(D_800997E0)($v1)
    lui $a1, %hi(second_music_voices)
    lw $a1, %lo(second_music_voices)($a1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_player)
    addiu $s0, $s0, %lo(effect_player)
    sw $ra, 0x1C($sp)
    sw $zero, 0x10($sp)
    lw $v0, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    and $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $a3, $zero, $v0
    and $a2, $v1, $a3
    beq $a2, $zero, .L8002FF54
     nop
    lui $a0, %hi(D_8009751C)
    addiu $a0, $a0, %lo(D_8009751C)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FF54:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_80099780)
    lw $v1, %lo(D_80099780)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L8002FF98
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FF98:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099640)
    lw $v0, %lo(D_80099640)($v0)
    ori $a0, $zero, 0x1
    or $a1, $a1, $v0
    jal SpuSetNoiseVoice
     sw $a1, 0x10($sp)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lw $a1, 0x10($sp)
    addu $a0, $zero, $zero
    xor $a1, $a1, $v0
    jal SpuSetNoiseVoice
     sw $a1, 0x10($sp)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002FFE4 VoicesReverbWrite
# WHAT IT DOES: Tells the sound chip which voices have reverb.
# HOW: As VoicesNoiseWrite. A command can give all voices reverb.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesReverbWrite, "ax", @progbits
.globl VoicesReverbWrite
VoicesReverbWrite:
    lui $v1, %hi(D_800997E4)
    lw $v1, %lo(D_800997E4)($v1)
    lui $a1, %hi(second_music_voices)
    lw $a1, %lo(second_music_voices)($a1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_player)
    addiu $s0, $s0, %lo(effect_player)
    sw $ra, 0x1C($sp)
    sw $zero, 0x10($sp)
    lw $v0, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    and $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $a3, $zero, $v0
    and $a2, $v1, $a3
    beq $a2, $zero, .L80030040
     nop
    lui $a0, %hi(D_8009751C)
    addiu $a0, $a0, %lo(D_8009751C)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L80030040:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L80030064
     lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    j .L800300A8
     sw $v0, 0x10($sp)
.L80030064:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_80099784)
    lw $v1, %lo(D_80099784)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L800300A8
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L800300A8:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099644)
    lw $v0, %lo(D_80099644)($v0)
    ori $a0, $zero, 0x1
    or $a1, $a1, $v0
    jal SpuSetReverbVoice
     sw $a1, 0x10($sp)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lw $a1, 0x10($sp)
    addu $a0, $zero, $zero
    xor $a1, $a1, $v0
    jal SpuSetReverbVoice
     sw $a1, 0x10($sp)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800300F4 VoicesModulationWrite
# WHAT IT DOES: Tells the sound chip which voices have a pitch that follows the voice before.
# HOW: As VoicesNoiseWrite.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesModulationWrite, "ax", @progbits
.globl VoicesModulationWrite
VoicesModulationWrite:
    lui $v1, %hi(D_800997E8)
    lw $v1, %lo(D_800997E8)($v1)
    lui $a1, %hi(second_music_voices)
    lw $a1, %lo(second_music_voices)($a1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_player)
    addiu $s0, $s0, %lo(effect_player)
    sw $ra, 0x1C($sp)
    sw $zero, 0x10($sp)
    lw $v0, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    and $v1, $v1, $a1
    or $v0, $v0, $a0
    nor $a3, $zero, $v0
    and $a2, $v1, $a3
    beq $a2, $zero, .L80030150
     nop
    lui $a0, %hi(D_8009751C)
    addiu $a0, $a0, %lo(D_8009751C)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L80030150:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_80099788)
    lw $v1, %lo(D_80099788)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L80030194
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L80030194:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099648)
    lw $v0, %lo(D_80099648)($v0)
    ori $a0, $zero, 0x1
    or $a1, $a1, $v0
    jal SpuSetPitchLFOVoice
     sw $a1, 0x10($sp)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lw $a1, 0x10($sp)
    addu $a0, $zero, $zero
    xor $a1, $a1, $v0
    jal SpuSetPitchLFOVoice
     sw $a1, 0x10($sp)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800301E0 SoundDriverTimer
# WHAT IT DOES: Is called by a root counter and runs the sound driver.
# HOW: Looks at the lines the picture has drawn since the last call and runs one tick for each 66 of
#      them, but one tick if that gives none or too many. Twice as many if the music runs fast. Then
#      keeps how long that took, the last four times and their sum.
# Entry: nothing. Exit: the number of ticks before it is doubled, and driver_time_sum.
.section .text.SoundDriverTimer, "ax", @progbits
.globl SoundDriverTimer
SoundDriverTimer:
    addiu $sp, $sp, -0x28
    lui $a0, 0xF200
    ori $a0, $a0, 0x2
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal GetRCnt
     sw $s0, 0x10($sp)
    addu $s1, $v0, $zero
    jal VSync
     ori $a0, $zero, 0x1
    lui $v1, %hi(driver_last_frame)
    lhu $v1, %lo(driver_last_frame)($v1)
    addu $s2, $v0, $zero
    sltu $v1, $s2, $v1
    beq $v1, $zero, .L80030230
     lui $v0, 0x3E0F
    lui $at, %hi(driver_last_frame)
    sh $zero, %lo(driver_last_frame)($at)
.L80030230:
    lui $v1, %hi(driver_last_frame)
    lhu $v1, %lo(driver_last_frame)($v1)
    ori $v0, $v0, 0x83E1
    subu $v1, $s2, $v1
    multu $v1, $v0
    mfhi $v0
    srl $s0, $v0, 4
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L80030260
     sltiu $v0, $v0, 0x9
    bne $v0, $zero, .L80030264
     nop
.L80030260:
    ori $s0, $zero, 0x1
.L80030264:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    lui $at, %hi(driver_last_frame)
    sh $s2, %lo(driver_last_frame)($at)
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80030284
     andi $s2, $s0, 0xFFFF
    sll $s0, $s0, 1
.L80030284:
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L800302A8
     lui $a0, 0xF200
    ori $s3, $zero, 0xFFFF
.L80030294:
    jal SoundDriverTick
     addu $s0, $s0, $s3
    andi $v0, $s0, 0xFFFF
    bne $v0, $zero, .L80030294
     lui $a0, 0xF200
.L800302A8:
    jal GetRCnt
     ori $a0, $a0, 0x2
    subu $s1, $v0, $s1
    bgtz $s1, .L800302C0
     addu $v0, $s2, $zero
    addiu $s1, $s1, 0x43D1
.L800302C0:
    lui $v1, %hi(driver_time_second)
    lw $v1, %lo(driver_time_second)($v1)
    lui $a0, %hi(driver_time_third)
    lw $a0, %lo(driver_time_third)($a0)
    lui $a1, %hi(driver_time_last)
    lw $a1, %lo(driver_time_last)($a1)
    lui $at, %hi(driver_time_last)
    sw $s1, %lo(driver_time_last)($at)
    lui $at, %hi(driver_time_first)
    sw $v1, %lo(driver_time_first)($at)
    addu $v1, $v1, $a0
    addu $v1, $v1, $a1
    addu $v1, $v1, $s1
    lui $at, %hi(driver_time_second)
    sw $a0, %lo(driver_time_second)($at)
    lui $at, %hi(driver_time_third)
    sw $a1, %lo(driver_time_third)($at)
    lui $at, %hi(driver_time_sum)
    sw $v1, %lo(driver_time_sum)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
