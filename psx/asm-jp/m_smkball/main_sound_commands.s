# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_smkball 801B0000 StartSmokeBombEffect
# WHAT IT DOES: Calls StartSmokeBombTask, which starts the smoke bomb.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSmokeBombEffect, "ax", @progbits
.globl StartSmokeBombEffect
StartSmokeBombEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSmokeBombTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
