# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D579C OpenFieldWindow
# WHAT IT DOES: Opens a window for a text.
# HOW: A window another entity holds is left alone. The window begins with a quarter of its size, not under 8, and an
#      empty page. The table in front of the texts says where the text begins.
# Entry: the window, the text's number. Exit: 1 when the field has no texts, else 0.
.section .text.OpenFieldWindow, "ax", @progbits
.globl OpenFieldWindow
OpenFieldWindow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(field_texts)
    lw $v0, %lo(field_texts)($v0)
    addu $t1, $a1, $zero
    bne $v0, $zero, .L800D57CC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A10DC)
    addiu $a0, $a0, %lo(D_800A10DC)
    jal ScriptErrorShow
     nop
    j .L800D5A50
     ori $v0, $zero, 0x1
.L800D57CC:
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D5820
     sll $t0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D5A50
     addu $v0, $zero, $zero
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D5A50
     addu $v0, $zero, $zero
.L800D5820:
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
    bgez $v0, .L800D5864
     nop
    addiu $v0, $v0, 0x3
.L800D5864:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    sra $v0, $v0, 2
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    bgez $v1, .L800D5898
     sra $v0, $v1, 2
    addiu $v1, $v1, 0x3
    sra $v0, $v1, 2
.L800D5898:
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800D58C4
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800D58C4:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800D58F8
     sll $v1, $a1, 8
    ori $v0, $zero, 0x8
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800D58F8:
    lui $v0, %hi(window_pages)
    addiu $v0, $v0, %lo(window_pages)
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
    lui $at, %hi(window_pages)
    addiu $at, $at, %lo(window_pages)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(window_text_from)
    addiu $v0, $v0, %lo(window_text_from)
    sll $a2, $a1, 2
    addu $a2, $a2, $v0
    sll $a0, $t1, 16
    lui $v1, %hi(field_texts)
    lw $v1, %lo(field_texts)($v1)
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
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $t0
    sh $a0, 0x0($at)
    lui $at, %hi(window_letter_credit)
    addiu $at, $at, %lo(window_letter_credit)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(window_name_at)
    addiu $at, $at, %lo(window_name_at)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
    lui $at, %hi(window_number_at)
    addiu $at, $at, %lo(window_number_at)
    addu $at, $at, $t0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a3
    sh $a0, 0x0($at)
.L800D5A50:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D5A60 GrowFieldWindow
# WHAT IT DOES: Opens a window by one step.
# HOW: Each step adds a quarter of the full size, until it is reached. Then the writing begins.
# Entry: the window. Exit: nothing.
.section .text.GrowFieldWindow, "ax", @progbits
.globl GrowFieldWindow
GrowFieldWindow:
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
    beq $v1, $v0, .L800D5AC4
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D5C8C
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D5C8C
     nop
.L800D5AC4:
    addu $v0, $v0, $a1
    sll $a0, $v0, 4
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800D5AEC
     nop
    addiu $v1, $v1, 0x3
.L800D5AEC:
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
    beq $v0, $zero, .L800D5B38
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800D5B38:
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
    beq $v0, $zero, .L800D5B78
     nop
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800D5B78:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800D5B98
     nop
    addiu $v1, $v1, 0x3
.L800D5B98:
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
    beq $v0, $zero, .L800D5BE4
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800D5BE4:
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
    beq $v0, $zero, .L800D5C24
     nop
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800D5C24:
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800D5C8C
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
    bne $v1, $v0, .L800D5C8C
     ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800D5C8C:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800D5C9C WriteFieldWindowText
