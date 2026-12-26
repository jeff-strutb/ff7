# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reito 801B0000 StartFreezeRayEffect
# WHAT IT DOES: Calls StartFreezeRayOnTargets, which starts Freeze Ray at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFreezeRayEffect, "ax", @progbits
.globl StartFreezeRayEffect
StartFreezeRayEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFreezeRayOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
