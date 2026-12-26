# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B0074 StartQuake2Effect
# WHAT IT DOES: Calls StartQuake2Tasks, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartQuake2Effect, "ax", @progbits
.globl StartQuake2Effect
StartQuake2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartQuake2Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
