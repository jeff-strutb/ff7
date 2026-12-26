# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakou 801B0010 PlayBladeBeam
# WHAT IT DOES: Calls StartBladeBeam, which starts the first beam of Blade Beam.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.PlayBladeBeam, "ax", @progbits
.globl PlayBladeBeam
PlayBladeBeam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBladeBeam
     nop
    lui $v0, %hi(blade_beam_movements)
    addiu $v0, $v0, %lo(blade_beam_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hakou 801B0038 PlayBladeBeamSplit
# WHAT IT DOES: Calls StartBladeBeamSplit, which starts a smaller beam from the first target to every other target.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.PlayBladeBeamSplit, "ax", @progbits
.globl PlayBladeBeamSplit
PlayBladeBeamSplit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBladeBeamSplit
     nop
    lui $v0, %hi(blade_beam_movements)
    addiu $v0, $v0, %lo(blade_beam_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
