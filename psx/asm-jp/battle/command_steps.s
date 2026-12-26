# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A73C0 SetupMagicCommand
# WHAT IT DOES: Step: the parameter is the number of a spell.
# HOW: Copies it.
# Entry: nothing. Exit: nothing.
.section .text.SetupMagicCommand, "ax", @progbits
.globl SetupMagicCommand
SetupMagicCommand:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x10($v1)
    jr $ra
     sw $v0, 0x2C($v1)

# @routine battle 800A73D8 SetupSummonCommand
# WHAT IT DOES: Step: the parameter is the number of a summon.
# HOW: The summons begin at spell 56.
# Entry: nothing. Exit: nothing.
.section .text.SetupSummonCommand, "ax", @progbits
.globl SetupSummonCommand
SetupSummonCommand:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x10($v1)
    nop
    addiu $v0, $v0, 0x38
    jr $ra
     sw $v0, 0x2C($v1)

# @routine battle 800A73F8 SetupItemCommand
# WHAT IT DOES: Step: the parameter is an item to use.
# HOW: The item is no longer set aside. The animation depends on whether a party member is a target.
# Entry: nothing. Exit: nothing.
.section .text.SetupItemCommand, "ax", @progbits
.globl SetupItemCommand
SetupItemCommand:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x10($v0)
    lh $a0, 0x0($v0)
    sw $v1, 0x2C($v0)
    lw $v1, 0x10($v0)
    lh $a1, 0x2C($v0)
    jal RemoveReservedItem
     sw $v1, 0x24($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x18($v1)
    nop
    andi $v0, $v0, 0xF
    bne $v0, $zero, .L800A7448
     ori $v0, $zero, 0x20
    ori $v0, $zero, 0x21
.L800A7448:
    lw $ra, 0x10($sp)
    sw $v0, 0x20($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A7458 SetupThrowCommand
# WHAT IT DOES: Step: the parameter is a weapon to throw.
# HOW: Without one a random weapon is taken from the bag; when there is none the action fails. The power is
#      the weapon's and the thrower's strength together.
# Entry: nothing. Exit: nothing.
.section .text.SetupThrowCommand, "ax", @progbits
.globl SetupThrowCommand
SetupThrowCommand:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x10($v0)
    ori $s0, $zero, 0xFFFF
    bne $v0, $s0, .L800A7494
     nop
    jal PickRandomSpareWeapon
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    andi $v0, $v0, 0xFFFF
    sw $v0, 0x10($v1)
.L800A7494:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x10($v1)
    nop
    beq $a0, $s0, .L800A7548
     addiu $v0, $zero, -0x1
    lw $v0, 0x10($v1)
    sw $a0, 0x2C($v1)
    lh $a0, 0x0($v1)
    sw $v0, 0x98($v1)
    lw $v0, 0x10($v1)
    lh $a1, 0x2C($v1)
    addiu $v0, $v0, -0x80
    jal RemoveReservedItem
     sw $v0, 0x24($v1)
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x24($a1)
    ori $v0, $zero, 0x10
    sw $v0, 0x48($a1)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $a0, $a0, $v1
    lw $v1, 0x0($a1)
    sll $a0, $a0, 2
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8007370C)
    addu $at, $at, $a0
    lbu $v1, %lo(D_8007370C)($at)
    lui $at, %hi(D_8009CE9E)
    addu $at, $at, $v0
    lbu $v0, %lo(D_8009CE9E)($at)
    nop
    addu $v1, $v1, $v0
    sw $v1, 0xD8($a1)
    lui $at, %hi(D_8007372F)
    addu $at, $at, $a0
    lbu $v0, %lo(D_8007372F)($at)
    j .L800A754C
     sw $v0, 0x68($a1)
.L800A7548:
    sw $v0, 0x20($v1)
.L800A754C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A7560 SetupCoinCommand
# WHAT IT DOES: Step: the parameter is an amount of gil to throw, in tens.
# HOW: Without an amount it is the largest HP among the enemies, at most 10000, for each of them. It is never
#      more than the party has, or than 600000. A repeat costs nothing.
# Entry: nothing. Exit: nothing; the gil is paid.
.section .text.SetupCoinCommand, "ax", @progbits
.globl SetupCoinCommand
SetupCoinCommand:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x10($v0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 1
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L800A7614
     lui $v0, 0x9
    addu $v1, $zero, $zero
    addu $a3, $zero, $zero
    ori $a1, $zero, 0x4
    lui $v0, %hi(targetable_actors)
    lhu $v0, %lo(targetable_actors)($v0)
    ori $a2, $zero, 0x1A0
    andi $t0, $v0, 0x3F0
.L800A75A8:
    srav $v0, $t0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A75DC
     nop
    lui $at, %hi(D_800F8808)
    addu $at, $at, $a2
    lw $a0, %lo(D_800F8808)($at)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800A75D8
     nop
    addu $v1, $a0, $zero
.L800A75D8:
    addiu $a3, $a3, 0x1
.L800A75DC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800A75A8
     addiu $a2, $a2, 0x68
    slti $v0, $v1, 0x2711
    bne $v0, $zero, .L800A7600
     mult $v1, $a3
    ori $v1, $zero, 0x2710
    mult $v1, $a3
.L800A7600:
    mflo $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 1
    lui $v0, 0x9
.L800A7614:
    ori $v0, $v0, 0x27C0
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A762C
     nop
    lui $a0, 0x9
    ori $a0, $a0, 0x27C0
.L800A762C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x90($v0)
    lui $v1, 0x40
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A7678
     lui $v0, 0x6666
    lui $a1, %hi(party_gil)
    addiu $a1, $a1, %lo(party_gil)
    lw $v1, 0x0($a1)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800A7670
     subu $v0, $v1, $a0
    addu $a0, $v1, $zero
    subu $v0, $v1, $a0
.L800A7670:
    sw $v0, 0x0($a1)
    lui $v0, 0x6666
.L800A7678:
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    sra $a0, $a0, 31
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    mfhi $t1
    sra $v1, $t1, 2
    subu $v1, $v1, $a0
    sw $v1, 0x10($v0)
    lw $a0, 0x10($v0)
    sw $v1, 0x48($v0)
    jr $ra
     sw $a0, 0x98($v0)

# @routine battle 800A76AC SetupEnemySkillCommand
# WHAT IT DOES: Step: the parameter is the number of an enemy skill.
# HOW: The enemy skills begin at spell 72.
# Entry: nothing. Exit: nothing.
.section .text.SetupEnemySkillCommand, "ax", @progbits
.globl SetupEnemySkillCommand
SetupEnemySkillCommand:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x10($v1)
    nop
    addiu $v0, $v0, 0x48
    jr $ra
     sw $v0, 0x2C($v1)

# @routine battle 800A76CC SetupRowChangeCommand
# WHAT IT DOES: Step: the unit changes its row.
# HOW: Turns the bit of its row over, if it may; the animation goes forward or back.
# Entry: nothing. Exit: nothing.
.section .text.SetupRowChangeCommand, "ax", @progbits
.globl SetupRowChangeCommand
SetupRowChangeCommand:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $zero, -0x1
    sw $ra, 0x10($sp)
    jal IsFrontOrBackAttack
     sw $v0, 0x20($v1)
    beq $v0, $zero, .L800A7774
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x0($a0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F87E0)($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A7738
     ori $v1, $zero, 0x4
    ori $v1, $zero, 0x3
.L800A7738:
    lw $v0, 0x0($a0)
    sw $v1, 0x20($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F87E0)($at)
    nop
    xori $v0, $v0, 0x40
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F87E0)($at)
.L800A7774:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A7784 SetupDefendCommand
# WHAT IT DOES: Step: nothing.
# HOW: An empty routine that fills a place in the table.
# Entry: nothing. Exit: nothing.
.section .text.SetupDefendCommand, "ax", @progbits
.globl SetupDefendCommand
SetupDefendCommand:
    jr $ra
     nop

# @routine battle 800A778C SetupLimitCommand
# WHAT IT DOES: Step: the parameter is the number of a limit.
# HOW: The limits begin at 128. The bar is emptied and the use is counted. Only for a party member.
# Entry: nothing. Exit: nothing.
.section .text.SetupLimitCommand, "ax", @progbits
.globl SetupLimitCommand
SetupLimitCommand:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a1, 0x0($a0)
    nop
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800A77C0
     nop
    jal BattleErrorSet
     ori $a0, $zero, 0x25
    j .L800A783C
     nop
.L800A77C0:
    lw $v1, 0x10($a0)
    nop
    slti $v0, $v1, 0x60
    beq $v0, $zero, .L800A783C
     sw $v1, 0x2C($a0)
    addiu $v0, $v1, 0x80
    sw $v0, 0x2C($a0)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F6260)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F6260)($at)
    lui $at, %hi(D_800F6264)
    addu $at, $at, $v0
    sh $zero, %lo(D_800F6264)($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(D_800F6260)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F6260)($at)
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800A783C
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x11
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A783C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A784C SetupSceneAttackCommand
# WHAT IT DOES: Step: the parameter is the place of an enemy's attack in the scene's list.
# HOW: Looks up its number. For command 32 a number below 256 is a spell, and the action is then carried out
#      as the command the spell belongs to.
# Entry: nothing. Exit: nothing.
.section .text.SetupSceneAttackCommand, "ax", @progbits
.globl SetupSceneAttackCommand
SetupSceneAttackCommand:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x10($v1)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(D_800F68E8)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F68E8)($at)
    nop
    sw $v0, 0x2C($v1)
    lw $v1, 0xC($v1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L800A7934
     addiu $sp, $sp, -0x18
    lui $a1, %hi(D_800A0290)
    addiu $a1, $a1, %lo(D_800A0290)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lh $a0, 0x8($a1)
    swl $v0, 0x3($sp)
    swr $v0, 0x0($sp)
    swl $v1, 0x7($sp)
    swr $v1, 0x4($sp)
    sh $a0, 0x8($sp)
    lui $a1, %hi(D_800A029C)
    addiu $a1, $a1, %lo(D_800A029C)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    nop
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    addu $a2, $zero, $zero
    addu $v1, $sp, $zero
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $a1, $sp, 0x10
    lw $a3, 0x2C($a0)
.L800A78EC:
    lhu $v0, 0x2($v1)
    nop
    slt $v0, $a3, $v0
    beq $v0, $zero, .L800A7924
     addiu $a2, $a2, 0x1
    lbu $v0, 0x0($a1)
    nop
    sw $v0, 0x28($a0)
    lhu $v1, 0x0($v1)
    lw $v0, 0x2C($a0)
    nop
    subu $v0, $v0, $v1
    j .L800A7934
     sw $v0, 0x98($a0)
.L800A7924:
    addiu $v1, $v1, 0x2
    sltiu $v0, $a2, 0x4
    bne $v0, $zero, .L800A78EC
     addiu $a1, $a1, 0x1
.L800A7934:
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A7940 SetupManipulateCommand
# WHAT IT DOES: Step: the action puts its target under control.
# HOW: Sets the status it gives and the number of its text.
# Entry: nothing. Exit: nothing.
.section .text.SetupManipulateCommand, "ax", @progbits
.globl SetupManipulateCommand
SetupManipulateCommand:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $v1, 0x40
    sw $v1, 0x80($v0)
    ori $v1, $zero, 0x59
    jr $ra
     sw $v1, 0xE4($v0)

# @routine battle 800A795C ShowScriptMessage
# WHAT IT DOES: Step: shows the parameter as a text.
# HOW: Passes it on.
# Entry: nothing. Exit: nothing.
.section .text.ShowScriptMessage, "ax", @progbits
.globl ShowScriptMessage
ShowScriptMessage:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a0, 0x10($v0)
    jal ShowBattleText
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A79A8 TargetOnlySelf
# WHAT IT DOES: Step: the unit is its own target.
# HOW: Leaves no choice of targets.
# Entry: nothing. Exit: nothing.
.section .text.TargetOnlySelf, "ax", @progbits
.globl TargetOnlySelf
TargetOnlySelf:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x0($v0)
    ori $v1, $zero, 0x1
    sw $zero, 0x50($v0)
    sllv $v1, $v1, $a0
    jr $ra
     sw $v1, 0x18($v0)

# @routine battle 800A79CC LoadAttackRecord
# WHAT IT DOES: Step: fills the work record from the attack's own record.
# HOW: The record is one of the scene's, a spell, or one of the member's limits, whose animation follows
#      from its place among the limits learned. A line of the spell list pays a use. An enemy has its own
#      animation and camera for each attack. An action that answers another, or a repeat, costs no MP.
#      Spell 54 cast as magic takes the actor's own frog song status off.
# Entry: nothing. Exit: nothing; an attack that is not found gives an error.
.section .text.LoadAttackRecord, "ax", @progbits
.globl LoadAttackRecord
LoadAttackRecord:
    addiu $sp, $sp, -0x40
    sw $fp, 0x38($sp)
    ori $fp, $zero, 0xFFFF
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    addiu $a2, $zero, -0x1
    sw $ra, 0x3C($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sw $zero, 0x10($sp)
    lw $v1, 0x28($a1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L800A7A54
     sw $a2, 0x38($a1)
    lw $a0, 0x2C($a1)
    jal FindSceneAttackIndex
     nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $a0, %hi(D_800F6568)
    addiu $a0, $a0, %lo(D_800F6568)
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    addu $s4, $v1, $a0
    j .L800A7B74
     sw $v0, 0x98($a1)
.L800A7A54:
    lw $a0, 0x2C($a1)
    nop
    slti $v0, $a0, 0x80
    beq $v0, $zero, .L800A7AB4
     sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(attackRecords)
    addiu $v1, $v1, %lo(attackRecords)
    addu $s4, $v0, $v1
    slti $v0, $a0, 0x60
    bne $v0, $zero, .L800A7B74
     ori $v0, $zero, 0xFF
    lui $at, %hi(D_800A0240)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800A0240)($at)
    nop
    beq $v1, $v0, .L800A7AA4
     nop
    sw $v1, 0x20($a1)
.L800A7AA4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    j .L800A7B74
     sw $a2, 0x14($v0)
.L800A7AB4:
    lw $a0, 0x0($a1)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800A7B74
     sll $v1, $a0, 4
    lui $at, %hi(shown_actors)
    addu $at, $at, $v1
    lb $s6, %lo(shown_actors)($at)
    addu $a1, $zero, $zero
    ori $s7, $zero, 0x7F
    ori $s3, $zero, 0x8
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $v0, %hi(member_limits)
    addiu $v0, $v0, %lo(member_limits)
    addu $s5, $v1, $v0
    addu $a0, $s5, $zero
.L800A7AF8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lbu $s2, 0x0($a0)
    lw $v1, 0x2C($v0)
    addiu $v0, $s2, 0x80
    bne $v0, $v1, .L800A7B64
     addiu $a1, $a1, 0x1
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    addu $a0, $s6, $zero
.L800A7B20:
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    beq $v0, $s7, .L800A7B3C
     nop
    beq $v0, $s2, .L800A7B4C
     nop
    addiu $s1, $s1, 0x1
.L800A7B3C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800A7B20
     addu $a0, $s6, $zero
.L800A7B4C:
    addu $s4, $s5, $s3
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $s1, 0x3C
    j .L800A7B74
     sw $v0, 0x20($v1)
.L800A7B64:
    addiu $s3, $s3, 0x1C
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A7AF8
     addiu $a0, $a0, 0x1
.L800A7B74:
    beq $s4, $zero, .L800A7E2C
     ori $v0, $zero, 0x2
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0xC($a0)
    nop
    bne $v1, $v0, .L800A7BB8
     ori $v0, $zero, 0x36
    lw $v1, 0x2C($a0)
    nop
    bne $v1, $v0, .L800A7BB8
     nop
    ori $t0, $zero, 0x1
    sw $t0, 0x10($sp)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
.L800A7BB8:
    nop
    lw $a1, 0x14($a0)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800A7DA0
     lui $v1, 0x40
    lw $v0, 0x90($a0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A7DA0
     nop
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009CFA4)
    addiu $v1, $v1, %lo(D_8009CFA4)
    addu $v0, $v0, $v1
    sll $v1, $a1, 3
    addu $s0, $v0, $v1
    lbu $v0, 0x1($s0)
    nop
    sw $v0, 0x38($a0)
    lbu $v1, 0x4($s0)
    nop
    beq $v1, $zero, .L800A7C64
     nop
    lbu $v0, 0x3($s0)
    nop
    beq $v0, $zero, .L800A7C64
     addiu $v0, $v1, -0x1
    lbu $a0, 0x3($s0)
    jal SetAttackSupportEffect
     sb $v0, 0x4($s0)
    ori $a0, $zero, 0x2
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x15
    lw $a1, 0x0($v0)
    jal QueueBattleEvent
     ori $a3, $zero, 0x6
    j .L800A7D5C
     nop
.L800A7C64:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x28($a1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A7CD0
     nop
    lbu $a0, 0x2($s0)
    nop
    andi $v1, $a0, 0xFF
    beq $v1, $zero, .L800A7CC4
     ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A7D5C
     addiu $v0, $a0, -0x1
    ori $a0, $zero, 0x2
    sb $v0, 0x2($s0)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x15
    lw $a1, 0x0($v0)
    jal QueueBattleEvent
     ori $a3, $zero, 0x4
    j .L800A7D5C
     nop
.L800A7CC4:
    ori $v0, $zero, 0x79
    j .L800A7D5C
     sw $v0, 0xDC($a1)
.L800A7CD0:
    lw $a2, 0x90($a1)
    nop
    andi $v0, $a2, 0x200
    beq $v0, $zero, .L800A7D5C
     nop
    lbu $a0, 0x2($s0)
    nop
    andi $v1, $a0, 0xFF
    beq $v1, $zero, .L800A7D40
     ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A7D5C
     addiu $v0, $a0, -0x1
    ori $a0, $zero, 0x2
    sb $v0, 0x2($s0)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x15
    lw $a1, 0x0($v0)
    jal QueueBattleEvent
     ori $a3, $zero, 0x2
    j .L800A7D5C
     nop
.L800A7D28:
    lbu $v0, 0x38($v0)
    nop
    sw $v0, 0x20($a2)
    lhu $fp, 0x68($a0)
    j .L800A7E24
     ori $v0, $zero, 0x10
.L800A7D40:
    lbu $v0, 0xC($s4)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A7D5C
     lui $v0, 0x10
    or $v0, $a2, $v0
    sw $v0, 0x90($a1)
.L800A7D5C:
    lui $v0, %hi(D_800F6D28)
    lbu $v0, %lo(D_800F6D28)($v0)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A7DA0
     lui $v1, 0x40
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x90($a0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800A7DA0
     nop
    lbu $v0, 0x7($s0)
    nop
    sw $v0, 0xF0($a0)
.L800A7DA0:
    lw $t0, 0x10($sp)
    nop
    bne $t0, $zero, .L800A7E3C
     ori $v0, $zero, 0x34
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800A7E54
     addu $a1, $zero, $zero
    addu $a2, $v1, $zero
    lw $v0, 0x8($a2)
    lw $a3, 0x2C($a2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(D_800F6340)
    addiu $v0, $v0, %lo(D_800F6340)
    addu $v1, $v1, $v0
    addu $a0, $v1, $zero
.L800A7E00:
    lhu $v0, 0x48($a0)
    nop
    beq $a3, $v0, .L800A7D28
     addu $v0, $v1, $a1
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L800A7E00
     addiu $a0, $a0, 0x2
    ori $v0, $zero, 0x10
.L800A7E24:
    bne $a1, $v0, .L800A7E4C
     nop
.L800A7E2C:
    jal BattleErrorSet
     ori $a0, $zero, 0x20
    j .L800A80A8
     nop
.L800A7E3C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x20($v1)
.L800A7E4C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800A7E54:
    nop
    lw $v0, 0x38($v1)
    nop
    bgez $v0, .L800A7E74
     nop
    lhu $v0, 0x4($s4)
    nop
    sw $v0, 0x38($v1)
.L800A7E74:
    lui $v1, %hi(D_800F6D28)
    lbu $v1, %lo(D_800F6D28)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A7EA8
     lui $v1, 0x40
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x90($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A7EB8
     nop
.L800A7EA8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $zero, 0x38($v0)
.L800A7EB8:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lbu $v0, 0x0($s4)
    nop
    sw $v0, 0x3C($a0)
    lbu $v0, 0xE($s4)
    nop
    sw $v0, 0x40($a0)
    lhu $v1, 0x18($s4)
    nop
    xori $v0, $v1, 0xFFFF
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v1, $v1, $v0
    sw $v1, 0x44($a0)
    lbu $v0, 0xF($s4)
    nop
    sw $v0, 0x48($a0)
    lbu $v0, 0x2($s4)
    nop
    sw $v0, 0xCC($a0)
    lbu $a0, 0xC($s4)
    jal SetTargetFlagsOnce
     ori $s0, $zero, 0xFFFF
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x28($a0)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L800A7F50
     nop
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    srl $v0, $v0, 2
    andi $v0, $v0, 0x2
    addu $v0, $v0, $s4
    lhu $fp, 0x8($v0)
.L800A7F50:
    nop
    bne $fp, $s0, .L800A7F74
     nop
    lhu $v0, 0x8($s4)
    nop
    sw $v0, 0x60($a0)
    lhu $v0, 0xA($s4)
    j .L800A7F7C
     sw $v0, 0x64($a0)
.L800A7F74:
    sw $fp, 0x60($a0)
    sw $fp, 0x64($a0)
.L800A7F7C:
    lbu $v1, 0x1($s4)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A7F9C
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $v1, 0x68($v0)
.L800A7F9C:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lbu $v0, 0xD($s4)
    nop
    sw $v0, 0x24($a0)
    lhu $v0, 0x1A($s4)
    nop
    sw $v0, 0x6C($a0)
    lh $v0, 0x6($s4)
    nop
    sw $v0, 0x54($a0)
    lh $v0, 0x6($s4)
    nop
    sw $v0, 0x58($a0)
    lw $v0, 0x6C($a0)
    lh $v1, 0x6($s4)
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800A8030
     sw $v1, 0x5C($a0)
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x400
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A8030
     nop
    lw $v0, 0x3C($a0)
    nop
    sra $v0, $v0, 1
    sw $v0, 0x3C($a0)
.L800A8030:
    lbu $a0, 0x11($s4)
    lw $a1, 0x14($s4)
    jal SetAttackStatuses
     nop
    lw $t0, 0x10($sp)
    nop
    beq $t0, $zero, .L800A8098
     lui $a0, 0xFFDF
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v1, %lo(actorValues)($at)
    ori $a0, $a0, 0xFFFF
    and $v1, $v1, $a0
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    sw $v1, %lo(actorValues)($at)
.L800A8098:
    lbu $a0, 0x12($s4)
    lbu $a1, 0x13($s4)
    jal SetSpecialRule
     nop
.L800A80A8:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800A80DC LoadItemRecord
# WHAT IT DOES: Step: fills the work record from the item's record.
# HOW: An item always hits. Its element is set only when it has one.
# Entry: nothing. Exit: nothing.
.section .text.LoadItemRecord, "ax", @progbits
.globl LoadItemRecord
LoadItemRecord:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x2C($a0)
    ori $v0, $zero, 0xFF
    sw $v0, 0x3C($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(itemRecords)
    addiu $v1, $v1, %lo(itemRecords)
    addu $s0, $v0, $v1
    lbu $v0, 0xE($s0)
    nop
    sw $v0, 0x40($a0)
    lbu $v0, 0xF($s0)
    nop
    sw $v0, 0x48($a0)
    lhu $v1, 0x18($s0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800A8140
     nop
    sw $v1, 0x44($a0)
.L800A8140:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lhu $v0, 0x8($s0)
    nop
    sw $v0, 0x60($v1)
    lhu $v0, 0x8($s0)
    nop
    sw $v0, 0x64($v1)
    lbu $v0, 0xD($s0)
    nop
    sw $v0, 0x24($v1)
    lhu $v0, 0x1A($s0)
    nop
    sw $v0, 0x6C($v1)
    lbu $a0, 0xC($s0)
    jal SetTargetFlagsOnce
     nop
    lbu $a0, 0x11($s0)
    lw $a1, 0x14($s0)
    jal SetAttackStatuses
     nop
    lbu $a0, 0x12($s0)
    lbu $a1, 0x13($s0)
    jal SetSpecialRule
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A81B8 LoadWeaponRecord
# WHAT IT DOES: Step: fills the work record from the weapon in the actor's hand.
# HOW: The elements of its materia are added. In the dark it hits half as often. A frog has its own sounds
#      and no impact, and at 7777 HP the blow has no element and changes no status.
# Entry: nothing. Exit: nothing.
.section .text.LoadWeaponRecord, "ax", @progbits
.globl LoadWeaponRecord
LoadWeaponRecord:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($a0)
    ori $v0, $zero, 0x10
    sw $v0, 0x48($a0)
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A8318
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_800F62F8)
    addiu $v1, $v1, %lo(D_800F62F8)
    addu $s0, $v0, $v1
    lbu $v0, 0x1($s0)
    nop
    sw $v0, 0x24($a0)
    lbu $v0, 0x2($s0)
    nop
    sw $v0, 0x40($a0)
    lbu $v0, 0x3($s0)
    nop
    sw $v0, 0x3C($a0)
    lbu $v0, 0x4($s0)
    nop
    sw $v0, 0x68($a0)
    lhu $v0, 0xE($s0)
    nop
    sw $v0, 0x44($a0)
    lw $a1, 0x14($s0)
    jal SetAttackStatuses
     ori $a0, $zero, 0x5
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x60($v1)
    ori $a0, $zero, 0xFFFF
    bne $v0, $a0, .L800A8270
     nop
    lhu $v0, 0x10($s0)
    nop
    sw $v0, 0x60($v1)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800A8270:
    nop
    lw $v0, 0x64($v1)
    nop
    bne $v0, $a0, .L800A8290
     nop
    lhu $v0, 0x10($s0)
    nop
    sw $v0, 0x64($v1)
.L800A8290:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lhu $v0, 0x12($s0)
    nop
    sw $v0, 0x6C($v1)
    lbu $a0, 0x0($s0)
    jal SetTargetFlagsOnce
     nop
    addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800A82C0:
    lh $v0, 0x8($a0)
    addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x1
    sw $v0, 0x54($v1)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A82C0
     addiu $v1, $v1, 0x4
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(member_properties)
    addu $at, $at, $v0
    lhu $v1, %lo(member_properties)($at)
    lw $v0, 0x44($a0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0x44($a0)
.L800A8318:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x400
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A8374
     nop
    lw $v0, 0x3C($a0)
    nop
    sra $v0, $v0, 1
    sw $v0, 0x3C($a0)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
.L800A8374:
    nop
    lw $v0, 0x0($a0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A83C8
     ori $v0, $zero, 0x16B
    sw $v0, 0x54($a0)
    ori $v0, $zero, 0x16C
    sw $v0, 0x58($a0)
    ori $v0, $zero, 0x5
    sw $v0, 0x5C($a0)
    sw $zero, 0x68($a0)
.L800A83C8:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FF0)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F5FF0)($at)
    ori $v0, $zero, 0x1E61
    bne $v1, $v0, .L800A8410
     nop
    sw $zero, 0x44($a0)
    sw $zero, 0x80($a0)
    sw $zero, 0x84($a0)
    sw $zero, 0x88($a0)
.L800A8410:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A8424 QueueAttackerAnimation
# WHAT IT DOES: Step: the actor plays its animation without a hit on anyone.
# HOW: Adds a step with one hit on the actor itself, which changes nothing.
# Entry: nothing. Exit: nothing.
.section .text.QueueAttackerAnimation, "ax", @progbits
.globl QueueAttackerAnimation
QueueAttackerAnimation:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x20($v0)
    nop
    bltz $v0, .L800A8518
     nop
    jal NewAnimRecord
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x0($v1)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x1C($v1)
    nop
    sb $v1, 0x1($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x20($v1)
    nop
    sb $v1, 0x5($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x28($v1)
    nop
    sb $v1, 0x3($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x24($v1)
    nop
    sb $v1, 0x2($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x60($v1)
    sb $zero, 0x4($v0)
    jal NewTargetResult
     sh $v1, 0x8($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x0($v1)
    nop
    sb $v1, 0x0($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0x0($v1)
    sb $zero, 0x2($v0)
    sh $zero, 0x4($v0)
    jal EndTargetResults
     sb $v1, 0x1($v0)
.L800A8518:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A8528 SetupQuadCut
# WHAT IT DOES: Step: the action strikes four times.
# HOW: Sets the number of blows.
# Entry: nothing. Exit: nothing.
.section .text.SetupQuadCut, "ax", @progbits
.globl SetupQuadCut
SetupQuadCut:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x4
    jr $ra
     sw $v0, 0xB4($v1)

# @routine battle 800A853C RunScriptsOfTargets
# WHAT IT DOES: Step: runs the targets' own scripts for the event the parameter names.
# HOW: One after the other, for each bit.
# Entry: nothing. Exit: nothing.
.section .text.RunScriptsOfTargets, "ax", @progbits
.globl RunScriptsOfTargets
RunScriptsOfTargets:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x14($sp)
.L800A854C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x18($v1)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A857C
     addu $a0, $s0, $zero
    lw $a1, 0x10($v1)
    jal RunActorAiScript
     addu $a2, $zero, $zero
.L800A857C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A854C
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A85A0 SetupDoubleCut
# WHAT IT DOES: Step: the action strikes twice.
# HOW: Sets the number of blows.
# Entry: nothing. Exit: nothing.
.section .text.SetupDoubleCut, "ax", @progbits
.globl SetupDoubleCut
SetupDoubleCut:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x2
    jr $ra
     sw $v0, 0xB4($v1)

# @routine battle 800A85B4 SetupPoisonTick
# WHAT IT DOES: Step: prepares the bite of poison.
# HOW: It has the poison element and power 1, and no choice of targets. It fails for a unit that cannot act.
# Entry: nothing. Exit: nothing.
.section .text.SetupPoisonTick, "ax", @progbits
.globl SetupPoisonTick
SetupPoisonTick:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    ori $v0, $zero, 0x10
    sw $v0, 0x44($a0)
    ori $v0, $zero, 0x1
    sw $v0, 0x48($a0)
    sw $zero, 0x50($a0)
    lui $v0, %hi(D_80163B56)
    lhu $v0, %lo(D_80163B56)($v0)
    lw $v1, 0x0($a0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A85F4
     addiu $v0, $zero, -0x1
    sw $v0, 0x20($a0)
.L800A85F4:
    jr $ra
     nop

# @routine battle 800A85FC SetupRandomTargetAct
# WHAT IT DOES: Step: another unit makes the attack in place of the actor.
# HOW: A party member cannot do it. Else one unit is chosen from the targets, becomes the actor and attacks.
# Entry: nothing. Exit: nothing.
.section .text.SetupRandomTargetAct, "ax", @progbits
.globl SetupRandomTargetAct
SetupRandomTargetAct:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A865C
     addiu $v0, $zero, -0x1
    lhu $a0, 0x18($v1)
    ori $v0, $zero, 0x1
    sw $v0, 0xC($v1)
    jal PickRandomMaskBit
     sw $zero, 0x50($v1)
    andi $a0, $v0, 0xFFFF
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    jal GetHighestBit
     sw $a0, 0x18($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x0($v1)
    ori $v0, $zero, 0x2F
.L800A865C:
    lw $ra, 0x10($sp)
    sw $v0, 0x20($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A866C ShowSenseResults
# WHAT IT DOES: Step: shows what is known of each target: name and level, HP and MP, its weak elements.
# HOW: Units with 30000 HP or more are left out; when none remains one text says so. Units of a kind that
#      is already in the list get no elements. The more texts there are the shorter each one stays, but never
#      below 4 frames. The time's second value 727 marks the first text of a unit.
# Entry: nothing. Exit: nothing.
.section .text.ShowSenseResults, "ax", @progbits
.globl ShowSenseResults
ShowSenseResults:
    addiu $sp, $sp, -0x90
    ori $t0, $zero, 0x20
    sw $s6, 0x80($sp)
    addu $s6, $zero, $zero
    addu $a3, $zero, $zero
    addiu $a0, $zero, -0x1
    sw $s3, 0x74($sp)
    ori $s3, $zero, 0x2
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $v1, $sp, 0x18
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sw $t0, 0x50($sp)
    lw $fp, 0x18($v0)
.L800A86C0:
    sw $a0, 0x28($v1)
    addiu $s3, $s3, -0x1
    bgez $s3, .L800A86C0
     addiu $v1, $v1, -0x4
    addu $s3, $zero, $zero
    ori $a0, $zero, 0x1
    addu $v1, $zero, $zero
.L800A86DC:
    srav $v0, $fp, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A8710
     nop
    lui $at, %hi(D_800F880C)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F880C)($at)
    nop
    sltiu $v0, $v0, 0x7530
    bne $v0, $zero, .L800A8710
     sllv $v0, $a0, $s3
    nor $v0, $zero, $v0
    and $fp, $fp, $v0
.L800A8710:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L800A86DC
     addiu $v1, $v1, 0x68
    bne $fp, $zero, .L800A874C
     addu $s3, $zero, $zero
    ori $a1, $zero, 0x76
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lw $a2, 0x50($sp)
    lw $a0, 0x0($v0)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x48
    j .L800A8A38
     nop
.L800A874C:
    addiu $s7, $sp, 0x10
    addu $s4, $s7, $zero
    addu $s5, $zero, $zero
.L800A8758:
    srav $v0, $fp, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A8828
     sw $zero, 0x0($s4)
    lui $at, %hi(D_800F8800)
    addu $at, $at, $s5
    lhu $a0, %lo(D_800F8800)($at)
    addu $s0, $zero, $zero
    addu $v1, $s7, $zero
.L800A877C:
    lw $v0, 0x28($v1)
    nop
    beq $a0, $v0, .L800A87A0
     ori $v0, $zero, 0x3
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A877C
     addiu $v1, $v1, 0x4
    ori $v0, $zero, 0x3
.L800A87A0:
    bne $s0, $v0, .L800A8824
     addu $v1, $s7, $zero
    addu $s0, $zero, $zero
.L800A87AC:
    lw $v0, 0x28($v1)
    addiu $t0, $zero, -0x1
    bne $v0, $t0, .L800A87C4
     addiu $s0, $s0, 0x1
    j .L800A87D0
     sw $a0, 0x28($v1)
.L800A87C4:
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A87AC
     addiu $v1, $v1, 0x4
.L800A87D0:
    addu $s0, $zero, $zero
    addu $s2, $s4, $zero
    addu $a0, $s3, $zero
.L800A87DC:
    ori $t0, $zero, 0x1
    sllv $s1, $t0, $s0
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal GetElementReaction
     sw $a3, 0x60($sp)
    slti $v0, $v0, 0x3
    lw $a3, 0x60($sp)
    beq $v0, $zero, .L800A8814
     nop
    lw $v0, 0x0($s2)
    addiu $s6, $s6, 0x1
    or $v0, $v0, $s1
    sw $v0, 0x0($s2)
.L800A8814:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L800A87DC
     addu $a0, $s3, $zero
.L800A8824:
    addiu $a3, $a3, 0x1
.L800A8828:
    addiu $s4, $s4, 0x4
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L800A8758
     addiu $s5, $s5, 0x68
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L800A884C
     ori $s2, $zero, 0x3C
    ori $s2, $zero, 0x5A
.L800A884C:
    sll $v0, $a3, 1
    addu $v0, $v0, $s6
    beq $v0, $zero, .L800A8888
     nop
    div $zero, $s2, $v0
    bne $v0, $zero, .L800A886C
     nop
    break 7
.L800A886C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A8884
     lui $at, 0x8000
    bne $s2, $at, .L800A8884
     nop
    break 6
.L800A8884:
    mflo $s2
.L800A8888:
    nop
    slti $v0, $s2, 0x4
    beq $v0, $zero, .L800A889C
     addu $s3, $zero, $zero
    ori $s2, $zero, 0x4
.L800A889C:
    addiu $t0, $sp, 0x48
    sw $t0, 0x58($sp)
    addiu $s7, $sp, 0x10
    lui $s5, %hi(D_800F8806)
    addiu $s5, $s5, %lo(D_800F8806)
    addu $s1, $zero, $zero
    addu $s6, $zero, $zero
.L800A88B8:
    srav $v0, $fp, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A8A1C
     ori $a0, $zero, 0x2
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x16
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    ori $v0, $zero, 0xFFFF
    sh $s3, 0x48($sp)
    sh $v0, 0x4A($sp)
    lui $at, %hi(D_800F5FC3)
    addu $at, $at, $s6
    lbu $a0, %lo(D_800F5FC3)($at)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800A8904
     nop
    sh $a0, 0x4A($sp)
.L800A8904:
    lui $at, %hi(D_800F87E5)
    addu $at, $at, $s1
    lbu $v0, %lo(D_800F87E5)($at)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lw $a2, 0x50($sp)
    lw $a3, 0x58($sp)
    sh $v0, 0x4C($sp)
    lw $a0, 0x0($v1)
    jal ShowBattleTextWithValues
     ori $a1, $zero, 0x74
    addu $a0, $s2, $zero
    jal SetLastAnimRecordAction
     ori $a1, $zero, 0x2D7
    lui $at, %hi(D_800F8808)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F8808)($at)
    nop
    sh $v0, 0x48($sp)
    lui $at, %hi(D_800F880C)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F880C)($at)
    nop
    sh $v0, 0x4A($sp)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $s1
    lhu $v0, %lo(D_800F8804)($at)
    nop
    sh $v0, 0x4C($sp)
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x4E($sp)
    lhu $v0, 0x0($s5)
    nop
    beq $v0, $zero, .L800A8998
     ori $a1, $zero, 0x72
    ori $a1, $zero, 0x75
.L800A8998:
    ori $a2, $zero, 0x1
    addu $s0, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lw $a3, 0x58($sp)
    lw $a0, 0x0($v0)
    jal ShowBattleTextWithValues
     addu $s4, $s7, $zero
    addu $a0, $s2, $zero
    jal SetLastAnimRecordAction
     addu $a1, $zero, $zero
.L800A89C4:
    lw $v0, 0x0($s4)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A8A08
     ori $a2, $zero, 0x1
    ori $a1, $zero, 0x6D
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $s0, 0x5D
    sh $v0, 0x48($sp)
    lw $a0, 0x0($v1)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x48
    addu $a0, $s2, $zero
    jal SetLastAnimRecordAction
     addu $a1, $zero, $zero
.L800A8A08:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L800A89C4
     ori $t0, $zero, 0x1
    sw $t0, 0x50($sp)
.L800A8A1C:
    addiu $s7, $s7, 0x4
    addiu $s5, $s5, 0x68
    addiu $s1, $s1, 0x68
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L800A88B8
     addiu $s6, $s6, 0x44
.L800A8A38:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine battle 800A8A6C QueueMimickedCommands
# WHAT IT DOES: Step: does again what the party did last.
# HOW: Each of the last two commands is queued for the actor with the mark of a repeat, and its link is kept
#      for it. A mime is not repeated, and a limit only when the character has learned it. When nothing is
#      left a text says why.
# Entry: nothing. Exit: nothing.
.section .text.QueueMimickedCommands, "ax", @progbits
.globl QueueMimickedCommands
QueueMimickedCommands:
    addiu $sp, $sp, -0x60
    sw $fp, 0x58($sp)
    addu $fp, $zero, $zero
    addiu $t0, $zero, -0x1
    sw $t0, 0x28($sp)
    ori $t0, $zero, 0x3
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $v1, %hi(D_800F6274)
    addiu $v1, $v1, %lo(D_800F6274)
    sw $s7, 0x54($sp)
    addiu $s7, $v1, 0x1F62
    sw $ra, 0x5C($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $t0, 0x30($sp)
    lw $s5, 0x0($v0)
    addu $s3, $zero, $zero
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    sll $v0, $v0, 2
    addu $s4, $v0, $v1
    sll $v0, $s5, 4
    sh $s5, 0x18($sp)
    lui $at, %hi(shown_actors)
    addu $at, $at, $v0
    lb $v0, %lo(shown_actors)($at)
    nop
    sw $v0, 0x20($sp)
.L800A8AFC:
    ori $v0, $zero, 0xFFFF
    sh $v0, 0x0($s4)
    lui $at, %hi(D_800F6F82)
    addu $at, $at, $s3
    lb $v1, %lo(D_800F6F82)($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A8BF0
     nop
    lui $at, %hi(D_800F6F83)
    addu $at, $at, $s3
    lbu $v0, %lo(D_800F6F83)($at)
    lui $at, %hi(D_800F6F84)
    addu $at, $at, $s3
    lh $s1, %lo(D_800F6F84)($at)
    lui $at, %hi(D_800F6F86)
    addu $at, $at, $s3
    lhu $s6, %lo(D_800F6F86)($at)
    andi $s2, $v0, 0x3F
    ori $v0, $zero, 0xC
    beq $s2, $v0, .L800A8BF0
     ori $v0, $zero, 0x14
    bne $s2, $v0, .L800A8BA8
     addu $s0, $zero, $zero
.L800A8B58:
    lw $a0, 0x20($sp)
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    beq $v0, $s1, .L800A8B7C
     ori $v0, $zero, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800A8B58
     ori $v0, $zero, 0xC
.L800A8B7C:
    bne $s0, $v0, .L800A8BA8
     ori $t0, $zero, 0x57
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    sw $t0, 0x28($sp)
    ori $t0, $zero, 0x35
    sw $t0, 0x30($sp)
    sw $s1, 0x98($v0)
    addiu $v0, $s1, 0x80
    j .L800A8BF0
     sh $v0, 0x1A($sp)
.L800A8BA8:
    lui $a1, %hi(D_800F81B6)
    lhu $a1, %lo(D_800F81B6)($a1)
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L800A8BC0
     addu $a0, $s5, $zero
    ori $a1, $zero, 0x4
.L800A8BC0:
    ori $a2, $s2, 0x40
    lui $v0, %hi(mimicActionsLeft)
    lw $v0, %lo(mimicActionsLeft)($v0)
    sw $s6, 0x10($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(mimicActionsLeft)
    sw $v0, %lo(mimicActionsLeft)($at)
    jal QueueBattleCommand
     addu $a3, $s1, $zero
    lhu $v0, 0x0($s7)
    addiu $fp, $fp, 0x1
    sh $v0, 0x0($s4)
.L800A8BF0:
    addiu $s4, $s4, 0x2
    addiu $s3, $s3, 0x8
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L800A8AFC
     addiu $s7, $s7, 0x2
    bne $fp, $zero, .L800A8C60
     addiu $v0, $zero, -0x1
    lw $t0, 0x28($sp)
    nop
    bne $t0, $v0, .L800A8C20
     ori $t0, $zero, 0x58
    sw $t0, 0x28($sp)
.L800A8C20:
    lw $a0, 0x30($sp)
    jal QueueAttackerScript
     nop
    addu $a0, $s5, $zero
    ori $a2, $zero, 0x1
    lw $a1, 0x28($sp)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x18
    lw $t0, 0x30($sp)
    ori $v0, $zero, 0x3
    bne $t0, $v0, .L800A8C60
     nop
    jal QueueAttackerScript
     ori $a0, $zero, 0x3B
    jal QueueAttackerScript
     ori $a0, $zero, 0x4
.L800A8C60:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
