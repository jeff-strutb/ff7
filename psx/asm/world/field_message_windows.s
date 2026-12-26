# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B89C4 AskWorldWindowToClose
# WHAT IT DOES: Tells a window to close.
# HOW: One that writes, waits for the button or moves a line up begins to shrink. While it opens the answer is 0, so it
#      can be asked again. In the other states nothing happens and the answer is 1.
# Entry: the window. Exit: 0 while it opens, else 1.
.section .text.AskWorldWindowToClose, "ax", @progbits
.globl AskWorldWindowToClose
AskWorldWindowToClose:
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
    beq $v0, $zero, .L800B8A50
     sll $v0, $v1, 2
    lui $at, %hi(D_800A08D8)
    addiu $at, $at, %lo(D_800A08D8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B8A20:
    j .L800B8A54
     addu $v0, $zero, $zero
.L800B8A28:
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
.L800B8A50:
    ori $v0, $zero, 0x1
.L800B8A54:
    jr $ra
     nop

# @table world 800A08D8 D_800A08D8
.section .rodata.D_800A08D8, "a", @progbits
.globl D_800A08D8
D_800A08D8:
    .word .L800B8A20
    .word .L800B8A28
    .word .L800B8A50
    .word .L800B8A28
    .word .L800B8A50
    .word .L800B8A28
    .word .L800B8A50
    .word .L800B8A28
    .word .L800B8A50
    .word .L800B8A50
    .word .L800B8A28
    .word .L800B8A50
    .word .L800B8A28

# @routine world 800B8A5C SetWorldWindowStyle
# WHAT IT DOES: Sets how a window is drawn and whether the player may close it.
# HOW: Stores both.
# Entry: the window, the style, the locks. Exit: nothing.
.section .text.SetWorldWindowStyle, "ax", @progbits
.globl SetWorldWindowStyle
SetWorldWindowStyle:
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

# @routine world 800B8B00 SetWorldWindowFrame
# WHAT IT DOES: Sets the place and size of a window and keeps it on the screen.
# HOW: It stays between 8 and 312 across and between 8 and 224 down. What lies outside is moved in and traced.
# Entry: the window, its corner, its width and height. Exit: nothing.
.section .text.SetWorldWindowFrame, "ax", @progbits
.globl SetWorldWindowFrame
SetWorldWindowFrame:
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
    beq $v0, $zero, .L800B8B68
     sw $ra, 0x24($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B8B68
     ori $s1, $zero, 0x8
    lui $a0, %hi(D_800A090C)
    addiu $a0, $a0, %lo(D_800A090C)
    jal ShowDebugValue
     ori $a2, $zero, 0x2
.L800B8B68:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    addu $a1, $v0, $v1
    slti $v0, $a1, 0x139
    bne $v0, $zero, .L800B8BBC
     sll $v0, $s0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B8BB4
     ori $v0, $zero, 0x138
    lui $a0, %hi(D_800A090C)
    addiu $a0, $a0, %lo(D_800A090C)
    jal ShowDebugValue
     ori $a2, $zero, 0x3
    ori $v0, $zero, 0x138
.L800B8BB4:
    subu $s1, $v0, $s2
    sll $v0, $s0, 16
.L800B8BBC:
    sra $a1, $v0, 16
    slti $v0, $a1, 0x8
    beq $v0, $zero, .L800B8BF8
     sll $v0, $s0, 16
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B8BF4
     ori $s0, $zero, 0x8
    lui $a0, %hi(D_800A091C)
    addiu $a0, $a0, %lo(D_800A091C)
    jal ShowDebugValue
     ori $a2, $zero, 0x2
.L800B8BF4:
    sll $v0, $s0, 16
.L800B8BF8:
    sra $v0, $v0, 16
    sll $v1, $s3, 16
    sra $v1, $v1, 16
    addu $a1, $v0, $v1
    slti $v0, $a1, 0xE1
    bne $v0, $zero, .L800B8C44
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B8C40
     ori $v0, $zero, 0xE0
    lui $a0, %hi(D_800A091C)
    addiu $a0, $a0, %lo(D_800A091C)
    jal ShowDebugValue
     ori $a2, $zero, 0x3
    ori $v0, $zero, 0xE0
.L800B8C40:
    subu $s0, $v0, $s3
.L800B8C44:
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

# @routine world 800B8CBC MoveWorldWindow
# WHAT IT DOES: Moves a window by a distance.
# HOW: Adds it to the corner; the edge of the screen is not looked at.
# Entry: the window, the way across, the way down. Exit: nothing.
.section .text.MoveWorldWindow, "ax", @progbits
.globl MoveWorldWindow
MoveWorldWindow:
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

# @routine world 800B8D20 SetWorldWindowHeight
# WHAT IT DOES: Sets the height of a window.
# HOW: Stores it.
# Entry: the window, the height. Exit: nothing.
.section .text.SetWorldWindowHeight, "ax", @progbits
.globl SetWorldWindowHeight
SetWorldWindowHeight:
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

# @routine world 800B8D4C RunWorldWindow
# WHAT IT DOES: Shows a message in a window, one step a frame, until it is closed.
# HOW: The window's state says what is due: open, write, wait for the button, move the text, close. A window whose lock 1
#      is set stays when the text has ended.
# Entry: the window, the text's number. Exit: 1 when the message is over, else 0.
.section .text.RunWorldWindow, "ax", @progbits
.globl RunWorldWindow
RunWorldWindow:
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
    beq $v0, $zero, .L800B90AC
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0930)
    addiu $at, $at, %lo(D_800A0930)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B8DA0:
    andi $a0, $a0, 0xFF
    jal OpenWorldWindow
     andi $a1, $a1, 0xFF
    j .L800B90A4
     nop
.L800B8DB4:
    jal GrowWorldWindow
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8DC4:
    jal WriteWorldWindowText
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8DD4:
    jal ScrollWorldWindowLine
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8DE4:
    jal ScrollWorldWindowPage
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8DF4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B90AC
     andi $v0, $a0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8E3C:
    andi $v1, $a0, 0xFF
    lui $v0, %hi(message_wait)
    addiu $v0, $v0, %lo(message_wait)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800B8E84
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8E84:
    addiu $v0, $a1, -0x1
    j .L800B90AC
     sh $v0, 0x0($a3)
.L800B8E90:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B90AC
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
    bgez $v1, .L800B8EEC
     nop
    addiu $v1, $v0, 0x6
.L800B8EEC:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800B90B0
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
    j .L800B90AC
     sh $v0, 0x0($a1)
.L800B8F5C:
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
    bne $v0, $zero, .L800B90B0
     addu $v0, $zero, $zero
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B90AC
     ori $v0, $zero, 0x7
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal ShrinkWorldWindow
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B8FCC:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B90B0
     addu $v0, $zero, $zero
    j .L800B908C
     nop
.L800B8FF4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B90AC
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
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B908C:
    jal ClearWorldWindowPage
     andi $a0, $a0, 0xFF
    j .L800B90B0
     addu $v0, $zero, $zero
.L800B909C:
    jal ShrinkWorldWindow
     andi $a0, $a0, 0xFF
.L800B90A4:
    bne $v0, $zero, .L800B90B0
     ori $v0, $zero, 0x1
.L800B90AC:
    addu $v0, $zero, $zero
.L800B90B0:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table world 800A0930 D_800A0930
.section .rodata.D_800A0930, "a", @progbits
.globl D_800A0930
D_800A0930:
    .word .L800B8DA0
    .word .L800B8DB4
    .word .L800B8DC4
    .word .L800B8E3C
    .word .L800B8E90
    .word .L800B909C
    .word .L800B8F5C
    .word .L800B909C
    .word .L800B8DD4
    .word .L800B908C
    .word .L800B90AC
    .word .L800B8FF4
    .word .L800B8DE4
    .word .L800B8DF4
    .word .L800B8FCC

# @routine world 800B90C0 RunWorldChoiceWindow
# WHAT IT DOES: Shows a message with answers and gives the chosen one.
# HOW: As RunWorldWindow. When the text has ended, the keys up and down move the hand between the first and the last
#      line of the answers, with a sound, and the button takes one.
# Entry: the window, the text's number, the first and last line of the answers, where the chosen line is kept.
# Exit: 1 when the question is over, else 0.
.section .text.RunWorldChoiceWindow, "ax", @progbits
.globl RunWorldChoiceWindow
RunWorldChoiceWindow:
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
    beq $v0, $zero, .L800B95C4
     addu $s3, $a3, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0970)
    addiu $at, $at, %lo(D_800A0970)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B9130:
    andi $a0, $s0, 0xFF
    jal OpenWorldWindow
     andi $a1, $a1, 0xFF
    beq $v0, $zero, .L800B95C4
     ori $v0, $zero, 0x1
    j .L800B95C8
     nop
