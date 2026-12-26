# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AE42C CollectActorReactions
# WHAT IT DOES: Sorts an attack's elements and statuses by the way a unit takes them.
# HOW: The first eight words are elements, the other eight statuses, one for each way. A party member has three
#      masks from its equipment; an enemy has eight entries in its record. Statuses the unit is immune to count
#      as the fifth way, but only when that is all of them. A shield absorbs elements 0 to 8 and stops 9 to 14.
#      Poison as element and as status go together.
# Entry: the elements, the statuses, the unit, the sixteen words, whether shields count, whether the attack
#      revives. Exit: nothing; fills the words.
.section .text.CollectActorReactions, "ax", @progbits
.globl CollectActorReactions
CollectActorReactions:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a3, $zero
    addu $a1, $zero, $zero
    sw $s4, 0x20($sp)
    lw $s4, 0x38($sp)
    addu $v1, $s0, $zero
    sw $ra, 0x24($sp)
.L800AE464:
    sw $zero, 0x0($v1)
    sw $zero, 0x20($v1)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800AE464
     addiu $v1, $v1, 0x4
    slti $v0, $s1, 0x3
    beq $v0, $zero, .L800AE4C0
     sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 6
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    addu $v0, $v0, $v1
    lhu $v1, 0x3E($v0)
    nop
    sw $v1, 0x10($s0)
    lhu $v1, 0x40($v0)
    nop
    sw $v1, 0x14($s0)
    lhu $v0, 0x42($v0)
    j .L800AE568
     sw $v0, 0x18($s0)
.L800AE4C0:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800AE56C
     addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $t1, $zero, 0xFF
    addiu $v0, $s1, -0x4
    sll $v0, $v0, 4
    lui $at, %hi(D_80163658)
    addu $at, $at, $v0
    lh $v1, %lo(D_80163658)($at)
    ori $t0, $zero, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_800F5F44)
    addiu $v1, $v1, %lo(D_800F5F44)
    addu $a3, $v0, $v1
    addu $v0, $a3, $a1
.L800AE510:
    lbu $a0, 0x28($v0)
    lbu $a2, 0x30($v0)
    beq $a0, $t1, .L800AE558
     nop
    bgez $a0, .L800AE52C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x1F
.L800AE52C:
    sra $v0, $v0, 5
    sll $v1, $v0, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v0, $v0, 5
    subu $v0, $a0, $v0
    lw $a0, 0x0($v1)
    sllv $v0, $t0, $v0
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
.L800AE558:
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x8
    bne $v0, $zero, .L800AE510
     addu $v0, $a3, $a1
.L800AE568:
    addu $a0, $s1, $zero
.L800AE56C:
    lw $a2, 0x3C($sp)
    jal GetStatusImmunity
     addu $a1, $s4, $zero
    lw $v1, 0x34($s0)
    nop
    or $v1, $v1, $v0
    beq $s4, $zero, .L800AE5D4
     sw $v1, 0x34($s0)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v0, %lo(actorValues)($at)
    lui $v1, 0x10
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AE5D8
     sll $v1, $s1, 1
    lw $v0, 0x18($s0)
    lw $v1, 0x14($s0)
    ori $v0, $v0, 0x1FF
    ori $v1, $v1, 0x7E00
    sw $v0, 0x18($s0)
    sw $v1, 0x14($s0)
.L800AE5D4:
    sll $v1, $s1, 1
