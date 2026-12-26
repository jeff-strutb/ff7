# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B0054 StartSpearThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSpearThrow, "ax", @progbits
.globl StartSpearThrow
StartSpearThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(spear_model)
    addiu $v0, $v0, %lo(spear_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B008C StartSlashLanceThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSlashLanceThrow, "ax", @progbits
.globl StartSlashLanceThrow
StartSlashLanceThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(slash_lance_model)
    addiu $v0, $v0, %lo(slash_lance_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B00C4 StartTridentThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartTridentThrow, "ax", @progbits
.globl StartTridentThrow
StartTridentThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(trident_model)
    addiu $v0, $v0, %lo(trident_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B0138 StartPartisanThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartPartisanThrow, "ax", @progbits
.globl StartPartisanThrow
StartPartisanThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(partisan_model)
    addiu $v0, $v0, %lo(partisan_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B01AC StartJavelinThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartJavelinThrow, "ax", @progbits
.globl StartJavelinThrow
StartJavelinThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(javelin_model)
    addiu $v0, $v0, %lo(javelin_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B01E4 StartGrowLanceThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartGrowLanceThrow, "ax", @progbits
.globl StartGrowLanceThrow
StartGrowLanceThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(grow_lance_model)
    addiu $v0, $v0, %lo(grow_lance_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B021C StartMopThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartMopThrow, "ax", @progbits
.globl StartMopThrow
StartMopThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(mop_model)
    addiu $v0, $v0, %lo(mop_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B0254 StartDragoonLanceThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartDragoonLanceThrow, "ax", @progbits
.globl StartDragoonLanceThrow
StartDragoonLanceThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(dragoon_lance_model)
    addiu $v0, $v0, %lo(dragoon_lance_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B02C8 StartFlayerThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartFlayerThrow, "ax", @progbits
.globl StartFlayerThrow
StartFlayerThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(flayer_model)
    addiu $v0, $v0, %lo(flayer_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpsi 801B033C StartVenusGospelThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartVenusGospelThrow, "ax", @progbits
.globl StartVenusGospelThrow
StartVenusGospelThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(venus_gospel_model)
    addiu $v0, $v0, %lo(venus_gospel_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cid_throw_model)
    sw $v0, %lo(cid_throw_model)($at)
    lui $at, %hi(cid_throw_motion)
    sw $zero, %lo(cid_throw_motion)($at)
    jal StartCidWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
