# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magend 801B0000 StartMagendEffect
# WHAT IT DOES: Calls StartMagendTargets, which starts the effect on the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMagendEffect, "ax", @progbits
.globl StartMagendEffect
StartMagendEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMagendTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
