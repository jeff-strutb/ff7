# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faira 801B0000 StartFire2Effect
# WHAT IT DOES: Calls StartFire2OnTargets, which starts the spell Fire 2 on all its targets at once.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFire2Effect, "ax", @progbits
.globl StartFire2Effect
StartFire2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFire2OnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
