# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_yami 801B0000 StartConfuMissileEffect
# WHAT IT DOES: Calls StartConfuMissileOnTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartConfuMissileEffect, "ax", @progbits
.globl StartConfuMissileEffect
StartConfuMissileEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartConfuMissileOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
