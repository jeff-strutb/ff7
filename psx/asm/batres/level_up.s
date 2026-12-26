# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batres 801B0EF8 GiveCharacterExp
# WHAT IT DOES: Gives a character experience and raises its level where that is enough.
# HOW: For a member of the party it also fills in what the screen of the results counts up: from where, how
#      far, and what each level on the way needs.
# Entry: the character's record, the experience, the member or -1. Exit: nothing.
.section .text.GiveCharacterExp, "ax", @progbits
.globl GiveCharacterExp
GiveCharacterExp:
    addiu $sp, $sp, -0xB8
    sw $s3, 0xAC($sp)
    addu $s3, $a0, $zero
    sw $s1, 0xA4($sp)
    addu $s1, $a1, $zero
    sw $s0, 0xA0($sp)
    addu $s0, $a2, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    sw $ra, 0xB0($sp)
    jal LoadLevelWork
     sw $s2, 0xA8($sp)
    addiu $s2, $zero, -0x1
    beq $s0, $s2, .L801B0F50
     nop
    lui $at, %hi(D_80075DE4)
    addu $at, $at, $s0
    sb $zero, %lo(D_80075DE4)($at)
    lbu $v0, 0x15($sp)
    lui $at, %hi(D_80075DE8)
    addu $at, $at, $s0
    sb $v0, %lo(D_80075DE8)($at)
.L801B0F50:
    jal PrepareLevelWork
     addiu $a0, $sp, 0x10
    sw $s1, 0x44($sp)
    jal RaiseLevels
     addiu $a0, $sp, 0x10
    beq $s0, $s2, .L801B0FDC
     addu $a3, $zero, $zero
    addiu $a2, $sp, 0x10
    lw $v1, 0x40($sp)
    sll $v0, $s0, 2
    lui $at, %hi(D_80075D14)
    addu $at, $at, $v0
    sw $v1, %lo(D_80075D14)($at)
    lui $v1, %hi(D_80075D14)
    addiu $v1, $v1, %lo(D_80075D14)
    addiu $a0, $v1, -0x10
    addu $v0, $v0, $a0
    lw $a1, 0x3C($sp)
    addiu $v1, $v1, 0x10
    sw $a1, 0x0($v0)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    lw $a0, 0x48($sp)
    addu $v1, $v0, $v1
    lui $at, %hi(D_80075D24)
    addu $at, $at, $v0
    sw $a0, %lo(D_80075D24)($at)
.L801B0FC0:
    lw $v0, 0x3C($a2)
    addiu $a2, $a2, 0x4
    addiu $a3, $a3, 0x1
    sw $v0, 0x4($v1)
    slti $v0, $a3, 0xB
    bne $v0, $zero, .L801B0FC0
     addiu $v1, $v1, 0x4
.L801B0FDC:
    addiu $a0, $sp, 0x10
    jal StoreLevelWork
     addu $a1, $s3, $zero
    lw $ra, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine batres 801B1008 LoadLevelWork
# WHAT IT DOES: Takes the values that a level can raise from a character's record.
# HOW: Copies them.
# Entry: where they go, the record. Exit: nothing.
.section .text.LoadLevelWork, "ax", @progbits
.globl LoadLevelWork
LoadLevelWork:
    lbu $v0, 0x0($a1)
    nop
    sb $v0, 0x4($a0)
    lbu $v0, 0x1($a1)
    nop
    sb $v0, 0x5($a0)
    lbu $v0, 0x2($a1)
    nop
    sh $v0, 0x8($a0)
    lbu $v0, 0x3($a1)
    nop
    sh $v0, 0xA($a0)
    lbu $v0, 0x4($a1)
    nop
    sh $v0, 0xC($a0)
    lbu $v0, 0x5($a1)
    nop
    sh $v0, 0xE($a0)
    lbu $v0, 0x6($a1)
    nop
    sh $v0, 0x10($a0)
    lbu $v0, 0x7($a1)
    nop
    sh $v0, 0x12($a0)
    lhu $v0, 0x2E($a1)
    nop
    sh $v0, 0x14($a0)
    lhu $v0, 0x32($a1)
    nop
    sh $v0, 0x16($a0)
    lw $v0, 0x3C($a1)
    jr $ra
     sw $v0, 0x2C($a0)

