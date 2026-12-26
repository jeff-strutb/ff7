# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AB44C InitFigurePage
# WHAT IT DOES: Makes the packet that sets the texture page with the figures.
# HOW: The page lies at 384, 256 in the video memory and has 16 colours. Drawing on the picture that is shown is
#      allowed. What draws figures copies this packet behind its own ones.
# Entry: nothing. Exit: saucer_panel_draw_mode.
.section .text.InitFigurePage, "ax", @progbits
.globl InitFigurePage
InitFigurePage:
    addiu $sp, $sp, -0x20
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x180
    sw $ra, 0x18($sp)
    jal GetTPage
     ori $a3, $zero, 0x100
    lui $a0, %hi(saucer_panel_draw_mode)
    addiu $a0, $a0, %lo(saucer_panel_draw_mode)
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AC9EC ConvertToDecimal
# WHAT IT DOES: Turns a number into one with a decimal digit in four bits, for the screen.
# HOW: Adds the entries of decimal_powers, the powers of two in that form, for the bits that are set.
# Entry: the number. Exit: its digits.
.section .text.ConvertToDecimal, "ax", @progbits
.globl ConvertToDecimal
ConvertToDecimal:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(decimal_powers)
    addiu $s1, $s1, %lo(decimal_powers)
    andi $v0, $s0, 0xFFFF
    beq $v0, $zero, .L800ACA40
     sw $ra, 0x18($sp)
.L800ACA14:
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800ACA34
     andi $v0, $s0, 0xFFFF
    lhu $a1, 0x0($s1)
    jal AddDecimals
     andi $a0, $a0, 0xFFFF
    addu $a0, $v0, $zero
    andi $v0, $s0, 0xFFFF
.L800ACA34:
    srl $s0, $v0, 1
    bne $s0, $zero, .L800ACA14
     addiu $s1, $s1, 0x2
.L800ACA40:
    andi $v0, $a0, 0xFFFF
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800ACA5C AddDecimals
# WHAT IT DOES: Adds two numbers that have a decimal digit in four bits.
# HOW: Goes through the four digits from the lowest up. A sum of ten or more loses ten and gives one to the next
#      digit; what is left over after the fourth is lost.
# Entry: the numbers. Exit: the sum.
.section .text.AddDecimals, "ax", @progbits
.globl AddDecimals
AddDecimals:
    addu $t0, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    andi $a0, $a0, 0xFFFF
    andi $a1, $a1, 0xFFFF
    ori $t1, $zero, 0xFFF6
.L800ACA74:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    srav $v1, $a0, $v0
    andi $v1, $v1, 0xF
    srav $v0, $a1, $v0
    andi $v0, $v0, 0xF
    addu $v1, $v1, $v0
    addu $a2, $a2, $v1
    addu $v1, $a2, $zero
    sltiu $v0, $v1, 0xA
    bne $v0, $zero, .L800ACAB0
     nop
    addu $v1, $a2, $t1
    j .L800ACAB4
     ori $a2, $zero, 0x1
.L800ACAB0:
    addu $a2, $zero, $zero
.L800ACAB4:
    andi $v0, $v1, 0xFFFF
    sllv $v0, $v0, $a3
    or $t0, $t0, $v0
    addiu $v0, $a3, 0x4
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L800ACA74
     nop
    jr $ra
     andi $v0, $t0, 0xFFFF