.L800B914C:
    jal GrowWorldWindow
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B915C:
    jal WriteWorldWindowText
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B916C:
    jal ScrollWorldWindowLine
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B917C:
    jal ScrollWorldWindowPage
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B918C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B95C4
     andi $v0, $s0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B91D4:
    andi $v1, $s0, 0xFF
    lui $v0, %hi(message_wait)
    addiu $v0, $v0, %lo(message_wait)
    sll $a2, $v1, 1
    addu $a3, $a2, $v0
    lh $v0, 0x0($a3)
    nop
    bne $v0, $zero, .L800B921C
     addu $a1, $v0, $zero
    addu $v0, $a2, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B921C:
    addiu $v0, $a1, -0x1
    j .L800B95C4
     sh $v0, 0x0($a3)
.L800B9228:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B95C4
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
    bgez $v1, .L800B9284
     nop
    addiu $v1, $v0, 0x6
.L800B9284:
    lui $v0, %hi(window_lines_up)
    addiu $v0, $v0, %lo(window_lines_up)
    addu $a1, $a1, $v0
    lh $v0, 0x0($a1)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    bne $a2, $v1, .L800B95C8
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
    j .L800B95C4
     sh $v0, 0x0($a1)
.L800B92F4:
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
    bne $v0, $zero, .L800B95C8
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
    beq $v0, $zero, .L800B9384
     andi $v0, $s2, 0xFF
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B9374
     nop
    jal PlayWorldChoiceSound
     nop
