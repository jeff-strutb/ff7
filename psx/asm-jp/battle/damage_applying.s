# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AD0FC ApplyAttackDamage
# WHAT IT DOES: Takes the damage from the target or gives it, and fills the limit gauge of a member that is hurt.
# HOW: A target whose HP reach 0 dies, and a morphing attack turns it into an item. The gauge grows with the
#      damage as a share of the most HP: twice as fast in fury, half as fast in sadness. It fills only when an
#      enemy did it, and not in another form. A divisor of 0 gives error 34.
# Entry: nothing. Exit: nothing.
.section .text.ApplyAttackDamage, "ax", @progbits
.globl ApplyAttackDamage
ApplyAttackDamage:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x208($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(actorValues)
    addiu $v1, $v1, %lo(actorValues)
    addu $s1, $v0, $v1
    lw $v0, 0x220($a0)
    lw $a1, 0x214($a0)
    nop
    beq $a1, $zero, .L800AD308
     andi $s2, $v0, 0x1
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AD178
     addu $a3, $s2, $zero
    lhu $a0, 0x28($s1)
    lhu $a2, 0x2A($s1)
    jal AddOrSubtractClamped
     addu $a3, $s2, $zero
    j .L800AD308
     sh $v0, 0x28($s1)
.L800AD178:
    lw $s0, 0x2C($s1)
    lw $a2, 0x30($s1)
    jal AddOrSubtractClamped
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800AD1C8
     sw $v0, 0x2C($s1)
    beq $s0, $zero, .L800AD1C8
     nop
    lw $v0, 0x0($s1)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $v0, 0x1
    sw $v0, 0x0($s1)
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800AD1C8
     nop
    jal MorphTargetIntoItem
     nop
.L800AD1C8:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x208($a0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800AD308
     nop
    lw $v0, 0x0($a0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800AD308
     nop
    bne $s2, $zero, .L800AD308
     nop
    lw $a1, 0x204($a0)
    nop
    lbu $v0, 0x5($a1)
    nop
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800AD308
     sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800AD308
     nop
    lw $v0, 0x1C($a1)
    lhu $a2, 0x8($a1)
    bne $v0, $zero, .L800AD264
     ori $a3, $zero, 0x100
    jal BattleErrorSet
     ori $a0, $zero, 0x22
    j .L800AD308
     nop
.L800AD264:
    lw $v1, 0x214($a0)
    lw $a1, 0x228($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lw $v0, 0x30($s1)
    andi $a0, $a1, 0x20
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800AD298
     nop
    break 7
.L800AD298:
    mflo $v1
    beq $a0, $zero, .L800AD2AC
     andi $v0, $a1, 0x10
    j .L800AD2B8
     ori $a3, $zero, 0x200
.L800AD2AC:
    beq $v0, $zero, .L800AD2BC
     mult $v1, $a3
    ori $a3, $zero, 0x80
.L800AD2B8:
    mult $v1, $a3
.L800AD2BC:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x204($v0)
    mflo $v1
    lw $v0, 0x1C($a0)
    nop
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800AD2E8
     nop
    break 7
.L800AD2E8:
    mflo $v0
    nop
    addu $a2, $a2, $v0
    slti $v0, $a2, 0x100
    bne $v0, $zero, .L800AD304
     nop
    ori $a2, $zero, 0xFF
.L800AD304:
    sh $a2, 0x8($a0)
.L800AD308:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800AD324 AddPendingHpMpLoss
# WHAT IT DOES: Notes HP or MP a unit is to gain after the round.
# HOW: Never more than the target had. When the attack heals, the unit loses them instead.
# Entry: the unit, whom the points come from, how many, 1 for MP and 2 for HP or both. Exit: nothing.
.section .text.AddPendingHpMpLoss, "ax", @progbits
.globl AddPendingHpMpLoss
AddPendingHpMpLoss:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x220($v1)
    nop
    andi $t0, $v0, 0x1
    andi $v0, $a3, 0x1
    beq $v0, $zero, .L800AD3A8
     andi $v0, $a3, 0x2
    lw $v0, 0x208($v1)
    nop
    bne $a1, $v0, .L800AD370
     nop
    lw $v1, 0x25C($v1)
    nop
    slt $v0, $v1, $a2
    beq $v0, $zero, .L800AD370
     nop
    addu $a2, $v1, $zero
.L800AD370:
    beq $t0, $zero, .L800AD37C
     sll $v1, $a0, 4
    subu $a2, $zero, $a2
.L800AD37C:
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FE4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F5FE4)($at)
    nop
    subu $v0, $v0, $a2
    lui $at, %hi(D_800F5FE4)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F5FE4)($at)
    andi $v0, $a3, 0x2
.L800AD3A8:
    beq $v0, $zero, .L800AD418
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x208($v1)
    nop
    bne $a1, $v0, .L800AD3E4
     nop
    lw $v1, 0x258($v1)
    nop
    slt $v0, $v1, $a2
    beq $v0, $zero, .L800AD3E4
     nop
    addu $a2, $v1, $zero
.L800AD3E4:
    beq $t0, $zero, .L800AD3F0
     sll $v1, $a0, 4
    subu $a2, $zero, $a2
.L800AD3F0:
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FE0)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F5FE0)($at)
    nop
    subu $v0, $v0, $a2
    lui $at, %hi(D_800F5FE0)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F5FE0)($at)
.L800AD418:
    jr $ra
     nop

# @routine battle 800AD420 AbsorbAttackDamage
# WHAT IT DOES: Gives the attacker of the round what it absorbs.
# HOW: HP or MP, as the attack works on; with DRAINS_ONE_KIND clear it is both.
# Entry: nothing. Exit: nothing.
.section .text.AbsorbAttackDamage, "ax", @progbits
.globl AbsorbAttackDamage
AbsorbAttackDamage:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x220($v1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AD448
     ori $t0, $zero, 0x2
    ori $t0, $zero, 0x1
.L800AD448:
    lw $a3, 0x6C($v1)
    lw $a0, 0xF4($v1)
    lw $a1, 0x208($v1)
    lw $a2, 0x214($v1)
    andi $a3, $a3, 0x20
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    andi $a3, $a3, 0x3
    jal AddPendingHpMpLoss
     or $a3, $t0, $a3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
