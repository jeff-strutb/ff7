# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_beam 801B0000 PlaySatelliteBeam
# WHAT IT DOES: Calls StartSatelliteBeam, which starts Barret's limit break Satellite Beam.
# HOW: Hands the data that belongs to it back to the battle.
# Entry: that of what it calls. Exit: the address of the data.
.section .text.PlaySatelliteBeam, "ax", @progbits
.globl PlaySatelliteBeam
PlaySatelliteBeam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSatelliteBeam
     nop
    lui $v0, %hi(satellite_battle_data)
    addiu $v0, $v0, %lo(satellite_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