.L800B9374:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s1)
.L800B9384:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x70($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800B93D0
     andi $v1, $s3, 0xFF
    lh $v0, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B93C0
     nop
    jal PlayWorldChoiceSound
     nop
.L800B93C0:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s1)
.L800B93D0:
    lh $v0, 0x0($s1)
    andi $v1, $s2, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B93E8
     andi $v0, $s2, 0xFF
    sh $v0, 0x0($s1)
.L800B93E8:
    lh $v1, 0x0($s1)
    andi $v0, $s3, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B9404
     andi $v1, $s0, 0xFF
    andi $v0, $s3, 0xFF
    sh $v0, 0x0($s1)
.L800B9404:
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
    beq $v0, $zero, .L800B95C8
     addu $v0, $zero, $zero
    jal PlayWorldChoiceSound
     nop
    ori $v0, $zero, 0x7
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal ShrinkWorldWindow
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B9488:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B95C8
     addu $v0, $zero, $zero
    j .L800B9548
     nop
.L800B94B0:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x80($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B95C4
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
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B9548:
    jal ClearWorldWindowPage
     andi $a0, $s0, 0xFF
    j .L800B95C8
     addu $v0, $zero, $zero
.L800B9558:
    jal ShrinkWorldWindow
     andi $a0, $s0, 0xFF
    beq $v0, $zero, .L800B958C
     andi $v1, $s0, 0xFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800B95C8
     ori $v0, $zero, 0x1
.L800B958C:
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
.L800B95C4:
    addu $v0, $zero, $zero
.L800B95C8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table world 800A0970 D_800A0970
.section .rodata.D_800A0970, "a", @progbits
.globl D_800A0970
D_800A0970:
    .word .L800B9130
    .word .L800B914C
    .word .L800B915C
    .word .L800B91D4
    .word .L800B9228
    .word .L800B9558
    .word .L800B92F4
    .word .L800B9558
    .word .L800B916C
    .word .L800B9548
    .word .L800B95C4
    .word .L800B94B0
    .word .L800B917C
    .word .L800B918C
    .word .L800B9488
