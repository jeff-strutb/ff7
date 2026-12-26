# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_comet 801B0000 PlayComet
# WHAT IT DOES: Calls StartCometOnTargets, which starts Comet.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayComet, "ax", @progbits
.globl PlayComet
PlayComet:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCometOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
