# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B021C StartSpiralShurikenThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that comes again as seven blades.
# HOW: Sets the weapon's model and motion 2 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartSpiralShurikenThrow, "ax", @progbits
.globl StartSpiralShurikenThrow
StartSpiralShurikenThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(spiral_shuriken_model)
    addiu $v0, $v0, %lo(spiral_shuriken_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x2
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B0294 StartMagicShurikenThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that comes again as seven blades.
# HOW: Sets the weapon's model and motion 2 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMagicShurikenThrow, "ax", @progbits
.globl StartMagicShurikenThrow
StartMagicShurikenThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(magic_shuriken_model)
    addiu $v0, $v0, %lo(magic_shuriken_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x2
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
