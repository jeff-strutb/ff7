# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800184C0 LinkFirstOrLastAction
# WHAT IT DOES: Applies a support materia that makes the member act by himself with the partner's
#      commands or spells.
# HOW: The partner's kind says what is added: 6 its own commands, 8 any command, 9 its best spell,
#      10 any spell, 11 its summon, 12 any summon. With commands the event's number is one higher.
# Entry: the support materia, which nothing uses, its level, the partner. Exit: the reactions.
.section .text.LinkFirstOrLastAction, "ax", @progbits
.globl LinkFirstOrLastAction
LinkFirstOrLastAction:
    addiu $sp, $sp, -0x18
    addu $a3, $a2, $zero
    andi $v1, $a3, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sh $zero, %gp_rel(reaction_event_step)($gp)
    andi $v0, $v0, 0xF
    addiu $v1, $v0, -0x6
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L80018598
     srl $a2, $a2, 8
    sll $v0, $v1, 2
    lui $at, %hi(D_800101A8)
    addiu $at, $at, %lo(D_800101A8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80018524:
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(reaction_event_step)($gp)
    andi $a0, $a1, 0xFF
    jal AddLinkedCommand
     andi $a1, $a3, 0xFF
    j .L80018598
     nop
.L80018540:
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(reaction_event_step)($gp)
    andi $a0, $a1, 0xFF
    j .L80018590
     ori $a1, $zero, 0xFD
.L80018554:
    andi $a0, $a1, 0xFF
    jal AddLinkedMagic
     andi $a1, $a3, 0xFF
    j .L80018598
     nop
.L80018568:
    andi $a0, $a1, 0xFF
    j .L80018590
     ori $a1, $zero, 0xFE
.L80018574:
    andi $a0, $a1, 0xFF
    jal AddLinkedSummon
     andi $a1, $a3, 0xFF
    j .L80018598
     nop
.L80018588:
    andi $a0, $a1, 0xFF
    ori $a1, $zero, 0xFF
.L80018590:
    jal AddLinkedMasterAction
     nop
.L80018598:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800101A8 D_800101A8
.section .rodata.D_800101A8, "a", @progbits
.globl D_800101A8
D_800101A8:
    .word .L80018524
    .word .L80018598
    .word .L80018540
    .word .L80018554
    .word .L80018568
    .word .L80018574
    .word .L80018588

# @routine main 800185A8 AddLinkedMasterAction
# WHAT IT DOES: Adds a reaction: when the event comes, the member does this.
# HOW: Nothing happens when all eight are taken. The chance is the support materia's value for its level.
# Entry: the support materia's level, the command or spell; 253 to 255 stand for any of a sort. Exit:
#      one reaction more.
.section .text.AddLinkedMasterAction, "ax", @progbits
.globl AddLinkedMasterAction
AddLinkedMasterAction:
    addu $a3, $a0, $zero
    lw $a0, %gp_rel(reaction_count)($gp)
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L80018628
     addu $a2, $a1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v0, %gp_rel(reaction_event)($gp)
    lbu $a1, %gp_rel(reaction_event_step)($gp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a1
    sb $v0, 0x24($a0)
    lw $a0, %gp_rel(reaction_count)($gp)
    lw $v1, %gp_rel(member_stats)($gp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sb $a2, 0x25($v1)
    lw $v0, %gp_rel(reaction_count)($gp)
    andi $a0, $a3, 0xFF
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(reaction_count)($gp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80062E53)
    addiu $at, $at, %lo(D_80062E53)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x26($v0)
.L80018628:
    jr $ra
     nop

# @routine main 80018630 AddLinkedCommand
# WHAT IT DOES: Adds reactions with the commands that a command materia gives.
# HOW: Only commands that need no choice are taken: 5, 6 and 8 to 12 as the first, 7 and 17 as the
#      second. The member must have the command already.
# Entry: the support materia's level, the partner and its AP. Exit: the reactions.
.section .text.AddLinkedCommand, "ax", @progbits
.globl AddLinkedCommand
AddLinkedCommand:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x1C($sp)
    jal GetMateriaLevel
     addu $a1, $a2, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $s0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L80018748
     andi $v0, $s1, 0xFF
    slti $v0, $a0, 0x7
    bne $v0, $zero, .L800186A4
     slti $v0, $a0, 0xD
    beq $v0, $zero, .L80018744
     slti $v0, $a0, 0x8
    bne $v0, $zero, .L80018748
     andi $v0, $s1, 0xFF
.L800186A4:
    jal FindCollectedCommand
     nop
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L80018744
     ori $v0, $zero, 0x8
    lw $a0, %gp_rel(reaction_count)($gp)
    nop
    beq $a0, $v0, .L80018744
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v0, %gp_rel(reaction_event)($gp)
    lbu $a1, %gp_rel(reaction_event_step)($gp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a1
    sb $v0, 0x24($a0)
    lw $v0, %gp_rel(reaction_count)($gp)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x25($v0)
    lw $v0, %gp_rel(reaction_count)($gp)
    andi $a0, $s2, 0xFF
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(reaction_count)($gp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80062E53)
    addiu $at, $at, %lo(D_80062E53)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x26($v0)
.L80018744:
    andi $v0, $s1, 0xFF
.L80018748:
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s0, $v1, 2
    lui $at, %hi(D_800730DF)
    addiu $at, $at, %lo(D_800730DF)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x7
    beq $a0, $v0, .L80018778
     ori $v0, $zero, 0x11
    bne $a0, $v0, .L80018818
     nop
.L80018778:
    jal FindCollectedCommand
     nop
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L80018818
     ori $v0, $zero, 0x8
    lw $a0, %gp_rel(reaction_count)($gp)
    nop
    beq $a0, $v0, .L80018818
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v0, %gp_rel(reaction_event)($gp)
    lbu $a1, %gp_rel(reaction_event_step)($gp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a1
    sb $v0, 0x24($a0)
    lw $v0, %gp_rel(reaction_count)($gp)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800730DF)
    addiu $at, $at, %lo(D_800730DF)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x25($v0)
    lw $v0, %gp_rel(reaction_count)($gp)
    andi $a0, $s2, 0xFF
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(reaction_count)($gp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80062E53)
    addiu $at, $at, %lo(D_80062E53)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x26($v0)
.L80018818:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018834 AddLinkedMagic
# WHAT IT DOES: Adds a reaction with the best spell of a magic materia.
# HOW: Goes down from the materia's level to the first one that gives a spell.
# Entry: the support materia's level, the partner and its AP. Exit: the reactions.
.section .text.AddLinkedMagic, "ax", @progbits
.globl AddLinkedMagic
AddLinkedMagic:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $a1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     addu $a1, $a2, $zero
    addu $a0, $v0, $zero
    blez $a0, .L8001891C
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $a1, $v0, 2
    lui $a3, %hi(D_800730DD)
    addiu $a3, $a3, %lo(D_800730DD)
    addu $v0, $a1, $a0
.L80018878:
    addu $a2, $v0, $a3
    lbu $v1, 0x0($a2)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80018914
     addiu $a0, $a0, -0x1
    lw $a0, %gp_rel(reaction_count)($gp)
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L8001891C
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v0, %gp_rel(reaction_event)($gp)
    lbu $a1, %gp_rel(reaction_event_step)($gp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a1
    sb $v0, 0x24($a0)
    lw $v0, %gp_rel(reaction_count)($gp)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lbu $a0, 0x0($a2)
    addu $v0, $v0, $v1
    sb $a0, 0x25($v0)
    lw $v1, %gp_rel(reaction_count)($gp)
    nop
    addiu $v0, $v1, 0x1
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    andi $v1, $s1, 0xFF
    sw $v0, %gp_rel(reaction_count)($gp)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80062E53)
    addiu $at, $at, %lo(D_80062E53)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    j .L8001891C
     sb $v1, 0x26($v0)
.L80018914:
    bgtz $a0, .L80018878
     addu $v0, $a1, $a0
.L8001891C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018934 AddLinkedSummon
# WHAT IT DOES: Adds a reaction with the summon of a summon materia.
# HOW: The summon is the materia's first value.
# Entry: the support materia's level, the partner and its AP. Exit: the reactions.
.section .text.AddLinkedSummon, "ax", @progbits
.globl AddLinkedSummon
AddLinkedSummon:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $a1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     addu $a1, $a2, $zero
    lw $a0, %gp_rel(reaction_count)($gp)
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L800189EC
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v0, %gp_rel(reaction_event)($gp)
    lbu $a1, %gp_rel(reaction_event_step)($gp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $a1
    sb $v0, 0x24($a0)
    lw $v0, %gp_rel(reaction_count)($gp)
    lw $v1, %gp_rel(member_stats)($gp)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a0
    sb $v0, 0x25($v1)
    lw $v0, %gp_rel(reaction_count)($gp)
    andi $a0, $s1, 0xFF
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(reaction_count)($gp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80062E53)
    addiu $at, $at, %lo(D_80062E53)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    sb $a0, 0x26($v0)
.L800189EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018A04 RaiseSummonTurbo
# WHAT IT DOES: Raises the cost of the summons that a summon materia gives.
# HOW: The upper three bits of a line's link count the steps, five at most.
# Entry: the support materia's level, the partner and its AP. Exit: the spell lines.
.section .text.RaiseSummonTurbo, "ax", @progbits
.globl RaiseSummonTurbo
RaiseSummonTurbo:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $a1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     addu $a1, $a2, $zero
    addu $a2, $v0, $zero
    blez $a2, .L80018A98
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $t0, $v0, 2
    lui $t1, %hi(D_800730DD)
    addiu $t1, $t1, %lo(D_800730DD)
    andi $a0, $s1, 0xFF
.L80018A48:
    addu $v0, $t0, $a2
    addu $v0, $v0, $t1
    lbu $v0, 0x0($v0)
    lw $v1, %gp_rel(member_stats)($gp)
    sll $v0, $v0, 3
    addu $a3, $v1, $v0
    lbu $v1, 0x10F($a3)
    nop
    srl $v0, $v1, 5
    addu $a1, $v0, $a0
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L80018A80
     andi $v1, $v1, 0x1F
    ori $a1, $zero, 0x5
.L80018A80:
    andi $v0, $a1, 0x7
    sll $v0, $v0, 5
    or $v1, $v1, $v0
    addiu $a2, $a2, -0x1
    bgtz $a2, .L80018A48
     sb $v1, 0x10F($a3)
.L80018A98:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018AB0 RaiseAllSummonsTurbo
# WHAT IT DOES: Raises the cost of all summons.
# HOW: As for one summon, over the sixteen lines behind the magic.
# Entry: the support materia's level. Exit: the spell lines.
.section .text.RaiseAllSummonsTurbo, "ax", @progbits
.globl RaiseAllSummonsTurbo
RaiseAllSummonsTurbo:
    addu $t0, $zero, $zero
    andi $a0, $a0, 0xFF
    ori $a3, $zero, 0x1C0
.L80018ABC:
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    addu $a2, $v0, $a3
    lbu $a1, 0x10F($a2)
    nop
    srl $v0, $a1, 5
    addu $v1, $v0, $a0
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L80018AE8
     addiu $a3, $a3, 0x8
    ori $v1, $zero, 0x5
.L80018AE8:
    andi $v0, $a1, 0x1F
    andi $v1, $v1, 0x7
    sll $v1, $v1, 5
    or $v0, $v0, $v1
    sb $v0, 0x10F($a2)
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x10
    bne $v0, $zero, .L80018ABC
     nop
    jr $ra
     nop

# @routine main 80018B14 RaiseAllMagicTurbo
# WHAT IT DOES: Raises the cost of all magic the member has.
# HOW: Looks every spell up in the list of those the materia gave.
# Entry: the support materia's level. Exit: the new spells' links.
.section .text.RaiseAllMagicTurbo, "ax", @progbits
.globl RaiseAllMagicTurbo
RaiseAllMagicTurbo:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x18($sp)
.L80018B2C:
    jal FindCollectedSpell
     andi $a0, $s0, 0xFF
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80018B90
     sll $v0, $v1, 2
    addu $a2, $v0, $v1
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $a2
    lbu $a1, 0x0($at)
    andi $v0, $s1, 0xFF
    srl $v1, $a1, 5
    addu $a0, $v1, $v0
    slti $v0, $a0, 0x6
    bne $v0, $zero, .L80018B74
     andi $v1, $a1, 0x1F
    ori $a0, $zero, 0x5
.L80018B74:
    andi $v0, $a0, 0x7
    sll $v0, $v0, 5
    or $v1, $v1, $v0
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $a2
    sb $v1, 0x0($at)
.L80018B90:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x38
    bne $v0, $zero, .L80018B2C
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018BB8 RaiseMagicTurbo
# WHAT IT DOES: Raises the cost of the spells that a magic materia gives.
# HOW: Goes over the spells up to the materia's level.
# Entry: the support materia's level, the partner and its AP. Exit: the new spells' links.
.section .text.RaiseMagicTurbo, "ax", @progbits
.globl RaiseMagicTurbo
RaiseMagicTurbo:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a1, 0xFF
    addu $a0, $s1, $zero
    addu $a1, $a2, $zero
    sw $ra, 0x1C($sp)
    jal GetMateriaLevel
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    blez $s0, .L80018C78
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $s1, $v0, 2
    addu $v0, $s1, $s0
.L80018BF8:
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal FindCollectedSpell
     nop
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80018C6C
     sll $v0, $v1, 2
    addu $a2, $v0, $v1
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $a2
    lbu $a1, 0x0($at)
    andi $v0, $s2, 0xFF
    srl $v1, $a1, 5
    addu $a0, $v1, $v0
    slti $v0, $a0, 0x6
    bne $v0, $zero, .L80018C50
     andi $v1, $a1, 0x1F
    ori $a0, $zero, 0x5
.L80018C50:
    andi $v0, $a0, 0x7
    sll $v0, $v0, 5
    or $v1, $v1, $v0
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $a2
    sb $v1, 0x0($at)
.L80018C6C:
    addiu $s0, $s0, -0x1
    bgtz $s0, .L80018BF8
     addu $v0, $s1, $s0
.L80018C78:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018C94 RaiseTurboLevel
# WHAT IT DOES: Applies the support materia with effect 88, which makes spells dearer.
# HOW: The partner's kind says which spells: 9 its own, 10 all magic, 11 its summon, 12 all summons.
# Entry: the support materia's level, the partner. Exit: nothing.
.section .text.RaiseTurboLevel, "ax", @progbits
.globl RaiseTurboLevel
RaiseTurboLevel:
    addiu $sp, $sp, -0x18
    andi $a3, $a1, 0xFF
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v1, $v0, 0xF
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L80018CFC
     srl $a2, $a1, 8
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L80018D3C
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L80018D10
     ori $v0, $zero, 0xB
    beq $v1, $v0, .L80018D20
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L80018D34
     nop
    j .L80018D3C
     nop
.L80018CFC:
    andi $a0, $a0, 0xFF
    jal RaiseMagicTurbo
     addu $a1, $a3, $zero
    j .L80018D3C
     nop
.L80018D10:
    jal RaiseAllMagicTurbo
     andi $a0, $a0, 0xFF
    j .L80018D3C
     nop
.L80018D20:
    andi $a0, $a0, 0xFF
    jal RaiseSummonTurbo
     addu $a1, $a3, $zero
    j .L80018D3C
     nop
.L80018D34:
    jal RaiseAllSummonsTurbo
     andi $a0, $a0, 0xFF
.L80018D3C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80018D4C AddBonusFlagToLinked
# WHAT IT DOES: Marks what the partner gives with the bit of a support materia.
# HOW: The partner's kind says what is marked: 6 its commands, 8 all commands, 9 its spells, 10 all
#      magic, 11 its summon, 12 all summons.
# Entry: the partner; the bit in support_link_bit. Exit: nothing.
.section .text.AddBonusFlagToLinked, "ax", @progbits
.globl AddBonusFlagToLinked
AddBonusFlagToLinked:
    addiu $sp, $sp, -0x18
    addu $a2, $a0, $zero
    andi $v1, $a2, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xF
    addiu $v1, $v0, -0x6
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L80018E08
     srl $a1, $a0, 8
    sll $v0, $v1, 2
    lui $at, %hi(D_800101C8)
    addiu $at, $at, %lo(D_800101C8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80018DB0:
    jal AddCommandBonusFlag
     andi $a0, $a2, 0xFF
    j .L80018E08
     nop
.L80018DC0:
    jal AddAllCommandsBonusFlag
     nop
    j .L80018E08
     nop
.L80018DD0:
    jal AddMagicBonusFlag
     andi $a0, $a2, 0xFF
    j .L80018E08
     nop
.L80018DE0:
    jal AddAllMagicBonusFlag
     nop
    j .L80018E08
     nop
.L80018DF0:
    jal AddSummonBonusFlag
     andi $a0, $a2, 0xFF
    j .L80018E08
     nop
.L80018E00:
    jal AddAllSummonsBonusFlag
     nop
.L80018E08:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800101C8 D_800101C8
.section .rodata.D_800101C8, "a", @progbits
.globl D_800101C8
D_800101C8:
    .word .L80018DB0
    .word .L80018E08
    .word .L80018DC0
    .word .L80018DD0
    .word .L80018DE0
    .word .L80018DF0
    .word .L80018E00

# @routine main 80018E18 AddSummonBonusFlag
# WHAT IT DOES: Marks the summons of a summon materia with a support materia's bit.
# HOW: Goes over the values up to the materia's level.
# Entry: the materia and its AP; the bit in support_link_bit. Exit: the spell lines.
.section .text.AddSummonBonusFlag, "ax", @progbits
.globl AddSummonBonusFlag
AddSummonBonusFlag:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    blez $a1, .L80018E7C
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $a2, $v0, 2
    lui $a3, %hi(D_800730DD)
    addiu $a3, $a3, %lo(D_800730DD)
.L80018E4C:
    addu $v0, $a2, $a1
    addu $v0, $v0, $a3
    lbu $v0, 0x0($v0)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lbu $v0, 0x10F($v1)
    addiu $a1, $a1, -0x1
    or $v0, $v0, $a0
    bgtz $a1, .L80018E4C
     sb $v0, 0x10F($v1)
.L80018E7C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80018E90 AddAllSummonsBonusFlag
# WHAT IT DOES: Marks all summons with a support materia's bit.
# HOW: The sixteen lines behind the magic.
# Entry: the bit in support_link_bit. Exit: the spell lines.
.section .text.AddAllSummonsBonusFlag, "ax", @progbits
.globl AddAllSummonsBonusFlag
AddAllSummonsBonusFlag:
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x1C0
.L80018E98:
    addiu $a2, $a2, 0x1
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    addu $v1, $v1, $a1
    lbu $v0, 0x10F($v1)
    nop
    or $v0, $v0, $a0
    sb $v0, 0x10F($v1)
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L80018E98
     addiu $a1, $a1, 0x8
    jr $ra
     nop

# @routine main 80018ECC AddCommandBonusFlag
# WHAT IT DOES: Marks the commands of a command materia with a support materia's bit.
# HOW: The first command always, the second only when it is 7 or 17.
# Entry: the materia, its AP, which nothing uses; the bit in support_link_bit. Exit: the new commands.
.section .text.AddCommandBonusFlag, "ax", @progbits
.globl AddCommandBonusFlag
AddCommandBonusFlag:
    addiu $sp, $sp, -0x20
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sw $s0, 0x10($sp)
    sll $s0, $v0, 2
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FindCollectedCommand
     addiu $s1, $zero, -0x1
    addu $v1, $v0, $zero
    beq $v1, $s1, .L80018F40
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    nop
    or $v1, $v1, $a0
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L80018F40:
    lui $at, %hi(D_800730DF)
    addiu $at, $at, %lo(D_800730DF)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x7
    beq $a0, $v0, .L80018F64
     ori $v0, $zero, 0x11
    bne $a0, $v0, .L80018FA8
     nop
.L80018F64:
    jal FindCollectedCommand
     nop
    addu $v1, $v0, $zero
    beq $v1, $s1, .L80018FA8
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    nop
    or $v1, $v1, $a0
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L80018FA8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80018FC0 AddAllCommandsBonusFlag
# WHAT IT DOES: Marks all commands with a support materia's bit.
# HOW: Looks each of the sixteen up by its number, so an empty line marks the first empty one.
# Entry: the bit in support_link_bit. Exit: the new commands.
.section .text.AddAllCommandsBonusFlag, "ax", @progbits
.globl AddAllCommandsBonusFlag
AddAllCommandsBonusFlag:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x1C($sp)
.L80018FE0:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal FindCollectedCommand
     nop
    addu $v1, $v0, $zero
    beq $v1, $s2, .L80019038
     addiu $s0, $s0, 0x3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    nop
    or $v1, $v1, $a0
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L80019038:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L80018FE0
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80019064 AddAllMagicBonusFlag
# WHAT IT DOES: Marks all magic the member has with a support materia's bit.
# HOW: Looks every spell up in the list of those the materia gave.
# Entry: the bit in support_link_bit. Exit: the new spells.
.section .text.AddAllMagicBonusFlag, "ax", @progbits
.globl AddAllMagicBonusFlag
AddAllMagicBonusFlag:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s1, 0x14($sp)
    addiu $s1, $zero, -0x1
    sw $ra, 0x18($sp)
.L8001907C:
    jal FindCollectedSpell
     andi $a0, $s0, 0xFF
    addu $v1, $v0, $zero
    beq $v1, $s1, .L800190C4
     addiu $s0, $s0, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    nop
    or $v1, $v1, $a0
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800190C4:
    slti $v0, $s0, 0x38
    bne $v0, $zero, .L8001907C
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800190E8 AddMagicBonusFlag
# WHAT IT DOES: Marks the spells of a magic materia with a support materia's bit.
# HOW: Goes over the spells up to the materia's level.
# Entry: the materia and its AP; the bit in support_link_bit. Exit: the new spells.
.section .text.AddMagicBonusFlag, "ax", @progbits
.globl AddMagicBonusFlag
AddMagicBonusFlag:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    andi $s1, $a0, 0xFF
    addu $a0, $s1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal GetMateriaLevel
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    blez $s0, .L80019184
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $s1, $v0, 2
    lui $s2, %hi(D_800730DD)
    addiu $s2, $s2, %lo(D_800730DD)
    addu $v0, $s1, $s0
.L80019128:
    addu $v0, $v0, $s2
    lbu $a0, 0x0($v0)
    jal FindCollectedSpell
     nop
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L8001917C
     addiu $s0, $s0, -0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lbu $a0, %gp_rel(support_link_bit)($gp)
    nop
    or $v1, $v1, $a0
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L8001917C:
    bgtz $s0, .L80019128
     addu $v0, $s1, $s0
.L80019184:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800191A0 AddQuadraUses
# WHAT IT DOES: Applies the support materia with effect 99, which lets a spell work four times.
# HOW: The partner's kind says which spells: 9 its own, 10 all magic, 11 its summon, 12 all summons.
# Entry: the support materia, which nothing uses, its level, the partner. Exit: nothing.
.section .text.AddQuadraUses, "ax", @progbits
.globl AddQuadraUses
AddQuadraUses:
    addiu $sp, $sp, -0x18
    addu $a0, $a1, $zero
    andi $a1, $a2, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v1, $v0, 0xF
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L8001920C
     srl $a2, $a2, 8
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L80019244
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L8001921C
     ori $v0, $zero, 0xB
    beq $v1, $v0, .L8001922C
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L8001923C
     nop
    j .L80019244
     nop
.L8001920C:
    jal AddMagicQuadra
     andi $a0, $a0, 0xFF
    j .L80019244
     nop
.L8001921C:
    jal AddAllMagicQuadra
     andi $a0, $a0, 0xFF
    j .L80019244
     nop
.L8001922C:
    jal AddSummonQuadra
     andi $a0, $a0, 0xFF
    j .L80019244
     nop
.L8001923C:
    jal AddAllSummonsQuadra
     andi $a0, $a0, 0xFF
.L80019244:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80019254 AddMagicQuadra
# WHAT IT DOES: Lets the spells of a magic materia work four times.
# HOW: Counts the support materia and adds its level to the times it can be used.
# Entry: the support materia's level, the partner and its AP. Exit: the new spells.
.section .text.AddMagicQuadra, "ax", @progbits
.globl AddMagicQuadra
AddMagicQuadra:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a1, 0xFF
    addu $a0, $s1, $zero
    addu $a1, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal GetMateriaLevel
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    blez $s0, .L80019318
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $s1, $v0, 2
    lui $s3, %hi(D_800730DD)
    addiu $s3, $s3, %lo(D_800730DD)
    addu $v0, $s1, $s0
.L800192A0:
    addu $v0, $v0, $s3
    lbu $a0, 0x0($v0)
    jal FindCollectedSpell
     nop
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80019310
     addiu $s0, $s0, -0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80069556)
    addiu $at, $at, %lo(D_80069556)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80069557)
    addiu $at, $at, %lo(D_80069557)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    addu $a0, $s2, $a0
    lui $at, %hi(D_80069556)
    addiu $at, $at, %lo(D_80069556)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_80069557)
    addiu $at, $at, %lo(D_80069557)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
.L80019310:
    bgtz $s0, .L800192A0
     addu $v0, $s1, $s0
.L80019318:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80019338 AddAllMagicQuadra
# WHAT IT DOES: Lets all magic work four times.
# HOW: As for one materia, over the whole list.
# Entry: the support materia's level. Exit: the new spells.
.section .text.AddAllMagicQuadra, "ax", @progbits
.globl AddAllMagicQuadra
AddAllMagicQuadra:
    addu $a2, $zero, $zero
    lui $v1, %hi(D_80069557)
    addiu $v1, $v1, %lo(D_80069557)
    addiu $a1, $v1, -0x1
.L80019348:
    lbu $v0, 0x0($a1)
    addiu $a2, $a2, 0x1
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    addiu $a1, $a1, 0x5
    addu $v0, $a0, $v0
    sb $v0, 0x0($v1)
    slti $v0, $a2, 0x38
    bne $v0, $zero, .L80019348
     addiu $v1, $v1, 0x5
    jr $ra
     nop

# @routine main 8001937C AddSummonQuadra
# WHAT IT DOES: Lets the summon of a summon materia work four times.
# HOW: The summons have tables of their own.
# Entry: the support materia's level, the partner, its AP, which nothing uses. Exit: the two tables.
.section .text.AddSummonQuadra, "ax", @progbits
.globl AddSummonQuadra
AddSummonQuadra:
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    addiu $v1, $v1, -0x38
    lui $at, %hi(summon_quadra_times)
    addiu $at, $at, %lo(summon_quadra_times)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(summon_quadra_uses)
    addiu $at, $at, %lo(summon_quadra_uses)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    addiu $v0, $v0, 0x1
    addu $a1, $a1, $a0
    lui $at, %hi(summon_quadra_times)
    addiu $at, $at, %lo(summon_quadra_times)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(summon_quadra_uses)
    addiu $at, $at, %lo(summon_quadra_uses)
    addu $at, $at, $v1
    sb $a1, 0x0($at)
    jr $ra
     nop

# @routine main 800193F4 AddAllSummonsQuadra
# WHAT IT DOES: Lets all summons work four times.
# HOW: As for one, over the sixteen summons.
# Entry: the support materia's level. Exit: the two tables.
.section .text.AddAllSummonsQuadra, "ax", @progbits
.globl AddAllSummonsQuadra
AddAllSummonsQuadra:
    lui $v1, %hi(summon_quadra_uses)
    addiu $v1, $v1, %lo(summon_quadra_uses)
    lui $a1, %hi(summon_quadra_times)
    addiu $a1, $a1, %lo(summon_quadra_times)
    addiu $a2, $v1, 0x10
.L80019408:
    lbu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    nop
    addu $v0, $a0, $v0
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a2
    bne $v0, $zero, .L80019408
     addiu $a1, $a1, 0x1
    jr $ra
     nop

# @routine main 80019440 AddAllTargetUses
# WHAT IT DOES: Applies the support materia with effect 81, which lets magic reach all targets.
# HOW: The partner's kind says which spells: 9 its own, 10 all magic. Summons are left alone.
# Entry: the support materia, which nothing uses, its level, the partner. Exit: nothing.
.section .text.AddAllTargetUses, "ax", @progbits
.globl AddAllTargetUses
AddAllTargetUses:
    addiu $sp, $sp, -0x18
    addu $a0, $a1, $zero
    andi $a1, $a2, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v1, $v0, 0xF
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L80019494
     srl $a2, $a2, 8
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L800194A4
     nop
    j .L800194AC
     nop
.L80019494:
    jal AddMagicTargetUses
     andi $a0, $a0, 0xFF
    j .L800194AC
     nop
.L800194A4:
    jal AddAllMagicTargetUses
     andi $a0, $a0, 0xFF
.L800194AC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800194BC AddAllMagicTargetUses
# WHAT IT DOES: Lets all magic the member has reach all targets a few times more.
# HOW: Adds the level to the uses of every spell found.
# Entry: the support materia's level. Exit: the new spells.
.section .text.AddAllMagicTargetUses, "ax", @progbits
.globl AddAllMagicTargetUses
AddAllMagicTargetUses:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $ra, 0x1C($sp)
.L800194DC:
    jal FindCollectedSpell
     andi $a0, $s0, 0xFF
    beq $v0, $s2, .L8001951C
     addiu $s0, $s0, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $s1, $v0
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L8001951C:
    slti $v0, $s0, 0x38
    bne $v0, $zero, .L800194DC
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80019544 AddMagicTargetUses
# WHAT IT DOES: Lets the spells of a magic materia reach all targets a few times more.
# HOW: Adds the level to the uses of each spell up to the materia's level.
# Entry: the support materia's level, the partner and its AP. Exit: the new spells.
.section .text.AddMagicTargetUses, "ax", @progbits
.globl AddMagicTargetUses
AddMagicTargetUses:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a1, 0xFF
    addu $a0, $s1, $zero
    addu $a1, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal GetMateriaLevel
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    blez $s0, .L800195E8
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $s1, $v0, 2
    lui $s3, %hi(D_800730DD)
    addiu $s3, $s3, %lo(D_800730DD)
    addu $v0, $s1, $s0
.L80019590:
    addu $v0, $v0, $s3
    lbu $a0, 0x0($v0)
    jal FindCollectedSpell
     nop
    addu $a0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L800195E0
     addiu $s0, $s0, -0x1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $s2, $v0
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800195E0:
    bgtz $s0, .L80019590
     addu $v0, $s1, $s0
.L800195E8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80019608 FindCollectedCommand
# WHAT IT DOES: Finds a command among those the materia gave.
# HOW: Looks through the sixteen lines.
# Entry: the command. Exit: its line, or -1.
.section .text.FindCollectedCommand, "ax", @progbits
.globl FindCollectedCommand
FindCollectedCommand:
    addu $v1, $zero, $zero
    andi $a0, $a0, 0xFF
    addu $a1, $zero, $zero
.L80019614:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L80019644
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L80019614
     addiu $a1, $a1, 0x3
    addiu $v0, $zero, -0x1
.L80019644:
    jr $ra
     nop

# @routine main 8001964C FindCollectedSpell
# WHAT IT DOES: Finds a spell among those the materia gave.
# HOW: Looks through the 56 lines.
# Entry: the spell. Exit: its line, or -1.
.section .text.FindCollectedSpell, "ax", @progbits
.globl FindCollectedSpell
FindCollectedSpell:
    addu $v1, $zero, $zero
    andi $a0, $a0, 0xFF
    addu $a1, $zero, $zero
.L80019658:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L80019688
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x38
    bne $v0, $zero, .L80019658
     addiu $a1, $a1, 0x5
    addiu $v0, $zero, -0x1
.L80019688:
    jr $ra
     nop
