# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B7AEC SetLastChocoboClass
# WHAT IT DOES: Keeps how good the chocobo of the coming battle is.
# HOW: Writes the saved byte.
# Entry: the rating. Exit: nothing.
.section .text.SetLastChocoboClass, "ax", @progbits
.globl SetLastChocoboClass
SetLastChocoboClass:
    lui $at, %hi(D_8009CCD4)
    sb $a0, %lo(D_8009CCD4)($at)
    jr $ra
     nop

# @routine world 800B7AFC GetLastChocoboClass
# WHAT IT DOES: Gives how good the chocobo of the last battle is.
# HOW: Reads the saved byte.
# Entry: nothing. Exit: the rating.
.section .text.GetLastChocoboClass, "ax", @progbits
.globl GetLastChocoboClass
GetLastChocoboClass:
    lui $v0, %hi(D_8009CCD4)
    lbu $v0, %lo(D_8009CCD4)($v0)
    jr $ra
     nop

# @routine world 800B7B0C HasFledLastBattle
# WHAT IT DOES: Gives bit 3 of the settings of the last battle.
# HOW: Reads battleExitFlags.
# Entry: nothing. Exit: 1 or 0.
.section .text.HasFledLastBattle, "ax", @progbits
.globl HasFledLastBattle
HasFledLastBattle:
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    nop
    srl $v0, $v0, 3
    jr $ra
     andi $v0, $v0, 0x1

# @routine world 800B7B24 GetEncounterRate
# WHAT IT DOES: Gives how often battles come, as the party's equipment has it.
# HOW: A value above 16, which is the usual one, counts twice.
# Entry: nothing. Exit: the rate, 0 for no battles.
.section .text.GetEncounterRate, "ax", @progbits
.globl GetEncounterRate
GetEncounterRate:
    lui $v1, %hi(encounter_rate)
    lbu $v1, %lo(encounter_rate)($v1)
    nop
    sltiu $v0, $v1, 0x11
    bne $v0, $zero, .L800B7B40
     nop
    sll $v1, $v1, 1
.L800B7B40:
    jr $ra
     addu $v0, $v1, $zero

# @routine world 800B7B48 GetPreemptiveRate
# WHAT IT DOES: Gives the chance of a first strike, as the party's equipment has it.
# HOW: The low seven bits. A value above 16 counts twice.
# Entry: nothing. Exit: the chance out of 256.
.section .text.GetPreemptiveRate, "ax", @progbits
.globl GetPreemptiveRate
GetPreemptiveRate:
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    nop
    andi $v1, $v0, 0x7F
    slti $v0, $v1, 0x11
    bne $v0, $zero, .L800B7B68
     nop
    sll $v1, $v1, 1
.L800B7B68:
    jr $ra
     addu $v0, $v1, $zero

# @routine world 800B7B70 AreBackAttacksHalved
# WHAT IT DOES: Says whether the party's equipment halves the attacks from behind.
# HOW: The high bit of the byte with the first strikes.
# Entry: nothing. Exit: 1 or 0.
.section .text.AreBackAttacksHalved, "ax", @progbits
.globl AreBackAttacksHalved
AreBackAttacksHalved:
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    jr $ra
     srl $v0, $v0, 7

# @routine world 800B7B80 GetChocoboLure
# WHAT IT DOES: Gives how strongly the party's equipment lures chocobos.
# HOW: Reads chocobo_bonus.
# Entry: nothing. Exit: the strength, 0 for none.
.section .text.GetChocoboLure, "ax", @progbits
.globl GetChocoboLure
GetChocoboLure:
    lui $v0, %hi(chocobo_bonus)
    lbu $v0, %lo(chocobo_bonus)($v0)
    jr $ra
     nop

# @routine world 800B7B90 MayYuffieAppear
# WHAT IT DOES: Says whether Yuffie may appear.
# HOW: Bit 0 of a saved variable.
# Entry: nothing. Exit: 1 or 0.
.section .text.MayYuffieAppear, "ax", @progbits
.globl MayYuffieAppear
MayYuffieAppear:
    lui $v0, %hi(D_8009CA5D)
    lbu $v0, %lo(D_8009CA5D)($v0)
    jr $ra
     andi $v0, $v0, 0x1

# @routine world 800B7BA0 MayBackAttackCome
# WHAT IT DOES: Says whether attacks from behind may come: always.
# HOW: Gives 1.
# Entry: nothing. Exit: 1.
.section .text.MayBackAttackCome, "ax", @progbits
.globl MayBackAttackCome
MayBackAttackCome:
    jr $ra
     ori $v0, $zero, 0x1

