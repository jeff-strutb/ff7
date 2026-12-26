# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_slow 801B0000 StartSlowEffect
# WHAT IT DOES: Calls StartSlowTasks, which starts Slow.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSlowEffect, "ax", @progbits
.globl StartSlowEffect
StartSlowEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSlowTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
