# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D4838 FieldMessageNothing
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.FieldMessageNothing, "ax", @progbits
.globl FieldMessageNothing
FieldMessageNothing:
    jr $ra
     nop

# @routine field 800D4840 ScriptTracePrint
# WHAT IT DOES: Nothing: the place where the trace of the scripts printed a line.
# HOW: It is empty.
# Entry: the line. Exit: nothing.
.section .text.ScriptTracePrint, "ax", @progbits
.globl ScriptTracePrint
ScriptTracePrint:
    jr $ra
     nop

# @routine field 800D4848 ScriptErrorShow
# WHAT IT DOES: Shows an error in a red window of the makers and stops the scripts.
# HOW: The window is number 0 in the middle of the screen. In the Japanese release the routine is empty.
# Entry: the text of the error. Exit: script_error_flag is 1, and script_run_mode keeps the scripts from running.
.section .text.ScriptErrorShow, "ax", @progbits
.globl ScriptErrorShow
ScriptErrorShow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x64
    ori $a2, $zero, 0x64
    ori $a3, $zero, 0x96
    ori $v0, $zero, 0xC
    sw $ra, 0x1C($sp)
    jal DebugWindowOpen
     sw $v0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x7F
    addu $a2, $zero, $zero
    jal DebugWindowColor
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    jal DebugWindowPrint
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(script_error_flag)
    sb $v0, %lo(script_error_flag)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(script_run_mode)
    sb $v0, %lo(script_run_mode)($at)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D48C0 InitFieldMessages
# WHAT IT DOES: Makes the four windows ready for a new field and finds its texts.
# HOW: The script section says where the texts begin; 0 means there are none.
# Entry: nothing. Exit: field_texts is the texts or NULL.
.section .text.InitFieldMessages, "ax", @progbits
.globl InitFieldMessages
InitFieldMessages:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x14($sp)
    lui $at, %hi(openWindowCount)
    sb $zero, %lo(openWindowCount)($at)
.L800D48D8:
    sll $a0, $s0, 16
    jal ResetFieldWindow
     sra $a0, $a0, 16
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800D48D8
     nop
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    lhu $v0, 0x4($v1)
    nop
    beq $v0, $zero, .L800D4920
     addu $v0, $v0, $v1
    lui $at, %hi(field_texts)
    sw $v0, %lo(field_texts)($at)
    j .L800D4928
     nop
.L800D4920:
    lui $at, %hi(field_texts)
    sw $zero, %lo(field_texts)($at)
.L800D4928:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D493C ResetFieldWindow
# WHAT IT DOES: Puts one window back to its first place, size and state.
# HOW: Window 1 lies at the top, the others at the bottom. The eight numbers a text can show are cleared.
# Entry: the window. Exit: nothing.
.section .text.ResetFieldWindow, "ax", @progbits
.globl ResetFieldWindow
ResetFieldWindow:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800D496C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_800832AA)
    sh $v0, %lo(D_800832AA)($at)
    j .L800D4990
     addu $a3, $zero, $zero
