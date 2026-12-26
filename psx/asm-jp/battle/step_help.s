# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A2974 TryStealItem
# WHAT IT DOES: Steals from the target.
# HOW: The first try only asks whether the enemy has anything. The chance is 40 more than the difference of
#      the levels; character 4 never has less than 100. It is scaled to 512. The same enemy gives once.
# Entry: the target in the work record. Exit: nothing; the bag and a message are queued.
.section .text.TryStealItem, "ax", @progbits
.globl TryStealItem
TryStealItem:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sh $zero, 0x10($sp)
    lw $a0, 0x20C($v0)
    lw $s1, 0x208($v0)
    beq $a0, $v1, .L800A2AF0
     ori $s0, $zero, 0x31
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(D_800F6340)
    addiu $v1, $v1, %lo(D_800F6340)
    addu $s2, $v0, $v1
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x80
    ori $a2, $zero, 0x1
    jal RollEnemyItem
     addu $a3, $zero, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    beq $v0, $v1, .L800A2AF0
     sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A2AF4
     addu $a1, $s0, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x254($v0)
    lw $a0, 0x4($v0)
    lw $a1, 0x0($v0)
    addiu $v1, $v1, -0x28
    subu $a0, $a0, $v1
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FC1)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5FC1)($at)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800A2A64
     lui $v0, 0x51EB
    slti $v0, $a0, 0x64
    beq $v0, $zero, .L800A2A64
     lui $v0, 0x51EB
    ori $a0, $zero, 0x64
.L800A2A64:
    ori $v0, $v0, 0x851F
    sll $a3, $a0, 9
    mult $a3, $v0
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x80
    addu $a2, $zero, $zero
    sra $a3, $a3, 31
    mfhi $t0
    sra $v0, $t0, 5
    jal RollEnemyItem
     subu $a3, $v0, $a3
    sh $v0, 0x10($sp)
    andi $a3, $v0, 0xFFFF
    ori $v0, $zero, 0xFFFF
    bne $a3, $v0, .L800A2AAC
     addu $a0, $zero, $zero
    j .L800A2AF0
     ori $s0, $zero, 0x30
.L800A2AAC:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $a1, 0x0($v0)
    jal QueueBattleEvent
     ori $a2, $zero, 0x3
    sll $v1, $s1, 4
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5FDD)($at)
    ori $s0, $zero, 0x2F
    ori $v0, $v0, 0x1
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5FDD)($at)
.L800A2AF0:
    addu $a1, $s0, $zero
.L800A2AF4:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x1
    lw $a0, 0x0($v0)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x10
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800A2B28 ApplyPairedMateria
# WHAT IT DOES: Sets the work record's flags from an attack's extra byte.
# HOW: Four bits have a flag each; the upper three are what is added to the power, in tens of percent.
# Entry: the byte. Exit: nothing.
.section .text.ApplyPairedMateria, "ax", @progbits
.globl ApplyPairedMateria
ApplyPairedMateria:
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800A2B54
     andi $v0, $a0, 0x2
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    ori $v0, $v0, 0x80
    sw $v0, 0x90($v1)
    andi $v0, $a0, 0x2
.L800A2B54:
    beq $v0, $zero, .L800A2B7C
     andi $v0, $a0, 0x8
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    ori $v0, $v0, 0x40
    sw $v0, 0x90($v1)
    andi $v0, $a0, 0x8
.L800A2B7C:
    beq $v0, $zero, .L800A2BA4
     andi $v0, $a0, 0x10
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    ori $v0, $v0, 0x4
    sw $v0, 0x90($v1)
    andi $v0, $a0, 0x10
.L800A2BA4:
    beq $v0, $zero, .L800A2BCC
     andi $v0, $a0, 0xE0
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x90($v1)
    nop
    ori $v0, $v0, 0x800
    sw $v0, 0x90($v1)
    andi $v0, $a0, 0xE0
.L800A2BCC:
    beq $v0, $zero, .L800A2BEC
     sra $v0, $a0, 5
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    sll $v1, $v1, 1
    sw $v1, 0xE8($v0)
.L800A2BEC:
    jr $ra
     nop

# @routine battle 800A2BF4 FindAttackMagicSlot
# WHAT IT DOES: Finds the line of the actor's spell lists that the action uses.
# HOW: Magic, summons and enemy skills are three parts of one list of 96; the command says which part.
# Entry: the party member. Exit: nothing; the line's number goes to the work record.
.section .text.FindAttackMagicSlot, "ax", @progbits
.globl FindAttackMagicSlot
FindAttackMagicSlot:
    addiu $sp, $sp, -0x8
    addu $t0, $zero, $zero
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lui $a0, %hi(D_8009CFA4)
    addiu $a0, $a0, %lo(D_8009CFA4)
    lw $v1, 0xC($v1)
    addu $t1, $v0, $a0
    addiu $v1, $v1, -0x2
    sltiu $v0, $v1, 0x15
    beq $v0, $zero, .L800A2C70
     addu $a1, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0154)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0154)($at)
    nop
    jr $v0
     nop
.L800A2C4C:
    j .L800A2C70
     ori $a1, $zero, 0x38
.L800A2C54:
    ori $t0, $zero, 0x38
    j .L800A2C70
     ori $a1, $zero, 0x10
