# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A8E84 AttackSpecialRuleRun
# WHAT IT DOES: Carries out the attack's special rule, if it has a part to play at this moment.
# HOW: A table has a bit for each moment a rule works at. The rules are the cases of one switch: random hits,
#      stealing gil, levels, limits, removing the target, and powers that follow HP, MP, kills or the gauge.
# Entry: the moment, 0 to 5. Exit: -1 when the attack has no rule, else 0.
.section .text.AttackSpecialRuleRun, "ax", @progbits
.globl AttackSpecialRuleRun
AttackSpecialRuleRun:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $a3, 0xBC($v1)
    addiu $v0, $zero, -0x1
    beq $a3, $v0, .L800A9BF8
     nop
    sll $v0, $a3, 1
    lui $at, %hi(specialRuleMoments)
    addu $at, $at, $v0
    lhu $v0, %lo(specialRuleMoments)($at)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lw $a2, 0x0($v1)
    lui $v1, %hi(D_800F5E60)
    addiu $v1, $v1, %lo(D_800F5E60)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    sltiu $v0, $a3, 0x24
    beq $v0, $zero, .L800A9BF4
     sll $v0, $a3, 2
    lui $at, %hi(D_800A0308)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0308)($at)
    nop
    jr $v0
     nop
.L800A8F2C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xC0($v1)
    j .L800A9BF4
     sw $v0, 0xB0($v1)
.L800A8F44:
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L800A9B1C
     slti $v0, $a0, 0x4
    beq $v0, $zero, .L800A8F68
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800A8F84
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A8F68:
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A970C
     ori $v0, $zero, 0x5
    beq $a0, $v0, .L800A8F9C
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A8F84:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x90($v0)
    j .L800A9948
     lui $a0, 0x4
.L800A8F9C:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0xE0($a0)
    nop
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lw $v0, 0xB4($a0)
    ori $v1, $zero, 0x61
    sw $v1, 0x98($a0)
    addiu $v0, $v0, 0x1
    jal RestoreAnimQueuePlace
     sw $v0, 0xB4($a0)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x98($v0)
    jal AddFollowingAttack
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A8FF0:
    jal BattleRandomByte
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0xC0($a0)
    andi $v0, $v0, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A9BF4
     ori $v0, $zero, 0x60
    sw $v0, 0x2C($a0)
    jal LoadAttackData
     sw $v0, 0x98($a0)
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A902C:
    jal StartVincentTransform
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A903C:
    lui $a2, %hi(currentAttack)
    lw $a2, %lo(currentAttack)($a2)
    nop
    lw $v1, 0x208($a2)
    addiu $a1, $zero, -0x2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $v1, 0x234($a2)
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $a0, %lo(D_800F83E4)($at)
    lw $v0, 0x220($a2)
    and $v1, $v1, $a1
    sw $v1, 0x234($a2)
    addiu $v1, $zero, -0x3
    and $v0, $v0, $v1
    srl $a0, $a0, 7
    sw $v0, 0x220($a2)
    lw $v0, 0xC0($a2)
    andi $a0, $a0, 0x1
    bne $a0, $v0, .L800A9BF8
     addu $v0, $zero, $zero
    lw $v0, 0x234($a2)
    nop
    ori $v0, $v0, 0x1
    j .L800A9BF4
     sw $v0, 0x234($a2)
.L800A90B4:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800A90D0
     ori $v0, $zero, 0x5
    beq $a0, $v0, .L800A90FC
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A90D0:
    lui $v0, %hi(D_80163624)
    lhu $v0, %lo(D_80163624)($v0)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x36
    j .L800A9BF4
     sw $v0, 0xDC($v1)
.L800A90FC:
    lui $v1, %hi(D_800F83C6)
    addiu $v1, $v1, %lo(D_800F83C6)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    j .L800A9BF4
     sh $v0, 0x0($v1)
.L800A9118:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x208($v1)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800A9240
     nop
    lw $v1, 0x4($v1)
    lui $t3, %hi(party_gil)
    addiu $t3, $t3, %lo(party_gil)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sh $v0, 0x10($sp)
    lw $v1, 0x0($t3)
    andi $v0, $v0, 0xFFFF
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800A916C
     nop
    sh $v1, 0x10($sp)
.L800A916C:
    lhu $t2, 0x10($sp)
    nop
    andi $t0, $t2, 0xFFFF
    beq $t0, $zero, .L800A9240
     sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $t1, $v0, 3
    lui $at, %hi(D_800F8430)
    addu $at, $at, $t1
    lhu $a3, %lo(D_800F8430)($at)
    ori $v0, $zero, 0xFFFE
    addu $v1, $a3, $t0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A9240
     addu $a0, $a2, $zero
    ori $a1, $zero, 0x55
    ori $a2, $zero, 0x1
    addu $v0, $a3, $t2
    lui $at, %hi(D_800F8430)
    addu $at, $at, $t1
    sh $v0, %lo(D_800F8430)($at)
    lw $v0, 0x0($t3)
    addiu $a3, $sp, 0x10
    subu $v0, $v0, $t0
    jal ShowBattleTextWithValues
     sw $v0, 0x0($t3)
    j .L800A9240
     nop
