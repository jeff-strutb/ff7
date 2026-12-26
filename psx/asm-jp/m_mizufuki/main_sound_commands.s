# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mizufuki 801B0000 StartMizufukiEffect
# WHAT IT DOES: Calls StartMizufukiTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMizufukiEffect, "ax", @progbits
.globl StartMizufukiEffect
StartMizufukiEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMizufukiTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
