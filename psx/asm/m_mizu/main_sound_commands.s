# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mizu 801B0000 StartMizuEffect
# WHAT IT DOES: Calls StartMizuTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMizuEffect, "ax", @progbits
.globl StartMizuEffect
StartMizuEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMizuTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
