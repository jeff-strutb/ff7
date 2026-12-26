# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpea 801B0054 StartGuardStickThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartGuardStickThrow, "ax", @progbits
.globl StartGuardStickThrow
StartGuardStickThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(guard_stick_model)
    addiu $v0, $v0, %lo(guard_stick_model)
    sw $ra, 0x18($sp)
    lui $at, %hi(aerith_throw_model)
    sw $v0, %lo(aerith_throw_model)($at)
    jal func_80042DA8
     addu $s1, $a1, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addu $a0, $s0, $zero
    lui $at, %hi(aerith_throw_motion)
    sw $v0, %lo(aerith_throw_motion)($at)
    jal StartAerithWeaponThrow
     addu $a1, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
