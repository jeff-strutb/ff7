# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_barrier 801B0000 StartBarrierSpell
# WHAT IT DOES: Calls StartBarrierSpellOnTargets, which starts Barrier.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBarrierSpell, "ax", @progbits
.globl StartBarrierSpell
StartBarrierSpell:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBarrierSpellOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
