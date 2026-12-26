# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800155A4 BattleErrorSet
# WHAT IT DOES: Notes that one of the battle's queues has run full.
# HOW: Keeps the number of the error.
# Entry: the error. Exit: battle_error.
.section .text.BattleErrorSet, "ax", @progbits
.globl BattleErrorSet
BattleErrorSet:
    sw $a0, %gp_rel(battle_error)($gp)
    jr $ra
     nop

# @routine main 800155B0 BattleErrorStop
# WHAT IT DOES: Stops the battle when an error was noted, until a certain set of buttons is held.
# HOW: The picture goes on being drawn while it waits for the buttons. It does so once in a battle.
# Entry: the error in battle_error. Exit: bit 3 of battle_end_flags says it was done.
.section .text.BattleErrorStop, "ax", @progbits
.globl BattleErrorStop
BattleErrorStop:
    lw $v1, %gp_rel(battle_error)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bltz $v1, .L80015640
     sw $s0, 0x10($sp)
    lui $v0, %hi(battle_end_flags)
    lhu $v0, %lo(battle_end_flags)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L80015640
     nop
    lui $v0, %hi(battle_pad_held)
    lhu $v0, %lo(battle_pad_held)($v0)
    ori $v1, $v1, 0x100
    sw $v1, %gp_rel(battle_error)($gp)
    ori $v1, $zero, 0x10C
    sw $zero, %gp_rel(battle_error_text_time)($gp)
    andi $v0, $v0, 0xFFFF
    beq $v0, $v1, .L80015628
     nop
    ori $s0, $zero, 0x10C
.L80015604:
    jal func_800A3278
     nop
    jal func_800B6D6C
     nop
    lui $v0, %hi(battle_pad_held)
    lhu $v0, %lo(battle_pad_held)($v0)
    nop
    bne $v0, $s0, .L80015604
     nop
.L80015628:
    lui $v1, %hi(battle_end_flags)
    addiu $v1, $v1, %lo(battle_end_flags)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    sh $v0, 0x0($v1)
.L80015640:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80015654 ResetExpGauges
# WHAT IT DOES: Gets ready to count experience up.
# HOW: Nothing is counted and nobody is finished yet.
# Entry: a bit for each member of the party whose level is not to be shown. Exit: nothing.
.section .text.ResetExpGauges, "ax", @progbits
.globl ResetExpGauges
ResetExpGauges:
    sw $zero, %gp_rel(experience_count_steps)($gp)
    sw $zero, %gp_rel(experience_count_done)($gp)
    sw $a0, %gp_rel(experience_hidden_levels)($gp)
    jr $ra
     nop

# @routine main 80015668 StepExpGauges
# WHAT IT DOES: Counts the experience won in a battle up by one step and works out what to show.
# HOW: For each of the party it looks up which level the count has reached. A step adds a 256th of
#      what lies between two levels. The first call only shows. At the goal, or at level 99, the
#      values of the saved game are shown. The bar has 61 steps.
# Entry: whether to go to the end at once. Exit: whether anybody still counts; experience_shown.
.section .text.StepExpGauges, "ax", @progbits
.globl StepExpGauges
StepExpGauges:
    addiu $sp, $sp, -0x8
    sw $s1, 0x4($sp)
    beq $a0, $zero, .L80015688
     sw $s0, 0x0($sp)
    lw $v0, %gp_rel(experience_count_done)($gp)
    nop
    ori $v0, $v0, 0x7
    sw $v0, %gp_rel(experience_count_done)($gp)
.L80015688:
    addu $t4, $zero, $zero
    ori $s1, $zero, 0x1
    addu $t7, $zero, $zero
    lui $v0, %hi(D_80075D24)
    addiu $v0, $v0, %lo(D_80075D24)
    addiu $t5, $v0, 0xC0
    addu $t6, $zero, $zero
    addiu $s0, $v0, -0x10
    addiu $t9, $v0, -0x20
    addu $t8, $v0, $zero
