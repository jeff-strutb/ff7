# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heist 801B0054 StartHasteEffect
# WHAT IT DOES: Calls StartHasteTasks, which loads the texture and starts Haste with its sound.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHasteEffect, "ax", @progbits
.globl StartHasteEffect
StartHasteEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHasteTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
