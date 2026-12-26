# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_minimam 801B0054 StartMiniEffect
# WHAT IT DOES: Calls StartMiniOnTargets, which begins Mini.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMiniEffect, "ax", @progbits
.globl StartMiniEffect
StartMiniEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMiniOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
