# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B0378 CheckPhysicalHit
# WHAT IT DOES: Test: whether a blow hits.
# HOW: The chance is the attack's own with a quarter of the attacker's speed and its evasion, less the
#      target's. A hit from behind, on a target that cannot move, with an element that works in a special
#      way, or on one that covers always lands, and it ends sleep, confusion and control. Luck of the attacker
#      makes it certain; luck of a party member that an enemy aims at makes it miss.
# Entry: nothing. Exit: nothing; a miss is marked in the work record.
.section .text.CheckPhysicalHit, "ax", @progbits
.globl CheckPhysicalHit
CheckPhysicalHit:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(actorValues)
    addiu $v1, $v1, %lo(actorValues)
    jal CheckAttackFromBehind
     addu $s1, $v0, $v1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x234($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B03E4
     addiu $s0, $zero, -0x1
    ori $s0, $zero, 0xFF
.L800B03E4:
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x63
    beq $v0, $zero, .L800B03FC
     lui $v0, 0x240
    ori $s0, $zero, 0xFF
.L800B03FC:
    lw $a0, 0x228($v1)
    ori $v0, $v0, 0x4445
    and $v0, $a0, $v0
    beq $v0, $zero, .L800B0488
     andi $v0, $a0, 0x4
    beq $v0, $zero, .L800B0428
     nop
    lw $v0, 0x23C($v1)
    nop
    ori $v0, $v0, 0x4
    sw $v0, 0x23C($v1)
.L800B0428:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x228($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800B0460
     nop
    lw $v0, 0x23C($v1)
    nop
    ori $v0, $v0, 0x40
    sw $v0, 0x23C($v1)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
.L800B0460:
    nop
    lw $v0, 0x228($v1)
    lui $a0, 0x40
    and $v0, $v0, $a0
    beq $v0, $zero, .L800B0488
     ori $s0, $zero, 0xFF
    lw $v0, 0x23C($v1)
    nop
    or $v0, $v0, $a0
    sw $v0, 0x23C($v1)
.L800B0488:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x218($a0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B04AC
     nop
    ori $s0, $zero, 0xFF
.L800B04AC:
    lw $a0, 0x0($a0)
    lbu $a1, 0x14($s1)
    jal ApplyStatBonus
     ori $a2, $zero, 0x5
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    bgez $v0, .L800B04D0
     nop
    addiu $v0, $v0, 0x3
.L800B04D0:
    lw $a0, 0x0($v1)
    lw $v1, 0x260($v1)
    sra $v0, $v0, 2
    jal GetActorEvade
     addu $s2, $v1, $v0
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $a0, 0x208($v1)
    jal GetActorEvade
     addu $s1, $v0, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L800B051C
     nop
    addu $a0, $s2, $s1
    jal LowerChanceByFury
     subu $a0, $a0, $v1
    addu $s0, $v0, $zero
.L800B051C:
    bgtz $s0, .L800B0528
     nop
    ori $s0, $zero, 0x1
.L800B0528:
    jal BattleRandomBelow
     ori $a0, $zero, 0x64
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $a0, 0x0($a1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F87F1)
    addu $at, $at, $v1
    lbu $v1, %lo(D_800F87F1)($at)
    addu $a2, $v0, $zero
    srl $v1, $v1, 2
    slt $v1, $a2, $v1
    beq $v1, $zero, .L800B0580
     slti $v0, $a0, 0x4
    j .L800B05D0
     ori $s0, $zero, 0xFF
.L800B0580:
    bne $v0, $zero, .L800B05D0
     nop
    lw $v1, 0x208($a1)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B05D0
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87F1)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F87F1)($at)
    nop
    srl $v0, $v0, 2
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800B05D0
     nop
    addu $s0, $zero, $zero
.L800B05D0:
    jal AiRandomPercent
     nop
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800B05F4
     nop
    jal TurnHitTarget
     nop
    j .L800B0610
     nop
.L800B05F4:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($v1)
.L800B0610:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B062C CheckMagicHit
# WHAT IT DOES: Test: whether magic hits.
# HOW: Certain with a chance of 255, with an element that works in a special way, on a target that reflects,
#      and, when it gives no status, on one that cannot move. Else the target's magic evasion can stop it,
#      or the chance with the attacker's level less half the target's.
# Entry: nothing. Exit: nothing; a miss is marked in the work record.
.section .text.CheckMagicHit, "ax", @progbits
.globl CheckMagicHit
CheckMagicHit:
    addiu $sp, $sp, -0x28
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    ori $a0, $zero, 0x64
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x208($a1)
    lw $s0, 0x260($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87E5)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F87E5)($at)
    lw $v1, 0x4($a1)
    srl $v0, $v0, 1
    jal BattleRandomBelow
     subu $s3, $v1, $v0
    ori $a0, $zero, 0x64
    jal BattleRandomBelow
     addu $s1, $v0, $zero
    addiu $s2, $v0, 0x1
    slti $v0, $s0, 0xFF
    beq $v0, $zero, .L800B077C
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x230($a0)
    nop
    andi $v0, $v0, 0x63
    bne $v0, $zero, .L800B077C
     nop
    lw $v0, 0x6C($a0)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800B06EC
     lui $v1, 0x4
    lw $v0, 0x228($a0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800B077C
     nop
.L800B06EC:
    lw $v0, 0x80($a0)
    nop
    bne $v0, $zero, .L800B0710
     lui $v1, 0x200
    lw $v0, 0x228($a0)
    ori $v1, $v1, 0x4445
    and $v0, $v0, $v1
    bne $v0, $zero, .L800B077C
     nop
.L800B0710:
    jal LowerChanceByFury
     addu $a0, $s0, $zero
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x208($a1)
    nop
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    lui $at, %hi(D_800F8829)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800F8829)($at)
    nop
    slt $v1, $s1, $v1
    bne $v1, $zero, .L800B076C
     addu $s0, $v0, $zero
    addu $v0, $s0, $s3
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800B077C
     nop
.L800B076C:
    lw $v0, 0x218($a1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($a1)
.L800B077C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B079C CheckCriticalHit
# WHAT IT DOES: Test: whether the hit is a critical one.
# HOW: The chance is a quarter of the attacker's level and luck less the target's level, and for a party member
#      the weapon's bonus. One status makes every hit critical.
# Entry: nothing. Exit: nothing; marks the damage.
.section .text.CheckCriticalHit, "ax", @progbits
.globl CheckCriticalHit
CheckCriticalHit:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x218($a1)
    lw $a2, 0x0($a1)
    lw $a0, 0x208($a1)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800B0888
     lui $v1, 0x4000
    lw $v0, 0xC8($a1)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800B0858
     ori $s0, $zero, 0xFF
    sll $v0, $a2, 1
    addu $a3, $v0, $a2
    sll $v1, $a3, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87F1)
    addu $at, $at, $v1
    lbu $a0, %lo(D_800F87F1)($at)
    lw $v1, 0x4($a1)
    lui $at, %hi(D_800F87E5)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F87E5)($at)
    addu $v1, $v1, $a0
    subu $v0, $v1, $v0
    bgez $v0, .L800B0838
     sra $s0, $v0, 2
    addiu $v0, $v0, 0x3
    sra $s0, $v0, 2
.L800B0838:
    slti $v0, $a2, 0x3
    beq $v0, $zero, .L800B0858
     sll $v0, $a3, 3
    lui $at, %hi(D_800F62FD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F62FD)($at)
    nop
    addu $s0, $s0, $v0
.L800B0858:
    jal AiRandomPercent
     nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B0888
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x220($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x220($v1)
.L800B0888:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
