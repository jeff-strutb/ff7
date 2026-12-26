# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder2 801B0000 StartGroundLightningEffect
# WHAT IT DOES: Calls StartGroundLightningOnTargets, which starts the attack Ground Lightning.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartGroundLightningEffect, "ax", @progbits
.globl StartGroundLightningEffect
StartGroundLightningEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGroundLightningOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
