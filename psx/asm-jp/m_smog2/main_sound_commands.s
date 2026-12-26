# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_smog2 801B0000 StartSmogEffect
# WHAT IT DOES: Calls StartSmogOnTargets, which starts Smog on all its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSmogEffect, "ax", @progbits
.globl StartSmogEffect
StartSmogEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSmogOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
