# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debaria 801B0A18 DeBarrierSine
# WHAT IT DOES: The sine of an angle.
# HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
# Entry: the angle. Exit: the sine.
.section .text.DeBarrierSine, "ax", @progbits
.globl DeBarrierSine
DeBarrierSine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0A6C
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0A48
     sll $v0, $a0, 1
    lui $at, %hi(debarrier_sine_table)
    addiu $at, $at, %lo(debarrier_sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0AB4
     nop
.L801B0A48:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(debarrier_sine_table)
    addiu $at, $at, %lo(debarrier_sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0AB4
     nop
.L801B0A6C:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0A90
     sll $v0, $a0, 1
    lui $at, %hi(debarrier_sine_less_half)
    addiu $at, $at, %lo(debarrier_sine_less_half)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0AB4
     subu $v0, $zero, $v0
.L801B0A90:
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(debarrier_sine_table)
    addiu $at, $at, %lo(debarrier_sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
.L801B0AB4:
    jr $ra
     nop

# @routine m_debaria 801B0ABC DeBarrierCosine
# WHAT IT DOES: The cosine of an angle.
# HOW: The same table a quarter of a turn on.
# Entry: the angle. Exit: the cosine.
.section .text.DeBarrierCosine, "ax", @progbits
.globl DeBarrierCosine
DeBarrierCosine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0B10
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0AF8
     sll $v0, $a0, 1
    ori $v0, $zero, 0x400
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(debarrier_sine_table)
    addiu $at, $at, %lo(debarrier_sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0B50
     nop
.L801B0AF8:
    lui $at, %hi(debarrier_sine_less_quarter)
    addiu $at, $at, %lo(debarrier_sine_less_quarter)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0B50
     subu $v0, $zero, $v0
.L801B0B10:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0B3C
     ori $v0, $zero, 0xC00
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(debarrier_sine_table)
    addiu $at, $at, %lo(debarrier_sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0B50
     subu $v0, $zero, $v0
.L801B0B3C:
    sll $v0, $a0, 1
    lui $at, %hi(debarrier_sine_less_three_quarters)
    addiu $at, $at, %lo(debarrier_sine_less_three_quarters)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
.L801B0B50:
    jr $ra
     nop
