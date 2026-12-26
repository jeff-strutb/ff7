# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E1E0C DrawBattleItemIconLow
# WHAT IT DOES: Draws the small picture for the kind of an item.
# HOW: Below 128 it is an item to use. Weapons get one of nine pictures by the character they are made for; then
#      come armour and accessories. The pictures stand two to a row in the window pictures.
# Entry: the place on the screen, the item, a value that is not used. Exit: nothing.
.section .text.DrawBattleItemIconLow, "ax", @progbits
.globl DrawBattleItemIconLow
DrawBattleItemIconLow:
    addiu $sp, $sp, -0x28
    slti $v0, $a2, 0x80
    beq $v0, $zero, .L800E1E24
     sw $ra, 0x20($sp)
    j .L800E1EAC
     addu $a3, $zero, $zero
.L800E1E24:
    slti $v0, $a2, 0x100
    beq $v0, $zero, .L800E1EA0
     slti $v0, $a2, 0x120
    addiu $a2, $a2, -0x80
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x1
    slti $v0, $a2, 0x20
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x3
    slti $v0, $a2, 0x30
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x2
    slti $v0, $a2, 0x3E
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x5
    slti $v0, $a2, 0x49
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x4
    slti $v0, $a2, 0x57
    bne $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x9
    slti $v0, $a2, 0x65
    beq $v0, $zero, .L800E1E90
     slti $v0, $a2, 0x72
    j .L800E1EAC
     ori $a3, $zero, 0x6
.L800E1E90:
    beq $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0x8
    j .L800E1EAC
     ori $a3, $zero, 0x7
.L800E1EA0:
    beq $v0, $zero, .L800E1EAC
     ori $a3, $zero, 0xB
    ori $a3, $zero, 0xA
.L800E1EAC:
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    andi $a2, $a3, 0x1
    sll $a2, $a2, 4
    srl $a3, $a3, 1
    sll $a3, $a3, 4
    sll $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a0, $a0, 16
    sra $a1, $a1, 16
    ori $a2, $a2, 0x60
    addiu $a3, $a3, 0x70
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800E1F00 GetCloudHpRatio
# WHAT IT DOES: Gives Cloud's hit points as a part of 65535.
# HOW: Looks for character 0 in the three places of the party. When he is not there nothing is returned on
#      purpose; the last comparison leaves a 0.
# Entry: nothing. Exit: the part.
.section .text.GetCloudHpRatio, "ax", @progbits
.globl GetCloudHpRatio
GetCloudHpRatio:
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
.L800E1F08:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800E1F80
     addiu $v1, $v1, 0x1
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    sll $v0, $a0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800E1F5C
     nop
    break 7
.L800E1F5C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800E1F74
     lui $at, 0x8000
    bne $v0, $at, .L800E1F74
     nop
    break 6
.L800E1F74:
    mflo $v0
    j .L800E1F8C
     nop
.L800E1F80:
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800E1F08
     addiu $a1, $a1, 0x440
.L800E1F8C:
    jr $ra
     nop