# WHAT IT DOES: Writes the next letters of a message into its window.
# HOW: Each frame gives some credit, by the option for the speed and by how long the button is held; each letter costs a
#      part of it. Names, numbers and saved text stand in the text as codes and are put on the page letter by letter,
#      so the text stays at the code until they are done. E0 and E1 are ten and four spaces, E2 to E4 stand for two
#      letters. A full window waits, and so does the end of a page or of the text. Code FE leads another code: DC and E0
#      wait in their own way, DD waits a time, DE, DF and E1 are three ways to write a number, E2 a piece of the saved
#      variables, D2 to DB and E9 are kept for the drawing.
#      In the Japanese release E0 to E4 are letters like others.
# Entry: the window. Exit: nothing.
.section .text.WriteFieldWindowText, "ax", @progbits
.globl WriteFieldWindowText
WriteFieldWindowText:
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
    beq $v1, $v0, .L800D5D24
     sh $a0, 0x10($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D6D10
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D6D10
     nop
.L800D5D24:
    sll $v1, $a1, 1
    addu $v0, $v1, $a1
    sll $v0, $v0, 4
    lui $at, %hi(D_800832A2)
    addiu $at, $at, %lo(D_800832A2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800D5D58
     ori $a1, $zero, 0x100
    j .L800D5E5C
     ori $s5, $zero, 0x1
.L800D5D58:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x78($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800D5DB0
     nop
    lui $v0, %hi(window_hold_frames)
    addiu $v0, $v0, %lo(window_hold_frames)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800D5DE4
     ori $v0, $zero, 0x80
    j .L800D5DE4
     sh $v0, 0x0($v1)
.L800D5DB0:
    lui $v0, %hi(window_hold_frames)
    addiu $v0, $v0, %lo(window_hold_frames)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800D5DE4
     ori $v0, $zero, 0x1
    sh $v0, 0x0($v1)
.L800D5DE4:
    lui $v1, %hi(fieldMessageSpeed)
    lbu $v1, %lo(fieldMessageSpeed)($v1)
    nop
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L800D5E4C
     ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sra $v0, $v0, 5
    addiu $a1, $v0, 0x2
    j .L800D5E5C
     ori $s5, $zero, 0x1
.L800D5E10:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s6
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $fp
    sh $v0, 0x0($at)
    lui $at, %hi(window_letter_credit)
    addiu $at, $at, %lo(window_letter_credit)
    addu $at, $at, $fp
    sh $zero, 0x0($at)
    j .L800D6CCC
     nop
.L800D5E4C:
    ori $a1, $zero, 0x2
    addiu $v0, $v1, -0x80
    sra $v0, $v0, 5
    addiu $s5, $v0, 0x1
.L800D5E5C:
    lhu $t3, 0x10($sp)
    nop
    sll $a2, $t3, 16
    sra $t0, $a2, 16
    sll $a3, $t0, 1
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    mult $s5, $v0
    lui $t1, %hi(window_letter_credit)
    addiu $t1, $t1, %lo(window_letter_credit)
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
    beq $v0, $zero, .L800D6CCC
     nop
    addu $s7, $t1, $zero
    addu $s3, $t0, $zero
    addu $fp, $a3, $zero
    addu $v0, $a3, $s3
    sll $s6, $v0, 4
    lui $v1, %hi(window_pages)
    addiu $v1, $v1, %lo(window_pages)
    sll $v0, $s3, 8
    addu $s4, $v0, $v1
    sll $v0, $s3, 2
    lui $t3, %hi(window_text_from)
    addiu $t3, $t3, %lo(window_text_from)
    addu $s2, $v0, $t3
    sra $v0, $a2, 14
.L800D5F04:
    lui $t3, %hi(window_text_from)
    addiu $t3, $t3, %lo(window_text_from)
    addu $v0, $v0, $t3
    lw $v0, 0x0($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0xE0
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800D6C18
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1110)
    addiu $at, $at, %lo(D_800A1110)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D5F4C:
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $s6
    sh $v0, 0x0($at)
    addu $v0, $fp, $s7
    j .L800D6CCC
     sh $zero, 0x0($v0)
.L800D5F6C:
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $s6
    lh $v0, 0x0($at)
    lui $at, %hi(D_8008328A)
    addiu $at, $at, %lo(D_8008328A)
    addu $at, $at, $s6
    lh $a0, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800D5F9C
     nop
    addiu $v1, $v0, 0x6
.L800D5F9C:
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $fp
    lh $v0, 0x0($at)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    beq $a0, $v1, .L800D5E10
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
    j .L800D6CA0
     sh $v0, 0x16($v1)
.L800D6030:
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
    j .L800D66C0
     ori $v0, $zero, 0x1
.L800D6064:
    addu $a2, $zero, $zero
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $a0, $v0, 4
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lw $v0, 0x0($s2)
    addu $a1, $a0, $v1
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
.L800D608C:
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    addu $v0, $s4, $v0
    sb $zero, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a1)
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    slti $v0, $v0, 0x4
    addiu $v1, $v1, 0x1
    bne $v0, $zero, .L800D608C
     sh $v1, 0x12($a1)
    j .L800D6CA0
     nop
.L800D60FC:
    addu $a2, $zero, $zero
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $a0, $v0, 4
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lw $v0, 0x0($s2)
    addu $a1, $a0, $v1
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
.L800D6124:
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    addu $v0, $s4, $v0
    sb $zero, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a1)
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    slti $v0, $v0, 0xA
    addiu $v1, $v1, 0x1
    bne $v0, $zero, .L800D6124
     sh $v1, 0x12($a1)
    j .L800D6CA0
     nop
.L800D6194:
    sll $a0, $s3, 1
    addu $a0, $a0, $s3
    lw $v0, 0x0($s2)
    sll $a0, $a0, 4
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0xC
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
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    addu $v0, $s4, $v0
    sb $zero, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    j .L800D62D0
     sh $v0, 0x14($v1)
.L800D6228:
    sll $a0, $s3, 1
    addu $a0, $a0, $s3
    sll $a0, $a0, 4
    lw $v0, 0x0($s2)
    j .L800D6254
     ori $v1, $zero, 0xE
.L800D6240:
    sll $a0, $s3, 1
    addu $a0, $a0, $s3
    sll $a0, $a0, 4
    lw $v0, 0x0($s2)
    ori $v1, $zero, 0xA9
.L800D6254:
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $a1, %hi(fieldWindows)
    addiu $a1, $a1, %lo(fieldWindows)
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a1, $a0, $a1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a1)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0x2
    addu $v0, $s4, $v0
    sb $v1, 0x0($v0)
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a1)
.L800D62D0:
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(D_80083286)
    addiu $at, $at, %lo(D_80083286)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800D6CA0
     nop
