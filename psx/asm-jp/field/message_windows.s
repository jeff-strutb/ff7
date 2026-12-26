# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D0240 FieldMessageNothing
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.FieldMessageNothing, "ax", @progbits
.globl FieldMessageNothing
FieldMessageNothing:
    jr $ra
     nop

# @routine field 800D0248 ScriptTracePrint
# WHAT IT DOES: Nothing: the place where the trace of the scripts printed a line.
# HOW: It is empty.
# Entry: the line. Exit: nothing.
.section .text.ScriptTracePrint, "ax", @progbits
.globl ScriptTracePrint
ScriptTracePrint:
    jr $ra
     nop

# @routine field 800D0250 ScriptErrorShow
# WHAT IT DOES: Shows an error in a red window of the makers and stops the scripts.
# HOW: The window is number 0 in the middle of the screen. In the Japanese release the routine is empty.
# Entry: the text of the error. Exit: script_error_flag is 1, and script_run_mode keeps the scripts from running.
.section .text.ScriptErrorShow, "ax", @progbits
.globl ScriptErrorShow
ScriptErrorShow:
    jr $ra
     nop

# @routine field 800CD3CC InitFieldMessages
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
.L800CD3E4:
    sll $a0, $s0, 16
    jal ResetFieldWindow
     sra $a0, $a0, 16
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800CD3E4
     nop
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    lhu $v0, 0x4($v1)
    nop
    beq $v0, $zero, .L800CD42C
     addu $v0, $v0, $v1
    lui $at, %hi(field_texts)
    sw $v0, %lo(field_texts)($at)
    j .L800CD434
     nop
.L800CD42C:
    lui $at, %hi(field_texts)
    sw $zero, %lo(field_texts)($at)
.L800CD434:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CD448 ResetFieldWindow
# WHAT IT DOES: Puts one window back to its first place, size and state.
# HOW: Window 1 lies at the top, the others at the bottom. The eight numbers a text can show are cleared.
# Entry: the window. Exit: nothing.
.section .text.ResetFieldWindow, "ax", @progbits
.globl ResetFieldWindow
ResetFieldWindow:
    addu $t0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800CD474
     sll $v0, $a0, 1
    ori $v0, $zero, 0x8
    lui $at, %hi(D_80082902)
    sh $v0, %lo(D_80082902)($at)
    j .L800CD494
     addu $a3, $zero, $zero
.L800CD474:
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    ori $v1, $zero, 0x95
    lui $at, %hi(D_800828D2)
    addiu $at, $at, %lo(D_800828D2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addu $a3, $zero, $zero
.L800CD494:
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
    lui $at, %hi(D_800828D0)
    addiu $at, $at, %lo(D_800828D0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x130
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x49
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x6
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828E5)
    addiu $at, $at, %lo(D_800828E5)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800828E7)
    addiu $at, $at, %lo(D_800828E7)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800828E8)
    addiu $at, $at, %lo(D_800828E8)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800828E9)
    addiu $at, $at, %lo(D_800828E9)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_800828F4)
    addiu $at, $at, %lo(D_800828F4)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828F6)
    addiu $at, $at, %lo(D_800828F6)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828FA)
    addiu $at, $at, %lo(D_800828FA)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800CD5C0:
    sb $zero, 0x0($a1)
    sh $zero, 0x0($a2)
    addiu $a2, $a2, 0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800CD5C0
     addiu $a1, $a1, 0x1
    sll $v0, $t0, 16
    sra $v0, $v0, 15
    lui $at, %hi(window_rest_frames)
    addiu $at, $at, %lo(window_rest_frames)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jr $ra
     nop

# @routine field 800CD5FC RequestFieldWindowClose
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
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L800CD688
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0494)
    addiu $at, $at, %lo(D_800A0494)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CD658:
    j .L800CD68C
     addu $v0, $zero, $zero
.L800CD660:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x7
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CD688:
    ori $v0, $zero, 0x1
.L800CD68C:
    jr $ra
     nop

# @table field 800A0494 D_800A0494
.section .rodata.D_800A0494, "a", @progbits
.globl D_800A0494
D_800A0494:
    .word .L800CD658
    .word .L800CD660
    .word .L800CD688
    .word .L800CD660
    .word .L800CD688
    .word .L800CD660
    .word .L800CD688
    .word .L800CD660
    .word .L800CD688
    .word .L800CD688
    .word .L800CD660
    .word .L800CD688
    .word .L800CD660

# @routine field 800CD694 SetFieldWindowMode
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
    lui $at, %hi(D_800828E5)
    addiu $at, $at, %lo(D_800828E5)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $at, %hi(D_800828FA)
    addiu $at, $at, %lo(D_800828FA)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    jr $ra
     nop

# @routine field 800CD6D0 CloseAllFieldWindows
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
.L800CD6E4:
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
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
    bne $v0, $zero, .L800CD6E4
     addiu $v1, $v1, 0x30
    lui $at, %hi(openWindowCount)
    sb $zero, %lo(openWindowCount)($at)
    jr $ra
     nop

