# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundg1 801B000C StartBolt3OneEffect
# WHAT IT DOES: Calls StartBolt3OneTasks, which starts the spell Bolt 3 on one target.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBolt3OneEffect, "ax", @progbits
.globl StartBolt3OneEffect
StartBolt3OneEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBolt3OneTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
