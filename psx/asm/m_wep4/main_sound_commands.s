# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B0054 StartAireTamEffect
# WHAT IT DOES: Calls StartAireTamTasks, which starts the tasks of Aire Tam Storm.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartAireTamEffect, "ax", @progbits
.globl StartAireTamEffect
StartAireTamEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartAireTamTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
