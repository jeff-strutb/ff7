# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpba 801B008C StartAssaultGunThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartAssaultGunThrow, "ax", @progbits
.globl StartAssaultGunThrow
StartAssaultGunThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(assault_gun_model)
    addiu $v0, $v0, %lo(assault_gun_model)
    lui $at, %hi(barret_throw_model)
    sw $v0, %lo(barret_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(barret_throw_motion)
    sw $v0, %lo(barret_throw_motion)($at)
    jal StartBarretWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
