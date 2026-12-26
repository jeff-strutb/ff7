# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_koudan2 801B0030 StartKoudan2Effect
# WHAT IT DOES: Calls StartKoudan2Targets, which starts the attack with the three balls of light.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKoudan2Effect, "ax", @progbits
.globl StartKoudan2Effect
StartKoudan2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKoudan2Targets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