.L800156B0:
    lui $at, %hi(party_members)
    addu $at, $at, $t4
    lbu $a2, %lo(party_members)($at)
    ori $v0, $zero, 0xFF
    bne $a2, $v0, .L800156E0
     addu $a1, $zero, $zero
    lw $v0, %gp_rel(experience_count_done)($gp)
    sllv $v1, $s1, $t4
    or $v0, $v0, $v1
    sw $v0, %gp_rel(experience_count_done)($gp)
    j .L80015964
     addiu $t7, $t7, 0xC
.L800156E0:
    addu $t3, $t6, $zero
    addu $v1, $t8, $zero
    addu $a3, $t9, $zero
    addu $a0, $s0, $zero
    addu $t2, $t7, $zero
    addu $t1, $zero, $zero
.L800156F8:
    lui $at, %hi(character_records)
    addu $at, $at, $t1
    lbu $v0, %lo(character_records)($at)
    nop
    bne $v0, $a2, .L80015930
     addiu $a1, $a1, 0x1
    ori $t0, $zero, 0x1
    lui $v0, %hi(D_80075D28)
    addiu $v0, $v0, %lo(D_80075D28)
    addu $a1, $t6, $v0
    lui $at, %hi(D_80075D24)
    addu $at, $at, $t3
    lw $t3, %lo(D_80075D24)($at)
    lw $a2, 0x4($v1)
    lw $v1, 0x0($a3)
    nop
    sltu $v0, $v1, $a2
.L8001573C:
    bne $v0, $zero, .L80015764
     ori $v0, $zero, 0xB
    addu $t3, $a2, $zero
    addiu $a1, $a1, 0x4
    addiu $t0, $t0, 0x1
    lw $a2, 0x0($a1)
    slti $v0, $t0, 0xB
    bne $v0, $zero, .L8001573C
     sltu $v0, $v1, $a2
    ori $v0, $zero, 0xB
.L80015764:
    bne $t0, $v0, .L80015778
     nop
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x0($a3)
.L80015778:
    lw $v0, %gp_rel(experience_count_steps)($gp)
    nop
    beq $v0, $zero, .L800157FC
     nop
    lw $v0, 0x0($a0)
    lw $a1, 0x0($a3)
    nop
    sltu $v0, $a1, $v0
    beq $v0, $zero, .L800157E4
     sltu $v0, $a1, $a2
    beq $v0, $zero, .L800157D8
     subu $v0, $a2, $t3
    lbu $v1, 0x0($t5)
    nop
    addu $v1, $v1, $v0
    srl $v0, $v1, 8
    addu $v0, $a1, $v0
    sw $v0, 0x0($a3)
    sb $v1, 0x0($t5)
    lw $v0, 0x0($a3)
    nop
    sltu $v0, $v0, $a2
    bne $v0, $zero, .L800157FC
     nop
.L800157D8:
    sw $a2, 0x0($a3)
    j .L800157FC
     sb $zero, 0x0($t5)
.L800157E4:
    sllv $v0, $s1, $t4
    lw $v1, %gp_rel(experience_count_done)($gp)
    lw $a0, 0x0($a0)
    or $v1, $v1, $v0
    sw $v1, %gp_rel(experience_count_done)($gp)
    sw $a0, 0x0($a3)
.L800157FC:
    lw $v0, %gp_rel(experience_count_done)($gp)
    nop
    srav $v0, $v0, $t4
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L80015838
     nop
    lui $at, %hi(D_80075DE8)
    addu $at, $at, $t4
    lbu $v1, %lo(D_80075DE8)($at)
    nop
    addu $v0, $v1, $t0
    addiu $v0, $v0, -0x1
    slti $v0, $v0, 0x63
    bne $v0, $zero, .L800158A0
     addu $v0, $v1, $t0
