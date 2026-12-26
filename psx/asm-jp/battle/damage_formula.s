# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AD480 BuildDamageStepIndex
# WHAT IT DOES: Finds where each way of hitting begins in the table of tests.
# HOW: The lists lie one behind the other, each ended by 8. The place after each end is a start.
# Entry: nothing. Exit: nothing; fills hitTestListStarts, at most 16 places.
.section .text.BuildDamageStepIndex, "ax", @progbits
.globl BuildDamageStepIndex
BuildDamageStepIndex:
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x8
    lui $a0, %hi(hitTestListStarts)
    addiu $a0, $a0, %lo(hitTestListStarts)
.L800AD498:
    slti $v0, $a1, 0x10
    beq $v0, $zero, .L800AD4D4
     nop
    bne $v1, $a2, .L800AD4B8
     nop
    sw $v1, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, 0x1
.L800AD4B8:
    lui $at, %hi(hitTestLists)
    addu $at, $at, $v1
    lbu $v0, %lo(hitTestLists)($at)
    nop
    bne $v0, $a3, .L800AD4D4
     nop
    addiu $a2, $v1, 0x1
.L800AD4D4:
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x1E
    bne $v0, $zero, .L800AD498
     nop
    jr $ra
     nop

# @routine battle 800AD4EC RunDamageFormula
# WHAT IT DOES: Tests whether the attack hits and works out its damage.
# HOW: Runs the tests of the attack's list in turn. With power and a damage rule, the special rule gets its
#      word before and after the damage rule.
# Entry: nothing. Exit: nothing.
.section .text.RunDamageFormula, "ax", @progbits
.globl RunDamageFormula
RunDamageFormula:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0xA0($v1)
    lui $a2, %hi(hitTestLists)
    addiu $a2, $a2, %lo(hitTestLists)
    sll $v0, $v0, 2
    lui $at, %hi(hitTestListStarts)
    addu $at, $at, $v0
    lw $a1, %lo(hitTestListStarts)($at)
    lw $v0, 0xA4($v1)
    ori $v1, $zero, 0x8
    lui $at, %hi(hitTestLists)
    addu $at, $at, $a1
    lbu $a0, %lo(hitTestLists)($at)
    sll $v0, $v0, 2
    lui $at, %hi(damageRuleRoutines)
    addu $at, $at, $v0
    lw $s2, %lo(damageRuleRoutines)($at)
    beq $a0, $v1, .L800AD58C
     addiu $a1, $a1, 0x1
    lui $s3, %hi(hitTestRoutines)
    addiu $s3, $s3, %lo(hitTestRoutines)
    ori $s1, $zero, 0x8
    addu $s0, $a1, $a2
.L800AD564:
    sll $v0, $a0, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    lbu $a0, 0x0($s0)
    nop
    bne $a0, $s1, .L800AD564
     addiu $s0, $s0, 0x1
.L800AD58C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x48($v0)
    nop
    beq $v0, $zero, .L800AD5C8
     nop
    beq $s2, $zero, .L800AD5C8
     nop
    jal AttackSpecialRuleRun
     addu $a0, $zero, $zero
    jalr $s2
     nop
    jal AttackSpecialRuleRun
     ori $a0, $zero, 0x1
.L800AD5C8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800AD5E8 PrepareDamageFormula
# WHAT IT DOES: Prepares the attack's formula.
# HOW: Splits the byte into the way of hitting and the damage rule. A table's bits for the way of hitting can
#      make it no magic, take the second set of damage rules, or make the low half a special rule. The
#      attacker's value for blows or for magic is taken with its bonus.
# Entry: nothing. Exit: nothing.
.section .text.PrepareDamageFormula, "ax", @progbits
.globl PrepareDamageFormula
PrepareDamageFormula:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x40($a0)
    nop
    andi $v0, $v1, 0xF0
    sra $v0, $v0, 4
    sw $v0, 0xA0($a0)
    lw $v0, 0xA0($a0)
    andi $v1, $v1, 0xF
    sw $v1, 0xA4($a0)
    lui $at, %hi(hitRuleFlags)
    addu $at, $at, $v0
    lbu $a1, %lo(hitRuleFlags)($at)
    nop
    andi $v0, $a1, 0x1
    beq $v0, $zero, .L800AD644
     addiu $v1, $zero, -0x5
    lw $v0, 0x6C($a0)
    nop
    and $v0, $v0, $v1
    sw $v0, 0x6C($a0)
.L800AD644:
    andi $v0, $a1, 0x2
    beq $v0, $zero, .L800AD670
     andi $v0, $a1, 0x4
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xA4($v1)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0xA4($v1)
    andi $v0, $a1, 0x4
.L800AD670:
    beq $v0, $zero, .L800AD6A0
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xA4($v1)
    lui $at, %hi(formulaSpecialRules)
    addu $at, $at, $v0
    lbu $a0, %lo(formulaSpecialRules)($at)
    ori $v0, $zero, 0x1
    sw $v0, 0xA4($v1)
    sw $a0, 0xBC($v1)
.L800AD6A0:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x6C($a0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AD6F0
     ori $a2, $zero, 0x1
    lw $a0, 0x0($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87EA)
    addu $at, $at, $v0
    lbu $a1, %lo(D_800F87EA)($at)
    j .L800AD71C
     nop
.L800AD6F0:
    lw $a0, 0x0($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E9)
    addu $at, $at, $v0
    lbu $a1, %lo(D_800F87E9)($at)
    addu $a2, $zero, $zero
.L800AD71C:
    jal ApplyStatBonus
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lw $ra, 0x10($sp)
    sw $v0, 0x4C($v1)
    jr $ra
     addiu $sp, $sp, 0x18
