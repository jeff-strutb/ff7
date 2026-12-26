# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B8488 StartWorldMessages
# WHAT IT DOES: Resets the message window of the world map.
# HOW: The routines are those of the field: nobody owns the window, the texts are the map's, and the state with the
#      buttons is that of the field.
# Entry: the file with the texts. Exit: nothing.
.section .text.StartWorldMessages, "ax", @progbits
.globl StartWorldMessages
StartWorldMessages:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xFF
    lui $at, %hi(windowOwner)
    sb $v0, %lo(windowOwner)($at)
    lui $at, %hi(currentEntity)
    sb $v0, %lo(currentEntity)($at)
    ori $v0, $zero, 0x8
    sw $ra, 0x10($sp)
    lui $at, %hi(fieldScript)
    sw $a0, %lo(fieldScript)($at)
    jal ResetWorldWindows
     sh $v0, 0x4($a0)
    lui $v0, %hi(field_state)
    addiu $v0, $v0, %lo(field_state)
    lui $at, %hi(fieldState)
    sw $v0, %lo(fieldState)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B84D8 ShowWorldMessage
# WHAT IT DOES: Shows a message.
# HOW: Only when the window is closed. There is no choice in it.
# Entry: the text's number. Exit: nothing.
.section .text.ShowWorldMessage, "ax", @progbits
.globl ShowWorldMessage
ShowWorldMessage:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    addu $a1, $a0, $zero
    bne $v0, $zero, .L800B850C
     sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    lui $at, %hi(choice_last_line)
    sh $zero, %lo(choice_last_line)($at)
    lui $at, %hi(choice_first_line)
    sh $zero, %lo(choice_first_line)($at)
    jal RunWorldWindow
     andi $a1, $a1, 0xFF
.L800B850C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B851C AskWorldChoice
# WHAT IT DOES: Shows a message with a choice.
# HOW: Only when the window is closed. Keeps between which lines the player chooses.
# Entry: the text's number, the first line of the choice, the last. Exit: nothing.
.section .text.AskWorldChoice, "ax", @progbits
.globl AskWorldChoice
AskWorldChoice:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    addu $v1, $a0, $zero
    bne $v0, $zero, .L800B856C
     sw $ra, 0x18($sp)
    lui $v0, %hi(choice_line)
    addiu $v0, $v0, %lo(choice_line)
    addu $a0, $zero, $zero
    lui $at, %hi(choice_first_line)
    sh $a1, %lo(choice_first_line)($at)
    lui $at, %hi(choice_last_line)
    sh $a2, %lo(choice_last_line)($at)
    lui $a2, %hi(choice_first_line)
    lbu $a2, %lo(choice_first_line)($a2)
    lui $a3, %hi(choice_last_line)
    lbu $a3, %lo(choice_last_line)($a3)
    andi $a1, $v1, 0xFF
    jal RunWorldChoiceWindow
     sw $v0, 0x10($sp)
.L800B856C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B857C IsWorldMessageOpen
# WHAT IT DOES: Says whether the message window is open.
# HOW: Its state is not 0.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsWorldMessageOpen, "ax", @progbits
.globl IsWorldMessageOpen
IsWorldMessageOpen:
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    jr $ra
     sltu $v0, $zero, $v0

# @routine world 800B858C CloseWorldMessage
# WHAT IT DOES: Closes the message window.
# HOW: Unless it is closed or closing, state 7, already.
# Entry: nothing. Exit: 1 while it is still open, else 0.
.section .text.CloseWorldMessage, "ax", @progbits
.globl CloseWorldMessage
CloseWorldMessage:
    lui $v1, %hi(D_800832A0)
    lh $v1, %lo(D_800832A0)($v1)
    addiu $sp, $sp, -0x18
    beq $v1, $zero, .L800B85B4
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L800B85B4
     nop
    jal AskWorldWindowToClose
     addu $a0, $zero, $zero
.L800B85B4:
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    nop
    sltu $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B85D4 UpdateWorldMessages
# WHAT IT DOES: Moves and draws the message window of the world map.
# HOW: Only while it is open. Reads the buttons for it, does a step of the message, with or without a choice, and draws.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldMessages, "ax", @progbits
.globl UpdateWorldMessages
UpdateWorldMessages:
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    addiu $sp, $sp, -0x20
    beq $v0, $zero, .L800B86B4
     sw $ra, 0x18($sp)
    jal PadReadInOwnOrder
     nop
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lw $v1, 0x68($a0)
    addu $a1, $v0, $zero
    sw $a1, 0x68($a0)
    nor $v1, $zero, $v1
    and $v1, $a1, $v1
    jal PadReadInOwnOrder
     sw $v1, 0x70($a0)
    addu $a1, $v0, $zero
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    lui $v0, %hi(choice_first_line)
    lh $v0, %lo(choice_first_line)($v0)
    lw $v1, 0x78($a0)
    sw $a1, 0x78($a0)
    nor $v1, $zero, $v1
    and $v1, $a1, $v1
    bne $v0, $zero, .L800B8658
     sw $v1, 0x80($a0)
    lui $v0, %hi(choice_last_line)
    lh $v0, %lo(choice_last_line)($v0)
    nop
    beq $v0, $zero, .L800B8688
     addu $a0, $zero, $zero
