# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nonoshi 801B0000 StartCurseLettersEffect
# WHAT IT DOES: Calls StartCurseLettersOnTargets, which starts the curse on all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartCurseLettersEffect, "ax", @progbits
.globl StartCurseLettersEffect
StartCurseLettersEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCurseLettersOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
