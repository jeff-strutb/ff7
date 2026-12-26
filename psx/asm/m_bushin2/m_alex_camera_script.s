# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B0008 OmnislashEntry
# WHAT IT DOES: Calls StartOmnislash, which starts Omnislash and gives the stage a dark red light.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.OmnislashEntry, "ax", @progbits
.globl OmnislashEntry
OmnislashEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartOmnislash
     nop
    lui $v0, %hi(omnislash_battle_data)
    addiu $v0, $v0, %lo(omnislash_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
