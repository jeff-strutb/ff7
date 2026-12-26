# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_matra 801B0070 StartMatraMagicEffect
# WHAT IT DOES: Calls BeginMatraMagic, which begins the enemy skill Matra Magic.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMatraMagicEffect, "ax", @progbits
.globl StartMatraMagicEffect
StartMatraMagicEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginMatraMagic
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
