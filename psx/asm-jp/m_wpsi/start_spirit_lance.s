# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B0300 StartSpiritLanceThrow
# WHAT IT DOES: Starts the effect of throwing the Spirit Lance.
# HOW: Sets the lance's model and motion 2, the flight with two bands of light, and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartSpiritLanceThrow, "ax", @progbits
.globl StartSpiritLanceThrow
StartSpiritLanceThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(spirit_lance_model)
    addiu $v0, $v0, %lo(spirit_lance_model)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    ori $v0, $zero, 0x2
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_motion)
    sw $v0, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
