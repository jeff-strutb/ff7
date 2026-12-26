# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpcu 801B0054 StartBusterSwordThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartBusterSwordThrow, "ax", @progbits
.globl StartBusterSwordThrow
StartBusterSwordThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(buster_sword_model)
    addiu $v0, $v0, %lo(buster_sword_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B008C StartHardedgeThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartHardedgeThrow, "ax", @progbits
.globl StartHardedgeThrow
StartHardedgeThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(hardedge_model)
    addiu $v0, $v0, %lo(hardedge_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B00C4 StartButterflyEdgeThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartButterflyEdgeThrow, "ax", @progbits
.globl StartButterflyEdgeThrow
StartButterflyEdgeThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(butterfly_edge_model)
    addiu $v0, $v0, %lo(butterfly_edge_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B00FC StartEnhanceSwordThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartEnhanceSwordThrow, "ax", @progbits
.globl StartEnhanceSwordThrow
StartEnhanceSwordThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(enhance_sword_model)
    addiu $v0, $v0, %lo(enhance_sword_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B0134 StartOrganicsThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartOrganicsThrow, "ax", @progbits
.globl StartOrganicsThrow
StartOrganicsThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(organics_model)
    addiu $v0, $v0, %lo(organics_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B016C StartCrystalSwordThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartCrystalSwordThrow, "ax", @progbits
.globl StartCrystalSwordThrow
StartCrystalSwordThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(crystal_sword_model)
    addiu $v0, $v0, %lo(crystal_sword_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B01A4 StartForceStealerThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartForceStealerThrow, "ax", @progbits
.globl StartForceStealerThrow
StartForceStealerThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(force_stealer_model)
    addiu $v0, $v0, %lo(force_stealer_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B01DC StartRuneBladeThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartRuneBladeThrow, "ax", @progbits
.globl StartRuneBladeThrow
StartRuneBladeThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(rune_blade_model)
    addiu $v0, $v0, %lo(rune_blade_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B0214 StartMurasameThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartMurasameThrow, "ax", @progbits
.globl StartMurasameThrow
StartMurasameThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(murasame_model)
    addiu $v0, $v0, %lo(murasame_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B024C StartNailBatThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartNailBatThrow, "ax", @progbits
.globl StartNailBatThrow
StartNailBatThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(nail_bat_model)
    addiu $v0, $v0, %lo(nail_bat_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B0284 StartYoshiyukiThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartYoshiyukiThrow, "ax", @progbits
.globl StartYoshiyukiThrow
StartYoshiyukiThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(yoshiyuki_model)
    addiu $v0, $v0, %lo(yoshiyuki_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B02BC StartApocalypseThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartApocalypseThrow, "ax", @progbits
.globl StartApocalypseThrow
StartApocalypseThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(apocalypse_model)
    addiu $v0, $v0, %lo(apocalypse_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B02F4 StartHeavensCloudThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartHeavensCloudThrow, "ax", @progbits
.globl StartHeavensCloudThrow
StartHeavensCloudThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(heavens_cloud_model)
    addiu $v0, $v0, %lo(heavens_cloud_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B032C StartRagnarokThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartRagnarokThrow, "ax", @progbits
.globl StartRagnarokThrow
StartRagnarokThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(ragnarok_model)
    addiu $v0, $v0, %lo(ragnarok_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpcu 801B0364 StartUltimaWeaponThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartUltimaWeaponThrow, "ax", @progbits
.globl StartUltimaWeaponThrow
StartUltimaWeaponThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(ultima_weapon_model)
    addiu $v0, $v0, %lo(ultima_weapon_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cloud_throw_model)
    sw $v0, %lo(cloud_throw_model)($at)
    lui $at, %hi(cloud_throw_motion)
    sw $zero, %lo(cloud_throw_motion)($at)
    jal StartCloudWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
