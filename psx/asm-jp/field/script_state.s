# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BFF80 RunTutorialOpcode
# WHAT IT DOES: Opcode 21, tutor: runs a tutorial in the menu.
# HOW: The tutorial is an extra block of the script file. Closes the windows, asks the main loop for the menu and waits
#      until it is left.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.RunTutorialOpcode, "ax", @progbits
.globl RunTutorialOpcode
RunTutorialOpcode:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v1, 0x1($a0)
    nop
    bne $v1, $zero, .L800C0018
     ori $v0, $zero, 0x9
    sb $v0, 0x1($a0)
    ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    sll $v1, $v1, 1
    sh $v0, 0x2($a0)
    sh $zero, 0x26($a0)
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(closeWindowsPending)
    sb $v1, %lo(closeWindowsPending)($at)
    addu $v0, $v0, $a0
    lbu $a0, 0x1($v0)
    jal GetScriptBlockOffset
     nop
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v1, $v0, $v1
    lui $at, %hi(fieldTutorialScript)
    sw $v1, %lo(fieldTutorialScript)($at)
    j .L800C006C
     ori $v0, $zero, 0x1
.L800C0018:
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L800C006C
     ori $v0, $zero, 0x1
    lh $v1, 0x26($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C006C
     ori $v0, $zero, 0x1
    sb $zero, 0x1($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $zero, 0x26($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
.L800C006C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C007C LockMusicOpcode
# WHAT IT DOES: Opcode F5, mulck: locks the music, or lets it be changed again.
# HOW: While it is locked the opcodes for music do nothing.
# Entry: nothing. Exit: goes on.
.section .text.LockMusicOpcode, "ax", @progbits
.globl LockMusicOpcode
LockMusicOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x0($a0)
    lbu $v0, 0x1($v0)
    addiu $v1, $v1, 0x2
    lui $at, %hi(musicLocked)
    sb $v0, %lo(musicLocked)($at)
    addu $v0, $zero, $zero
    jr $ra
     sh $v1, 0x0($a0)

# @routine field 800C00C8 SetBackgroundMovieOpcode
# WHAT IT DOES: Opcode 27, bgmovie: says whether a movie is the background.
# HOW: Puts the argument in the state of the field.
# Entry: nothing. Exit: goes on.
.section .text.SetBackgroundMovieOpcode, "ax", @progbits
.globl SetBackgroundMovieOpcode
SetBackgroundMovieOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x3A($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C0144 SetScriptFlagOpcode
# WHAT IT DOES: Opcode 61, scrlo: sets a mark in the state of the field.
# HOW: Puts the argument there. What the mark does is not known.
# Entry: nothing. Exit: goes on.
.section .text.SetScriptFlagOpcode, "ax", @progbits
.globl SetScriptFlagOpcode
SetScriptFlagOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x37($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C01C0 AskForDiscOpcode
# WHAT IT DOES: Opcode 0E, dskcg: asks for another disc.
# HOW: Asks the main loop for it and waits until the disc is in.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.AskForDiscOpcode, "ax", @progbits
.globl AskForDiscOpcode
AskForDiscOpcode:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lbu $v1, 0x1($a0)
    nop
    beq $v1, $zero, .L800C01F0
     ori $v0, $zero, 0xD
    ori $v0, $zero, 0xD
    beq $v1, $v0, .L800C023C
     ori $v0, $zero, 0x2
    j .L800C0278
     ori $v0, $zero, 0x1
.L800C01F0:
    sb $v0, 0x1($a0)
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
    nop
    lui $at, %hi(requiredDisc)
    sb $v1, %lo(requiredDisc)($at)
    j .L800C0278
     ori $v0, $zero, 0x1
.L800C023C:
    lh $v1, 0x26($a0)
    nop
    bne $v1, $v0, .L800C0278
     ori $v0, $zero, 0x1
    sb $zero, 0x1($a0)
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
.L800C0278:
    jr $ra
     nop

# @routine field 800C0280 LockPlayerOpcode
# WHAT IT DOES: Opcode 33, uc: takes the player's model away from the keys, or gives it back.
# HOW: Notes the lock twice. When it ends, the model's animation is free again.
# Entry: nothing. Exit: goes on.
.section .text.LockPlayerOpcode, "ax", @progbits
.globl LockPlayerOpcode
LockPlayerOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x32($v1)
    lui $at, %hi(scriptLocksPlayer)
    sb $v0, %lo(scriptLocksPlayer)($at)
    lui $v0, %hi(scriptLocksPlayer)
    lbu $v0, %lo(scriptLocksPlayer)($v0)
    lui $a0, %hi(scriptPlace)
    addiu $a0, $a0, %lo(scriptPlace)
    bne $v0, $zero, .L800C0308
     addiu $sp, $sp, -0x8
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lh $v0, 0x2A($v0)
    nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800C0308:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C033C SwitchEncountersOpcode
# WHAT IT DOES: Opcode 71, btlon: switches the battles of the field off or on.
# HOW: Puts the argument in the state of the field; 0 is on.
# Entry: nothing. Exit: goes on.
.section .text.SwitchEncountersOpcode, "ax", @progbits
.globl SwitchEncountersOpcode
SwitchEncountersOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x3B($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C03B8 HideMapOpcode
# WHAT IT DOES: Opcode 69, mpdsp: hides the background or shows it.
# HOW: Puts the argument in the state of the field; 0 shows it.
# Entry: nothing. Exit: goes on.
.section .text.HideMapOpcode, "ax", @progbits
.globl HideMapOpcode
HideMapOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x38($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C0434 SwitchMovieCameraOpcode
# WHAT IT DOES: Opcode FB, mvcam: says whether the view follows a movie's camera.
# HOW: Puts the argument in the state of the field; 0 lets it follow.
# Entry: nothing. Exit: goes on.
.section .text.SwitchMovieCameraOpcode, "ax", @progbits
.globl SwitchMovieCameraOpcode
SwitchMovieCameraOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x39($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C04B0 GameOverOpcode
# WHAT IT DOES: Opcode FF, gmovr: ends the game.
# HOW: Asks the main loop for it. The script never goes on from here.
# Entry: nothing. Exit: the turn is over.
.section .text.GameOverOpcode, "ax", @progbits
.globl GameOverOpcode
GameOverOpcode:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $v1, $zero, 0x1A
    sb $v1, 0x1($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sh $zero, 0x26($v0)
    jr $ra
     ori $v0, $zero, 0x1