.L800D6300:
    lw $v0, 0x0($s2)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $s0, $v0, -0xEA
    jal GetCharacterName
     andi $a0, $s0, 0xFFFF
    lui $v1, %hi(window_name_at)
    addiu $v1, $v1, %lo(window_name_at)
    sll $a3, $s3, 1
    addu $a2, $a3, $v1
    lh $a0, 0x0($a2)
    nop
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D6350
     slti $v0, $a0, 0x9
    bne $v0, $zero, .L800D6368
     addu $a0, $a3, $s3
.L800D6350:
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    j .L800D6CA0
     sh $zero, 0x0($a2)
.L800D6368:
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
    j .L800D6A54
     addu $v1, $a3, $s7
.L800D63E0:
    lw $v1, 0x0($s2)
    nop
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(countdown_seconds)
    addiu $at, $at, %lo(countdown_seconds)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $s0, $zero, 0xFF
    bne $a0, $s0, .L800D64AC
     sll $a2, $s3, 1
    lui $v0, %hi(window_name_at)
    addiu $v0, $v0, %lo(window_name_at)
    addu $a1, $a2, $v0
    lh $v0, 0x0($a1)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800D6434
     addu $a0, $a2, $s3
    j .L800D64F4
     addiu $v0, $v1, 0x1
.L800D6434:
    sll $a0, $a0, 4
    lui $at, %hi(D_80083288)
    addiu $at, $at, %lo(D_80083288)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0xA9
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
    j .L800D6A54
     addu $v1, $a2, $s7
.L800D64AC:
    jal GetCharacterName
     nop
    lui $v1, %hi(window_name_at)
    addiu $v1, $v1, %lo(window_name_at)
    sll $a2, $s3, 1
    addu $a1, $a2, $v1
    lh $a0, 0x0($a1)
    nop
    addu $v1, $v0, $a0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $s0, .L800D64E8
     slti $v0, $a0, 0x9
    bne $v0, $zero, .L800D6500
     addu $a0, $a2, $s3
.L800D64E8:
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
.L800D64F4:
    sw $v0, 0x0($s2)
    j .L800D6CA0
     sh $zero, 0x0($a1)
.L800D6500:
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
    j .L800D6A54
     addu $v1, $a2, $s7
.L800D6578:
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
    beq $v0, $zero, .L800D6C18
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1190)
    addiu $at, $at, %lo(D_800A1190)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D6618:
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
    j .L800D66AC
     ori $v0, $zero, 0xD
.L800D6664:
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
.L800D66AC:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
.L800D66C0:
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addu $a0, $a0, $s7
    j .L800D6CCC
     sh $zero, 0x0($a0)
