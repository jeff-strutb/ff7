# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_napalm 801B0000 StartNapalmEffect
# WHAT IT DOES: Calls StartNapalmOnTargets, which starts Napalm.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartNapalmEffect, "ax", @progbits
.globl StartNapalmEffect
StartNapalmEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartNapalmOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
