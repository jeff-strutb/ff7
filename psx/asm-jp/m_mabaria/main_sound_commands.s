# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mabaria 801B0000 StartMBarrierEffect
# WHAT IT DOES: Calls StartMBarrierOnTargets, which begins MBarrier.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMBarrierEffect, "ax", @progbits
.globl StartMBarrierEffect
StartMBarrierEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMBarrierOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
