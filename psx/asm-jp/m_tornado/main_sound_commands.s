# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tornado 801B0000 StartTornadoEffect
# WHAT IT DOES: Calls StartTornadoTasks, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTornadoEffect, "ax", @progbits
.globl StartTornadoEffect
StartTornadoEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTornadoTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
