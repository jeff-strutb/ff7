# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_to_seki 801B0000 StartRockTossEffect
# WHAT IT DOES: Calls StartRockTossOnTargets, which starts Rock Toss at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRockTossEffect, "ax", @progbits
.globl StartRockTossEffect
StartRockTossEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartRockTossOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
