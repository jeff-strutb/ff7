# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundg2 801B000C StartBolt3AllEffect
# WHAT IT DOES: Calls StartBolt3AllTasks, which starts the spell Bolt 3 on all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBolt3AllEffect, "ax", @progbits
.globl StartBolt3AllEffect
StartBolt3AllEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBolt3AllTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
