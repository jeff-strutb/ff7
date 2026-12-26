# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jinrai 801B0000 StartGreasedLightningEffect
# WHAT IT DOES: Calls StartGreasedLightningTargets, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartGreasedLightningEffect, "ax", @progbits
.globl StartGreasedLightningEffect
StartGreasedLightningEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGreasedLightningTargets
     nop
    lui $v0, %hi(greased_lightning_data)
    addiu $v0, $v0, %lo(greased_lightning_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
