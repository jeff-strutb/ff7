# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B008C StartBoomerangThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartBoomerangThrow, "ax", @progbits
.globl StartBoomerangThrow
StartBoomerangThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(boomerang_model)
    addiu $v0, $v0, %lo(boomerang_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B0100 StartRazorRingThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartRazorRingThrow, "ax", @progbits
.globl StartRazorRingThrow
StartRazorRingThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(razor_ring_model)
    addiu $v0, $v0, %lo(razor_ring_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B0258 StartSuperballThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartSuperballThrow, "ax", @progbits
.globl StartSuperballThrow
StartSuperballThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(superball_model)
    addiu $v0, $v0, %lo(superball_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B02D0 StartRisingSunThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartRisingSunThrow, "ax", @progbits
.globl StartRisingSunThrow
StartRisingSunThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(rising_sun_model)
    addiu $v0, $v0, %lo(rising_sun_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