.L800D66DC:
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
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    addu $a2, $t1, $v0
    lh $a0, 0x0($a2)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800D6808
     sll $v0, $s3, 4
    jal ReadMessageVariable
     addu $a0, $s3, $zero
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    nop
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800D676C
     addu $s0, $v0, $zero
    lui $a0, %hi(D_800A10F8)
    addiu $a0, $a0, %lo(D_800A10F8)
    andi $a1, $s0, 0xFFFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D676C:
    lw $v0, 0x0($s2)
    nop
    lbu $v1, 0x1($v0)
    ori $v0, $zero, 0xDF
    beq $v1, $v0, .L800D67E8
     slti $v0, $v1, 0xE0
    beq $v0, $zero, .L800D679C
     ori $v0, $zero, 0xDE
    beq $v1, $v0, .L800D67B0
     andi $a0, $s0, 0xFFFF
    j .L800D699C
     nop
.L800D679C:
    ori $v0, $zero, 0xE1
    beq $v1, $v0, .L800D67CC
     andi $a0, $s0, 0xFFFF
    j .L800D699C
     nop
.L800D67B0:
    sll $v0, $s3, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToFieldText
     addu $a1, $v0, $a1
    j .L800D699C
     nop
.L800D67CC:
    sll $v0, $s3, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToPaddedFieldText
     addu $a1, $v0, $a1
    j .L800D699C
     nop
.L800D67E8:
    andi $a0, $s0, 0xFFFF
    sll $v0, $s3, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToHexFieldText
     addu $a1, $v0, $a1
    j .L800D699C
     nop
.L800D6808:
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    addu $v0, $v0, $v1
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D6830
     slti $v0, $a0, 0x10
    bne $v0, $zero, .L800D69F0
     nop
.L800D6830:
    addiu $v0, $t2, 0x1
    sw $v0, 0x0($s2)
    addiu $v0, $zero, -0x1
    lui $v1, %hi(window_number)
    addiu $v1, $v1, %lo(window_number)
    addu $v1, $t1, $v1
    j .L800D69AC
     sh $v0, 0x0($a2)
.L800D6850:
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
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    addu $a2, $t1, $v0
    lh $a1, 0x0($a2)
    addiu $v0, $zero, -0x1
    bne $a1, $v0, .L800D69C0
     sll $v0, $s3, 4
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
    beq $v0, $zero, .L800D691C
     or $s1, $s1, $v1
    lui $a0, %hi(D_800A1100)
    addiu $a0, $a0, %lo(D_800A1100)
    addu $a1, $s0, $zero
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D691C
     addu $a1, $s1, $zero
    lui $a0, %hi(D_800A1108)
    addiu $a0, $a0, %lo(D_800A1108)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D691C:
    andi $a1, $s1, 0xFFFF
    beq $a1, $zero, .L800D6978
     addu $a2, $zero, $zero
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    sll $v0, $s3, 4
    addu $t0, $v0, $v1
    andi $a3, $s0, 0xFFFF
    lui $t1, %hi(savedVars)
    addiu $t1, $t1, %lo(savedVars)
.L800D6944:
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
    bne $a0, $zero, .L800D6944
     sb $v0, 0x0($v1)
.L800D6978:
    lui $v0, %hi(window_number_text)
    addiu $v0, $v0, %lo(window_number_text)
    sll $v1, $s3, 4
    addu $v1, $v1, $v0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xFF
    sb $v0, 0x0($v1)
.L800D699C:
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    sll $v1, $s3, 1
    addu $v1, $v1, $v0
.L800D69AC:
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800D6CA0
     sh $v0, 0x0($v1)
.L800D69C0:
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    addu $v0, $v0, $v1
    addu $a1, $v0, $a1
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800D69F0
     addiu $v0, $a0, 0x5
    sw $v0, 0x0($s2)
    addiu $v0, $zero, -0x1
    j .L800D6CA0
     sh $v0, 0x0($a2)
.L800D69F0:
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
.L800D6A54:
    lhu $v0, 0x0($v1)
    nop
    subu $v0, $v0, $s5
    j .L800D6CA0
     sh $v0, 0x0($v1)
.L800D6A68:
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
    j .L800D6CA0
     nop
