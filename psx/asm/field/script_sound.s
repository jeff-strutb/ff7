# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C46A4 ClearSoundCommand
# WHAT IT DOES: Clears the record of the sound command.
# HOW: Sets the command and its six values to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearSoundCommand, "ax", @progbits
.globl ClearSoundCommand
ClearSoundCommand:
    lui $v0, %hi(sound_command)
    addiu $v0, $v0, %lo(sound_command)
    sh $zero, 0x0($v0)
    ori $v1, $zero, 0x5
    addiu $v0, $v0, 0x14
.L800C46B8:
    sw $zero, 0x4($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800C46B8
     addiu $v0, $v0, -0x4
    jr $ra
     nop

# @routine field 800C46D0 SoundCommandOpcode
# WHAT IT DOES: Opcode F2, akao: gives the sound driver any command, the first value one byte.
# HOW: The command is the fourth byte; the five values may come from variables.
# Entry: nothing. Exit: goes on.
.section .text.SoundCommandOpcode, "ax", @progbits
.globl SoundCommandOpcode
SoundCommandOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C46F8
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A086C)
    addiu $a0, $a0, %lo(D_800A086C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C46F8:
    jal ClearSoundCommand
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    nop
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    ori $a0, $zero, 0x2
    andi $v0, $v0, 0xFF
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x6
    ori $a0, $zero, 0x3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x8
    ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_fourth_value)
    sw $v0, %lo(sound_fourth_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xC
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_fifth_value)
    sw $v0, %lo(sound_fifth_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xE
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C4804 SoundCommandWideOpcode
# WHAT IT DOES: Opcode DA, akao2: gives the sound driver any command, all values two bytes.
# HOW: The command is the fourth byte; the five values may come from variables.
# Entry: nothing. Exit: goes on.
.section .text.SoundCommandWideOpcode, "ax", @progbits
.globl SoundCommandWideOpcode
SoundCommandWideOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C482C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0874)
    addiu $a0, $a0, %lo(D_800A0874)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C482C:
    jal ClearSoundCommand
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    nop
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x5
    ori $a0, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x7
    ori $a0, $zero, 0x3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x9
    ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xB
    ori $a0, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_fourth_value)
    sw $v0, %lo(sound_fourth_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0xD
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_fifth_value)
    sw $v0, %lo(sound_fifth_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xF
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C493C PlaySoundOpcode
# WHAT IT DOES: Opcode F1, se: plays a sound effect.
# HOW: The first argument is the sound; the second, one byte, goes in front of it.
# Entry: nothing. Exit: goes on.
.section .text.PlaySoundOpcode, "ax", @progbits
.globl PlaySoundOpcode
PlaySoundOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4964
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A087C)
    addiu $a0, $a0, %lo(D_800A087C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C4964:
    jal ClearSoundCommand
     nop
    ori $a0, $zero, 0x2
    ori $v0, $zero, 0x20
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x1
    andi $v0, $v0, 0xFF
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C49EC PlayMusicOpcode
# WHAT IT DOES: Opcode F0, music: starts a piece of the field's music with the driver's command 16.
# HOW: Sets the command; RunFieldMusicCommand finds the piece.
# Entry: nothing. Exit: goes on.
.section .text.PlayMusicOpcode, "ax", @progbits
.globl PlayMusicOpcode
PlayMusicOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4A14
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0880)
    addiu $a0, $a0, %lo(D_800A0880)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C4A14:
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunFieldMusicCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4A40 PlayMusicSecondOpcode
# WHAT IT DOES: Opcode F3, musvt: starts a piece of the field's music with the driver's command 20.
# HOW: Sets the command; RunFieldMusicCommand finds the piece.
# Entry: nothing. Exit: goes on.
.section .text.PlayMusicSecondOpcode, "ax", @progbits
.globl PlayMusicSecondOpcode
PlayMusicSecondOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4A68
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0888)
    addiu $a0, $a0, %lo(D_800A0888)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C4A68:
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0x14
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunFieldMusicCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4A94 PlayMusicThirdOpcode
# WHAT IT DOES: Opcode F4, musvm: starts a piece of the field's music with the driver's command 21.
# HOW: Sets the command; RunFieldMusicCommand finds the piece.
# Entry: nothing. Exit: goes on.
.section .text.PlayMusicThirdOpcode, "ax", @progbits
.globl PlayMusicThirdOpcode
PlayMusicThirdOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4ABC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0890)
    addiu $a0, $a0, %lo(D_800A0890)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C4ABC:
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0x15
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunFieldMusicCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4AE8 MusicCommandOpcode
# WHAT IT DOES: Opcode FD, cmusc: starts a piece of the field's music with a command and two values of the script's choice.
# HOW: The command is the third byte. RunFieldMusicCommand finds the piece and moves on 2 bytes; the other 6 are added here.
# Entry: nothing. Exit: goes on.
.section .text.MusicCommandOpcode, "ax", @progbits
.globl MusicCommandOpcode
MusicCommandOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4B10
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0898)
    addiu $a0, $a0, %lo(D_800A0898)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C4B10:
    jal ClearSoundCommand
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x3
    addu $v0, $v0, $v1
    lbu $v0, 0x3($v0)
    nop
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunFieldMusicCommand
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C4BCC RunFieldMusicCommand
# WHAT IT DOES: Gives the sound driver the command that was made ready, with the piece of music the opcode names.
# HOW: The piece is an extra block of the script file. It is noted as the field's music. While the music is locked
#      nothing happens.
# Entry: sound_command with the command. Exit: goes on, 2 bytes further.
.section .text.RunFieldMusicCommand, "ax", @progbits
.globl RunFieldMusicCommand
RunFieldMusicCommand:
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L800C4C60
     sw $s0, 0x10($sp)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    andi $v1, $v1, 0x3
    addu $v0, $v0, $a0
    lbu $s0, 0x1($v0)
    beq $v1, $zero, .L800C4C34
     addu $a1, $s0, $zero
    lui $a0, %hi(D_800A08A0)
    addiu $a0, $a0, %lo(D_800A08A0)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C4C34:
    jal GetScriptBlockOffset
     addu $a0, $s0, $zero
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     sw $v0, 0x48($a0)
.L800C4C60:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    sh $a0, 0x0($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4C9C GetScriptBlockOffset
# WHAT IT DOES: Gives the offset of one of the extra blocks of the script file.
# HOW: The table of offsets stands behind the entities' names, four bytes each, lowest byte first.
# Entry: the block's number. Exit: its offset from the file's start.
.section .text.GetScriptBlockOffset, "ax", @progbits
.globl GetScriptBlockOffset
GetScriptBlockOffset:
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $a0, $a0, 16
    lbu $v0, 0x2($v1)
    sra $a0, $a0, 14
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    lbu $v1, 0x21($a0)
    lbu $v0, 0x20($a0)
    lbu $a1, 0x22($a0)
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $a1, $a1, 16
    lbu $v1, 0x23($a0)
    or $v0, $v0, $a1
    sll $v1, $v1, 24
    jr $ra
     or $v0, $v0, $v1

# @routine field 800C4CE8 SetBattleMusicOpcode
# WHAT IT DOES: Opcode F6, bmusc: chooses the music of the battles.
# HOW: The piece is an extra block of the script file. While the music is locked the place is set to 0.
# Entry: nothing. Exit: goes on.
.section .text.SetBattleMusicOpcode, "ax", @progbits
.globl SetBattleMusicOpcode
SetBattleMusicOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4D14
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A08A8)
    addiu $a0, $a0, %lo(D_800A08A8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C4D14:
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    nop
    bne $v0, $zero, .L800C4D9C
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    andi $v1, $v1, 0x3
    addu $v0, $v0, $a0
    lbu $s0, 0x1($v0)
    beq $v1, $zero, .L800C4D78
     addu $a1, $s0, $zero
    lui $a0, %hi(D_800A08B0)
    addiu $a0, $a0, %lo(D_800A08B0)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C4D78:
    jal GetScriptBlockOffset
     addu $a0, $s0, $zero
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    addu $v0, $v0, $v1
    j .L800C4DAC
     sw $v0, 0x44($a0)
.L800C4D9C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sw $zero, 0x44($v0)
.L800C4DAC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    sh $a0, 0x0($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4DE8 SetFieldMusicOpcode
# WHAT IT DOES: Opcode FC, fmusc: notes a piece as the music of the field without starting it.
# HOW: The piece is an extra block of the script file. While the music is locked the place is set to 0.
# Entry: nothing. Exit: goes on.
.section .text.SetFieldMusicOpcode, "ax", @progbits
.globl SetFieldMusicOpcode
SetFieldMusicOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4E14
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A08B8)
    addiu $a0, $a0, %lo(D_800A08B8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C4E14:
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    nop
    bne $v0, $zero, .L800C4E9C
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    andi $v1, $v1, 0x3
    addu $v0, $v0, $a0
    lbu $s0, 0x1($v0)
    beq $v1, $zero, .L800C4E78
     addu $a1, $s0, $zero
    lui $a0, %hi(D_800A08B0)
    addiu $a0, $a0, %lo(D_800A08B0)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C4E78:
    jal GetScriptBlockOffset
     addu $a0, $s0, $zero
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    addu $v0, $v0, $v1
    j .L800C4EAC
     sw $v0, 0x48($a0)
.L800C4E9C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sw $zero, 0x48($v0)
.L800C4EAC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    sh $a0, 0x0($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