.L80015838:
    lui $at, %hi(D_8009C739)
    addu $at, $at, $t1
    lbu $v0, %lo(D_8009C739)($at)
    lui $at, %hi(D_8009D7ED)
    addu $at, $at, $t2
    sb $v0, %lo(D_8009D7ED)($at)
    lui $at, %hi(D_8009C774)
    addu $at, $at, $t1
    lw $v0, %lo(D_8009C774)($at)
    lui $at, %hi(D_8009D7E8)
    addu $at, $at, $t2
    sw $v0, %lo(D_8009D7E8)($at)
    lui $at, %hi(D_8009C7B8)
    addu $at, $at, $t1
    lw $v0, %lo(D_8009C7B8)($at)
    lui $at, %hi(experience_shown)
    addu $at, $at, $t2
    sw $v0, %lo(experience_shown)($at)
    lui $at, %hi(D_8009C759)
    addu $at, $at, $t1
    lbu $v0, %lo(D_8009C759)($at)
    lui $at, %hi(D_8009D7EC)
    addu $at, $at, $t2
    sb $v0, %lo(D_8009D7EC)($at)
    j .L8001593C
     nop
.L800158A0:
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8009D7ED)
    addu $at, $at, $t2
    sb $v0, %lo(D_8009D7ED)($at)
    lw $v0, 0x0($a3)
    lui $at, %hi(D_8009D7E8)
    addu $at, $at, $t2
    sw $v0, %lo(D_8009D7E8)($at)
    lw $v0, 0x0($a3)
    lui $at, %hi(D_8009D7EC)
    addu $at, $at, $t2
    sb $zero, %lo(D_8009D7EC)($at)
    subu $v0, $a2, $v0
    lui $at, %hi(experience_shown)
    addu $at, $at, $t2
    sw $v0, %lo(experience_shown)($at)
    beq $a2, $t3, .L8001593C
     nop
    lw $v1, 0x0($a3)
    nop
    subu $v1, $v1, $t3
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $v1, $a2, $t3
    divu $zero, $v0, $v1
    bne $v1, $zero, .L80015918
     nop
    break 7
.L80015918:
    mflo $v0
    lui $at, %hi(D_8009D7EC)
    addu $at, $at, $t2
    sb $v0, %lo(D_8009D7EC)($at)
    j .L8001593C
     nop
.L80015930:
    slti $v0, $a1, 0x9
    bne $v0, $zero, .L800156F8
     addiu $t1, $t1, 0x84
.L8001593C:
    lw $v0, %gp_rel(experience_hidden_levels)($gp)
    nop
    srav $v0, $v0, $t4
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80015960
     nop
    lui $at, %hi(D_8009D7ED)
    addu $at, $at, $t7
    sb $zero, %lo(D_8009D7ED)($at)
.L80015960:
    addiu $t7, $t7, 0xC
