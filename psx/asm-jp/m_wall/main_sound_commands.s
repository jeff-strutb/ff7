# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wall 801B0000 StartWallEffect
# WHAT IT DOES: Calls StartWallTasks, which starts the spell Wall: a barrier of one and a half times the model's size and half dark, on the
#      targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWallEffect, "ax", @progbits
.globl StartWallEffect
StartWallEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWallTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
