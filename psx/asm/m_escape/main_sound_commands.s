# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_escape 801B0000 StartEscapeEffect
# WHAT IT DOES: Calls SetupEscapeEffect, which starts the magic Escape.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartEscapeEffect, "ax", @progbits
.globl StartEscapeEffect
StartEscapeEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetupEscapeEffect
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