.L800AE5D8:
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 3
    lui $at, %hi(D_800F8406)
    addu $at, $at, $v1
    lhu $a0, %lo(D_800F8406)($at)
    lw $v0, 0x18($s0)
    nop
    or $v0, $v0, $a0
    sw $v0, 0x18($s0)
    lui $at, %hi(D_800F8434)
    addu $at, $at, $v1
    lhu $v1, %lo(D_800F8434)($at)
    lw $v0, 0x14($s0)
    nop
    or $v1, $v0, $v1
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800AE63C
     sw $v1, 0x14($s0)
    lw $v0, 0x34($s0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800AE654
     addu $a1, $zero, $zero
.L800AE63C:
    lw $v0, 0x34($s0)
    ori $v1, $v1, 0x10
    sw $v1, 0x14($s0)
    ori $v0, $v0, 0x8
    sw $v0, 0x34($s0)
    addu $a1, $zero, $zero
.L800AE654:
    ori $a2, $zero, 0x5
    addu $a0, $s0, $zero
.L800AE65C:
    lw $v0, 0x0($a0)
    lw $v1, 0x20($a0)
    and $v0, $v0, $s3
    and $v1, $v1, $s2
    sw $v0, 0x0($a0)
    bne $a1, $a2, .L800AE68C
     sw $v1, 0x20($a0)
    lw $v0, 0x34($s0)
    nop
    beq $v0, $s2, .L800AE68C
     nop
    sw $zero, 0x34($s0)
.L800AE68C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800AE65C
     addiu $a0, $a0, 0x4
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800AE6C0 GetElementReaction
# WHAT IT DOES: Says how a unit takes an element or a status.
# HOW: Sorts them and gives the first way that has one.
# Entry: the unit, the elements, the statuses. Exit: the way, 0 to 7; 3 is nothing special.
.section .text.GetElementReaction, "ax", @progbits
.globl GetElementReaction
GetElementReaction:
    addiu $sp, $sp, -0x68
    addu $v0, $a0, $zero
    sw $s0, 0x58($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    addiu $a3, $sp, 0x18
    sw $ra, 0x60($sp)
    sw $zero, 0x10($sp)
    jal CollectActorReactions
     sw $zero, 0x14($sp)
    addu $a0, $zero, $zero
    addiu $v1, $sp, 0x18
.L800AE700:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $s0
    bne $v0, $zero, .L800AE73C
     ori $v0, $zero, 0x8
    lw $v0, 0x20($v1)
    nop
    and $v0, $v0, $s1
    bne $v0, $zero, .L800AE73C
     ori $v0, $zero, 0x8
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x8
    bne $v0, $zero, .L800AE700
     addiu $v1, $v1, 0x4
    ori $v0, $zero, 0x8
.L800AE73C:
    bne $a0, $v0, .L800AE74C
     addu $v0, $a0, $zero
    ori $a0, $zero, 0x3
    addu $v0, $a0, $zero
.L800AE74C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine battle 800AE764 MarkElementReactions
# WHAT IT DOES: Marks the units that take an element or a status in a special way.
# HOW: Writes the way into each unit's record, 3 for those not asked about.
# Entry: the units, the elements, the statuses. Exit: nothing; the marked units are the scripts' targets.
.section .text.MarkElementReactions, "ax", @progbits
.globl MarkElementReactions
MarkElementReactions:
    addiu $sp, $sp, -0x78
    sw $s4, 0x60($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x64($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x68($sp)
    addu $s6, $a2, $zero
    sw $s2, 0x58($sp)
    addu $s2, $zero, $zero
    sw $s0, 0x50($sp)
    addu $s0, $zero, $zero
    sw $s3, 0x5C($sp)
    ori $s3, $zero, 0x3
    sw $s7, 0x6C($sp)
    ori $s7, $zero, 0x1
    sw $s1, 0x54($sp)
    lui $s1, %hi(D_800F83EB)
    addiu $s1, $s1, %lo(D_800F83EB)
    sw $ra, 0x70($sp)
.L800AE7B0:
    srav $v0, $s4, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AE7E4
     sb $s3, 0x0($s1)
    addu $a0, $s0, $zero
    addu $a1, $s5, $zero
    jal GetElementReaction
     addu $a2, $s6, $zero
    beq $v0, $s3, .L800AE7E4
     nop
    sb $v0, 0x0($s1)
    sllv $v0, $s7, $s0
    or $s2, $s2, $v0
.L800AE7E4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800AE7B0
     addiu $s1, $s1, 0x68
    lui $at, %hi(D_800F83B2)
    sh $s2, %lo(D_800F83B2)($at)
    lw $ra, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine battle 800AE82C SetAttackReactions
# WHAT IT DOES: Works out how the target takes the attack.
# HOW: Shields do not count for command 4. An attack with power is not stopped by an immunity to its statuses.
# Entry: nothing. Exit: nothing; a bit for each way is in the work record, none for an attack without
#      HAS_ELEMENTS.
.section .text.SetAttackReactions, "ax", @progbits
.globl SetAttackReactions
SetAttackReactions:
    addiu $sp, $sp, -0x60
    sw $s0, 0x58($sp)
    addu $s0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $v1, $zero, $zero
    sw $ra, 0x5C($sp)
    addu $a2, $v0, $zero
    lw $a0, 0x44($a2)
.L800AE854:
    lw $v0, 0x80($a2)
    addiu $v1, $v1, 0x1
    or $a1, $a1, $v0
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800AE854
     addiu $a2, $a2, 0x4
    lui $a2, %hi(currentAttack)
    lw $a2, %lo(currentAttack)($a2)
    nop
    lw $v0, 0xC($a2)
    lw $v1, 0x84($a2)
    xori $v0, $v0, 0x4
    sltu $v0, $zero, $v0
    andi $v1, $v1, 0x1
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    lw $a2, 0x208($a2)
    jal CollectActorReactions
     addiu $a3, $sp, 0x18
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x48($v0)
    nop
    beq $v0, $zero, .L800AE8D4
     addu $v1, $zero, $zero
    lw $v0, 0x4C($sp)
    nop
    beq $v0, $zero, .L800AE8D8
     ori $a1, $zero, 0x1
    sw $zero, 0x4C($sp)
    addu $v1, $zero, $zero
.L800AE8D4:
    ori $a1, $zero, 0x1
.L800AE8D8:
    addiu $a0, $sp, 0x18
.L800AE8DC:
    lw $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800AE90C
     nop
    bgez $v1, .L800AE8F8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L800AE8F8:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sllv $v0, $a1, $v0
    or $s0, $s0, $v0
.L800AE90C:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L800AE8DC
     addiu $a0, $a0, 0x4
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v0, 0x6C($a0)
    andi $v1, $s0, 0xFFFF
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AE940
     sw $v1, 0x230($a0)
    sw $zero, 0x230($a0)
.L800AE940:
    lw $ra, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
