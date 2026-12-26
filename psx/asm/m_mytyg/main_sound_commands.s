# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mytyg 801B0054 StartBigGuardEffect
# WHAT IT DOES: Calls BeginBigGuard, which starts Big Guard.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBigGuardEffect, "ax", @progbits
.globl StartBigGuardEffect
StartBigGuardEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginBigGuard
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