.L80015964:
    addiu $t5, $t5, 0x1
    addiu $t6, $t6, 0x30
    addiu $s0, $s0, 0x4
    addiu $t9, $t9, 0x4
    addiu $t4, $t4, 0x1
    slti $v0, $t4, 0x3
    bne $v0, $zero, .L800156B0
     addiu $t8, $t8, 0x30
    lw $v1, %gp_rel(experience_count_steps)($gp)
    lw $v0, %gp_rel(experience_count_done)($gp)
    addiu $v1, $v1, 0x1
    xori $v0, $v0, 0x7
    sltu $v0, $zero, $v0
    sw $v1, %gp_rel(experience_count_steps)($gp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 800159B0 TakeBattleItems
# WHAT IT DOES: Puts the items that were taken after a battle into the bag.
# HOW: An item joins the ones of its kind, up to 99, or takes the first empty place. From 384 on it
#      is materia, and each piece takes an empty place of its own.
# Entry: the four items in items_won. Exit: the bag.
.section .text.TakeBattleItems, "ax", @progbits
.globl TakeBattleItems
TakeBattleItems:
    addiu $sp, $sp, -0x8
    addu $t4, $zero, $zero
    addiu $t3, $zero, -0x1
    ori $t6, $zero, 0xFFFF
    lui $t5, %hi(item_stock)
    addiu $t5, $t5, %lo(item_stock)
    addiu $t7, $t5, 0x280
    addu $t2, $zero, $zero
.L800159D0:
    lui $at, %hi(D_8009D80C)
    addu $at, $at, $t2
    lhu $v0, %lo(D_8009D80C)($at)
    nop
    beq $v0, $zero, .L80015AE0
     nop
    lui $at, %hi(items_won)
    addu $at, $at, $t2
    lh $a0, %lo(items_won)($at)
    nop
    beq $a0, $t3, .L80015AE0
     addu $t1, $a0, $zero
    lui $at, %hi(D_8009D80A)
    addu $at, $at, $t2
    lh $a2, %lo(D_8009D80A)($at)
    slti $v0, $a0, 0x180
    beq $v0, $zero, .L80015AA8
     addiu $v1, $zero, -0x1
    addu $a1, $zero, $zero
    addu $t0, $a0, $zero
    addu $a3, $t5, $zero
.L80015A24:
    lhu $a0, 0x0($a3)
    nop
    andi $v0, $a0, 0x1FF
    bne $v0, $t0, .L80015A5C
     srl $v0, $a0, 9
    addu $a2, $a2, $v0
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L80015A50
     sll $v0, $a2, 9
    ori $a2, $zero, 0x63
    sll $v0, $a2, 9
.L80015A50:
    or $v0, $t1, $v0
    j .L80015A80
     sh $v0, 0x0($a3)
.L80015A5C:
    bne $a0, $t6, .L80015A70
     nop
    bne $v1, $t3, .L80015A70
     nop
    addu $v1, $a1, $zero
.L80015A70:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x140
    bne $v0, $zero, .L80015A24
     addiu $a3, $a3, 0x2
.L80015A80:
    ori $v0, $zero, 0x140
    bne $a1, $v0, .L80015AE0
     nop
    beq $v1, $t3, .L80015AE0
     sll $v0, $a2, 9
    sll $v1, $v1, 1
    addu $v1, $v1, $t5
    or $v0, $t1, $v0
    j .L80015AE0
     sh $v0, 0x0($v1)
.L80015AA8:
    addu $a1, $zero, $zero
    addiu $a0, $a0, -0x180
    addu $v1, $t7, $zero
.L80015AB4:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $t3, .L80015AD0
     nop
    addiu $a2, $a2, -0x1
    beq $a2, $zero, .L80015AE0
     sw $a0, 0x0($v1)
.L80015AD0:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x100
    bne $v0, $zero, .L80015AB4
     addiu $v1, $v1, 0x4
.L80015AE0:
    addiu $t4, $t4, 0x1
    slti $v0, $t4, 0x4
    bne $v0, $zero, .L800159D0
     addiu $t2, $t2, 0x6
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80015AFC GetCharacterLimitAttack
# WHAT IT DOES: Reads one value of a character's record of growth and limits.
# HOW: The record has 56 bytes and the values are kept with 128 added.
# Entry: the character, the place in the record. Exit: the value, or 127 when there is no such
#        character.
.section .text.GetCharacterLimitAttack, "ax", @progbits
.globl GetCharacterLimitAttack
GetCharacterLimitAttack:
    addiu $sp, $sp, -0x30
    sltiu $v0, $a0, 0x9
    beq $v0, $zero, .L80015B34
     ori $v1, $zero, 0x7F
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(character_limit_attacks)
    addiu $v1, $v1, %lo(character_limit_attacks)
    addu $v0, $v0, $v1
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    nop
    addiu $v1, $v0, -0x80
.L80015B34:
    addu $v0, $v1, $zero
    addiu $sp, $sp, 0x30
    jr $ra
     nop
