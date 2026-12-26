# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mgbeam 801B0000 StartMgbeamEffect
# WHAT IT DOES: Calls StartMgbeamTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMgbeamEffect, "ax", @progbits
.globl StartMgbeamEffect
StartMgbeamEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMgbeamTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
