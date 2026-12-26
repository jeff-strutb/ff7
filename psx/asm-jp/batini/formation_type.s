# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B19AC ApplyBattleFormationType
# WHAT IT DOES: Shows how the battle begins and sets rows, facing and the three groups on the screen.
# HOW: Normally the party stands on one side and the enemies on the other. In a pincer attack the party is in
#      the middle with the enemies around it. In a side attack the enemies are in the middle, between the
#      second member and the others. A back attack changes the rows over, the later kinds put all in front.
# Entry: nothing. Exit: the targetGroups, the units' flags.
.section .text.ApplyBattleFormationType, "ax", @progbits
.globl ApplyBattleFormationType
ApplyBattleFormationType:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    lui $s1, %hi(enemyActorMask)
    lhu $s1, %lo(enemyActorMask)($s1)
    lui $v0, %hi(D_80163A22)
    lbu $v0, %lo(D_80163A22)($v0)
    sw $s2, 0x20($sp)
    ori $s2, $zero, 0x5
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_800F87B8)
    lhu $s0, %lo(D_800F87B8)($s0)
    ori $v1, $zero, 0x7
    bne $v0, $v1, .L801B19E8
     sw $ra, 0x24($sp)
    addiu $s2, $zero, -0x6
.L801B19E8:
    lui $v0, %hi(D_800F81C4)
    lhu $v0, %lo(D_800F81C4)($v0)
    lui $at, %hi(battleAttackTypeTexts)
    addu $at, $at, $v0
    lbu $a0, %lo(battleAttackTypeTexts)($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801B1A24
     ori $v0, $zero, 0x3D6
    lui $v1, %hi(D_800F87C8)
    lhu $v1, %lo(D_800F87C8)($v1)
    nop
    beq $v1, $v0, .L801B1A28
     addu $a2, $zero, $zero
    jal ShowBattleText
     nop
.L801B1A24:
    addu $a2, $zero, $zero
.L801B1A28:
    lui $v1, %hi(D_800F81C4)
    lhu $v1, %lo(D_800F81C4)($v1)
    ori $v0, $zero, 0x1
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    beq $v1, $v0, .L801B1A7C
     sh $zero, 0x14($sp)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B1A60
     nop
    beq $v1, $zero, .L801B1A7C
     addu $a2, $s1, $zero
    j .L801B1B24
     nor $v1, $zero, $s2
.L801B1A60:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B1A88
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L801B1A98
     addu $a1, $zero, $zero
    j .L801B1B24
     nor $v1, $zero, $s2
.L801B1A7C:
    sh $s0, 0x10($sp)
    j .L801B1B88
     sh $s1, 0x12($sp)
.L801B1A88:
    addu $a2, $s0, $zero
    sh $s1, 0x10($sp)
    j .L801B1B88
     sh $a2, 0x12($sp)
.L801B1A98:
    sh $s0, 0x12($sp)
    addiu $a3, $sp, 0x10
    ori $t0, $zero, 0x1
    ori $a2, $zero, 0x1A0
.L801B1AA8:
    addiu $a0, $a1, 0x4
    srav $v0, $s1, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1AE8
     sllv $a0, $t0, $a0
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $a2
    lw $v0, %lo(D_800F87E0)($at)
    nop
    andi $v0, $v0, 0x2
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v1, 0x0($v0)
    nop
    or $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B1AE8:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L801B1AA8
     addiu $a2, $a2, 0x68
    lhu $v1, 0x14($sp)
    andi $v0, $s0, 0x2
    or $a0, $v1, $v0
    lui $v1, %hi(D_800F87C8)
    lhu $v1, %lo(D_800F87C8)($v1)
    ori $v0, $zero, 0x3D6
    bne $v1, $v0, .L801B1B88
     addu $a2, $a0, $zero
    nor $v0, $zero, $s0
    j .L801B1B88
     and $a2, $a0, $v0
.L801B1B24:
    and $v1, $s0, $v1
    addu $a2, $v1, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x1
    addu $a0, $zero, $zero
    and $v0, $s0, $s2
    sh $v0, 0x10($sp)
    sh $s1, 0x12($sp)
    sh $v1, 0x14($sp)
.L801B1B48:
    addiu $v1, $a1, 0x4
    srav $v0, $s1, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1B78
     nop
    lui $at, %hi(D_80163A5A)
    addu $at, $at, $a0
    lh $v0, %lo(D_80163A5A)($at)
    nop
    bltz $v0, .L801B1B78
     sllv $v0, $a3, $v1
    or $a2, $a2, $v0
.L801B1B78:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L801B1B48
     addiu $a0, $a0, 0x10
.L801B1B88:
    addu $a1, $zero, $zero
    addiu $a3, $zero, -0x83
    andi $v1, $a2, 0xFFFF
    lui $a0, %hi(D_800F87E0)
    addiu $a0, $a0, %lo(D_800F87E0)
.L801B1B9C:
    lw $v0, 0x0($a0)
    nop
    and $a2, $v0, $a3
    sw $a2, 0x0($a0)
    lhu $v0, 0x14($sp)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1BC8
     ori $v0, $a2, 0x2
    sw $v0, 0x0($a0)
.L801B1BC8:
    srav $v0, $v1, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1BE8
     nop
    lw $v0, 0x0($a0)
    nop
    ori $v0, $v0, 0x80
    sw $v0, 0x0($a0)
.L801B1BE8:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B1B9C
     addiu $a0, $a0, 0x68
    lui $t2, %hi(D_800F81C4)
    addiu $t2, $t2, %lo(D_800F81C4)
    ori $t1, $zero, 0x2
    addiu $t0, $zero, -0x41
    addu $a3, $zero, $zero
    lui $a1, %hi(D_800F87E0)
    addiu $a1, $a1, %lo(D_800F87E0)
.L801B1C14:
    lw $a2, 0x0($a1)
    lhu $v1, 0x0($t2)
    srl $a0, $a2, 6
    bltz $v1, .L801B1C44
     andi $a0, $a0, 0x1
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B1C54
     nop
    bne $v1, $t1, .L801B1C44
     sltiu $a0, $a0, 0x1
    j .L801B1C50
     xori $v0, $a2, 0x40
.L801B1C44:
    lw $v0, 0x0($a1)
    addu $a0, $zero, $zero
    and $v0, $v0, $t0
.L801B1C50:
    sw $v0, 0x0($a1)
.L801B1C54:
    lui $at, %hi(D_80163ABA)
    addu $at, $at, $a3
    sh $a0, %lo(D_80163ABA)($at)
    addiu $a3, $a3, 0x10
    slti $v0, $a3, 0x30
    bne $v0, $zero, .L801B1C14
     addiu $a1, $a1, 0x68
    lhu $v0, 0x10($sp)
    lhu $v1, 0x12($sp)
    lhu $a0, 0x14($sp)
    lui $at, %hi(D_80163B6A)
    sh $v0, %lo(D_80163B6A)($at)
    lui $at, %hi(D_80163B6C)
    sh $v1, %lo(D_80163B6C)($at)
    lui $at, %hi(D_80163B6E)
    sh $a0, %lo(D_80163B6E)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
