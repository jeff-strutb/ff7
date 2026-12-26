# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AF9C8 AttackTargetsResolve
# WHAT IT DOES: Turns the targets that were chosen into those that are hit.
# HOW: Units that are gone are replaced by those that stand in for them. The target flags say who may be hit:
#      the attacker alone, everybody, one side, all of a group. Confusion and control turn the side round,
#      and a confused attacker aims by chance. When nobody chosen is left, others of that side take their
#      place. A party that stands on two sides of the enemy is only hit on one of them.
# Entry: nothing. Exit: nothing; the targets are in the work record.
.section .text.AttackTargetsResolve, "ax", @progbits
.globl AttackTargetsResolve
AttackTargetsResolve:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80163B56)
    lhu $s0, %lo(D_80163B56)($s0)
    lui $v1, 0x100
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x90($a0)
    lw $s2, 0x50($a0)
    and $v0, $v0, $v1
    bne $v0, $zero, .L800AFA48
     nop
    lui $v0, %hi(targetable_actors)
    lhu $v0, %lo(targetable_actors)($v0)
    lw $v1, 0x6C($a0)
    and $s0, $s0, $v0
    andi $v1, $v1, 0x900
    ori $v0, $zero, 0x900
    beq $v1, $v0, .L800AFA58
     nop
    lui $v0, %hi(D_800F81C8)
    lhu $v0, %lo(D_800F81C8)($v0)
    lui $v1, %hi(dead_actors)
    lhu $v1, %lo(dead_actors)($v1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    j .L800AFA58
     or $s0, $s0, $v1
.L800AFA48:
    lui $v0, %hi(dead_actors)
    lhu $v0, %lo(dead_actors)($v0)
    nop
    or $s0, $s0, $v0
.L800AFA58:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v1, 0x18($a1)
    nop
    xor $v0, $v1, $s0
    and $a3, $v0, $v1
    beq $a3, $zero, .L800AFAD8
     nop
    addu $a0, $zero, $zero
    ori $t1, $zero, 0xFF
    addu $a2, $a1, $zero
    ori $t0, $zero, 0x1
    addu $a1, $zero, $zero
.L800AFA90:
    srav $v0, $a3, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AFAC8
     nop
    lui $at, %hi(D_800F5FC0)
    addu $at, $at, $a1
    lbu $v1, %lo(D_800F5FC0)($at)
    nop
    beq $v1, $t1, .L800AFAC8
     sllv $v1, $t0, $v1
    lw $v0, 0x18($a2)
    nop
    or $v0, $v0, $v1
    sw $v0, 0x18($a2)
.L800AFAC8:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800AFA90
     addiu $a1, $a1, 0x44
.L800AFAD8:
    bne $s2, $zero, .L800AFB00
     andi $v0, $s2, 0x40
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    j .L800AFE50
     sw $v0, 0x18($a0)
.L800AFB00:
    beq $v0, $zero, .L800AFB30
     addu $s3, $zero, $zero
    lui $v0, %hi(dead_actors)
    lhu $v0, %lo(dead_actors)($v0)
    lui $v1, %hi(targetable_actors)
    lhu $v1, %lo(targetable_actors)($v1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    j .L800AFE50
     sw $v1, 0x18($a0)
.L800AFB30:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    andi $v0, $s2, 0x2
    lw $a0, 0x0($v1)
    sltu $a1, $zero, $v0
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L800AFB54
     addu $a2, $zero, $zero
    xori $a1, $a1, 0x1
.L800AFB54:
    lw $v1, 0x28($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AFBB0
     ori $v0, $zero, 0x14
    beq $v1, $v0, .L800AFBB0
     lui $v1, 0x40
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    ori $v1, $v1, 0x40
    and $v1, $v0, $v1
    beq $v1, $zero, .L800AFBA0
     nop
    xori $a1, $a1, 0x1
.L800AFBA0:
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AFBB4
     andi $v1, $s2, 0xC
    ori $a2, $zero, 0x1
.L800AFBB0:
    andi $v1, $s2, 0xC
.L800AFBB4:
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800AFBC4
     nop
    ori $s3, $zero, 0x1
.L800AFBC4:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xAC($v1)
    nop
    beq $v0, $zero, .L800AFBE8
     nop
    ori $s3, $zero, 0x1
    ori $s2, $s2, 0x4
.L800AFBE8:
    beq $a1, $zero, .L800AFBF4
     ori $s1, $zero, 0x3F0
    ori $s1, $zero, 0xF
.L800AFBF4:
    beq $a2, $zero, .L800AFC2C
     andi $v0, $s2, 0x10
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800AFC28
     sw $s1, 0x18($v1)
    jal PickRandomBit
     addu $a0, $s1, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x18($v1)
.L800AFC28:
    andi $v0, $s2, 0x10
.L800AFC2C:
    beq $v0, $zero, .L800AFC3C
     andi $v0, $s2, 0x20
    j .L800AFC54
     and $s0, $s0, $s1
.L800AFC3C:
    beq $v0, $zero, .L800AFC54
     nop
    lui $v0, %hi(D_80163B58)
    lhu $v0, %lo(D_80163B58)($v0)
    nop
    and $s0, $s0, $v0
.L800AFC54:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x18($a0)
    and $s1, $s1, $s0
    and $a1, $v0, $s0
    lw $v0, 0x90($a0)
    lui $v1, 0x20
    and $v0, $v0, $v1
    bne $v0, $zero, .L800AFDCC
     sw $a1, 0x18($a0)
    beq $a1, $zero, .L800AFCA0
     nop
    lw $a0, 0x94($a0)
    jal CountBits
     nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800AFCA8
     nop
.L800AFCA0:
    beq $s3, $zero, .L800AFD1C
     nop
.L800AFCA8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x18($v0)
    nop
    andi $v0, $v0, 0xF
    beq $v0, $zero, .L800AFCD0
     nop
    j .L800AFCD4
     andi $s0, $s0, 0xF
.L800AFCD0:
    andi $s0, $s0, 0x3F0
.L800AFCD4:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    lui $v1, %hi(D_80163B6A)
    lhu $v1, %lo(D_80163B6A)($v1)
    lw $a0, 0x18($a1)
    nop
    and $v0, $a0, $v1
    bne $v0, $zero, .L800AFCFC
     nor $v0, $zero, $v1
    and $s0, $s0, $v0
.L800AFCFC:
    lui $v1, %hi(D_80163B6E)
    lhu $v1, %lo(D_80163B6E)($v1)
    nop
    and $v0, $a0, $v1
    bne $v0, $zero, .L800AFD18
     nor $v0, $zero, $v1
    and $s0, $s0, $v0
.L800AFD18:
    sw $s0, 0x18($a1)
.L800AFD1C:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x18($v1)
    nop
    bne $v0, $zero, .L800AFD7C
     andi $v0, $s2, 0x4
    beq $v0, $zero, .L800AFD68
     andi $v0, $s2, 0x8
    beq $v0, $zero, .L800AFD68
     nop
    lw $v0, 0x90($v1)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800AFD68
     nop
    jal PickRandomBit
     addu $a0, $s1, $zero
    addu $s1, $v0, $zero
.L800AFD68:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    sw $s1, 0x18($v0)
    andi $v0, $s2, 0x4
.L800AFD7C:
    beq $v0, $zero, .L800AFDA4
     lui $v1, 0x10
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x90($v0)
    ori $v1, $v1, 0x200
    and $v0, $v0, $v1
    bne $v0, $v1, .L800AFDCC
     nop
.L800AFDA4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a0, 0x18($v0)
    jal PickRandomBit
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x18($v1)
.L800AFDCC:
    lui $s0, %hi(D_80163B6A)
    addiu $s0, $s0, %lo(D_80163B6A)
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lhu $v0, 0x0($s0)
    lw $v1, 0x18($v1)
    nop
    and $v0, $v1, $v0
    beq $v0, $zero, .L800AFE50
     nop
    lui $v0, %hi(D_80163B6E)
    lhu $v0, %lo(D_80163B6E)($v0)
    nop
    and $v0, $v1, $v0
    beq $v0, $zero, .L800AFE50
     nop
    jal BattleRandomByte
     nop
    andi $v0, $v0, 0x2
    sll $v0, $v0, 1
    addu $v0, $v0, $s0
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    lhu $a1, 0x0($v0)
    lw $v1, 0x18($a0)
    nop
    and $v1, $v1, $a1
    sw $v1, 0x18($a0)
    lhu $v1, 0x0($v0)
    lw $v0, 0xEC($a0)
    nop
    and $v0, $v0, $v1
    sw $v0, 0xEC($a0)
.L800AFE50:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x94($v1)
    nop
    bne $v0, $zero, .L800AFE78
     nop
    lw $v0, 0x18($v1)
    nop
    sw $v0, 0x94($v1)
.L800AFE78:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
