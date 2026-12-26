# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CE198 OpenFieldWindow
# WHAT IT DOES: Opens a window for a text.
# HOW: A window another entity holds is left alone. The window begins with a quarter of its size, not under 8, and an
#      empty page. The table in front of the texts says where the text begins.
# Entry: the window, the text's number. Exit: 1 when the field has no texts, else 0.
.section .text.OpenFieldWindow, "ax", @progbits
.globl OpenFieldWindow
OpenFieldWindow:
    lui $v0, %hi(field_texts)
    lw $v0, %lo(field_texts)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800CE1C4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0548)
    addiu $a0, $a0, %lo(D_800A0548)
    jal ScriptErrorShow
     nop
    j .L800CE418
     ori $v0, $zero, 0x1
.L800CE1C4:
    sll $v0, $a0, 16
    sra $a2, $v0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800CE418
     addu $v0, $zero, $zero
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $t0, $a2, 1
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    addu $v0, $t0, $a2
    sll $a3, $v0, 4
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800CE22C
     nop
    addiu $v0, $v0, 0x3
.L800CE22C:
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    sra $v0, $v0, 2
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    bgez $v1, .L800CE260
     sra $v0, $v1, 2
    addiu $v1, $v1, 0x3
    sra $v0, $v1, 2
.L800CE260:
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800CE28C
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800CE28C:
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800CE2C0
     sll $v1, $a2, 8
    ori $v0, $zero, 0x8
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800CE2C0:
    lui $v0, %hi(window_pages)
    addiu $v0, $v0, %lo(window_pages)
    addu $v0, $v1, $v0
    lui $at, %hi(fieldWindows)
    addiu $at, $at, %lo(fieldWindows)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828E6)
    addiu $at, $at, %lo(D_800828E6)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $at, %hi(window_pages)
    addiu $at, $at, %lo(window_pages)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(window_text_from)
    addiu $v0, $v0, %lo(window_text_from)
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a0, $a1, 16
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
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a3
    sh $a0, 0x0($at)
.L800CE418:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CE428 GrowFieldWindow
# WHAT IT DOES: Opens a window by one step.
# HOW: Each step adds a quarter of the full size, until it is reached. Then the writing begins.
# Entry: the window. Exit: nothing.
.section .text.GrowFieldWindow, "ax", @progbits
.globl GrowFieldWindow
GrowFieldWindow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CE620
     addiu $sp, $sp, -0x10
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a0, $v0, 4
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800CE480
     nop
    addiu $v1, $v1, 0x3
.L800CE480:
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800CE4CC
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800CE4CC:
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CE50C
     nop
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800CE50C:
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    bgez $v1, .L800CE52C
     nop
    addiu $v1, $v1, 0x3
