# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaen2 801B0000 StartKaen2Effect
# WHAT IT DOES: Calls StartKaen2Targets, which starts the attack on the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKaen2Effect, "ax", @progbits
.globl StartKaen2Effect
StartKaen2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKaen2Targets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
