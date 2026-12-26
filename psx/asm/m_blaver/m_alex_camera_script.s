# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaver 801B0000 BraverEntry
# WHAT IT DOES: Calls StartBraver, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.BraverEntry, "ax", @progbits
.globl BraverEntry
BraverEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBraver
     nop
    lui $v0, %hi(braver_battle_data)
    addiu $v0, $v0, %lo(braver_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
