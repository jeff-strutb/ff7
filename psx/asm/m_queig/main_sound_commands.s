# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queig 801B0054 StartQuake3Effect
# WHAT IT DOES: Calls StartQuake3Tasks, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartQuake3Effect, "ax", @progbits
.globl StartQuake3Effect
StartQuake3Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartQuake3Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
