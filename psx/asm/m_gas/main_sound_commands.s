# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gas 801B0010 StartGasShellEffect
# WHAT IT DOES: Calls StartGasShell, which starts the attack Gas Shell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartGasShellEffect, "ax", @progbits
.globl StartGasShellEffect
StartGasShellEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGasShell
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
