# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpba 801B00C8 StartAtomicScissorsThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartAtomicScissorsThrow, "ax", @progbits
.globl StartAtomicScissorsThrow
StartAtomicScissorsThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(atomic_scissors_model)
    addiu $v0, $v0, %lo(atomic_scissors_model)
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

# @routine m_wpba 801B013C StartChainsawThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartChainsawThrow, "ax", @progbits
.globl StartChainsawThrow
StartChainsawThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(chainsaw_model)
    addiu $v0, $v0, %lo(chainsaw_model)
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

# @routine m_wpba 801B0228 StartDrillArmThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartDrillArmThrow, "ax", @progbits
.globl StartDrillArmThrow
StartDrillArmThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(drill_arm_model)
    addiu $v0, $v0, %lo(drill_arm_model)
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

# @routine m_wpba 801B029C StartRocketPunchThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartRocketPunchThrow, "ax", @progbits
.globl StartRocketPunchThrow
StartRocketPunchThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(rocket_punch_model)
    addiu $v0, $v0, %lo(rocket_punch_model)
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

# @routine m_wpba 801B0310 StartPileBangerThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartPileBangerThrow, "ax", @progbits
.globl StartPileBangerThrow
StartPileBangerThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(pile_banger_model)
    addiu $v0, $v0, %lo(pile_banger_model)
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
