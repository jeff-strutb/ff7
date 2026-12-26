# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B0D8C GetQuake2Sine
# WHAT IT DOES: The sine of an angle.
# HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
# Entry: the angle. Exit: the sine.
.section .text.GetQuake2Sine, "ax", @progbits
.globl GetQuake2Sine
GetQuake2Sine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0DE0
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0DBC
     sll $v0, $a0, 1
    lui $at, %hi(quake2_quarter_sine)
    addiu $at, $at, %lo(quake2_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E28
     nop
.L801B0DBC:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake2_quarter_sine)
    addiu $at, $at, %lo(quake2_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E28
     nop
.L801B0DE0:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0E04
     sll $v0, $a0, 1
    lui $at, %hi(quake2_sine_less_half)
    addiu $at, $at, %lo(quake2_sine_less_half)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E28
     subu $v0, $zero, $v0
.L801B0E04:
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake2_quarter_sine)
    addiu $at, $at, %lo(quake2_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
.L801B0E28:
    jr $ra
     nop

# @routine m_queir 801B0E30 GetQuake2Cosine
# WHAT IT DOES: The cosine of an angle.
# HOW: The same table a quarter of a turn on.
# Entry: the angle. Exit: the cosine.
.section .text.GetQuake2Cosine, "ax", @progbits
.globl GetQuake2Cosine
GetQuake2Cosine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0E84
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0E6C
     sll $v0, $a0, 1
    ori $v0, $zero, 0x400
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake2_quarter_sine)
    addiu $at, $at, %lo(quake2_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EC4
     nop
.L801B0E6C:
    lui $at, %hi(quake2_sine_less_quarter)
    addiu $at, $at, %lo(quake2_sine_less_quarter)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EC4
     subu $v0, $zero, $v0
.L801B0E84:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0EB0
     ori $v0, $zero, 0xC00
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake2_quarter_sine)
    addiu $at, $at, %lo(quake2_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EC4
     subu $v0, $zero, $v0
.L801B0EB0:
    sll $v0, $a0, 1
    lui $at, %hi(quake2_sine_less_three_quarters)
    addiu $at, $at, %lo(quake2_sine_less_three_quarters)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
.L801B0EC4:
    jr $ra
     nop