# @routine field 800CD73C PlaceFieldWindow
# WHAT IT DOES: Sets the place and size of a window and keeps it on the screen.
# HOW: It stays between 8 and 312 across and between 8 and 224 down. What lies outside is moved in and traced.
# Entry: the window, its corner, its width and height. Exit: nothing.
.section .text.PlaceFieldWindow, "ax", @progbits
.globl PlaceFieldWindow
PlaceFieldWindow:
    addu $t0, $a1, $zero
    addu $t1, $a2, $zero
    lw $t2, 0x10($sp)
    addu $t3, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    beq $a1, $zero, .L800CD764
     addu $t4, $t2, $zero
    ori $t0, $zero, 0x8
.L800CD764:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x139
    bne $v0, $zero, .L800CD790
     sll $v0, $a2, 16
    ori $v0, $zero, 0x138
    subu $t0, $v0, $a3
    sll $v0, $a2, 16
.L800CD790:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800CD7A4
     sll $v1, $t2, 16
    ori $t1, $zero, 0x8
.L800CD7A4:
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0xE1
    bne $v0, $zero, .L800CD7C8
     sll $v1, $a0, 16
    ori $v0, $zero, 0xE0
    subu $t1, $v0, $t2
.L800CD7C8:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800828D0)
    addiu $at, $at, %lo(D_800828D0)
    addu $at, $at, $v0
    sh $t0, 0x0($at)
    lui $at, %hi(D_800828D2)
    addiu $at, $at, %lo(D_800828D2)
    addu $at, $at, $v0
    sh $t1, 0x0($at)
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $v0
    sh $t3, 0x0($at)
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $v0
    sh $t4, 0x0($at)
    jr $ra
     nop

# @routine field 800CD820 MoveFieldWindow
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
    lui $at, %hi(D_800828D0)
    addiu $at, $at, %lo(D_800828D0)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800828D2)
    addiu $at, $at, %lo(D_800828D2)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a2
    lui $at, %hi(D_800828D0)
    addiu $at, $at, %lo(D_800828D0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800828D2)
    addiu $at, $at, %lo(D_800828D2)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine field 800CD884 SetFieldWindowHeight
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
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    jr $ra
     nop

# @routine field 800CD8B0 RunFieldMessage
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
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800CDC10
     sll $v0, $v1, 2
    lui $at, %hi(D_800A04CC)
    addiu $at, $at, %lo(D_800A04CC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CD904:
    andi $a0, $a0, 0xFF
    jal OpenFieldWindow
     andi $a1, $a1, 0xFF
    j .L800CDC08
     nop
.L800CD918:
    jal GrowFieldWindow
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD928:
    jal WriteFieldWindowText
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD938:
    jal ScrollFieldWindowLine
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD948:
    jal ScrollFieldWindowPage
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD958:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CDC10
     andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD9A0:
    andi $v1, $a0, 0xFF
    lui $v0, %hi(window_rest_frames)
    addiu $v0, $v0, %lo(window_rest_frames)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800CD9E8
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CD9E8:
    addiu $v0, $a1, -0x1
    j .L800CDC10
     sh $v0, 0x0($a3)
.L800CD9F4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CDC10
     andi $v0, $a0, 0xFF
    sll $a1, $v0, 1
    addu $v0, $a1, $v0
    sll $a0, $v0, 4
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $a0
    lh $a2, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800CDA50
     nop
    addiu $v1, $v0, 0x6
.L800CDA50:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800CDC14
     addu $v0, $zero, $zero
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    j .L800CDC10
     sh $v0, 0x0($a1)
.L800CDAC0:
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800828FA)
    addiu $at, $at, %lo(D_800828FA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800CDC14
     addu $v0, $zero, $zero
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CDC10
     ori $v0, $zero, 0x7
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal ShrinkFieldWindow
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CDB30:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CDC14
     addu $v0, $zero, $zero
    j .L800CDBF0
     nop
.L800CDB58:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CDC10
     andi $v1, $a0, 0xFF
    sll $a1, $v1, 1
    addu $v1, $a1, $v1
    sll $v1, $v1, 4
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    ori $a0, $zero, 0xC
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x11
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CDBF0:
    jal StartFieldWindowPage
     andi $a0, $a0, 0xFF
    j .L800CDC14
     addu $v0, $zero, $zero
.L800CDC00:
    jal ShrinkFieldWindow
     andi $a0, $a0, 0xFF
.L800CDC08:
    bne $v0, $zero, .L800CDC14
     ori $v0, $zero, 0x1
.L800CDC10:
    addu $v0, $zero, $zero
.L800CDC14:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table field 800A04CC D_800A04CC
.section .rodata.D_800A04CC, "a", @progbits
.globl D_800A04CC
D_800A04CC:
    .word .L800CD904
    .word .L800CD918
    .word .L800CD928
    .word .L800CD9A0
    .word .L800CD9F4
    .word .L800CDC00
    .word .L800CDAC0
    .word .L800CDC00
    .word .L800CD938
    .word .L800CDBF0
    .word .L800CDC10
    .word .L800CDB58
    .word .L800CD948
    .word .L800CD958
    .word .L800CDB30

# @routine field 800CDC24 RunFieldQuestion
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
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    lw $s1, 0x40($sp)
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800CE128
     addu $s3, $a3, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A050C)
    addiu $at, $at, %lo(D_800A050C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CDC94:
    andi $a0, $s0, 0xFF
    jal OpenFieldWindow
     andi $a1, $a1, 0xFF
    beq $v0, $zero, .L800CE128
     ori $v0, $zero, 0x1
    j .L800CE12C
     nop
.L800CDCB0:
    jal GrowFieldWindow
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDCC0:
    jal WriteFieldWindowText
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDCD0:
    jal ScrollFieldWindowLine
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDCE0:
    jal ScrollFieldWindowPage
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDCF0:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE128
     andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDD38:
    andi $v1, $s0, 0xFF
    lui $v0, %hi(window_rest_frames)
    addiu $v0, $v0, %lo(window_rest_frames)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800CDD80
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDD80:
    addiu $v0, $a1, -0x1
    j .L800CE128
     sh $v0, 0x0($a3)
.L800CDD8C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE128
     andi $v0, $s0, 0xFF
    sll $a1, $v0, 1
    addu $v0, $a1, $v0
    sll $a0, $v0, 4
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $a0
    lh $a2, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800CDDE8
     nop
    addiu $v1, $v0, 0x6
.L800CDDE8:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800CE12C
     addu $v0, $zero, $zero
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    j .L800CE128
     sh $v0, 0x0($a1)
.L800CDE58:
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800828FA)
    addiu $at, $at, %lo(D_800828FA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800CE12C
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800828E6)
    addiu $at, $at, %lo(D_800828E6)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x70($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800CDEE8
     andi $v0, $s2, 0xFF
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CDED8
     nop
    jal PlayQuestionSound
     nop
.L800CDED8:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s1)
.L800CDEE8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x70($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800CDF34
     andi $v1, $s3, 0xFF
    lh $v0, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CDF24
     nop
    jal PlayQuestionSound
     nop
.L800CDF24:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s1)
.L800CDF34:
    lh $v0, 0x0($s1)
    andi $v1, $s2, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CDF4C
     andi $v0, $s2, 0xFF
    sh $v0, 0x0($s1)