.L800D6AD4:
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
    lui $v1, %hi(window_rest_frames)
    addiu $v1, $v1, %lo(window_rest_frames)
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
    j .L800D6CCC
     sh $v0, 0x14($a2)
.L800D6BB4:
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
.L800D6C18:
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
.L800D6CA0:
    lhu $t3, 0x10($sp)
    nop
    sll $a2, $t3, 16
    sra $v0, $a2, 15
    addu $v0, $v0, $s7
    lh $v1, 0x0($v0)
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D5F04
     sra $v0, $a2, 14
.L800D6CCC:
    lhu $t3, 0x10($sp)
    lui $a1, %hi(window_pages)
    addiu $a1, $a1, %lo(window_pages)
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
.L800D6D10:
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

# @table field 800A1110 D_800A1110
.section .rodata.D_800A1110, "a", @progbits
.globl D_800A1110
D_800A1110:
    .word .L800D60FC
    .word .L800D6064
    .word .L800D6194
    .word .L800D6228
    .word .L800D6240
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D5F6C
    .word .L800D6030
    .word .L800D6030
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D6300
    .word .L800D63E0
    .word .L800D63E0
    .word .L800D63E0
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6BB4
    .word .L800D6BB4
    .word .L800D6BB4
    .word .L800D6BB4
    .word .L800D6578
    .word .L800D5F4C

# @table field 800A1190 D_800A1190
.section .rodata.D_800A1190, "a", @progbits
.globl D_800A1190
D_800A1190:
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6A68
    .word .L800D6618
    .word .L800D6AD4
    .word .L800D66DC
    .word .L800D66DC
    .word .L800D6664
    .word .L800D66DC
    .word .L800D6850
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6C18
    .word .L800D6A68

# @routine field 800D6D44 ScrollFieldWindowLine
# WHAT IT DOES: Moves the text of a full window up by one line.
# HOW: Two points each frame until a multiple of 16 is reached. Then the writing goes on.
# Entry: the window. Exit: nothing.
.section .text.ScrollFieldWindowLine, "ax", @progbits
.globl ScrollFieldWindowLine
ScrollFieldWindowLine:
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
    beq $v1, $v0, .L800D6DA8
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D6DFC
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D6DFC
     nop
.L800D6DA8:
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    andi $v0, $a0, 0xF
    beq $v0, $zero, .L800D6DE8
     addiu $v0, $a0, -0x2
    lui $at, %hi(D_80083284)
    addiu $at, $at, %lo(D_80083284)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D6DFC
     nop
.L800D6DE8:
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D6DFC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D6E0C ScrollFieldWindowPage
# WHAT IT DOES: Moves a whole page up and out of its window.
# HOW: The speed is a quarter of how long the button has been held. When the page is out a new one begins.
# Entry: the window. Exit: nothing.
.section .text.ScrollFieldWindowPage, "ax", @progbits
.globl ScrollFieldWindowPage
ScrollFieldWindowPage:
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
    beq $v1, $v0, .L800D6E70
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D6F5C
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D6F5C
     nop
.L800D6E70:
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
    blez $v0, .L800D6F4C
     ori $v0, $zero, 0x9
    lui $v0, %hi(window_hold_frames)
    addiu $v0, $v0, %lo(window_hold_frames)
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
    beq $v0, $zero, .L800D6F20
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800D6F5C
     ori $v0, $zero, 0x80
    j .L800D6F5C
     sh $v0, 0x0($a0)
.L800D6F20:
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800D6F5C
     ori $v0, $zero, 0x1
    j .L800D6F5C
     sh $v0, 0x0($a0)