# @routine batres 801B108C StoreLevelWork
# WHAT IT DOES: Writes the raised values into a character's record.
# HOW: The bar shows how far the character is on the way to the next level, in 61 steps. At level 99 it is
#      full and nothing is needed.
# Entry: the values, the record. Exit: nothing.
.section .text.StoreLevelWork, "ax", @progbits
.globl StoreLevelWork
StoreLevelWork:
    lbu $v0, 0x5($a0)
    nop
    sb $v0, 0x1($a1)
    lhu $v0, 0x18($a0)
    nop
    sb $v0, 0x2($a1)
    lhu $v0, 0x1A($a0)
    nop
    sb $v0, 0x3($a1)
    lhu $v0, 0x1C($a0)
    nop
    sb $v0, 0x4($a1)
    lhu $v0, 0x1E($a0)
    nop
    sb $v0, 0x5($a1)
    lhu $v0, 0x20($a0)
    nop
    sb $v0, 0x6($a1)
    lhu $v0, 0x22($a0)
    nop
    sb $v0, 0x7($a1)
    lhu $v0, 0x24($a0)
    nop
    sh $v0, 0x2E($a1)
    lhu $v0, 0x26($a0)
    nop
    sh $v0, 0x32($a1)
    lw $v0, 0x30($a0)
    nop
    sw $v0, 0x3C($a1)
    lw $v0, 0x80($a0)
    lw $v1, 0x30($a0)
    sb $zero, 0x21($a1)
    subu $v0, $v0, $v1
    sw $v0, 0x80($a1)
    lw $a3, 0x80($a0)
    lw $a2, 0x7C($a0)
    nop
    beq $a3, $a2, .L801B1168
     nop
    lw $v1, 0x30($a0)
    nop
    subu $v1, $v1, $a2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $v1, $a3, $a2
    divu $zero, $v0, $v1
    bne $v1, $zero, .L801B115C
     nop
    break 7
.L801B115C:
    mflo $v0
    nop
    sb $v0, 0x21($a1)
.L801B1168:
    lbu $v0, 0x5($a0)
    nop
    sltiu $v0, $v0, 0x63
    bne $v0, $zero, .L801B1184
     ori $v0, $zero, 0x3D
    sw $zero, 0x80($a1)
    sb $v0, 0x21($a1)
.L801B1184:
    jr $ra
     nop

# @routine batres 801B118C PrepareLevelWork
# WHAT IT DOES: Gets the values ready to be raised.
# HOW: A value of 0 becomes 1, since the gains divide by it.
# Entry: the values. Exit: nothing.
.section .text.PrepareLevelWork, "ax", @progbits
.globl PrepareLevelWork
PrepareLevelWork:
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lbu $v0, 0x4($a0)
    addu $a1, $a0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(characterGrowth)
    addiu $v0, $v0, %lo(characterGrowth)
    addu $v1, $v1, $v0
    sw $v1, 0x28($a0)
.L801B11B8:
    lhu $v0, 0x8($a1)
    nop
    bne $v0, $zero, .L801B11CC
     nop
    sh $a3, 0x8($a1)
.L801B11CC:
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x1
    sh $v0, 0x18($a1)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L801B11B8
     addiu $a1, $a1, 0x2
    ori $a2, $zero, 0xF
    addiu $a0, $a0, 0x3C
