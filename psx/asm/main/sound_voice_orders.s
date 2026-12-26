# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80032ABC OrderNoiseOn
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
    bne $v0, $zero, .L80032AE8
     nop
    lw $v0, 0x2C($a1)
    nop
    or $v0, $a2, $v0
    j .L80032B00
     sw $v0, 0x2C($a1)
.L80032AE8:
    lui $v0, %hi(D_80099FEC)
    lw $v0, %lo(D_80099FEC)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099FEC)
    sw $v0, %lo(D_80099FEC)($at)
.L80032B00:
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
    jal VoicesNoiseWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032B30 OrderNoiseOff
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
    bne $v0, $zero, .L80032B64
     nor $v0, $zero, $a2
    lw $v1, 0x2C($a1)
    nop
    and $v0, $v0, $v1
    j .L80032B7C
     sw $v0, 0x2C($a1)
.L80032B64:
    lui $v1, %hi(D_80099FEC)
    lw $v1, %lo(D_80099FEC)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099FEC)
    sw $v0, %lo(D_80099FEC)($at)
.L80032B7C:
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
    jal VoicesNoiseWrite
     nop
    sh $zero, 0xA4($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032BB4 OrderModulationOn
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
    bne $v0, $zero, .L80032BE0
     lui $v0, 0x55
    lw $v0, 0x34($a1)
    nop
    or $v0, $a2, $v0
    j .L80032C08
     sw $v0, 0x34($a1)
.L80032BE0:
    ori $v0, $v0, 0x5555
    and $v0, $a2, $v0
    bne $v0, $zero, .L80032C08
     nop
    lui $v0, %hi(D_80099FF4)
    lw $v0, %lo(D_80099FF4)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099FF4)
    sw $v0, %lo(D_80099FF4)($at)
.L80032C08:
    jal VoicesModulationWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032C20 OrderModulationOff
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
    bne $v0, $zero, .L80032C54
     nor $v0, $zero, $a2
    lw $v1, 0x34($a1)
    nop
    and $v0, $v0, $v1
    j .L80032C6C
     sw $v0, 0x34($a1)
.L80032C54:
    lui $v1, %hi(D_80099FF4)
    lw $v1, %lo(D_80099FF4)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099FF4)
    sw $v0, %lo(D_80099FF4)($at)
.L80032C6C:
    jal VoicesModulationWrite
     nop
    sh $zero, 0xA6($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032C8C OrderReverbOn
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
    bne $v0, $zero, .L80032CB8
     nop
    lw $v0, 0x30($a1)
    nop
    or $v0, $a2, $v0
    j .L80032CD0
     sw $v0, 0x30($a1)
.L80032CB8:
    lui $v0, %hi(D_80099FF0)
    lw $v0, %lo(D_80099FF0)($v0)
    nop
    or $v0, $a2, $v0
    lui $at, %hi(D_80099FF0)
    sw $v0, %lo(D_80099FF0)($at)
.L80032CD0:
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032CE8 OrderReverbOff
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
    bne $v0, $zero, .L80032D14
     nor $v0, $zero, $a2
    lw $v1, 0x30($a1)
    nop
    and $v0, $v0, $v1
    j .L80032D2C
     sw $v0, 0x30($a1)
.L80032D14:
    lui $v1, %hi(D_80099FF0)
    lw $v1, %lo(D_80099FF0)($v1)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80099FF0)
    sw $v0, %lo(D_80099FF0)($at)
.L80032D2C:
    jal VoicesReverbWrite
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80032D44 OrderSlurOn
# WHAT IT DOES: Order CC: the notes are joined from now on.
# HOW: The key goes down only for the first of them.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderSlurOn, "ax", @progbits
.globl OrderSlurOn
OrderSlurOn:
    ori $v0, $zero, 0x1
    jr $ra
     sh $v0, 0x6E($a0)

# @routine main 80032D50 OrderSlurOff
# WHAT IT DOES: Order CD: does nothing.
# HOW: TrackPeekNote has seen it while the note before began, and has ended the joining there.
# Entry: the track, its player, its voice. Exit: nothing.
.section .text.OrderSlurOff, "ax", @progbits
.globl OrderSlurOff
OrderSlurOff:
    jr $ra
     nop

# @routine main 80032D58 OrderFullLengthOn
# WHAT IT DOES: Order D0: each note sounds for its whole length from now on.
# HOW: The key does not go up two ticks early.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderFullLengthOn, "ax", @progbits
.globl OrderFullLengthOn
OrderFullLengthOn:
    ori $v0, $zero, 0x4
    jr $ra
     sh $v0, 0x6E($a0)

