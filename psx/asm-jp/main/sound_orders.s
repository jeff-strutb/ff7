# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80031A5C OrderTempo
# WHAT IT DOES: Order E8: sets the tempo.
# HOW: Two bytes, for the upper half of the tempo. A change that is going on stops.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderTempo, "ax", @progbits
.globl OrderTempo
OrderTempo:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 16
    sw $v0, 0x18($a1)
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lw $v1, 0x18($a1)
    sh $zero, 0x48($a1)
    sll $v0, $v0, 24
    or $v0, $v0, $v1
    jr $ra
     sw $v0, 0x18($a1)

# @routine main 80031AA8 OrderTempoSlide
# WHAT IT DOES: Order E9: lets the tempo slide to a new one.
# HOW: The time, then the tempo as in order E8. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderTempoSlide, "ax", @progbits
.globl OrderTempoSlide
OrderTempoSlide:
    addu $a2, $a0, $zero
    lw $v0, 0x0($a2)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a2)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80031AD4
     sh $v0, 0x48($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x48($a1)
.L80031AD4:
    lw $a0, 0x0($a2)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($a2)
    lbu $v1, 0x0($a0)
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($a2)
    lbu $v0, 0x1($a0)
    lw $a0, 0x18($a1)
    sll $v1, $v1, 16
    sll $v0, $v0, 24
    or $v1, $v1, $v0
    lui $v0, 0xFFFF
    and $a0, $a0, $v0
    lhu $v0, 0x48($a1)
    subu $v1, $v1, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L80031B24
     nop
    break 7
.L80031B24:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80031B3C
     lui $at, 0x8000
    bne $v1, $at, .L80031B3C
     nop
    break 6
.L80031B3C:
    mflo $v1
    sw $a0, 0x18($a1)
    jr $ra
     sw $v1, 0x1C($a1)

# @routine main 80031B4C OrderReverbDepth
# WHAT IT DOES: Order EA: sets the depth of the reverb.
# HOW: Two bytes, for the upper half of the depth. A change that is going on stops.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderReverbDepth, "ax", @progbits
.globl OrderReverbDepth
OrderReverbDepth:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a2, 0x0($v1)
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lbu $v1, 0x1($v1)
    lw $v0, 0x38($a1)
    sh $zero, 0x50($a1)
    sll $a2, $a2, 16
    sll $v1, $v1, 24
    or $a2, $a2, $v1
    ori $v0, $v0, 0x80
    sw $v0, 0x38($a1)
    jr $ra
     sw $a2, 0x40($a1)

# @routine main 80031B90 OrderReverbDepthSlide
# WHAT IT DOES: Order EB: lets the depth of the reverb slide to a new one.
# HOW: The time, then the depth as in order EA. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderReverbDepthSlide, "ax", @progbits
.globl OrderReverbDepthSlide
OrderReverbDepthSlide:
    addu $a2, $a0, $zero
    lw $v0, 0x0($a2)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a2)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80031BBC
     sh $v0, 0x50($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x50($a1)
.L80031BBC:
    lw $a0, 0x0($a2)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($a2)
    lbu $v1, 0x0($a0)
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($a2)
    lbu $v0, 0x1($a0)
    lw $a0, 0x40($a1)
    sll $v1, $v1, 16
    sll $v0, $v0, 24
    or $v1, $v1, $v0
    lui $v0, 0xFFFF
    and $a0, $a0, $v0
    lhu $v0, 0x50($a1)
    subu $v1, $v1, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L80031C0C
     nop
    break 7
.L80031C0C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80031C24
     lui $at, 0x8000
    bne $v1, $at, .L80031C24
     nop
    break 6
.L80031C24:
    mflo $v1
    sw $a0, 0x40($a1)
    jr $ra
     sw $v1, 0x44($a1)

# @routine main 80031C34 OrderInstrumentVolume
# WHAT IT DOES: Order A3: sets how loud the track is beside its volume.
# HOW: One byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderInstrumentVolume, "ax", @progbits
.globl OrderInstrumentVolume
OrderInstrumentVolume:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lw $v0, 0xE0($a0)
    lbu $v1, 0x0($v1)
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a0)
    jr $ra
     sw $v1, 0x2C($a0)

