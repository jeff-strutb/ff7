# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_altema 801B0054 StartUltimaEffect
# WHAT IT DOES: Calls StartUltimaTasks, which starts the spell Ultima.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartUltimaEffect, "ax", @progbits
.globl StartUltimaEffect
StartUltimaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartUltimaTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
