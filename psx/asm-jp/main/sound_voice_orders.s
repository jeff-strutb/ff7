# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80032A68 OrderNoiseOn
# WHAT IT DOES: Order C4: the voice gives noise.
# HOW: The set belongs to the player, the effects have their own.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderNoiseOn, "ax", @progbits
.globl OrderNoiseOn
OrderNoiseOn:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x54($a0)
    nop
    bne $v0, $zero, .L80032A94
     nop
    lw $v0, 0x2C($a1)
    nop
    or $v0, $a2, $v0
    j .L80032AAC
     sw $v0, 0x2C($a1)
.L80032A94:
    lui $v0, %hi(D_80099640)
    lw $v0, %lo(D_80099640)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099640)
    sw $v0, %lo(D_80099640)($at)
.L80032AAC:
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
    jal VoicesNoiseWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032ADC OrderNoiseOff
# WHAT IT DOES: Order C5: the voice gives its sound again and no noise.
# HOW: Ends the wait for that too.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderNoiseOff, "ax", @progbits
.globl OrderNoiseOff
OrderNoiseOff:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x54($s0)
    nop
    bne $v0, $zero, .L80032B10
     nor $v0, $zero, $a2
    lw $v1, 0x2C($a1)
    nop
    and $v0, $v0, $v1
    j .L80032B28
     sw $v0, 0x2C($a1)
.L80032B10:
    lui $v1, %hi(D_80099640)
    lw $v1, %lo(D_80099640)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099640)
    sw $v0, %lo(D_80099640)($at)
.L80032B28:
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
    jal VoicesNoiseWrite
     nop
    sh $zero, 0xA4($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032B60 OrderModulationOn
# WHAT IT DOES: Order C6: the voice's pitch follows the sound of the voice before.
# HOW: For effects only the second voice of a pair can.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderModulationOn, "ax", @progbits
.globl OrderModulationOn
OrderModulationOn:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x54($a0)
    nop
    bne $v0, $zero, .L80032B8C
     lui $v0, 0x55
    lw $v0, 0x34($a1)
    nop
    or $v0, $a2, $v0
    j .L80032BB4
     sw $v0, 0x34($a1)
.L80032B8C:
    ori $v0, $v0, 0x5555
    and $v0, $a2, $v0
    bne $v0, $zero, .L80032BB4
     nop
    lui $v0, %hi(D_80099648)
    lw $v0, %lo(D_80099648)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099648)
    sw $v0, %lo(D_80099648)($at)
.L80032BB4:
    jal VoicesModulationWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032BCC OrderModulationOff
# WHAT IT DOES: Order C7: the voice's pitch is its own again.
# HOW: Ends the wait for that too.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderModulationOff, "ax", @progbits
.globl OrderModulationOff
OrderModulationOff:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x54($s0)
    nop
    bne $v0, $zero, .L80032C00
     nor $v0, $zero, $a2
    lw $v1, 0x34($a1)
    nop
    and $v0, $v0, $v1
    j .L80032C18
     sw $v0, 0x34($a1)
.L80032C00:
    lui $v1, %hi(D_80099648)
    lw $v1, %lo(D_80099648)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099648)
    sw $v0, %lo(D_80099648)($at)
.L80032C18:
    jal VoicesModulationWrite
     nop
    sh $zero, 0xA6($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032C38 OrderReverbOn
# WHAT IT DOES: Order C2: the voice has reverb.
# HOW: The set belongs to the player, the effects have their own.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderReverbOn, "ax", @progbits
.globl OrderReverbOn
OrderReverbOn:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x54($a0)
    nop
    bne $v0, $zero, .L80032C64
     nop
    lw $v0, 0x30($a1)
    nop
    or $v0, $a2, $v0
    j .L80032C7C
     sw $v0, 0x30($a1)
.L80032C64:
    lui $v0, %hi(D_80099644)
    lw $v0, %lo(D_80099644)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099644)
    sw $v0, %lo(D_80099644)($at)
.L80032C7C:
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032C94 OrderReverbOff
# WHAT IT DOES: Order C3: the voice has no reverb.
# HOW: The set belongs to the player, the effects have their own.
# Entry: the track, its player, its voice. Exit: the sound chip.
.section .text.OrderReverbOff, "ax", @progbits
.globl OrderReverbOff
OrderReverbOff:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x54($a0)
    nop
    bne $v0, $zero, .L80032CC0
     nor $v0, $zero, $a2
    lw $v1, 0x30($a1)
    nop
    and $v0, $v0, $v1
    j .L80032CD8
     sw $v0, 0x30($a1)
.L80032CC0:
    lui $v1, %hi(D_80099644)
    lw $v1, %lo(D_80099644)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099644)
    sw $v0, %lo(D_80099644)($at)
