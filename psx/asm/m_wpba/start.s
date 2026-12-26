# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpba 801B0054 StartGatlingGunThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartGatlingGunThrow, "ax", @progbits
.globl StartGatlingGunThrow
StartGatlingGunThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(gatling_gun_model)
    addiu $v0, $v0, %lo(gatling_gun_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(barret_throw_model)
    sw $v0, %lo(barret_throw_model)($at)
    lui $at, %hi(barret_throw_motion)
    sw $zero, %lo(barret_throw_motion)($at)
    jal StartBarretWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