.L800A2C60:
    j .L800A2CB8
     sw $a0, 0x14($a3)
.L800A2C68:
    ori $t0, $zero, 0x48
    ori $a1, $zero, 0x18
.L800A2C70:
    beq $a1, $zero, .L800A2CB8
     nop
    beq $a1, $zero, .L800A2CB8
     addu $v1, $zero, $zero
    lui $a3, %hi(currentAttack)
    lw $a3, %lo(currentAttack)($a3)
    nop
    lw $a2, 0x10($a3)
    addu $a0, $v1, $t0
.L800A2C94:
    sll $v0, $a0, 3
    addu $v0, $v0, $t1
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $a2, .L800A2C60
     addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800A2C94
     addu $a0, $v1, $t0
.L800A2CB8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table battle 800A0154 D_800A0154
.section .rodata.D_800A0154, "a", @progbits
.globl D_800A0154
D_800A0154:
    .word .L800A2C4C
    .word .L800A2C54
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C68
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C70
    .word .L800A2C4C
    .word .L800A2C54

# @routine battle 800A2CC4 QueueAttackerScript
# WHAT IT DOES: Adds a step to the show of the action at work.
# HOW: Takes the actor, the kind, the effect and the value from the work record.
# Entry: what the step shows. Exit: nothing.
.section .text.QueueAttackerScript, "ax", @progbits
.globl QueueAttackerScript
QueueAttackerScript:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    lw $v1, 0x98($v0)
    addu $a1, $a0, $zero
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x10($sp)
    lw $a0, 0x0($v0)
    lw $a2, 0x28($v0)
    lw $a3, 0x24($v0)
    jal QueueSingleAnimation
     nop
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800A2D0C GetTargetHurtAnimation
# WHAT IT DOES: Gives the animation the target plays when it is hit.
# HOW: A party member's comes from a table by the attack; an enemy has one of its own.
# Entry: nothing. Exit: the animation.
.section .text.GetTargetHurtAnimation, "ax", @progbits
.globl GetTargetHurtAnimation
GetTargetHurtAnimation:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x208($a0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A2D44
     sll $v0, $v1, 1
    lw $v0, 0xCC($a0)
    lui $at, %hi(memberHurtAnimations)
    addu $at, $at, $v0
    lbu $v0, %lo(memberHurtAnimations)($at)
    j .L800A2D60
     nop
.L800A2D44:
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87ED)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F87ED)($at)
.L800A2D60:
    jr $ra
     nop

# @routine battle 800A2D68 AddFollowingAttack
# WHAT IT DOES: Notes something in the first free place of the work record's list of eight.
# HOW: 255 marks a free place. When all are taken it is lost.
# Entry: the byte to note. Exit: nothing.
.section .text.AddFollowingAttack, "ax", @progbits
.globl AddFollowingAttack
AddFollowingAttack:
    addu $v1, $zero, $zero
    ori $a2, $zero, 0xFF
.L800A2D70:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    addu $a1, $v0, $v1
    lbu $v0, 0xD0($a1)
    nop
    bne $v0, $a2, .L800A2D98
     nop
    j .L800A2DA8
     sb $a0, 0xD0($a1)
.L800A2D98:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L800A2D70
     nop
.L800A2DA8:
    jr $ra
     nop

# @routine battle 800A2DB0 MorphTargetIntoItem
# WHAT IT DOES: Gives the item an enemy turns into when it is morphed.
# HOW: Only an enemy that has such an item and has not given it yet.
# Entry: the target in the work record. Exit: nothing; the bag and a message are queued.
.section .text.MorphTargetIntoItem, "ax", @progbits
.globl MorphTargetIntoItem
MorphTargetIntoItem:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lw $v1, 0x208($a0)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A2EEC
     sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A2EEC
     addiu $v0, $v1, -0x4
    sll $v0, $v0, 4
    lui $at, %hi(D_80163A54)
    addu $at, $at, $v0
    lh $v1, %lo(D_80163A54)($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F63E0)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F63E0)($at)
    ori $v1, $zero, 0xFFFF
    sh $v0, 0x10($sp)
    andi $v0, $v0, 0xFFFF
    beq $v0, $v1, .L800A2EEC
     nop
    lw $v0, 0x208($a0)
    nop
    sll $v1, $v0, 4
    lui $at, %hi(D_80163AB8)
    addu $at, $at, $v1
    lbu $v0, %lo(D_80163AB8)($at)
    nop
    sltiu $v0, $v0, 0x11
    beq $v0, $zero, .L800A2E74
     ori $v0, $zero, 0x7
    lui $at, %hi(D_80163AB8)
    addu $at, $at, $v1
    sb $v0, %lo(D_80163AB8)($at)
.L800A2E74:
    addu $a0, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lhu $a3, 0x10($sp)
    lw $a1, 0x0($v0)
    jal QueueBattleEvent
     ori $a2, $zero, 0x3
    ori $a1, $zero, 0x56
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    ori $a2, $zero, 0x1
    lw $a0, 0x0($v0)
    jal ShowBattleTextWithValues
     addiu $a3, $sp, 0x10
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x208($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5FDD)($at)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v1
    sb $v0, %lo(D_800F5FDD)($at)
.L800A2EEC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
