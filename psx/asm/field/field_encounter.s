# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800AB9C8 EncounterChance
# WHAT IT DOES: Gives a chance number for the encounters.
# HOW: Goes through the table of 256 numbers and takes an offset off that grows by 13 with every round.
# Entry: nothing. Exit: 0 to 255.
.section .text.EncounterChance, "ax", @progbits
.globl EncounterChance
EncounterChance:
    lui $v0, %hi(encounter_place)
    lbu $v0, %lo(encounter_place)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(encounter_place)
    sb $v0, %lo(encounter_place)($at)
    lui $v1, %hi(encounter_place)
    lbu $v1, %lo(encounter_place)($v1)
    nop
    bne $v1, $zero, .L800ABA0C
     nop
    lui $v0, %hi(encounter_shift)
    lbu $v0, %lo(encounter_shift)($v0)
    nop
    addiu $v0, $v0, 0xD
    lui $at, %hi(encounter_shift)
    sb $v0, %lo(encounter_shift)($at)
.L800ABA0C:
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(encounter_shift)
    lbu $v1, %lo(encounter_shift)($v1)
    nop
    subu $v0, $v0, $v1
    jr $ra
     andi $v0, $v0, 0xFF

# @routine field 800ABA34 EncounterPick
# WHAT IT DOES: Gives a chance number for the choice of the battle.
# HOW: Goes through the table of 256 numbers with a place of its own.
# Entry: nothing. Exit: 0 to 255.
.section .text.EncounterPick, "ax", @progbits
.globl EncounterPick
EncounterPick:
    lui $v0, %hi(battle_pick_place)
    lbu $v0, %lo(battle_pick_place)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(battle_pick_place)
    sb $v0, %lo(battle_pick_place)($at)
    lui $v0, %hi(battle_pick_place)
    lbu $v0, %lo(battle_pick_place)($v0)
    nop
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    jr $ra
     nop

# @routine field 800ABA70 EncounterStep
# WHAT IT DOES: Decides at a walked step whether a battle comes up, and which.
# HOW: Every eighth step the danger grows by the model's speed over the table's rate, and is weighed against a
#      chance number. The battle is one of four special ones or one of six common ones, each with a chance of 64ths;
#      the bit 0x80 of the party's rate halves those of three special ones. The last common battle is not given
#      twice running, but for one more draw.
# Entry: nothing. Exit: the command and the battle in the field's state.
.section .text.EncounterStep, "ax", @progbits
.globl EncounterStep
EncounterStep:
    lui $v0, %hi(D_8009AC30)
    lbu $v0, %lo(D_8009AC30)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L800ABAA0
     sw $s0, 0x18($sp)
    lui $s1, %hi(encounter_tables)
    lw $s1, %lo(encounter_tables)($s1)
    j .L800ABAB0
     nop
.L800ABAA0:
    lui $v0, %hi(encounter_tables)
    lw $v0, %lo(encounter_tables)($v0)
    nop
    addiu $s1, $v0, 0x18
.L800ABAB0:
    lui $v0, %hi(encounterStepCount)
    lbu $v0, %lo(encounterStepCount)($v0)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(encounterStepCount)
    sb $v0, %lo(encounterStepCount)($at)
    lui $v0, %hi(encounterStepCount)
    lbu $v0, %lo(encounterStepCount)($v0)
    nop
    bne $v0, $zero, .L800ABEF0
     nop
    jal HealCatsBellWearers
     nop
    lui $v0, %hi(saved_walk_count_low)
    addiu $v0, $v0, %lo(saved_walk_count_low)
    lbu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sb $v1, 0x0($v0)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800ABB28
     ori $v0, $zero, 0xFF
    lui $v1, %hi(saved_walk_count_high)
    lbu $v1, %lo(saved_walk_count_high)($v1)
    nop
    beq $v1, $v0, .L800ABB28
     addiu $v0, $v1, 0x1
    lui $at, %hi(saved_walk_count_high)
    sb $v0, %lo(saved_walk_count_high)($at)
.L800ABB28:
    lhu $a0, 0x0($s1)
    nop
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800ABEF0
     nop
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    bne $v0, $zero, .L800ABEF0
     nop
    lui $v0, %hi(D_8009AC2F)
    lbu $v0, %lo(D_8009AC2F)($v0)
    nop
    bne $v0, $zero, .L800ABEF0
     nop
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074F14)
    addiu $at, $at, %lo(D_80074F14)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    srl $v0, $a0, 8
    div $zero, $v1, $v0
    bne $v0, $zero, .L800ABBA0
     nop
    break 7
.L800ABBA0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800ABBB8
     lui $at, 0x8000
    bne $v1, $at, .L800ABBB8
     nop
    break 6
