# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B00FC StartMastAxThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMastAxThrow, "ax", @progbits
.globl StartMastAxThrow
StartMastAxThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(mast_ax_model)
    addiu $v0, $v0, %lo(mast_ax_model)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_motion)
    sw $v0, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B0170 StartViperHalberdThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartViperHalberdThrow, "ax", @progbits
.globl StartViperHalberdThrow
StartViperHalberdThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(viper_halberd_model)
    addiu $v0, $v0, %lo(viper_halberd_model)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_motion)
    sw $v0, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B028C StartScimitarThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartScimitarThrow, "ax", @progbits
.globl StartScimitarThrow
StartScimitarThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(scimitar_model)
    addiu $v0, $v0, %lo(scimitar_model)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_motion)
    sw $v0, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
