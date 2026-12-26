# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_timedmg 801B0000 StartTimeDamageEffect
# WHAT IT DOES: Calls StartTimeDamageOnTarget, which starts the attack on the first of its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTimeDamageEffect, "ax", @progbits
.globl StartTimeDamageEffect
StartTimeDamageEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTimeDamageOnTarget
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
