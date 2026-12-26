# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BF2C8 JumpBackOpcode
# WHAT IT DOES: Opcode 12, back: goes back in the script.
# HOW: The length is one byte, counted from the opcode.
# Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
.section .text.JumpBackOpcode, "ax", @progbits
.globl JumpBackOpcode
JumpBackOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $a0, 0x1($v0)
    lhu $v0, 0x0($v1)
    nop
    subu $v0, $v0, $a0
    sh $v0, 0x0($v1)
    jr $ra
     ori $v0, $zero, 0x1

# @routine field 800BF310 JumpBackLongOpcode
# WHAT IT DOES: Opcode 13, lback: goes back in the script by a longer way.
# HOW: The length is two bytes, counted from the opcode.
# Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
.section .text.JumpBackLongOpcode, "ax", @progbits
.globl JumpBackLongOpcode
JumpBackLongOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a0, 0x2($v0)
    lbu $v0, 0x1($v0)
    lhu $v1, 0x0($a1)
    sll $a0, $a0, 8
    or $v0, $v0, $a0
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1
    jr $ra
     sh $v1, 0x0($a1)

# @routine field 800BF360 JumpAheadOpcode
# WHAT IT DOES: Opcode 10, skip: goes forward in the script.
# HOW: The length is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.JumpAheadOpcode, "ax", @progbits
.globl JumpAheadOpcode
JumpAheadOpcode:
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
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800BF3A8 JumpAheadLongOpcode
# WHAT IT DOES: Opcode 11, lskip: goes forward in the script by a longer way.
# HOW: The length is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.JumpAheadLongOpcode, "ax", @progbits
.globl JumpAheadLongOpcode
JumpAheadLongOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a0, 0x2($v0)
    lbu $v1, 0x1($v0)
    lhu $v0, 0x0($a1)
    sll $a0, $a0, 8
    or $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $v0
    addu $v0, $zero, $zero
    jr $ra
     sh $v1, 0x0($a1)

# @routine field 800BF3FC ChangeFieldOpcode
# WHAT IT DOES: Opcode 60, mjump: sends the player to another field.
# HOW: Asks the main loop for it with the place to stand, its triangle and direction, and waits until the
#      loop has done it.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.ChangeFieldOpcode, "ax", @progbits
.globl ChangeFieldOpcode
ChangeFieldOpcode:
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    nop
    lbu $v1, 0x1($a1)
    nop
    beq $v1, $zero, .L800BF428
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BF558
     ori $v0, $zero, 0x2
    j .L800BF594
     ori $v0, $zero, 0x1
