# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jammer 801B0000 StartJammerEffect
# WHAT IT DOES: Calls StartJammerTargets, which starts the effect on the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartJammerEffect, "ax", @progbits
.globl StartJammerEffect
StartJammerEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJammerTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