.L800A91E4:
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8432)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F8432)($at)
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L800A9240
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x208($v0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800A9240
     addu $a0, $zero, $zero
    addu $a1, $a2, $zero
    ori $a2, $zero, 0xB
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A9240:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x48($a0)
    nop
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lw $v0, 0x218($a0)
    lw $v1, 0x208($a0)
    ori $v0, $v0, 0x2
    sw $v0, 0x218($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83F1)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F83F1)($at)
    j .L800A9BF4
     sw $v0, 0x224($a0)
.L800A9294:
    jal BattleRandomBelow
     ori $a0, $zero, 0x7
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x24($a1)
    andi $v0, $v0, 0xFF
    sw $v0, 0x48($a1)
    lw $a0, 0x48($a1)
    addu $v1, $v1, $v0
    addiu $a0, $a0, 0x4
    sll $a0, $a0, 3
    sw $v1, 0x24($a1)
    j .L800A9BF4
     sw $a0, 0x48($a1)
.L800A92D0:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x4($a0)
    lw $v0, 0x254($a0)
    nop
    bne $v1, $v0, .L800A9BF8
     addu $v0, $zero, $zero
    lw $v0, 0x214($a0)
    nop
    sll $v0, $v0, 3
    j .L800A9BF4
     sw $v0, 0x214($a0)
.L800A9304:
    jal ScaleDamageByOwnStatuses
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9314:
    jal ScaleDamageByDanger
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9324:
    jal ScaleDamageByDeadAllies
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9334:
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    ori $v1, $zero, 0x4
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x1A0
    lw $a3, 0x18($v0)
.L800A9350:
    nop
    srav $v0, $a3, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A9378
     nop
    lui $at, %hi(D_800F83E9)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F83E9)($at)
    addiu $a0, $a0, 0x1
    addu $a1, $a1, $v0
.L800A9378:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A9350
     addiu $a2, $a2, 0x68
    beq $a0, $zero, .L800A93BC
     nop
    div $zero, $a1, $a0
    bne $a0, $zero, .L800A93A0
     nop
    break 7
.L800A93A0:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A93B8
     lui $at, 0x8000
    bne $a1, $at, .L800A93B8
     nop
    break 6
.L800A93B8:
    mflo $a1
.L800A93BC:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    j .L800A9BF4
     sw $a1, 0x48($v0)
.L800A93CC:
    addu $s1, $zero, $zero
    addiu $a2, $zero, -0x2
    lui $a1, %hi(actorValues)
    addiu $a1, $a1, %lo(actorValues)
    addu $a0, $zero, $zero
.L800A93E0:
    lw $v1, 0x0($a1)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800A9410
     and $v0, $v1, $a2
    sw $v0, 0x0($a1)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $a0
    lw $v0, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $a0
    sw $v0, %lo(D_800F840C)($at)
.L800A9410:
    addiu $a1, $a1, 0x68
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A93E0
     addiu $a0, $a0, 0x68
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A942C:
    jal RollSlotsLimit
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A943C:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800A9458
     ori $v0, $zero, 0x5
    beq $a0, $v0, .L800A94B0
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A9458:
    addu $a0, $zero, $zero
    addu $s1, $zero, $zero
    addiu $a1, $zero, -0x1
    addu $v1, $zero, $zero
.L800A9468:
    lui $at, %hi(D_800F83E8)
    addu $at, $at, $v1
    lb $v0, %lo(D_800F83E8)($at)
    nop
    beq $v0, $a1, .L800A9484
     nop
    addiu $a0, $a0, 0x1
.L800A9484:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A9468
     addiu $v1, $v1, 0x68
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L800A9BF4
     ori $v0, $zero, 0x50
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    j .L800A9BF4
     sw $v0, 0xDC($v1)
.L800A94B0:
    jal MergePartyStats
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A94C0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a1, 0x208($v0)
    nop
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800A9540
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x13
    ori $a3, $zero, 0x1
    jal QueueBattleEvent
     sllv $a3, $a3, $a1
    j .L800A9540
     nop
.L800A94F8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a1, 0x208($v0)
    ori $v0, $zero, 0x1
    sllv $s0, $v0, $a1
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800A9528
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x13
    jal QueueBattleEvent
     addu $a3, $s0, $zero
.L800A9528:
    lui $v0, %hi(D_800F7DCC)
    addiu $v0, $v0, %lo(D_800F7DCC)
    lhu $v1, 0x0($v0)
    nop
    or $v1, $v1, $s0
    sh $v1, 0x0($v0)
