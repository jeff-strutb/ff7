# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundera 801B0000 StartBolt2Effect
# WHAT IT DOES: Calls StartBolt2Tasks, which starts the spell Bolt 2.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBolt2Effect, "ax", @progbits
.globl StartBolt2Effect
StartBolt2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBolt2Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
