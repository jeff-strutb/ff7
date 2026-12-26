# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nanntoka 801B006C StartPandorasBoxEffect
# WHAT IT DOES: Calls BeginPandorasBox, which starts Pandora's Box.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPandorasBoxEffect, "ax", @progbits
.globl StartPandorasBoxEffect
StartPandorasBoxEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginPandorasBox
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
