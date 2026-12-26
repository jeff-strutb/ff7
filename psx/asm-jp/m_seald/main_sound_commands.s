# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seald 801B0054 StartShieldEffect
# WHAT IT DOES: Calls StartShieldTasks, which starts Shield.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartShieldEffect, "ax", @progbits
.globl StartShieldEffect
StartShieldEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartShieldTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