.L80032CD8:
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032CF0 OrderSlurOn
# WHAT IT DOES: Order CC: the notes are joined from now on.
# HOW: The key goes down only for the first of them.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderSlurOn, "ax", @progbits
.globl OrderSlurOn
OrderSlurOn:
    ori $v0, $zero, 0x1
    jr $ra
     sh $v0, 0x6E($a0)

# @routine main 80032CFC OrderSlurOff
# WHAT IT DOES: Order CD: does nothing.
# HOW: TrackPeekNote has seen it while the note before began, and has ended the joining there.
# Entry: the track, its player, its voice. Exit: nothing.
.section .text.OrderSlurOff, "ax", @progbits
.globl OrderSlurOff
OrderSlurOff:
    jr $ra
     nop

# @routine main 80032D04 OrderFullLengthOn
# WHAT IT DOES: Order D0: each note sounds for its whole length from now on.
# HOW: The key does not go up two ticks early.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderFullLengthOn, "ax", @progbits
.globl OrderFullLengthOn
OrderFullLengthOn:
    ori $v0, $zero, 0x4
    jr $ra
     sh $v0, 0x6E($a0)

# @routine main 80032D10 OrderFullLengthOff
# WHAT IT DOES: Order D1: does nothing.
# HOW: As order CD: TrackPeekNote has ended the full length of order D0 already.
# Entry: the track, its player, its voice. Exit: nothing.
.section .text.OrderFullLengthOff, "ax", @progbits
.globl OrderFullLengthOff
OrderFullLengthOff:
    jr $ra
     nop

# @routine main 80032D18 OrderNoiseClock
# WHAT IT DOES: Order AC: sets the speed of the noise.
# HOW: One byte. From 64 on its lower six bits are added to the speed; below, it is the speed.
# Entry: the track, its player, its voice. Exit: the player or the effects.
.section .text.OrderNoiseClock, "ax", @progbits
.globl OrderNoiseClock
OrderNoiseClock:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lhu $v0, 0x54($a0)
    lbu $v1, 0x0($v1)
    bne $v0, $zero, .L80032D60
     andi $v0, $v1, 0xC0
    beq $v0, $zero, .L80032D58
     nop
    lhu $v0, 0x52($a1)
    andi $v1, $v1, 0x3F
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
    j .L80032D94
     sh $v0, 0x52($a1)
.L80032D58:
    j .L80032D94
     sh $v1, 0x52($a1)
.L80032D60:
    beq $v0, $zero, .L80032D8C
     nop
    lui $v0, %hi(D_8009964E)
    lhu $v0, %lo(D_8009964E)($v0)
    andi $v1, $v1, 0x3F
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_8009964E)
    sh $v0, %lo(D_8009964E)($at)
    j .L80032D94
     nop
.L80032D8C:
    lui $at, %hi(D_8009964E)
    sh $v1, %lo(D_8009964E)($at)
.L80032D94:
    lui $v0, %hi(D_8009978C)
    lw $v0, %lo(D_8009978C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009978C)
    sw $v0, %lo(D_8009978C)($at)
    jr $ra
     nop

