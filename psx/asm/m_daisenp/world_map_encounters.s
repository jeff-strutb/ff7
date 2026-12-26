# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daisenp 801B0054 StartGreatWhirlwindStanding
# WHAT IT DOES: Calls StartGreatWhirlwind, which starts the whirlwind, in the form that stays at the targets.
# HOW: The same few steps as ResetWorldEncounters of world.
# Entry and exit: those of what it calls.
.section .text.StartGreatWhirlwindStanding, "ax", @progbits
.globl StartGreatWhirlwindStanding
StartGreatWhirlwindStanding:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(whirlwind_crosses_field)
    sw $zero, %lo(whirlwind_crosses_field)($at)
    jal StartGreatWhirlwind
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