.L800CE52C:
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800CE578
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800CE578:
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CE5B8
     nop
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L800CE5B8:
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800CE620
     nop
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800CE620
     ori $v0, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800CE620:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800CE62C WriteFieldWindowText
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
    addiu $sp, $sp, -0x38
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CF38C
     addu $fp, $a0, $zero
    sll $v1, $a1, 1
    addu $v0, $v1, $a1
    sll $v0, $v0, 4
    lui $at, %hi(D_800828FA)
    addiu $at, $at, %lo(D_800828FA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800CE6B8
     ori $a1, $zero, 0x100
    j .L800CE7BC
     ori $s4, $zero, 0x1
.L800CE6B8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lw $v0, 0x78($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CE710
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
    bne $v0, $zero, .L800CE744
     ori $v0, $zero, 0x80
    j .L800CE744
     sh $v0, 0x0($v1)
.L800CE710:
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
    beq $v0, $zero, .L800CE744
     ori $v0, $zero, 0x1
    sh $v0, 0x0($v1)
.L800CE744:
    lui $v1, %hi(fieldMessageSpeed)
    lbu $v1, %lo(fieldMessageSpeed)($v1)
    nop
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L800CE7AC
     ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sra $v0, $v0, 5
    addiu $a1, $v0, 0x2
    j .L800CE7BC
     ori $s4, $zero, 0x1
.L800CE770:
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $s5
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $s7
    sh $v0, 0x0($at)
    lui $at, %hi(window_letter_credit)
    addiu $at, $at, %lo(window_letter_credit)
    addu $at, $at, $s7
    sh $zero, 0x0($at)
    j .L800CF350
     sll $v1, $fp, 16
.L800CE7AC:
    ori $a1, $zero, 0x2
    addiu $v0, $v1, -0x80
    sra $v0, $v0, 5
    addiu $s4, $v0, 0x1
.L800CE7BC:
    sll $a2, $fp, 16
    sra $t0, $a2, 16
    sll $a3, $t0, 1
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    mult $s4, $v0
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
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CF350
     sll $v1, $fp, 16
    addu $s6, $t1, $zero
    addu $s1, $t0, $zero
    addu $s7, $a3, $zero
    addu $v0, $a3, $s1
    sll $s5, $v0, 4
    lui $v1, %hi(window_pages)
    addiu $v1, $v1, %lo(window_pages)
    sll $v0, $s1, 8
    addu $s3, $v0, $v1
    sll $v0, $s1, 2
    lui $t3, %hi(window_text_from)
    addiu $t3, $t3, %lo(window_text_from)
    addu $s0, $v0, $t3
    sra $v0, $a2, 14
.L800CE85C:
    lui $t3, %hi(window_text_from)
    addiu $t3, $t3, %lo(window_text_from)
    addu $v0, $v0, $t3
    lw $v0, 0x0($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0xE7
    sltiu $v0, $v1, 0x19
    beq $v0, $zero, .L800CF2A0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A055C)
    addiu $at, $at, %lo(D_800A055C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CE8A4:
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $s5
    sh $v0, 0x0($at)
    addu $v0, $s7, $s6
    j .L800CF34C
     sh $zero, 0x0($v0)
.L800CE8C4:
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $s5
    lh $a0, 0x0($at)
    addiu $v1, $v0, -0x9
    bgez $v1, .L800CE8F4
     nop
    addiu $v1, $v0, 0x6
.L800CE8F4:
    lui $at, %hi(window_lines_up)
    addiu $at, $at, %lo(window_lines_up)
    addu $at, $at, $s7
    lh $v0, 0x0($at)
    sra $v1, $v1, 4
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $v0
    beq $a0, $v1, .L800CE770
     ori $v0, $zero, 0x4
    lw $v1, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lw $v0, 0x0($s0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $v1, $s5, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    j .L800CF328
     sh $v0, 0x16($v1)
.L800CE988:
    sll $a0, $s1, 1
    lw $v0, 0x0($s0)
    ori $v1, $zero, 0xE
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    addu $v0, $a0, $s1
    sll $v0, $v0, 4
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CED7C
     ori $v0, $zero, 0x1
.L800CE9BC:
    lw $v0, 0x0($s0)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $a1, $v0, -0xEA
    jal GetCharacterName
     andi $a0, $a1, 0xFFFF
    lui $v1, %hi(window_name_at)
    addiu $v1, $v1, %lo(window_name_at)
    sll $a3, $s1, 1
    addu $a2, $a3, $v1
    lh $a0, 0x0($a2)
    nop
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800CEA0C
     slti $v0, $a0, 0x6
    bne $v0, $zero, .L800CEA24
     addu $a0, $a3, $s1
.L800CEA0C:
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    j .L800CF328
     sh $zero, 0x0($a2)
.L800CEA24:
    sll $a0, $a0, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($a1)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a2)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800CF0DC
     addu $v1, $a3, $s6
.L800CEA9C:
    lw $v1, 0x0($s0)
    nop
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(countdown_seconds)
    addiu $at, $at, %lo(countdown_seconds)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $s2, $zero, 0xFF
    bne $a0, $s2, .L800CEB68
     sll $a2, $s1, 1
    lui $v0, %hi(window_name_at)
    addiu $v0, $v0, %lo(window_name_at)
    addu $a1, $a2, $v0
    lh $v0, 0x0($a1)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800CEAF0
     addu $a0, $a2, $s1
    j .L800CEBB0
     addiu $v0, $v1, 0x1
.L800CEAF0:
    sll $a0, $a0, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    ori $v1, $zero, 0xD2
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800CF0DC
     addu $v1, $a2, $s6
.L800CEB68:
    jal GetCharacterName
     nop
    lui $v1, %hi(window_name_at)
    addiu $v1, $v1, %lo(window_name_at)
    sll $a2, $s1, 1
    addu $a1, $a2, $v1
    lh $a0, 0x0($a1)
    nop
    addu $v1, $v0, $a0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $s2, .L800CEBA4
     slti $v0, $a0, 0x6
    bne $v0, $zero, .L800CEBBC
     addu $a0, $a2, $s1
.L800CEBA4:
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
.L800CEBB0:
    sw $v0, 0x0($s0)
    j .L800CF328
     sh $zero, 0x0($a1)
.L800CEBBC:
    sll $a0, $a0, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    j .L800CF0DC
     addu $v1, $a2, $s6
.L800CEC34:
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    lw $a0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s3, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s0)
    nop
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0xD2
    sltiu $v0, $v1, 0x18
    beq $v0, $zero, .L800CF2A0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05C4)
    addiu $at, $at, %lo(D_800A05C4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CECD4:
    sll $a0, $s1, 1
    addu $v1, $a0, $s1
    sll $v1, $v1, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    j .L800CED68
     ori $v0, $zero, 0xD
.L800CED20:
    sll $a0, $s1, 1
    addu $v1, $a0, $s1
    sll $v1, $v1, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    ori $v0, $zero, 0xB
.L800CED68:
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
.L800CED7C:
    lui $at, %hi(window_hold_frames)
    addiu $at, $at, %lo(window_hold_frames)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addu $a0, $a0, $s6
    j .L800CF34C
     sh $zero, 0x0($a0)
.L800CED98:
    sll $t1, $s1, 1
    addu $v0, $t1, $s1
    sll $a3, $v0, 4
    lui $v0, %hi(fieldWindows)
    addiu $v0, $v0, %lo(fieldWindows)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $t0, $a3, $v0
    addiu $v1, $v1, -0x1
    sh $v1, 0x14($t0)
    lw $t2, 0x0($s0)
    nop
    addiu $v0, $t2, -0x1
    sw $v0, 0x0($s0)
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    addu $a2, $t1, $v0
    lh $a0, 0x0($a2)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800CEE98
     sll $v0, $s1, 4
    jal ReadMessageVariable
     addu $a0, $s1, $zero
    lw $v1, 0x0($s0)
    addu $a1, $v0, $zero
    lbu $v1, 0x1($v1)
    ori $v0, $zero, 0xDF
    beq $v1, $v0, .L800CEE78
     slti $v0, $v1, 0xE0
    beq $v0, $zero, .L800CEE2C
     ori $v0, $zero, 0xDE
    beq $v1, $v0, .L800CEE40
     andi $a0, $a1, 0xFFFF
    j .L800CF028
     nop
.L800CEE2C:
    ori $v0, $zero, 0xE1
    beq $v1, $v0, .L800CEE5C
     andi $a0, $a1, 0xFFFF
    j .L800CF028
     nop
.L800CEE40:
    sll $v0, $s1, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToFieldText
     addu $a1, $v0, $a1
    j .L800CF028
     nop
.L800CEE5C:
    sll $v0, $s1, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToPaddedFieldText
     addu $a1, $v0, $a1
    j .L800CF028
     nop
.L800CEE78:
    andi $a0, $a1, 0xFFFF
    sll $v0, $s1, 4
    lui $a1, %hi(window_number_text)
    addiu $a1, $a1, %lo(window_number_text)
    jal NumberToHexFieldText
     addu $a1, $v0, $a1
    j .L800CF028
     nop
.L800CEE98:
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    addu $v0, $v0, $v1
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800CEEC0
     slti $v0, $a0, 0x10
    bne $v0, $zero, .L800CEEE0
     nop
.L800CEEC0:
    addiu $v0, $t2, 0x1
    sw $v0, 0x0($s0)
    addiu $v0, $zero, -0x1
    lui $v1, %hi(window_number)
    addiu $v1, $v1, %lo(window_number)
    addu $v1, $t1, $v1
    j .L800CF038
     sh $v0, 0x0($a2)
.L800CEEE0:
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    lbu $v1, 0x0($a1)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($t0)
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x1
    j .L800CF0C0
     sh $v0, 0x0($a2)
.L800CEF2C:
    sll $t1, $s1, 1
    addu $v0, $t1, $s1
    sll $a3, $v0, 4
    lui $v0, %hi(fieldWindows)
    addiu $v0, $v0, %lo(fieldWindows)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $t0, $a3, $v0
    addiu $v1, $v1, -0x1
    sh $v1, 0x14($t0)
    lw $a2, 0x0($s0)
    nop
    addiu $v0, $a2, -0x1
    sw $v0, 0x0($s0)
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    addu $a1, $t1, $v0
    lh $a0, 0x0($a1)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800CF04C
     sll $v0, $s1, 4
    addu $a3, $zero, $zero
    lbu $a1, 0x1($a2)
    lbu $v0, 0x2($a2)
    lbu $a0, 0x3($a2)
    lbu $v1, 0x4($a2)
    sll $v0, $v0, 8
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    andi $a2, $a0, 0xFFFF
    beq $a2, $zero, .L800CF004
     or $a1, $a1, $v0
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    sll $v0, $s1, 4
    addu $t0, $v0, $v1
    andi $a1, $a1, 0xFFFF
    lui $t1, %hi(savedVars)
    addiu $t1, $t1, %lo(savedVars)
.L800CEFD0:
    sll $v1, $a3, 16
    addiu $a0, $a3, 0x1
    addu $a3, $a0, $zero
    sra $v1, $v1, 16
    addu $v0, $a1, $v1
    addu $v0, $v0, $t1
    addu $v1, $t0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lbu $v0, 0x0($v0)
    slt $a0, $a0, $a2
    bne $a0, $zero, .L800CEFD0
     sb $v0, 0x0($v1)
.L800CF004:
    lui $v0, %hi(window_number_text)
    addiu $v0, $v0, %lo(window_number_text)
    sll $v1, $s1, 4
    addu $v1, $v1, $v0
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xFF
    sb $v0, 0x0($v1)
.L800CF028:
    lui $v0, %hi(window_number_at)
    addiu $v0, $v0, %lo(window_number_at)
    sll $v1, $s1, 1
    addu $v1, $v1, $v0
.L800CF038:
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800CF328
     sh $v0, 0x0($v1)
.L800CF04C:
    lui $v1, %hi(window_number_text)
    addiu $v1, $v1, %lo(window_number_text)
    addu $v0, $v0, $v1
    addu $a0, $v0, $a0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800CF078
     addiu $v0, $a2, 0x5
    sw $v0, 0x0($s0)
    j .L800CF324
     addiu $v0, $zero, -0x1
.L800CF078:
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    lbu $v1, 0x0($a0)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($t0)
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a1)
.L800CF0C0:
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    addu $v1, $t1, $s6
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($t0)
.L800CF0DC:
    lhu $v0, 0x0($v1)
    nop
    subu $v0, $v0, $s4
    j .L800CF328
     sh $v0, 0x0($v1)
.L800CF0F0:
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    lw $a0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s3, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CF32C
     sll $a2, $fp, 16
.L800CF15C:
    sll $a1, $s1, 1
    addu $a0, $a1, $s1
    sll $a0, $a0, 4
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lw $v0, 0x0($s0)
    lui $a2, %hi(fieldWindows)
    addiu $a2, $a2, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a2, $a0, $a2
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a2)
    lw $v0, 0x0($s0)
    lui $v1, %hi(window_rest_frames)
    addiu $v1, $v1, %lo(window_rest_frames)
    lbu $v0, 0x0($v0)
    addu $a1, $a1, $v1
    sh $v0, 0x0($a1)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($a2)
    lw $v0, 0x0($s0)
    nop
    lbu $v0, 0x0($v0)
    lhu $v1, 0x0($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    j .L800CF34C
     sh $v0, 0x14($a2)
.L800CF23C:
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    lw $a0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lbu $a0, 0x0($a0)
    addu $v0, $s3, $v0
    sb $a0, 0x0($v0)
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CF2A0:
    sll $a1, $s1, 1
    addu $a0, $a1, $s1
    sll $a0, $a0, 4
    lw $v1, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lbu $v1, 0x0($v1)
    addu $v0, $s3, $v0
    sb $v1, 0x0($v0)
    lw $v0, 0x0($s0)
    lui $v1, %hi(fieldWindows)
    addiu $v1, $v1, %lo(fieldWindows)
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($v1)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a1, $a1, $s6
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($v1)
    lhu $v0, 0x0($a1)
    nop
    subu $v0, $v0, $s4
.L800CF324:
    sh $v0, 0x0($a1)
.L800CF328:
    sll $a2, $fp, 16
.L800CF32C:
    sra $v0, $a2, 15
    addu $v0, $v0, $s6
    lh $v1, 0x0($v0)
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800CE85C
     sra $v0, $a2, 14
.L800CF34C:
    sll $v1, $fp, 16
.L800CF350:
    sra $v1, $v1, 16
    lui $a1, %hi(window_pages)
    addiu $a1, $a1, %lo(window_pages)
    sll $a0, $v1, 8
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addu $a0, $a0, $a1
    addu $a0, $a0, $v0
    ori $v0, $zero, 0xFF
    sb $v0, 0x0($a0)
.L800CF38C:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @table field 800A055C D_800A055C
.section .rodata.D_800A055C, "a", @progbits
.globl D_800A055C
D_800A055C:
    .word .L800CE8C4
    .word .L800CE988
    .word .L800CE988
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CE9BC
    .word .L800CEA9C
    .word .L800CEA9C
    .word .L800CEA9C
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF23C
    .word .L800CF23C
    .word .L800CF23C
    .word .L800CF23C
    .word .L800CEC34
    .word .L800CE8A4

# @table field 800A05C4 D_800A05C4
.section .rodata.D_800A05C4, "a", @progbits
.globl D_800A05C4
D_800A05C4:
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CF0F0
    .word .L800CECD4
    .word .L800CF15C
    .word .L800CED98
    .word .L800CED98
    .word .L800CED20
    .word .L800CED98
    .word .L800CEF2C
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF2A0
    .word .L800CF0F0

# @routine field 800CF3C0 ScrollFieldWindowLine
# WHAT IT DOES: Moves the text of a full window up by one line.
# HOW: Two points each frame until a multiple of 16 is reached. Then the writing goes on.
# Entry: the window. Exit: nothing.
.section .text.ScrollFieldWindowLine, "ax", @progbits
.globl ScrollFieldWindowLine
ScrollFieldWindowLine:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CF440
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    andi $v0, $a0, 0xF
    beq $v0, $zero, .L800CF42C
     addiu $v0, $a0, -0x2
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CF440
     nop
.L800CF42C:
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CF440:
    jr $ra
     nop

# @routine field 800CF448 ScrollFieldWindowPage
# WHAT IT DOES: Moves a whole page up and out of its window.
# HOW: The speed is a quarter of how long the button has been held. When the page is out a new one begins.
# Entry: the window. Exit: nothing.
.section .text.ScrollFieldWindowPage, "ax", @progbits
.globl ScrollFieldWindowPage
ScrollFieldWindowPage:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CF560
     addiu $sp, $sp, -0x8
    sll $a1, $a0, 1
    addu $v0, $a1, $a0
    sll $a2, $v0, 4
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(window_page_way)
    addiu $at, $at, %lo(window_page_way)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    addu $a3, $v0, $zero
    addu $v0, $v0, $v1
    blez $v0, .L800CF550
     ori $v0, $zero, 0x9
    lui $v0, %hi(window_hold_frames)
    addiu $v0, $v0, %lo(window_hold_frames)
    addu $a0, $a1, $v0
    lhu $v0, 0x0($a0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $a3, $v0
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lw $v0, 0x78($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800CF524
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800CF560
     ori $v0, $zero, 0x80
    j .L800CF560
     sh $v0, 0x0($a0)
.L800CF524:
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800CF560
     ori $v0, $zero, 0x1
    j .L800CF560
     sh $v0, 0x0($a0)
.L800CF550:
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800CF560:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800CF56C StartFieldWindowPage
# WHAT IT DOES: Begins an empty page in a window.
# HOW: Clears the lengths and the place of the text, and goes on writing.
# Entry: the window. Exit: nothing.
.section .text.StartFieldWindowPage, "ax", @progbits
.globl StartFieldWindowPage
StartFieldWindowPage:
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CF630
     sll $a0, $a1, 1
    addu $v0, $a0, $a1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a1, 8
    lui $at, %hi(D_800828E0)
    addiu $at, $at, %lo(D_800828E0)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828DC)
    addiu $at, $at, %lo(D_800828DC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828E2)
    addiu $at, $at, %lo(D_800828E2)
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
.L800CF630:
    jr $ra
     nop

# @routine field 800CF638 ShrinkFieldWindow
# WHAT IT DOES: Closes a window by one step.
# HOW: Each step takes a quarter of the full size away, down to 8. Then the window is free again.
# Entry: the window. Exit: 1 when it is closed, else 0. When another entity holds the
#      window no result is set; it is 0 while the trace is off.
.section .text.ShrinkFieldWindow, "ax", @progbits
.globl ShrinkFieldWindow
ShrinkFieldWindow:
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    lui $at, %hi(windowOwner)
    addiu $at, $at, %lo(windowOwner)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800CF7E4
     addiu $sp, $sp, -0x10
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $a1, $v0, $zero
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800CF6BC
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800828D4)
    addiu $at, $at, %lo(D_800828D4)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800CF6B4
     nop
    addiu $v0, $v0, 0x3
.L800CF6B4:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800CF6BC:
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $a1, $v0, $zero
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800CF72C
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800828D6)
    addiu $at, $at, %lo(D_800828D6)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800CF724
     nop
    addiu $v0, $v0, 0x3
