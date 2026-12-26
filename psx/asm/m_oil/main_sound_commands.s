# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_oil 801B0000 StartOilEffect
# WHAT IT DOES: Calls StartOilOnTargets, which starts the attack Oil on all its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartOilEffect, "ax", @progbits
.globl StartOilEffect
StartOilEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartOilOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