# @routine main 80032DB4 OrderAttackRate
# WHAT IT DOES: Order AD: sets how fast the sound swells.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderAttackRate, "ax", @progbits
.globl OrderAttackRate
OrderAttackRate:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x900
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80032E10
     sh $a0, 0xFA($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFA($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D56)
    addiu $at, $at, %lo(D_80095D56)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032E10:
    jr $ra
     nop

# @routine main 80032E18 OrderDecayRate
# WHAT IT DOES: Order AE: sets how fast the sound falls to its lasting level.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderDecayRate, "ax", @progbits
.globl OrderDecayRate
OrderDecayRate:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x1000
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80032E74
     sh $a0, 0xFC($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFC($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D58)
    addiu $at, $at, %lo(D_80095D58)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032E74:
    jr $ra
     nop

# @routine main 80032E7C OrderSustainLevel
# WHAT IT DOES: Order AF: sets the lasting level of the sound.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderSustainLevel, "ax", @progbits
.globl OrderSustainLevel
OrderSustainLevel:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x8000
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80032ED8
     sh $a0, 0xFE($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFE($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D5A)
    addiu $at, $at, %lo(D_80095D5A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032ED8:
    jr $ra
     nop

# @routine main 80032EE0 OrderSustainRate
# WHAT IT DOES: Order B1: sets how the lasting level changes.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderSustainRate, "ax", @progbits
.globl OrderSustainRate
OrderSustainRate:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x2200
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80032F3C
     sh $a0, 0x100($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0x100($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D5C)
    addiu $at, $at, %lo(D_80095D5C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032F3C:
    jr $ra
     nop

# @routine main 80032F44 OrderReleaseRate
# WHAT IT DOES: Order B2: sets how fast the sound fades when the key is up.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderReleaseRate, "ax", @progbits
.globl OrderReleaseRate
OrderReleaseRate:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x4400
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80032FA0
     sh $a0, 0x102($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0x102($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D5E)
    addiu $at, $at, %lo(D_80095D5E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032FA0:
    jr $ra
     nop

# @routine main 80032FA8 OrderAttackMode
# WHAT IT DOES: Order B7: sets the way the sound swells.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderAttackMode, "ax", @progbits
.globl OrderAttackMode
OrderAttackMode:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x100
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80033004
     sw $a0, 0xEC($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xEC($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D48)
    addiu $at, $at, %lo(D_80095D48)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L80033004:
    jr $ra
     nop

# @routine main 8003300C OrderSustainMode
# WHAT IT DOES: Order BB: sets the way the lasting level changes.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderSustainMode, "ax", @progbits
.globl OrderSustainMode
OrderSustainMode:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x200
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L80033068
     sw $a0, 0xF0($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xF0($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D4C)
    addiu $at, $at, %lo(D_80095D4C)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L80033068:
    jr $ra
     nop

# @routine main 80033070 OrderReleaseMode
# WHAT IT DOES: Order BF: sets the way the sound fades.
# HOW: One byte. A second voice that sounds with this one gets the same.
# Entry: the track, its player, its voice. Exit: the track's voice.
.section .text.OrderReleaseMode, "ax", @progbits
.globl OrderReleaseMode
OrderReleaseMode:
    addu $a1, $a0, $zero
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($v1)
    lw $v0, 0xE0($a1)
    lw $v1, 0x38($a1)
    ori $v0, $v0, 0x400
    andi $v1, $v1, 0x100
    sw $v0, 0xE0($a1)
    beq $v1, $zero, .L800330CC
     sw $a0, 0xF4($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xF4($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80095D50)
    addiu $at, $at, %lo(D_80095D50)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L800330CC:
    jr $ra
     nop

# @routine main 800330D4 OrderAlternateOn
# WHAT IT DOES: Order F8: gives the track a second voice that takes turns with the first.
# HOW: One byte, how fast a note fades when the other voice begins the next. The second voice is the first
#      one the player does not use; if none is left the track goes on with one.
# Entry: the track, its player, its voice. Exit: the track and the player.
.section .text.OrderAlternateOn, "ax", @progbits
.globl OrderAlternateOn
OrderAlternateOn:
    addu $a3, $a0, $zero
    lw $v1, 0x0($a3)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a3)
    lw $v0, 0x38($a3)
    lbu $v1, 0x0($v1)
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L80033170
     sh $v1, 0x102($a3)
    addu $t0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lw $v0, 0x4($a1)
    lw $v1, 0x24($a1)
    lw $a0, 0x28($a1)
    or $v0, $v0, $v1
    or $v1, $v0, $a0
.L80033120:
    and $v0, $v1, $a2
    beq $v0, $zero, .L80033140
     lui $v0, 0xFF
    sll $a2, $a2, 1
    and $v0, $a2, $t1
    bne $v0, $zero, .L80033120
     addiu $t0, $t0, 0x1
    lui $v0, 0xFF
.L80033140:
    ori $v0, $v0, 0xFFFF
    and $v0, $a2, $v0
    beq $v0, $zero, .L80033170
     andi $v1, $t0, 0xFFFF
    lw $v0, 0x28($a1)
    nop
    or $v0, $a2, $v0
    sw $v0, 0x28($a1)
    lw $v0, 0x38($a3)
    sw $v1, 0x28($a3)
    ori $v0, $v0, 0x200
    sw $v0, 0x38($a3)
.L80033170:
    jr $ra
     nop

# @routine main 80033178 OrderAlternateOff
# WHAT IT DOES: Order F9: ends the taking of turns.
# HOW: The second voice is free again and the release is the instrument's.
# Entry: the track, its player, its voice. Exit: the track and the player.
.section .text.OrderAlternateOff, "ax", @progbits
.globl OrderAlternateOff
OrderAlternateOff:
    lw $v1, 0x28($a0)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lw $v1, 0x28($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x28($a1)
    addiu $a1, $zero, -0x201
    lw $v0, 0x38($a0)
    lhu $v1, 0x58($a0)
    and $v0, $v0, $a1
    sll $v1, $v1, 6
    sw $v0, 0x38($a0)
    lw $v0, 0xE0($a0)
    lui $at, %hi(D_80075D98)
    addiu $at, $at, %lo(D_80075D98)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $v0, 0x4400
    sw $v0, 0xE0($a0)
    jr $ra
     sh $v1, 0x102($a0)