.L800A9540:
    jal GetTargetHurtAnimation
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    j .L800A9BF4
     sw $v0, 0x224($v1)
.L800A9558:
    addu $a1, $zero, $zero
    addu $s1, $zero, $zero
    ori $s6, $zero, 0x1
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    sll $v1, $a2, 4
    sw $zero, 0x18($v0)
    sw $zero, 0xB4($v0)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(shown_actors)
    addu $at, $at, $v1
    lb $s4, %lo(shown_actors)($at)
    lui $at, %hi(D_800F5E60)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F5E60)($at)
    nop
    lhu $s2, 0x22($v0)
    jal GetCharacterLimitAttack
     addu $a0, $s4, $zero
    addu $s5, $v0, $zero
.L800A95B8:
    lui $at, %hi(tifaReelResults)
    addu $at, $at, $s1
    lbu $s3, %lo(tifaReelResults)($at)
    ori $a0, $zero, 0x7F
    addu $s0, $zero, $zero
    srav $v0, $s2, $s0
.L800A95D0:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A95FC
     nop
    addu $a0, $s4, $zero
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    addu $a0, $v0, $zero
    sllv $v0, $s6, $s0
    nor $v0, $zero, $v0
    j .L800A960C
     and $s2, $s2, $v0
.L800A95FC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800A95D0
     srav $v0, $s2, $s0
.L800A960C:
    beq $s3, $zero, .L800A9650
     subu $a0, $a0, $s5
    slti $v0, $a0, 0x7
    beq $v0, $zero, .L800A9650
     slti $v0, $s3, 0x2
    bne $v0, $zero, .L800A962C
     addiu $a0, $a0, 0x62
    ori $a0, $a0, 0x80
.L800A962C:
    jal AddFollowingAttack
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xB4($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0xB4($v1)
.L800A9650:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L800A95B8
     lui $a0, 0x1
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x90($v0)
    j .L800A994C
     or $v1, $v1, $a0
.L800A9678:
    addu $s1, $zero, $zero
    ori $a0, $zero, 0xFF
    addu $v1, $zero, $zero
.L800A9684:
    beq $a2, $s1, .L800A9698
     nop
    lui $at, %hi(D_800F5E68)
    addu $at, $at, $v1
    sh $a0, %lo(D_800F5E68)($at)
.L800A9698:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A9684
     addiu $v1, $v1, 0x34
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A96B0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    j .L800A9900
     ori $a2, $zero, 0xF
.L800A96C0:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $a0, $a2, $zero
    lw $a1, 0xC0($v0)
    j .L800A9908
     ori $a2, $zero, 0x10
.L800A96D8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $a0, $a2, $zero
    lw $a1, 0xC0($v0)
    j .L800A9908
     ori $a2, $zero, 0x1
.L800A96F0:
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A970C
     ori $v0, $zero, 0x5
    beq $a0, $v0, .L800A974C
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A970C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a1, 0x208($v0)
    nop
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lui $v0, %hi(D_800F7DE0)
    addiu $v0, $v0, %lo(D_800F7DE0)
    ori $v1, $zero, 0x1
    lhu $a0, 0x0($v0)
    sllv $v1, $v1, $a1
    or $a0, $a0, $v1
    j .L800A9BF4
     sh $a0, 0x0($v0)
.L800A974C:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0xC0($v0)
    lw $a1, 0x18($v0)
    sw $v1, 0x98($v0)
    lw $a0, 0x98($v0)
    lw $v1, 0xB4($v0)
    sw $a1, 0xEC($v0)
    addiu $v1, $v1, 0x1
    jal AddFollowingAttack
     sw $v1, 0xB4($v0)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    j .L800A98A0
     lui $v1, 0x8
.L800A978C:
    jal IsFrontOrBackAttack
     nop
    beq $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x208($a0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A9BF4
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A97EC
     ori $v1, $zero, 0x31
    ori $v1, $zero, 0x32
.L800A97EC:
    lw $v0, 0x208($a0)
    sw $v1, 0x224($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    xori $v0, $v0, 0x40
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F83E4)($at)
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9830:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $a2, 0x18($a1)
    nop
    andi $v0, $a2, 0xF
    beq $v0, $zero, .L800A9854
     ori $a0, $zero, 0x3F0
    ori $a0, $zero, 0xF
.L800A9854:
    lui $v0, %hi(dead_actors)
    lhu $v0, %lo(dead_actors)($v0)
    lui $v1, %hi(targetable_actors)
    lhu $v1, %lo(targetable_actors)($v1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    and $v1, $v1, $a0
    nor $v0, $zero, $a2
    and $v1, $v1, $v0
    lw $a0, 0xC0($a1)
    lw $v0, 0xB4($a1)
    sw $v1, 0xEC($a1)
    addiu $v0, $v0, 0x1
    sw $v0, 0xB4($a1)
    jal AddFollowingAttack
     sw $a0, 0x98($a1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lui $v1, 0x28
.L800A98A0:
    lw $v0, 0x90($a0)
    ori $v1, $v1, 0x1000
    or $v0, $v0, $v1
    j .L800A9BF4
     sw $v0, 0x90($a0)
.L800A98B4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a1, 0x208($v0)
    nop
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
    lui $a0, %hi(D_800F7DCC)
    addiu $a0, $a0, %lo(D_800F7DCC)
    lhu $v1, 0x0($a0)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    j .L800A9BF4
     sh $v1, 0x0($a0)
.L800A98F4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0xC
.L800A9900:
    lw $a1, 0xC0($v0)
    lw $a0, 0x208($v0)
.L800A9908:
    jal ChangeStatBonus
     addiu $a1, $a1, -0x64
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9918:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800A9934
     ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A9954
     ori $v0, $zero, 0x33
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9934:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x90($v0)
    lui $a0, 0x100
.L800A9948:
    or $v1, $v1, $a0
.L800A994C:
    j .L800A9BF4
     sw $v1, 0x90($v0)
.L800A9954:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    j .L800A9BF4
     sw $v0, 0x224($v1)
.L800A9964:
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F5BF4)($at)
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    sll $v0, $a0, 1
    lw $v1, 0xC4($a1)
    addu $v0, $v0, $a0
    mult $v1, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    mflo $v1
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F8410)($at)
    nop
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800A99CC
     nop
    break 7
.L800A99CC:
    mflo $v0
    j .L800A9A64
     addiu $v0, $v0, 0x1
.L800A99D8:
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BF6)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F5BF6)($at)
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    sll $v0, $a0, 1
    lw $v1, 0xC4($a1)
    addu $v0, $v0, $a0
    mult $v1, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    mflo $v1
    lui $at, %hi(D_800F840A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F840A)($at)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A9A40
     nop
    break 7
