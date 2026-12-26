# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethfo 801B04CC DeathForceSine
# WHAT IT DOES: The sine of an angle.
# HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
# Entry: the angle. Exit: the sine.
.section .text.DeathForceSine, "ax", @progbits
.globl DeathForceSine
DeathForceSine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0520
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B04FC
     sll $v0, $a0, 1
    lui $at, %hi(death_force_quarter_sine)
    addiu $at, $at, %lo(death_force_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0568
     nop
.L801B04FC:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(death_force_quarter_sine)
    addiu $at, $at, %lo(death_force_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0568
     nop
.L801B0520:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0544
     sll $v0, $a0, 1
    lui $at, %hi(death_force_sine_less_half)
    addiu $at, $at, %lo(death_force_sine_less_half)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0568
     subu $v0, $zero, $v0
.L801B0544:
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(death_force_quarter_sine)
    addiu $at, $at, %lo(death_force_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
.L801B0568:
    jr $ra
     nop
