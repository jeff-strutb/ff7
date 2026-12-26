# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AA6E8 ActorsOnOtherSides
# WHAT IT DOES: Says whether two units stand on different sides.
# HOW: Counts how many of the two are below 4; one means different sides.
# Entry: the two units. Exit: 1 or 0.
.section .text.ActorsOnOtherSides, "ax", @progbits
.globl ActorsOnOtherSides
ActorsOnOtherSides:
    slti $a1, $a1, 0x4
    beq $a1, $zero, .L800AA6F8
     slti $v0, $a0, 0x4
    addiu $v0, $v0, 0x1
.L800AA6F8:
    jr $ra
     andi $v0, $v0, 0x1

# @routine battle 800AA700 PickRandomOpponent
# WHAT IT DOES: Chooses a unit of the other side by chance.
# HOW: Only one that can be aimed at.
# Entry: the unit. Exit: the other one as a bit, 0 when there is none.
.section .text.PickRandomOpponent, "ax", @progbits
.globl PickRandomOpponent
PickRandomOpponent:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    slti $a0, $a0, 0x4
    beq $a0, $zero, .L800AA718
     ori $v0, $zero, 0xF
    ori $v0, $zero, 0x3F0
.L800AA718:
    lui $a0, %hi(targetable_actors)
    lhu $a0, %lo(targetable_actors)($a0)
    jal PickRandomMaskBit
     and $a0, $a0, $v0
    lw $ra, 0x10($sp)
    andi $v0, $v0, 0xFFFF
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800AA738 QueueAttackAnimation
# WHAT IT DOES: Puts the attacker's own part of the round into the show.
# HOW: Fills a new step from the work record. An enemy that is a frog plays 29, or 20 for its plain attack.
#      A party member that hits several targets plays the partner of its animation from a table.
# Entry: the targets. Exit: nothing; sets the number of targets.
.section .text.QueueAttackAnimation, "ax", @progbits
.globl QueueAttackAnimation
QueueAttackAnimation:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal NewAnimRecord
     sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    jal CountBits
     addu $a0, $s0, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x0($v1)
    sw $v0, 0xB8($v1)
    sb $a0, 0x0($s1)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x1C($v0)
    nop
    sb $v0, 0x1($s1)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x20($v0)
    nop
    sb $v1, 0x5($s1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x0($a0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800AA848
     nop
    lw $v0, 0xC8($a0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800AA848
     sll $v0, $v1, 24
    sra $v0, $v0, 24
    ori $v1, $zero, 0x34
    beq $v0, $v1, .L800AA848
     ori $v0, $zero, 0x20
    lw $v1, 0x28($a0)
    nop
    bne $v1, $v0, .L800AA824
     ori $v0, $zero, 0xFF
    lw $v1, 0x24($a0)
    nop
    bne $v1, $v0, .L800AA824
     ori $v0, $zero, 0x14
    j .L800AA848
     sb $v0, 0x5($s1)
.L800AA810:
    lui $at, %hi(D_800E8145)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800E8145)($at)
    j .L800AA8C0
     sb $v0, 0x5($s1)
.L800AA824:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x28($v0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800AA848
     ori $v0, $zero, 0x1D
    sb $v0, 0x5($s1)
.L800AA848:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800AA8C0
     nop
    lw $v0, 0xB8($v1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800AA890
     nop
    lw $v0, 0x90($v1)
    lui $v1, 0x2
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AA8C0
     nop
.L800AA890:
    lb $a0, 0x5($s1)
    addu $v1, $zero, $zero
.L800AA898:
    lui $at, %hi(manyTargetAnimations)
    addu $at, $at, $v1
    lbu $v0, %lo(manyTargetAnimations)($at)
    nop
    beq $a0, $v0, .L800AA810
     nop
    addiu $v1, $v1, 0x2
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L800AA898
     nop
.L800AA8C0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x28($v0)
    nop
    sb $v0, 0x3($s1)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x24($v0)
    nop
    sb $v0, 0x2($s1)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xB8($v1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AA91C
     nop
    lhu $v1, 0x64($v1)
    j .L800AA920
     nop
.L800AA91C:
    lhu $v1, 0x60($v1)
.L800AA920:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    sh $v1, 0x8($s1)
    lw $v0, 0x98($v0)
    sb $zero, 0x4($s1)
    sh $v0, 0x6($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AA950 LetMemberCover
# WHAT IT DOES: Lets a party member step in front of another that is about to be hit.
# HOW: Only for a blow on one member by somebody else. Every member of the same group that is able to and wins
#      its cover chance is a candidate; one of them is drawn.
# Entry: the hit. Exit: nothing; the hit's target can be another one, and its attacker the covered one.
.section .text.LetMemberCover, "ax", @progbits
.globl LetMemberCover
LetMemberCover:
    addiu $sp, $sp, -0x38
    sw $fp, 0x30($sp)
    addu $fp, $a0, $zero
    addu $a0, $zero, $zero
    lui $v1, %hi(D_80163B6A)
    addiu $v1, $v1, %lo(D_80163B6A)
    sw $ra, 0x34($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lb $s6, 0x0($fp)
.L800AA990:
    lhu $s7, 0x0($v1)
    nop
    srav $v0, $s7, $s6
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AA9BC
     slti $v0, $s6, 0x3
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800AA990
     addiu $v1, $v1, 0x2
    slti $v0, $s6, 0x3
.L800AA9BC:
    beq $v0, $zero, .L800AAB88
     nop
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v0, 0x48($a1)
    nop
    beq $v0, $zero, .L800AAB88
     nop
    lw $v0, 0x0($a1)
    nop
    beq $s6, $v0, .L800AAB88
     ori $v0, $zero, 0x1
    lw $v1, 0xB8($a1)
    nop
    bne $v1, $v0, .L800AAB88
     nop
    lw $v1, 0x80($a1)
    lw $v0, 0x84($a1)
    lw $a0, 0x88($a1)
    or $v1, $v1, $v0
    lw $v0, 0x6C($a1)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800AAB88
     or $v1, $v1, $a0
    andi $v0, $v1, 0x800
    bne $v0, $zero, .L800AAB88
     ori $v0, $zero, 0x20
    lw $v1, 0x28($a1)
    nop
    bne $v1, $v0, .L800AAA50
     addu $s2, $zero, $zero
    lw $v1, 0x24($a1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800AAB88
     nop
.L800AAA50:
    addu $s0, $zero, $zero
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
    addu $s3, $zero, $zero
.L800AAA60:
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $s3
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800AAB00
     srav $v0, $s7, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AAB00
     nop
    lui $at, %hi(D_8009CE9D)
    addu $at, $at, $s4
    lbu $s1, %lo(D_8009CE9D)($at)
    nop
    beq $s1, $zero, .L800AAB00
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    beq $v0, $s0, .L800AAB00
     nop
    beq $s6, $s0, .L800AAB00
     lui $v1, 0x8680
    lui $at, %hi(actorValues)
    addu $at, $at, $s5
    lw $v0, %lo(actorValues)($at)
    ori $v1, $v1, 0x5C45
    and $v0, $v0, $v1
    bne $v0, $zero, .L800AAB00
     nop
    jal BattleRandomBelow
     ori $a0, $zero, 0x64
    andi $v0, $v0, 0xFF
    slt $v0, $v0, $s1
    beq $v0, $zero, .L800AAB00
     ori $v0, $zero, 0x1
    sllv $v0, $v0, $s0
    or $s2, $s2, $v0
.L800AAB00:
    addiu $s5, $s5, 0x68
    addiu $s4, $s4, 0x440
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800AAA60
     addiu $s3, $s3, 0x44
    lui $a0, %hi(D_800F87B8)
    lhu $a0, %lo(D_800F87B8)($a0)
    jal PickRandomBit
     and $a0, $s2, $a0
    addu $s2, $v0, $zero
    beq $s2, $zero, .L800AAB88
     nop
    jal GetHighestBit
     addu $a0, $s2, $zero
    sb $v0, 0x0($fp)
    lb $v0, 0x0($fp)
    sb $s6, 0x1($fp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $s6, 1
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E8)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F87E8)($at)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F87F3)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F87F3)($at)
.L800AAB88:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800AABBC RunCurrentAttack
# WHAT IT DOES: Carries the action out: every run, every round, every target.
# HOW: A run takes the next attack of the list, finds the targets and prepares the formula. Its rounds hit
#      them; targets that reflect make another round, in which they are the attackers, and a repeating
#      action goes on until its hits are used up. Points that were absorbed are paid after each round.
# Entry: nothing. Exit: nothing; the show holds what happened.
.section .text.RunCurrentAttack, "ax", @progbits
.globl RunCurrentAttack
RunCurrentAttack:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x20($v1)
    addiu $a0, $zero, -0x1
    lui $at, %hi(attackRoundFlags)
    sw $zero, %lo(attackRoundFlags)($at)
    beq $v0, $a0, .L800AB2D8
     nop
    lw $s0, 0xDC($v1)
    nop
    beq $s0, $a0, .L800AAC38
     nop
    jal ShowActionFailure
     addu $a0, $s0, $zero
    j .L800AB2D8
     nop
.L800AAC24:
    lw $a0, 0xDC($a0)
    jal ShowActionFailure
     nop
    j .L800AB28C
     nop
.L800AAC38:
    lw $v0, 0x28($v1)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800AAC5C
     nop
    jal CannotPayForAction
     nop
    bne $v0, $zero, .L800AB2D8
     nop
.L800AAC5C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0xF0($v0)
    nop
    beq $a0, $zero, .L800AAC88
     nop
    jal ApplyPairedMateria
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
.L800AAC88:
    nop
    lw $a0, 0x18($v0)
    lw $v1, 0xB4($v0)
    lw $a1, 0x48($v0)
    addiu $v1, $v1, -0x1
    sw $a0, 0xEC($v0)
    sw $a1, 0xC4($v0)
    beq $v1, $s0, .L800AB28C
     sw $v1, 0xB4($v0)
    ori $s6, $zero, 0xFF
    ori $s7, $zero, 0x1
    lui $s5, %hi(nextRoundTargets)
    addiu $s5, $s5, %lo(nextRoundTargets)
    addu $s1, $zero, $zero
.L800AACC0:
    addiu $v1, $zero, -0x81
.L800AACC4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    addu $v0, $v0, $s1
    lbu $s0, 0xD0($v0)
    nop
    beq $s0, $s6, .L800AAD30
     nop
    sb $s6, 0xD0($v0)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    and $v1, $s0, $v1
    sw $v1, 0x2C($v0)
    sw $v1, 0x98($v0)
    jal LoadAttackData
     sw $s6, 0x50($v0)
    andi $v0, $s0, 0x80
    beq $v0, $zero, .L800AAD40
     addiu $a0, $zero, -0x2001
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x6C($v0)
    nop
    and $v1, $v1, $a0
    j .L800AAD40
     sw $v1, 0x6C($v0)
.L800AAD30:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800AACC4
     nop
.L800AAD40:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0xEC($v0)
    lw $a0, 0xB0($v0)
    lui $at, %hi(reflectPassedActors)
    sh $zero, %lo(reflectPassedActors)($at)
    sw $v1, 0x18($v0)
    jal AttackTargetsResolve
     sw $a0, 0xFC($v0)
    jal RemoveTargetsOutOfReach
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x90($a0)
    lui $v1, 0x8
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AAE18
     addu $s1, $zero, $zero
    addu $a1, $a0, $zero
    addu $a0, $zero, $zero
.L800AAD98:
    lw $v1, 0x18($a1)
    nop
    srav $v0, $v1, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AADD8
     nop
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AADD8
     sllv $v0, $s7, $s1
    nor $v0, $zero, $v0
    and $v0, $v1, $v0
    sw $v0, 0x18($a1)
.L800AADD8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800AAD98
     addiu $a0, $a0, 0x68
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x18($v1)
    nop
    bne $v0, $zero, .L800AAE28
     addu $s1, $zero, $zero
    lw $a0, 0x20($v1)
    jal QueueAttackerScript
     nop
    j .L800AB28C
     nop
.L800AAE18:
    lw $v0, 0x18($a0)
    nop
    beq $v0, $zero, .L800AAC24
     nop
.L800AAE28:
    addiu $a0, $zero, -0x1
    addu $v1, $s5, $zero
.L800AAE30:
    sh $zero, 0x0($v1)
    lui $at, %hi(reflectionTargets)
    addu $at, $at, $s1
    sb $a0, %lo(reflectionTargets)($at)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800AAE30
     addiu $v1, $v1, 0x2
    jal PrepareDamageFormula
     nop
    lui $v1, %hi(attackRoundFlags)
    lw $v1, %lo(attackRoundFlags)($v1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    ori $v1, $v1, 0x9
    lui $at, %hi(attackRoundFlags)
    sw $v1, %lo(attackRoundFlags)($at)
    andi $v1, $v1, 0x1
    lw $v0, 0x0($a0)
    lw $a0, 0x18($a0)
    sll $v0, $v0, 1
    addu $v0, $v0, $s5
    beq $v1, $zero, .L800AB208
     sh $a0, 0x0($v0)
    ori $s3, $zero, 0x3
    lui $s4, %hi(roundTargets)
    addiu $s4, $s4, %lo(roundTargets)
.L800AAE9C:
    lui $a0, %hi(attackRoundFlags)
    lw $a0, %lo(attackRoundFlags)($a0)
    nop
    andi $v0, $a0, 0x6
    beq $v0, $zero, .L800AAEDC
     addiu $v0, $zero, -0x3
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x28($a1)
    and $v0, $a0, $v0
    lui $at, %hi(attackRoundFlags)
    sw $v0, %lo(attackRoundFlags)($at)
    beq $v1, $s3, .L800AAEE0
     addu $s1, $zero, $zero
    sw $s3, 0x1C($a1)
.L800AAEDC:
    addu $s1, $zero, $zero
.L800AAEE0:
    addu $v1, $s5, $zero
    addu $a0, $s4, $zero
.L800AAEE8:
    lhu $v0, 0x0($v1)
    addiu $s1, $s1, 0x1
    sh $v0, 0x0($a0)
    sh $zero, 0x0($v1)
    addiu $v1, $v1, 0x2
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800AAEE8
     addiu $a0, $a0, 0x2
    addu $s1, $zero, $zero
    sll $v0, $s1, 1
.L800AAF10:
    addu $v0, $v0, $s4
    lhu $s2, 0x0($v0)
    nop
    beq $s2, $zero, .L800AB050
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0xFC($v0)
    sw $s1, 0xF4($v0)
    sw $zero, 0xE0($v0)
    jal SaveAnimQueuePlace
     sw $v1, 0xB0($v0)
    jal QueueAttackAnimation
     addu $a0, $s2, $zero
.L800AAF4C:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0xB0($a0)
    lw $v1, 0xAC($a0)
    sw $s2, 0x18($a0)
    beq $v1, $zero, .L800AAF84
     sltu $a1, $zero, $v0
    lw $v1, 0x50($a0)
    ori $v0, $zero, 0x4
    andi $v1, $v1, 0xC
    beq $v1, $v0, .L800AAF84
     nop
    ori $a1, $zero, 0x1
.L800AAF84:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x50($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800AAFA8
     nop
    ori $a1, $zero, 0x1
.L800AAFA8:
    lw $v0, 0x28($v1)
    nop
    bne $v0, $s3, .L800AAFBC
     nop
    addu $a1, $zero, $zero
.L800AAFBC:
    beq $a1, $zero, .L800AAFE0
     addu $s0, $zero, $zero
    lw $a0, 0x18($v1)
    jal PickRandomBit
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x18($v1)
.L800AAFE0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x18($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB00C
     addu $a0, $s1, $zero
    jal CarryOutHit
     addu $a1, $s0, $zero
.L800AB00C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800AAFE0
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xB0($v1)
    nop
    beq $v0, $zero, .L800AB040
     addiu $v0, $v0, -0x1
    bne $v0, $zero, .L800AAF4C
     sw $v0, 0xB0($v1)
.L800AB040:
    jal EndTargetResults
     nop
    jal AttackSpecialRuleRun
     ori $a0, $zero, 0x5
.L800AB050:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800AAF10
     sll $v0, $s1, 1
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L800AB068:
    lui $at, %hi(D_800F5FE0)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F5FE0)($at)
    nop
    beq $v0, $zero, .L800AB088
     addu $a0, $s1, $zero
    jal ShowPendingChange
     addu $a1, $zero, $zero
.L800AB088:
    lui $at, %hi(D_800F5FE4)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F5FE4)($at)
    nop
    beq $v0, $zero, .L800AB0A8
     addu $a0, $s1, $zero
    jal ShowPendingChange
     ori $a1, $zero, 0x1
.L800AB0A8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800AB068
     addiu $s0, $s0, 0x44
    lui $v0, %hi(attackRoundFlags)
    lw $v0, %lo(attackRoundFlags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800AB1C0
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xAC($v1)
    nop
    beq $v0, $zero, .L800AB1A8
     addiu $v0, $v0, -0x1
    beq $v0, $zero, .L800AB1A8
     sw $v0, 0xAC($v1)
    lw $v0, 0x28($v1)
    lw $a0, 0x18($v1)
    bne $v0, $s3, .L800AB114
     nop
    lui $v0, %hi(targetable_actors)
    lhu $v0, %lo(targetable_actors)($v0)
    nop
    andi $a0, $v0, 0x3F0
.L800AB114:
    beq $a0, $zero, .L800AB17C
     addu $v1, $zero, $zero
    addu $a1, $zero, $zero
.L800AB120:
    lui $at, %hi(actorValues)
    addu $at, $at, $a1
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB144
     sllv $v0, $s7, $v1
    nor $v0, $zero, $v0
    and $a0, $a0, $v0
.L800AB144:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB120
     addiu $a1, $a1, 0x68
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s5
    bne $a0, $zero, .L800AB17C
     sh $a0, 0x0($v0)
    sw $zero, 0xAC($v1)
.L800AB17C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xAC($v0)
    nop
    beq $v0, $zero, .L800AB1A8
     nop
    lui $v0, %hi(attackRoundFlags)
    lw $v0, %lo(attackRoundFlags)($v0)
    j .L800AB1B8
     ori $v0, $v0, 0x4
.L800AB1A8:
    lui $v0, %hi(attackRoundFlags)
    lw $v0, %lo(attackRoundFlags)($v0)
    addiu $v1, $zero, -0x2
    and $v0, $v0, $v1
.L800AB1B8:
    lui $at, %hi(attackRoundFlags)
    sw $v0, %lo(attackRoundFlags)($at)
.L800AB1C0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L800AB1E4
     addiu $v0, $zero, -0x4
    addiu $v0, $zero, -0x1
.L800AB1E4:
    sw $v0, 0x60($v1)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $v1, %hi(attackRoundFlags)
    lw $v1, %lo(attackRoundFlags)($v1)
    lw $a0, 0x60($v0)
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L800AAE9C
     sw $a0, 0x64($v0)
.L800AB208:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x20($a0)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L800AB22C
     ori $v0, $zero, 0x19
    j .L800AB264
     sw $v0, 0x20($a0)
.L800AB22C:
    bne $v1, $v0, .L800AB23C
     ori $v0, $zero, 0x1A
    j .L800AB264
     sw $v0, 0x20($a0)
.L800AB23C:
    bne $v1, $v0, .L800AB250
     ori $v0, $zero, 0x16
    ori $v0, $zero, 0x1B
    j .L800AB264
     sw $v0, 0x20($a0)
.L800AB250:
    bne $v1, $v0, .L800AB264
     ori $v0, $zero, 0x17
    lw $v1, 0x18($a0)
    sw $v0, 0x20($a0)
    sw $v1, 0xEC($a0)
.L800AB264:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0xB4($v0)
    nop
    addiu $v1, $v1, -0x1
    sw $v1, 0xB4($v0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800AACC0
     addu $s1, $zero, $zero
.L800AB28C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x90($v0)
    lui $v1, 0x1
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AB2B4
     nop
    jal QueueAttackerScript
     ori $a0, $zero, 0x47
.L800AB2B4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0xE4($v0)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L800AB2D8
     nop
    jal ShowBattleText
     nop
.L800AB2D8:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800AB308 ApplyElementToStatuses
# WHAT IT DOES: Lets the target's elements change the statuses and the chance of the attack.
# HOW: Turned round (0x40), statuses given and taken change places, and death becomes full recovery or the
#      reverse. Death by element under formulas 3 and 4 fails when a number below 32 is not under the power.
#      Without power, the double and half marks work on the chance to hit.
# Entry: nothing. Exit: nothing.
.section .text.ApplyElementToStatuses, "ax", @progbits
.globl ApplyElementToStatuses
ApplyElementToStatuses:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AB388
     nop
    lw $v0, 0x238($v1)
    lw $a0, 0x23C($v1)
    sw $v0, 0x23C($v1)
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800AB358
     sw $a0, 0x238($v1)
    addiu $v0, $zero, -0x2
    and $v0, $a0, $v0
    sw $v0, 0x238($v1)
    ori $v0, $zero, 0x1
    sw $v0, 0x230($v1)
.L800AB358:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x23C($v1)
    nop
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800AB390
     addiu $v0, $zero, -0x2
    and $v0, $a0, $v0
    sw $v0, 0x23C($v1)
    ori $v0, $zero, 0x80
    sw $v0, 0x230($v1)
.L800AB388:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800AB390:
    nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB408
     nop
    lw $v1, 0xA4($v1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L800AB400
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800AB400
     nop
    jal BattleRandomBelow
     ori $a0, $zero, 0x20
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x48($a0)
    andi $v0, $v0, 0xFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AB400
     addiu $v1, $zero, -0x2
    lw $v0, 0x230($a0)
    nop
    and $v0, $v0, $v1
    ori $v0, $v0, 0x20
    sw $v0, 0x230($a0)
.L800AB400:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800AB408:
    nop
    lw $v0, 0x48($v1)
    nop
    bne $v0, $zero, .L800AB470
     nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AB440
     nop
    lw $v0, 0x260($v1)
    nop
    sll $v0, $v0, 1
    sw $v0, 0x260($v1)
.L800AB440:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800AB470
     nop
    lw $v0, 0x260($v1)
    nop
    sra $v0, $v0, 1
    sw $v0, 0x260($v1)
.L800AB470:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AB480 ApplyElementToDamage
# WHAT IT DOES: Lets the target's elements change the damage.
# HOW: Turned round, harm heals. Else it is doubled or halved. Death by element sets the death status and
#      shows a word, full recovery fills HP and MP, and an element that does nothing makes the attack miss
#      when it brings a status or is poison.
# Entry: nothing. Exit: nothing.
.section .text.ApplyElementToDamage, "ax", @progbits
.globl ApplyElementToDamage
ApplyElementToDamage:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a0, 0x230($v1)
    nop
    andi $v0, $a0, 0x40
    beq $v0, $zero, .L800AB4B8
     andi $v0, $a0, 0x4
    lw $v0, 0x220($v1)
    nop
    xori $v0, $v0, 0x1
    j .L800AB504
     sw $v0, 0x220($v1)
.L800AB4B8:
    beq $v0, $zero, .L800AB4D0
     nop
    lw $v0, 0x214($v1)
    nop
    sll $v0, $v0, 1
    sw $v0, 0x214($v1)
.L800AB4D0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800AB504
     nop
    lw $v0, 0x214($v1)
    nop
    addiu $v0, $v0, 0x1
    sra $v0, $v0, 1
    sw $v0, 0x214($v1)
.L800AB504:
    lui $a2, %hi(currentAttack)
    lw $a2, %lo(currentAttack)($a2)
    nop
    lw $v1, 0x230($a2)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800AB580
     andi $v0, $v1, 0x80
    lw $v0, 0x228($a2)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB544
     addiu $a1, $zero, -0x2
    lw $v0, 0x218($a2)
    j .L800AB658
     ori $v0, $v0, 0x3
.L800AB544:
    lw $v0, 0x238($a2)
    lw $v1, 0x23C($a2)
    addiu $a0, $zero, -0x3
    sw $a1, 0x250($a2)
    ori $v0, $v0, 0x1
    sw $v0, 0x238($a2)
    lw $v0, 0x218($a2)
    and $v1, $v1, $a1
    sw $v1, 0x23C($a2)
    lw $v1, 0x220($a2)
    and $v0, $v0, $a0
    and $v1, $v1, $a1
    sw $v0, 0x218($a2)
    j .L800AB664
     sw $v1, 0x220($a2)
.L800AB580:
    beq $v0, $zero, .L800AB620
     andi $v0, $v1, 0x20
    lw $v1, 0x208($a2)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F880C)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F880C)($at)
    lui $at, %hi(D_800F8808)
    addu $at, $at, $v0
    sw $v1, %lo(D_800F8808)($at)
    lw $v1, 0x208($a2)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8806)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F8806)($at)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v0
    sh $v1, %lo(D_800F8804)($at)
    ori $v0, $zero, 0x1
    sw $v0, 0x220($a2)
    lw $v0, 0x218($a2)
    addiu $v1, $zero, -0x3
    sw $v1, 0x250($a2)
    and $v0, $v0, $v1
    sw $v0, 0x218($a2)
    lw $v0, 0x238($a2)
    addiu $v1, $zero, -0x2
    and $v0, $v0, $v1
    j .L800AB664
     sw $v0, 0x238($a2)
.L800AB620:
    beq $v0, $zero, .L800AB664
     nop
    lw $v0, 0x244($a2)
    nop
    bne $v0, $zero, .L800AB64C
     nop
    lw $v0, 0x44($a2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800AB65C
     nop
.L800AB64C:
    lw $v0, 0x218($a2)
    nop
    ori $v0, $v0, 0x1
.L800AB658:
    sw $v0, 0x218($a2)
.L800AB65C:
    jal ClearHitResult
     nop
.L800AB664:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AB674 RemoveTargetsOutOfReach
# WHAT IT DOES: Takes enemies that stand far off out of reach of a party member's blows.
# HOW: Only for attacks with one of the elements 0x1C00 and for effect kind 5. Rows from 16 on are far. The
#      right equipment reaches them all the same and only marks the action.
# Entry: nothing. Exit: nothing; sets a text when no target is left.
.section .text.RemoveTargetsOutOfReach, "ax", @progbits
.globl RemoveTargetsOutOfReach
RemoveTargetsOutOfReach:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x90($a0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800AB780
     nop
    lw $v0, 0x0($a0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800AB780
     nop
    lw $v0, 0x44($a0)
    nop
    andi $v0, $v0, 0x1C00
    bne $v0, $zero, .L800AB6CC
     ori $v0, $zero, 0x5
    lw $v1, 0x28($a0)
    nop
    bne $v1, $v0, .L800AB780
     nop
.L800AB6CC:
    lw $a1, 0x18($a0)
    ori $v1, $zero, 0x4
    ori $a2, $zero, 0x1
    ori $a0, $zero, 0x1A0
.L800AB6DC:
    lui $at, %hi(D_800F882A)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F882A)($at)
    nop
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800AB700
     sllv $v0, $a2, $v1
    nor $v0, $zero, $v0
    and $a1, $a1, $v0
.L800AB700:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB6DC
     addiu $a0, $a0, 0x68
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x18($a0)
    nop
    beq $a1, $v0, .L800AB780
     nop
    lw $v0, 0x0($a0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEBF)
    addu $at, $at, $v1
    lbu $v0, %lo(D_8009CEBF)($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AB770
     lui $v1, 0x2
    lw $v0, 0x90($a0)
    nop
    or $v0, $v0, $v1
    j .L800AB780
     sw $v0, 0x90($a0)
.L800AB770:
    bne $a1, $zero, .L800AB780
     sw $a1, 0x18($a0)
    ori $v0, $zero, 0x77
    sw $v0, 0xDC($a0)
.L800AB780:
    jr $ra
     nop

# @routine battle 800AB788 LearnEnemySkill
# WHAT IT DOES: Lets a party member learn the enemy skill it was hit with.
# HOW: The skills begin at attack 72. Not in the arena, and only one it does not know yet; a text and a job
#      for the rules follow.
# Entry: nothing. Exit: nothing.
.section .text.LearnEnemySkill, "ax", @progbits
.globl LearnEnemySkill
LearnEnemySkill:
    addiu $sp, $sp, -0x20
    lui $a3, %hi(currentAttack)
    lw $a3, %lo(currentAttack)($a3)
    lui $v1, %hi(D_80163B66)
    lhu $v1, %lo(D_80163B66)($v1)
    ori $a0, $zero, 0x1
    sw $ra, 0x18($sp)
    lw $v0, 0x2C($a3)
    andi $v1, $v1, 0x40
    addiu $v0, $v0, -0x48
    bne $v1, $zero, .L800AB820
     sllv $a0, $a0, $v0
    lw $t0, 0x204($a3)
    nop
    lw $v1, 0x24($t0)
    nop
    and $v0, $v1, $a0
    bne $v0, $zero, .L800AB820
     ori $a1, $zero, 0x73
    ori $a2, $zero, 0x1
    or $v0, $v1, $a0
    sw $v0, 0x24($t0)
    lw $a0, 0x208($a3)
    lhu $v0, 0x2C($a3)
    addiu $a3, $sp, 0x10
    jal ShowBattleTextWithValues
     sh $v0, 0x10($sp)
    ori $a0, $zero, 0x2
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lhu $a3, 0x10($sp)
    lw $a1, 0x208($v0)
    jal QueueBattleEvent
     ori $a2, $zero, 0x12
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0xA
    sw $v0, 0x224($v1)
.L800AB820:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AB830 ApplyPendingChange
# WHAT IT DOES: Makes the HP or MP a unit still has to lose or gain take effect.
# HOW: Takes the amount out of the unit's record, below 0 it heals, and treats it as a hit on that unit.
# Entry: the unit, 0 for HP or 1 for MP. Exit: nothing; adds a hit to the show.
.section .text.ApplyPendingChange, "ax", @progbits
.globl ApplyPendingChange
ApplyPendingChange:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    ori $s2, $zero, 0x1
    sw $ra, 0x24($sp)
    beq $a1, $zero, .L800AB87C
     sw $s1, 0x1C($sp)
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FE4)
    addu $at, $at, $v0
    lw $s1, %lo(D_800F5FE4)($at)
    lui $at, %hi(D_800F5FE4)
    addu $at, $at, $v0
    sw $zero, %lo(D_800F5FE4)($at)
    j .L800AB8A0
     nop
.L800AB87C:
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FE0)
    addu $at, $at, $v0
    lw $s1, %lo(D_800F5FE0)($at)
    lui $at, %hi(D_800F5FE0)
    addu $at, $at, $v0
    sw $zero, %lo(D_800F5FE0)($at)
.L800AB8A0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    beq $a1, $zero, .L800AB8BC
     sw $s0, 0x208($v1)
    ori $v0, $zero, 0x4
    j .L800AB8C0
     sw $v0, 0x220($v1)
.L800AB8BC:
    sw $zero, 0x220($v1)
.L800AB8C0:
    bgez $s1, .L800AB8E4
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x220($v1)
    subu $s1, $zero, $s1
    ori $v0, $v0, 0x1
    sw $v0, 0x220($v1)
.L800AB8E4:
    jal CannotBeHurt
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800AB8F8
     nop
    addu $s1, $zero, $zero
.L800AB8F8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    jal ApplyAttackDamage
     sw $s1, 0x214($v0)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $s1, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB958
     ori $v1, $zero, 0x1
    ori $s2, $s2, 0x4
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x7C($v0)
    sllv $v1, $v1, $s0
    or $a0, $a0, $v1
    sw $a0, 0x7C($v0)
.L800AB958:
    jal NewTargetResult
     nop
    ori $v1, $zero, 0x2E
    addu $a0, $v0, $zero
    sb $s0, 0x0($v0)
    sb $s0, 0x1($v0)
    sb $v1, 0x2($v0)
    sh $s2, 0x4($v0)
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $a1, %lo(actorValues)($at)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $zero, -0x1
    sw $a1, 0x8($a0)
    lh $a1, 0x214($v1)
    lhu $a2, 0x220($v1)
    addiu $a3, $zero, -0x1
    jal AddDamageNumber
     sw $v0, 0x10($sp)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800AB9C4 ShowPendingChange
# WHAT IT DOES: Gives a unit's HP or MP that are still to come a step of their own in the show.
# HOW: Adds the step, lets the change take effect and ends the step's hits. Not for a dead unit.
# Entry: the unit, 0 for HP or 1 for MP. Exit: nothing.
.section .text.ShowPendingChange, "ax", @progbits
.globl ShowPendingChange
ShowPendingChange:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABA50
     addu $s1, $a1, $zero
    jal NewAnimRecord
     nop
    ori $v1, $zero, 0x1
    sb $v1, 0x1($v0)
    ori $v1, $zero, 0x2E
    sb $v1, 0x5($v0)
    addiu $v1, $zero, -0x1
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    sb $s0, 0x0($v0)
    sb $zero, 0x3($v0)
    sb $zero, 0x2($v0)
    sh $v1, 0x8($v0)
    sh $zero, 0x6($v0)
    jal ApplyPendingChange
     sb $zero, 0x4($v0)
    jal EndTargetResults
     nop
.L800ABA50:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800ABA68 AddDamageNumber
# WHAT IT DOES: Gives a hit its numbers.
# HOW: Fills a new record and adds the HP and MP the target has now.
# Entry: the hit, the amount, the damage flags, the sound, the mark shown. Exit: nothing.
.section .text.AddDamageNumber, "ax", @progbits
.globl AddDamageNumber
AddDamageNumber:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lhu $s1, 0x38($sp)
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x20($sp)
    sw $ra, 0x24($sp)
    sw $s0, 0x10($sp)
    lb $s0, 0x0($a0)
    jal NewDamageRecord
     addu $s4, $a3, $zero
    sh $s2, 0x2($v0)
    sh $s3, 0x4($v0)
    sh $s4, 0xA($v0)
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 3
    sh $s1, 0xC($v0)
    lui $at, %hi(D_800F8808)
    addu $at, $at, $v1
    lw $a0, %lo(D_800F8808)($at)
    nop
    sh $a0, 0x6($v0)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v1
    lhu $v1, %lo(D_800F8804)($at)
    nop
    sh $v1, 0x8($v0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800ABB0C CarryOutHit
# WHAT IT DOES: Carries the attack out on one target.
# HOW: Lets others cover, sets the target up, works out elements and damage, and tests for a miss and for
#      reflection, which sends the attack to a unit of the other side in the next round. Then the damage is
#      cut off at the highest value, the statuses are given, taken and changed over, and the hit's record is
#      filled. A table holds two pairs of statuses that end each other. An attacker that shows 7777 HP does
#      7777 damage.
# Entry: the attacker of this round, the target. Exit: nothing.
.section .text.CarryOutHit, "ax", @progbits
.globl CarryOutHit
CarryOutHit:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    jal NewTargetResult
     sw $s1, 0x1C($sp)
    addu $s1, $v0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    ori $v1, $zero, 0xFF
    sb $s0, 0x0($s1)
    sb $s3, 0x1($s1)
    sh $zero, 0x4($s1)
    lui $at, %hi(D_800F87F3)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F87F3)($at)
    jal LetMemberCover
     addu $a0, $s1, $zero
    lb $a0, 0x0($s1)
    jal PrepareTarget
     nop
    lb $v0, 0x0($s1)
    nop
    beq $v0, $s0, .L800ABBAC
     nop
    jal ClearLastAnimRecordCamera
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x20
    sw $v0, 0x218($v1)
.L800ABBAC:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $s0, 0x208($v0)
    jal SetAttackReactions
     nop
    jal ApplyElementToStatuses
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x44($v1)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L800ABC04
     nop
    lw $v0, 0x220($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x220($v1)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800ABC04:
    nop
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABC30
     sll $v0, $s0, 1
    lw $v0, 0x220($v1)
    nop
    ori $v0, $v0, 0x4
    sw $v0, 0x220($v1)
    sll $v0, $s0, 1
.L800ABC30:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F87E0)($at)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800ABC78
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($v1)
.L800ABC78:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x218($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABCA0
     nop
    jal RunDamageFormula
     nop
.L800ABCA0:
    jal AttackSpecialRuleRun
     ori $a0, $zero, 0x3
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x48($v1)
    nop
    bne $v0, $zero, .L800ABCD4
     nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x218($v1)
.L800ABCD4:
    jal IsProofAgainstAttack
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800ABCF4
     ori $v0, $zero, 0x20
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x230($v1)
.L800ABCF4:
    jal ApplyElementToDamage
     addu $s2, $zero, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800ABD50
     nop
    lui $v0, %hi(reflectPassedActors)
    lhu $v0, %lo(reflectPassedActors)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABD50
     nop
    lw $v0, 0x228($v1)
    nop
    srl $v0, $v0, 18
    andi $s2, $v0, 0x1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800ABD50:
    nop
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x100
    bne $v0, $zero, .L800ABDA8
     nop
    bne $s2, $zero, .L800ABDA8
     nop
    lw $v0, 0x228($v1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABDA8
     nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0xC1
    bne $v0, $zero, .L800ABDA8
     nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($v1)
.L800ABDA8:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ABFF8
     ori $a0, $zero, 0x4
    lw $v0, 0xE0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0xE0($v1)
    lhu $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x1
    jal AttackSpecialRuleRun
     sh $v0, 0x4($s1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x0($a0)
    nop
    beq $v0, $s0, .L800ABE18
     ori $v0, $zero, 0x1
    lw $v1, 0x78($a0)
    sllv $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x78($a0)
.L800ABE18:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800ABE54
     nop
    lw $v0, 0xB0($v1)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800ABE54
     nop
    jal TryStealItem
     nop
.L800ABE54:
    beq $s2, $zero, .L800ABF94
     addu $a0, $s3, $zero
    jal ActorsOnOtherSides
     addu $a1, $s0, $zero
    bne $v0, $zero, .L800ABEAC
     addu $v1, $s3, $zero
    lui $at, %hi(reflectionTargets)
    addu $at, $at, $s0
    lb $v1, %lo(reflectionTargets)($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800ABEB0
     sll $a0, $s0, 1
    jal PickRandomOpponent
     addu $a0, $s0, $zero
    jal GetHighestBit
     addu $a0, $v0, $zero
    lui $at, %hi(reflectionTargets)
    addu $at, $at, $s0
    sb $v0, %lo(reflectionTargets)($at)
    lui $at, %hi(reflectionTargets)
    addu $at, $at, $s0
    lb $v1, %lo(reflectionTargets)($at)
.L800ABEAC:
    sll $a0, $s0, 1
.L800ABEB0:
    lui $v0, %hi(attackRoundFlags)
    lw $v0, %lo(attackRoundFlags)($v0)
    ori $s2, $zero, 0x1
    ori $v0, $v0, 0x2
    lui $at, %hi(attackRoundFlags)
    sw $v0, %lo(attackRoundFlags)($at)
    lui $v0, %hi(nextRoundTargets)
    addiu $v0, $v0, %lo(nextRoundTargets)
    addu $a0, $a0, $v0
    lhu $v0, 0x0($a0)
    sllv $v1, $s2, $v1
    or $v0, $v0, $v1
    jal ClearHitResult
     sh $v0, 0x0($a0)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x200($a0)
    nop
    lw $v0, 0x34($v1)
    lui $a1, 0x4
    and $v0, $v0, $a1
    beq $v0, $zero, .L800ABF30
     nop
    lui $v0, %hi(reflectPassedActors)
    lhu $v0, %lo(reflectPassedActors)($v0)
    sllv $v1, $s2, $s0
    or $v0, $v0, $v1
    lui $at, %hi(reflectPassedActors)
    sh $v0, %lo(reflectPassedActors)($at)
    j .L800ABF58
     nop
.L800ABF30:
    lbu $v0, 0x28($v1)
    nop
    beq $v0, $zero, .L800ABF48
     addiu $v0, $v0, -0x1
    j .L800ABF58
     sb $v0, 0x28($v1)
.L800ABF48:
    lw $v0, 0x23C($a0)
    nop
    or $v0, $v0, $a1
    sw $v0, 0x23C($a0)
.L800ABF58:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x218($v1)
    lhu $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x2
    sh $v0, 0x4($s1)
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L800ABF94
     ori $v0, $zero, 0xA
    sw $v0, 0x224($v1)
.L800ABF94:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x218($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800ABFC4
     nop
    lhu $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x10
    sh $v0, 0x4($s1)
.L800ABFC4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x218($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800AC004
     slti $v0, $s0, 0x3
    lhu $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x20
    j .L800AC000
     sh $v0, 0x4($s1)
.L800ABFF8:
    jal ClearHitResult
     nop
.L800AC000:
    slti $v0, $s0, 0x3
.L800AC004:
    beq $v0, $zero, .L800AC03C
     sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F6272)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F6272)($at)
    lui $at, %hi(D_800F6270)
    addu $at, $at, $v0
    lhu $a1, %lo(D_800F6270)($at)
    j .L800AC044
     nop
.L800AC03C:
    ori $v1, $zero, 0x270F
    ori $a1, $zero, 0x3E7
.L800AC044:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x220($a0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AC068
     nop
    addu $v1, $a1, $zero
.L800AC068:
    lw $v0, 0x214($a0)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC080
     nop
    sw $v1, 0x214($a0)
.L800AC080:
    jal CannotBeHurt
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800AC0A0
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $zero, 0x214($v0)
.L800AC0A0:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x214($a0)
    nop
    beq $v0, $zero, .L800AC0F4
     nop
    lw $v0, 0x0($a0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FF0)
    addu $at, $at, $v1
    lhu $v1, %lo(D_800F5FF0)($at)
    ori $v0, $zero, 0x1E61
    bne $v1, $v0, .L800AC0F4
     nop
    sw $v1, 0x214($a0)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
.L800AC0F4:
    nop
    lw $v1, 0x218($a0)
    nop
    andi $v0, $v1, 0x3
    bne $v0, $zero, .L800AC1D8
     andi $v0, $v1, 0x1
    lw $v0, 0x220($a0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AC140
     nop
    lw $v0, 0x0($a0)
    nop
    beq $v0, $s0, .L800AC140
     ori $v0, $zero, 0x1
    lw $v1, 0xA8($a0)
    sllv $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0xA8($a0)
.L800AC140:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x250($a0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800AC170
     nop
    lw $v0, 0x214($a0)
    nop
    sw $v0, 0x250($a0)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
.L800AC170:
    nop
    lw $v0, 0x220($a0)
    lw $v1, 0x68($a0)
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AC194
     sw $v1, 0x24C($a0)
    lw $v0, 0x58($a0)
    j .L800AC1A0
     sw $v0, 0x248($a0)
.L800AC194:
    lw $v0, 0x54($a0)
    nop
    sw $v0, 0x248($a0)
.L800AC1A0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x220($v1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AC1D0
     ori $v0, $zero, 0x33
    lw $v0, 0x250($v1)
    nop
    bne $v0, $zero, .L800AC200
     ori $v0, $zero, 0x33
.L800AC1D0:
    j .L800AC208
     sw $v0, 0x224($v1)
.L800AC1D8:
    beq $v0, $zero, .L800AC1EC
     nop
    lw $v0, 0x5C($a0)
    j .L800AC208
     sw $v0, 0x248($a0)
.L800AC1EC:
    lw $v0, 0x230($a0)
    lw $v1, 0x54($a0)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AC208
     sw $v1, 0x248($a0)
.L800AC200:
    jal ChooseHurtReaction
     addu $a0, $zero, $zero
.L800AC208:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x218($v1)
    nop
    andi $v0, $a0, 0x1
    bne $v0, $zero, .L800AC3E8
     lui $v0, 0x80
    addu $t2, $zero, $zero
    addu $t0, $v1, $zero
    ori $t7, $zero, 0x1
    lui $v0, %hi(opposedStatusPairs)
    addiu $v0, $v0, %lo(opposedStatusPairs)
    addiu $t6, $v0, 0x8
    addu $t1, $v0, $zero
    lw $v0, 0x22C($t0)
    lw $a0, 0x228($t0)
    nor $t5, $zero, $v0
    addu $t3, $a0, $zero
.L800AC254:
    addu $a1, $zero, $zero
    addu $t4, $t1, $zero
    addu $a3, $t6, $zero
    addu $a2, $t1, $zero
.L800AC264:
    lw $v1, 0x238($t0)
    lw $v0, 0x0($a2)
    nop
    and $v0, $v1, $v0
    beq $v0, $zero, .L800AC2D4
     nop
    bne $t2, $t7, .L800AC2B8
     xori $v0, $a1, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $t6
    lw $v0, 0x0($v0)
    nop
    and $v0, $t3, $v0
    beq $v0, $zero, .L800AC2B8
     xori $v0, $a1, 0x1
    lw $v0, 0x0($a3)
    nop
    nor $v0, $zero, $v0
    and $v0, $v1, $v0
    sw $v0, 0x238($t0)
    xori $v0, $a1, 0x1
.L800AC2B8:
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    lw $v1, 0x23C($t0)
    lw $v0, 0x0($v0)
    nop
    or $v1, $v1, $v0
    sw $v1, 0x23C($t0)
.L800AC2D4:
    addiu $a3, $a3, 0x4
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L800AC264
     addiu $a2, $a2, 0x4
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x2
    bne $v0, $zero, .L800AC254
     addiu $t1, $t1, 0x8
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x250($a1)
    addiu $v0, $zero, -0x2
    bne $v1, $v0, .L800AC318
     nop
    ori $t5, $t5, 0x1
.L800AC318:
    lw $v0, 0x238($a1)
    lw $v1, 0x23C($a1)
    and $v0, $v0, $t5
    or $t3, $t3, $v0
    and $v1, $v1, $t5
    nor $v1, $zero, $v1
    lw $v0, 0x240($a1)
    and $t3, $t3, $v1
    and $v0, $v0, $t5
    xor $t3, $t3, $v0
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sw $t3, 0x228($a1)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    sw $t3, %lo(actorValues)($at)
    beq $a0, $t3, .L800AC3D4
     nop
    lw $v0, 0x244($a1)
    nop
    and $v0, $t3, $v0
    beq $v0, $zero, .L800AC3A4
     xor $v0, $a0, $t3
    lw $v0, 0x0($a1)
    nop
    beq $v0, $s0, .L800AC3A0
     ori $v0, $zero, 0x1
    lw $v1, 0xA8($a1)
    sllv $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0xA8($a1)
.L800AC3A0:
    xor $v0, $a0, $t3
.L800AC3A4:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AC3C0
     nop
    jal ChooseHurtReaction
     andi $a0, $a0, 0x1
    j .L800AC3F0
     nop
.L800AC3C0:
    lhu $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x8
    j .L800AC3F0
     sh $v0, 0x4($s1)
.L800AC3D4:
    lw $v0, 0x218($a1)
    lui $v1, 0x80
    or $v0, $v0, $v1
    j .L800AC3F0
     sw $v0, 0x218($a1)
.L800AC3E8:
    or $v0, $a0, $v0
    sw $v0, 0x218($v1)
.L800AC3F0:
    jal ApplyAttackDamage
     nop
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    lui $v1, 0x4
    lw $a0, 0x218($a1)
    ori $v1, $v1, 0x1
    and $v0, $a0, $v1
    bne $v0, $v1, .L800AC420
     addiu $v0, $zero, -0x3
    and $v0, $a0, $v0
    sw $v0, 0x218($a1)
.L800AC420:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x218($v1)
    nop
    andi $v0, $a0, 0x2
    bne $v0, $zero, .L800AC464
     lui $v0, 0x80
    lh $a1, 0x250($v1)
    lhu $a2, 0x220($v1)
    lh $a3, 0x248($v1)
    lh $v0, 0x24C($v1)
    addu $a0, $s1, $zero
    jal AddDamageNumber
     sw $v0, 0x10($sp)
    j .L800AC478
     nop
.L800AC464:
    and $v0, $a0, $v0
    beq $v0, $zero, .L800AC478
     nop
    jal ShowStatusFailure
     addu $a0, $s1, $zero
.L800AC478:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x6C($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800AC4A0
     nop
    jal AbsorbAttackDamage
     nop
.L800AC4A0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800AC4F4
     lui $v0, 0x51EB
    lw $a2, 0x214($v1)
    ori $v0, $v0, 0x851F
    mult $a2, $v0
    ori $a3, $zero, 0x1
    lw $a0, 0xF4($v1)
    lw $a1, 0x208($v1)
    sra $a2, $a2, 31
    mfhi $t8
    sra $v0, $t8, 5
    jal AddPendingHpMpLoss
     subu $a2, $v0, $a2
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800AC4F4:
    nop
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AC538
     lui $v0, 0x6666
    lw $a2, 0x214($v1)
    ori $v0, $v0, 0x6667
    mult $a2, $v0
    ori $a3, $zero, 0x2
    lw $a0, 0xF4($v1)
    lw $a1, 0x208($v1)
    sra $a2, $a2, 31
    mfhi $t8
    sra $v0, $t8, 2
    jal AddPendingHpMpLoss
     subu $a2, $v0, $a2
.L800AC538:
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L800AC598
     sll $v0, $s0, 1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800AC598
     sll $v0, $s0, 1
    lw $v0, 0x204($v1)
    nop
    lw $v0, 0x24($v0)
    nop
    beq $v0, $zero, .L800AC594
     ori $v0, $zero, 0xD
    lw $v1, 0x28($v1)
    nop
    bne $v1, $v0, .L800AC598
     sll $v0, $s0, 1
    jal LearnEnemySkill
     nop
.L800AC594:
    sll $v0, $s0, 1
.L800AC598:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    sw $v0, 0x8($s1)
    lw $v0, 0x224($v1)
    nop
    sb $v0, 0x2($s1)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x218($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AC5F0
     ori $v0, $zero, 0x9
    sb $v0, 0x2($s1)
.L800AC5F0:
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AC694
     nop
    lhu $v0, 0x4($s1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    ori $v0, $v0, 0x4
    andi $v0, $v0, 0xFFF7
    sh $v0, 0x4($s1)
    ori $v0, $zero, 0x1
    lw $v1, 0x7C($a0)
    sllv $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x7C($a0)
    lw $v1, 0x28($a0)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L800AC694
     sll $a0, $s0, 4
    lui $at, %hi(D_80163AB8)
    addu $at, $at, $a0
    lbu $v0, %lo(D_80163AB8)($at)
    nop
    sltiu $v0, $v0, 0x11
    beq $v0, $zero, .L800AC670
     ori $v0, $zero, 0x8
    lui $at, %hi(D_80163AB8)
    addu $at, $at, $a0
    sb $v0, %lo(D_80163AB8)($at)
.L800AC670:
    addu $a0, $s1, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $a1, $zero, -0x2
    lh $a3, 0x248($v0)
    lh $v0, 0x68($v0)
    addu $a2, $zero, $zero
    jal AddDamageNumber
     sw $v0, 0x10($sp)
.L800AC694:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800AC6B4 ChooseHurtReaction
# WHAT IT DOES: Chooses the animation the target plays for the hit.
# HOW: An enemy that comes back to life plays 57. A stopped target plays 48, a frog 5, the others their own.
# Entry: not 0: the target was dead before. Exit: nothing.
.section .text.ChooseHurtReaction, "ax", @progbits
.globl ChooseHurtReaction
ChooseHurtReaction:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800AC6E8
     sw $ra, 0x10($sp)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x208($v1)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800AC72C
     ori $v0, $zero, 0x39
    j .L800AC72C
     sw $v0, 0x224($v1)
.L800AC6E8:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x228($v1)
    nop
    andi $v0, $a0, 0x400
    bne $v0, $zero, .L800AC724
     ori $v0, $zero, 0x30
    andi $v0, $a0, 0x800
    bne $v0, $zero, .L800AC724
     ori $v0, $zero, 0x5
    jal GetTargetHurtAnimation
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800AC724:
    nop
    sw $v0, 0x224($v1)
.L800AC72C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AC73C PrepareTarget
# WHAT IT DOES: Sets the work record up for one target.
# HOW: Copies what the hit needs from the target's records and clears the results. When the statuses win
#      their chance they are copied for this target; a stone target cannot be given any. The defence, for
#      blows or for magic, is at most 512.
# Entry: the target. Exit: nothing.
.section .text.PrepareTarget, "ax", @progbits
.globl PrepareTarget
PrepareTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    sw $ra, 0x14($sp)
    lw $v0, 0x90($a0)
    lw $v1, 0x3C($a0)
    addiu $a3, $zero, -0x1
    sw $s0, 0x208($a0)
    sw $a3, 0x20C($a0)
    sw $zero, 0x21C($a0)
    sw $zero, 0x220($a0)
    sw $zero, 0x210($a0)
    sw $zero, 0x214($a0)
    sw $zero, 0x234($a0)
    sw $v0, 0x218($a0)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a2, $v0, $s0
    sw $v1, 0x260($a0)
    sll $v1, $a2, 3
    lui $at, %hi(D_800F8832)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F8832)($at)
    nop
    sw $v0, 0x224($a0)
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v0, %lo(actorValues)($at)
    nop
    sw $v0, 0x228($a0)
    lui $at, %hi(D_800F87E5)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F87E5)($at)
    nop
    sw $v0, 0x254($a0)
    lui $at, %hi(D_800F8808)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F8808)($at)
    lui $a1, %hi(battleWork)
    addiu $a1, $a1, %lo(battleWork)
    sw $v0, 0x258($a0)
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v1
    lhu $v1, %lo(D_800F8804)($at)
    addu $v0, $v0, $a1
    sw $v0, 0x200($a0)
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L800AC82C
     sw $v1, 0x25C($a0)
    sll $v0, $a2, 2
    addiu $v1, $a1, 0x2A8
    addu $v0, $v0, $v1
    j .L800AC830
     sw $v0, 0x204($a0)
.L800AC82C:
    sw $a3, 0x204($a0)
.L800AC830:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $v1, $zero, -0x1
    sw $v1, 0x248($v0)
    sw $v1, 0x24C($v0)
    jal ClearHitResult
     sw $v1, 0x250($v0)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x48($v1)
    nop
    bne $v0, $zero, .L800AC86C
     ori $v0, $zero, 0x33
    sw $v0, 0x224($v1)
.L800AC86C:
    jal RollStatusChange
     nop
    beq $v0, $zero, .L800AC8E8
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    addu $a0, $v0, $zero
    addu $a1, $v0, $zero
    addu $a3, $a0, $zero
    addiu $a2, $a0, 0xC
    sw $zero, 0x244($a0)
.L800AC89C:
    lw $v0, 0x80($a0)
    bne $a0, $a3, .L800AC8C0
     sw $v0, 0x238($a0)
    lw $v0, 0x228($a1)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800AC8C0
     nop
    sw $zero, 0x238($a1)
.L800AC8C0:
    lw $v0, 0x244($a1)
    lw $v1, 0x238($a0)
    addiu $a0, $a0, 0x4
    or $v0, $v0, $v1
    sw $v0, 0x244($a1)
    slt $v0, $a0, $a2
    beq $v0, $zero, .L800AC914
     nop
    j .L800AC89C
     nop
.L800AC8E8:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x48($v1)
    nop
    bne $v0, $zero, .L800AC914
     nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($v1)
.L800AC914:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a1, $zero, 0x1
    lw $a2, 0x23C($v0)
    lw $a0, 0x208($v0)
    jal GetStatusImmunity
     andi $a2, $a2, 0x1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x6C($v1)
    sw $v0, 0x22C($v1)
    andi $v0, $a0, 0x400
    beq $v0, $zero, .L800AC9BC
     andi $v0, $a0, 0x4
    bne $v0, $zero, .L800AC980
     addu $a0, $s0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87FC)
    addu $at, $at, $v0
    lhu $a1, %lo(D_800F87FC)($at)
    j .L800AC9A4
     ori $a2, $zero, 0x2
.L800AC980:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87FE)
    addu $at, $at, $v0
    lhu $a1, %lo(D_800F87FE)($at)
    ori $a2, $zero, 0x3
.L800AC9A4:
    jal ApplyStatBonus
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x210($v1)
.L800AC9BC:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x210($v1)
    nop
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800AC9E8
     slti $v0, $s0, 0x4
    ori $v0, $zero, 0x200
    sw $v0, 0x210($v1)
    slti $v0, $s0, 0x4
.L800AC9E8:
    bne $v0, $zero, .L800ACA10
     addiu $v0, $s0, -0x4
    sll $v0, $v0, 4
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lui $at, %hi(D_80163A54)
    addu $at, $at, $v0
    lh $v0, %lo(D_80163A54)($at)
    nop
    sw $v0, 0x20C($v1)
.L800ACA10:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800ACA24 ClearHitResult
# WHAT IT DOES: Clears what the attack does to the target.
# HOW: No statuses, no element result, no damage.
# Entry: nothing. Exit: nothing.
.section .text.ClearHitResult, "ax", @progbits
.globl ClearHitResult
ClearHitResult:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $zero, 0x238($v0)
    sw $zero, 0x23C($v0)
    sw $zero, 0x240($v0)
    sw $zero, 0x244($v0)
    sw $zero, 0x230($v0)
    jr $ra
     sw $zero, 0x214($v0)

# @routine battle 800ACA4C ShowActionFailure
# WHAT IT DOES: Shows that the action fails.
# HOW: A party member plays an animation for the kind of action and the text comes with it. For an enemy only
#      the text is shown, with its name and its number among those of that name.
# Entry: the text, -1 for none. Exit: nothing.
.section .text.ShowActionFailure, "ax", @progbits
.globl ShowActionFailure
ShowActionFailure:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    lw $v1, 0x28($v0)
    ori $s0, $zero, 0x3
    beq $v1, $s0, .L800ACAB4
     addu $s1, $a0, $zero
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L800ACA90
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800ACAAC
     nop
    j .L800ACAC8
     nop
.L800ACA90:
    ori $v0, $zero, 0xD
    beq $v1, $v0, .L800ACABC
     ori $v0, $zero, 0x14
    beq $v1, $v0, .L800ACAC4
     nop
    j .L800ACAC8
     nop
.L800ACAAC:
    j .L800ACAC8
     ori $s0, $zero, 0x38
.L800ACAB4:
    j .L800ACAC8
     ori $s0, $zero, 0x36
.L800ACABC:
    j .L800ACAC8
     ori $s0, $zero, 0x37
.L800ACAC4:
    ori $s0, $zero, 0x35
.L800ACAC8:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800ACB28
     addiu $v0, $zero, -0x1
    jal QueueAttackerScript
     addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1
    beq $s1, $v0, .L800ACB10
     ori $v0, $zero, 0x3
    jal ShowBattleText
     addu $a0, $s1, $zero
    jal QueueAttackerScript
     ori $a0, $zero, 0x3B
    ori $v0, $zero, 0x3
.L800ACB10:
    bne $s0, $v0, .L800ACB80
     nop
    jal QueueAttackerScript
     ori $a0, $zero, 0x4
    j .L800ACB80
     nop
.L800ACB28:
    beq $s1, $v0, .L800ACB80
     ori $v0, $zero, 0xFFFF
    sh $v1, 0x10($sp)
    sh $v0, 0x12($sp)
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FC3)
    addu $at, $at, $v0
    lbu $a1, %lo(D_800F5FC3)($at)
    ori $v0, $zero, 0xFF
    andi $v1, $a1, 0xFF
    beq $v1, $v0, .L800ACB6C
     nop
    sh $a1, 0x12($sp)
.L800ACB6C:
    lw $a0, 0x0($a0)
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x1
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x10
.L800ACB80:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800ACB98 CannotPayForAction
# WHAT IT DOES: Tests whether a status or too little MP stops the action, and pays the MP.
# HOW: Silence stops magic, summons and enemy skills, and an enemy's attack that costs MP. A frog can only do
#      a few things, among them magic 10. Animation 52 and units with the mark 0x400 are not tested.
# Entry: nothing. Exit: 1 when the action fails. The cost is 0 afterwards.
.section .text.CannotPayForAction, "ax", @progbits
.globl CannotPayForAction
CannotPayForAction:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    andi $v0, $v0, 0x400
    bne $v0, $zero, .L800ACD68
     addu $a3, $zero, $zero
    lw $v1, 0x20($a0)
    ori $v0, $zero, 0x34
    beq $v1, $v0, .L800ACD68
     nop
    lw $v0, 0xC8($a0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800ACC54
     addu $a1, $zero, $zero
    lw $v0, 0x28($a0)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0x1F
    beq $v0, $zero, .L800ACC54
     sll $v0, $v1, 2
    lui $at, %hi(D_800A03B0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A03B0)($at)
    nop
    jr $v0
     nop
.L800ACC34:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x38($v0)
    nop
    beq $v0, $zero, .L800ACC54
     nop
.L800ACC50:
    ori $a1, $zero, 0x1
.L800ACC54:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xC8($v1)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800ACCE8
     nop
    lw $v0, 0x28($v1)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800ACCE4
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0430)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0430)($at)
    nop
    jr $v0
     nop
.L800ACCA4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x2C($v0)
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L800ACCE8
     nop
    j .L800ACCE8
     ori $a1, $zero, 0x1
.L800ACCC8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x38($v0)
    nop
    beq $v0, $zero, .L800ACCE8
     nop
.L800ACCE4:
    ori $a1, $zero, 0x1
.L800ACCE8:
    bne $a1, $zero, .L800ACD5C
     addiu $a0, $zero, -0x1
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x0($v0)
    lw $a1, 0x38($v0)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v1
    lhu $a2, %lo(D_800F8804)($at)
    nop
    slt $v0, $a2, $a1
    bne $v0, $zero, .L800ACD48
     subu $v0, $a2, $a1
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F8804)($at)
    j .L800ACD68
     nop
.L800ACD48:
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800ACD58
     ori $v1, $zero, 0x5C
    ori $v1, $zero, 0x5B
.L800ACD58:
    addu $a0, $v1, $zero
.L800ACD5C:
    jal ShowActionFailure
     nop
    ori $a3, $zero, 0x1
.L800ACD68:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $zero, 0x38($v0)
    lw $ra, 0x10($sp)
    addu $v0, $a3, $zero
    jr $ra
     addiu $sp, $sp, 0x18

# @table battle 800A03B0 D_800A03B0
.section .rodata.D_800A03B0, "a", @progbits
.globl D_800A03B0
D_800A03B0:
    .word .L800ACC50
    .word .L800ACC50
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC50
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC50
    .word .L800ACC50
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC54
    .word .L800ACC34

# @table battle 800A0430 D_800A0430
.section .rodata.D_800A0430, "a", @progbits
.globl D_800A0430
D_800A0430:
    .word .L800ACCE8
    .word .L800ACCA4
    .word .L800ACCE4
    .word .L800ACCE8
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCA4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCE4
    .word .L800ACCC8

# @routine battle 800ACD88 IsProofAgainstAttack
# WHAT IT DOES: Says whether a unit is safe from this kind of attack.
# HOW: One flag of the unit is for magic, another for blows.
# Entry: the unit. Exit: 1 or 0.
.section .text.IsProofAgainstAttack, "ax", @progbits
.globl IsProofAgainstAttack
IsProofAgainstAttack:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x6C($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800ACDD8
     addu $v1, $zero, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F87E0)($at)
    nop
    andi $v0, $v0, 0x200
    j .L800ACE0C
     sltu $v1, $zero, $v0
.L800ACDD8:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F87E0)($at)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800ACE0C
     nop
    ori $v1, $zero, 0x1
.L800ACE0C:
    jr $ra
     addu $v0, $v1, $zero

# @routine battle 800ACE14 CannotBeHurt
# WHAT IT DOES: Says whether a unit cannot be damaged.
# HOW: It is safe from this kind of attack, peerless, or made of stone.
# Entry: the unit. Exit: 1 or 0.
.section .text.CannotBeHurt, "ax", @progbits
.globl CannotBeHurt
CannotBeHurt:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal IsProofAgainstAttack
     addu $s1, $zero, $zero
    bne $v0, $zero, .L800ACE68
     lui $v0, 0x100
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v1, %lo(actorValues)($at)
    ori $v0, $v0, 0x4000
    and $v1, $v1, $v0
    beq $v1, $zero, .L800ACE70
     addu $v0, $s1, $zero
.L800ACE68:
    ori $s1, $zero, 0x1
    addu $v0, $s1, $zero
.L800ACE70:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800ACE88 RollStatusChange
# WHAT IT DOES: Draws whether the attack's statuses work on the target.
# HOW: A chance of 252 and more always works: so does ending a frog's or a small target's state alone, and
#      haste, shield or berserk on a party member. Else a bonus is added, several targets take a third off,
#      and a repeated action halves it. Death does not work on a unit that was removed. The differences of
#      level and magic are worked out and not used.
# Entry: nothing. Exit: 1 or 0.
.section .text.RollStatusChange, "ax", @progbits
.globl RollStatusChange
RollStatusChange:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($a1)
    lw $s0, 0x8C($a1)
    lw $a0, 0x208($a1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87EA)
    addu $at, $at, $v1
    lbu $a2, %lo(D_800F87EA)($at)
    lui $at, %hi(D_800F87FE)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F87FE)($at)
    lw $v1, 0x80($a1)
    lw $v0, 0x84($a1)
    subu $a2, $a2, $a0
    or $v1, $v1, $v0
    lw $a0, 0x88($a1)
    nop
    or $s1, $v1, $a0
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x228($a0)
    nop
    andi $v0, $v1, 0x800
    bne $v0, $s1, .L800ACF30
     ori $s2, $zero, 0x1
    ori $s0, $zero, 0xFC
.L800ACF30:
    andi $v0, $v1, 0x1000
    bne $v0, $s1, .L800ACF40
     nop
    ori $s0, $zero, 0xFC
.L800ACF40:
    lw $v0, 0x208($a0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800ACF68
     lui $v0, 0x90
    ori $v0, $v0, 0x100
    and $v0, $s1, $v0
    beq $v0, $zero, .L800ACF6C
     slti $v0, $s0, 0xFC
    ori $s0, $zero, 0xFC
.L800ACF68:
    slti $v0, $s0, 0xFC
.L800ACF6C:
    beq $v0, $zero, .L800AD030
     lui $v1, 0x51EB
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0xE8($a0)
    nop
    mult $s0, $v0
    mflo $v0
    ori $v1, $v1, 0x851F
    nop
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a3
    sra $v1, $a3, 5
    subu $v1, $v1, $v0
    addu $s0, $s0, $v1
    lw $v0, 0x50($a0)
    ori $v1, $zero, 0x4
    andi $v0, $v0, 0xC
    beq $v0, $v1, .L800ACFF0
     nop
    lw $v0, 0xB8($a0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800ACFF0
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $s0, 1
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a3
    subu $s0, $a3, $v0
.L800ACFF0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xAC($v0)
    nop
    beq $v0, $zero, .L800AD010
     nop
    sra $s0, $s0, 1
.L800AD010:
    jal BattleRandomBelow
     ori $a0, $zero, 0x64
    andi $v0, $v0, 0xFF
    addiu $v0, $v0, 0x1
    slt $v0, $v0, $s0
    bne $v0, $zero, .L800AD034
     andi $v0, $s1, 0x1
    addu $s2, $zero, $zero
.L800AD030:
    andi $v0, $s1, 0x1
.L800AD034:
    beq $v0, $zero, .L800AD06C
     addu $v0, $s2, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $v1, %hi(D_800F81C8)
    lhu $v1, %lo(D_800F81C8)($v1)
    lw $v0, 0x208($v0)
    nop
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800AD06C
     addu $v0, $s2, $zero
    addu $s2, $zero, $zero
    addu $v0, $s2, $zero
.L800AD06C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AD088 ShowStatusFailure
# WHAT IT DOES: Shows a miss when the attack's statuses changed nothing.
# HOW: Only when the target is not immune to all of them and the hit has no numbers yet.
# Entry: the hit. Exit: nothing.
.section .text.ShowStatusFailure, "ax", @progbits
.globl ShowStatusFailure
ShowStatusFailure:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addu $a1, $a0, $zero
    sw $ra, 0x18($sp)
    lw $v0, 0x80($v1)
    lw $a0, 0x84($v1)
    nop
    or $v0, $v0, $a0
    lw $a0, 0x88($v1)
    lw $v1, 0x22C($v1)
    or $v0, $v0, $a0
    nor $v1, $zero, $v1
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AD0EC
     addiu $v0, $zero, -0x1
    lb $v1, 0x3($a1)
    nop
    bne $v1, $v0, .L800AD0EC
     addu $a0, $a1, $zero
    sw $v1, 0x10($sp)
    addiu $a1, $zero, -0x1
    addu $a2, $zero, $zero
    jal AddDamageNumber
     addiu $a3, $zero, -0x1
.L800AD0EC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
