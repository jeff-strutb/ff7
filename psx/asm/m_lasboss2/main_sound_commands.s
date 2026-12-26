# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss2 801B0000 StartSuperNovaEffect
# WHAT IT DOES: Calls StartSuperNova, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSuperNovaEffect, "ax", @progbits
.globl StartSuperNovaEffect
StartSuperNovaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSuperNova
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
