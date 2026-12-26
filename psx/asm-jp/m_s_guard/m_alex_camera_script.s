# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_guard 801B0000 PlayPlanetProtector
# WHAT IT DOES: Calls StartPlanetProtector, which starts Aerith's limit break Planet Protector.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.PlayPlanetProtector, "ax", @progbits
.globl PlayPlanetProtector
PlayPlanetProtector:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPlanetProtector
     nop
    lui $v0, %hi(planet_protector_movements)
    addiu $v0, $v0, %lo(planet_protector_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