.L800CF724:
    sra $v0, $v0, 2
    subu $v0, $a1, $v0
.L800CF72C:
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    lui $at, %hi(D_800828D8)
    addiu $at, $at, %lo(D_800828D8)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800CF7E4
     addu $v0, $zero, $zero
    lui $at, %hi(D_800828DA)
    addiu $at, $at, %lo(D_800828DA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800CF7E0
     ori $v0, $zero, 0xFF
    lui $at, %hi(D_800828DE)
    addiu $at, $at, %lo(D_800828DE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800828F8)
    addiu $at, $at, %lo(D_800828F8)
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
    j .L800CF7E4
     ori $v0, $zero, 0x1
.L800CF7E0:
    addu $v0, $zero, $zero
.L800CF7E4:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800CF7F0 ReadMessageVariable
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
    beq $v0, $zero, .L800CFCD4
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0624)
    addiu $at, $at, %lo(D_800A0624)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CF854:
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
    j .L800CFCD8
     nop
.L800CF894:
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
    j .L800CFCD8
     nop
.L800CF8E8:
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
    j .L800CFCCC
     sll $v0, $v0, 8
.L800CF94C:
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
    j .L800CFB24
     addiu $v0, $v0, 0x100
.L800CF98C:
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
    j .L800CFCCC
     sll $v0, $v0, 8