.L800D6F4C:
    lui $at, %hi(D_800832A0)
    addiu $at, $at, %lo(D_800832A0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800D6F5C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D6F6C StartFieldWindowPage
# WHAT IT DOES: Begins an empty page in a window.
# HOW: Clears the lengths and the place of the text, and goes on writing.
# Entry: the window. Exit: nothing.
.section .text.StartFieldWindowPage, "ax", @progbits
.globl StartFieldWindowPage
StartFieldWindowPage:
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
    beq $v1, $v0, .L800D6FD0
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D706C
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D706C
     nop
.L800D6FD0:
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
    lui $at, %hi(window_pages)
    addiu $at, $at, %lo(window_pages)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800D706C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D707C ShrinkFieldWindow
# WHAT IT DOES: Closes a window by one step.
# HOW: Each step takes a quarter of the full size away, down to 8. Then the window is free again.
# Entry: the window. Exit: 1 when it is closed, else 0. When another entity holds the
#      window no result is set; it is 0 while the trace is off.
.section .text.ShrinkFieldWindow, "ax", @progbits
.globl ShrinkFieldWindow
ShrinkFieldWindow:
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
    beq $v1, $v0, .L800D70E0
     sll $v0, $a1, 1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D725C
     nop
    lui $a0, %hi(D_800A10EC)
    addiu $a0, $a0, %lo(D_800A10EC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x1
    j .L800D725C
     nop
.L800D70E0:
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    lui $at, %hi(D_80083280)
    addiu $at, $at, %lo(D_80083280)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $a1, $v0, $zero
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800D7134
     ori $v0, $zero, 0x8
    lui $at, %hi(D_8008327C)
    addiu $at, $at, %lo(D_8008327C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800D712C
     nop
    addiu $v0, $v0, 0x3
.L800D712C:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800D7134:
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
    bne $v0, $zero, .L800D71A4
     ori $v0, $zero, 0x8
    lui $at, %hi(D_8008327E)
    addiu $at, $at, %lo(D_8008327E)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800D719C
     nop
    addiu $v0, $v0, 0x3
.L800D719C:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800D71A4:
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
    beq $v0, $zero, .L800D725C
     addu $v0, $zero, $zero
    lui $at, %hi(D_80083282)
    addiu $at, $at, %lo(D_80083282)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800D7258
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
    j .L800D725C
     ori $v0, $zero, 0x1
.L800D7258:
    addu $v0, $zero, $zero
.L800D725C:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800D726C ReadMessageVariable
# WHAT IT DOES: Gives the number a text shows next.
# HOW: Each of the window's eight numbers has a kind: 0 is the number itself, the others name one or two bytes of the
#      saved variables, by five blocks of 256, or of the variables that are not saved.
# Entry: the window. Exit: the number, 0 for another kind.
.section .text.ReadMessageVariable, "ax", @progbits
.globl ReadMessageVariable
ReadMessageVariable:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a1, %hi(messageVarBank)
    addiu $a1, $a1, %lo(messageVarBank)
    sll $v1, $v0, 3
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a1
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800D7750
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_800A11F0)
    addiu $at, $at, %lo(D_800A11F0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D72D0:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    j .L800D7754
     nop
.L800D7310:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7754
     nop
.L800D7364:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7748
     sll $v0, $v0, 8
.L800D73C8:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800D75A0
     addiu $v0, $v0, 0x100
.L800D7408:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7748
     sll $v0, $v0, 8
.L800D7474:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800D75A0
     addiu $v0, $v0, 0x200
.L800D74B4:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7748
     sll $v0, $v0, 8
.L800D7520:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    j .L800D75A0
     addiu $v0, $v0, 0x300
.L800D7560:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, 0x400
.L800D75A0:
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800D7754
     nop
.L800D75BC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7748
     sll $v0, $v0, 8
.L800D7628:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7748
     sll $v0, $v0, 8
.L800D7694:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
    j .L800D7754
     nop
.L800D76E8:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    lui $a0, %hi(messageVarPlace)
    addiu $a0, $a0, %lo(messageVarPlace)
    sll $v1, $v0, 4
    sll $v0, $v0, 1
    lui $at, %hi(window_number)
    addiu $at, $at, %lo(window_number)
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
.L800D7748:
    j .L800D7754
     or $v1, $v1, $v0
.L800D7750:
    addu $v1, $zero, $zero
.L800D7754:
    jr $ra
     addu $v0, $v1, $zero

# @table field 800A11F0 D_800A11F0
.section .rodata.D_800A11F0, "a", @progbits
.globl D_800A11F0
D_800A11F0:
    .word .L800D72D0
    .word .L800D7310
    .word .L800D7364
    .word .L800D73C8
    .word .L800D7408
    .word .L800D7694
    .word .L800D76E8
    .word .L800D7628
    .word .L800D7750
    .word .L800D7750
    .word .L800D7750
    .word .L800D7474
    .word .L800D74B4
    .word .L800D7520
    .word .L800D75BC
    .word .L800D7560
