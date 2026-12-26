# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpba 801B0100 StartHeavyVulcanThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartHeavyVulcanThrow, "ax", @progbits
.globl StartHeavyVulcanThrow
StartHeavyVulcanThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(heavy_vulcan_model)
    addiu $v0, $v0, %lo(heavy_vulcan_model)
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

# @routine m_wpba 801B0174 StartMicrolaserThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMicrolaserThrow, "ax", @progbits
.globl StartMicrolaserThrow
StartMicrolaserThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(microlaser_model)
    addiu $v0, $v0, %lo(microlaser_model)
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

# @routine m_wpba 801B01B0 StartAMCannonThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartAMCannonThrow, "ax", @progbits
.globl StartAMCannonThrow
StartAMCannonThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(am_cannon_model)
    addiu $v0, $v0, %lo(am_cannon_model)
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

# @routine m_wpba 801B01EC StartWMachineGunThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartWMachineGunThrow, "ax", @progbits
.globl StartWMachineGunThrow
StartWMachineGunThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(w_machine_gun_model)
    addiu $v0, $v0, %lo(w_machine_gun_model)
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

# @routine m_wpba 801B0260 StartSolidBazookaThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartSolidBazookaThrow, "ax", @progbits
.globl StartSolidBazookaThrow
StartSolidBazookaThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(solid_bazooka_model)
    addiu $v0, $v0, %lo(solid_bazooka_model)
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

# @routine m_wpba 801B02D4 StartEnemyLauncherThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartEnemyLauncherThrow, "ax", @progbits
.globl StartEnemyLauncherThrow
StartEnemyLauncherThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(enemy_launcher_model)
    addiu $v0, $v0, %lo(enemy_launcher_model)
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

# @routine m_wpba 801B0348 StartMaxRayThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMaxRayThrow, "ax", @progbits
.globl StartMaxRayThrow
StartMaxRayThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(max_ray_model)
    addiu $v0, $v0, %lo(max_ray_model)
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

# @routine m_wpba 801B0384 StartMissingScoreThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
# HOW: Sets the weapon's model and motion 1 and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMissingScoreThrow, "ax", @progbits
.globl StartMissingScoreThrow
StartMissingScoreThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(missing_score_model)
    addiu $v0, $v0, %lo(missing_score_model)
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