.L800A9A40:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A9A58
     lui $at, 0x8000
    bne $v1, $at, .L800A9A58
     nop
    break 6
.L800A9A58:
    mflo $v0
    nop
    addiu $v0, $v0, 0x1
.L800A9A64:
    j .L800A9BF4
     sw $v0, 0x48($a1)
.L800A9A6C:
    jal ScaleDamageByWeaponAp
     nop
    j .L800A9BF8
     addu $v0, $zero, $zero
.L800A9A7C:
    lw $v0, 0x0($v1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lhu $v0, 0x24($v0)
    lw $v1, 0xC4($a0)
    srl $v0, $v0, 7
    mult $v0, $v1
    mflo $v0
    bgez $v0, .L800A9AA8
     nop
    addiu $v0, $v0, 0xF
.L800A9AA8:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0xA
    j .L800A9BF4
     sw $v0, 0x48($a0)
.L800A9AB8:
    lbu $v0, 0x5($v1)
    lhu $v1, 0xA($v1)
    addiu $v0, $v0, 0x1
    mult $v1, $v0
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    mflo $t0
    lw $v1, 0xC4($a0)
    sra $v0, $t0, 4
    mult $v0, $v1
    mflo $v0
    bgez $v0, .L800A9AF0
     nop
    addiu $v0, $v0, 0xF
.L800A9AF0:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x1
    j .L800A9BF4
     sw $v0, 0x48($a0)
.L800A9B00:
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L800A9B1C
     ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A9B50
     addu $v0, $zero, $zero
    j .L800A9BF8
     nop
.L800A9B1C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    j .L800A9BF4
     sw $v0, 0x218($v1)
.L800A9B50:
    lui $a2, %hi(currentAttack)
    lw $a2, %lo(currentAttack)($a2)
    nop
    lw $a1, 0x208($a2)
    nop
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800A9BF8
     addu $v0, $zero, $zero
    ori $v1, $zero, 0x1
    lui $a0, %hi(D_800F7DE0)
    addiu $a0, $a0, %lo(D_800F7DE0)
    lhu $v0, 0x0($a0)
    sllv $v1, $v1, $a1
    or $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lw $v0, 0x208($a2)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5BE1)($at)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x208($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8438)
    addu $at, $at, $v0
    sw $zero, %lo(D_800F8438)($at)
.L800A9BF4:
    addu $v0, $zero, $zero
.L800A9BF8:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @table battle 800A0308 D_800A0308
.section .rodata.D_800A0308, "a", @progbits
.globl D_800A0308
D_800A0308:
    .word .L800A8F2C
    .word .L800A8F44
    .word .L800A8FF0
    .word .L800A902C
    .word .L800A903C
    .word .L800A90B4
    .word .L800A9118
    .word .L800A91E4
    .word .L800A9294
    .word .L800A92D0
    .word .L800A9304
    .word .L800A9314
    .word .L800A9324
    .word .L800A9334
    .word .L800A93CC
    .word .L800A942C
    .word .L800A943C
    .word .L800A94C0
    .word .L800A94F8
    .word .L800A9558
    .word .L800A9678
    .word .L800A96B0
    .word .L800A96C0
    .word .L800A96D8
    .word .L800A96F0
    .word .L800A978C
    .word .L800A9830
    .word .L800A98B4
    .word .L800A98F4
    .word .L800A9918
    .word .L800A9964
    .word .L800A99D8
    .word .L800A9A6C
    .word .L800A9A7C
    .word .L800A9AB8
    .word .L800A9B00

