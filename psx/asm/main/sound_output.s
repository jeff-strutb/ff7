# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002F24C VoiceWorkOutEffect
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
    beq $v0, $zero, .L8002F324
     srl $t0, $v1, 7
    lhu $v0, 0x78($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x78($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F324
     nop
    lhu $v0, 0x76($a2)
    lw $v1, 0x18($a2)
    sh $v0, 0x78($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F2D4
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F2D4
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x18($a2)
.L8002F2D4:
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
    beq $a0, $v1, .L8002F324
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xD6($a2)
    ori $v0, $v0, 0x10
    bltz $a0, .L8002F324
     sw $v0, 0xE0($a2)
    sll $v0, $a0, 1
    sh $v0, 0xD6($a2)
.L8002F324:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L8002F3EC
     nop
    lhu $v0, 0x8C($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x8C($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F3EC
     nop
    lhu $v0, 0x8A($a2)
    lw $v1, 0x1C($a2)
    sh $v0, 0x8C($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F394
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F394
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x1C($a2)
.L8002F394:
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
    beq $a0, $v1, .L8002F3EC
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xD8($a2)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a2)
.L8002F3EC:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L8002F4A0
     nop
    lhu $v0, 0x9A($a2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x9A($a2)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002F4A0
     nop
    lhu $v0, 0x98($a2)
    lw $v1, 0x20($a2)
    sh $v0, 0x9A($a2)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002F45C
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002F45C
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x20($a2)
.L8002F45C:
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
    beq $a0, $v1, .L8002F4A0
     nop
    lw $v0, 0xE0($a2)
    sh $a0, 0xDA($a2)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a2)
.L8002F4A0:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L8002F4E0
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
.L8002F4E0:
    lw $v0, 0xE0($a2)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8002F640
     nop
    lh $v0, 0xD8($a2)
    lhu $v1, 0x54($a2)
    addu $t0, $t0, $v0
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F53C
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
.L8002F53C:
    lui $v1, %hi(music_player)
    lw $v1, %lo(music_player)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002F560
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L8002F5B0
     sll $v1, $a0, 1
    j .L8002F620
     nop
.L8002F560:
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
    j .L8002F640
     sh $v0, 0x106($a2)
.L8002F5B0:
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
    beq $v1, $zero, .L8002F614
     sh $v0, 0x106($a2)
    nor $v0, $zero, $v0
    j .L8002F640
     sh $v0, 0x106($a2)
.L8002F614:
    lhu $v0, 0x104($a2)
    j .L8002F63C
     nor $v0, $zero, $v0
.L8002F620:
    lui $v0, %hi(D_80049CC4)
    lh $v0, %lo(D_80049CC4)($v0)
    nop
    mult $t0, $v0
    mflo $v0
    srl $v0, $v0, 15
    sh $v0, 0x106($a2)
.L8002F63C:
    sh $v0, 0x104($a2)
.L8002F640:
    lw $v0, 0x38($a2)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F6C0
     nop
    lhu $v0, -0x10($a2)
    lh $v1, 0xD6($a2)
    lh $a0, 0x36($a2)
    addu $v0, $v0, $v1
    addu $a3, $v0, $a0
    lhu $v1, 0x54($a2)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F6A8
     nop
    lbu $a0, 0x3D($a2)
    nop
    beq $a0, $zero, .L8002F6A8
     slti $v0, $a0, 0x80
    beq $v0, $zero, .L8002F6A0
     mult $a3, $a0
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F6A8
     addu $a3, $a3, $v0
.L8002F6A0:
    mflo $v0
    sra $a3, $v0, 8
.L8002F6A8:
    lw $v0, 0xE0($a2)
    andi $v1, $a3, 0x3FFF
    sh $v1, 0xF8($a2)
    ori $v0, $v0, 0x10
    j .L8002F730
     sw $v0, 0xE0($a2)
.L8002F6C0:
    lw $v0, 0xE0($a2)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F730
     nop
    lh $v0, 0xD6($a2)
    lw $v1, 0x30($a2)
    lh $a0, 0x36($a2)
    addu $v0, $v0, $v1
    addu $a3, $v0, $a0
    lhu $v1, 0x54($a2)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002F728
     nop
    lbu $a0, 0x3D($a2)
    nop
    beq $a0, $zero, .L8002F728
     slti $v0, $a0, 0x80
    beq $v0, $zero, .L8002F720
     mult $a3, $a0
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F728
     addu $a3, $a3, $v0
.L8002F720:
    mflo $v0
    sra $a3, $v0, 8
.L8002F728:
    andi $v0, $a3, 0x3FFF
    sh $v0, 0xF8($a2)
.L8002F730:
    jr $ra
     nop

# @routine main 8002F738 VoiceWriteOverlaid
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
    beq $s0, $zero, .L8002F82C
     addu $a0, $s2, $zero
    jal VoiceWrite
     addiu $a1, $s1, 0xDC
.L8002F82C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002F848 VoicesUpdate
# WHAT IT DOES: Brings the sound chip up to date with all tracks, then lets the new keys go down.
# HOW: First the depth of the reverb, with the change the game asked for, and the speed of the noise.
#      Then the second music, the music and the effects. A voice the effects use is left alone. A track
#      with two voices that take turns changes over when its key goes down.
# Entry: the tracks and the players. Exit: the sound chip; no key waits any more.
.section .text.VoicesUpdate, "ax", @progbits
.globl VoicesUpdate
VoicesUpdate:
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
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
    beq $v0, $zero, .L8002F950
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_8009A146)
    lh $a0, %lo(D_8009A146)($a0)
    lui $v1, %hi(reverb_amount)
    lhu $v1, %lo(reverb_amount)($v1)
    ori $v0, $zero, 0x6
    lui $at, %hi(reverb_attributes)
    sw $v0, %lo(reverb_attributes)($at)
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L8002F8BC
     mult $a0, $v1
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F8C4
     addu $a0, $a0, $v0
.L8002F8BC:
    mflo $v0
    sra $a0, $v0, 8
.L8002F8C4:
    lui $v1, %hi(reverb_balance)
    lhu $v1, %lo(reverb_balance)($v1)
    nop
    sltiu $v0, $v1, 0x40
    beq $v0, $zero, .L8002F904
     xori $v0, $v1, 0x3F
    mult $a0, $v0
    lui $at, %hi(D_8009C56C)
    sh $a0, %lo(D_8009C56C)($at)
    mflo $v0
    sra $v0, $v0, 6
    subu $v0, $a0, $v0
    lui $at, %hi(D_8009C56E)
    sh $v0, %lo(D_8009C56E)($at)
    j .L8002F928
     nop
.L8002F904:
    andi $v0, $v1, 0x3F
    mult $a0, $v0
    lui $at, %hi(D_8009C56E)
    sh $a0, %lo(D_8009C56E)($at)
    mflo $v0
    sra $v0, $v0, 6
    subu $v0, $a0, $v0
    lui $at, %hi(D_8009C56C)
    sh $v0, %lo(D_8009C56C)($at)
.L8002F928:
    lui $a0, %hi(reverb_attributes)
    addiu $a0, $a0, %lo(reverb_attributes)
    jal SpuSetReverbDepth
     nop
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    xori $v0, $v0, 0x80
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
.L8002F950:
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F9B4
     nop
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    nop
    beq $v0, $zero, .L8002F98C
     nop
    lui $a0, %hi(D_80099FFA)
    lhu $a0, %lo(D_80099FFA)($a0)
    j .L8002F994
     nop
.L8002F98C:
    lui $a0, %hi(D_8009A156)
    lhu $a0, %lo(D_8009A156)($a0)
.L8002F994:
    jal SpuSetNoiseClock
     nop
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    xori $v0, $v0, 0x10
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
.L8002F9B4:
    lui $s2, %hi(D_8009A168)
    lw $s2, %lo(D_8009A168)($s2)
    nop
    beq $s2, $zero, .L8002FB38
     nop
    ori $s1, $zero, 0x1
    addu $s6, $zero, $zero
    lui $s3, %hi(D_80097EC8)
    addiu $s3, $s3, %lo(D_80097EC8)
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
    lui $v0, %hi(D_8009A170)
    lw $v0, %lo(D_8009A170)($v0)
    lui $v1, %hi(D_8009A16C)
    lw $v1, %lo(D_8009A16C)($v1)
    and $v0, $s5, $v0
    and $s2, $s2, $v0
    and $s4, $s5, $v1
.L8002FA20:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FB1C
     addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal VoiceWorkOutSong
     andi $a2, $s6, 0xFFFF
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FB18
     nop
    lw $a1, -0xA4($s0)
    nop
    andi $v0, $a1, 0x100
    beq $v0, $zero, .L8002FA74
     addu $a0, $s3, $zero
    lw $a2, -0xB8($s0)
    addu $a1, $s5, $zero
    jal VoiceWriteOverlaid
     addiu $a2, $a2, -0x18
    j .L8002FB1C
     xor $s2, $s2, $s1
.L8002FA74:
    andi $v0, $a1, 0x200
    beq $v0, $zero, .L8002FB0C
     nop
    lui $v0, %hi(D_8009A16C)
    lw $v0, %lo(D_8009A16C)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FAB0
     lui $a0, 0x1
    ori $a0, $a0, 0xFF93
    lw $v1, 0x4($s0)
    xori $v0, $a1, 0x400
    sw $v0, -0xA4($s0)
    or $v1, $v1, $a0
    sw $v1, 0x4($s0)
.L8002FAB0:
    lw $v0, -0xA4($s0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L8002FB0C
     nop
    lw $a0, -0xB4($s0)
    nop
    sllv $v0, $s7, $a0
    and $v0, $s5, $v0
    beq $v0, $zero, .L8002FB18
     nop
    jal VoiceWrite
     addu $a1, $s0, $zero
    and $v0, $s4, $s1
    beq $v0, $zero, .L8002FB18
     nop
    lw $v0, -0xB4($s0)
    nop
    sllv $v0, $s7, $v0
    or $s4, $s4, $v0
    nor $v0, $zero, $s1
    j .L8002FB18
     and $s4, $s4, $v0
.L8002FB0C:
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FB18:
    xor $s2, $s2, $s1
.L8002FB1C:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    addiu $s3, $s3, 0x108
    bne $s2, $zero, .L8002FA20
     addiu $s6, $s6, 0x1
    lui $at, %hi(D_8009A16C)
    sw $zero, %lo(D_8009A16C)($at)
.L8002FB38:
    lui $s2, %hi(music_active_voices)
    lw $s2, %lo(music_active_voices)($s2)
    nop
    beq $s2, $zero, .L8002FCDC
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
    lui $v1, %hi(D_8009A110)
    lw $v1, %lo(D_8009A110)($v1)
    lui $v0, %hi(D_8009A10C)
    lw $v0, %lo(D_8009A10C)($v0)
    and $v1, $s5, $v1
    and $s2, $s2, $v1
    and $v0, $s5, $v0
    or $s4, $s4, $v0
.L8002FBA8:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FCC0
     addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal VoiceWorkOutSong
     andi $a2, $s6, 0xFFFF
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FCBC
     nop
    lui $v0, %hi(muted_voices)
    lw $v0, %lo(muted_voices)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FBF0
     nop
    sh $zero, 0x2A($s0)
    sh $zero, 0x28($s0)
.L8002FBF0:
    lw $a1, -0xA4($s0)
    nop
    andi $v0, $a1, 0x100
    beq $v0, $zero, .L8002FC18
     addu $a0, $s3, $zero
    lw $a2, -0xB8($s0)
    jal VoiceWriteOverlaid
     addu $a1, $s5, $zero
    j .L8002FCC0
     xor $s2, $s2, $s1
.L8002FC18:
    andi $v0, $a1, 0x200
    beq $v0, $zero, .L8002FCB0
     nop
    lui $v0, %hi(D_8009A10C)
    lw $v0, %lo(D_8009A10C)($v0)
    nop
    and $v0, $s1, $v0
    beq $v0, $zero, .L8002FC54
     lui $a0, 0x1
    ori $a0, $a0, 0xFF93
    lw $v1, 0x4($s0)
    xori $v0, $a1, 0x400
    sw $v0, -0xA4($s0)
    or $v1, $v1, $a0
    sw $v1, 0x4($s0)
.L8002FC54:
    lw $v0, -0xA4($s0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L8002FCB0
     nop
    lw $a0, -0xB4($s0)
    nop
    sllv $v0, $s7, $a0
    and $v0, $s5, $v0
    beq $v0, $zero, .L8002FCB0
     nop
    jal VoiceWrite
     addu $a1, $s0, $zero
    and $v0, $s4, $s1
    beq $v0, $zero, .L8002FCBC
     nop
    lw $v0, -0xB4($s0)
    nop
    sllv $v0, $s7, $v0
    or $s4, $s4, $v0
    nor $v0, $zero, $s1
    j .L8002FCBC
     and $s4, $s4, $v0
.L8002FCB0:
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FCBC:
    xor $s2, $s2, $s1
.L8002FCC0:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    addiu $s3, $s3, 0x108
    bne $s2, $zero, .L8002FBA8
     addiu $s6, $s6, 0x1
    lui $at, %hi(D_8009A10C)
    sw $zero, %lo(D_8009A10C)($at)
.L8002FCDC:
    lui $s2, %hi(effect_player)
    lw $s2, %lo(effect_player)($s2)
    nop
    beq $s2, $zero, .L8002FD60
     nop
    lui $s1, 0x1
    lui $s3, %hi(effect_tracks)
    addiu $s3, $s3, %lo(effect_tracks)
    addiu $s0, $s3, 0xDC
    lui $v0, %hi(D_80099FD0)
    lw $v0, %lo(D_80099FD0)($v0)
    lui $v1, %hi(D_80099FD4)
    lw $v1, %lo(D_80099FD4)($v1)
    or $s4, $s4, $v0
    and $s2, $s2, $v1
.L8002FD18:
    and $v0, $s2, $s1
    beq $v0, $zero, .L8002FD48
     addu $a0, $s3, $zero
    jal VoiceWorkOutEffect
     addu $a1, $s1, $zero
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L8002FD48
     xor $s2, $s2, $s1
    lw $a0, 0x0($s0)
    jal VoiceWrite
     addu $a1, $s0, $zero
.L8002FD48:
    sll $s1, $s1, 1
    addiu $s0, $s0, 0x108
    bne $s2, $zero, .L8002FD18
     addiu $s3, $s3, 0x108
    lui $at, %hi(D_80099FD0)
    sw $zero, %lo(D_80099FD0)($at)
.L8002FD60:
    beq $s4, $zero, .L8002FD70
     ori $a0, $zero, 0x1
    jal SpuSetKey
     addu $a1, $s4, $zero
.L8002FD70:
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

# @routine main 8002FDA0 VoicesAddSecond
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
    beq $a2, $zero, .L8002FE40
     sw $v0, 0x0($a1)
    ori $t2, $zero, 0xFFE8
    ori $t1, $zero, 0x1
    addiu $a0, $a0, 0x28
.L8002FDC0:
    and $v0, $a2, $t0
    beq $v0, $zero, .L8002FE34
     nop
    lw $v1, 0x10($a0)
    nop
    andi $v0, $v1, 0x100
    beq $v0, $zero, .L8002FE00
     andi $v0, $v1, 0x200
    lw $v0, -0x4($a0)
    lhu $v1, -0x4($a0)
    sltiu $v0, $v0, 0x18
    bne $v0, $zero, .L8002FDF8
     nop
    addu $v1, $v1, $t2
.L8002FDF8:
    j .L8002FE14
     sllv $v1, $t1, $v1
.L8002FE00:
    beq $v0, $zero, .L8002FE30
     nop
    lw $v0, 0x0($a0)
    nop
    sllv $v1, $t1, $v0
.L8002FE14:
    and $v0, $a3, $v1
    beq $v0, $zero, .L8002FE30
     nop
    lw $v0, 0x0($a1)
    nop
    or $v0, $v1, $v0
    sw $v0, 0x0($a1)
.L8002FE30:
    xor $a2, $a2, $t0
.L8002FE34:
    sll $t0, $t0, 1
    bne $a2, $zero, .L8002FDC0
     addiu $a0, $a0, 0x108
.L8002FE40:
    jr $ra
     nop

# @routine main 8002FE48 VoicesKeyUp
# WHAT IT DOES: Lets go all keys that are to go up.
# HOW: Gathers them from the second music, the music and the effects, with their second voices. Voices
#      that another player has taken over are left out.
# Entry: the three players. Exit: no key waits any more.
.section .text.VoicesKeyUp, "ax", @progbits
.globl VoicesKeyUp
VoicesKeyUp:
    lui $v0, %hi(D_8009A168)
    lw $v0, %lo(D_8009A168)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    beq $v0, $zero, .L8002FEB0
     sw $zero, 0x10($sp)
    lui $v1, %hi(D_8009A174)
    lw $v1, %lo(D_8009A174)($v1)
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
    beq $a2, $zero, .L8002FEA8
     nop
    lui $a0, %hi(D_80097EC8)
    addiu $a0, $a0, %lo(D_80097EC8)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FEA8:
    lui $at, %hi(D_8009A174)
    sw $zero, %lo(D_8009A174)($at)
.L8002FEB0:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    nop
    beq $v0, $zero, .L8002FF14
     nop
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_8009A114)
    lw $v1, %lo(D_8009A114)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L8002FF0C
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FF0C:
    lui $at, %hi(D_8009A114)
    sw $zero, %lo(D_8009A114)($at)
.L8002FF14:
    lw $v1, 0x10($sp)
    lui $v0, %hi(D_80099FD8)
    lw $v0, %lo(D_80099FD8)($v0)
    lui $at, %hi(D_80099FD8)
    sw $zero, %lo(D_80099FD8)($at)
    or $a1, $v1, $v0
    beq $a1, $zero, .L8002FF3C
     sw $a1, 0x10($sp)
    jal SpuSetKey
     addu $a0, $zero, $zero
.L8002FF3C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002FF4C VoicesNoiseWrite
# WHAT IT DOES: Tells the sound chip which voices give noise.
# HOW: Gathers them as VoicesKeyUp does the keys, turns them on and all others off.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesNoiseWrite, "ax", @progbits
.globl VoicesNoiseWrite
VoicesNoiseWrite:
    lui $v1, %hi(D_8009A190)
    lw $v1, %lo(D_8009A190)($v1)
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
    beq $a2, $zero, .L8002FFA8
     nop
    lui $a0, %hi(D_80097EC8)
    addiu $a0, $a0, %lo(D_80097EC8)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FFA8:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_8009A130)
    lw $v1, %lo(D_8009A130)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L8002FFEC
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L8002FFEC:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099FEC)
    lw $v0, %lo(D_80099FEC)($v0)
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

# @routine main 80030038 VoicesReverbWrite
# WHAT IT DOES: Tells the sound chip which voices have reverb.
# HOW: As VoicesNoiseWrite. A command can give all voices reverb.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesReverbWrite, "ax", @progbits
.globl VoicesReverbWrite
VoicesReverbWrite:
    lui $v1, %hi(D_8009A194)
    lw $v1, %lo(D_8009A194)($v1)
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
    beq $a2, $zero, .L80030094
     nop
    lui $a0, %hi(D_80097EC8)
    addiu $a0, $a0, %lo(D_80097EC8)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L80030094:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800300B8
     lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    j .L800300FC
     sw $v0, 0x10($sp)
.L800300B8:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_8009A134)
    lw $v1, %lo(D_8009A134)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L800300FC
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L800300FC:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099FF0)
    lw $v0, %lo(D_80099FF0)($v0)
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

# @routine main 80030148 VoicesModulationWrite
# WHAT IT DOES: Tells the sound chip which voices have a pitch that follows the voice before.
# HOW: As VoicesNoiseWrite.
# Entry: the three players. Exit: the sound chip.
.section .text.VoicesModulationWrite, "ax", @progbits
.globl VoicesModulationWrite
VoicesModulationWrite:
    lui $v1, %hi(D_8009A198)
    lw $v1, %lo(D_8009A198)($v1)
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
    beq $a2, $zero, .L800301A4
     nop
    lui $a0, %hi(D_80097EC8)
    addiu $a0, $a0, %lo(D_80097EC8)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L800301A4:
    lui $v0, %hi(second_music_voices)
    lw $v0, %lo(second_music_voices)($v0)
    lw $v1, 0x0($s0)
    lui $a0, %hi(stream_voices)
    lw $a0, %lo(stream_voices)($a0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $v1, %hi(D_8009A138)
    lw $v1, %lo(D_8009A138)($v1)
    nor $a3, $zero, $v0
    and $a2, $a3, $v1
    beq $a2, $zero, .L800301E8
     nop
    lui $a0, %hi(sound_tracks)
    addiu $a0, $a0, %lo(sound_tracks)
    jal VoicesAddSecond
     addiu $a1, $sp, 0x10
.L800301E8:
    lw $a1, 0x10($sp)
    lui $v0, %hi(D_80099FF4)
    lw $v0, %lo(D_80099FF4)($v0)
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

# @routine main 80030234 SoundDriverTimer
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
    beq $v1, $zero, .L80030284
     lui $v0, 0x3E0F
    lui $at, %hi(driver_last_frame)
    sh $zero, %lo(driver_last_frame)($at)
.L80030284:
    lui $v1, %hi(driver_last_frame)
    lhu $v1, %lo(driver_last_frame)($v1)
    ori $v0, $v0, 0x83E1
    subu $v1, $s2, $v1
    multu $v1, $v0
    mfhi $v0
    srl $s0, $v0, 4
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L800302B4
     sltiu $v0, $v0, 0x9
    bne $v0, $zero, .L800302B8
     nop
.L800302B4:
    ori $s0, $zero, 0x1
.L800302B8:
    lui $v0, %hi(sound_driver_flags)
    lw $v0, %lo(sound_driver_flags)($v0)
    lui $at, %hi(driver_last_frame)
    sh $s2, %lo(driver_last_frame)($at)
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800302D8
     andi $s2, $s0, 0xFFFF
    sll $s0, $s0, 1
.L800302D8:
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L800302FC
     lui $a0, 0xF200
    ori $s3, $zero, 0xFFFF
.L800302E8:
    jal SoundDriverTick
     addu $s0, $s0, $s3
    andi $v0, $s0, 0xFFFF
    bne $v0, $zero, .L800302E8
     lui $a0, 0xF200
.L800302FC:
    jal GetRCnt
     ori $a0, $a0, 0x2
    subu $s1, $v0, $s1
    bgtz $s1, .L80030314
     addu $v0, $s2, $zero
    addiu $s1, $s1, 0x43D1
.L80030314:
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
