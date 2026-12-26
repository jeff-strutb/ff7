# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beam 801B0054 StartEmeraldLaserFirstColour
# WHAT IT DOES: Calls StartEmeraldLaserTasks, which starts the laser, in its first colour.
# HOW: The same few steps as ResetWorldEncounters of world.
# Entry and exit: those of what it calls.
.section .text.StartEmeraldLaserFirstColour, "ax", @progbits
.globl StartEmeraldLaserFirstColour
StartEmeraldLaserFirstColour:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(emerald_second_colour)
    sw $zero, %lo(emerald_second_colour)($at)
    jal StartEmeraldLaserTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