.L800D496C:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    ori $v1, $zero, 0x95
    lui $at, %hi(D_8008327A)
    addiu $at, $at, %lo(D_8008327A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addu $a3, $zero, $zero
.L800D4990:
    sll $a0, $t0, 16
    sra $a0, $a0, 16
    lui $v1, %hi(messageVarPlace)
    addiu $v1, $v1, %lo(messageVarPlace)
    sll $v0, $a0, 4
    addu $a2, $v0, $v1
    lui $v1, %hi(messageVarBank)
    addiu $v1, $v1, %lo(messageVarBank)
    sll $v0, $a0, 3
    addu $a1, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    ori $v1, $zero, 0x8
    lui $at, %hi(D_80083278)
    addiu $at, $at, %lo(D_80083278)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x130
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x49
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x6
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8008328D)
    addiu $at, $at, %lo(D_8008328D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8008328F)
    addiu $at, $at, %lo(D_8008328F)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80083290)
    addiu $at, $at, %lo(D_80083290)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80083291)
    addiu $at, $at, %lo(D_80083291)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8008329C)
    addiu $at, $at, %lo(D_8008329C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8008329E)
    addiu $at, $at, %lo(D_8008329E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800D4ABC:
    sb $zero, 0x0($a1)
    sh $zero, 0x0($a2)
    addiu $a2, $a2, 0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800D4ABC
     addiu $a1, $a1, 0x1
    sll $v0, $t0, 16
    sra $a1, $v0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $a1, 1
    lui $at, %hi(window_rest_frames)
    addiu $at, $at, %lo(window_rest_frames)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D4B18
     nop
    lui $a0, %hi(D_800A0FF8)
    addiu $a0, $a0, %lo(D_800A0FF8)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
.L800D4B18:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D4B28 RequestFieldWindowClose
# WHAT IT DOES: Tells a window to close.
# HOW: One that writes, waits for the button or moves a line up begins to shrink. While it opens the answer is 0, so it
#      can be asked again. In the other states nothing happens and the answer is 1.
# Entry: the window. Exit: 0 while it opens, else 1.
.section .text.RequestFieldWindowClose, "ax", @progbits
.globl RequestFieldWindowClose
RequestFieldWindowClose:
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L800D4BB4
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1008)
    addiu $at, $at, %lo(D_800A1008)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D4B84:
    j .L800D4BB8
     addu $v0, $zero, $zero
.L800D4B8C:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x7
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D4BB4:
    ori $v0, $zero, 0x1
.L800D4BB8:
    jr $ra
     nop

# @table field 800A1008 D_800A1008
.section .rodata.D_800A1008, "a", @progbits
.globl D_800A1008
D_800A1008:
    .word .L800D4B84
    .word .L800D4B8C
    .word .L800D4BB4
    .word .L800D4B8C
    .word .L800D4BB4
    .word .L800D4B8C
    .word .L800D4BB4
    .word .L800D4B8C
    .word .L800D4BB4
    .word .L800D4BB4
    .word .L800D4B8C
    .word .L800D4BB4
    .word .L800D4B8C

# @routine field 800D4BC0 SetFieldWindowMode
# WHAT IT DOES: Sets how a window is drawn and whether the player may close it.
# HOW: Stores both.
# Entry: the window, the style, the locks. Exit: nothing.
.section .text.SetFieldWindowMode, "ax", @progbits
.globl SetFieldWindowMode
SetFieldWindowMode:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_8008328D)
    addiu $at, $at, %lo(D_8008328D)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    jr $ra
     nop

# @routine field 800D4BFC CloseAllFieldWindows
# WHAT IT DOES: Closes all windows at once.
# HOW: Clears the state, length, owner and rest of each.
# Entry: nothing. Exit: nothing.
.section .text.CloseAllFieldWindows, "ax", @progbits
.globl CloseAllFieldWindows
CloseAllFieldWindows:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0xFF
    lui $a1, %hi(window_rest_frames)
    addiu $a1, $a1, %lo(window_rest_frames)
    addu $v1, $zero, $zero
.L800D4C10:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    sb $a2, 0x0($at)
    sh $zero, 0x0($a1)
    addiu $a1, $a1, 0x2
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800D4C10
     addiu $v1, $v1, 0x30
    lui $at, %hi(openWindowCount)
    sb $zero, %lo(openWindowCount)($at)
    jr $ra
     nop

