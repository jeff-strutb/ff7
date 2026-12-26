# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_missile 801B0000 StartMisairuEffect
# WHAT IT DOES: Calls StartMisairuTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMisairuEffect, "ax", @progbits
.globl StartMisairuEffect
StartMisairuEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMisairuTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
