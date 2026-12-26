# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beata 801B0054 StartBetaEffect
# WHAT IT DOES: Calls BeginBeta, which starts Beta.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBetaEffect, "ax", @progbits
.globl StartBetaEffect
StartBetaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginBeta
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
