# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B0000 StartElectricBlastEffect
# WHAT IT DOES: Calls StartElectricBlastTask, which starts Electric Blast.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartElectricBlastEffect, "ax", @progbits
.globl StartElectricBlastEffect
StartElectricBlastEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartElectricBlastTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
