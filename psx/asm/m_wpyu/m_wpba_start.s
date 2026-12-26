# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B0054 StartFourPointShurikenThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartFourPointShurikenThrow, "ax", @progbits
.globl StartFourPointShurikenThrow
StartFourPointShurikenThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(four_point_shuriken_model)
    addiu $v0, $v0, %lo(four_point_shuriken_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B00C8 StartPinwheelThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartPinwheelThrow, "ax", @progbits
.globl StartPinwheelThrow
StartPinwheelThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(pinwheel_model)
    addiu $v0, $v0, %lo(pinwheel_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B013C StartHawkeyeThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartHawkeyeThrow, "ax", @progbits
.globl StartHawkeyeThrow
StartHawkeyeThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(hawkeye_model)
    addiu $v0, $v0, %lo(hawkeye_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B0174 StartCrystalCrossThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartCrystalCrossThrow, "ax", @progbits
.globl StartCrystalCrossThrow
StartCrystalCrossThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(crystal_cross_model)
    addiu $v0, $v0, %lo(crystal_cross_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B01AC StartWindSlashThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartWindSlashThrow, "ax", @progbits
.globl StartWindSlashThrow
StartWindSlashThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(wind_slash_model)
    addiu $v0, $v0, %lo(wind_slash_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B01E4 StartTwinViperThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartTwinViperThrow, "ax", @progbits
.globl StartTwinViperThrow
StartTwinViperThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(twin_viper_model)
    addiu $v0, $v0, %lo(twin_viper_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B030C StartOritsuruThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartOritsuruThrow, "ax", @progbits
.globl StartOritsuruThrow
StartOritsuruThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(oritsuru_model)
    addiu $v0, $v0, %lo(oritsuru_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B0344 StartConformerThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartConformerThrow, "ax", @progbits
.globl StartConformerThrow
StartConformerThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(conformer_model)
    addiu $v0, $v0, %lo(conformer_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    lui $at, %hi(yuffie_throw_motion)
    sw $zero, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