# @routine main 80032D64 OrderFullLengthOff
# WHAT IT DOES: Order D1: does nothing.
# HOW: As order CD: TrackPeekNote has ended the full length of order D0 already.
# Entry: the track, its player, its voice. Exit: nothing.
.section .text.OrderFullLengthOff, "ax", @progbits
.globl OrderFullLengthOff
OrderFullLengthOff:
    jr $ra
     nop

# @routine main 80032D6C OrderNoiseClock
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
    bne $v0, $zero, .L80032DB4
     andi $v0, $v1, 0xC0
    beq $v0, $zero, .L80032DAC
     nop
    lhu $v0, 0x52($a1)
    andi $v1, $v1, 0x3F
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
    j .L80032DE8
     sh $v0, 0x52($a1)
.L80032DAC:
    j .L80032DE8
     sh $v1, 0x52($a1)
.L80032DB4:
    beq $v0, $zero, .L80032DE0
     nop
    lui $v0, %hi(D_80099FFA)
    lhu $v0, %lo(D_80099FFA)($v0)
    andi $v1, $v1, 0x3F
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80099FFA)
    sh $v0, %lo(D_80099FFA)($at)
    j .L80032DE8
     nop
.L80032DE0:
    lui $at, %hi(D_80099FFA)
    sh $v1, %lo(D_80099FFA)($at)
.L80032DE8:
    lui $v0, %hi(D_8009A13C)
    lw $v0, %lo(D_8009A13C)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_8009A13C)
    sw $v0, %lo(D_8009A13C)($at)
    jr $ra
     nop

# @routine main 80032E08 OrderAttackRate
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
    beq $v1, $zero, .L80032E64
     sh $a0, 0xFA($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFA($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80096702)
    addiu $at, $at, %lo(D_80096702)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032E64:
    jr $ra
     nop

# @routine main 80032E6C OrderDecayRate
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
    beq $v1, $zero, .L80032EC8
     sh $a0, 0xFC($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFC($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80096704)
    addiu $at, $at, %lo(D_80096704)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032EC8:
    jr $ra
     nop

# @routine main 80032ED0 OrderSustainLevel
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
    beq $v1, $zero, .L80032F2C
     sh $a0, 0xFE($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0xFE($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80096706)
    addiu $at, $at, %lo(D_80096706)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032F2C:
    jr $ra
     nop

# @routine main 80032F34 OrderSustainRate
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
    beq $v1, $zero, .L80032F90
     sh $a0, 0x100($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0x100($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_80096708)
    addiu $at, $at, %lo(D_80096708)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032F90:
    jr $ra
     nop

# @routine main 80032F98 OrderReleaseRate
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
    beq $v1, $zero, .L80032FF4
     sh $a0, 0x102($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lhu $v0, 0x102($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_8009670A)
    addiu $at, $at, %lo(D_8009670A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80032FF4:
    jr $ra
     nop

# @routine main 80032FFC OrderAttackMode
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
    beq $v1, $zero, .L80033058
     sw $a0, 0xEC($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xEC($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_800966F4)
    addiu $at, $at, %lo(D_800966F4)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L80033058:
    jr $ra
     nop

# @routine main 80033060 OrderSustainMode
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
    beq $v1, $zero, .L800330BC
     sw $a0, 0xF0($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xF0($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_800966F8)
    addiu $at, $at, %lo(D_800966F8)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L800330BC:
    jr $ra
     nop

# @routine main 800330C4 OrderReleaseMode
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
    beq $v1, $zero, .L80033120
     sw $a0, 0xF4($a1)
    lw $v0, 0x24($a1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lw $v0, 0xF4($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_800966FC)
    addiu $at, $at, %lo(D_800966FC)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L80033120:
    jr $ra
     nop

# @routine main 80033128 OrderAlternateOn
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
    bne $v0, $zero, .L800331C4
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
.L80033174:
    and $v0, $v1, $a2
    beq $v0, $zero, .L80033194
     lui $v0, 0xFF
    sll $a2, $a2, 1
    and $v0, $a2, $t1
    bne $v0, $zero, .L80033174
     addiu $t0, $t0, 0x1
    lui $v0, 0xFF
.L80033194:
    ori $v0, $v0, 0xFFFF
    and $v0, $a2, $v0
    beq $v0, $zero, .L800331C4
     andi $v1, $t0, 0xFFFF
    lw $v0, 0x28($a1)
    nop
    or $v0, $a2, $v0
    sw $v0, 0x28($a1)
    lw $v0, 0x38($a3)
    sw $v1, 0x28($a3)
    ori $v0, $v0, 0x200
    sw $v0, 0x38($a3)
.L800331C4:
    jr $ra
     nop

# @routine main 800331CC OrderAlternateOff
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
    lui $at, %hi(D_80075F34)
    addiu $at, $at, %lo(D_80075F34)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $v0, 0x4400
    sw $v0, 0xE0($a0)
    jr $ra
     sh $v1, 0x102($a0)
