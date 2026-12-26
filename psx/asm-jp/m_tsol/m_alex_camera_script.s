# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tsol 801B0054 StartToySoldiersEffect
# WHAT IT DOES: Calls StartToySoldierTasks, which begins Toy Soldiers.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartToySoldiersEffect, "ax", @progbits
.globl StartToySoldiersEffect
StartToySoldiersEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToySoldierTasks
     nop
    lui $v0, %hi(toy_soldiers_battle_data)
    addiu $v0, $v0, %lo(toy_soldiers_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