# @routine field 800D4C68 PlaceFieldWindow
# WHAT IT DOES: Sets the place and size of a window and keeps it on the screen.
# HOW: It stays between 8 and 312 across and between 8 and 224 down. What lies outside is moved in and traced.
# Entry: the window, its corner, its width and height. Exit: nothing.
.section .text.PlaceFieldWindow, "ax", @progbits
.globl PlaceFieldWindow
PlaceFieldWindow:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sw $s3, 0x1C($sp)
    lhu $s3, 0x38($sp)
    slti $v0, $a1, 0x8
    beq $v0, $zero, .L800D4CD0
     sw $ra, 0x24($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D4CD0
     ori $s1, $zero, 0x8
    lui $a0, %hi(D_800A103C)
    addiu $a0, $a0, %lo(D_800A103C)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800D4CD0:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    addu $a1, $v0, $v1
    slti $v0, $a1, 0x139
    bne $v0, $zero, .L800D4D24
     sll $v0, $s0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D4D1C
     ori $v0, $zero, 0x138
    lui $a0, %hi(D_800A103C)
    addiu $a0, $a0, %lo(D_800A103C)
    jal ScriptTraceValue
     ori $a2, $zero, 0x3
    ori $v0, $zero, 0x138
.L800D4D1C:
    subu $s1, $v0, $s2
    sll $v0, $s0, 16
.L800D4D24:
    sra $a1, $v0, 16
    slti $v0, $a1, 0x8
    beq $v0, $zero, .L800D4D60
     sll $v0, $s0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D4D5C
     ori $s0, $zero, 0x8
    lui $a0, %hi(D_800A104C)
    addiu $a0, $a0, %lo(D_800A104C)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800D4D5C:
    sll $v0, $s0, 16
.L800D4D60:
    sra $v0, $v0, 16
    sll $v1, $s3, 16
    sra $v1, $v1, 16
    addu $a1, $v0, $v1
    slti $v0, $a1, 0xE1
    bne $v0, $zero, .L800D4DAC
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D4DA8
     ori $v0, $zero, 0xE0
    lui $a0, %hi(D_800A104C)
    addiu $a0, $a0, %lo(D_800A104C)
    jal ScriptTraceValue
     ori $a2, $zero, 0x3
    ori $v0, $zero, 0xE0
.L800D4DA8:
    subu $s0, $v0, $s3
.L800D4DAC:
    sll $v1, $s4, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_80083278)
    addiu $at, $at, %lo(D_80083278)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_8008327A)
    addiu $at, $at, %lo(D_8008327A)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $v0
    sh $s2, 0x0($at)
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $v0
    sh $s3, 0x0($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800D4E24 MoveFieldWindow
# WHAT IT DOES: Moves a window by a distance.
# HOW: Adds it to the corner; the edge of the screen is not looked at.
# Entry: the window, the way across, the way down. Exit: nothing.
.section .text.MoveFieldWindow, "ax", @progbits
.globl MoveFieldWindow
MoveFieldWindow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_80083278)
    addiu $at, $at, %lo(D_80083278)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8008327A)
    addiu $at, $at, %lo(D_8008327A)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a2
    lui $at, %hi(D_80083278)
    addiu $at, $at, %lo(D_80083278)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8008327A)
    addiu $at, $at, %lo(D_8008327A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine field 800D4E88 SetFieldWindowHeight
# WHAT IT DOES: Sets the height of a window.
# HOW: Stores it.
# Entry: the window, the height. Exit: nothing.
.section .text.SetFieldWindowHeight, "ax", @progbits
.globl SetFieldWindowHeight
SetFieldWindowHeight:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    jr $ra
     nop

# @routine field 800D4EB4 RunFieldMessage
# WHAT IT DOES: Shows a message in a window, one step a frame, until it is closed.
# HOW: The window's state says what is due: open, write, wait for the button, move the text, close. A window whose lock 1
#      is set stays when the text has ended.
# Entry: the window, the text's number. Exit: 1 when the message is over, else 0.
.section .text.RunFieldMessage, "ax", @progbits
.globl RunFieldMessage
RunFieldMessage:
    addiu $sp, $sp, -0x20
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sw $ra, 0x18($sp)
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800D5214
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1060)
    addiu $at, $at, %lo(D_800A1060)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D4F08:
    andi $a0, $a0, 0xFF
    jal OpenFieldWindow
     andi $a1, $a1, 0xFF
    j .L800D520C
     nop