# @routine world 800B7BA8 MaySideAttackCome
# WHAT IT DOES: Says whether an attack from the side may come: with two members or more.
# HOW: Counts the places of the party that are not empty.
# Entry: nothing. Exit: 1 or 0.
.section .text.MaySideAttackCome, "ax", @progbits
.globl MaySideAttackCome
MaySideAttackCome:
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800B7BB0:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    xori $v0, $v0, 0xFF
    sltu $v0, $zero, $v0
    addu $a0, $a0, $v0
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B7BB0
     slti $v0, $a0, 0x2
    jr $ra
     xori $v0, $v0, 0x1

# @routine world 800B7BE4 MayPincerAttackCome
# WHAT IT DOES: Says whether an attack from both sides may come: always.
# HOW: Gives 1.
# Entry: nothing. Exit: 1.
.section .text.MayPincerAttackCome, "ax", @progbits
.globl MayPincerAttackCome
MayPincerAttackCome:
    jr $ra
     ori $v0, $zero, 0x1

# @routine world 800B7BEC ResetWorldEncounters
# WHAT IT DOES: Clears the counter that leads to a battle.
# HOW: The danger starts at 0, and the first battle waits.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldEncounters, "ax", @progbits
.globl ResetWorldEncounters
ResetWorldEncounters:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(world_encounter_danger)
    sw $zero, %lo(world_encounter_danger)($at)
    jal DelayWorldEncounters
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B7C14 DelayWorldEncounters
# WHAT IT DOES: Keeps battles away for some time.
# HOW: Sets the count of steps to -140.
# Entry: nothing. Exit: nothing.
.section .text.DelayWorldEncounters, "ax", @progbits
.globl DelayWorldEncounters
DelayWorldEncounters:
    addiu $v0, $zero, -0x8C
    lui $at, %hi(encounter_steps)
    sw $v0, %lo(encounter_steps)($at)
    jr $ra
     nop

# @routine world 800B7C28 DelayEncountersShortly
# WHAT IT DOES: Keeps battles away for a short time, after getting off a vehicle.
# HOW: Sets the count of steps to -30.
# Entry: nothing. Exit: nothing.
.section .text.DelayEncountersShortly, "ax", @progbits
.globl DelayEncountersShortly
DelayEncountersShortly:
    addiu $v0, $zero, -0x1E
    lui $at, %hi(encounter_steps)
    sw $v0, %lo(encounter_steps)($at)
    jr $ra
     nop

# @routine world 800B7C3C SetWorldEncountersOn
# WHAT IT DOES: Switches battles on the map on or off.
# HOW: Keeps the switch.
# Entry: 1 or 0. Exit: nothing.
.section .text.SetWorldEncountersOn, "ax", @progbits
.globl SetWorldEncountersOn
SetWorldEncountersOn:
    lui $at, %hi(world_encounters_on)
    sw $a0, %lo(world_encounters_on)($at)
    jr $ra
     nop

