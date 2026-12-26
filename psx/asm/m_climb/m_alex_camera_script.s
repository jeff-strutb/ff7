# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_climb 801B0000 ClimhazzardEntry
# WHAT IT DOES: Calls StartClimhazzard, which starts Climhazzard.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.ClimhazzardEntry, "ax", @progbits
.globl ClimhazzardEntry
ClimhazzardEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartClimhazzard
     nop
    lui $v0, %hi(climhazzard_battle_data)
    addiu $v0, $v0, %lo(climhazzard_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
