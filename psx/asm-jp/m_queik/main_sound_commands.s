# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queik 801B0054 StartQuake1Effect
# WHAT IT DOES: Calls StartQuake1Tasks, which starts the spell Quake.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartQuake1Effect, "ax", @progbits
.globl StartQuake1Effect
StartQuake1Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartQuake1Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