# @routine world 800B7C4C ChooseWorldBattle
# WHAT IT DOES: Says whether a battle comes now, and which.
# HOW: Region and ground choose one of 64 tables. The danger grows with each call, the faster the smaller the table's
#      number, and is compared with a random number. On ground 1 and 25 Yuffie can come instead, by the first
#      member's level. With a lure and on chocobo tracks one of four battles with a chocobo is tried. Unless the
#      party strikes first, attacks from behind, from the side and from both sides are tried next, then the usual six;
#      the battle that came last is thrown again once.
# Entry: nothing. Exit: the battle, bit 30 for Yuffie, bit 31 for a first strike; -1 for none, to which the bits can still
#        be added.
.section .text.ChooseWorldBattle, "ax", @progbits
.globl ChooseWorldBattle
ChooseWorldBattle:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s5, 0x24($sp)
    addu $s5, $zero, $zero
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $ra, 0x2C($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal GetPlayerTerrain
     sw $s0, 0x10($sp)
    jal GetPlayerRegion
     addu $s0, $v0, $zero
    jal GetEncounterRate
     addu $s3, $v0, $zero
    beq $v0, $zero, .L800B8290
     nop
    bgez $s3, .L800B7CAC
     slti $v0, $s3, 0x10
    j .L800B7CB8
     addu $s3, $zero, $zero
.L800B7CAC:
    bne $v0, $zero, .L800B7CBC
     ori $v0, $zero, 0x10
    ori $s3, $zero, 0xF
.L800B7CB8:
    ori $v0, $zero, 0x10
.L800B7CBC:
    bne $s0, $v0, .L800B7CC8
     ori $v0, $zero, 0x18
    addu $s0, $zero, $zero
.L800B7CC8:
    bne $s0, $v0, .L800B7CD4
     sll $v1, $s3, 2
    ori $s0, $zero, 0x8
.L800B7CD4:
    lui $at, %hi(encounter_grounds)
    addiu $at, $at, %lo(encounter_grounds)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s0, .L800B7D5C
     nop
    lui $at, %hi(D_800C7285)
    addiu $at, $at, %lo(D_800C7285)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s0, .L800B7D14
     nop
    j .L800B7D60
     ori $s0, $zero, 0x1
.L800B7D14:
    lui $at, %hi(D_800C7286)
    addiu $at, $at, %lo(D_800C7286)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s0, .L800B7D38
     nop
    j .L800B7D60
     ori $s0, $zero, 0x2
.L800B7D38:
    lui $at, %hi(D_800C7287)
    addiu $at, $at, %lo(D_800C7287)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s0, .L800B7D60
     addu $s0, $zero, $zero
    j .L800B7D60
     ori $s0, $zero, 0x3
.L800B7D5C:
    addu $s0, $zero, $zero
.L800B7D60:
    sll $a0, $s3, 7
    sll $v0, $s0, 5
    lui $v1, %hi(world_encounters)
    addiu $v1, $v1, %lo(world_encounters)
    addu $v0, $v0, $v1
    addu $s1, $a0, $v0
    lhu $v0, 0x0($s1)
    nop
    srl $s0, $v0, 8
    beq $s0, $zero, .L800B7DD4
     nop
    jal GetEncounterRate
     nop
    sll $v0, $v0, 10
    div $zero, $v0, $s0
    bne $s0, $zero, .L800B7DA8
     nop
    break 7
.L800B7DA8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800B7DC0
     lui $at, 0x8000
    bne $v0, $at, .L800B7DC0
     nop
    break 6
.L800B7DC0:
    mflo $v0
    lui $v1, %hi(world_encounter_danger)
    lw $v1, %lo(world_encounter_danger)($v1)
    j .L800B7DE4
     addu $v0, $v0, $v1
.L800B7DD4:
    lui $v0, %hi(world_encounter_danger)
    lw $v0, %lo(world_encounter_danger)($v0)
    nop
    addiu $v0, $v0, 0x7FFF
.L800B7DE4:
    lui $at, %hi(world_encounter_danger)
    sw $v0, %lo(world_encounter_danger)($at)
    jal GetWorldRandom
     nop
    lui $v1, %hi(world_encounter_danger)
    lw $v1, %lo(world_encounter_danger)($v1)
    nop
    sra $v1, $v1, 8
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B8294
     addiu $v0, $zero, -0x1
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B8294
     addiu $v0, $zero, -0x1
    jal GetWorldRandom
     nop
    lui $at, %hi(yuffie_chances)
    addiu $at, $at, %lo(yuffie_chances)
    addu $at, $at, $s3
    lbu $v1, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B7F0C
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B7E74
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x19
    bne $v0, $v1, .L800B7F0C
     nop
.L800B7E74:
    jal MayYuffieAppear
     nop
    beq $v0, $zero, .L800B7F0C
     nop
    jal GetCloudLevel
     addu $a0, $zero, $zero
    addu $a1, $v0, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
.L800B7E98:
    lui $at, %hi(yuffieEncounters)
    addiu $at, $at, %lo(yuffieEncounters)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800B7ECC
     slti $v0, $v1, 0x8
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L800B7E98
     addiu $a0, $a0, 0x4
    slti $v0, $v1, 0x8
.L800B7ECC:
    bne $v0, $zero, .L800B7EDC
     sll $v0, $v1, 2
    ori $v1, $zero, 0x7
    sll $v0, $v1, 2
.L800B7EDC:
    lui $at, %hi(D_800BD91A)
    addiu $at, $at, %lo(D_800BD91A)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    jal GetPlayerTerrain
     andi $s0, $s0, 0x3FF
    ori $v1, $zero, 0x19
    bne $v0, $v1, .L800B7F04
     addu $s2, $s0, $zero
    addiu $s2, $s2, 0x1
.L800B7F04:
    j .L800B8290
     ori $s6, $zero, 0x1
.L800B7F0C:
    lui $at, %hi(world_encounter_danger)
    sw $zero, %lo(world_encounter_danger)($at)
    jal IsPlayerOnChocoboTracks
     nop
    beq $v0, $zero, .L800B8070
     nop
    jal GetChocoboLure
     nop
    beq $v0, $zero, .L800B8070
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x7
    beq $v0, $zero, .L800B8070
     nop
    jal GetWorldRandom
     nop
    jal GetChocoboLure
     addu $s0, $v0, $zero
    sll $s0, $s0, 12
    div $zero, $s0, $v0
    bne $v0, $zero, .L800B7F68
     nop
    break 7
.L800B7F68:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B7F80
     lui $at, 0x8000
    bne $s0, $at, .L800B7F80
     nop
    break 6
.L800B7F80:
    mflo $s0
    lhu $v1, 0x16($s1)
    nop
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B7FA4
     nop
    lhu $v0, 0x16($s1)
    j .L800B8010
     andi $s2, $v0, 0x3FF
.L800B7FA4:
    lhu $v0, 0x18($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B7FC8
     nop
    lhu $v0, 0x18($s1)
    j .L800B8010
     andi $s2, $v0, 0x3FF
.L800B7FC8:
    lhu $v0, 0x1A($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B7FEC
     nop
    lhu $v0, 0x1A($s1)
    j .L800B8010
     andi $s2, $v0, 0x3FF
.L800B7FEC:
    lhu $v0, 0x1C($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B8014
     addu $v1, $zero, $zero
    lhu $v0, 0x1C($s1)
    nop
    andi $s2, $v0, 0x3FF
.L800B8010:
    addu $v1, $zero, $zero
.L800B8014:
    addu $a0, $zero, $zero
.L800B8018:
    lui $at, %hi(chocobo_ratings)
    addiu $at, $at, %lo(chocobo_ratings)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L800B8048
     slti $v0, $v1, 0x20
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x20
    bne $v0, $zero, .L800B8018
     addiu $a0, $a0, 0x4
    slti $v0, $v1, 0x20
.L800B8048:
    beq $v0, $zero, .L800B8068
     sll $v0, $v1, 2
    lui $at, %hi(D_800BD93A)
    addiu $at, $at, %lo(D_800BD93A)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    jal SetLastChocoboClass
     nop
.L800B8068:
    nor $v0, $zero, $s2
    sltu $s5, $zero, $v0
.L800B8070:
    jal GetWorldRandom
     nop
    jal GetPreemptiveRate
     addu $s0, $v0, $zero
    slt $s4, $s0, $v0
    bne $s4, $zero, .L800B8188
     nop
    jal MayBackAttackCome
     nop
    beq $v0, $zero, .L800B80FC
     nop
    bgez $s2, .L800B80FC
     nop
    jal GetWorldRandom
     nop
    jal AreBackAttacksHalved
     addu $s0, $v0, $zero
    lhu $v1, 0xE($s1)
    addiu $v0, $v0, 0x8
    sllv $s0, $s0, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B80D8
     nop
    lhu $v0, 0xE($s1)
    j .L800B80FC
     andi $s2, $v0, 0x3FF
.L800B80D8:
    lhu $v0, 0x10($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B80FC
     nop
    lhu $v0, 0x10($s1)
    nop
    andi $s2, $v0, 0x3FF
.L800B80FC:
    jal MaySideAttackCome
     nop
    beq $v0, $zero, .L800B813C
     nop
    bgez $s2, .L800B813C
     nop
    jal GetWorldRandom
     nop
    lhu $v1, 0x12($s1)
    sll $s0, $v0, 8
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B813C
     nop
    lhu $v0, 0x12($s1)
    nop
    andi $s2, $v0, 0x3FF
.L800B813C:
    jal MayPincerAttackCome
     nop
    beq $v0, $zero, .L800B8188
     nop
    bgez $s2, .L800B8294
     addiu $v0, $zero, -0x1
    jal GetWorldRandom
     nop
    jal AreBackAttacksHalved
     addu $s0, $v0, $zero
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x8
    sllv $s0, $s0, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B8188
     nop
    lhu $v0, 0x14($s1)
    nop
    andi $s2, $v0, 0x3FF
.L800B8188:
    bgez $s2, .L800B8294
     addiu $v0, $zero, -0x1
    addu $s3, $zero, $zero
.L800B8194:
    jal GetWorldRandom
     nop
    lhu $v1, 0x2($s1)
    sll $s0, $v0, 8
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B81BC
     nop
    lhu $v0, 0x2($s1)
    j .L800B8270
     andi $s2, $v0, 0x3FF
.L800B81BC:
    lhu $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B81E0
     nop
    lhu $v0, 0x4($s1)
    j .L800B8270
     andi $s2, $v0, 0x3FF
.L800B81E0:
    lhu $v0, 0x6($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B8204
     nop
    lhu $v0, 0x6($s1)
    j .L800B8270
     andi $s2, $v0, 0x3FF
.L800B8204:
    lhu $v0, 0x8($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B8228
     nop
    lhu $v0, 0x8($s1)
    j .L800B8270
     andi $s2, $v0, 0x3FF
.L800B8228:
    lhu $v0, 0xA($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B824C
     nop
    lhu $v0, 0xA($s1)
    j .L800B8270
     andi $s2, $v0, 0x3FF
.L800B824C:
    lhu $v0, 0xC($s1)
    nop
    addu $v1, $v1, $v0
    slt $v0, $s0, $v1
    beq $v0, $zero, .L800B8274
     addu $v0, $s3, $zero
    lhu $v0, 0xC($s1)
    nop
    andi $s2, $v0, 0x3FF
.L800B8270:
    addu $v0, $s3, $zero
.L800B8274:
    bgtz $v0, .L800B8290
     addiu $s3, $s3, 0x1
    lui $v0, %hi(D_8009CC8C)
    lhu $v0, %lo(D_8009CC8C)($v0)
    nop
    beq $s2, $v0, .L800B8194
     nop
.L800B8290:
    addiu $v0, $zero, -0x1
.L800B8294:
    beq $s2, $v0, .L800B82C4
     sll $v0, $s4, 31
    lui $at, %hi(D_8009CC8C)
    sh $s2, %lo(D_8009CC8C)($at)
    jal SetWorldMusicChangeOn
     ori $a0, $zero, 0x1
    beq $s5, $zero, .L800B82B8
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
.L800B82B8:
    jal PlayWorldMusic
     nop
    sll $v0, $s4, 31
.L800B82C4:
    or $v0, $s2, $v0
    sll $v1, $s6, 30
    or $v0, $v0, $v1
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

# @routine world 800B82FC UpdateWorldEncounters
# WHAT IT DOES: Counts the player's steps and starts a battle by chance.
# HOW: Only while the player moves on foot, in the buggy or on model 6, and is not under water, on ground with a script or in
#      an encounter with the wild chocobo. After 8 and 16 frames of moving the Cat's Bell heals; at the
#      16th ChooseWorldBattle is asked. The player goes back to his last place before the battle.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldEncounters, "ax", @progbits
.globl UpdateWorldEncounters
UpdateWorldEncounters:
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    jal GetWorldMapKind
     sw $s0, 0x30($sp)
    lui $v1, %hi(D_8009A27F)
    lbu $v1, %lo(D_8009A27F)($v1)
    nop
    bne $v1, $zero, .L800B8444
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800B8444
     nop
    jal IsChocoboWalking
     nop
    bne $v0, $zero, .L800B8444
     nop
    jal HasWorldPlayerControl
     nop
    beq $v0, $zero, .L800B8444
     nop
    jal GetPlayerGroundTrigger
     nop
    addiu $a0, $sp, 0x10
    jal GetPlayerEntityPosition
     addu $s0, $v0, $zero
    jal GetPlayerEntityLastPosition
     addiu $a0, $sp, 0x20
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x47
    beq $v0, $zero, .L800B843C
     nop
    lui $v0, %hi(world_encounters_on)
    lw $v0, %lo(world_encounters_on)($v0)
    nop
    beq $v0, $zero, .L800B843C
     nop
    bne $s0, $zero, .L800B8444
     nop
    lw $v1, 0x10($sp)
    lw $v0, 0x20($sp)
    nop
    bne $v1, $v0, .L800B83BC
     nop
    lw $v1, 0x18($sp)
    lw $v0, 0x28($sp)
    nop
    beq $v1, $v0, .L800B8444
     nop
.L800B83BC:
    lui $v1, %hi(encounter_steps)
    lw $v1, %lo(encounter_steps)($v1)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800B83D8
     ori $v0, $zero, 0x10
    bne $v1, $v0, .L800B83E0
     nop
.L800B83D8:
    jal HealCatsBellWearers
     nop
.L800B83E0:
    lui $v0, %hi(encounter_steps)
    lw $v0, %lo(encounter_steps)($v0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v0, 0x10
    lui $at, %hi(encounter_steps)
    sw $v1, %lo(encounter_steps)($at)
    bne $v0, $zero, .L800B8444
     nop
    lui $at, %hi(encounter_steps)
    sw $zero, %lo(encounter_steps)($at)
    jal ChooseWorldBattle
     nop
    addu $s0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L800B8444
     nop
    jal PlacePlayerEntity
     addiu $a0, $sp, 0x20
    jal StartWorldBattle
     addu $a0, $s0, $zero
    j .L800B8444
     nop
.L800B843C:
    lui $at, %hi(encounter_steps)
    sw $zero, %lo(encounter_steps)($at)
.L800B8444:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
