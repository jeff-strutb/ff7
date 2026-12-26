# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cometeo 801B0000 StartComet2Effect
# WHAT IT DOES: Calls StartComet2OnTargets, which starts Comet 2.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartComet2Effect, "ax", @progbits
.globl StartComet2Effect
StartComet2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartComet2OnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
