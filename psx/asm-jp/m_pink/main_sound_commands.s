# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B0000 StartPinkHeartsEffect
# WHAT IT DOES: Calls StartPinkHeartsTask, which starts the effect with the pink hearts.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPinkHeartsEffect, "ax", @progbits
.globl StartPinkHeartsEffect
StartPinkHeartsEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPinkHeartsTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
