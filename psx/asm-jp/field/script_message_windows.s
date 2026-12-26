# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C5464 ShowMessageOpcode
# WHAT IT DOES: Opcode 40, mes: shows a message in a window.
# HOW: The arguments are the window and the text. The message runs on by one step each turn.
# Entry: nothing. Exit: goes on when the message is over, else the turn is over.
.section .text.ShowMessageOpcode, "ax", @progbits
.globl ShowMessageOpcode
ShowMessageOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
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
    bne $v0, $zero, .L800C54C4
     addu $v0, $zero, $zero
    j .L800C54E8
     ori $v0, $zero, 0x1
.L800C54C4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
.L800C54E8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C54FC SetMapNameOpcode
# WHAT IT DOES: Opcode 43, mpnam: sets the name of the place that the menu shows.
# HOW: The argument is a text of the field.
# Entry: nothing. Exit: goes on.
.section .text.SetMapNameOpcode, "ax", @progbits
.globl SetMapNameOpcode
SetMapNameOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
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

# @routine field 800C5574 AskQuestionOpcode
# WHAT IT DOES: Opcode 48, ask: shows a question in a window and gives a variable the number of the line chosen.
# HOW: The arguments are the window, the text and the first and last line that can be chosen. The variable is read and
#      written each turn, so it holds the line the hand is at. The player stands still until the answer is given,
#      then the lock a script last set holds again.
# Entry: nothing. Exit: goes on when the question is answered, else the turn is over.
.section .text.AskQuestionOpcode, "ax", @progbits
.globl AskQuestionOpcode
AskQuestionOpcode:
    addiu $sp, $sp, -0x30
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x6
    sw $ra, 0x2C($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x28($sp)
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
    bne $v0, $zero, .L800C560C
     ori $a0, $zero, 0x2
    lbu $a2, 0x18($sp)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x6
    ori $v0, $zero, 0x1
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    ori $v1, $zero, 0x1
    j .L800C5654
     sb $v1, 0x32($a0)
.L800C560C:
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
.L800C5654:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800C5668 CloseWindowOpcode
# WHAT IT DOES: Opcode 2E, wcls!: closes a window and waits until it is gone.
# HOW: Tells the window to close and lets it run on by one step, whoever opened it.
# Entry: nothing. Exit: goes on when the window belongs to nobody, else the turn is over.
.section .text.CloseWindowOpcode, "ax", @progbits
.globl CloseWindowOpcode
CloseWindowOpcode:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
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
    beq $v1, $v0, .L800C56E4
     addu $v0, $zero, $zero
    jal RequestFieldWindowClose
     addu $a0, $a1, $zero
    addu $a0, $s0, $zero
    jal RunFieldMessage
     addu $a1, $zero, $zero
    j .L800C56F4
     ori $v0, $zero, 0x1
.L800C56E4:
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
.L800C56F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C5708 ResizeWindowOpcode
# WHAT IT DOES: Opcode 2F, wsizw: gives a window its place and size as soon as it is free.
# HOW: While the entity itself has the window open it is told to close. While another has it the entity waits.
# Entry: nothing. Exit: goes on when the window is placed, else the turn is over.
.section .text.ResizeWindowOpcode, "ax", @progbits
.globl ResizeWindowOpcode
ResizeWindowOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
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
    bne $v1, $v0, .L800C5778
     nop
    jal SetWindowOpcode
     nop
    j .L800C5798
     nop
.L800C5778:
    bne $v1, $a1, .L800C5798
     ori $v0, $zero, 0x1
    jal RequestFieldWindowClose
     nop
    addu $a0, $s0, $zero
    jal RunFieldMessage
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
.L800C5798:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C57AC SetWindowOpcode
# WHAT IT DOES: Opcode 50, wsize: gives a window its place and size.
# HOW: The arguments are the window, then x, y, width and height, two bytes each.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowOpcode, "ax", @progbits
.globl SetWindowOpcode
SetWindowOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x9($v0)
    lbu $t0, 0x8($v0)
    lbu $a1, 0x2($v0)
    lbu $a2, 0x4($v0)
    lbu $t1, 0x5($v0)
    lbu $a3, 0x6($v0)
    lbu $t2, 0x7($v0)
    lbu $a0, 0x1($v0)
    sll $v1, $v1, 8
    or $t0, $t0, $v1
    sll $t0, $t0, 16
    sra $t0, $t0, 16
    sll $t1, $t1, 8
    or $a2, $a2, $t1
    sll $t2, $t2, 8
    or $a3, $a3, $t2
    sll $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a2, $a2, 16
    lbu $v1, 0x3($v0)
    sra $a3, $a3, 16
    sw $t0, 0x10($sp)
    sll $v1, $v1, 8
    or $a1, $a1, $v1
    sll $a1, $a1, 16
    jal PlaceFieldWindow
     sra $a1, $a1, 16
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

# @routine field 800C5888 SetWindowRowsOpcode
# WHAT IT DOES: Opcode 55, wrow: gives a window the height for a number of lines.
# HOW: A line is 16 high, the border 9.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowRowsOpcode, "ax", @progbits
.globl SetWindowRowsOpcode
SetWindowRowsOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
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

# @routine field 800C590C MoveWindowOpcode
# WHAT IT DOES: Opcode 51, wmove: moves a window.
# HOW: The arguments are the window and the way across and down, two bytes each.
# Entry: nothing. Exit: goes on.
.section .text.MoveWindowOpcode, "ax", @progbits
.globl MoveWindowOpcode
MoveWindowOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x3($v1)
    lbu $a1, 0x2($v1)
    lbu $a2, 0x4($v1)
    lbu $a0, 0x1($v1)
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

# @routine field 800C59B4 ResetWindowOpcode
# WHAT IT DOES: Opcode 53, wrest: puts a window back to its usual place, size and state.
# HOW: The argument is the window.
# Entry: nothing. Exit: goes on.
.section .text.ResetWindowOpcode, "ax", @progbits
.globl ResetWindowOpcode
ResetWindowOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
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

# @routine field 800C5A30 RequestWindowCloseOpcode
# WHAT IT DOES: Opcode 54, wclse: tells a window to close.
# HOW: The argument is the window.
# Entry: nothing. Exit: goes on when the window is closed, else the turn is over.
.section .text.RequestWindowCloseOpcode, "ax", @progbits
.globl RequestWindowCloseOpcode
RequestWindowCloseOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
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
    bne $v0, $zero, .L800C5A8C
     addu $v0, $zero, $zero
    j .L800C5AB0
     ori $v0, $zero, 0x1
.L800C5A8C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    nop
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
.L800C5AB0:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C5AC4 SetWindowModeOpcode
# WHAT IT DOES: Opcode 52, wmode: says how a window is drawn and whether the player can close it.
# HOW: The arguments are the window, its look and the way it closes.
# Entry: nothing. Exit: goes on.
.section .text.SetWindowModeOpcode, "ax", @progbits
.globl SetWindowModeOpcode
SetWindowModeOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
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
