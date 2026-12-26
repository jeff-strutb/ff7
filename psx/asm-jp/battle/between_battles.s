# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A35F8 RunBattleArenaInterval
# WHAT IT DOES: Chooses the next battle of the arena, or ends the row.
# HOW: The formation names up to four battles and one of them is drawn. The programs of the arena are
#      loaded meanwhile. The party's HP and MP go to the save data. After each round but the eighth the
#      player is asked; saying no sets a bit of the end flags.
# Entry: nothing. Exit: the formation, or 0xFFFF for none.
.section .text.RunBattleArenaInterval, "ax", @progbits
.globl RunBattleArenaInterval
RunBattleArenaInterval:
    addiu $sp, $sp, -0x30
    sw $s6, 0x28($sp)
    ori $s6, $zero, 0xFFFF
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xFFFF
    ori $a0, $zero, 0x1
    lui $v1, %hi(D_80163A18)
    addiu $v1, $v1, %lo(D_80163A18)
    sw $ra, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800A3638:
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a2, .L800A364C
     sllv $v0, $a0, $a1
    or $s2, $s2, $v0
.L800A364C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800A3638
     addiu $v1, $v1, 0x2
    beq $s2, $zero, .L800A37C8
     ori $a0, $zero, 0x9
    lui $a1, 0x801C
    jal BattleFileLoad
     addu $a2, $zero, $zero
    lui $a0, %hi(RunBattleAnimations)
    addiu $a0, $a0, %lo(RunBattleAnimations)
    jal DiscWait
     ori $s5, $zero, 0xFFFF
    jal SetBinArchive
     lui $a0, 0x801C
    lui $s4, 0x801B
    ori $s3, $zero, 0x1
.L800A3690:
    jal GetBinEntryType
     nop
    andi $s0, $v0, 0xFFFF
    beq $s0, $s5, .L800A36C8
     sll $v0, $s0, 15
    addu $s1, $v0, $s4
    jal UnpackNextBinEntry
     addu $a0, $s1, $zero
    bne $s0, $s3, .L800A3690
     nop
    jal PictureLoad
     addu $a0, $s1, $zero
    j .L800A3690
     nop
.L800A36C8:
    jal PickRandomBit
     addu $a0, $s2, $zero
    jal GetHighestBit
     addu $a0, $v0, $zero
    addu $s1, $v0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
.L800A36E4:
    lui $at, %hi(party_members)
    addu $at, $at, $a1
    lbu $a3, %lo(party_members)($at)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A36F8:
    lui $at, %hi(character_records)
    addu $at, $at, $v1
    lbu $v0, %lo(character_records)($at)
    nop
    bne $v0, $a3, .L800A3748
     nop
    lui $at, %hi(D_800F8808)
    addu $at, $at, $a2
    lw $v0, %lo(D_800F8808)($at)
    lui $at, %hi(D_8009BDB4)
    addu $at, $at, $v1
    sh $v0, %lo(D_8009BDB4)($at)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $a2
    lhu $v0, %lo(D_800F8804)($at)
    lui $at, %hi(D_8009BDB8)
    addu $at, $at, $v1
    sh $v0, %lo(D_8009BDB8)($at)
    j .L800A375C
     addiu $a1, $a1, 0x1
.L800A3748:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A36F8
     addiu $v1, $v1, 0x84
    addiu $a1, $a1, 0x1
.L800A375C:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A36E4
     addiu $a2, $a2, 0x68
    lui $s0, %hi(D_80163B68)
    addiu $s0, $s0, %lo(D_80163B68)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L800A37CC
     addu $v0, $s6, $zero
    jal RunArenaPrompt
     nop
    beq $v0, $zero, .L800A37B0
     sll $v0, $s1, 1
    addu $v0, $s0, $v0
    lhu $s6, -0x150($v0)
    j .L800A37CC
     addu $v0, $s6, $zero
.L800A37B0:
    lui $v1, %hi(D_800F87C2)
    addiu $v1, $v1, %lo(D_800F87C2)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x4
    sh $v0, 0x0($v1)
