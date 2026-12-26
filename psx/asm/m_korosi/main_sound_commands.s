# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_korosi 801B0054 StartKorosiEffect
# WHAT IT DOES: Calls StartKorosiTasks, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKorosiEffect, "ax", @progbits
.globl StartKorosiEffect
StartKorosiEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKorosiTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
