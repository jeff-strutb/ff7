# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_echoes 801B0000 StartEchoScreenEffect
# WHAT IT DOES: Calls StartEchoScreen, which starts the item Echo Screen.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartEchoScreenEffect, "ax", @progbits
.globl StartEchoScreenEffect
StartEchoScreenEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEchoScreen
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