.L800B8658:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $a2, %hi(choice_first_line)
    lbu $a2, %lo(choice_first_line)($a2)
    lui $a3, %hi(choice_last_line)
    lbu $a3, %lo(choice_last_line)($a3)
    lui $v0, %hi(choice_line)
    addiu $v0, $v0, %lo(choice_line)
    jal RunWorldChoiceWindow
     sw $v0, 0x10($sp)
    j .L800B8690
     nop
.L800B8688:
    jal RunWorldWindow
     addu $a1, $zero, $zero
.L800B8690:
    jal GetWorldBufferIndex
     nop
    lui $a0, %hi(fieldWindows)
    addiu $a0, $a0, %lo(fieldWindows)
    ori $a1, $zero, 0x1
    lui $a2, %hi(world_ordering_table)
    lw $a2, %lo(world_ordering_table)($a2)
    jal DrawFieldWindows
     sltiu $a3, $v0, 0x1
.L800B86B4:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B86C4 GetWorldChoice
# WHAT IT DOES: Gives the line the player chose.
# HOW: Only when the window is closed again.
# Entry: nothing. Exit: the line, -1 while the window is open.
.section .text.GetWorldChoice, "ax", @progbits
.globl GetWorldChoice
GetWorldChoice:
    lui $v0, %hi(D_800832A0)
    lh $v0, %lo(D_800832A0)($v0)
    nop
    bne $v0, $zero, .L800B86E0
     addiu $v0, $zero, -0x1
    lui $v0, %hi(choice_line)
    lh $v0, %lo(choice_line)($v0)
.L800B86E0:
    jr $ra
     nop

# @routine world 800B86E8 SetWorldMessageFrame
# WHAT IT DOES: Sets the place and size of the message window.
# HOW: Hands them to SetWorldWindowFrame.
# Entry: the rectangle, NULL to leave it. Exit: nothing.
.section .text.SetWorldMessageFrame, "ax", @progbits
.globl SetWorldMessageFrame
SetWorldMessageFrame:
    addiu $sp, $sp, -0x20
    beq $a0, $zero, .L800B8710
     sw $ra, 0x18($sp)
    lh $v0, 0x6($a0)
    lh $a1, 0x0($a0)
    lh $a2, 0x2($a0)
    lh $a3, 0x4($a0)
    addu $a0, $zero, $zero
    jal SetWorldWindowFrame
     sw $v0, 0x10($sp)
.L800B8710:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B8720 SetWorldMessageStyle
# WHAT IT DOES: Sets how the message window looks and closes.
# HOW: Hands both to SetWorldWindowStyle.
# Entry: the style, the locks. Exit: nothing.
.section .text.SetWorldMessageStyle, "ax", @progbits
.globl SetWorldMessageStyle
SetWorldMessageStyle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 16
    sll $a2, $a1, 16
    addu $a0, $zero, $zero
    sra $a1, $v0, 16
    jal SetWorldWindowStyle
     sra $a2, $a2, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B8750 ShowDebugValue
# WHAT IT DOES: Nothing: a place where a value was shown for a test.
# HOW: It is empty.
# Entry: what it is, the value, its digits. Exit: nothing.
.section .text.ShowDebugValue, "ax", @progbits
.globl ShowDebugValue
ShowDebugValue:
    jr $ra
     nop

# @routine world 800B8758 ReportWorldWindowError
# WHAT IT DOES: Nothing: a place where an error was shown for a test.
# HOW: It is empty.
# Entry: the text. Exit: nothing.
.section .text.ReportWorldWindowError, "ax", @progbits
.globl ReportWorldWindowError
ReportWorldWindowError:
    jr $ra
     nop

# @routine world 800B8760 ResetWorldWindows
# WHAT IT DOES: Sets the message windows up. The world map has one.
# HOW: No window is open, each is reset, and the place of the texts is worked out.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldWindows, "ax", @progbits
.globl ResetWorldWindows
ResetWorldWindows:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x14($sp)
    lui $at, %hi(openWindowCount)
    sb $zero, %lo(openWindowCount)($at)
.L800B8778:
    sll $a0, $s0, 16
    jal ResetWorldWindow
     sra $a0, $a0, 16
    addiu $s0, $s0, 0x1
    blez $s0, .L800B8778
     nop
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    lhu $v0, 0x4($v1)
    nop
    beq $v0, $zero, .L800B87BC
     addu $v0, $v0, $v1
    lui $at, %hi(message_texts)
    sw $v0, %lo(message_texts)($at)
    j .L800B87C4
     nop
.L800B87BC:
    lui $at, %hi(message_texts)
    sw $zero, %lo(message_texts)($at)
