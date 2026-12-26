# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_esna 801B0000 StartEsunaEffect
# WHAT IT DOES: Calls StartEsunaOnTargets, which starts the spell Esuna.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartEsunaEffect, "ax", @progbits
.globl StartEsunaEffect
StartEsunaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEsunaOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
