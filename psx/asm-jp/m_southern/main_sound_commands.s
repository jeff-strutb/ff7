# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_southern 801B0000 StartSouthernCrossEffect
# WHAT IT DOES: Calls StartSouthernCrossTask, which starts Southern Cross.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSouthernCrossEffect, "ax", @progbits
.globl StartSouthernCrossEffect
StartSouthernCrossEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSouthernCrossTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
