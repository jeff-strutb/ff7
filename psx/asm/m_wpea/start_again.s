# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpea 801B00C0 StartMythrilRodThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartMythrilRodThrow, "ax", @progbits
.globl StartMythrilRodThrow
StartMythrilRodThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(mythril_rod_model)
    addiu $v0, $v0, %lo(mythril_rod_model)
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

# @routine m_wpea 801B012C StartFullMetalStaffThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartFullMetalStaffThrow, "ax", @progbits
.globl StartFullMetalStaffThrow
StartFullMetalStaffThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(full_metal_staff_model)
    addiu $v0, $v0, %lo(full_metal_staff_model)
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

# @routine m_wpea 801B0198 StartStrikingStaffThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartStrikingStaffThrow, "ax", @progbits
.globl StartStrikingStaffThrow
StartStrikingStaffThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(striking_staff_model)
    addiu $v0, $v0, %lo(striking_staff_model)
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

# @routine m_wpea 801B0204 StartPrismStaffThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartPrismStaffThrow, "ax", @progbits
.globl StartPrismStaffThrow
StartPrismStaffThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(prism_staff_model)
    addiu $v0, $v0, %lo(prism_staff_model)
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

# @routine m_wpea 801B0270 StartAuroraRodThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartAuroraRodThrow, "ax", @progbits
.globl StartAuroraRodThrow
StartAuroraRodThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(aurora_rod_model)
    addiu $v0, $v0, %lo(aurora_rod_model)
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

# @routine m_wpea 801B02DC StartWizardStaffThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartWizardStaffThrow, "ax", @progbits
.globl StartWizardStaffThrow
StartWizardStaffThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(wizard_staff_model)
    addiu $v0, $v0, %lo(wizard_staff_model)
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

# @routine m_wpea 801B0348 StartWizerStaffThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartWizerStaffThrow, "ax", @progbits
.globl StartWizerStaffThrow
StartWizerStaffThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(wizer_staff_model)
    addiu $v0, $v0, %lo(wizer_staff_model)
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

# @routine m_wpea 801B03B4 StartFairyTaleThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartFairyTaleThrow, "ax", @progbits
.globl StartFairyTaleThrow
StartFairyTaleThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(fairy_tale_model)
    addiu $v0, $v0, %lo(fairy_tale_model)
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

# @routine m_wpea 801B0420 StartUmbrellaThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartUmbrellaThrow, "ax", @progbits
.globl StartUmbrellaThrow
StartUmbrellaThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(umbrella_model)
    addiu $v0, $v0, %lo(umbrella_model)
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

# @routine m_wpea 801B048C StartPrincessGuardThrow
# WHAT IT DOES: Starts the effect of throwing one kind of weapon.
# HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartPrincessGuardThrow, "ax", @progbits
.globl StartPrincessGuardThrow
StartPrincessGuardThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $v0, %hi(princess_guard_model)
    addiu $v0, $v0, %lo(princess_guard_model)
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
