# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CAF60 ShowMessageOpcode
# WHAT IT DOES: Opcode 40, mes: shows a message in a window.
# HOW: The arguments are the window and the text. The message runs on by one step each turn.
# Entry: nothing. Exit: goes on when the message is over, else the turn is over.
.section .text.ShowMessageOpcode, "ax", @progbits
.globl ShowMessageOpcode
ShowMessageOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CAF8C
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0AA8)
    addiu $a0, $a0, %lo(D_800A0AA8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CAF8C:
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
    lbu $a0, 0x1($v0)
    lbu $a1, 0x2($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    jal RunFieldMessage
     nop
    bne $v0, $zero, .L800CAFE4
     addu $v0, $zero, $zero
    j .L800CB008
     ori $v0, $zero, 0x1
.L800CAFE4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
.L800CB008:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB01C SetMapNameOpcode
# WHAT IT DOES: Opcode 43, mpnam: sets the name of the place that the menu shows.
# HOW: The argument is a text of the field.
# Entry: nothing. Exit: goes on.
.section .text.SetMapNameOpcode, "ax", @progbits
.globl SetMapNameOpcode
SetMapNameOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB044
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0AAC)
    addiu $a0, $a0, %lo(D_800A0AAC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CB044:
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
    lbu $a0, 0x1($v0)
    jal SetMapName
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB0B8 AskQuestionOpcode
# WHAT IT DOES: Opcode 48, ask: shows a question in a window and gives a variable the number of the line chosen.
# HOW: The arguments are the window, the text and the first and last line that can be chosen. The variable is read and
#      written each turn, so it holds the line the hand is at. The player stands still until the answer is given,
#      then the lock a script last set holds again.
# Entry: nothing. Exit: goes on when the question is answered, else the turn is over.
.section .text.AskQuestionOpcode, "ax", @progbits
.globl AskQuestionOpcode
AskQuestionOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB0E4
     sw $s0, 0x28($sp)
    lui $a0, %hi(D_800A0AB4)
    addiu $a0, $a0, %lo(D_800A0AB4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800CB0E4:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    andi $v0, $v0, 0xFF
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    sh $v0, 0x18($sp)
    addu $v1, $v1, $a0
    lbu $a0, 0x2($v1)
    lbu $a1, 0x3($v1)
    lbu $a2, 0x4($v1)
    lbu $a3, 0x5($v1)
    addiu $v0, $sp, 0x18
    jal RunFieldQuestion
     sw $v0, 0x10($sp)
    bne $v0, $zero, .L800CB170
     ori $a0, $zero, 0x2
    lbu $a2, 0x18($sp)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x6
    ori $v0, $zero, 0x1
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    ori $v1, $zero, 0x1
    j .L800CB1B8
     sb $v1, 0x32($a0)
.L800CB170:
    lbu $a2, 0x18($sp)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x6
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $v0, %hi(scriptLocksPlayer)
    lbu $v0, %lo(scriptLocksPlayer)($v0)
    nop
    sb $v0, 0x32($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x7
    sh $v1, 0x0($a0)
.L800CB1B8:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800CB1CC CloseWindowOpcode
# WHAT IT DOES: Opcode 2E, wcls!: closes a window and waits until it is gone.
# HOW: Tells the window to close and lets it run on by one step, whoever opened it.
# Entry: nothing. Exit: goes on when the window belongs to nobody, else the turn is over.
.section .text.CloseWindowOpcode, "ax", @progbits
.globl CloseWindowOpcode
CloseWindowOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB1F8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0AB8)
    addiu $a0, $a0, %lo(D_800A0AB8)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800CB1F8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $a0, $v0, $v1
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x1($v0)
    nop
    addu $a1, $s0, $zero
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800CB268
     addu $v0, $zero, $zero
    jal RequestFieldWindowClose
     addu $a0, $a1, $zero
    addu $a0, $s0, $zero
    jal RunFieldMessage
     addu $a1, $zero, $zero
    j .L800CB278
     ori $v0, $zero, 0x1
.L800CB268:
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
.L800CB278:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CB28C ResizeWindowOpcode
# WHAT IT DOES: Opcode 2F, wsizw: gives a window its place and size as soon as it is free.
# HOW: While the entity itself has the window open it is told to close. While another has it the entity waits.
# Entry: nothing. Exit: goes on when the window is placed, else the turn is over.
.section .text.ResizeWindowOpcode, "ax", @progbits
.globl ResizeWindowOpcode
ResizeWindowOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB2B8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0AC0)
    addiu $a0, $a0, %lo(D_800A0AC0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CB2B8:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x1($v0)
    nop
    addu $a0, $s0, $zero
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800CB320
     nop
    jal SetWindowOpcode
     nop
    j .L800CB340
     nop
.L800CB320:
    bne $v1, $a1, .L800CB340
     ori $v0, $zero, 0x1
    jal RequestFieldWindowClose
     nop
    addu $a0, $s0, $zero
    jal RunFieldMessage
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
.L800CB340:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CB354 SetWindowOpcode
# WHAT IT DOES: Opcode 50, wsize: gives a window its place and size.
# HOW: The arguments are the window, then x, y, width and height, two bytes each.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowOpcode, "ax", @progbits
.globl SetWindowOpcode
SetWindowOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB37C
     sw $ra, 0x20($sp)
    lui $a0, %hi(D_800A0AC8)
    addiu $a0, $a0, %lo(D_800A0AC8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CB37C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $t0, %hi(fieldScript)
    lw $t0, %lo(fieldScript)($t0)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $t0, $t0, $v0
    lbu $a0, 0x1($t0)
    lbu $v0, 0x3($t0)
    lbu $a1, 0x2($t0)
    lbu $v1, 0x8($t0)
    lbu $a2, 0x4($t0)
    lbu $a3, 0x6($t0)
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    sll $a1, $a1, 16
    lbu $v0, 0x9($t0)
    sra $a1, $a1, 16
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    lbu $v0, 0x5($t0)
    lbu $t0, 0x7($t0)
    sra $v1, $v1, 16
    sw $v1, 0x10($sp)
    sll $v0, $v0, 8
    or $a2, $a2, $v0
    sll $t0, $t0, 8
    or $a3, $a3, $t0
    sll $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a2, $a2, 16
    jal PlaceFieldWindow
     sra $a3, $a3, 16
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xA
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CB450 SetWindowRowsOpcode
# WHAT IT DOES: Opcode 55, wrow: gives a window the height for a number of lines.
# HOW: A line is 16 high, the border 9.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowRowsOpcode, "ax", @progbits
.globl SetWindowRowsOpcode
SetWindowRowsOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB478
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0AD0)
    addiu $a0, $a0, %lo(D_800A0AD0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CB478:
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
    lbu $a1, 0x2($v0)
    lbu $a0, 0x1($v0)
    sll $a1, $a1, 4
    jal SetFieldWindowHeight
     ori $a1, $a1, 0x9
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x3
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB4F8 MoveWindowOpcode
# WHAT IT DOES: Opcode 51, wmove: moves a window.
# HOW: The arguments are the window and the way across and down, two bytes each.
# Entry: nothing. Exit: goes on.
.section .text.MoveWindowOpcode, "ax", @progbits
.globl MoveWindowOpcode
MoveWindowOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB520
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0AD8)
    addiu $a0, $a0, %lo(D_800A0AD8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800CB520:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lbu $a0, 0x1($v1)
    lbu $v0, 0x3($v1)
    lbu $a1, 0x2($v1)
    lbu $a2, 0x4($v1)
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    sll $a1, $a1, 16
    lbu $v0, 0x5($v1)
    sra $a1, $a1, 16
    sll $v0, $v0, 8
    or $a2, $a2, $v0
    sll $a2, $a2, 16
    jal MoveFieldWindow
     sra $a2, $a2, 16
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x6
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB5C0 ResetWindowOpcode
# WHAT IT DOES: Opcode 53, wrest: puts a window back to its usual place, size and state.
# HOW: The argument is the window.
# Entry: nothing. Exit: goes on.
.section .text.ResetWindowOpcode, "ax", @progbits
.globl ResetWindowOpcode
ResetWindowOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB5E8
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0AE0)
    addiu $a0, $a0, %lo(D_800A0AE0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CB5E8:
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
    lbu $a0, 0x1($v0)
    jal ResetFieldWindow
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB660 RequestWindowCloseOpcode
# WHAT IT DOES: Opcode 54, wclse: tells a window to close.
# HOW: The argument is the window.
# Entry: nothing. Exit: goes on when the window is closed, else the turn is over.
.section .text.RequestWindowCloseOpcode, "ax", @progbits
.globl RequestWindowCloseOpcode
RequestWindowCloseOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB68C
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0AE8)
    addiu $a0, $a0, %lo(D_800A0AE8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CB68C:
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
    lbu $a0, 0x1($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    jal RequestFieldWindowClose
     nop
    bne $v0, $zero, .L800CB6E0
     addu $v0, $zero, $zero
    j .L800CB704
     ori $v0, $zero, 0x1
.L800CB6E0:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
.L800CB704:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CB718 SetWindowModeOpcode
# WHAT IT DOES: Opcode 52, wmode: says how a window is drawn and whether the player can close it.
# HOW: The arguments are the window, its look and the way it closes.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowModeOpcode, "ax", @progbits
.globl SetWindowModeOpcode
SetWindowModeOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB740
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0AF0)
    addiu $a0, $a0, %lo(D_800A0AF0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CB740:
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
    lbu $a0, 0x1($v0)
    lbu $a1, 0x2($v0)
    lbu $a2, 0x3($v0)
    jal SetFieldWindowMode
     nop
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
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
