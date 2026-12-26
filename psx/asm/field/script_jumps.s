# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C3EA0 JumpBackOpcode
# WHAT IT DOES: Opcode 12, back: goes back in the script.
# HOW: The length is one byte, counted from the opcode.
# Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
.section .text.JumpBackOpcode, "ax", @progbits
.globl JumpBackOpcode
JumpBackOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3EC8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0820)
    addiu $a0, $a0, %lo(D_800A0820)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C3EC8:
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
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C3F1C JumpBackLongOpcode
# WHAT IT DOES: Opcode 13, lback: goes back in the script by a longer way.
# HOW: The length is two bytes, counted from the opcode.
# Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
.section .text.JumpBackLongOpcode, "ax", @progbits
.globl JumpBackLongOpcode
JumpBackLongOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3F44
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0828)
    addiu $a0, $a0, %lo(D_800A0828)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C3F44:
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
    sh $v1, 0x0($a1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C3FA0 JumpAheadOpcode
# WHAT IT DOES: Opcode 10, skip: goes forward in the script.
# HOW: The length is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.JumpAheadOpcode, "ax", @progbits
.globl JumpAheadOpcode
JumpAheadOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3FC8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0830)
    addiu $a0, $a0, %lo(D_800A0830)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C3FC8:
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
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C401C JumpAheadLongOpcode
# WHAT IT DOES: Opcode 11, lskip: goes forward in the script by a longer way.
# HOW: The length is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.JumpAheadLongOpcode, "ax", @progbits
.globl JumpAheadLongOpcode
JumpAheadLongOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4044
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0838)
    addiu $a0, $a0, %lo(D_800A0838)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C4044:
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
    sh $v1, 0x0($a1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C40A4 ChangeFieldOpcode
# WHAT IT DOES: Opcode 60, mjump: sends the player to another field.
# HOW: Asks the main loop for it with the place to stand, its triangle and direction, and waits until the
#      loop has done it.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.ChangeFieldOpcode, "ax", @progbits
.globl ChangeFieldOpcode
ChangeFieldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C40CC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0840)
    addiu $a0, $a0, %lo(D_800A0840)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C40CC:
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    nop
    lbu $v1, 0x1($a1)
    nop
    beq $v1, $zero, .L800C40F8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C4228
     ori $v0, $zero, 0x2
    j .L800C4268
     nop
.L800C40F8:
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
    j .L800C42A0
     sh $v1, 0x24($a2)
.L800C4228:
    lh $v1, 0x26($a1)
    nop
    bne $v1, $v0, .L800C4268
     nop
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
    j .L800C42A0
     sb $zero, 0x1($a1)
.L800C4268:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C42A0
     ori $v0, $zero, 0x1
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    lui $a0, %hi(D_800A0848)
    addiu $a0, $a0, %lo(D_800A0848)
    lbu $a1, 0x1($v0)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    ori $v0, $zero, 0x1
.L800C42A0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C42B0 PreloadFieldOpcode
# WHAT IT DOES: Opcode D8, pmjmp: names a field whose file is to be read ahead.
# HOW: Two bytes are the number of the field.
# Entry: nothing. Exit: goes on.
.section .text.PreloadFieldOpcode, "ax", @progbits
.globl PreloadFieldOpcode
PreloadFieldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C42D8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0854)
    addiu $a0, $a0, %lo(D_800A0854)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C42D8:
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
    addu $v0, $zero, $zero
    lui $at, %hi(preloadField)
    sh $a1, %lo(preloadField)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4350 WaitForPreloadOpcode
# WHAT IT DOES: Opcode D9, pmjmp: waits until the field read ahead is in memory.
# HOW: The state of that reading is 2 when it is.
# Entry: nothing. Exit: the turn is over until then.
.section .text.WaitForPreloadOpcode, "ax", @progbits
.globl WaitForPreloadOpcode
WaitForPreloadOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C4378
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0854)
    addiu $a0, $a0, %lo(D_800A0854)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C4378:
    lui $v1, %hi(preloadState)
    lh $v1, %lo(preloadState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C43B4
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
.L800C43B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C43C4 StartMinigameOpcode
# WHAT IT DOES: Opcode 20, mgame: starts one of the games beside the story.
# HOW: Asks the main loop for it, with the field to come back to, the place to stand there and an argument for
#      the game, and waits until the loop has done it.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.StartMinigameOpcode, "ax", @progbits
.globl StartMinigameOpcode
StartMinigameOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C43EC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A085C)
    addiu $a0, $a0, %lo(D_800A085C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C43EC:
    lui $a1, %hi(fieldState)
    lw $a1, %lo(fieldState)($a1)
    nop
    lbu $v1, 0x1($a1)
    nop
    beq $v1, $zero, .L800C4418
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800C4560
     ori $v0, $zero, 0x2
    j .L800C459C
     ori $v0, $zero, 0x1
.L800C4418:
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
    j .L800C459C
     sb $v1, 0xF2($a2)
.L800C4560:
    lh $v1, 0x26($a1)
    nop
    bne $v1, $v0, .L800C459C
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
.L800C459C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C45AC StartBattleOpcode
# WHAT IT DOES: Opcode 70, batle: starts a battle.
# HOW: Closes the windows, asks the main loop for the battle and waits until it is over.
# Entry: nothing. Exit: the turn is over until the command is carried out.
.section .text.StartBattleOpcode, "ax", @progbits
.globl StartBattleOpcode
StartBattleOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C45D4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0864)
    addiu $a0, $a0, %lo(D_800A0864)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C45D4:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lbu $v1, 0x1($a0)
    nop
    beq $v1, $zero, .L800C4600
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C4648
     ori $v0, $zero, 0x1
    j .L800C4694
     nop
.L800C4600:
    jal CloseAllFieldWindows
     nop
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $v0, $zero, 0x2
    jal ReadFieldArgumentWord
     sb $v0, 0x1($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(closeWindowsPending)
    sb $v1, %lo(closeWindowsPending)($at)
    sh $v0, 0x2($a0)
    ori $v0, $zero, 0x1
    j .L800C4694
     sh $zero, 0x26($a0)
.L800C4648:
    lh $v0, 0x26($a0)
    nop
    bne $v0, $v1, .L800C4694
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
.L800C4694:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
