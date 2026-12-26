# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rocket 801B0000 StartRocketEffect
# WHAT IT DOES: Calls StartRocketOnTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRocketEffect, "ax", @progbits
.globl StartRocketEffect
StartRocketEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartRocketOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
