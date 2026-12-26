# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_koudan1 801B0030 StartKoudan1Effect
# WHAT IT DOES: Calls StartKoudan1Targets, which starts the attack with the ball of light.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKoudan1Effect, "ax", @progbits
.globl StartKoudan1Effect
StartKoudan1Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKoudan1Targets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
