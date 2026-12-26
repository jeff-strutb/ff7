# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A5210 PlayFortSound
# WHAT IT DOES: Plays a sound of the battle, from the middle.
# HOW: Channel 0 of the battle is command 39 of the sound driver. Sound 0 ends the one that plays there.
# Entry: the sound, the channel. Exit: nothing.
.section .text.PlayFortSound, "ax", @progbits
.globl PlayFortSound
PlayFortSound:
    addiu $sp, $sp, -0x18
    addiu $a1, $a1, 0x27
    ori $v0, $zero, 0x40
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $a1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
