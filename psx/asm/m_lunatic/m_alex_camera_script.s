# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lunatic 801B0054 StartLunaticHigh
# WHAT IT DOES: Calls StartLunaticHighTasks, which gets the limit break Lunatic High ready.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartLunaticHigh, "ax", @progbits
.globl StartLunaticHigh
StartLunaticHigh:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartLunaticHighTasks
     nop
    lui $v0, %hi(lunatic_high_data)
    addiu $v0, $v0, %lo(lunatic_high_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