.L800CDF4C:
    lh $v1, 0x0($s1)
    andi $v0, $s3, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CDF68
     andi $v1, $s0, 0xFF
    andi $v0, $s3, 0xFF
    sh $v0, 0x0($s1)
.L800CDF68:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 4
    ori $v0, $zero, 0x5
    lui $at, %hi(D_800828F0)
    addiu $at, $at, %lo(D_800828F0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x0($s1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x6
    lui $at, %hi(D_800828F2)
    addiu $at, $at, %lo(D_800828F2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x80($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE12C
     addu $v0, $zero, $zero
    jal PlayQuestionSound
     nop
    ori $v0, $zero, 0x7
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal ShrinkFieldWindow
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CDFEC:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE12C
     addu $v0, $zero, $zero
    j .L800CE0AC
     nop
.L800CE014:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE128
     andi $v1, $s0, 0xFF
    sll $a1, $v1, 1
    addu $v1, $a1, $v1
    sll $v1, $v1, 4
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    ori $a0, $zero, 0xC
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x11
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CE0AC:
    jal StartFieldWindowPage
     andi $a0, $s0, 0xFF
    j .L800CE12C
     addu $v0, $zero, $zero
.L800CE0BC:
    jal ShrinkFieldWindow
     andi $a0, $s0, 0xFF
    beq $v0, $zero, .L800CE0F0
     andi $v1, $s0, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800828E6)
    addiu $at, $at, %lo(D_800828E6)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800CE12C
     ori $v0, $zero, 0x1
.L800CE0F0:
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800828E6)
    addiu $at, $at, %lo(D_800828E6)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_800828E6)
    addiu $at, $at, %lo(D_800828E6)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800CE128:
    addu $v0, $zero, $zero
.L800CE12C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table field 800A050C D_800A050C
.section .rodata.D_800A050C, "a", @progbits
.globl D_800A050C
D_800A050C:
    .word .L800CDC94
    .word .L800CDCB0
    .word .L800CDCC0
    .word .L800CDD38
    .word .L800CDD8C
    .word .L800CE0BC
    .word .L800CDE58
    .word .L800CE0BC
    .word .L800CDCD0
    .word .L800CE0AC
    .word .L800CE128
    .word .L800CE014
    .word .L800CDCE0
    .word .L800CDCF0
    .word .L800CDFEC

# @routine field 800CE14C PlayQuestionSound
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