.L800B87C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B87D8 ResetWorldWindow
# WHAT IT DOES: Resets a message window.
# HOW: Gives it the usual place and size, no clock or number, and clears the four numbers a text can show. Window 1
#      would lie at the top, all others below.
# Entry: the window. Exit: nothing.
.section .text.ResetWorldWindow, "ax", @progbits
.globl ResetWorldWindow
ResetWorldWindow:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800B8808
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_800832AA)
    sh $v0, %lo(D_800832AA)($at)
    j .L800B882C
     addu $a3, $zero, $zero
.L800B8808:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    ori $v1, $zero, 0x95
    lui $at, %hi(D_8008327A)
    addiu $at, $at, %lo(D_8008327A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addu $a3, $zero, $zero
.L800B882C:
    sll $a0, $t0, 16
    sra $a0, $a0, 16
    lui $v1, %hi(message_numbers)
    addiu $v1, $v1, %lo(message_numbers)
    sll $v0, $a0, 3
    addu $a2, $v0, $v1
    lui $v1, %hi(message_number_kinds)
    addiu $v1, $v1, %lo(message_number_kinds)
    sll $v0, $a0, 2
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
.L800B8958:
    sb $zero, 0x0($a1)
    sh $zero, 0x0($a2)
    addiu $a2, $a2, 0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L800B8958
     addiu $a1, $a1, 0x1
    sll $v0, $t0, 16
    sra $a1, $v0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $a1, 1
    lui $at, %hi(message_wait)
    addiu $at, $at, %lo(message_wait)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B89B4
     nop
    lui $a0, %hi(D_800A08C8)
    addiu $a0, $a0, %lo(D_800A08C8)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
.L800B89B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B8A98 CloseAllWorldWindows
# WHAT IT DOES: Closes the message windows at once. Nothing is known to call it.
# HOW: Clears state, length, owner and wait of each.
# Entry: nothing. Exit: nothing.
.section .text.CloseAllWorldWindows, "ax", @progbits
.globl CloseAllWorldWindows
CloseAllWorldWindows:
    addu $v1, $zero, $zero
    ori $a1, $zero, 0xFF
    lui $a0, %hi(message_wait)
    addiu $a0, $a0, %lo(message_wait)
    addu $v0, $zero, $zero
.L800B8AAC:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $v1
    sb $a1, 0x0($at)
    sh $zero, 0x0($a0)
    addiu $a0, $a0, 0x2
    addiu $v1, $v1, 0x1
    blez $v1, .L800B8AAC
     addiu $v0, $v0, 0x30
    lui $at, %hi(openWindowCount)
    sb $zero, %lo(openWindowCount)($at)
    jr $ra
     nop

# @routine world 800B95E8 PlayWorldChoiceSound
# WHAT IT DOES: Plays the sound of the hand in a choice.
# HOW: Sound command 48 with sound 1, in the middle.
# Entry: nothing. Exit: nothing.
.section .text.PlayWorldChoiceSound, "ax", @progbits
.globl PlayWorldChoiceSound
PlayWorldChoiceSound:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x40
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B9B2C WriteWorldWindowText
# WHAT IT DOES: Writes the next letters of a message into its window.
# HOW: Each frame gives some credit, by the option for the speed and by how long the button is held; each letter costs a
#      part of it. Names, numbers and saved text stand in the text as codes and are put on the page letter by letter,
#      so the text stays at the code until they are done. A full window waits in state 4, the end of a page
#      gives 14, the end of the text 6. Code FE leads another code: DC and E0 wait in their own way, DD waits a time, DE,
#      DF and E1 are three ways to write a number, E2 a piece of the saved variables, D2 to DB and E9 are kept for
#      the drawing.
# Entry: the window. Exit: nothing.
.section .text.WriteWorldWindowText, "ax", @progbits
.globl WriteWorldWindowText
WriteWorldWindowText:
    addiu $sp, $sp, -0x40
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800B9BB4
     sh $a0, 0x10($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BA904
     nop
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800BA904
     nop
.L800B9BB4:
    sll $v1, $a1, 1
    addu $v0, $v1, $a1
    sll $v0, $v0, 4
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B9BE8
     ori $a1, $zero, 0x100
    j .L800B9CEC
     ori $s5, $zero, 0x1
.L800B9BE8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x78($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B9C40
     nop
    lui $v0, %hi(message_hold_frames)
    addiu $v0, $v0, %lo(message_hold_frames)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800B9C74
     ori $v0, $zero, 0x80
    j .L800B9C74
     sh $v0, 0x0($v1)
.L800B9C40:
    lui $v0, %hi(message_hold_frames)
    addiu $v0, $v0, %lo(message_hold_frames)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B9C74
     ori $v0, $zero, 0x1
    sh $v0, 0x0($v1)
.L800B9C74:
    lui $v1, %hi(fieldMessageSpeed)
    lbu $v1, %lo(fieldMessageSpeed)($v1)
    nop
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L800B9CDC
     ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sra $v0, $v0, 5
    addiu $a1, $v0, 0x2
    j .L800B9CEC
     ori $s5, $zero, 0x1
.L800B9CA0:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s6
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(message_hold_frames)
    addiu $at, $at, %lo(message_hold_frames)
    addu $at, $at, $fp
    sh $v0, 0x0($at)
    lui $at, %hi(message_credit)
    addiu $at, $at, %lo(message_credit)
    addu $at, $at, $fp
    sh $zero, 0x0($at)
    j .L800BA8C0
     nop
.L800B9CDC:
    ori $a1, $zero, 0x2
    addiu $v0, $v1, -0x80
    sra $v0, $v0, 5
    addiu $s5, $v0, 0x1
.L800B9CEC:
    lhu $t3, 0x10($sp)
    nop
    sll $a2, $t3, 16
    sra $t0, $a2, 16
    sll $a3, $t0, 1
    lui $at, %hi(message_hold_frames)
    addiu $at, $at, %lo(message_hold_frames)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    mult $s5, $v0
    lui $t1, %hi(message_credit)
    addiu $t1, $t1, %lo(message_credit)
    addu $a0, $a3, $t1
    lhu $v1, 0x0($a0)
    mflo $v0
    addu $v0, $a1, $v0
    addu $v1, $v1, $v0
    sh $v1, 0x0($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800BA8C0
     nop
    addu $s7, $t1, $zero
    addu $s3, $t0, $zero
    addu $fp, $a3, $zero
    addu $v0, $a3, $s3
    sll $s6, $v0, 4
    lui $v1, %hi(message_page)
    addiu $v1, $v1, %lo(message_page)
    sll $v0, $s3, 8
    addu $s4, $v0, $v1
    sll $v0, $s3, 2
    lui $t3, %hi(message_from)
    addiu $t3, $t3, %lo(message_from)
    addu $s2, $v0, $t3
    sra $v0, $a2, 14
.L800B9D94:
    lui $t3, %hi(message_from)
    addiu $t3, $t3, %lo(message_from)
    addu $v0, $v0, $t3
    lw $v0, 0x0($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0xE7
    sltiu $v0, $v1, 0x19
    beq $v0, $zero, .L800BA80C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A09E0)
    addiu $at, $at, %lo(D_800A09E0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B9DDC:
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s6
    sh $v0, 0x0($at)
    addu $v0, $fp, $s7
    j .L800BA8C0
     sh $zero, 0x0($v0)
.L800B9DFC:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $s6
    lh $v0, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $s6
    lh $a0, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800B9E2C
     nop
    addiu $v1, $v0, 0x6
.L800B9E2C:
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $fp
    lh $v0, 0x0($at)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    beq $a0, $v1, .L800B9CA0
     ori $v0, $zero, 0x4
    lw $v1, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $s6
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lw $v0, 0x0($s2)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $s6
    lhu $v0, 0x0($at)
    addu $v1, $s6, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $s6
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    j .L800BA894
     sh $v0, 0x16($v1)
.L800B9EC0:
    sll $a0, $s3, 1
    lw $v0, 0x0($s2)
    ori $v1, $zero, 0xE
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    addu $v0, $a0, $s3
    sll $v0, $v0, 4
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800BA2B4
     ori $v0, $zero, 0x1
.L800B9EF4:
    lw $v0, 0x0($s2)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $s0, $v0, -0xEA
    jal GetCharacterName
     andi $a0, $s0, 0xFFFF
    lui $v1, %hi(message_name_at)
    addiu $v1, $v1, %lo(message_name_at)
    sll $a3, $s3, 1
    addu $a2, $a3, $v1
    lh $a0, 0x0($a2)
    nop
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800B9F44
     slti $v0, $a0, 0x9
    bne $v0, $zero, .L800B9F5C
     addu $a0, $a3, $s3
.L800B9F44:
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    j .L800BA894
     sh $zero, 0x0($a2)
.L800B9F5C:
    sll $a0, $a0, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($a1)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a2)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800BA648
     addu $v1, $a3, $s7
.L800B9FD4:
    lw $v1, 0x0($s2)
    nop
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(countdown_seconds)
    addiu $at, $at, %lo(countdown_seconds)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $s0, $zero, 0xFF
    bne $a0, $s0, .L800BA0A0
     sll $a2, $s3, 1
    lui $v0, %hi(message_name_at)
    addiu $v0, $v0, %lo(message_name_at)
    addu $a1, $a2, $v0
    lh $v0, 0x0($a1)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800BA028
     addu $a0, $a2, $s3
    j .L800BA0E8
     addiu $v0, $v1, 0x1
.L800BA028:
    sll $a0, $a0, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0xD2
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800BA648
     addu $v1, $a2, $s7
.L800BA0A0:
    jal GetCharacterName
     nop
    lui $v1, %hi(message_name_at)
    addiu $v1, $v1, %lo(message_name_at)
    sll $a2, $s3, 1
    addu $a1, $a2, $v1
    lh $a0, 0x0($a1)
    nop
    addu $v1, $v0, $a0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $s0, .L800BA0DC
     slti $v0, $a0, 0x9
    bne $v0, $zero, .L800BA0F4
     addu $a0, $a2, $s3
.L800BA0DC:
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
.L800BA0E8:
    sw $v0, 0x0($s2)
    j .L800BA894
     sh $zero, 0x0($a1)
.L800BA0F4:
    sll $a0, $a0, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800BA648
     addu $v1, $a2, $s7
.L800BA16C:
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v1, $v1, 4
    lw $a0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s4, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s2)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0xD2
    sltiu $v0, $v1, 0x18
    beq $v0, $zero, .L800BA80C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0A48)
    addiu $at, $at, %lo(D_800A0A48)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BA20C:
    sll $a0, $s3, 1
    addu $v1, $a0, $s3
    sll $v1, $v1, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    j .L800BA2A0
     ori $v0, $zero, 0xD
.L800BA258:
    sll $a0, $s3, 1
    addu $v1, $a0, $s3
    sll $v1, $v1, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    ori $v0, $zero, 0xB
.L800BA2A0:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
.L800BA2B4:
    lui $at, %hi(message_hold_frames)
    addiu $at, $at, %lo(message_hold_frames)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addu $a0, $a0, $s7
    j .L800BA8C0
     sh $zero, 0x0($a0)
.L800BA2D0:
    sll $t1, $s3, 1
    addu $v0, $t1, $s3
    sll $a3, $v0, 4
    lui $v0, %hi(fieldWindows)
    addiu $v0, $v0, %lo(fieldWindows)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $t0, $a3, $v0
    addiu $v1, $v1, -0x1
    sh $v1, 0x14($t0)
    lw $t2, 0x0($s2)
    nop
    addiu $v0, $t2, -0x1
    sw $v0, 0x0($s2)
    lui $v0, %hi(message_number_at)
    addiu $v0, $v0, %lo(message_number_at)
    addu $a2, $t1, $v0
    lh $a0, 0x0($a2)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800BA3FC
     sll $v0, $s3, 3
    jal GetWorldTextNumber
     addu $a0, $s3, $zero
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    nop
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800BA360
     addu $s0, $v0, $zero
    lui $a0, %hi(D_800A09C8)
    addiu $a0, $a0, %lo(D_800A09C8)
    andi $a1, $s0, 0xFFFF
    jal ShowDebugValue
     ori $a2, $zero, 0x4
.L800BA360:
    lw $v0, 0x0($s2)
    nop
    lbu $v1, 0x1($v0)
    ori $v0, $zero, 0xDF
    beq $v1, $v0, .L800BA3DC
     slti $v0, $v1, 0xE0
    beq $v0, $zero, .L800BA390
     ori $v0, $zero, 0xDE
    beq $v1, $v0, .L800BA3A4
     andi $a0, $s0, 0xFFFF
    j .L800BA590
     nop
.L800BA390:
    ori $v0, $zero, 0xE1
    beq $v1, $v0, .L800BA3C0
     andi $a0, $s0, 0xFFFF
    j .L800BA590
     nop
.L800BA3A4:
    sll $v0, $s3, 3
    lui $a1, %hi(message_number_text)
    addiu $a1, $a1, %lo(message_number_text)
    jal WriteWorldNumber
     addu $a1, $v0, $a1
    j .L800BA590
     nop
.L800BA3C0:
    sll $v0, $s3, 3
    lui $a1, %hi(message_number_text)
    addiu $a1, $a1, %lo(message_number_text)
    jal WriteWorldNumberPadded
     addu $a1, $v0, $a1
    j .L800BA590
     nop
.L800BA3DC:
    andi $a0, $s0, 0xFFFF
    sll $v0, $s3, 3
    lui $a1, %hi(message_number_text)
    addiu $a1, $a1, %lo(message_number_text)
    jal WriteWorldNumberBaseSixteen
     addu $a1, $v0, $a1
    j .L800BA590
     nop
.L800BA3FC:
    lui $v1, %hi(message_number_text)
    addiu $v1, $v1, %lo(message_number_text)
    addu $v0, $v0, $v1
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800BA424
     slti $v0, $a0, 0x8
    bne $v0, $zero, .L800BA5E4
     nop
.L800BA424:
    addiu $v0, $t2, 0x1
    sw $v0, 0x0($s2)
    addiu $v0, $zero, -0x1
    lui $v1, %hi(message_number)
    addiu $v1, $v1, %lo(message_number)
    addu $v1, $t1, $v1
    j .L800BA5A0
     sh $v0, 0x0($a2)
.L800BA444:
    sll $t1, $s3, 1
    addu $v0, $t1, $s3
    sll $a3, $v0, 4
    lui $v0, %hi(fieldWindows)
    addiu $v0, $v0, %lo(fieldWindows)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $t0, $a3, $v0
    addiu $v1, $v1, -0x1
    sh $v1, 0x14($t0)
    lw $a0, 0x0($s2)
    nop
    addiu $v0, $a0, -0x1
    sw $v0, 0x0($s2)
    lui $v0, %hi(message_number_at)
    addiu $v0, $v0, %lo(message_number_at)
    addu $a2, $t1, $v0
    lh $a1, 0x0($a2)
    addiu $v0, $zero, -0x1
    bne $a1, $v0, .L800BA5B4
     sll $v0, $s3, 3
    lbu $s0, 0x1($a0)
    lbu $v0, 0x2($a0)
    lbu $s1, 0x3($a0)
    lbu $v1, 0x4($a0)
    sll $v0, $v0, 8
    or $s0, $s0, $v0
    sll $v1, $v1, 8
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BA510
     or $s1, $s1, $v1
    lui $a0, %hi(D_800A09D0)
    addiu $a0, $a0, %lo(D_800A09D0)
    addu $a1, $s0, $zero
    jal ShowDebugValue
     ori $a2, $zero, 0x4
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BA510
     addu $a1, $s1, $zero
    lui $a0, %hi(D_800A09D8)
    addiu $a0, $a0, %lo(D_800A09D8)
    jal ShowDebugValue
     ori $a2, $zero, 0x4
.L800BA510:
    andi $a1, $s1, 0xFFFF
    beq $a1, $zero, .L800BA56C
     addu $a2, $zero, $zero
    lui $v1, %hi(message_number_text)
    addiu $v1, $v1, %lo(message_number_text)
    sll $v0, $s3, 3
    addu $t0, $v0, $v1
    andi $a3, $s0, 0xFFFF
    lui $t1, %hi(savedVars)
    addiu $t1, $t1, %lo(savedVars)
.L800BA538:
    sll $v1, $a2, 16
    addiu $a0, $a2, 0x1
    addu $a2, $a0, $zero
    sra $v1, $v1, 16
    addu $v0, $a3, $v1
    addu $v0, $v0, $t1
    addu $v1, $t0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lbu $v0, 0x0($v0)
    slt $a0, $a0, $a1
    bne $a0, $zero, .L800BA538
     sb $v0, 0x0($v1)
.L800BA56C:
    lui $v0, %hi(message_number_text)
    addiu $v0, $v0, %lo(message_number_text)
    sll $v1, $s3, 3
    addu $v1, $v1, $v0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xFF
    sb $v0, 0x0($v1)
.L800BA590:
    lui $v0, %hi(message_number_at)
    addiu $v0, $v0, %lo(message_number_at)
    sll $v1, $s3, 1
    addu $v1, $v1, $v0
.L800BA5A0:
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800BA894
     sh $v0, 0x0($v1)
.L800BA5B4:
    lui $v1, %hi(message_number_text)
    addiu $v1, $v1, %lo(message_number_text)
    addu $v0, $v0, $v1
    addu $a1, $v0, $a1
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800BA5E4
     addiu $v0, $a0, 0x5
    sw $v0, 0x0($s2)
    addiu $v0, $zero, -0x1
    j .L800BA894
     sh $v0, 0x0($a2)
.L800BA5E4:
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    lbu $v1, 0x0($a1)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($t0)
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a2)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    addu $v1, $t1, $s7
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($t0)
.L800BA648:
    lhu $v0, 0x0($v1)
    nop
    subu $v0, $v0, $s5
    j .L800BA894
     sh $v0, 0x0($v1)
.L800BA65C:
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v1, $v1, 4
    lw $a0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s4, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800BA894
     nop
.L800BA6C8:
    sll $a1, $s3, 1
    addu $a0, $a1, $s3
    sll $a0, $a0, 4
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lw $v0, 0x0($s2)
    lui $a2, %hi(fieldWindows)
    addiu $a2, $a2, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a2, $a0, $a2
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a2)
    lw $v0, 0x0($s2)
    lui $v1, %hi(message_wait)
    addiu $v1, $v1, %lo(message_wait)
    lbu $v0, 0x0($v0)
    addu $a1, $a1, $v1
    sh $v0, 0x0($a1)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a2)
    lw $v0, 0x0($s2)
    nop
    lbu $v0, 0x0($v0)
    lhu $v1, 0x0($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    j .L800BA8C0
     sh $v0, 0x14($a2)
.L800BA7A8:
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v1, $v1, 4
    lw $a0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s4, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800BA80C:
    sll $a1, $s3, 1
    addu $a0, $a1, $s3
    sll $a0, $a0, 4
    lw $v1, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lw $v0, 0x0($s2)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a1, $a1, $s7
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    lhu $v0, 0x0($a1)
    nop
    subu $v0, $v0, $s5
    sh $v0, 0x0($a1)
.L800BA894:
    lhu $t3, 0x10($sp)
    nop
    sll $a2, $t3, 16
    sra $v0, $a2, 15
    addu $v0, $v0, $s7
    lh $v1, 0x0($v0)
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B9D94
     sra $v0, $a2, 14
.L800BA8C0:
    lhu $t3, 0x10($sp)
    lui $a1, %hi(message_page)
    addiu $a1, $a1, %lo(message_page)
    sll $v1, $t3, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 8
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $a0, $a0, $a1
    addu $a0, $a0, $v0
    ori $v0, $zero, 0xFF
    sb $v0, 0x0($a0)
.L800BA904:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @table world 800A09E0 D_800A09E0
.section .rodata.D_800A09E0, "a", @progbits
.globl D_800A09E0
D_800A09E0:
    .word .L800B9DFC
    .word .L800B9EC0
    .word .L800B9EC0
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9EF4
    .word .L800B9FD4
    .word .L800B9FD4
    .word .L800B9FD4
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA7A8
    .word .L800BA7A8
    .word .L800BA7A8
    .word .L800BA7A8
    .word .L800BA16C
    .word .L800B9DDC

# @table world 800A0A48 D_800A0A48
.section .rodata.D_800A0A48, "a", @progbits
.globl D_800A0A48
D_800A0A48:
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA65C
    .word .L800BA20C
    .word .L800BA6C8
    .word .L800BA2D0
    .word .L800BA2D0
    .word .L800BA258
    .word .L800BA2D0
    .word .L800BA444
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA80C
    .word .L800BA65C

# @routine world 800BAC70 ShrinkWorldWindow
# WHAT IT DOES: Closes a message window by one step.
# HOW: Each step takes a quarter of the full size away, down to 8. Then the window is free again. Another entity's window is
#      left alone.
# Entry: the window. Exit: 1 when it is closed, or is not the caller's; else 0.
.section .text.ShrinkWorldWindow, "ax", @progbits
.globl ShrinkWorldWindow
ShrinkWorldWindow:
    addiu $sp, $sp, -0x28
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    sw $ra, 0x20($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800BACD4
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BAE50
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800BAE50
     ori $v0, $zero, 0x1
.L800BACD4:
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $a1, $v0, $zero
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800BAD28
     ori $v0, $zero, 0x8
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800BAD20
     nop
    addiu $v0, $v0, 0x3
.L800BAD20:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800BAD28:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $a1, $v0, $zero
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800BAD98
     ori $v0, $zero, 0x8
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800BAD90
     nop
    addiu $v0, $v0, 0x3
.L800BAD90:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800BAD98:
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800BAE50
     addu $v0, $zero, $zero
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800BAE4C
     ori $v0, $zero, 0xFF
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v1, %hi(openWindowCount)
    lbu $v1, %lo(openWindowCount)($v1)
    nop
    addiu $v1, $v1, -0x1
    lui $at, %hi(openWindowCount)
    sb $v1, %lo(openWindowCount)($at)
    j .L800BAE50
     ori $v0, $zero, 0x1
.L800BAE4C:
    addu $v0, $zero, $zero
.L800BAE50:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800BAE60 GetWorldTextNumber
# WHAT IT DOES: Gives the number a text shows next.
# HOW: Each of the window's four numbers has a kind: 0 is the number itself, the others name one or two bytes of the saved
#      variables, by five blocks of 256, or of the field's own variables.
# Entry: the window. Exit: the number, 0 for another kind.
.section .text.GetWorldTextNumber, "ax", @progbits
.globl GetWorldTextNumber
GetWorldTextNumber:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a1, %hi(message_number_kinds)
    addiu $a1, $a1, %lo(message_number_kinds)
    sll $v1, $v0, 2
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a1
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800BB344
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0AA8)
    addiu $at, $at, %lo(D_800A0AA8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BAEC4:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    j .L800BB348
     nop
.L800BAF04:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800BB348
     nop
.L800BAF58:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BB33C
     sll $v0, $v0, 8
.L800BAFBC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800BB194
     addiu $v0, $v0, 0x100
.L800BAFFC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x100
    andi $v1, $v0, 0xFFFF
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BB33C
     sll $v0, $v0, 8
.L800BB068:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800BB194
     addiu $v0, $v0, 0x200
.L800BB0A8:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x200
    andi $v1, $v0, 0xFFFF
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BB33C
     sll $v0, $v0, 8
.L800BB114:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800BB194
     addiu $v0, $v0, 0x300
.L800BB154:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x400
.L800BB194:
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800BB348
     nop
.L800BB1B0:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x300
    andi $v1, $v0, 0xFFFF
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BB33C
     sll $v0, $v0, 8
.L800BB21C:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x400
    andi $v1, $v0, 0xFFFF
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BB33C
     sll $v0, $v0, 8
.L800BB288:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800BB348
     nop
.L800BB2DC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(message_numbers)
    addiu $a0, $a0, %lo(message_numbers)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    lui $at, %hi(D_80075E25)
    addiu $at, $at, %lo(D_80075E25)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 8
.L800BB33C:
    j .L800BB348
     or $v1, $v1, $v0
.L800BB344:
    addu $v1, $zero, $zero
.L800BB348:
    jr $ra
     addu $v0, $v1, $zero

# @table world 800A0AA8 D_800A0AA8
.section .rodata.D_800A0AA8, "a", @progbits
.globl D_800A0AA8
D_800A0AA8:
    .word .L800BAEC4
    .word .L800BAF04
    .word .L800BAF58
    .word .L800BAFBC
    .word .L800BAFFC
    .word .L800BB288
    .word .L800BB2DC
    .word .L800BB21C
    .word .L800BB344
    .word .L800BB344
    .word .L800BB344
    .word .L800BB068
    .word .L800BB0A8
    .word .L800BB114
    .word .L800BB1B0
    .word .L800BB154

# @routine world 800BB450 WriteWorldNumberPadded
# WHAT IT DOES: Writes a number in five places, with other letters in front instead of zeros.
# HOW: Divides by 10000 down to 10. The letter in front is 63.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.WriteWorldNumberPadded, "ax", @progbits
.globl WriteWorldNumberPadded
WriteWorldNumberPadded:
    addu $t0, $a0, $zero
    addu $t1, $zero, $zero
    ori $a3, $zero, 0x2710
    addu $a2, $zero, $zero
    ori $t3, $zero, 0x3F
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L800BB46C:
    andi $v0, $t0, 0xFFFF
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800BB488
     nop
    break 7
.L800BB488:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800BB4A0
     lui $at, 0x8000
    bne $v0, $at, .L800BB4A0
     nop
    break 6
.L800BB4A0:
    mflo $v1
    bne $t1, $zero, .L800BB4B8
     addu $a0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800BB4EC
     sll $v0, $a2, 16
.L800BB4B8:
    ori $t1, $zero, 0x1
    sll $v0, $a2, 16
    addiu $a2, $a2, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    j .L800BB4FC
     sb $v1, 0x0($v0)
.L800BB4EC:
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    sb $t3, 0x0($v0)
    addiu $a2, $a2, 0x1
.L800BB4FC:
    mult $a0, $a3
    mflo $a0
    sll $v1, $a3, 16
    sra $v0, $v1, 16
    mult $v0, $t2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800BB46C
     subu $t0, $t0, $a0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $t0, 0xFFFF
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine world 800BB650 SetMapNameFromWorldText
# WHAT IT DOES: Writes one of the map's texts where the menu shows the name of the place. Nothing is known to call it.
# HOW: Copies up to 23 letters and puts names in for their codes. Codes from FA to FE are copied with the letter after
#      them.
# Entry: the text's number. Exit: 1, or 0 when there are no texts.
.section .text.SetMapNameFromWorldText, "ax", @progbits
.globl SetMapNameFromWorldText
SetMapNameFromWorldText:
    lui $v1, %hi(message_texts)
    lw $v1, %lo(message_texts)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v1, $zero, .L800BB688
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A09AC)
    addiu $a0, $a0, %lo(D_800A09AC)
    jal ReportWorldWindowError
     nop
    j .L800BB7C0
     addu $v0, $zero, $zero
.L800BB688:
    addu $s0, $v1, $zero
    addu $s2, $zero, $zero
    addu $s1, $zero, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 15
    addu $v1, $v0, $s0
    addu $v0, $v0, $s0
    lbu $v1, 0x2($v1)
    lbu $v0, 0x3($v0)
    addu $s0, $s0, $v1
    sll $v0, $v0, 8
    addu $s0, $s0, $v0
.L800BB6B8:
    lbu $v0, 0x0($s0)
    nop
    addiu $v1, $v0, -0xEA
    sltiu $v0, $v1, 0x16
    beq $v0, $zero, .L800BB768
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0AE8)
    addiu $at, $at, %lo(D_800A0AE8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BB6EC:
    lbu $a0, 0x0($s0)
    ori $v0, $zero, 0xFF16
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    jal GetCharacterName
     sra $a0, $a0, 16
    sll $v1, $s2, 16
    sra $a0, $v1, 16
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800BB728
     slti $v0, $a0, 0x9
    bne $v0, $zero, .L800BB734
     addiu $s2, $s2, 0x1
.L800BB728:
    addiu $s0, $s0, 0x1
    j .L800BB78C
     addu $s2, $zero, $zero
.L800BB734:
    sll $v0, $s1, 16
    lbu $v1, 0x0($a1)
    j .L800BB778
     addiu $s1, $s1, 0x1
.L800BB744:
    lbu $v1, 0x0($s0)
    addiu $s0, $s0, 0x1
    sll $v0, $s1, 16
    addiu $s1, $s1, 0x1
    sra $v0, $v0, 16
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800BB768:
    lbu $v1, 0x0($s0)
    addiu $s0, $s0, 0x1
    sll $v0, $s1, 16
    addiu $s1, $s1, 0x1
.L800BB778:
    sra $v0, $v0, 16
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800BB78C:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L800BB6B8
     nop
.L800BB7A0:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0xFF
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v0, $zero, 0x1
.L800BB7C0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table world 800A0AE8 D_800A0AE8
.section .rodata.D_800A0AE8, "a", @progbits
.globl D_800A0AE8
D_800A0AE8:
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB6EC
    .word .L800BB768
    .word .L800BB768
    .word .L800BB768
    .word .L800BB768
    .word .L800BB768
    .word .L800BB768
    .word .L800BB768
    .word .L800BB744
    .word .L800BB744
    .word .L800BB744
    .word .L800BB744
    .word .L800BB744
    .word .L800BB7A0
