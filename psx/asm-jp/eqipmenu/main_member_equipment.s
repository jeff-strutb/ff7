# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D0124 PlayEquipMenuSound
# WHAT IT DOES: Plays a sound effect of the menus.
# HOW: Gives the sound driver its command with the number for both sides.
# Entry: the sound's number. Exit: nothing.
.section .text.PlayEquipMenuSound, "ax", @progbits
.globl PlayEquipMenuSound
PlayEquipMenuSound:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine eqipmenu 801D1BAC PlayMateriaMenuSound
# WHAT IT DOES: Plays a sound effect of the menus.
# HOW: Gives the sound driver its command with the number for both sides.
# Entry: the sound's number. Exit: nothing.
.section .text.PlayMateriaMenuSound, "ax", @progbits
.globl PlayMateriaMenuSound
PlayMateriaMenuSound:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
