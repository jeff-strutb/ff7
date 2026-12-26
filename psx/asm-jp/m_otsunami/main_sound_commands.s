# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_otsunami 801B0000 StartBigWaveEffect
# WHAT IT DOES: Calls StartBigWaveTask, which starts the attack with the great wave.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBigWaveEffect, "ax", @progbits
.globl StartBigWaveEffect
StartBigWaveEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBigWaveTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