# @routine battle 800A9C24 RollSlotsLimit
# WHAT IT DOES: Finds the attack the three slot reels stand for.
# HOW: Rows 1 to 6 of the table give attacks 105 to 110, and reels that fit no row give 111. Row 0 throws a
#      toy: four random numbers and the level decide which of sixteen. The attack is loaded, but the animation
#      stays.
# Entry: nothing. Exit: nothing; the attack is in the work record and costs no MP.
.section .text.RollSlotsLimit, "ax", @progbits
.globl RollSlotsLimit
RollSlotsLimit:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $a1, %hi(slotResults)
    addiu $a1, $a1, %lo(slotResults)
    addu $a0, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $a2, 0x0($a1)
.L800A9C48:
    lui $at, %hi(slotReelRows)
    addu $at, $at, $a0
    lbu $v0, %lo(slotReelRows)($at)
    nop
    bne $a2, $v0, .L800A9C98
     nop
    lbu $v1, 0x1($a1)
    lui $at, %hi(D_800E7BA5)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800E7BA5)($at)
    nop
    bne $v1, $v0, .L800A9C98
     nop
    lbu $v1, 0x2($a1)
    lui $at, %hi(D_800E7BA6)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800E7BA6)($at)
    nop
    beq $v1, $v0, .L800A9CA8
     nop
.L800A9C98:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L800A9C48
     addiu $a0, $a0, 0x3
.L800A9CA8:
    beq $s1, $zero, .L800A9CC0
     addiu $v0, $s1, 0x68
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    j .L800A9D50
     sw $v0, 0x2C($v1)
.L800A9CC0:
    ori $s0, $zero, 0x4
.L800A9CC4:
    jal BattleRandomBelow
     ori $a0, $zero, 0xA
    andi $v0, $v0, 0xFF
    jal NextRandomStream
     addu $s0, $s0, $v0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800A9CC4
     lui $v0, 0x30C3
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x4($a0)
    ori $v0, $v0, 0xC31
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $a3
    sra $v0, $a3, 2
    subu $v0, $v0, $v1
    addu $s0, $s0, $v0
    srl $v0, $s0, 31
    addu $v0, $s0, $v0
    sra $s0, $v0, 1
    addiu $s0, $s0, -0x4
    bgez $s0, .L800A9D34
     slti $v0, $s0, 0x10
    addu $s0, $zero, $zero
    slti $v0, $s0, 0x10
.L800A9D34:
    bne $v0, $zero, .L800A9D44
     addiu $v0, $s0, 0x38
    ori $s0, $zero, 0xF
    addiu $v0, $s0, 0x38
.L800A9D44:
    sw $v0, 0x2C($a0)
    ori $v0, $zero, 0x3
    sw $v0, 0x28($a0)
