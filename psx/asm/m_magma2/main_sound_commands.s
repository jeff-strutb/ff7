# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma2 801B0000 StartMagma2Effect
# WHAT IT DOES: Calls StartMagma2Task, which starts this kind of Magma.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMagma2Effect, "ax", @progbits
.globl StartMagma2Effect
StartMagma2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMagma2Task
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
