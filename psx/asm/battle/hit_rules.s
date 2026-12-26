# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B089C CheckLevelDivisibleHit
# WHAT IT DOES: Lets an attack of the Lv kind miss when the target's level cannot be divided by its number.
# HOW: The hit rate of such an attack holds the number; 0 always hits.
# Entry: nothing. Exit: nothing; the attack is marked as a miss.
.section .text.CheckLevelDivisibleHit, "ax", @progbits
.globl CheckLevelDivisibleHit
CheckLevelDivisibleHit:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x3C($a0)
    nop
    beq $v1, $zero, .L800B0908
     nop
    lw $v0, 0x254($a0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B08D0
     nop
    break 7
.L800B08D0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B08E8
     lui $at, 0x8000
    bne $v0, $at, .L800B08E8
     nop
    break 6
.L800B08E8:
    mfhi $v1
    nop
    beq $v1, $zero, .L800B0908
     nop
    lw $v0, 0x218($a0)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($a0)
.L800B0908:
    jr $ra
     nop

# @routine battle 800B0910 TryManipulateEnemy
# WHAT IT DOES: Tries to bring an enemy under the control of the attacker.
# HOW: Fails for an enemy that somebody controls already, that is not an enemy, whose gauge does not run or that
#      nothing can hurt. The chance is the difference of the levels plus 50, four fifths of it for several targets
#      and half of it for repeated hits; one accessory makes it 100. The text is shown at once.
# Entry: nothing. Exit: nothing; the attack misses, or the attacker controls the target.
.section .text.TryManipulateEnemy, "ax", @progbits
.globl TryManipulateEnemy
TryManipulateEnemy:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    addu $v1, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $a0, $zero, $zero
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $s1, 0x208($v0)
.L800B093C:
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F5E66)($at)
    nop
    beq $v0, $s1, .L800B0968
     ori $v0, $zero, 0x3
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B093C
     addiu $a0, $a0, 0x34
    ori $v0, $zero, 0x3
.L800B0968:
    bne $v1, $v0, .L800B0AB8
     slti $v0, $s1, 0x4
    bne $v0, $zero, .L800B0AB8
     nop
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $a1, 0x0($a0)
    nop
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800B0AB8
     sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5E66)($at)
    nop
    bne $v0, $zero, .L800B0AB8
     lui $v1, 0x40
    lw $v0, 0x228($a0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800B0AB8
     sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BBA)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F5BBA)($at)
    nop
    beq $v0, $zero, .L800B0AB8
     nop
    lw $a2, 0x230($a0)
    nop
    andi $v0, $a2, 0x20
    bne $v0, $zero, .L800B0AB8
     nop
    lw $v0, 0x254($a0)
    lw $v1, 0x4($a0)
    addiu $v0, $v0, -0x32
    subu $s0, $v1, $v0
    bgez $s0, .L800B0A24
     nop
    addu $s0, $zero, $zero
.L800B0A24:
    lw $v0, 0xB8($a0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800B0A54
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $s0, 2
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t0
    sra $v1, $t0, 1
    subu $s0, $v1, $v0
.L800B0A54:
    lw $v0, 0xAC($a0)
    nop
    beq $v0, $zero, .L800B0A68
     andi $v0, $a2, 0x2
    sra $s0, $s0, 1
.L800B0A68:
    beq $v0, $zero, .L800B0A74
     sll $v0, $a1, 4
    ori $s0, $zero, 0xFF
.L800B0A74:
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BC5)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5BC5)($at)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800B0AA0
     slti $v0, $s0, 0x64
    beq $v0, $zero, .L800B0AA0
     nop
    ori $s0, $zero, 0x64
.L800B0AA0:
    jal BattleRandomBelow
     ori $a0, $zero, 0x64
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800B0AB8
     nop
    ori $s2, $zero, 0x1
.L800B0AB8:
    beq $s2, $zero, .L800B0B54
     ori $v0, $zero, 0xFFFF
    sh $v0, 0x12($sp)
    sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    sh $s1, 0x10($sp)
    lui $at, %hi(D_800F5BC7)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800F5BC7)($at)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800B0AF4
     nop
    sh $a0, 0x12($sp)
.L800B0AF4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x0($v0)
    ori $a1, $zero, 0x5A
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $v0
    sb $s1, %lo(D_800F5E66)($at)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x1
    lw $a0, 0x0($v0)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x10
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $v0, $zero, -0x1
    j .L800B0B70
     sw $v0, 0xE4($v1)
.L800B0B54:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x218($v1)
.L800B0B70:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B0B8C SkipHitCheck
# WHAT IT DOES: The test of attacks that always hit.
# HOW: Does nothing.
# Entry: nothing. Exit: nothing.
.section .text.SkipHitCheck, "ax", @progbits
.globl SkipHitCheck
SkipHitCheck:
    jr $ra
     nop

# @routine battle 800B0B94 GetActorEvade
# WHAT IT DOES: Gives how well an actor evades a blow.
# HOW: A quarter of a party member's speed is added to its evade. The bonus the actor has won in battle comes on top.
# Entry: the actor. Exit: the evade in percent.
.section .text.GetActorEvade, "ax", @progbits
.globl GetActorEvade
GetActorEvade:
    addiu $sp, $sp, -0x18
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L800B0BDC
     sw $ra, 0x10($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83F4)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F83F4)($at)
    lui $at, %hi(D_800F83EF)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F83EF)($at)
    srl $v1, $v1, 2
    j .L800B0BFC
     addu $a1, $v1, $v0
