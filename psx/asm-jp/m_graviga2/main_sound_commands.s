# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga2 801B0000 StartDemi3AllEffect
# WHAT IT DOES: Calls StartDemi3OnAllTargets, which starts the spell Demi3 when it goes at all enemies.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartDemi3AllEffect, "ax", @progbits
.globl StartDemi3AllEffect
StartDemi3AllEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDemi3OnAllTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
