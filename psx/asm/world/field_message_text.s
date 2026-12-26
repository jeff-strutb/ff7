# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B962C OpenWorldWindow
# WHAT IT DOES: Opens a window for a text.
# HOW: A window another entity holds is left alone. The window begins with a quarter of its size, not under 8, and an
#      empty page. The table in front of the texts says where the text begins.
# Entry: the window, the text's number. Exit: 1 when the map has no texts, else 0.
.section .text.OpenWorldWindow, "ax", @progbits
.globl OpenWorldWindow
OpenWorldWindow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(message_texts)
    lw $v0, %lo(message_texts)($v0)
    addu $t1, $a1, $zero
    bne $v0, $zero, .L800B965C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09AC)
    addiu $a0, $a0, %lo(D_800A09AC)
    jal ReportWorldWindowError
     nop
    j .L800B98E0
     ori $v0, $zero, 0x1
.L800B965C:
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800B96B0
     sll $t0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B98E0
     addu $v0, $zero, $zero
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800B98E0
     addu $v0, $zero, $zero
.L800B96B0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    addu $v0, $t0, $a1
    sll $a3, $v0, 4
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800B96F4
     nop
    addiu $v0, $v0, 0x3
.L800B96F4:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    sra $v0, $v0, 2
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    bgez $v1, .L800B9728
     sra $v0, $v1, 2
    addiu $v1, $v1, 0x3
    sra $v0, $v1, 2
.L800B9728:
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800B9754
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800B9754:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800B9788
     sll $v1, $a1, 8
    ori $v0, $zero, 0x8
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800B9788:
    lui $v0, %hi(message_page)
    addiu $v0, $v0, %lo(message_page)
    addu $v0, $v1, $v0
    lui $at, %hi(fieldWindows)
    addiu $at, $at, %lo(fieldWindows)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_8008328E)
    addiu $at, $at, %lo(D_8008328E)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $at, %hi(message_page)
    addiu $at, $at, %lo(message_page)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(message_from)
    addiu $v0, $v0, %lo(message_from)
    sll $a2, $a1, 2
    addu $a2, $a2, $v0
    sll $a0, $t1, 16
    lui $v1, %hi(message_texts)
    lw $v1, %lo(message_texts)($v1)
    sra $a0, $a0, 15
    addu $a0, $a0, $v1
    sw $v1, 0x0($a2)
    lbu $a1, 0x2($a0)
    nop
    addu $a1, $a1, $v1
    lui $v1, %hi(openWindowCount)
    lbu $v1, %lo(openWindowCount)($v1)
    addu $v0, $zero, $zero
    sw $a1, 0x0($a2)
    lbu $a0, 0x3($a0)
    addiu $v1, $v1, 0x1
    sll $a0, $a0, 8
    addu $a0, $a0, $a1
    sw $a0, 0x0($a2)
    ori $a0, $zero, 0x1
    lui $at, %hi(openWindowCount)
    sb $v1, %lo(openWindowCount)($at)
    addiu $v1, $zero, -0x1
    lui $at, %hi(message_hold_frames)
    addiu $at, $at, %lo(message_hold_frames)
    addu $at, $at, $t0
    sh $a0, 0x0($at)
    lui $at, %hi(message_credit)
    addiu $at, $at, %lo(message_credit)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(message_name_at)
    addiu $at, $at, %lo(message_name_at)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(message_number)
    addiu $at, $at, %lo(message_number)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(message_number_at)
    addiu $at, $at, %lo(message_number_at)
    addu $at, $at, $t0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a3
    sh $a0, 0x0($at)
.L800B98E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B98F0 GrowWorldWindow
# WHAT IT DOES: Opens a window by one step.
# HOW: Each step adds a quarter of the full size, until it is reached. Then the writing begins.
# Entry: the window. Exit: nothing.
.section .text.GrowWorldWindow, "ax", @progbits
.globl GrowWorldWindow
GrowWorldWindow:
    addiu $sp, $sp, -0x28
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    sw $ra, 0x20($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800B9954
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800B9B1C
     nop
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800B9B1C
     nop
.L800B9954:
    addu $v0, $v0, $a1
    sll $a0, $v0, 4
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800B997C
     nop
    addiu $v1, $v1, 0x3
.L800B997C:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800B99C8
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B99C8:
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B9A08
     nop
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800B9A08:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800B9A28
     nop
    addiu $v1, $v1, 0x3
.L800B9A28:
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800B9A74
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B9A74:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B9AB4
     nop
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800B9AB4:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800B9B1C
     nop
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800B9B1C
     ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B9B1C:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800BA938 ScrollWorldWindowLine
# WHAT IT DOES: Moves the text of a full window up by one line.
# HOW: Two points each frame until a multiple of 16 is reached. Then the writing goes on.
# Entry: the window. Exit: nothing.
.section .text.ScrollWorldWindowLine, "ax", @progbits
.globl ScrollWorldWindowLine
ScrollWorldWindowLine:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800BA99C
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BA9F0
     nop
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800BA9F0
     nop
.L800BA99C:
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    andi $v0, $a0, 0xF
    beq $v0, $zero, .L800BA9DC
     addiu $v0, $a0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800BA9F0
     nop
.L800BA9DC:
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800BA9F0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800BAA00 ScrollWorldWindowPage
# WHAT IT DOES: Moves a whole page up and out of its window.
# HOW: The speed is a quarter of how long the button has been held. When the page is out a new one begins.
# Entry: the window. Exit: nothing.
.section .text.ScrollWorldWindowPage, "ax", @progbits
.globl ScrollWorldWindowPage
ScrollWorldWindowPage:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    sw $ra, 0x18($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800BAA64
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BAB50
     nop
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800BAB50
     nop
.L800BAA64:
    sll $a0, $a1, 1
    addu $v0, $a0, $a1
    sll $a1, $v0, 4
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a2, $v0, $zero
    addu $v0, $v0, $v1
    blez $v0, .L800BAB40
     ori $v0, $zero, 0x9
    lui $v0, %hi(message_hold_frames)
    addiu $v0, $v0, %lo(message_hold_frames)
    addu $a0, $a0, $v0
    lhu $v0, 0x0($a0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $a2, $v0
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lw $v0, 0x78($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800BAB14
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800BAB50
     ori $v0, $zero, 0x80
    j .L800BAB50
     sh $v0, 0x0($a0)
.L800BAB14:
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800BAB50
     ori $v0, $zero, 0x1
    j .L800BAB50
     sh $v0, 0x0($a0)
.L800BAB40:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800BAB50:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800BAB60 ClearWorldWindowPage
# WHAT IT DOES: Begins an empty page in a window.
# HOW: Clears the lengths and the place of the text, and goes on writing.
# Entry: the window. Exit: nothing.
.section .text.ClearWorldWindowPage, "ax", @progbits
.globl ClearWorldWindowPage
ClearWorldWindowPage:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    beq $v1, $v0, .L800BABC4
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BAC60
     nop
    lui $a0, %hi(D_800A09BC)
    addiu $a0, $a0, %lo(D_800A09BC)
    jal ShowDebugValue
     ori $a2, $zero, 0x1
    j .L800BAC60
     nop
.L800BABC4:
    sll $a0, $a1, 1
    addu $v0, $a0, $a1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a1, 8
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(message_page)
    addiu $at, $at, %lo(message_page)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(message_hold_frames)
    addiu $at, $at, %lo(message_hold_frames)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800BAC60:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
