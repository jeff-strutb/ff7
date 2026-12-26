# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dokueki 801B0000 StartPoisonFluidEffect
# WHAT IT DOES: Calls PlayPoisonFluid, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPoisonFluidEffect, "ax", @progbits
.globl StartPoisonFluidEffect
StartPoisonFluidEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlayPoisonFluid
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