.L800A37C8:
    addu $v0, $s6, $zero
.L800A37CC:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800A4844 AnswerBattlePrompt
# WHAT IT DOES: Takes the player's answer to the question a battle stops for.
# HOW: Bit 0 says there is an answer, bit 1 that it is yes.
# Entry: the answer. Exit: nothing; sets battlePromptAnswer.
.section .text.AnswerBattlePrompt, "ax", @progbits
.globl AnswerBattlePrompt
AnswerBattlePrompt:
    beq $a0, $zero, .L800A4850
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x3
.L800A4850:
    lui $at, %hi(battlePromptAnswer)
    sw $v0, %lo(battlePromptAnswer)($at)
    jr $ra
     nop

# @routine battle 800A4860 RunArenaPrompt
# WHAT IT DOES: Asks whether to go on to the next battle of the arena.
# HOW: Stops the clocks and the menus, lets four pictures pass, opens screen 28 and draws until it is
#      answered.
# Entry: nothing. Exit: 1 for yes.
.section .text.RunArenaPrompt, "ax", @progbits
.globl RunArenaPrompt
RunArenaPrompt:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v1, %hi(D_800F87CC)
    addiu $v1, $v1, %lo(D_800F87CC)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x0($v1)
    addu $s0, $zero, $zero
    lui $at, %hi(battlePromptAnswer)
    sw $zero, %lo(battlePromptAnswer)($at)
    ori $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $a0, $zero, $zero
.L800A4898:
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x4
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A4898
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
.L800A48BC:
    jal RunBattleAnimations
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800A48BC
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $v0, $zero, 0x1C
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal OpenBattleWindow
     ori $a2, $zero, 0x1C
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    bne $v0, $zero, .L800A4918
     nop
.L800A48FC:
    jal RunBattleAnimations
     nop
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    beq $v0, $zero, .L800A48FC
     nop
.L800A4918:
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A493C
     addu $v0, $s1, $zero
    jal ApplyArenaHandicap
     ori $s1, $zero, 0x1
    addu $v0, $s1, $zero
.L800A493C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A4954 RunPartySwitchPrompt
# WHAT IT DOES: Asks in the middle of a battle, when some of the enemies that could act are gone and others stay.
# HOW: As the arena's question, with screen 9. After it the clocks and the menus go on.
# Entry: nothing. Exit: 1 for yes.
.section .text.RunPartySwitchPrompt, "ax", @progbits
.globl RunPartySwitchPrompt
RunPartySwitchPrompt:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v1, %hi(D_800F87CC)
    addiu $v1, $v1, %lo(D_800F87CC)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x0($v1)
    addu $s0, $zero, $zero
    lui $at, %hi(battlePromptAnswer)
    sw $zero, %lo(battlePromptAnswer)($at)
    ori $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $a0, $zero, $zero
.L800A498C:
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x4
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A498C
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
.L800A49B0:
    jal RunBattleAnimations
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800A49B0
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $v0, $zero, 0x9
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal OpenBattleWindow
     ori $a2, $zero, 0x9
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    bne $v0, $zero, .L800A4A0C
     nop
.L800A49F0:
    jal RunBattleAnimations
     nop
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    beq $v0, $zero, .L800A49F0
     nop
.L800A4A0C:
    lui $v1, %hi(D_800F87CC)
    addiu $v1, $v1, %lo(D_800F87CC)
    lhu $v0, 0x0($v1)
    addu $s0, $zero, $zero
    andi $v0, $v0, 0xFFFD
    sh $v0, 0x0($v1)
    addu $a0, $zero, $zero
.L800A4A28:
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x6
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A4A28
     addu $a0, $zero, $zero
    lui $v0, %hi(battlePromptAnswer)
    lw $v0, %lo(battlePromptAnswer)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A4A68
     addu $v0, $s1, $zero
    ori $s1, $zero, 0x1
    addu $v0, $s1, $zero
.L800A4A68:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
