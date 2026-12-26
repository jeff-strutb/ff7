# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800331D0 OrderLoopStart
# WHAT IT DOES: Order C8: a loop begins here.
# HOW: Loops can lie in one another, four deep.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderLoopStart, "ax", @progbits
.globl OrderLoopStart
OrderLoopStart:
    lhu $v0, 0xB8($a0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    sh $v0, 0xB8($a0)
    lhu $v0, 0xB8($a0)
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $v1, 0x4($v0)
    lhu $v0, 0xB8($a0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    jr $ra
     sh $zero, 0xBA($v0)

# @routine main 80033210 OrderLoopEnd
# WHAT IT DOES: Order C9: goes back to the start of the loop until it has run often enough.
# HOW: One byte, how often. A 0 means 256 times.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderLoopEnd, "ax", @progbits
.globl OrderLoopEnd
OrderLoopEnd:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a1, 0x0($v1)
    nop
    bne $a1, $zero, .L80033234
     nop
    ori $a1, $zero, 0x100
.L80033234:
    lhu $v1, 0xB8($a0)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    lhu $v0, 0xBA($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xBA($v1)
    andi $v0, $v0, 0xFFFF
    beq $v0, $a1, .L8003327C
     ori $v1, $zero, 0xFFFF
    lhu $v0, 0xB8($a0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x4($v0)
    j .L80033290
     sw $v0, 0x0($a0)
.L8003327C:
    lhu $v0, 0xB8($a0)
    nop
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3
    sh $v0, 0xB8($a0)
.L80033290:
    jr $ra
     nop

# @routine main 80033298 OrderLoopJump
# WHAT IT DOES: Order F0: goes elsewhere in one round of a loop.
# HOW: The number of the round, 0 for 256, then how far to go. In other rounds the distance is skipped.
#      The loop goes on.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderLoopJump, "ax", @progbits
.globl OrderLoopJump
OrderLoopJump:
    addu $a2, $a0, $zero
    lw $a1, 0x0($a2)
    nop
    addiu $v0, $a1, 0x1
    sw $v0, 0x0($a2)
    lbu $v1, 0x0($a1)
    nop
    bne $v1, $zero, .L800332C0
     nop
    ori $v1, $zero, 0x100
.L800332C0:
    lhu $v0, 0xB8($a2)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    lhu $v0, 0xBA($v0)
    nop
    addiu $v0, $v0, 0x1
    beq $v0, $v1, .L800332EC
     addiu $v0, $a1, 0x3
    j .L80033320
     sw $v0, 0x0($a2)
.L800332EC:
    addiu $v0, $a1, 0x2
    sw $v0, 0x0($a2)
    lbu $v1, 0x1($a1)
    addiu $a0, $a1, 0x3
    sw $a0, 0x0($a2)
    lbu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addu $v1, $v1, $a0
    sw $v1, 0x0($a2)
.L80033320:
    jr $ra
     nop

# @routine main 80033328 OrderLoopLeave
# WHAT IT DOES: Order F1: leaves a loop in one of its rounds.
# HOW: As order F0, but the loop is over.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderLoopLeave, "ax", @progbits
.globl OrderLoopLeave
OrderLoopLeave:
    addu $a2, $a0, $zero
    lw $a1, 0x0($a2)
    nop
    addiu $v0, $a1, 0x1
    sw $v0, 0x0($a2)
    lbu $v1, 0x0($a1)
    nop
    bne $v1, $zero, .L80033350
     nop
    ori $v1, $zero, 0x100
.L80033350:
    lhu $v0, 0xB8($a2)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    lhu $v0, 0xBA($v0)
    nop
    addiu $v0, $v0, 0x1
    beq $v0, $v1, .L8003337C
     addiu $v0, $a1, 0x3
    j .L800333C4
     sw $v0, 0x0($a2)
.L8003337C:
    addiu $v0, $a1, 0x2
    sw $v0, 0x0($a2)
    lbu $v1, 0x1($a1)
    addiu $a0, $a1, 0x3
    sw $a0, 0x0($a2)
    lbu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $v0, 0xB8($a2)
    addu $v1, $v1, $a0
    sw $v1, 0x0($a2)
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3
    sh $v0, 0xB8($a2)
.L800333C4:
    jr $ra
     nop

# @routine main 800333CC OrderLoopForever
# WHAT IT DOES: Order CA: goes back to the start of the loop, for ever.
# HOW: Counts the rounds for the orders F0 and F1.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderLoopForever, "ax", @progbits
.globl OrderLoopForever
OrderLoopForever:
    lhu $v1, 0xB8($a0)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    lhu $v0, 0xBA($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xBA($v1)
    lhu $v0, 0xB8($a0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x4($v0)
    jr $ra
     sw $v0, 0x0($a0)

# @routine main 80033408 OrderNextLength
# WHAT IT DOES: Order A2: gives the next note its length.
# HOW: One byte, for the length and for the time until the key goes up.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderNextLength, "ax", @progbits
.globl OrderNextLength
OrderNextLength:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v1, 0x0($v1)
    sh $zero, 0xC4($a0)
    sll $v0, $v1, 8
    or $v0, $v1, $v0
    sh $v0, 0x56($a0)
    jr $ra
     sh $v1, 0xC2($a0)

# @routine main 80033434 OrderFixedLength
# WHAT IT DOES: Order DC: gives all notes one length from now on.
# HOW: One signed byte that is added to the last length, within 1 and 255. A 0 gives the notes their own
#      lengths back.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderFixedLength, "ax", @progbits
.globl OrderFixedLength
OrderFixedLength:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 24
    sra $v1, $v0, 24
    beq $v1, $zero, .L80033490
     nop
    lhu $v0, 0xC2($a0)
    nop
    addu $v0, $v1, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bgtz $v0, .L80033484
     slti $v0, $v0, 0x100
    j .L80033490
     ori $v1, $zero, 0x1
.L80033484:
    bne $v0, $zero, .L80033490
     nop
    ori $v1, $zero, 0xFF
.L80033490:
    jr $ra
     sh $v1, 0xC4($a0)

# @routine main 80033498 OrderDrumsOn
# WHAT IT DOES: Order EC: the notes are drums from now on.
# HOW: Two bytes, how far away the set of drums is.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderDrumsOn, "ax", @progbits
.globl OrderDrumsOn
OrderDrumsOn:
    lw $a1, 0x0($a0)
    nop
    addiu $v0, $a1, 0x1
    sw $v0, 0x0($a0)
    lbu $v1, 0x0($a1)
    lw $v0, 0x38($a0)
    addiu $a2, $a1, 0x2
    sw $a2, 0x0($a0)
    lbu $a1, 0x1($a1)
    ori $v0, $v0, 0x8
    sll $a1, $a1, 8
    or $v1, $v1, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addu $v1, $v1, $a2
    sw $v0, 0x38($a0)
    jr $ra
     sw $v1, 0x14($a0)

# @routine main 800334E0 OrderDrumsOff
# WHAT IT DOES: Order ED: the notes are notes again and no drums.
# HOW: Takes the mark off the track.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderDrumsOff, "ax", @progbits
.globl OrderDrumsOff
OrderDrumsOff:
    lw $v0, 0x38($a0)
    addiu $v1, $zero, -0x9
    and $v0, $v0, $v1
    jr $ra
     sw $v0, 0x38($a0)

# @routine main 800334F4 OrderBeat
# WHAT IT DOES: Order FD: sets the beat.
# HOW: Two bytes: ticks in a beat, beats in a measure. The count starts afresh.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderBeat, "ax", @progbits
.globl OrderBeat
OrderBeat:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sh $v0, 0x5A($a1)
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    sh $zero, 0x5C($a1)
    sh $zero, 0x58($a1)
    jr $ra
     sh $v0, 0x56($a1)

# @routine main 80033534 OrderMeasure
# WHAT IT DOES: Order FE: sets the number of the measure.
# HOW: Two bytes, the low one first.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderMeasure, "ax", @progbits
.globl OrderMeasure
OrderMeasure:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sh $v0, 0x5E($a1)
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lhu $v1, 0x5E($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    jr $ra
     sh $v1, 0x5E($a1)

# @routine main 80033578 OrderMusicPause
# WHAT IT DOES: Order F3: has the driver halt the music at the end of the tick.
# HOW: Only sets the mark.
# Entry: the track, its player, its voice. Exit: the player.
.section .text.OrderMusicPause, "ax", @progbits
.globl OrderMusicPause
OrderMusicPause:
    ori $v0, $zero, 0x1
    jr $ra
     sh $v0, 0x54($a1)

# @routine main 80033584 OrderDecayAndSustain
# WHAT IT DOES: Order B0: sets how the sound falls and its lasting level.
# HOW: The orders AE and AF one after the other.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderDecayAndSustain, "ax", @progbits
.globl OrderDecayAndSustain
OrderDecayAndSustain:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal OrderDecayRate
     addu $s2, $a2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal OrderSustainLevel
     addu $a2, $s2, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800335D4 OrderNoiseOnTimed
# WHAT IT DOES: Order CE: the voice gives noise for some ticks.
# HOW: One byte, the ticks. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track and the sound chip.
.section .text.OrderNoiseOnTimed, "ax", @progbits
.globl OrderNoiseOnTimed
OrderNoiseOnTimed:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L80033600
     addiu $v0, $v0, 0x1
    ori $v0, $zero, 0x101
.L80033600:
    jal OrderNoiseOn
     sh $v0, 0xA4($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80033618 OrderNoiseSwitchTimed
# WHAT IT DOES: Order CF: turns the noise of the voice over after some ticks: on if it is off, off if it is on.
# HOW: One byte, the ticks. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderNoiseSwitchTimed, "ax", @progbits
.globl OrderNoiseSwitchTimed
OrderNoiseSwitchTimed:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L8003363C
     addiu $v0, $v0, 0x1
    ori $v0, $zero, 0x101
.L8003363C:
    jr $ra
     sh $v0, 0xA4($a0)

# @routine main 80033644 OrderModulationOnTimed
# WHAT IT DOES: Order D2: the pitch follows the voice before for some ticks.
# HOW: One byte, the ticks. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track and the sound chip.
.section .text.OrderModulationOnTimed, "ax", @progbits
.globl OrderModulationOnTimed
OrderModulationOnTimed:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L80033670
     addiu $v0, $v0, 0x1
    ori $v0, $zero, 0x101
.L80033670:
    jal OrderModulationOn
     sh $v0, 0xA6($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80033688 OrderModulationSwitchTimed
# WHAT IT DOES: Order D3: after some ticks the pitch begins to follow the voice before, or ends it.
# HOW: One byte, the ticks. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderModulationSwitchTimed, "ax", @progbits
.globl OrderModulationSwitchTimed
OrderModulationSwitchTimed:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800336AC
     addiu $v0, $v0, 0x1
    ori $v0, $zero, 0x101
.L800336AC:
    jr $ra
     sh $v0, 0xA6($a0)

# @routine main 800336B4 OrderEffectsOff
# WHAT IT DOES: Order CB: takes everything off a voice.
# HOW: Vibrato, tremolo, swing, drums, noise, reverb, the pitch of the voice before and the joining of
#      notes.
# Entry: the track, its player, its voice. Exit: the track and the sound chip.
.section .text.OrderEffectsOff, "ax", @progbits
.globl OrderEffectsOff
OrderEffectsOff:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x1C($sp)
    lw $v0, 0x38($s0)
    addiu $v1, $zero, -0x38
    and $v0, $v0, $v1
    jal OrderNoiseOff
     sw $v0, 0x38($s0)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal OrderModulationOff
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal OrderReverbOff
     addu $a2, $s2, $zero
    lhu $v0, 0x6E($s0)
    nop
    andi $v0, $v0, 0xFFFA
    sh $v0, 0x6E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80033734 OrderPitchFromLastOn
# WHAT IT DOES: Order D4: the voice before moves this one's pitch.
# HOW: The driver does it, not the sound chip.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPitchFromLastOn, "ax", @progbits
.globl OrderPitchFromLastOn
OrderPitchFromLastOn:
    lw $v0, 0x38($a0)
    nop
    ori $v0, $v0, 0x10
    jr $ra
     sw $v0, 0x38($a0)

# @routine main 80033748 OrderPitchFromLastOff
# WHAT IT DOES: Order D5: the voice before moves this one's pitch no more.
# HOW: The driver does it, not the sound chip.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPitchFromLastOff, "ax", @progbits
.globl OrderPitchFromLastOff
OrderPitchFromLastOff:
    lw $v0, 0x38($a0)
    addiu $v1, $zero, -0x11
    and $v0, $v0, $v1
    jr $ra
     sw $v0, 0x38($a0)

# @routine main 8003375C OrderVolumeFromLastOn
# WHAT IT DOES: Order D6: the voice before moves this one's volume.
# HOW: The driver does it, not the sound chip.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVolumeFromLastOn, "ax", @progbits
.globl OrderVolumeFromLastOn
OrderVolumeFromLastOn:
    lw $v0, 0x38($a0)
    nop
    ori $v0, $v0, 0x20
    jr $ra
     sw $v0, 0x38($a0)

# @routine main 80033770 OrderVolumeFromLastOff
# WHAT IT DOES: Order D7: the voice before moves this one's volume no more.
# HOW: The driver does it, not the sound chip.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVolumeFromLastOff, "ax", @progbits
.globl OrderVolumeFromLastOff
OrderVolumeFromLastOff:
    lw $v0, 0x38($a0)
    addiu $v1, $zero, -0x21
    and $v0, $v0, $v1
    jr $ra
     sw $v0, 0x38($a0)

# @routine main 80033784 OrderJump
# WHAT IT DOES: Order EE: goes to another place in the script.
# HOW: Two bytes, how far.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderJump, "ax", @progbits
.globl OrderJump
OrderJump:
    lw $a1, 0x0($a0)
    nop
    addiu $v0, $a1, 0x1
    sw $v0, 0x0($a0)
    lbu $v1, 0x0($a1)
    addiu $a2, $a1, 0x2
    sw $a2, 0x0($a0)
    lbu $v0, 0x1($a1)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addu $v1, $v1, $a2
    jr $ra
     sw $v1, 0x0($a0)

# @routine main 800337C4 OrderJumpOnCondition
# WHAT IT DOES: Order EF: goes to another place in the script if the game has asked for it.
# HOW: A command sets a number, and it must be as high as the byte in front of the distance. The byte is
#      kept as the part that plays.
# Entry: the track, its player, its voice. Exit: the track and the player.
.section .text.OrderJumpOnCondition, "ax", @progbits
.globl OrderJumpOnCondition
OrderJumpOnCondition:
    addu $a2, $a0, $zero
    lw $a3, 0x0($a2)
    nop
    addiu $v0, $a3, 0x1
    sw $v0, 0x0($a2)
    lhu $v0, 0x4E($a1)
    lbu $t0, 0x0($a3)
    beq $v0, $zero, .L80033828
     slt $v0, $v0, $t0
    bne $v0, $zero, .L80033828
     addiu $v0, $a3, 0x2
    sw $v0, 0x0($a2)
    lbu $v1, 0x1($a3)
    addiu $a0, $a3, 0x3
    sw $a0, 0x0($a2)
    lbu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addu $v1, $v1, $a0
    sw $v1, 0x0($a2)
    j .L80033838
     sh $t0, 0x4C($a1)
.L80033828:
    lw $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x2
    sw $v0, 0x0($a2)
.L80033838:
    jr $ra
     nop

# @routine main 80033840 OrderEnd
# WHAT IT DOES: Order A0: ends a track.
# HOW: Takes its voice, and its second voices, out of the player. When the last track of the music ends, no
#      song plays. When an effect ends, its voice goes back to the music with everything written anew.
# Entry: the track, its player, its voice. Exit: the player and the sound chip.
.section .text.OrderEnd, "ax", @progbits
.globl OrderEnd
OrderEnd:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    sw $ra, 0x10($sp)
    lhu $v0, 0x54($t0)
    nop
    bne $v0, $zero, .L80033914
     lui $v0, 0xFF
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x4($a1)
    xor $a3, $a2, $v1
    and $v0, $a3, $v0
    bne $v0, $zero, .L8003387C
     sw $v0, 0x4($a1)
    sh $zero, 0x4A($a1)
.L8003387C:
    lw $v0, 0x2C($a1)
    lw $v1, 0x34($a1)
    and $v0, $a3, $v0
    sw $v0, 0x2C($a1)
    lw $v0, 0x30($a1)
    and $v1, $a3, $v1
    sw $v1, 0x34($a1)
    and $v0, $a3, $v0
    sw $v0, 0x30($a1)
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800338E0
     nop
    lui $v0, %hi(second_music_runs)
    lw $v0, %lo(second_music_runs)($v0)
    lhu $v1, 0x24($t0)
    beq $v0, $zero, .L800338CC
     ori $v0, $zero, 0x1
    addiu $v1, $v1, -0x18
.L800338CC:
    sllv $v0, $v0, $v1
    lw $v1, 0x24($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x24($a1)
.L800338E0:
    lw $v0, 0x38($t0)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L800339D8
     ori $v1, $zero, 0x1
    lw $v0, 0x28($t0)
    nop
    sllv $v1, $v1, $v0
    lw $v0, 0x28($a1)
    nor $v1, $zero, $v1
    and $v1, $v1, $v0
    j .L800339D8
     sw $v1, 0x28($a1)
.L80033914:
    xor $a3, $a2, $v0
    lui $a0, %hi(effect_player)
    addiu $a0, $a0, %lo(effect_player)
    lw $v0, 0x0($a0)
    lui $v1, %hi(D_80099640)
    lw $v1, %lo(D_80099640)($v1)
    and $v0, $a3, $v0
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_80099644)
    lw $v0, %lo(D_80099644)($v0)
    and $v1, $a3, $v1
    lui $at, %hi(D_80099640)
    sw $v1, %lo(D_80099640)($at)
    lui $v1, %hi(D_80099648)
    lw $v1, %lo(D_80099648)($v1)
    and $v0, $a3, $v0
    lui $at, %hi(D_80099644)
    sw $v0, %lo(D_80099644)($at)
    lui $v0, %hi(D_8009975C)
    lw $v0, %lo(D_8009975C)($v0)
    and $v1, $a3, $v1
    lui $at, %hi(D_80099648)
    sw $v1, %lo(D_80099648)($at)
    nor $v1, $zero, $a2
    and $v0, $v1, $v0
    lui $at, %hi(D_8009975C)
    sw $v0, %lo(D_8009975C)($at)
    lui $v0, %hi(D_80099760)
    lw $v0, %lo(D_80099760)($v0)
    lui $a0, %hi(D_80099764)
    lw $a0, %lo(D_80099764)($a0)
    and $v0, $v1, $v0
    and $v1, $v1, $a0
    lui $at, %hi(D_80099760)
    sw $v0, %lo(D_80099760)($at)
    lui $at, %hi(D_80099764)
    sw $v1, %lo(D_80099764)($at)
    lw $v1, 0x28($t0)
    lui $a0, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(sound_tracks)
    addiu $v1, $v1, %lo(sound_tracks)
    addu $v0, $v0, $v1
    lw $v1, 0xE0($v0)
    ori $a0, $a0, 0xFF80
    or $v1, $v1, $a0
    sw $v1, 0xE0($v0)
.L800339D8:
    sw $zero, 0x38($t0)
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
    jal VoicesNoiseWrite
     nop
    jal VoicesReverbWrite
     nop
    jal VoicesModulationWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