.L800B0BDC:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83EF)
    addu $at, $at, $v0
    lbu $a1, %lo(D_800F83EF)($at)
.L800B0BFC:
    jal ApplyStatBonus
     ori $a2, $zero, 0x4
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B0C14 CheckAttackFromBehind
# WHAT IT DOES: Finds out whether a target is hit from behind.
# HOW: Finds the group in which each of the two stands. An attacker in the middle first turns to the group of its
#      target. When both then look the same way and stand in different groups, the hit comes from behind and the
#      target will have to turn.
# Entry: nothing. Exit: nothing; the attacker may be turned, and the facing flags of the attack are set.
.section .text.CheckAttackFromBehind, "ax", @progbits
.globl CheckAttackFromBehind
CheckAttackFromBehind:
    addu $t3, $zero, $zero
    addu $t2, $zero, $zero
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addu $t1, $zero, $zero
    lw $v1, 0x0($a0)
    ori $a1, $zero, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sllv $t0, $a1, $v1
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    lw $v1, 0x208($a0)
    andi $v0, $v0, 0x80
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $a3, $t0, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800B0C9C
     sllv $a1, $a1, $v1
    or $a3, $a3, $a1
.L800B0C9C:
    addu $t4, $a3, $zero
    addu $v1, $zero, $zero
    lui $a2, %hi(D_8016376E)
    addiu $a2, $a2, %lo(D_8016376E)
.L800B0CAC:
    lhu $a0, 0x0($a2)
    nop
    and $v0, $a0, $t0
    beq $v0, $zero, .L800B0CC4
     and $v0, $a0, $a1
    addu $t3, $v1, $zero
.L800B0CC4:
    beq $v0, $zero, .L800B0CD0
     nop
    addu $t2, $v1, $zero
.L800B0CD0:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B0CAC
     addiu $a2, $a2, 0x2
    ori $v0, $zero, 0x1
    bne $t3, $v0, .L800B0D28
     nop
    beq $t2, $zero, .L800B0D08
     addu $v1, $zero, $zero
    ori $v0, $zero, 0x2
    beq $t2, $v0, .L800B0D10
     and $v0, $a3, $t0
    j .L800B0D2C
     and $v0, $t0, $a3
.L800B0D08:
    ori $v1, $zero, 0x1
    and $v0, $a3, $t0
.L800B0D10:
    beq $v0, $zero, .L800B0D1C
     nop
    xori $v1, $v1, 0x1
.L800B0D1C:
    beq $v1, $zero, .L800B0D2C
     and $v0, $t0, $a3
    xor $a3, $a3, $t0
.L800B0D28:
    and $v0, $t0, $a3
.L800B0D2C:
    beq $v0, $zero, .L800B0D38
     and $v0, $a1, $a3
    xori $t1, $t1, 0x1
.L800B0D38:
    beq $v0, $zero, .L800B0D44
     nop
    xori $t1, $t1, 0x1
.L800B0D44:
    beq $t3, $t2, .L800B0D70
     nop
    bne $t1, $zero, .L800B0D70
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x234($v1)
    xor $a3, $a3, $a1
    ori $v0, $v0, 0x1
    sw $v0, 0x234($v1)
.L800B0D70:
    xor $a3, $a3, $t4
    and $v0, $a3, $t0
    beq $v0, $zero, .L800B0DCC
     and $v0, $a3, $a1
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
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F83E4)($at)
    nop
    xori $v1, $v1, 0x80
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    sw $v1, %lo(D_800F83E4)($at)
    and $v0, $a3, $a1
.L800B0DCC:
    beq $v0, $zero, .L800B0DF0
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x234($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x234($v1)
.L800B0DF0:
    jr $ra
     nop

# @routine battle 800B0DF8 TurnHitTarget
# WHAT IT DOES: Turns a target round that was hit from behind.
# HOW: Only when the test of the sides has asked for it.
# Entry: nothing. Exit: nothing.
.section .text.TurnHitTarget, "ax", @progbits
.globl TurnHitTarget
TurnHitTarget:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x234($v1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B0E54
     nop
    lw $v0, 0x208($v1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    xori $v0, $v0, 0x80
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F83E4)($at)
.L800B0E54:
    jr $ra
     nop

# @routine battle 800B0E5C LowerChanceByFury
# WHAT IT DOES: Lowers the chance to hit of an attacker in fury.
# HOW: Takes three tenths off. A chance of 255 or more, which always hits, stays.
# Entry: the chance. Exit: the chance.
.section .text.LowerChanceByFury, "ax", @progbits
.globl LowerChanceByFury
LowerChanceByFury:
    slti $v0, $a0, 0xFF
    beq $v0, $zero, .L800B0EAC
     nop
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xC8($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B0EAC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a1
    sra $v1, $a1, 2
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
.L800B0EAC:
    jr $ra
     addu $v0, $a0, $zero