.L800A9D50:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x2C($v0)
    lw $s0, 0x20($v0)
    ori $v1, $zero, 0xFF
    sw $v1, 0x50($v0)
    jal LoadAttackData
     sw $a0, 0x98($v0)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $s0, 0x20($v0)
    sw $zero, 0x38($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A9DA0 MergePartyStats
# WHAT IT DOES: Joins the party into one giant with the values of all.
# HOW: Adds up eight values, HP and MP of the members. The eight are averaged, changed by a percentage from a
#      table and cut off at 255; HP and MP are cut off at the attacker's own limits. The others are taken out.
# Entry: nothing. Exit: nothing; the attacker's record is changed.
.section .text.MergePartyStats, "ax", @progbits
.globl MergePartyStats
MergePartyStats:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x68
    sw $s2, 0x48($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x50($sp)
    addu $s4, $zero, $zero
    sw $s5, 0x54($sp)
    addu $s5, $zero, $zero
    sw $s6, 0x58($sp)
    addu $s6, $zero, $zero
    sw $s7, 0x5C($sp)
    addu $s7, $zero, $zero
    sw $s1, 0x44($sp)
    ori $s1, $zero, 0x7
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s3, 0x4C($sp)
    sw $s0, 0x40($sp)
    lw $s3, 0x0($v0)
    addiu $v1, $sp, 0x2C
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E76)
    addu $at, $at, $v0
    lhu $fp, %lo(D_800F5E76)($at)
    lui $at, %hi(D_800F5E74)
    addu $at, $at, $v0
    lhu $t0, %lo(D_800F5E74)($at)
.L800A9E20:
    sw $zero, 0x0($v1)
    addiu $s1, $s1, -0x1
    bgez $s1, .L800A9E20
     addiu $v1, $v1, -0x4
    addu $s1, $zero, $zero
    ori $t2, $zero, 0x1
    lui $t1, %hi(D_800F7DD2)
    addiu $t1, $t1, %lo(D_800F7DD2)
    addu $s0, $zero, $zero
.L800A9E44:
    lui $at, %hi(D_800F83E8)
    addu $at, $at, $s0
    lb $v1, %lo(D_800F83E8)($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A9FC0
     nop
    lui $at, %hi(D_800F83ED)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F83ED)($at)
    lw $v0, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $at, %hi(D_800F83EE)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F83EE)($at)
    lw $v0, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lui $at, %hi(D_800F8400)
    addu $at, $at, $s0
    lhu $v1, %lo(D_800F8400)($at)
    lw $v0, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lui $at, %hi(D_800F8402)
    addu $at, $at, $s0
    lhu $v1, %lo(D_800F8402)($at)
    lw $v0, 0x1C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x1C($sp)
    lui $at, %hi(D_800F83EF)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F83EF)($at)
    lw $v0, 0x20($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lui $at, %hi(D_800F842D)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F842D)($at)
    lw $v0, 0x24($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lui $at, %hi(D_800F83F4)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F83F4)($at)
    lw $v0, 0x28($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x28($sp)
    lui $at, %hi(D_800F83F5)
    addu $at, $at, $s0
    lbu $v1, %lo(D_800F83F5)($at)
    lw $v0, 0x2C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F840C)($at)
    lui $at, %hi(D_800F8408)
    addu $at, $at, $s0
    lhu $v1, %lo(D_800F8408)($at)
    addu $s4, $s4, $v0
    addu $s5, $s5, $v1
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s0
    lw $v0, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840A)
    addu $at, $at, $s0
    lhu $v1, %lo(D_800F840A)($at)
    addu $s6, $s6, $v0
    beq $s3, $s1, .L800A9FAC
     addu $s7, $s7, $v1
    ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x13
    sllv $a3, $t2, $s1
    sw $t0, 0x30($sp)
    sw $t1, 0x34($sp)
    jal QueueBattleEvent
     sw $t2, 0x38($sp)
    lw $t2, 0x38($sp)
    lw $t1, 0x34($sp)
    lw $t0, 0x30($sp)
.L800A9FAC:
    addiu $s2, $s2, 0x1
    lhu $v0, 0x0($t1)
    sllv $v1, $t2, $s1
    or $v0, $v0, $v1
    sh $v0, 0x0($t1)
.L800A9FC0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A9E44
     addiu $s0, $s0, 0x68
    addu $s1, $zero, $zero
    lui $a2, 0x51EB
    ori $a2, $a2, 0x851F
    ori $a3, $zero, 0xFF
    addiu $a1, $sp, 0x10
.L800A9FE4:
    lw $v0, 0x0($a1)
    nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L800A9FFC
     nop
    break 7
.L800A9FFC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L800AA014
     lui $at, 0x8000
    bne $v0, $at, .L800AA014
     nop
    break 6
.L800AA014:
    mflo $v0
    lui $at, %hi(mergeStatPercents)
    addu $at, $at, $s1
    lb $a0, %lo(mergeStatPercents)($at)
    nop
    mult $v0, $a0
    mflo $a0
    nop
    nop
    mult $a0, $a2
    sw $v0, 0x0($a1)
    sra $a0, $a0, 31
    mfhi $t3
    sra $v1, $t3, 5
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    sw $v0, 0x0($a1)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800AA068
     nop
    sw $a3, 0x0($a1)
.L800AA068:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800A9FE4
     addiu $a1, $a1, 0x4
    slt $v0, $fp, $s4
    beq $v0, $zero, .L800AA088
     slt $v0, $fp, $s6
    addu $s4, $fp, $zero
.L800AA088:
    beq $v0, $zero, .L800AA094
     slt $v0, $t0, $s5
    addu $s6, $fp, $zero
.L800AA094:
    beq $v0, $zero, .L800AA0A0
     slt $v0, $t0, $s7
    addu $s5, $t0, $zero
.L800AA0A0:
    beq $v0, $zero, .L800AA0AC
     sll $s0, $s3, 1
    addu $s7, $t0, $zero