.L800CF9F8:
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
    j .L800CFB24
     addiu $v0, $v0, 0x200
.L800CFA38:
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
    j .L800CFCCC
     sll $v0, $v0, 8
.L800CFAA4:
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
    j .L800CFB24
     addiu $v0, $v0, 0x300
.L800CFAE4:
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
.L800CFB24:
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L800CFCD8
     nop
.L800CFB40:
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
    j .L800CFCCC
     sll $v0, $v0, 8
.L800CFBAC:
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
    j .L800CFCCC
     sll $v0, $v0, 8
.L800CFC18:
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
    j .L800CFCD8
     nop
.L800CFC6C:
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
    lui $at, %hi(D_80075C89)
    addiu $at, $at, %lo(D_80075C89)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 8
.L800CFCCC:
    j .L800CFCD8
     or $v1, $v1, $v0
.L800CFCD4:
    addu $v1, $zero, $zero
.L800CFCD8:
    jr $ra
     addu $v0, $v1, $zero

# @table field 800A0624 D_800A0624
.section .rodata.D_800A0624, "a", @progbits
.globl D_800A0624
D_800A0624:
    .word .L800CF854
    .word .L800CF894
    .word .L800CF8E8
    .word .L800CF94C
    .word .L800CF98C
    .word .L800CFC18
    .word .L800CFC6C
    .word .L800CFBAC
    .word .L800CFCD4
    .word .L800CFCD4
    .word .L800CFCD4
    .word .L800CF9F8
    .word .L800CFA38
    .word .L800CFAA4
    .word .L800CFB40
    .word .L800CFAE4
