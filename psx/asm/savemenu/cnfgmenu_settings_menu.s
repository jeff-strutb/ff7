# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D2D10 SoundSetSpeakers
# WHAT IT DOES: Tells the sound driver how to use the two speakers.
# HOW: Each setting has a command of its own. The driver is called for any other number too.
# Entry: 0 mono, 1 stereo, 2 wide. Exit: nothing.
.section .text.SoundSetSpeakers, "ax", @progbits
.globl SoundSetSpeakers
SoundSetSpeakers:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801D2D60
     sw $ra, 0x10($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D2D3C
     nop
    beq $a0, $zero, .L801D2D50
     ori $v0, $zero, 0x81
    j .L801D2D90
     nop
.L801D2D3C:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D2D74
     ori $v0, $zero, 0x82
    j .L801D2D90
     nop
.L801D2D50:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    j .L801D2D80
     ori $v0, $zero, 0x81
.L801D2D60:
    ori $v0, $zero, 0x80
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    j .L801D2D80
     ori $v0, $zero, 0x80
.L801D2D74:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x82
.L801D2D80:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
.L801D2D90:
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
