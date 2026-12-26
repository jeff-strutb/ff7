# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B0054 StartIce3Effect
# WHAT IT DOES: Calls StartIce3Tasks, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartIce3Effect, "ax", @progbits
.globl StartIce3Effect
StartIce3Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartIce3Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
