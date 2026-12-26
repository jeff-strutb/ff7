# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpke 801B0054 StartYellowMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartYellowMPhoneThrow, "ax", @progbits
.globl StartYellowMPhoneThrow
StartYellowMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(yellow_m_phone_model)
    addiu $v0, $v0, %lo(yellow_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B008C StartGreenMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartGreenMPhoneThrow, "ax", @progbits
.globl StartGreenMPhoneThrow
StartGreenMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(green_m_phone_model)
    addiu $v0, $v0, %lo(green_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B00C4 StartBlueMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartBlueMPhoneThrow, "ax", @progbits
.globl StartBlueMPhoneThrow
StartBlueMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(blue_m_phone_model)
    addiu $v0, $v0, %lo(blue_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B00FC StartRedMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartRedMPhoneThrow, "ax", @progbits
.globl StartRedMPhoneThrow
StartRedMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(red_m_phone_model)
    addiu $v0, $v0, %lo(red_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B0134 StartCrystalMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartCrystalMPhoneThrow, "ax", @progbits
.globl StartCrystalMPhoneThrow
StartCrystalMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(crystal_m_phone_model)
    addiu $v0, $v0, %lo(crystal_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B016C StartWhiteMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartWhiteMPhoneThrow, "ax", @progbits
.globl StartWhiteMPhoneThrow
StartWhiteMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(white_m_phone_model)
    addiu $v0, $v0, %lo(white_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B01A4 StartBlackMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartBlackMPhoneThrow, "ax", @progbits
.globl StartBlackMPhoneThrow
StartBlackMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(black_m_phone_model)
    addiu $v0, $v0, %lo(black_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B01DC StartSilverMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartSilverMPhoneThrow, "ax", @progbits
.globl StartSilverMPhoneThrow
StartSilverMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(silver_m_phone_model)
    addiu $v0, $v0, %lo(silver_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B0214 StartTrumpetShellThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartTrumpetShellThrow, "ax", @progbits
.globl StartTrumpetShellThrow
StartTrumpetShellThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(trumpet_shell_model)
    addiu $v0, $v0, %lo(trumpet_shell_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B024C StartGoldMPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartGoldMPhoneThrow, "ax", @progbits
.globl StartGoldMPhoneThrow
StartGoldMPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(gold_m_phone_model)
    addiu $v0, $v0, %lo(gold_m_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B0284 StartBattleTrumpetThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartBattleTrumpetThrow, "ax", @progbits
.globl StartBattleTrumpetThrow
StartBattleTrumpetThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(battle_trumpet_model)
    addiu $v0, $v0, %lo(battle_trumpet_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B02BC StartStarlightPhoneThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartStarlightPhoneThrow, "ax", @progbits
.globl StartStarlightPhoneThrow
StartStarlightPhoneThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(starlight_phone_model)
    addiu $v0, $v0, %lo(starlight_phone_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpke 801B02F4 StartHPShoutThrow
# WHAT IT DOES: Starts one of the effect's kinds.
# HOW: Sets which data to use and its number, and starts the common part.
# Entry: nothing. Exit: nothing.
.section .text.StartHPShoutThrow, "ax", @progbits
.globl StartHPShoutThrow
StartHPShoutThrow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(hp_shout_model)
    addiu $v0, $v0, %lo(hp_shout_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(cait_sith_throw_model)
    sw $v0, %lo(cait_sith_throw_model)($at)
    lui $at, %hi(cait_sith_throw_motion)
    sw $zero, %lo(cait_sith_throw_motion)($at)
    jal StartCaitSithWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
