# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faiga2 801B0084 StartFire3AllEffect
# WHAT IT DOES: Calls StartFire3AllOnTargets, which starts the spell Fire 3 on all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFire3AllEffect, "ax", @progbits
.globl StartFire3AllEffect
StartFire3AllEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFire3AllOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