.L800BF428:
    ori $v0, $zero, 0x1
    sb $v0, 0x1($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a2, %hi(fieldState)
    lw $a2, %lo(fieldState)($a2)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    sh $zero, 0x26($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x1($v0)
    nop
    sh $v1, 0x2($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x2($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x3($v0)
    nop
    sh $v1, 0x4($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x4($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x5($v0)
    nop
    sh $v1, 0x6($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x6($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x7($v0)
    nop
    sh $v1, 0x22($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x8($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x22($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $a1, $a1, $v0
    lbu $v1, 0x9($a1)
    ori $v0, $zero, 0x1
    j .L800BF594
     sh $v1, 0x24($a2)
.L800BF558:
    lh $v1, 0x26($a1)
    nop
    bne $v1, $v0, .L800BF594
     ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xA
    sh $a0, 0x0($v1)
    sb $zero, 0x1($a1)
.L800BF594:
    jr $ra
     nop

# @routine field 800BF59C PreloadFieldOpcode
# WHAT IT DOES: Opcode D8, pmjmp: names a field whose file is to be read ahead.
# HOW: Two bytes are the number of the field.
# Entry: nothing. Exit: goes on.
.section .text.PreloadFieldOpcode, "ax", @progbits
.globl PreloadFieldOpcode
PreloadFieldOpcode:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v1, $v0
    lbu $a1, 0x1($v0)
    lhu $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0x0($a0)
    lui $at, %hi(preloadField)
    sh $a1, %lo(preloadField)($at)
    lbu $v1, 0x2($v1)
    addiu $v0, $v0, 0x3
    sll $v1, $v1, 8
    or $a1, $a1, $v1
    sh $v0, 0x0($a0)
    lui $at, %hi(preloadField)
    sh $a1, %lo(preloadField)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800BF608 WaitForPreloadOpcode
# WHAT IT DOES: Opcode D9, pmjmp: waits until the field read ahead is in memory.
# HOW: The state of that reading is 2 when it is.
# Entry: nothing. Exit: the turn is over until then.
.section .text.WaitForPreloadOpcode, "ax", @progbits
.globl WaitForPreloadOpcode
WaitForPreloadOpcode:
    lui $v1, %hi(preloadState)
    lh $v1, %lo(preloadState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800BF644
     ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($v1)
.L800BF644:
    jr $ra
     nop

# @routine field 800BF64C StartMinigameOpcode
# WHAT IT DOES: Opcode 20, mgame: starts one of the games beside the story.
# HOW: Asks the main loop for it, with the field to come back to, the place to stand there and an argument for
#      the game, and waits until the loop has done it.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.StartMinigameOpcode, "ax", @progbits
.globl StartMinigameOpcode
StartMinigameOpcode:
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    nop
    lbu $v1, 0x1($a1)
    nop
    beq $v1, $zero, .L800BF678
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800BF7C0
     ori $v0, $zero, 0x2
    j .L800BF7FC
     ori $v0, $zero, 0x1
.L800BF678:
    ori $v0, $zero, 0xC
    sb $v0, 0x1($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a2, %hi(fieldState)
    lw $a2, %lo(fieldState)($a2)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    sh $zero, 0x26($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x1($v0)
    nop
    sh $v1, 0x2($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x2($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x3($v0)
    nop
    sh $v1, 0x4($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x4($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x5($v0)
    nop
    sh $v1, 0x6($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x6($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v1, 0x7($v0)
    nop
    sh $v1, 0x22($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x8($v0)
    nop
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x22($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x9($v0)
    nop
    sh $v0, 0x24($a2)
    lhu $v0, 0x0($a0)
    nop
    addu $a1, $a1, $v0
    lbu $v1, 0xA($a1)
    ori $v0, $zero, 0x1
    j .L800BF7FC
     sb $v1, 0xF2($a2)
.L800BF7C0:
    lh $v1, 0x26($a1)
    nop
    bne $v1, $v0, .L800BF7FC
     ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xB
    sh $a0, 0x0($v1)
    sb $zero, 0x1($a1)
.L800BF7FC:
    jr $ra
     nop

# @routine field 800BF804 StartBattleOpcode
# WHAT IT DOES: Opcode 70, batle: starts a battle.
# HOW: Closes the windows, asks the main loop for the battle and waits until it is over.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.StartBattleOpcode, "ax", @progbits
.globl StartBattleOpcode
StartBattleOpcode:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v1, 0x1($a0)
    nop
    beq $v1, $zero, .L800BF834
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800BF87C
     ori $v0, $zero, 0x1
    j .L800BF8C8
     nop
.L800BF834:
    jal CloseAllFieldWindows
     nop
    ori $v0, $zero, 0x2
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x2
    jal ReadFieldArgumentWord
     sb $v0, 0x1($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(closeWindowsPending)
    sb $v1, %lo(closeWindowsPending)($at)
    sh $v0, 0x2($a0)
    ori $v0, $zero, 0x1
    j .L800BF8C8
     sh $zero, 0x26($a0)
.L800BF87C:
    lh $v0, 0x26($a0)
    nop
    bne $v0, $v1, .L800BF8C8
     ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($v1)
    sb $zero, 0x1($a0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    addu $v0, $zero, $zero
    sh $zero, 0x26($v1)
.L800BF8C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
