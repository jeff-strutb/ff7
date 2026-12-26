# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_onsen 801B0000 StartHotSpringEffect
# WHAT IT DOES: Calls StartHotSpringOnTargets, which starts the attack with hot water from the ground.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHotSpringEffect, "ax", @progbits
.globl StartHotSpringEffect
StartHotSpringEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHotSpringOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
