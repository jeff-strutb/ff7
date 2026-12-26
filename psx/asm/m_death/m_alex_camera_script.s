# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_death 801B0054 DeathEntry
# WHAT IT DOES: Calls StartDeathOnTargets, which starts the magic Death.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.DeathEntry, "ax", @progbits
.globl DeathEntry
DeathEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDeathOnTargets
     nop
    lui $v0, %hi(death_battle_data)
    addiu $v0, $v0, %lo(death_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
