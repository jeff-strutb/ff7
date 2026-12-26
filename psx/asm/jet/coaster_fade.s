# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A2938 FadeCoasterSounds
# WHAT IT DOES: Lets the music and the sounds fade out.
# HOW: Commands 193 and 185 of the sound program, over 240 steps down to 0.
# Entry: nothing. Exit: the sound program works on it.
.section .text.FadeCoasterSounds, "ax", @progbits
.globl FadeCoasterSounds
FadeCoasterSounds:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xC1
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0xF0
    sw $ra, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB9
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