.L800AA0AC:
    addu $s0, $s0, $s3
    sll $s0, $s0, 2
    addu $s0, $s0, $s3
    lw $v0, 0x10($sp)
    sll $v1, $s0, 3
    lui $at, %hi(D_800F83ED)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83ED)($at)
    lw $v0, 0x14($sp)
    lui $at, %hi(D_800F83EE)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83EE)($at)
    lw $v0, 0x18($sp)
    lui $at, %hi(D_800F8400)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F8400)($at)
    lw $v0, 0x1C($sp)
    lui $at, %hi(D_800F8402)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F8402)($at)
    lw $v0, 0x20($sp)
    ori $a0, $zero, 0x2
    lui $at, %hi(D_800F83EF)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83EF)($at)
    lw $v0, 0x24($sp)
    addu $a1, $s3, $zero
    lui $at, %hi(D_800F842D)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F842D)($at)
    lw $v0, 0x28($sp)
    ori $a2, $zero, 0x18
    lui $at, %hi(D_800F83F4)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83F4)($at)
    lw $v0, 0x2C($sp)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v1
    sw $s4, %lo(D_800F840C)($at)
    lui $at, %hi(D_800F8408)
    addu $at, $at, $v1
    sh $s5, %lo(D_800F8408)($at)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    sw $s6, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840A)
    addu $at, $at, $v1
    sh $s7, %lo(D_800F840A)($at)
    lui $at, %hi(D_800F83F5)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F83F5)($at)
    jal QueueBattleEvent
     ori $a3, $zero, 0x1
    sll $s0, $s0, 2
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800F5E65)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5E65)($at)
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine battle 800AA1C8 StartVincentTransform
# WHAT IT DOES: Turns Vincent into the monster of his limit break.
# HOW: Berserk, confusion and frog end, an action without a command is queued for him at once, and each of the
#      four forms has its own changes of his values. He gets all his HP back.
# Entry: the form in the rule's parameter. Exit: nothing.
.section .text.StartVincentTransform, "ax", @progbits
.globl StartVincentTransform
StartVincentTransform:
    addiu $sp, $sp, -0x28
    lui $a0, 0xFF7F
    ori $a0, $a0, 0xF7BF
    addu $a1, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $a2, $zero, -0x1
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $s0, 0x0($v0)
    addu $a3, $zero, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $s1, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F83E4)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    lw $v1, %lo(actorValues)($at)
    ori $v0, $v0, 0x10
    and $v1, $v1, $a0
    lui $at, %hi(actorValues)
    addu $at, $at, $s1
    sw $v1, %lo(actorValues)($at)
    sll $v1, $s0, 4
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s1
    sw $v0, %lo(D_800F83E4)($at)
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE1)($at)
    addu $a0, $s0, $zero
    ori $v0, $v0, 0x8
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5BE1)($at)
    jal QueueBattleCommand
     sw $zero, 0x10($sp)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xC0($v1)
    lui $at, %hi(D_800F83AB)
    sb $v0, %lo(D_800F83AB)($at)
    lw $v1, 0xC0($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AA338
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800AA2B8
     nop
    beq $v1, $zero, .L800AA2D4
     addu $a0, $s0, $zero
    j .L800AA3D4
     sll $v0, $s0, 1
.L800AA2B8:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AA390
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AA3B0
     addu $a0, $s0, $zero
    j .L800AA3D4
     sll $v0, $s0, 1
.L800AA2D4:
    ori $a1, $zero, 0x14
    jal ChangeStatBonus
     ori $a2, $zero, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x32
    jal ChangeStatBonus
     ori $a2, $zero, 0x20
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s1
    lw $v1, %lo(D_800F8410)($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $v1, 0xCCCC
    ori $v1, $v1, 0xCCCD
    multu $v0, $v1
    mfhi $t0
    srl $v0, $t0, 3
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s1
    sw $v0, %lo(D_800F8410)($at)
    j .L800AA3D4
     sll $v0, $s0, 1
.L800AA338:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x32
    jal ChangeStatBonus
     ori $a2, $zero, 0x4
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x46
    jal ChangeStatBonus
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x14
    jal ChangeStatBonus
     ori $a2, $zero, 0x20
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F8410)($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s1
    sw $v0, %lo(D_800F8410)($at)
    j .L800AA3D4
     sll $v0, $s0, 1
.L800AA390:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x32
    jal ChangeStatBonus
     ori $a2, $zero, 0x4
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x32
    j .L800AA3C8
     ori $a2, $zero, 0x10
.L800AA3B0:
    ori $a1, $zero, 0x64
    jal ChangeStatBonus
     ori $a2, $zero, 0x4
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x64
    ori $a2, $zero, 0x8
.L800AA3C8:
    jal ChangeStatBonus
     nop
    sll $v0, $s0, 1
.L800AA3D4:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v1, $v0, 3
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E76)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F5E76)($at)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F8410)($at)
    nop
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L800AA41C
     nop
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    sw $a0, %lo(D_800F8410)($at)
.L800AA41C:
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F840C)($at)
    jal UpdateActorTimeSteps
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x2
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x18
    jal QueueBattleEvent
     ori $a3, $zero, 0x1
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800AA468 ScaleDamageByOwnStatuses
# WHAT IT DOES: Rule: the damage grows with the statuses the attacker suffers from.
# HOW: Near death, poison, sadness, silence, slowness and darkness count once each; turning to stone and a
#      death sentence count twice. The damage is multiplied by the sum and one more.
# Entry: nothing. Exit: nothing.
.section .text.ScaleDamageByOwnStatuses, "ax", @progbits
.globl ScaleDamageByOwnStatuses
ScaleDamageByOwnStatuses:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $a0, 0x0($v0)
    lw $s1, 0xC8($v0)
    jal IsActorNearDeath
     nop
    beq $v0, $zero, .L800AA49C
     nop
    ori $s1, $s1, 0x2
