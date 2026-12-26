# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder 801B0000 StartBolt1Effect
# WHAT IT DOES: Calls StartBolt1Targets, which starts the spell Bolt.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBolt1Effect, "ax", @progbits
.globl StartBolt1Effect
StartBolt1Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBolt1Targets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
