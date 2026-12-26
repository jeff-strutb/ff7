# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beat 801B0000 PulseOfLifeEntry
# WHAT IT DOES: Calls StartPulseOfLife, which starts Pulse of Life.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.PulseOfLifeEntry, "ax", @progbits
.globl PulseOfLifeEntry
PulseOfLifeEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPulseOfLife
     nop
    lui $v0, %hi(pulse_of_life_battle_data)
    addiu $v0, $v0, %lo(pulse_of_life_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
