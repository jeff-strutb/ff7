# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_almighty 801B0000 StartRemedyEffect
# WHAT IT DOES: Calls StartRemedyTargets, which starts the whole effect.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRemedyEffect, "ax", @progbits
.globl StartRemedyEffect
StartRemedyEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartRemedyTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
