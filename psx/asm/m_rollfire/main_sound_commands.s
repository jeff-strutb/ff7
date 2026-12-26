# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rollfire 801B0000 StartFourFlamesEffect
# WHAT IT DOES: Calls BeginFourFlames, which starts the four streams of flames.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFourFlamesEffect, "ax", @progbits
.globl StartFourFlamesEffect
StartFourFlamesEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginFourFlames
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
