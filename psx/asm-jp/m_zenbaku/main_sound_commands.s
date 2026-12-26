# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_zenbaku 801B0054 StartFullBlastEffect
# WHAT IT DOES: Calls StartFullBlastTasks, which starts Full Blast.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFullBlastEffect, "ax", @progbits
.globl StartFullBlastEffect
StartFullBlastEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFullBlastTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
