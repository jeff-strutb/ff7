# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_quasar 801B0000 StartKueisaEffect
# WHAT IT DOES: Calls StartKueisaTask, which starts the effect Quasar.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKueisaEffect, "ax", @progbits
.globl StartKueisaEffect
StartKueisaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKueisaTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
