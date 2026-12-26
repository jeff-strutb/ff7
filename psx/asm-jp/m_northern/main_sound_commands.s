# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_northern 801B0000 StartNorthernCrossEffect
# WHAT IT DOES: Calls StartNorthernCrossTask, which starts Northern Cross.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartNorthernCrossEffect, "ax", @progbits
.globl StartNorthernCrossEffect
StartNorthernCrossEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartNorthernCrossTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
