# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debaria 801B0D4C StartDeBarrierEffect
# WHAT IT DOES: Calls StartDeBarrierOnTargets, which starts DeBarrier.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartDeBarrierEffect, "ax", @progbits
.globl StartDeBarrierEffect
StartDeBarrierEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDeBarrierOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
