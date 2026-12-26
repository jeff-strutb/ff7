# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ho_den 801B0000 StartHoDenEffect
# WHAT IT DOES: Calls StartHoDen, which starts the discharge.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHoDenEffect, "ax", @progbits
.globl StartHoDenEffect
StartHoDenEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHoDen
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
