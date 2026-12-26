# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma 801B0000 StartMagmaEffect
# WHAT IT DOES: Calls StartMagmaTargets, which starts Magma.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMagmaEffect, "ax", @progbits
.globl StartMagmaEffect
StartMagmaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMagmaTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