# @routine battle 800E1F94 DrawMemberGaugesLow
# WHAT IT DOES: Draws the thin gauges under the HP and MP numbers of one party member.
# HOW: Fills one record of a gauge twice: green to blue for HP, blue to green for MP.
# Entry: the place in the party. Exit: nothing.
.section .text.DrawMemberGaugesLow, "ax", @progbits
.globl DrawMemberGaugesLow
DrawMemberGaugesLow:
    addiu $sp, $sp, -0x48
    ori $v0, $zero, 0x90
    sw $s1, 0x2C($sp)
    sll $s1, $a0, 16
    sra $s1, $s1, 16
    sw $s0, 0x28($sp)
    sll $s0, $s1, 4
    sw $s6, 0x40($sp)
    addiu $s6, $s0, 0x10
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x3C
    sw $s5, 0x3C($sp)
    ori $s5, $zero, 0x1
    sw $s2, 0x30($sp)
    sll $s2, $s1, 2
    addu $s0, $s0, $s1
    sw $ra, 0x44($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sh $s6, 0x12($sp)
    sh $v0, 0x14($sp)
    sh $s5, 0x16($sp)
    lui $at, %hi(hpGaugeLower)
    addiu $at, $at, %lo(hpGaugeLower)
    addu $at, $at, $s2
    lw $v0, 0x0($at)
    sll $s0, $s0, 6
    sra $v0, $v0, 8
    sh $v0, 0x18($sp)
    lui $at, %hi(hpGaugeUpper)
    addiu $at, $at, %lo(hpGaugeUpper)
    addu $at, $at, $s2
    lw $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sra $v0, $v0, 8
    sh $v0, 0x1E($sp)
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $s0, $s0, $v0
    lhu $v0, 0x12($s0)
    ori $s4, $zero, 0x80
    sh $v0, 0x1A($sp)
    lui $at, %hi(hpGaugeChange)
    addiu $at, $at, %lo(hpGaugeChange)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    ori $s3, $zero, 0xFF
    sb $zero, 0x20($sp)
    sb $s4, 0x21($sp)
    sb $s3, 0x22($sp)
    jal DrawGaugeLow
     sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xCF
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x1E
    sh $s6, 0x12($sp)
    sh $v0, 0x14($sp)
    sh $s5, 0x16($sp)
    lui $at, %hi(mpGaugeLower)
    addiu $at, $at, %lo(mpGaugeLower)
    addu $at, $at, $s2
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 8
    sh $v0, 0x18($sp)
    lui $at, %hi(mpGaugeUpper)
    addiu $at, $at, %lo(mpGaugeUpper)
    addu $at, $at, $s2
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 8
    sh $v0, 0x1E($sp)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x1A($sp)
    lui $at, %hi(mpGaugeChange)
    addiu $at, $at, %lo(mpGaugeChange)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sb $zero, 0x20($sp)
    sb $s3, 0x21($sp)
    sb $s4, 0x22($sp)
    jal DrawGaugeLow
     sh $v0, 0x1C($sp)
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800E2114 StepShownHpAndMp
# WHAT IT DOES: Moves the shown HP and MP of the party towards the real ones, and the pulse of a full time gauge.
# HOW: Values are kept times 256. The first call takes them as they are. After that a shown value moves by a 240th
#      of the most the member can have. Keeps for each gauge its lower and upper end and whether it rises, falls
#      or rests. The pulse goes up and down between 0 and 176. The test for an empty place looks at the first
#      three records of the saved game, not at the party.
# Entry: nothing. Exit: nothing.
.section .text.StepShownHpAndMp, "ax", @progbits
.globl StepShownHpAndMp
StepShownHpAndMp:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(shownHpReady)
    lh $v0, %lo(shownHpReady)($v0)
    lui $t8, %hi(memberBattleRecords)
    addiu $t8, $t8, %lo(memberBattleRecords)
    sw $s1, 0x4($sp)
    bne $v0, $zero, .L800E21A8
     sw $s0, 0x0($sp)
    addu $t2, $zero, $zero
    lui $t0, %hi(displayedHp)
    addiu $t0, $t0, %lo(displayedHp)
    lui $a3, %hi(displayedMp)
    addiu $a3, $a3, %lo(displayedMp)
.L800E2148:
    sll $v1, $t2, 16
    addiu $a1, $t2, 0x1
    addu $t2, $a1, $zero
    sra $v1, $v1, 16
    sll $a2, $v1, 2
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $t8
    addu $a0, $a2, $t0
    addu $a2, $a2, $a3
    sll $a1, $a1, 16
    lh $v1, 0x10($v0)
    sra $a1, $a1, 16
    sll $v1, $v1, 8
    sw $v1, 0x0($a0)
    lh $v0, 0x14($v0)
    slti $a1, $a1, 0x3
    sll $v0, $v0, 8
    bne $a1, $zero, .L800E2148
     sw $v0, 0x0($a2)
    ori $v0, $zero, 0x1
    lui $at, %hi(shownHpReady)
    sh $v0, %lo(shownHpReady)($at)
.L800E21A8:
    lui $v0, %hi(timePulse)
    lhu $v0, %lo(timePulse)($v0)
    lui $a0, %hi(timePulseStep)
    lhu $a0, %lo(timePulseStep)($a0)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(timePulse)
    sh $v0, %lo(timePulse)($at)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0xB1
    bne $v0, $zero, .L800E21E4
     subu $v0, $zero, $a0
    lui $at, %hi(timePulseStep)
    sh $v0, %lo(timePulseStep)($at)
.L800E21E4:
    bgez $v1, .L800E2208
     addu $t2, $zero, $zero
    lui $v0, %hi(timePulseStep)
    lhu $v0, %lo(timePulseStep)($v0)
    lui $at, %hi(timePulse)
    sh $zero, %lo(timePulse)($at)
    subu $v0, $zero, $v0
    lui $at, %hi(timePulseStep)
    sh $v0, %lo(timePulseStep)($at)
.L800E2208:
    lui $t3, 0x8888
    ori $t3, $t3, 0x8889
    lui $t7, %hi(hpGaugeLower)
    addiu $t7, $t7, %lo(hpGaugeLower)
    lui $t6, %hi(hpGaugeUpper)
    addiu $t6, $t6, %lo(hpGaugeUpper)
    ori $s0, $zero, 0x2
    ori $t9, $zero, 0x1
    lui $t5, %hi(mpGaugeLower)
    addiu $t5, $t5, %lo(mpGaugeLower)
    lui $t4, %hi(mpGaugeUpper)
    addiu $t4, $t4, %lo(mpGaugeUpper)
    sll $v0, $t2, 16
.L800E223C:
    sra $t0, $v0, 16
    sll $v0, $t0, 5
    addu $v0, $v0, $t0
    sll $v0, $v0, 2
    lui $at, %hi(character_records)
    addiu $at, $at, %lo(character_records)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800E24FC
     addiu $v0, $t2, 0x1
    sll $v0, $t0, 4
    addu $v0, $v0, $t0
    sll $v0, $v0, 6
    addu $t1, $v0, $t8
    lui $v0, %hi(displayedHp)
    addiu $v0, $v0, %lo(displayedHp)
    sll $a3, $t0, 2
    addu $a1, $a3, $v0
    lh $v0, 0x10($t1)
    lw $a2, 0x0($a1)
    sll $a0, $v0, 8
    slt $v0, $a0, $a2
    beq $v0, $zero, .L800E2314
     slt $v0, $a2, $a0
    lh $v1, 0x12($t1)
    nop
    sll $v1, $v1, 8
    mult $v1, $t3
    mfhi $s1
    addu $v0, $s1, $v1
    sra $v0, $v0, 7
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    subu $v0, $a2, $v0
    sw $v0, 0x0($a1)
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800E22EC
     addu $v0, $a3, $t7
    lh $v0, 0x10($t1)
    nop
    sll $v0, $v0, 8
    sw $v0, 0x0($a1)
    addu $v0, $a3, $t7
.L800E22EC:
    sw $a0, 0x0($v0)
    lw $v1, 0x0($a1)
    addu $v0, $a3, $t6
    sw $v1, 0x0($v0)
    lui $at, %hi(hpGaugeChange)
    addiu $at, $at, %lo(hpGaugeChange)
    addu $at, $at, $t0
    sb $s0, 0x0($at)
    j .L800E23B0
     sll $v0, $t2, 16
.L800E2314:
    beq $v0, $zero, .L800E2390
     addu $v0, $a3, $t7
    lh $v1, 0x12($t1)
    nop
    sll $v1, $v1, 8
    mult $v1, $t3
    mfhi $s1
    addu $v0, $s1, $v1
    sra $v0, $v0, 7
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v0, $a2, $v0
    sw $v0, 0x0($a1)
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800E2364
     nop
    lh $v0, 0x10($t1)
    nop
    sll $v0, $v0, 8
    sw $v0, 0x0($a1)
.L800E2364:
    lw $v0, 0x0($a1)
    addu $v1, $a3, $t7
    sw $v0, 0x0($v1)
    addu $v0, $a3, $t6
    sw $a0, 0x0($v0)
    lui $at, %hi(hpGaugeChange)
    addiu $at, $at, %lo(hpGaugeChange)
    addu $at, $at, $t0
    sb $t9, 0x0($at)
    j .L800E23B0
     sll $v0, $t2, 16
.L800E2390:
    sw $a0, 0x0($v0)
    addu $v0, $a3, $t6
    sw $a0, 0x0($v0)
    lui $at, %hi(hpGaugeChange)
    addiu $at, $at, %lo(hpGaugeChange)
    addu $at, $at, $t0
    sb $zero, 0x0($at)
    sll $v0, $t2, 16
.L800E23B0:
    sra $t1, $v0, 16
    sll $v0, $t1, 4
    addu $v0, $v0, $t1
    sll $v0, $v0, 6
    addu $t0, $v0, $t8
    lui $v0, %hi(displayedMp)
    addiu $v0, $v0, %lo(displayedMp)
    sll $a3, $t1, 2
    addu $a1, $a3, $v0
    lh $v0, 0x14($t0)
    lw $a2, 0x0($a1)
    sll $a0, $v0, 8
    slt $v0, $a0, $a2
    beq $v0, $zero, .L800E2460
     slt $v0, $a2, $a0
    lh $v1, 0x16($t0)
    nop
    sll $v1, $v1, 8
    mult $v1, $t3
    mfhi $s1
    addu $v0, $s1, $v1
    sra $v0, $v0, 7
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    subu $v0, $a2, $v0
    sw $v0, 0x0($a1)
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800E2438
     addu $v0, $a3, $t5
    lh $v0, 0x14($t0)
    nop
    sll $v0, $v0, 8
    sw $v0, 0x0($a1)
    addu $v0, $a3, $t5
.L800E2438:
    sw $a0, 0x0($v0)
    lw $v1, 0x0($a1)
    addu $v0, $a3, $t4
    sw $v1, 0x0($v0)
    lui $at, %hi(mpGaugeChange)
    addiu $at, $at, %lo(mpGaugeChange)
    addu $at, $at, $t1
    sb $s0, 0x0($at)
    j .L800E24FC
     addiu $v0, $t2, 0x1
.L800E2460:
    beq $v0, $zero, .L800E24DC
     addu $v0, $a3, $t4
    lh $v1, 0x16($t0)
    nop
    sll $v1, $v1, 8
    mult $v1, $t3
    mfhi $s1
    addu $v0, $s1, $v1
    sra $v0, $v0, 7
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v0, $a2, $v0
    sw $v0, 0x0($a1)
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800E24B0
     nop
    lh $v0, 0x14($t0)
    nop
    sll $v0, $v0, 8
    sw $v0, 0x0($a1)
.L800E24B0:
    lw $v0, 0x0($a1)
    addu $v1, $a3, $t5
    sw $v0, 0x0($v1)
    addu $v0, $a3, $t4
    sw $a0, 0x0($v0)
    lui $at, %hi(mpGaugeChange)
    addiu $at, $at, %lo(mpGaugeChange)
    addu $at, $at, $t1
    sb $t9, 0x0($at)
    j .L800E24FC
     addiu $v0, $t2, 0x1
.L800E24DC:
    sw $a0, 0x0($v0)
    addu $v0, $a3, $t5
    sw $a0, 0x0($v0)
    lui $at, %hi(mpGaugeChange)
    addiu $at, $at, %lo(mpGaugeChange)
    addu $at, $at, $t1
    sb $zero, 0x0($at)
    addiu $v0, $t2, 0x1
.L800E24FC:
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800E223C
     sll $v0, $t2, 16
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800E2528 DrawStatusName
# WHAT IT DOES: Draws the name of a status in the place of the most HP. Nothing is known to call it but the window of
#      the party in the Japanese release.
# HOW: The names are rows of ten signs, in the Japanese release of twelve.
# Entry: the height on the screen, the status. Exit: nothing.
.section .text.DrawStatusName, "ax", @progbits
.globl DrawStatusName
DrawStatusName:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $v0, $a0, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $a2, %hi(battleStatusNames)
    addiu $a2, $a2, %lo(battleStatusNames)
    ori $a0, $zero, 0xB0
    addu $a1, $v0, $zero
    addu $a2, $v1, $a2
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
