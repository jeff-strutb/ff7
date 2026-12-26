# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rakuseki 801B0020 StartFallingModelEffect
# WHAT IT DOES: Calls StartFallingRockOnTargets, which starts Falling Rock at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFallingModelEffect, "ax", @progbits
.globl StartFallingModelEffect
StartFallingModelEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFallingRockOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
