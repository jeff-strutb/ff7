# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_refrec 801B0000 StartReflectEffect
# WHAT IT DOES: Calls StartReflectTasks, which starts Reflect at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartReflectEffect, "ax", @progbits
.globl StartReflectEffect
StartReflectEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartReflectTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