.L800ABBB8:
    mflo $v1
    lui $v0, %hi(encounter_danger)
    lhu $v0, %lo(encounter_danger)($v0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(encounter_danger)
    sh $v0, %lo(encounter_danger)($at)
    jal EncounterChance
     nop
    lui $v1, %hi(preemptive_bonus)
    lbu $v1, %lo(preemptive_bonus)($v1)
    andi $v0, $v0, 0xFF
    andi $v1, $v1, 0x7F
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABC08
     ori $v0, $zero, 0x4
    lui $at, %hi(battle_request_flags)
    sb $v0, %lo(battle_request_flags)($at)
    j .L800ABC10
     nop
.L800ABC08:
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
.L800ABC10:
    jal EncounterChance
     nop
    lui $a0, %hi(encounter_danger)
    lhu $a0, %lo(encounter_danger)($a0)
    lui $v1, %hi(encounter_rate)
    lbu $v1, %lo(encounter_rate)($v1)
    nop
    mult $a0, $v1
    andi $v0, $v0, 0xFF
    mflo $v1
    srl $v1, $v1, 12
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABEF0
     nop
    jal NextFieldDrop
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009ABF5)
    sb $v0, %lo(D_8009ABF5)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(randomBattlePending)
    sb $v0, %lo(randomBattlePending)($at)
    jal EncounterPick
     nop
    andi $v0, $v0, 0xFF
    lui $v1, %hi(preemptive_bonus)
    lbu $v1, %lo(preemptive_bonus)($v1)
    nop
    andi $v1, $v1, 0x80
    bne $v1, $zero, .L800ABCA0
     srl $a0, $v0, 2
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    j .L800ABCB0
     sra $s0, $v0, 26
.L800ABCA0:
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    sra $s0, $v0, 27
.L800ABCB0:
    andi $v0, $a0, 0xFF
    andi $v1, $s0, 0xFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABCD8
     nop
    lhu $v0, 0xE($s1)
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
    j .L800ABDD4
     andi $v0, $v0, 0x3FF
.L800ABCD8:
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800ABD04
     nop
    lhu $v0, 0x10($s1)
    nop
    sll $v0, $v0, 16
    j .L800ABD14
     sra $v0, $v0, 26
.L800ABD04:
    lhu $v0, 0x10($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 27
.L800ABD14:
    addu $s0, $s0, $v0
    andi $a2, $a0, 0xFF
    andi $v0, $s0, 0xFF
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800ABD40
     nop
    lhu $v0, 0x10($s1)
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
    j .L800ABDD4
     andi $v0, $v0, 0x3FF
.L800ABD40:
    lhu $a1, 0x12($s1)
    nop
    sll $v0, $a1, 16
    sra $v0, $v0, 26
    addu $v1, $s0, $v0
    andi $v0, $v1, 0xFF
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800ABD74
     andi $v0, $a1, 0x3FF
    lui $at, %hi(D_8009ABF6)
    sh $v0, %lo(D_8009ABF6)($at)
    j .L800ABEF0
     nop
.L800ABD74:
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800ABDA0
     nop
    lhu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 16
    j .L800ABDB0
     sra $v0, $v0, 26
.L800ABDA0:
    lhu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 27
.L800ABDB0:
    addu $s0, $v1, $v0
    andi $v0, $a0, 0xFF
    andi $v1, $s0, 0xFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800ABDF4
     nop
    lhu $v0, 0x14($s1)
    nop
    andi $v0, $v0, 0x3FF
.L800ABDD4:
    lui $at, %hi(D_8009ABF6)
    sh $v0, %lo(D_8009ABF6)($at)
    j .L800ABEF0
     nop
.L800ABDE4:
    lui $at, %hi(D_8009ABF6)
    sh $v0, %lo(D_8009ABF6)($at)
    j .L800ABE50
     nop
.L800ABDF4:
    jal EncounterPick
     addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    andi $v0, $v0, 0xFF
    srl $a2, $v0, 2
    lhu $v0, 0xC($s1)
    addu $a1, $s1, $zero
    andi $v0, $v0, 0x3FF
    lui $at, %hi(D_8009ABF6)
    sh $v0, %lo(D_8009ABF6)($at)
.L800ABE1C:
    lhu $v1, 0x2($a1)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 26
    addu $s0, $s0, $v0
    andi $v0, $s0, 0xFF
    sltu $v0, $a2, $v0
    bne $v0, $zero, .L800ABDE4
     andi $v0, $v1, 0x3FF
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800ABE1C
     addiu $a1, $a1, 0x2
.L800ABE50:
    lui $s2, %hi(D_8009ABF6)
    addiu $s2, $s2, %lo(D_8009ABF6)
    lh $v1, 0x0($s2)
    lui $v0, %hi(last_battle)
    lh $v0, %lo(last_battle)($v0)
    nop
    beq $v1, $v0, .L800ABE9C
     addu $a0, $v1, $zero
    lui $at, %hi(last_battle)
    sh $a0, %lo(last_battle)($at)
    j .L800ABEF0
     nop
.L800ABE80:
    andi $v0, $v1, 0x3FF
    lui $at, %hi(D_8009ABF6)
    sh $v0, %lo(D_8009ABF6)($at)
    lui $at, %hi(last_battle)
    sh $v0, %lo(last_battle)($at)
    j .L800ABEF0
     nop
.L800ABE9C:
    jal EncounterPick
     addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    andi $v0, $v0, 0xFF
    srl $a2, $v0, 2
    lhu $v0, 0xC($s1)
    addu $a1, $s1, $zero
    andi $v0, $v0, 0x3FF
    sh $v0, 0x0($s2)
.L800ABEC0:
    lhu $v1, 0x2($a1)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 26
    addu $s0, $s0, $v0
    andi $v0, $s0, 0xFF
    sltu $v0, $a2, $v0
    bne $v0, $zero, .L800ABE80
     addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800ABEC0
     addiu $a1, $a1, 0x2
.L800ABEF0:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