# @routine main 80031C5C OrderVolume
# WHAT IT DOES: Order A8: sets the volume.
# HOW: One byte. A change that is going on stops.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVolume, "ax", @progbits
.globl OrderVolume
OrderVolume:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lb $v1, 0x0($v1)
    lw $v0, 0xE0($a0)
    sh $zero, 0x5C($a0)
    ori $v0, $v0, 0x3
    sll $v1, $v1, 23
    sw $v0, 0xE0($a0)
    jr $ra
     sw $v1, 0x44($a0)

# @routine main 80031C8C OrderVolumeSlide
# WHAT IT DOES: Order A9: lets the volume slide to a new one.
# HOW: The time, then the volume. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVolumeSlide, "ax", @progbits
.globl OrderVolumeSlide
OrderVolumeSlide:
    addu $a1, $a0, $zero
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80031CB8
     sh $v0, 0x5C($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x5C($a1)
.L80031CB8:
    lw $v1, 0x0($a1)
    lw $a0, 0x44($a1)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lb $v0, 0x0($v1)
    lui $v1, 0xFFFF
    and $a0, $a0, $v1
    lhu $v1, 0x5C($a1)
    sll $v0, $v0, 23
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L80031CF0
     nop
    break 7
.L80031CF0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80031D08
     lui $at, 0x8000
    bne $v0, $at, .L80031D08
     nop
    break 6
.L80031D08:
    mflo $v0
    sw $a0, 0x44($a1)
    jr $ra
     sw $v0, 0x48($a1)

# @routine main 80031D18 OrderOverlayOn
# WHAT IT DOES: Order F4: gives the track a second voice that sounds with the first.
# HOW: Looks for the first voice the player does not use, if the track has none yet. Both voices get an
#      instrument from the script. If no voice is left, nothing happens and the script stays where it is.
#      The voices of the second music are counted from 24.
# Entry: the track, its player, its voice. Exit: the track and the player.
.section .text.OrderOverlayOn, "ax", @progbits
.globl OrderOverlayOn
OrderOverlayOn:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x38($a3)
    nop
    andi $v0, $v0, 0x100
    bne $v0, $zero, .L80031D94
     ori $a2, $zero, 0x1
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lw $v1, 0x4($a1)
    lw $v0, 0x24($a1)
    lw $a0, 0x28($a1)
    or $v1, $v1, $v0
    lui $v0, %hi(second_music_runs)
    lw $v0, %lo(second_music_runs)($v0)
    or $v1, $v1, $a0
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x18
    and $v0, $v1, $a2
.L80031D74:
    beq $v0, $zero, .L80031DB4
     lui $v0, 0xFF
    sll $a2, $a2, 1
    and $v0, $a2, $t0
    beq $v0, $zero, .L80031E2C
     addiu $s0, $s0, 0x1
    j .L80031D74
     and $v0, $v1, $a2
.L80031D94:
    lw $v1, 0x24($a3)
    lhu $s0, 0x24($a3)
    sltiu $v0, $v1, 0x18
    bne $v0, $zero, .L80031DAC
     ori $v0, $zero, 0x1
    addiu $v1, $v1, -0x18
.L80031DAC:
    sllv $a2, $v0, $v1
    lui $v0, 0xFF
.L80031DB4:
    ori $v0, $v0, 0xFFFF
    and $v0, $a2, $v0
    beq $v0, $zero, .L80031E2C
     addu $a0, $a3, $zero
    lw $v0, 0x24($a1)
    nop
    or $v0, $a2, $v0
    sw $v0, 0x24($a1)
    lw $v0, 0x38($a0)
    lw $v1, 0x0($a0)
    andi $s0, $s0, 0xFFFF
    sw $s0, 0x24($a0)
    ori $v0, $v0, 0x100
    sw $v0, 0x38($a0)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a1, 0x0($v1)
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lbu $s1, 0x1($v1)
    jal TrackSetInstrument
     nop
    sll $a0, $s0, 5
    addu $a0, $a0, $s0
    sll $a0, $a0, 3
    lui $v0, %hi(sound_tracks)
    addiu $v0, $v0, %lo(sound_tracks)
    addu $a0, $a0, $v0
    jal TrackSetInstrument
     addu $a1, $s1, $zero
.L80031E2C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80031E44 OrderOverlayOff
# WHAT IT DOES: Order F5: takes the second voice away.
# HOW: The voice is free for other tracks again.
# Entry: the track, its player, its voice. Exit: the track and the player.
.section .text.OrderOverlayOff, "ax", @progbits
.globl OrderOverlayOff
OrderOverlayOff:
    lui $v0, %hi(second_music_runs)
    lw $v0, %lo(second_music_runs)($v0)
    lhu $v1, 0x24($a0)
    beq $v0, $zero, .L80031E5C
     nop
    addiu $v1, $v1, -0x18
.L80031E5C:
    lw $a2, 0x38($a0)
    nop
    andi $v0, $a2, 0x100
    beq $v0, $zero, .L80031E90
     addiu $v0, $zero, -0x101
    and $v0, $a2, $v0
    sw $v0, 0x38($a0)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lw $v1, 0x24($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x24($a1)
.L80031E90:
    jr $ra
     nop

# @routine main 80031E98 OrderBalance
# WHAT IT DOES: Order F6: sets how the volume is shared with the second voice.
# HOW: One byte: 0 all for the first voice. A change that is going on stops.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderBalance, "ax", @progbits
.globl OrderBalance
OrderBalance:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lw $v1, 0x38($a0)
    sh $zero, 0x5E($a0)
    sll $v0, $v0, 8
    andi $v1, $v1, 0x100
    beq $v1, $zero, .L80031ED4
     sh $v0, 0xC6($a0)
    lw $v0, 0xE0($a0)
    nop
    ori $v0, $v0, 0x3
    sw $v0, 0xE0($a0)
.L80031ED4:
    jr $ra
     nop

# @routine main 80031EDC OrderBalanceSlide
# WHAT IT DOES: Order F7: lets the share of the second voice slide to a new one.
# HOW: The time, then the share. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderBalanceSlide, "ax", @progbits
.globl OrderBalanceSlide
OrderBalanceSlide:
    addu $a2, $a0, $zero
    lw $v0, 0x0($a2)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a2)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80031F08
     sh $v0, 0x5E($a2)
    ori $v0, $zero, 0x100
    sh $v0, 0x5E($a2)
.L80031F08:
    lw $v1, 0x0($a2)
    lhu $a1, 0xC6($a2)
    lhu $a0, 0x5E($a2)
    addiu $v0, $v1, 0x1
    andi $a1, $a1, 0xFF00
    sw $v0, 0x0($a2)
    lbu $v0, 0x0($v1)
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L80031F44
     nop
    break 7
.L80031F44:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L80031F5C
     lui $at, 0x8000
    bne $v0, $at, .L80031F5C
     nop
    break 6
.L80031F5C:
    mflo $v0
    sh $a1, 0xC6($a2)
    jr $ra
     sh $v0, 0xC8($a2)

# @routine main 80031F6C OrderPan
# WHAT IT DOES: Order AA: sets the pan.
# HOW: One byte. A change that is going on stops.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPan, "ax", @progbits
.globl OrderPan
OrderPan:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v1, 0x0($v1)
    lw $v0, 0xE0($a0)
    sh $zero, 0x62($a0)
    ori $v0, $v0, 0x3
    sll $v1, $v1, 8
    sw $v0, 0xE0($a0)
    jr $ra
     sh $v1, 0x60($a0)

# @routine main 80031F9C OrderPanSlide
# WHAT IT DOES: Order AB: lets the pan slide to a new one.
# HOW: The time, then the pan. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPanSlide, "ax", @progbits
.globl OrderPanSlide
OrderPanSlide:
    addu $a1, $a0, $zero
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80031FC8
     sh $v0, 0x62($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x62($a1)
.L80031FC8:
    lw $v1, 0x0($a1)
    lhu $a0, 0x60($a1)
    addiu $v0, $v1, 0x1
    andi $a0, $a0, 0xFF00
    sw $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    lhu $v1, 0x62($a1)
    sll $v0, $v0, 8
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L80031FFC
     nop
    break 7
.L80031FFC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80032014
     lui $at, 0x8000
    bne $v0, $at, .L80032014
     nop
    break 6
.L80032014:
    mflo $v0
    sh $a0, 0x60($a1)
    jr $ra
     sh $v0, 0xCA($a1)

# @routine main 80032024 OrderOctave
# WHAT IT DOES: Order A5: sets the octave.
# HOW: One byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderOctave, "ax", @progbits
.globl OrderOctave
OrderOctave:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    jr $ra
     sh $v0, 0x66($a0)

# @routine main 80032040 OrderOctaveUp
# WHAT IT DOES: Order A6: one octave up.
# HOW: Goes round after 15.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderOctaveUp, "ax", @progbits
.globl OrderOctaveUp
OrderOctaveUp:
    lhu $v0, 0x66($a0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    jr $ra
     sh $v0, 0x66($a0)

# @routine main 80032058 OrderOctaveDown
# WHAT IT DOES: Order A7: one octave down.
# HOW: Goes round below 0.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderOctaveDown, "ax", @progbits
.globl OrderOctaveDown
OrderOctaveDown:
    lhu $v0, 0x66($a0)
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xF
    jr $ra
     sh $v0, 0x66($a0)

# @routine main 80032070 OrderInstrument
# WHAT IT DOES: Order A1: gives the track an instrument.
# HOW: Takes a second voice away first. The pitch goes over from the old instrument to the new one, but not
#      if an effect has the voice at the moment. A track with two voices that take turns keeps its release.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderInstrument, "ax", @progbits
.globl OrderInstrument
OrderInstrument:
    addiu $sp, $sp, -0x18
    addu $a3, $a0, $zero
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a3)
    lhu $a0, 0x24($a3)
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a3)
    lui $v1, %hi(second_music_runs)
    lw $v1, %lo(second_music_runs)($v1)
    lbu $t0, 0x0($v0)
    beq $v1, $zero, .L800320A4
     nop
    addiu $a0, $a0, -0x18
.L800320A4:
    lw $v0, 0x38($a3)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800320DC
     ori $v0, $zero, 0x1
    sllv $v0, $v0, $a0
    lw $v1, 0x24($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x24($a1)
    lw $v0, 0x38($a3)
    addiu $v1, $zero, -0x101
    and $v0, $v0, $v1
    sw $v0, 0x38($a3)
.L800320DC:
    lhu $v0, 0x54($a3)
    nop
    bne $v0, $zero, .L80032108
     nop
    lw $v0, 0xC($a1)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    and $v0, $a2, $v0
    and $v0, $v0, $v1
    bne $v0, $zero, .L80032174
     nop
.L80032108:
    lw $v0, 0xE0($a3)
    lw $v1, 0x30($a3)
    ori $v0, $v0, 0x10
    sw $v0, 0xE0($a3)
    sll $v0, $t0, 6
    lui $at, %hi(D_80075D9C)
    addiu $at, $at, %lo(D_80075D9C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $v1, 0x58($a3)
    nop
    sll $v1, $v1, 6
    mflo $v0
    lui $at, %hi(D_80075D9C)
    addiu $at, $at, %lo(D_80075D9C)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    nop
    divu $zero, $v0, $v1
    bne $v1, $zero, .L80032168
     nop
    break 7
.L80032168:
    mflo $v0
    nop
    sw $v0, 0x30($a3)
.L80032174:
    lw $v0, 0x38($a3)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L80032204
     sll $v1, $t0, 6
    lui $v0, %hi(instrument_table)
    addiu $v0, $v0, %lo(instrument_table)
    addu $v1, $v1, $v0
    sh $t0, 0x58($a3)
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0xE4($a3)
    lw $v0, 0x4($v1)
    nop
    sw $v0, 0xE8($a3)
    lbu $v0, 0x8($v1)
    nop
    sh $v0, 0xFA($a3)
    lbu $v0, 0x9($v1)
    nop
    sh $v0, 0xFC($a3)
    lbu $v0, 0xA($v1)
    nop
    sh $v0, 0xFE($a3)
    lbu $v0, 0xB($v1)
    lui $a0, 0x1
    sh $v0, 0x100($a3)
    lbu $v0, 0xD($v1)
    ori $a0, $a0, 0xBB80
    sw $v0, 0xEC($a3)
    lw $v0, 0xE0($a3)
    lbu $v1, 0xE($v1)
    or $v0, $v0, $a0
    sw $v0, 0xE0($a3)
    j .L80032210
     sw $v1, 0xF0($a3)
.L80032204:
    addu $a0, $a3, $zero
    jal TrackSetInstrument
     addu $a1, $t0, $zero
.L80032210:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032220 OrderInstrumentStreamed
# WHAT IT DOES: Order F2: gives the track an instrument whose sound lies at the end of the sound memory.
# HOW: As order A1, but the sound starts at 76FE0 and not where the instrument says.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderInstrumentStreamed, "ax", @progbits
.globl OrderInstrumentStreamed
OrderInstrumentStreamed:
    addu $a3, $a0, $zero
    lw $v1, 0x0($a3)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a3)
    lui $v0, %hi(instrument_table)
    addiu $v0, $v0, %lo(instrument_table)
    lbu $t1, 0x0($v1)
    lhu $v1, 0x54($a3)
    sll $a0, $t1, 6
    bne $v1, $zero, .L8003226C
     addu $t0, $a0, $v0
    lw $v0, 0xC($a1)
    lui $v1, %hi(effect_player)
    lw $v1, %lo(effect_player)($v1)
    and $v0, $a2, $v0
    and $v0, $v0, $v1
    bne $v0, $zero, .L800322CC
     lui $v0, 0x7
.L8003226C:
    lw $v0, 0xE0($a3)
    lw $v1, 0x30($a3)
    ori $v0, $v0, 0x10
    sw $v0, 0xE0($a3)
    lw $v0, 0x10($t0)
    nop
    mult $v1, $v0
    lhu $v1, 0x58($a3)
    nop
    sll $v1, $v1, 6
    mflo $v0
    lui $at, %hi(D_80075D9C)
    addiu $at, $at, %lo(D_80075D9C)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    nop
    divu $zero, $v0, $v1
    bne $v1, $zero, .L800322BC
     nop
    break 7
.L800322BC:
    mflo $v0
    nop
    sw $v0, 0x30($a3)
    lui $v0, 0x7
.L800322CC:
    ori $v0, $v0, 0x6FE0
    sh $t1, 0x58($a3)
    sw $v0, 0xE4($a3)
    lw $v0, 0x4($t0)
    nop
    sw $v0, 0xE8($a3)
    lbu $v0, 0x8($t0)
    nop
    sh $v0, 0xFA($a3)
    lbu $v0, 0x9($t0)
    nop
    sh $v0, 0xFC($a3)
    lbu $v0, 0xA($t0)
    nop
    sh $v0, 0xFE($a3)
    lbu $v0, 0xB($t0)
    nop
    sh $v0, 0x100($a3)
    lbu $v0, 0xD($t0)
    nop
    sw $v0, 0xEC($a3)
    lw $v0, 0x38($a3)
    lbu $v1, 0xE($t0)
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L8003234C
     sw $v1, 0xF0($a3)
    lui $v1, 0x1
    lw $v0, 0xE0($a3)
    ori $v1, $v1, 0xBB80
    or $v0, $v0, $v1
    j .L80032370
     sw $v0, 0xE0($a3)
.L8003234C:
    lui $a0, 0x1
    lbu $v0, 0xC($t0)
    ori $a0, $a0, 0xFF80
    sh $v0, 0x102($a3)
    lw $v0, 0xE0($a3)
    lbu $v1, 0xF($t0)
    or $v0, $v0, $a0
    sw $v0, 0xE0($a3)
    sw $v1, 0xF4($a3)
.L80032370:
    jr $ra
     nop

# @routine main 80032378 OrderEnvelopeReset
# WHAT IT DOES: Order B3: gives the voice back the envelope of its instrument.
# HOW: A second voice gets the same.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderEnvelopeReset, "ax", @progbits
.globl OrderEnvelopeReset
OrderEnvelopeReset:
    addu $a1, $a0, $zero
    lhu $v0, 0x58($a1)
    lui $v1, %hi(instrument_table)
    addiu $v1, $v1, %lo(instrument_table)
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    lbu $v1, 0x8($v0)
    nop
    sh $v1, 0xFA($a1)
    lbu $v1, 0x9($v0)
    nop
    sh $v1, 0xFC($a1)
    lbu $v1, 0xA($v0)
    nop
    sh $v1, 0xFE($a1)
    lbu $v1, 0xB($v0)
    nop
    sh $v1, 0x100($a1)
    lbu $v1, 0xC($v0)
    nop
    sh $v1, 0x102($a1)
    lbu $v1, 0xD($v0)
    nop
    sw $v1, 0xEC($a1)
    lbu $v1, 0xE($v0)
    nop
    sw $v1, 0xF0($a1)
    lbu $a0, 0xF($v0)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0xFF00
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L8003247C
     sw $a0, 0xF4($a1)
    lw $v1, 0x24($a1)
    lhu $a0, 0xFA($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(sound_tracks)
    addiu $v1, $v1, %lo(sound_tracks)
    addu $v0, $v0, $v1
    sh $a0, 0xFA($v0)
    lhu $v1, 0xFC($a1)
    nop
    sh $v1, 0xFC($v0)
    lhu $v1, 0xFE($a1)
    nop
    sh $v1, 0xFE($v0)
    lhu $v1, 0x100($a1)
    nop
    sh $v1, 0x100($v0)
    lhu $v1, 0x102($a1)
    nop
    sh $v1, 0x102($v0)
    lw $v1, 0xEC($a1)
    nop
    sw $v1, 0xEC($v0)
    lw $v1, 0xF0($a1)
    nop
    sw $v1, 0xF0($v0)
    lw $v1, 0xF4($a1)
    nop
    sw $v1, 0xF4($v0)
.L8003247C:
    jr $ra
     nop

# @routine main 80032484 OrderTranspose
# WHAT IT DOES: Order C0: sets by how many half tones the notes are moved.
# HOW: One signed byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTranspose, "ax", @progbits
.globl OrderTranspose
OrderTranspose:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    jr $ra
     sh $v0, 0xCC($a0)

# @routine main 800324AC OrderTransposeAdd
# WHAT IT DOES: Order C1: adds to the half tones the notes are moved by.
# HOW: One signed byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTransposeAdd, "ax", @progbits
.globl OrderTransposeAdd
OrderTransposeAdd:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lhu $v1, 0xCC($a0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v0, $v0, $v1
    jr $ra
     sh $v0, 0xCC($a0)

# @routine main 800324D8 OrderPitchSlide
# WHAT IT DOES: Order A4: lets the pitch slide by some half tones from the next note on.
# HOW: The time, then a signed byte. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPitchSlide, "ax", @progbits
.globl OrderPitchSlide
OrderPitchSlide:
    lw $v0, 0x0($a0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a0)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80032500
     sh $v0, 0x68($a0)
    ori $v0, $zero, 0x100
    sh $v0, 0x68($a0)
.L80032500:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    jr $ra
     sh $v0, 0xD2($a0)

# @routine main 80032528 OrderPortamentoOn
# WHAT IT DOES: Order DA: from now on each note slides to the next.
# HOW: One byte, the time of a slide. A time of 0 means 256 ticks. The notes are joined too.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPortamentoOn, "ax", @progbits
.globl OrderPortamentoOn
OrderPortamentoOn:
    lw $v0, 0x0($a0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a0)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80032550
     sh $v0, 0x6C($a0)
    ori $v0, $zero, 0x100
    sh $v0, 0x6C($a0)
.L80032550:
    ori $v0, $zero, 0x1
    sh $zero, 0xD4($a0)
    sh $zero, 0x6A($a0)
    jr $ra
     sh $v0, 0x6E($a0)

# @routine main 80032564 OrderPortamentoOff
# WHAT IT DOES: Order DB: ends the sliding from note to note.
# HOW: The joining of the notes stays.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPortamentoOff, "ax", @progbits
.globl OrderPortamentoOff
OrderPortamentoOff:
    jr $ra
     sh $zero, 0x6C($a0)

# @routine main 8003256C OrderFineTune
# WHAT IT DOES: Order D8: sets the fine tuning.
# HOW: One signed byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderFineTune, "ax", @progbits
.globl OrderFineTune
OrderFineTune:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    jr $ra
     sh $v0, 0xCE($a0)

# @routine main 80032594 OrderFineTuneAdd
# WHAT IT DOES: Order D9: adds to the fine tuning.
# HOW: One signed byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderFineTuneAdd, "ax", @progbits
.globl OrderFineTuneAdd
OrderFineTuneAdd:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lhu $v1, 0xCE($a0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v0, $v0, $v1
    jr $ra
     sh $v0, 0xCE($a0)
