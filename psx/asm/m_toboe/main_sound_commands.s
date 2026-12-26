# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toboe 801B0000 StartWarCryEffect
# WHAT IT DOES: Calls StartWarCryOnTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWarCryEffect, "ax", @progbits
.globl StartWarCryEffect
StartWarCryEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWarCryOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
