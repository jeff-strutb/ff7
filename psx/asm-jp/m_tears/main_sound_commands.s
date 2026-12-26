# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tears 801B0000 StartTranquilizerEffect
# WHAT IT DOES: Calls StartTranquilizerTargets, which starts the effect of the Tranquilizer.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTranquilizerEffect, "ax", @progbits
.globl StartTranquilizerEffect
StartTranquilizerEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTranquilizerTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
