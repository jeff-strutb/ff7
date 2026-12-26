# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_chi 801B0000 BloodfestEntry
# WHAT IT DOES: Calls StartBloodfestTask, which starts Bloodfest.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.BloodfestEntry, "ax", @progbits
.globl BloodfestEntry
BloodfestEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBloodfestTask
     nop
    lui $v0, %hi(bloodfest_battle_data)
    addiu $v0, $v0, %lo(bloodfest_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
