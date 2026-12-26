# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_freeze 801B0000 StartFreezeEffect
# WHAT IT DOES: Calls StartFreeze, which starts the spell Freeze.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFreezeEffect, "ax", @progbits
.globl StartFreezeEffect
StartFreezeEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFreeze
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
