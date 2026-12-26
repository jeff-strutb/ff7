# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daichi 801B0000 PlayBreathOfEarth
# WHAT IT DOES: Calls StartBreathOfEarth, which starts Breath of the Earth.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.PlayBreathOfEarth, "ax", @progbits
.globl PlayBreathOfEarth
PlayBreathOfEarth:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBreathOfEarth
     nop
    lui $v0, %hi(earth_breath_battle_data)
    addiu $v0, $v0, %lo(earth_breath_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
