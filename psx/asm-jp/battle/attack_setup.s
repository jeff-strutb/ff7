# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A8C94 SetupFlash
# WHAT IT DOES: Step: makes the attack one that kills at a blow and hits half as often.
# HOW: Death is given with a chance of 255, the damage formula is 0xB0, the hit rate is halved.
# Entry: nothing. Exit: nothing; changes the work record.
.section .text.SetupFlash, "ax", @progbits
.globl SetupFlash
SetupFlash:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    ori $v0, $zero, 0xFF
    sw $v0, 0x8C($a0)
    ori $v0, $zero, 0xB0
    sw $v0, 0x40($a0)
    lw $v0, 0x80($a0)
    lw $v1, 0x3C($a0)
    ori $v0, $v0, 0x1
    sra $v1, $v1, 1
    sw $v0, 0x80($a0)
    jr $ra
     sw $v1, 0x3C($a0)

# @routine battle 800A8CC8 SetupDeathblow
# WHAT IT DOES: Step: makes every hit of the attack a critical one and lets it hit a third as often.
# HOW: Divides the hit rate by three and takes the mark away that keeps the attack from being critical.
# Entry: nothing. Exit: nothing.
.section .text.SetupDeathblow, "ax", @progbits
.globl SetupDeathblow
SetupDeathblow:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    lui $v0, 0x5555
    lw $a0, 0x3C($a1)
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    addiu $v1, $zero, -0x2001
    lw $v0, 0x6C($a1)
    sra $a0, $a0, 31
    and $v0, $v0, $v1
    sw $v0, 0x6C($a1)
    mfhi $a2
    subu $a0, $a2, $a0
    jr $ra
     sw $a0, 0x3C($a1)

# @routine battle 800A8D04 SetupMorph
# WHAT IT DOES: Step: gives a morphing attack its low power.
# HOW: The power becomes 2.
# Entry: nothing. Exit: nothing.
.section .text.SetupMorph, "ax", @progbits
.globl SetupMorph
SetupMorph:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x2
    jr $ra
     sw $v0, 0x48($v1)

# @routine battle 800A8D18 SetupStealTargets
# WHAT IT DOES: Step: the action may be aimed at what the attacker's weapon can reach.
# HOW: Takes the weapon's target flags, if none are set yet.
# Entry: nothing. Exit: nothing.
.section .text.SetupStealTargets, "ax", @progbits
.globl SetupStealTargets
SetupStealTargets:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F62F8)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800F62F8)($at)
    jal SetTargetFlagsOnce
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A8D60 SetTargetFlagsOnce
# WHAT IT DOES: Sets whom the action may be aimed at.
# HOW: Only when it is not set yet, which 255 says.
# Entry: the target flags. Exit: nothing.
.section .text.SetTargetFlagsOnce, "ax", @progbits
.globl SetTargetFlagsOnce
SetTargetFlagsOnce:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x50($a1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A8D80
     nop
    sw $a0, 0x50($a1)
.L800A8D80:
    jr $ra
     nop

# @routine battle 800A8D88 SetSpecialRule
# WHAT IT DOES: Gives the attack its special rule.
# HOW: 255 stands for none. A rule is called at once for its first moment, number 2.
# Entry: the rule, its parameter. Exit: nothing.
.section .text.SetSpecialRule, "ax", @progbits
.globl SetSpecialRule
SetSpecialRule:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $zero, -0x1
    sw $ra, 0x10($sp)
    sw $v0, 0xBC($v1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800A8DBC
     nop
    sw $a0, 0xBC($v1)
    ori $a0, $zero, 0x2
    jal AttackSpecialRuleRun
     sw $a1, 0xC0($v1)
.L800A8DBC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A8DCC SetAttackStatuses
# WHAT IT DOES: Sets the statuses the attack gives, takes away or changes over, and their chance.
# HOW: The top two bits of the first byte say which of the three, 3 means none; the rest is the chance in
#      fourths. With SPECIAL_STATUS the low two bits of the mask choose what that status stands for.
# Entry: the byte, the mask of statuses. Exit: nothing.
.section .text.SetAttackStatuses, "ax", @progbits
.globl SetAttackStatuses
SetAttackStatuses:
    addiu $sp, $sp, -0x8
    srl $a3, $a0, 6
    lui $a2, %hi(currentAttack)
    lw $a2, %lo(currentAttack)($a2)
    slti $v0, $a3, 0x3
    sw $zero, 0x80($a2)
    sw $zero, 0x84($a2)
    beq $v0, $zero, .L800A8E28
     sw $zero, 0x88($a2)
    andi $v0, $a0, 0x3F
    sll $v0, $v0, 2
    bgez $a1, .L800A8E18
     lui $v1, 0x8000
    andi $v0, $a1, 0x3
    sw $v1, 0x80($a2)
    lui $at, %hi(D_800F81C2)
    sh $v0, %lo(D_800F81C2)($at)
    j .L800A8E28
     nop
.L800A8E18:
    sw $v0, 0x8C($a2)
    sll $v0, $a3, 2
    addu $v0, $v0, $a2
    sw $a1, 0x80($v0)
.L800A8E28:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800A8E54 SetAttackSupportEffect
# WHAT IT DOES: Makes the action repeat on targets chosen by chance.
# HOW: The number of hits is the level and three more, at most 8.
# Entry: the level of the repeat. Exit: nothing.
.section .text.SetAttackSupportEffect, "ax", @progbits
.globl SetAttackSupportEffect
SetAttackSupportEffect:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $a0, 0xF8($v1)
    addiu $a0, $a0, 0x3
    sw $a0, 0xAC($v1)
    slti $a0, $a0, 0x9
    bne $a0, $zero, .L800A8E7C
     ori $v0, $zero, 0x8
    sw $v0, 0xAC($v1)
.L800A8E7C:
    jr $ra
     nop