.L801B11EC:
    sw $zero, 0x3C($a0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L801B11EC
     addiu $a0, $a0, -0x4
    jr $ra
     nop

# @routine batres 801B1204 RaiseLevels
# WHAT IT DOES: Adds the experience and raises every level it is enough for.
# HOW: Keeps the first 16 steps for the screen of the results. The experience stops at 999999999.
# Entry: the values. Exit: nothing.
.section .text.RaiseLevels, "ax", @progbits
.globl RaiseLevels
RaiseLevels:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x20($sp)
    lui $a0, 0x3B9A
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x2C($s1)
    lw $v1, 0x34($s1)
    ori $a0, $a0, 0xC9FF
    addu $v0, $v0, $v1
    sw $v0, 0x30($s1)
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L801B124C
     addu $s4, $zero, $zero
    sw $a0, 0x30($s1)
.L801B124C:
    lbu $a1, 0x5($s1)
    addu $a0, $s1, $zero
    jal GetExpForLevel
     addiu $a1, $a1, -0x1
    lbu $a1, 0x5($s1)
    sw $v0, 0x38($s1)
    sw $v0, 0x7C($s1)
    slti $v0, $a1, 0x63
    beq $v0, $zero, .L801B12FC
     addu $s3, $s1, $zero
.L801B1274:
    jal GetExpForLevel
     addu $a0, $s1, $zero
    addu $s2, $v0, $zero
    slti $v0, $s4, 0x10
    beq $v0, $zero, .L801B1298
     sw $s2, 0x80($s1)
    sw $s2, 0x3C($s3)
    addiu $s3, $s3, 0x4
    addiu $s4, $s4, 0x1
.L801B1298:
    lw $v0, 0x30($s1)
    nop
    sltu $v0, $v0, $s2
    bne $v0, $zero, .L801B12FC
     addu $s0, $zero, $zero
    addu $a0, $s1, $zero
.L801B12B0:
    jal RaisePrimaryStat
     addu $a1, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L801B12B0
     addu $a0, $s1, $zero
    jal RaiseMaxHp
     addu $a0, $s1, $zero
    jal RaiseMaxMp
     addu $a0, $s1, $zero
    lbu $v0, 0x5($s1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x5($s1)
    lbu $a1, 0x5($s1)
    nop
    slti $v0, $a1, 0x63
    bne $v0, $zero, .L801B1274
     sw $s2, 0x7C($s1)
.L801B12FC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine batres 801B1320 GetExpForLevel
# WHAT IT DOES: Gives the experience that takes a character past a level.
# HOW: The sum over all levels up to it of rate * level * level / 10. Also finds the piece of the curves that
#      the level lies on: ten levels each up to 60, twenty after that.
# Entry: the values, the level. Exit: the experience; the piece in the values.
.section .text.GetExpForLevel, "ax", @progbits
.globl GetExpForLevel
GetExpForLevel:
    addu $t0, $zero, $zero
    beq $a1, $zero, .L801B137C
     sw $zero, 0x0($a0)
    slti $v0, $a1, 0x3D
    beq $v0, $zero, .L801B1358
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    addiu $v1, $a1, -0x1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $t2
    sra $v0, $t2, 2
    j .L801B1378
     subu $v0, $v0, $v1
.L801B1358:
    ori $v0, $v0, 0x6667
    addiu $v1, $a1, -0x3D
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $t2
    sra $v0, $t2, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x6
.L801B1378:
    sw $v0, 0x0($a0)
.L801B137C:
    blez $a1, .L801B13EC
     ori $a2, $zero, 0x1
    lui $t1, 0x6666
    lw $v0, 0x28($a0)
    lw $v1, 0x0($a0)
    lbu $v0, 0x8($v0)
    sll $v1, $v1, 1
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    lui $at, %hi(growthCurves)
    addu $at, $at, $v1
    lbu $a3, %lo(growthCurves)($at)
    ori $t1, $t1, 0x6667
    addu $a0, $a3, $zero
.L801B13B4:
    mult $a0, $a2
    mflo $v1
    nop
    nop
    mult $v1, $t1
    addiu $a2, $a2, 0x1
    sra $v1, $v1, 31
    mfhi $t2
    sra $v0, $t2, 2
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    slt $v0, $a1, $a2
    beq $v0, $zero, .L801B13B4
     addu $a0, $a0, $a3
.L801B13EC:
    jr $ra
     addu $v0, $t0, $zero

# @routine batres 801B13F4 GetGrowthStep
# WHAT IT DOES: Rolls which of twelve gains a value makes.
# HOW: From 1 to 8 more than how far the curve is ahead of the value.
# Entry: how far. Exit: 0 to 11.
.section .text.GetGrowthStep, "ax", @progbits
.globl GetGrowthStep
GetGrowthStep:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal BattleRandomByte
     addu $s0, $a0, $zero
    andi $v0, $v0, 0x7
    addu $s0, $s0, $v0
    addiu $s0, $s0, 0x1
    bgez $s0, .L801B1424
     sltiu $v0, $s0, 0xC
    j .L801B1430
     addu $s0, $zero, $zero
.L801B1424:
    bne $v0, $zero, .L801B1434
     addu $v0, $s0, $zero
    ori $s0, $zero, 0xB
.L801B1430:
    addu $v0, $s0, $zero
.L801B1434:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine batres 801B1448 GetStatCurveValue
# WHAT IT DOES: Gives what the curve of a stat says for a level.
# HOW: Hundredths of the rate for each level, plus the base.
# Entry: the values, the level, the stat. Exit: the stat.
.section .text.GetStatCurveValue, "ax", @progbits
.globl GetStatCurveValue
GetStatCurveValue:
    lw $v0, 0x28($a0)
    lw $a0, 0x0($a0)
    addu $v0, $v0, $a2
    lbu $v0, 0x0($v0)
    sll $a0, $a0, 1
    sll $v0, $v0, 4
    addu $a0, $a0, $v0
    lui $at, %hi(growthCurves)
    addu $at, $at, $a0
    lbu $v1, %lo(growthCurves)($at)
    nop
    mult $v1, $a1
    mflo $v1
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    lui $at, %hi(D_80082485)
    addu $at, $at, $a0
    lb $a0, %lo(D_80082485)($at)
    sra $v1, $v1, 31
    mfhi $a3
    sra $v0, $a3, 5
    subu $v0, $v0, $v1
    jr $ra
     addu $v0, $v0, $a0

# @routine batres 801B14AC GetHpCurveValue
# WHAT IT DOES: Gives what the curve of the HP says for a level.
# HOW: The rate for each level, plus forty times the base.
# Entry: the values, the level. Exit: the HP.
.section .text.GetHpCurveValue, "ax", @progbits
.globl GetHpCurveValue
GetHpCurveValue:
    lw $v0, 0x28($a0)
    lw $v1, 0x0($a0)
    lbu $v0, 0x6($v0)
    sll $v1, $v1, 1
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    lui $at, %hi(growthCurves)
    addu $at, $at, $v1
    lbu $v0, %lo(growthCurves)($at)
    nop
    mult $v0, $a1
    lui $at, %hi(D_80082485)
    addu $at, $at, $v1
    lb $v1, %lo(D_80082485)($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    mflo $a2
    jr $ra
     addu $v0, $a2, $v0

# @routine batres 801B1500 GetMpCurveValue
# WHAT IT DOES: Gives what the curve of the MP says for a level.
# HOW: Tenths of the rate for each level, plus twice the base.
# Entry: the values, the level. Exit: the MP.
.section .text.GetMpCurveValue, "ax", @progbits
.globl GetMpCurveValue
GetMpCurveValue:
    lw $v0, 0x28($a0)
    lw $a2, 0x0($a0)
    lbu $v0, 0x7($v0)
    sll $a2, $a2, 1
    sll $v0, $v0, 4
    addu $a2, $a2, $v0
    lui $at, %hi(growthCurves)
    addu $at, $at, $a2
    lbu $v1, %lo(growthCurves)($at)
    nop
    mult $v1, $a1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    lui $at, %hi(D_80082485)
    addu $at, $at, $a2
    lb $v0, %lo(D_80082485)($at)
    sra $v1, $v1, 31
    sll $v0, $v0, 1
    mfhi $a3
    sra $a0, $a3, 2
    subu $a0, $a0, $v1
    jr $ra
     addu $v0, $a0, $v0

# @routine batres 801B1564 RaisePrimaryStat
# WHAT IT DOES: Raises one of the six stats for a new level.
# HOW: The gain depends on how far the stat is behind its curve, and on luck. It stops at 100.
# Entry: the values, the stat. Exit: nothing.
.section .text.RaisePrimaryStat, "ax", @progbits
.globl RaisePrimaryStat
RaisePrimaryStat:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x18($sp)
    lbu $a1, 0x5($s1)
    addu $a2, $s0, $zero
    jal GetStatCurveValue
     addiu $a1, $a1, 0x1
    sll $s0, $s0, 1
    addu $s0, $s0, $s1
    lhu $a0, 0x18($s0)
    jal GetGrowthStep
     subu $a0, $v0, $a0
    lhu $v1, 0x18($s0)
    lui $at, %hi(statGains)
    addu $at, $at, $v0
    lbu $v0, %lo(statGains)($at)
    nop
    addu $v1, $v1, $v0
    slti $v0, $v1, 0x65
    bne $v0, $zero, .L801B15C8
     nop
    ori $v1, $zero, 0x64
.L801B15C8:
    sh $v1, 0x18($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine batres 801B15E4 RaiseMaxHp
# WHAT IT DOES: Raises the most HP for a new level.
# HOW: The curve's rise, in hundredths that depend on how far the HP are behind it, and on luck. They stop at
#      9999.
# Entry: the values. Exit: nothing.
.section .text.RaiseMaxHp, "ax", @progbits
.globl RaiseMaxHp
RaiseMaxHp:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $a1, 0x5($s2)
    jal GetHpCurveValue
     nop
    addu $a0, $s2, $zero
    lbu $a1, 0x5($s2)
    addu $s1, $v0, $zero
    jal GetHpCurveValue
     addiu $a1, $a1, 0x1
    sll $a0, $s1, 1
    addu $a0, $a0, $s1
    sll $a0, $a0, 3
    addu $a0, $a0, $s1
    lhu $v1, 0x24($s2)
    sll $a0, $a0, 2
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B1644
     nop
    break 7
.L801B1644:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B165C
     lui $at, 0x8000
    bne $a0, $at, .L801B165C
     nop
    break 6
.L801B165C:
    mflo $a0
    addu $s0, $v0, $zero
    jal GetGrowthStep
     addiu $a0, $a0, -0x64
    lui $at, %hi(hpGains)
    addu $at, $at, $v0
    lbu $v0, %lo(hpGains)($at)
    subu $s0, $s0, $s1
    mult $s0, $v0
    mflo $s0
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $s0, $v0
    lhu $v1, 0x24($s2)
    sra $s0, $s0, 31
    mfhi $a2
    sra $v0, $a2, 5
    subu $v0, $v0, $s0
    addu $v1, $v1, $v0
    slti $v0, $v1, 0x2710
    bne $v0, $zero, .L801B16B8
     nop
    ori $v1, $zero, 0x270F
.L801B16B8:
    sh $v1, 0x24($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine batres 801B16D8 RaiseMaxMp
# WHAT IT DOES: Raises the most MP for a new level.
# HOW: As the HP, with gains of their own. They stop at 999.
# Entry: the values. Exit: nothing.
.section .text.RaiseMaxMp, "ax", @progbits
.globl RaiseMaxMp
RaiseMaxMp:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $a1, 0x5($s2)
    jal GetMpCurveValue
     nop
    addu $a0, $s2, $zero
    lbu $a1, 0x5($s2)
    addu $s1, $v0, $zero
    jal GetMpCurveValue
     addiu $a1, $a1, 0x1
    sll $a0, $s1, 1
    addu $a0, $a0, $s1
    sll $a0, $a0, 3
    addu $a0, $a0, $s1
    lhu $v1, 0x26($s2)
    sll $a0, $a0, 2
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B1738
     nop
    break 7
.L801B1738:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1750
     lui $at, 0x8000
    bne $a0, $at, .L801B1750
     nop
    break 6
.L801B1750:
    mflo $a0
    addu $s0, $v0, $zero
    jal GetGrowthStep
     addiu $a0, $a0, -0x64
    lui $at, %hi(mpGains)
    addu $at, $at, $v0
    lbu $v0, %lo(mpGains)($at)
    subu $s0, $s0, $s1
    mult $s0, $v0
    mflo $s0
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $s0, $v0
    lhu $v1, 0x26($s2)
    sra $s0, $s0, 31
    mfhi $a2
    sra $v0, $a2, 5
    subu $v0, $v0, $s0
    addu $v1, $v1, $v0
    slti $v0, $v1, 0x3E8
    bne $v0, $zero, .L801B17AC
     nop
    ori $v1, $zero, 0x3E7
.L801B17AC:
    sh $v1, 0x26($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine batres 801B17CC UpdateLearnedLimits
# WHAT IT DOES: Gives a character the limits that its kills and its uses of limits have earned.
# HOW: Each level of limits has three bits. Enough kills set the first bit of the second and the third level, enough uses the second bit, and the
#      third after it, of the level now set. Both counts stop at 65535. The fourth level has no counts.
# Entry: the character, its new kills and its new uses. Exit: the bits of the limits that are new.
.section .text.UpdateLearnedLimits, "ax", @progbits
.globl UpdateLearnedLimits
UpdateLearnedLimits:
    addiu $sp, $sp, -0x8
    lhu $t3, 0x24($a0)
    lhu $a3, 0x22($a0)
    lbu $v0, 0xE($a0)
    lbu $t1, 0x0($a0)
    addu $t3, $t3, $a1
    addiu $v0, $v0, -0x1
    andi $t2, $v0, 0x3
    ori $v0, $zero, 0xFFFF
    slt $v0, $v0, $t3
    beq $v0, $zero, .L801B1800
     addu $t5, $a3, $zero
    ori $t3, $zero, 0xFFFF
.L801B1800:
    slti $v0, $t1, 0x9
    beq $v0, $zero, .L801B1868
     sll $v0, $t1, 3
    ori $a1, $zero, 0x8
    addu $t0, $zero, $zero
    ori $t4, $zero, 0xFFFF
    subu $v0, $v0, $t1
    sll $v0, $v0, 3
    lui $v1, %hi(D_80082280)
    addiu $v1, $v1, %lo(D_80082280)
    addu $v1, $v0, $v1
.L801B182C:
    and $v0, $a3, $a1
    bne $v0, $zero, .L801B1854
     nop
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $t4, .L801B1854
     slt $v0, $t3, $v0
    bne $v0, $zero, .L801B1854
     nop
    or $a3, $a3, $a1
.L801B1854:
    sll $a1, $a1, 3
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x2
    bne $v0, $zero, .L801B182C
     addiu $v1, $v1, 0x2
.L801B1868:
    slti $v0, $t2, 0x3
    beq $v0, $zero, .L801B1924
     sll $v0, $t2, 1
    addu $v0, $v0, $a0
    lhu $t0, 0x26($v0)
    ori $v0, $zero, 0xFFFF
    addu $t0, $t0, $a2
    slt $v0, $v0, $t0
    beq $v0, $zero, .L801B1894
     slti $v0, $t1, 0x9
    ori $t0, $zero, 0xFFFF
.L801B1894:
    beq $v0, $zero, .L801B1918
     sll $v0, $t1, 3
    ori $a2, $zero, 0x2
    addu $a1, $zero, $zero
    subu $v0, $v0, $t1
    sll $v0, $v0, 3
    lui $v1, %hi(D_80082284)
    addiu $v1, $v1, %lo(D_80082284)
    addu $v0, $v0, $v1
    sll $v1, $t2, 2
    beq $t2, $zero, .L801B18D8
     addu $v1, $v0, $v1
.L801B18C4:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $t2
    bne $v0, $zero, .L801B18C4
     sll $a2, $a2, 3
    addu $a1, $zero, $zero
.L801B18D8:
    ori $t1, $zero, 0xFFFF
.L801B18DC:
    and $v0, $a3, $a2
    bne $v0, $zero, .L801B1904
     nop
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $t1, .L801B1904
     slt $v0, $t0, $v0
    bne $v0, $zero, .L801B1904
     nop
    or $a3, $a3, $a2
.L801B1904:
    sll $a2, $a2, 1
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L801B18DC
     addiu $v1, $v1, 0x2
.L801B1918:
    sll $v0, $t2, 1
    addu $v0, $v0, $a0
    sh $t0, 0x26($v0)
.L801B1924:
    xor $v0, $t5, $a3
    andi $v0, $v0, 0xFFFF
    sh $t3, 0x24($a0)
    sh $a3, 0x22($a0)
    addiu $sp, $sp, 0x8
    jr $ra
