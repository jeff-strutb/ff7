# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CCAD0 GetSoundStateOpcode
# WHAT IT DOES: Opcode F7, chmph: puts into two variables how far the music is.
# HOW: Both numbers are the sound driver's.
# Entry: nothing. Exit: goes on.
.section .text.GetSoundStateOpcode, "ax", @progbits
.globl GetSoundStateOpcode
GetSoundStateOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    lui $a2, %hi(music_measure)
    lh $a2, %lo(music_measure)($a2)
    sw $ra, 0x10($sp)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    lui $a2, %hi(music_beat)
    lbu $a2, %lo(music_beat)($a2)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x3
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCB3C IsMusicPlayingOpcode
# WHAT IT DOES: Opcode FE, chmst: puts into a variable whether something is to be heard.
# HOW: 1 is for music, 2 for sound effects; the driver has a word for each with the voices in use.
# Entry: nothing. Exit: goes on.
.section .text.IsMusicPlayingOpcode, "ax", @progbits
.globl IsMusicPlayingOpcode
IsMusicPlayingOpcode:
    lui $v0, %hi(music_active_voices)
    lw $v0, %lo(music_active_voices)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sltu $v1, $zero, $v0
    lui $v0, %hi(effect_player)
    lw $v0, %lo(effect_player)($v0)
    nop
    beq $v0, $zero, .L800CCB68
     addu $a2, $v1, $zero
    ori $a2, $v1, 0x2
.L800CCB68:
    ori $a0, $zero, 0x2
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x2
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCBB0 SetCountdownOpcode
# WHAT IT DOES: Opcode 38, sttim: sets the countdown.
# HOW: Hours, minutes and seconds become seconds.
# Entry: nothing. Exit: goes on.
.section .text.SetCountdownOpcode, "ax", @progbits
.globl SetCountdownOpcode
SetCountdownOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    andi $v0, $v0, 0xFF
    sll $s0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 5
    addu $s0, $s0, $v0
    jal ReadFieldArgumentByte
     sll $s0, $s0, 4
    andi $v0, $v0, 0xFF
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $s0, $s0, $v1
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    andi $v0, $v0, 0xFF
    addu $s0, $s0, $v0
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    sw $s0, 0x0($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCC5C AddWindowExtraOpcode
# WHAT IT DOES: Opcode 36, wspcl: gives a window a clock or a number.
# HOW: The arguments are the window, what it gets and the place in the window.
# Entry: nothing. Exit: goes on.
.section .text.AddWindowExtraOpcode, "ax", @progbits
.globl AddWindowExtraOpcode
AddWindowExtraOpcode:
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
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
    lbu $v0, 0x2($v0)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 4
    lui $at, %hi(D_800828E7)
    addiu $at, $at, %lo(D_800828E7)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $a0, $v0
    lbu $v0, 0x3($v0)
    nop
    lui $at, %hi(D_800828F4)
    addiu $at, $at, %lo(D_800828F4)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0x0($v1)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x4($a0)
    nop
    lui $at, %hi(D_800828F6)
    addiu $at, $at, %lo(D_800828F6)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x5
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800CCD38 SetWindowNumberOpcode
# WHAT IT DOES: Opcode 37, wnumb: sets the number a window shows.
# HOW: The arguments are the window, the number in two halves, the low one first, and how many digits it has.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowNumberOpcode, "ax", @progbits
.globl SetWindowNumberOpcode
SetWindowNumberOpcode:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s1, 0x2($v0)
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    sll $s0, $v0, 16
    sra $s0, $s0, 16
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x5
    sll $v0, $v0, 16
    or $s0, $s0, $v0
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    sll $v0, $v0, 1
    lui $at, %hi(D_800828EC)
    addiu $at, $at, %lo(D_800828EC)
    addu $at, $at, $v1
    sw $s0, 0x0($at)
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x7($v0)
    nop
    lui $at, %hi(D_800828E9)
    addiu $at, $at, %lo(D_800828E9)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x8
    sh $v1, 0x0($a0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800CCE40 SetBattleModeOpcode
# WHAT IT DOES: Opcode 72, btlmd: sets how the battles of the field go.
# HOW: The two bytes are flags that the battle reads. The first is stored as 16 bits.
# Entry: nothing. Exit: goes on.
.section .text.SetBattleModeOpcode, "ax", @progbits
.globl SetBattleModeOpcode
SetBattleModeOpcode:
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $a0, $a0, 1
    addu $a0, $a0, $a2
    lhu $v0, 0x0($a0)
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    addu $v0, $v1, $v0
    lbu $v0, 0x1($v0)
    nop
    sh $v0, 0x3E($a1)
    lhu $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x2($v1)
    nop
    sb $v0, 0x3D($a1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a2
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x3
    sh $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800CCEC0 SetBattleModeWideOpcode
# WHAT IT DOES: Opcode 22, btmd2: sets how the battles of the field go, with two bytes for each number.
# HOW: The fourth byte is lost, for its number has room for one byte only.
# Entry: nothing. Exit: goes on.
.section .text.SetBattleModeWideOpcode, "ax", @progbits
.globl SetBattleModeWideOpcode
SetBattleModeWideOpcode:
    lui $a3, %hi(scriptPlace)
    addiu $a3, $a3, %lo(scriptPlace)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $v1, $v1, 1
    addu $v1, $v1, $a3
    lhu $v0, 0x0($v1)
    lui $a2, %hi(fieldState)
    lw $a2, %lo(fieldState)($a2)
    addu $v0, $a1, $v0
    lbu $a0, 0x1($v0)
    nop
    sh $a0, 0x3E($a2)
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x2($v0)
    nop
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sh $a0, 0x3E($a2)
    lhu $v0, 0x0($v1)
    nop
    addu $a1, $a1, $v0
    lbu $v0, 0x3($a1)
    nop
    sb $v0, 0x3D($a2)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lbu $v0, 0x3D($v1)
    nop
    sb $v0, 0x3D($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a3
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x5
    sh $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800CCF78 GetBattleResultOpcode
# WHAT IT DOES: Opcode 23, btrlt: puts into a variable how the last battle ended.
# HOW: The battle leaves its flags in battleExitFlags.
# Entry: nothing. Exit: goes on.
.section .text.GetBattleResultOpcode, "ax", @progbits
.globl GetBattleResultOpcode
GetBattleResultOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    lui $a2, %hi(battleExitFlags)
    lh $a2, %lo(battleExitFlags)($a2)
    sw $ra, 0x10($sp)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x2
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
