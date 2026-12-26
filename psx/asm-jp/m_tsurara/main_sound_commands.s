# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tsurara 801B0000 StartIcicleEffect
# WHAT IT DOES: Calls StartIcicleOnTargets, which starts Icicle at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartIcicleEffect, "ax", @progbits
.globl StartIcicleEffect
StartIcicleEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartIcicleOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