.L800D4F1C:
    jal GrowFieldWindow
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4F2C:
    jal WriteFieldWindowText
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4F3C:
    jal ScrollFieldWindowLine
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4F4C:
    jal ScrollFieldWindowPage
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4F5C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5214
     andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4FA4:
    andi $v1, $a0, 0xFF
    lui $v0, %hi(window_rest_frames)
    addiu $v0, $v0, %lo(window_rest_frames)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800D4FEC
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D5218
     addu $v0, $zero, $zero
.L800D4FEC:
    addiu $v0, $a1, -0x1
    j .L800D5214
     sh $v0, 0x0($a3)
.L800D4FF8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5214
     andi $v0, $a0, 0xFF
    sll $a1, $v0, 1
    addu $v0, $a1, $v0
    sll $a0, $v0, 4
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $a0
    lh $a2, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800D5054
     nop
    addiu $v1, $v0, 0x6
.L800D5054:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800D5218
     addu $v0, $zero, $zero
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    j .L800D5214
     sh $v0, 0x0($a1)
.L800D50C4:
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800D5218
     addu $v0, $zero, $zero
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5214
     ori $v0, $zero, 0x7
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal ShrinkFieldWindow
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D5134:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5218
     addu $v0, $zero, $zero
    j .L800D51F4
     nop
.L800D515C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5214
     andi $v1, $a0, 0xFF
    sll $a1, $v1, 1
    addu $v1, $a1, $v1
    sll $v1, $v1, 4
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    ori $a0, $zero, 0xC
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x11
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D5218
     addu $v0, $zero, $zero
.L800D51F4:
    jal StartFieldWindowPage
     andi $a0, $a0, 0xFF
    j .L800D5218
     addu $v0, $zero, $zero
.L800D5204:
    jal ShrinkFieldWindow
     andi $a0, $a0, 0xFF
.L800D520C:
    bne $v0, $zero, .L800D5218
     ori $v0, $zero, 0x1
.L800D5214:
    addu $v0, $zero, $zero
.L800D5218:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table field 800A1060 D_800A1060
.section .rodata.D_800A1060, "a", @progbits
.globl D_800A1060
D_800A1060:
    .word .L800D4F08
    .word .L800D4F1C
    .word .L800D4F2C
    .word .L800D4FA4
    .word .L800D4FF8
    .word .L800D5204
    .word .L800D50C4
    .word .L800D5204
    .word .L800D4F3C
    .word .L800D51F4
    .word .L800D5214
    .word .L800D515C
    .word .L800D4F4C
    .word .L800D4F5C
    .word .L800D5134

