# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002E23C VoiceWrite
# WHAT IT DOES: Writes a voice to the sound chip.
# HOW: Only what its mask says has changed. It stops as soon as nothing is left.
# Entry: the number of the voice, its state. Exit: the mask is 0.
.section .text.VoiceWrite, "ax", @progbits
.globl VoiceWrite
VoiceWrite:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002E284
     addu $s1, $a0, $zero
    lhu $a1, 0x1C($s0)
    jal SpuSetVoicePitch
     nop
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x11
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E284:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8002E2BC
     nop
    lh $a1, 0x28($s0)
    lh $a2, 0x2A($s0)
    jal SpuSetVoiceVolume
     addu $a0, $s1, $zero
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x4
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E2BC:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L8002E2F0
     nop
    lw $a1, 0x8($s0)
    jal SpuSetVoiceStartAddr
     addu $a0, $s1, $zero
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x81
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E2F0:
    lw $v0, 0x4($s0)
    lui $v1, 0x1
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E328
     nop
    lw $a1, 0xC($s0)
    jal SpuSetVoiceLoopStartAddr
     addu $a0, $s1, $zero
    lui $v1, 0xFFFE
    lw $v0, 0x4($s0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E328:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x2200
    beq $v0, $zero, .L8002E360
     nop
    lhu $a1, 0x24($s0)
    lw $a2, 0x14($s0)
    jal SpuSetVoiceSRAttr
     addu $a0, $s1, $zero
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x2201
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E360:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x900
    beq $v0, $zero, .L8002E398
     nop
    lhu $a1, 0x1E($s0)
    lw $a2, 0x10($s0)
    jal SpuSetVoiceARAttr
     addu $a0, $s1, $zero
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x901
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E398:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x4400
    beq $v0, $zero, .L8002E3D0
     nop
    lhu $a1, 0x26($s0)
    lw $a2, 0x18($s0)
    jal SpuSetVoiceRRAttr
     addu $a0, $s1, $zero
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x4401
    and $v0, $v0, $v1
    beq $v0, $zero, .L8002E410
     sw $v0, 0x4($s0)
.L8002E3D0:
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x9000
    beq $v0, $zero, .L8002E410
     nop
    lhu $a1, 0x20($s0)
    jal SpuSetVoiceDR
     addu $a0, $s1, $zero
    lhu $a1, 0x22($s0)
    jal SpuSetVoiceSL
     addu $a0, $s1, $zero
    lui $v1, 0xFFFF
    lw $v0, 0x4($s0)
    ori $v1, $v1, 0x6FFF
    and $v0, $v0, $v1
    sw $v0, 0x4($s0)
.L8002E410:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002E428 DiscVolumeWrite
# WHAT IT DOES: Sets how loud the disc's own sound is.
# HOW: Both sides alike, without reverb.
# Entry: disc_volume. Exit: the sound chip.
.section .text.DiscVolumeWrite, "ax", @progbits
.globl DiscVolumeWrite
DiscVolumeWrite:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(sound_chip_attributes)
    addiu $a0, $a0, %lo(sound_chip_attributes)
    lui $v1, %hi(D_80062FD6)
    lhu $v1, %lo(D_80062FD6)($v1)
    ori $v0, $zero, 0x1C0
    sw $ra, 0x10($sp)
    sw $v0, 0x0($a0)
    lui $at, %hi(D_8009C58C)
    sw $zero, %lo(D_8009C58C)($at)
    lui $at, %hi(D_8009C58A)
    sh $v1, %lo(D_8009C58A)($at)
    lui $at, %hi(D_8009C588)
    sh $v1, %lo(D_8009C588)($at)
    jal SpuSetCommonAttr
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002E478 TrackSlideSong
# WHAT IT DOES: Moves everything that slides in a track of the music on by one tick.
# HOW: Volume, balance and pan mark the voice only when the part in use changes. Noise and pitch
#      modulation end when their time runs out. When the depth of a wave slides, its present value is
#      worked out anew. The pitch slide comes last.
# Entry: the track, its player, the voice's bit. Exit: the track and the voice's mask.
.section .text.TrackSlideSong, "ax", @progbits
.globl TrackSlideSong
TrackSlideSong:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lhu $v0, 0x5C($s0)
    nop
    beq $v0, $zero, .L8002E4E4
     addu $s2, $a2, $zero
    lhu $v0, 0x5C($s0)
    lw $v1, 0x44($s0)
    lw $a0, 0x48($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $v1, $a0
    sh $v0, 0x5C($s0)
    lui $v0, 0xFFE0
    and $a0, $a1, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L8002E4E0
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E4E0:
    sw $a1, 0x44($s0)
.L8002E4E4:
    lhu $v0, 0x5E($s0)
    nop
    beq $v0, $zero, .L8002E53C
     nop
    lhu $v0, 0x5E($s0)
    lh $a2, 0xC6($s0)
    lh $a0, 0xC8($s0)
    lw $v1, 0x38($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $a2, $a0
    andi $v1, $v1, 0x100
    beq $v1, $zero, .L8002E538
     sh $v0, 0x5E($s0)
    andi $v1, $a1, 0xFF00
    andi $v0, $a2, 0xFF00
    beq $v1, $v0, .L8002E538
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E538:
    sh $a1, 0xC6($s0)
.L8002E53C:
    lhu $v0, 0x62($s0)
    nop
    beq $v0, $zero, .L8002E58C
     nop
    lhu $v0, 0x62($s0)
    lhu $a0, 0x60($s0)
    lh $v1, 0xCA($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $a0, $v1
    sh $v0, 0x62($s0)
    lhu $v0, 0x60($s0)
    andi $v1, $a1, 0xFF00
    andi $v0, $v0, 0xFF00
    beq $v1, $v0, .L8002E588
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E588:
    sh $a1, 0x60($s0)
.L8002E58C:
    lhu $v0, 0x74($s0)
    nop
    beq $v0, $zero, .L8002E5AC
     nop
    lhu $v0, 0x74($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x74($s0)
.L8002E5AC:
    lhu $v0, 0x88($s0)
    nop
    beq $v0, $zero, .L8002E5CC
     nop
    lhu $v0, 0x88($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x88($s0)
.L8002E5CC:
    lhu $v0, 0xA4($s0)
    nop
    beq $v0, $zero, .L8002E628
     nop
    lhu $v0, 0xA4($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0xA4($s0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002E628
     nop
    lw $v0, 0x2C($s1)
    nop
    xor $v0, $s2, $v0
    sw $v0, 0x2C($s1)
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
    jal VoicesNoiseWrite
     nop
.L8002E628:
    lhu $v0, 0xA6($s0)
    nop
    beq $v0, $zero, .L8002E668
     nop
    lhu $v0, 0xA6($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0xA6($s0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002E668
     nop
    lw $v0, 0x34($s1)
    nop
    xor $v0, $s2, $v0
    jal VoicesModulationWrite
     sw $v0, 0x34($s1)
.L8002E668:
    lhu $v0, 0x80($s0)
    nop
    beq $v0, $zero, .L8002E768
     nop
    lhu $v1, 0x80($s0)
    lhu $v0, 0x7E($s0)
    lhu $a0, 0x82($s0)
    addiu $v1, $v1, -0x1
    addu $v0, $v0, $a0
    sh $v1, 0x80($s0)
    andi $v1, $v0, 0x7F00
    sh $v0, 0x7E($s0)
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L8002E6B0
     srl $a0, $v1, 8
    lw $v0, 0x30($s0)
    j .L8002E6C8
     mult $a0, $v0
.L8002E6B0:
    lw $v0, 0x30($s0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 8
    mult $a0, $v1
.L8002E6C8:
    mflo $v0
    srl $v1, $v0, 7
    lhu $v0, 0x74($s0)
    nop
    bne $v0, $zero, .L8002E768
     sh $v1, 0x7C($s0)
    lhu $v1, 0x78($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002E768
     nop
    lw $a0, 0x18($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002E728
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002E728
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002E728:
    lhu $v1, 0x7C($s0)
    lh $v0, 0x0($a0)
    nop
    mult $v1, $v0
    lh $v1, 0xD6($s0)
    mflo $v0
    sra $a1, $v0, 16
    beq $a1, $v1, .L8002E768
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xD6($s0)
    ori $v0, $v0, 0x10
    bltz $a1, .L8002E768
     sw $v0, 0xE0($s0)
    sll $v0, $a1, 1
    sh $v0, 0xD6($s0)
.L8002E768:
    lhu $v0, 0x92($s0)
    nop
    beq $v0, $zero, .L8002E840
     nop
    lhu $v0, 0x92($s0)
    lhu $v1, 0x94($s0)
    addiu $v0, $v0, -0x1
    sh $v0, 0x92($s0)
    lhu $v0, 0x90($s0)
    lhu $a0, 0x88($s0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L8002E840
     sh $v0, 0x90($s0)
    lhu $v1, 0x8C($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002E840
     nop
    lw $a0, 0x1C($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002E7E4
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002E7E4
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002E7E4:
    lh $v1, 0x46($s0)
    lw $v0, 0x2C($s0)
    nop
    mult $v1, $v0
    lhu $v1, 0x90($s0)
    mflo $v0
    srl $v1, $v1, 8
    srl $v0, $v0, 7
    mult $v0, $v1
    lh $v1, 0x0($a0)
    mflo $v0
    sll $v0, $v0, 9
    sra $a1, $v0, 16
    mult $a1, $v1
    lh $v1, 0xD8($s0)
    mflo $v0
    sra $a1, $v0, 15
    beq $a1, $v1, .L8002E840
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xD8($s0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E840:
    lhu $v0, 0xA0($s0)
    nop
    beq $v0, $zero, .L8002E8E8
     nop
    lhu $v1, 0x9E($s0)
    lhu $a0, 0xA2($s0)
    lhu $v0, 0xA0($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x9E($s0)
    lhu $v1, 0x9A($s0)
    addiu $v0, $v0, -0x1
    sh $v0, 0xA0($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002E8E8
     nop
    lw $a0, 0x20($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002E8B4
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002E8B4
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002E8B4:
    lhu $v0, 0x9E($s0)
    lh $v1, 0x0($a0)
    srl $v0, $v0, 8
    mult $v0, $v1
    lh $v1, 0xDA($s0)
    mflo $v0
    sra $a1, $v0, 15
    beq $a1, $v1, .L8002E8E8
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xDA($s0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E8E8:
    lhu $v0, 0x64($s0)
    nop
    beq $v0, $zero, .L8002E938
     nop
    lhu $v0, 0x64($s0)
    lw $v1, 0x34($s0)
    lw $a0, 0x4C($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $v1, $a0
    sh $v0, 0x64($s0)
    lui $v0, 0xFFFF
    and $a0, $a1, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L8002E934
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0xE0($s0)
.L8002E934:
    sw $a1, 0x34($s0)
.L8002E938:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002E954 TrackSlideEffect
# WHAT IT DOES: Moves everything that slides in a track of an effect on by one tick.
# HOW: As TrackSlideSong, without balance, pan and the delays of the waves.
# Entry: the track, the voice's bit. Exit: the track and the voice's mask.
.section .text.TrackSlideEffect, "ax", @progbits
.globl TrackSlideEffect
TrackSlideEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x5C($s0)
    nop
    beq $v0, $zero, .L8002E9B8
     addu $s1, $a1, $zero
    lhu $v0, 0x5C($s0)
    lw $v1, 0x44($s0)
    lw $a0, 0x48($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $v1, $a0
    sh $v0, 0x5C($s0)
    lui $v0, 0xFFE0
    and $a0, $a1, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L8002E9B4
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002E9B4:
    sw $a1, 0x44($s0)
.L8002E9B8:
    lhu $v0, 0xA4($s0)
    nop
    beq $v0, $zero, .L8002EA14
     nop
    lhu $v0, 0xA4($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0xA4($s0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002EA14
     nop
    lui $v0, %hi(D_80099FEC)
    lw $v0, %lo(D_80099FEC)($v0)
    lui $v1, %hi(D_8009A13C)
    lw $v1, %lo(D_8009A13C)($v1)
    xor $v0, $s1, $v0
    ori $v1, $v1, 0x10
    lui $at, %hi(D_80099FEC)
    sw $v0, %lo(D_80099FEC)($at)
    lui $at, %hi(D_8009A13C)
    sw $v1, %lo(D_8009A13C)($at)
    jal VoicesNoiseWrite
     nop
.L8002EA14:
    lhu $v0, 0xA6($s0)
    nop
    beq $v0, $zero, .L8002EA60
     nop
    lhu $v0, 0xA6($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0xA6($s0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002EA60
     nop
    lui $v0, %hi(D_80099FF4)
    lw $v0, %lo(D_80099FF4)($v0)
    nop
    xor $v0, $s1, $v0
    lui $at, %hi(D_80099FF4)
    sw $v0, %lo(D_80099FF4)($at)
    jal VoicesModulationWrite
     nop
.L8002EA60:
    lhu $v0, 0x80($s0)
    nop
    beq $v0, $zero, .L8002EB54
     nop
    lhu $v1, 0x80($s0)
    lhu $v0, 0x7E($s0)
    lhu $a0, 0x82($s0)
    addiu $v1, $v1, -0x1
    addu $v0, $v0, $a0
    sh $v1, 0x80($s0)
    andi $v1, $v0, 0x7F00
    sh $v0, 0x7E($s0)
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L8002EAA8
     srl $a0, $v1, 8
    lw $v0, 0x30($s0)
    j .L8002EAC0
     mult $a0, $v0
.L8002EAA8:
    lw $v0, 0x30($s0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 8
    mult $a0, $v1
.L8002EAC0:
    mflo $v0
    srl $v0, $v0, 7
    lhu $v1, 0x78($s0)
    sh $v0, 0x7C($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002EB54
     nop
    lw $a0, 0x18($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002EB14
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002EB14
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002EB14:
    lhu $v1, 0x7C($s0)
    lh $v0, 0x0($a0)
    nop
    mult $v1, $v0
    lh $v1, 0xD6($s0)
    mflo $v0
    sra $a1, $v0, 16
    beq $a1, $v1, .L8002EB54
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xD6($s0)
    ori $v0, $v0, 0x10
    bltz $a1, .L8002EB54
     sw $v0, 0xE0($s0)
    sll $v0, $a1, 1
    sh $v0, 0xD6($s0)
.L8002EB54:
    lhu $v0, 0x92($s0)
    nop
    beq $v0, $zero, .L8002EC24
     nop
    lhu $v1, 0x90($s0)
    lhu $a0, 0x94($s0)
    lhu $v0, 0x92($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x90($s0)
    lhu $v1, 0x8C($s0)
    addiu $v0, $v0, -0x1
    sh $v0, 0x92($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002EC24
     nop
    lw $a0, 0x1C($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002EBC8
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002EBC8
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002EBC8:
    lh $v1, 0x46($s0)
    lw $v0, 0x2C($s0)
    nop
    mult $v1, $v0
    lhu $v1, 0x90($s0)
    mflo $v0
    srl $v1, $v1, 8
    srl $v0, $v0, 7
    mult $v0, $v1
    lh $v1, 0x0($a0)
    mflo $v0
    sll $v0, $v0, 9
    sra $a1, $v0, 16
    mult $a1, $v1
    lh $v1, 0xD8($s0)
    mflo $v0
    sra $a1, $v0, 15
    beq $a1, $v1, .L8002EC24
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xD8($s0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002EC24:
    lhu $v0, 0xA0($s0)
    nop
    beq $v0, $zero, .L8002ECCC
     nop
    lhu $v1, 0x9E($s0)
    lhu $a0, 0xA2($s0)
    lhu $v0, 0xA0($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x9E($s0)
    lhu $v1, 0x9A($s0)
    addiu $v0, $v0, -0x1
    sh $v0, 0xA0($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002ECCC
     nop
    lw $a0, 0x20($s0)
    nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L8002EC98
     nop
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L8002EC98
     nop
    lh $v0, 0x4($a0)
    nop
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
.L8002EC98:
    lhu $v0, 0x9E($s0)
    lh $v1, 0x0($a0)
    srl $v0, $v0, 8
    mult $v0, $v1
    lh $v1, 0xDA($s0)
    mflo $v0
    sra $a1, $v0, 15
    beq $a1, $v1, .L8002ECCC
     nop
    lw $v0, 0xE0($s0)
    sh $a1, 0xDA($s0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($s0)
.L8002ECCC:
    lhu $v0, 0x64($s0)
    nop
    beq $v0, $zero, .L8002ED1C
     nop
    lhu $v0, 0x64($s0)
    lw $v1, 0x34($s0)
    lw $a0, 0x4C($s0)
    addiu $v0, $v0, -0x1
    addu $a1, $v1, $a0
    sh $v0, 0x64($s0)
    lui $v0, 0xFFFF
    and $a0, $a1, $v0
    and $v1, $v1, $v0
    beq $a0, $v1, .L8002ED18
     nop
    lw $v0, 0xE0($s0)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0xE0($s0)
.L8002ED18:
    sw $a1, 0x34($s0)
.L8002ED1C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8002ED34 VoiceWorkOutSong
# WHAT IT DOES: Works out the volume and the pitch of a voice of the music.
# HOW: The three waves go on first. The volume is the script's, the instrument's, the tremolo's, the
#      music's and, while a song fades out, the voice's own. The pan shares it between the sides; in
#      surround sound one side is turned upside down. The pitch is the note's with vibrato and slide,
#      changed by the game's own shift. The voice before may give the volume or the pitch instead.
# Entry: the track, the voice's bit and its number. Exit: the track's voice.
.section .text.VoiceWorkOutSong, "ax", @progbits
.globl VoiceWorkOutSong
VoiceWorkOutSong:
    addu $t0, $a0, $zero
    lh $v1, 0x46($t0)
    lw $v0, 0x2C($t0)
    nop
    mult $v1, $v0
    mflo $v0
    srl $a0, $v0, 7
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L8002EE20
     nop
    lhu $v0, 0x74($t0)
    nop
    bne $v0, $zero, .L8002EE20
     nop
    lhu $v0, 0x78($t0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x78($t0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002EE20
     nop
    lhu $v0, 0x76($t0)
    lw $v1, 0x18($t0)
    sh $v0, 0x78($t0)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002EDD0
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002EDD0
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x18($t0)
.L8002EDD0:
    lw $v1, 0x18($t0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x18($t0)
    lh $v1, 0x0($v1)
    lhu $v0, 0x7C($t0)
    nop
    mult $v0, $v1
    lh $v1, 0xD6($t0)
    mflo $v0
    sra $a3, $v0, 16
    beq $a3, $v1, .L8002EE20
     nop
    lw $v0, 0xE0($t0)
    sh $a3, 0xD6($t0)
    ori $v0, $v0, 0x10
    bltz $a3, .L8002EE20
     sw $v0, 0xE0($t0)
    sll $v0, $a3, 1
    sh $v0, 0xD6($t0)
.L8002EE20:
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L8002EEF8
     nop
    lhu $v0, 0x88($t0)
    nop
    bne $v0, $zero, .L8002EEF8
     nop
    lhu $v0, 0x8C($t0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x8C($t0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002EEF8
     nop
    lhu $v0, 0x8A($t0)
    lw $v1, 0x1C($t0)
    sh $v0, 0x8C($t0)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002EEA0
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002EEA0
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x1C($t0)
.L8002EEA0:
    lhu $v0, 0x90($t0)
    nop
    srl $v0, $v0, 8
    mult $a0, $v0
    lw $v1, 0x1C($t0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x1C($t0)
    lh $v1, 0x0($v1)
    mflo $v0
    sll $v0, $v0, 9
    sra $a3, $v0, 16
    mult $a3, $v1
    lh $v1, 0xD8($t0)
    mflo $v0
    sra $a3, $v0, 15
    beq $a3, $v1, .L8002EEF8
     nop
    lw $v0, 0xE0($t0)
    sh $a3, 0xD8($t0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($t0)
.L8002EEF8:
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L8002EFAC
     nop
    lhu $v0, 0x9A($t0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x9A($t0)
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L8002EFAC
     nop
    lhu $v0, 0x98($t0)
    lw $v1, 0x20($t0)
    sh $v0, 0x9A($t0)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8002EF68
     nop
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L8002EF68
     nop
    lh $v0, 0x4($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x20($t0)
.L8002EF68:
    lw $v1, 0x20($t0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x20($t0)
    lhu $v0, 0x9E($t0)
    lh $v1, 0x0($v1)
    srl $v0, $v0, 8
    mult $v0, $v1
    lh $v1, 0xDA($t0)
    mflo $v0
    sra $a3, $v0, 15
    beq $a3, $v1, .L8002EFAC
     nop
    lw $v0, 0xE0($t0)
    sh $a3, 0xDA($t0)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($t0)
.L8002EFAC:
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L8002EFEC
     nop
    lhu $v0, -0x10($t0)
    lw $v1, 0x2C($t0)
    sll $v0, $v0, 17
    sra $v0, $v0, 16
    mult $v0, $v1
    lw $v0, 0xE0($t0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($t0)
    mflo $v0
    srl $a0, $v0, 7
.L8002EFEC:
    lw $v0, 0xE0($t0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8002F174
     nop
    lh $v1, 0xD8($t0)
    lui $v0, %hi(D_80062F5E)
    lhu $v0, %lo(D_80062F5E)($v0)
    addu $a0, $a0, $v1
    andi $v0, $v0, 0x7F
    mult $a0, $v0
    lui $v1, %hi(D_8009C5A8)
    lhu $v1, %lo(D_8009C5A8)($v1)
    mflo $v0
    beq $v1, $zero, .L8002F05C
     sra $a0, $v0, 7
    andi $v1, $a2, 0xFFFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C5A2)
    addiu $at, $at, %lo(D_8009C5A2)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    mflo $v0
    sra $a0, $v0, 7
.L8002F05C:
    lhu $v0, 0x60($t0)
    lh $v1, 0xDA($t0)
    srl $v0, $v0, 8
    addu $v0, $v0, $v1
    andi $a3, $v0, 0xFF
    lui $v1, %hi(music_player)
    lw $v1, %lo(music_player)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8002F094
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L8002F0E4
     sll $v1, $a3, 1
    j .L8002F154
     nop
.L8002F094:
    sll $v1, $a3, 1
    lui $at, %hi(pan_left)
    addiu $at, $at, %lo(pan_left)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 15
    sh $v0, 0x104($t0)
    lui $at, %hi(pan_right)
    addiu $at, $at, %lo(pan_right)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 15
    j .L8002F174
     sh $v0, 0x106($t0)
.L8002F0E4:
    lui $at, %hi(pan_left)
    addiu $at, $at, %lo(pan_left)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 15
    sh $v0, 0x104($t0)
    lui $at, %hi(pan_right)
    addiu $at, $at, %lo(pan_right)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $v1, 0xAA
    ori $v1, $v1, 0xAAAA
    and $v1, $a1, $v1
    mflo $v0
    sra $v0, $v0, 15
    beq $v1, $zero, .L8002F148
     sh $v0, 0x106($t0)
    nor $v0, $zero, $v0
    j .L8002F174
     sh $v0, 0x106($t0)
.L8002F148:
    lhu $v0, 0x104($t0)
    j .L8002F170
     nor $v0, $zero, $v0
.L8002F154:
    lui $v0, %hi(D_80049CC4)
    lh $v0, %lo(D_80049CC4)($v0)
    nop
    mult $a0, $v0
    mflo $v0
    srl $v0, $v0, 15
    sh $v0, 0x106($t0)
.L8002F170:
    sh $v0, 0x104($t0)
.L8002F174:
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F1E4
     nop
    lui $a3, %hi(D_80062FE6)
    lbu $a3, %lo(D_80062FE6)($a3)
    lhu $v0, -0x10($t0)
    lh $v1, 0xD6($t0)
    lh $a0, 0x36($t0)
    addu $v0, $v0, $v1
    beq $a3, $zero, .L8002F1CC
     addu $v1, $v0, $a0
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L8002F1C4
     mult $v1, $a3
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F1CC
     addu $v1, $v1, $v0
.L8002F1C4:
    mflo $v0
    sra $v1, $v0, 8
.L8002F1CC:
    lw $v0, 0xE0($t0)
    andi $v1, $v1, 0x3FFF
    sh $v1, 0xF8($t0)
    ori $v0, $v0, 0x10
    j .L8002F244
     sw $v0, 0xE0($t0)
.L8002F1E4:
    lw $v0, 0xE0($t0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8002F244
     nop
    lui $a3, %hi(D_80062FE6)
    lbu $a3, %lo(D_80062FE6)($a3)
    lh $v0, 0xD6($t0)
    lw $v1, 0x30($t0)
    lh $a0, 0x36($t0)
    addu $v0, $v0, $v1
    beq $a3, $zero, .L8002F23C
     addu $v1, $v0, $a0
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L8002F234
     mult $v1, $a3
    mflo $v0
    sra $v0, $v0, 7
    j .L8002F23C
     addu $v1, $v1, $v0
.L8002F234:
    mflo $v0
    sra $v1, $v0, 8
.L8002F23C:
    andi $v0, $v1, 0x3FFF
    sh $v0, 0xF8($t0)
.L8002F244:
    jr $ra
     nop
