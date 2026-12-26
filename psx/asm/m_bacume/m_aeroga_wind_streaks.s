# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bacume 801B031C NewVacuumStreak
# WHAT IT DOES: Finds a place for a new streak.
# HOW: Takes the first free one of the table and marks it.
# Entry: nothing. Exit: the streak, or 0 when all are in use.
.section .text.NewVacuumStreak, "ax", @progbits
.globl NewVacuumStreak
NewVacuumStreak:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a0, %hi(vacuum_streaks)
    addiu $a0, $a0, %lo(vacuum_streaks)
    addu $v1, $a0, $zero
.L801B0330:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B0348
     addu $v0, $a0, $zero
    j .L801B0360
     sh $a2, 0x0($v1)
.L801B0348:
    addiu $a0, $a0, 0x14
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801B0330
     addiu $v1, $v1, 0x14
    addu $v0, $zero, $zero
.L801B0360:
    jr $ra
     nop