# @routine field 800D5228 RunFieldQuestion
# WHAT IT DOES: Shows a message with answers and gives the chosen one.
# HOW: As RunFieldMessage. When the text has ended, the keys up and down move the hand between the first and the last
#      line of the answers, with a sound, and the button takes one.
# Entry: the window, the text's number, the first and last line of the answers, where the chosen line is kept.
# Exit: 1 when the question is over, else 0.
.section .text.RunFieldQuestion, "ax", @progbits
.globl RunFieldQuestion
RunFieldQuestion:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sw $s3, 0x24($sp)
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    lw $s1, 0x40($sp)
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800D572C
     addu $s3, $a3, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A10A0)
    addiu $at, $at, %lo(D_800A10A0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D5298:
    andi $a0, $s0, 0xFF
    jal OpenFieldWindow
     andi $a1, $a1, 0xFF
    beq $v0, $zero, .L800D572C
     ori $v0, $zero, 0x1
    j .L800D5730
     nop
.L800D52B4:
    jal GrowFieldWindow
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D52C4:
    jal WriteFieldWindowText
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D52D4:
    jal ScrollFieldWindowLine
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D52E4:
    jal ScrollFieldWindowPage
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D52F4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D572C
     andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D5730
     addu $v0, $zero, $zero
.L800D533C:
    andi $v1, $s0, 0xFF
    lui $v0, %hi(window_rest_frames)
    addiu $v0, $v0, %lo(window_rest_frames)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800D5384
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D5730
     addu $v0, $zero, $zero
.L800D5384:
    addiu $v0, $a1, -0x1
    j .L800D572C
     sh $v0, 0x0($a3)
.L800D5390:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D572C
     andi $v0, $s0, 0xFF
    sll $a1, $v0, 1
    addu $v0, $a1, $v0
    sll $a0, $v0, 4
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $a0
    lh $a2, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800D53EC
     nop
    addiu $v1, $v0, 0x6
.L800D53EC:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800D5730
     addu $v0, $zero, $zero
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    j .L800D572C
     sh $v0, 0x0($a1)
.L800D545C:
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800D5730
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x70($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800D54EC
     andi $v0, $s2, 0xFF
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800D54DC
     nop
    jal PlayQuestionSound
     nop
.L800D54DC:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s1)
.L800D54EC:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x70($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800D5538
     andi $v1, $s3, 0xFF
    lh $v0, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800D5528
     nop
    jal PlayQuestionSound
     nop
.L800D5528:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s1)
.L800D5538:
    lh $v0, 0x0($s1)
    andi $v1, $s2, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800D5550
     andi $v0, $s2, 0xFF
    sh $v0, 0x0($s1)
.L800D5550:
    lh $v1, 0x0($s1)
    andi $v0, $s3, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800D556C
     andi $v1, $s0, 0xFF
    andi $v0, $s3, 0xFF
    sh $v0, 0x0($s1)
.L800D556C:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 4
    ori $v0, $zero, 0x5
    lui $at, %hi(D_80083298)
    addiu $at, $at, %lo(D_80083298)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x0($s1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x6
    lui $at, %hi(D_8008329A)
    addiu $at, $at, %lo(D_8008329A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x80($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5730
     addu $v0, $zero, $zero
    jal PlayQuestionSound
     nop
    ori $v0, $zero, 0x7
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal ShrinkFieldWindow
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D55F0:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5730
     addu $v0, $zero, $zero
    j .L800D56B0
     nop
.L800D5618:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D572C
     andi $v1, $s0, 0xFF
    sll $a1, $v1, 1
    addu $v1, $a1, $v1
    sll $v1, $v1, 4
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    ori $a0, $zero, 0xC
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x11
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D5730
     addu $v0, $zero, $zero
.L800D56B0:
    jal StartFieldWindowPage
     andi $a0, $s0, 0xFF
    j .L800D5730
     addu $v0, $zero, $zero
.L800D56C0:
    jal ShrinkFieldWindow
     andi $a0, $s0, 0xFF
    beq $v0, $zero, .L800D56F4
     andi $v1, $s0, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800D5730
     ori $v0, $zero, 0x1
.L800D56F4:
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800D572C:
    addu $v0, $zero, $zero
.L800D5730:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table field 800A10A0 D_800A10A0
.section .rodata.D_800A10A0, "a", @progbits
.globl D_800A10A0
D_800A10A0:
    .word .L800D5298
    .word .L800D52B4
    .word .L800D52C4
    .word .L800D533C
    .word .L800D5390
    .word .L800D56C0
    .word .L800D545C
    .word .L800D56C0
    .word .L800D52D4
    .word .L800D56B0
    .word .L800D572C
    .word .L800D5618
    .word .L800D52E4
    .word .L800D52F4
    .word .L800D55F0

# @routine field 800D5750 PlayQuestionSound
# WHAT IT DOES: Plays the sound of the hand in a question.
# HOW: Sound 1 from the middle.
# Entry: nothing. Exit: nothing.
.section .text.PlayQuestionSound, "ax", @progbits
.globl PlayQuestionSound
PlayQuestionSound:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0x30
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
