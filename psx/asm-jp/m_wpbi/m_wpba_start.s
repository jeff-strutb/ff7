# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpbi 801B0054 StartQuicksilverThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartQuicksilverThrow, "ax", @progbits
.globl StartQuicksilverThrow
StartQuicksilverThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(quicksilver_model)
    addiu $v0, $v0, %lo(quicksilver_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B008C StartShotgunThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartShotgunThrow, "ax", @progbits
.globl StartShotgunThrow
StartShotgunThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(shotgun_model)
    addiu $v0, $v0, %lo(shotgun_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B00C4 StartShortbarrelThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartShortbarrelThrow, "ax", @progbits
.globl StartShortbarrelThrow
StartShortbarrelThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(shortbarrel_model)
    addiu $v0, $v0, %lo(shortbarrel_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B00FC StartLariatThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartLariatThrow, "ax", @progbits
.globl StartLariatThrow
StartLariatThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(lariat_model)
    addiu $v0, $v0, %lo(lariat_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B0134 StartWinchesterThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartWinchesterThrow, "ax", @progbits
.globl StartWinchesterThrow
StartWinchesterThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(winchester_model)
    addiu $v0, $v0, %lo(winchester_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B016C StartPeacemakerThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartPeacemakerThrow, "ax", @progbits
.globl StartPeacemakerThrow
StartPeacemakerThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(peacemaker_model)
    addiu $v0, $v0, %lo(peacemaker_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B01A4 StartBuntlineThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartBuntlineThrow, "ax", @progbits
.globl StartBuntlineThrow
StartBuntlineThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(buntline_model)
    addiu $v0, $v0, %lo(buntline_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B01DC StartLongBarrelRThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartLongBarrelRThrow, "ax", @progbits
.globl StartLongBarrelRThrow
StartLongBarrelRThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(long_barrel_r_model)
    addiu $v0, $v0, %lo(long_barrel_r_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B0214 StartSilverRifleThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSilverRifleThrow, "ax", @progbits
.globl StartSilverRifleThrow
StartSilverRifleThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(silver_rifle_model)
    addiu $v0, $v0, %lo(silver_rifle_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B024C StartSniperCRThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSniperCRThrow, "ax", @progbits
.globl StartSniperCRThrow
StartSniperCRThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(sniper_cr_model)
    addiu $v0, $v0, %lo(sniper_cr_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B0284 StartSupershotSTThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSupershotSTThrow, "ax", @progbits
.globl StartSupershotSTThrow
StartSupershotSTThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(supershot_st_model)
    addiu $v0, $v0, %lo(supershot_st_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B02BC StartOutsiderThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartOutsiderThrow, "ax", @progbits
.globl StartOutsiderThrow
StartOutsiderThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(outsider_model)
    addiu $v0, $v0, %lo(outsider_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpbi 801B02F4 StartDeathPenaltyThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartDeathPenaltyThrow, "ax", @progbits
.globl StartDeathPenaltyThrow
StartDeathPenaltyThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(death_penalty_model)
    addiu $v0, $v0, %lo(death_penalty_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(vincent_throw_model)
    sw $v0, %lo(vincent_throw_model)($at)
    lui $at, %hi(vincent_throw_motion)
    sw $zero, %lo(vincent_throw_motion)($at)
    jal StartVincentWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
