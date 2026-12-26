# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faiga 801B0084 StartFire3Effect
# WHAT IT DOES: Calls StartFire3OnTargets, which starts the spell Fire 3.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFire3Effect, "ax", @progbits
.globl StartFire3Effect
StartFire3Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFire3OnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