.L800AA49C:
    lui $a0, 0x400
    ori $a0, $a0, 0x29A
    jal CountBits
     and $a0, $s1, $a0
    addu $s0, $v0, $zero
    lui $a0, 0x20
    ori $a0, $a0, 0x2000
    jal CountBits
     and $a0, $s1, $a0
    sll $v0, $v0, 1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addu $s0, $s0, $v0
    lw $v0, 0x214($v1)
    addiu $s0, $s0, 0x1
    mult $v0, $s0
    mflo $a1
    sw $a1, 0x214($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AA4FC ScaleDamageByDanger
# WHAT IT DOES: Rule: the damage grows when the attacker is in danger.
# HOW: Twice as much near death, four times under a death sentence, eight times with both.
# Entry: nothing. Exit: nothing.
.section .text.ScaleDamageByDanger, "ax", @progbits
.globl ScaleDamageByDanger
ScaleDamageByDanger:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $a0, 0x0($v0)
    jal IsActorNearDeath
     ori $s0, $zero, 0x1
    beq $v0, $zero, .L800AA528
     nop
    ori $s0, $zero, 0x2
.L800AA528:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0xC8($a0)
    lui $v1, 0x20
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AA54C
     nop
    sll $s0, $s0, 2
.L800AA54C:
    lw $v0, 0x214($a0)
    nop
    mult $v0, $s0
    mflo $a1
    sw $a1, 0x214($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AA574 ScaleDamageByWeaponAp
# WHAT IT DOES: Rule: the power follows the AP of the materia in the attacker's weapon.
# HOW: Adds the AP of the eight places; one materia counts at most what its last level needs. Each 10000 AP
#      give a sixteenth of the base power.
# Entry: nothing. Exit: nothing.
.section .text.ScaleDamageByWeaponAp, "ax", @progbits
.globl ScaleDamageByWeaponAp
ScaleDamageByWeaponAp:
    addu $t2, $zero, $zero
    addu $t1, $zero, $zero
    addiu $t5, $zero, -0x1
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $t4, %hi(materia_records)
    addiu $t4, $t4, %lo(materia_records)
    lw $v1, 0x0($v0)
    ori $t3, $zero, 0xFFFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E60)
    addu $at, $at, $v0
    lw $t0, %lo(D_800F5E60)($at)
.L800AA5B8:
    nop
    lw $v1, 0x40($t0)
    nop
    beq $v1, $t5, .L800AA62C
     srl $a3, $v1, 8
    addu $a2, $zero, $zero
    addu $a1, $zero, $zero
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $t4
.L800AA5E8:
    lhu $v1, 0x0($a0)
    nop
    beq $v1, $t3, .L800AA608
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $a2, $v0, 2
.L800AA608:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800AA5E8
     addiu $a0, $a0, 0x2
    slt $v0, $a2, $a3
    beq $v0, $zero, .L800AA628
     nop
    addu $a3, $a2, $zero
.L800AA628:
    addu $t2, $t2, $a3
.L800AA62C:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x8
    bne $v0, $zero, .L800AA5B8
     addiu $t0, $t0, 0x4
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    mult $t2, $v0
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    sra $v1, $t2, 31
    lw $a0, 0xC4($a1)
    mfhi $t6
    sra $v0, $t6, 12
    subu $v0, $v0, $v1
    mult $v0, $a0
    mflo $v0
    bgez $v0, .L800AA678
     nop
    addiu $v0, $v0, 0xF
.L800AA678:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x1
    jr $ra
     sw $v0, 0x48($a1)

# @routine battle 800AA688 ScaleDamageByDeadAllies
# WHAT IT DOES: Rule: the damage grows with the number of dead party members.
# HOW: Multiplies it by that number and one more.
# Entry: nothing. Exit: nothing.
.section .text.ScaleDamageByDeadAllies, "ax", @progbits
.globl ScaleDamageByDeadAllies
ScaleDamageByDeadAllies:
    ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800AA694:
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AA6B4
     nop
    addiu $a1, $a1, 0x1
.L800AA6B4:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800AA694
     addiu $v1, $v1, 0x68
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x214($v1)
    nop
    mult $v0, $a1
    mflo $a2
    jr $ra
     sw $a2, 0x214($v1)
