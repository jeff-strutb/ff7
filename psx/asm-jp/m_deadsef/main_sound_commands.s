# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B0040 DeadSephirothEntry
# WHAT IT DOES: Calls StageDeadSephirothScene, which starts the scene of Sephiroth's end.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.DeadSephirothEntry, "ax", @progbits
.globl DeadSephirothEntry
DeadSephirothEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StageDeadSephirothScene
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
