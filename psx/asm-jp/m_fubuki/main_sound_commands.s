# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fubuki 801B0020 StartHubukiEffect
# WHAT IT DOES: Calls StartHubukiTargets, which starts the whole effect.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHubukiEffect, "ax", @progbits
.globl StartHubukiEffect
StartHubukiEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHubukiTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
