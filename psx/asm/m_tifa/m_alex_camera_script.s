# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B0088 StartTifaLimitAction
# WHAT IT DOES: Calls PrepareTifaLimits, which makes everything ready that all of the blows use.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartTifaLimitAction, "ax", @progbits
.globl StartTifaLimitAction
StartTifaLimitAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PrepareTifaLimits
     nop
    lui $v0, %hi(tifa_battle_data)
    addiu $v0, $v0, %lo(tifa_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
