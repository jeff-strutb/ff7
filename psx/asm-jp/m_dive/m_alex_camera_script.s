# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dive 801B0000 DragonDiveEntry
# WHAT IT DOES: Calls StartDragonDive, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.DragonDiveEntry, "ax", @progbits
.globl DragonDiveEntry
DragonDiveEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDragonDive
     nop
    lui $v0, %hi(dragon_dive_battle_data)
    addiu $v0, $v0, %lo(dragon_dive_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
