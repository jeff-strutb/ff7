# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cosmo 801B0000 CosmoMemoryEntry
# WHAT IT DOES: Calls StartCosmoMemory, which starts Cosmo Memory.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.CosmoMemoryEntry, "ax", @progbits
.globl CosmoMemoryEntry
CosmoMemoryEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCosmoMemory
     nop
    lui $v0, %hi(cosmo_battle_data)
    addiu $v0, $v0, %lo(cosmo_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
