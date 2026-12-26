# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine namemenu 801D14B0 LevelUpToParty
# WHAT IT DOES: Brings a character who joins to the average level of the others.
# HOW: Takes the average of those who are with the party, and adds what belongs to the character. For
#      a character with a fixed level all values begin at 0. Then the levels are won as after a battle.
# Entry: the character's record. Exit: nothing.
.section .text.LevelUpToParty, "ax", @progbits
.globl LevelUpToParty
LevelUpToParty:
    addiu $sp, $sp, -0xA8
    sw $s1, 0x9C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x98($sp)
    addu $s0, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0xA4($sp)
    sw $s2, 0xA0($sp)
    lbu $v1, 0x0($s1)
    nop
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801D14FC
     addu $s2, $zero, $zero
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800818CE)
    addu $at, $at, $v0
    lbu $s2, %lo(D_800818CE)($at)
.L801D14FC:
    addu $a1, $zero, $zero
    lui $a3, %hi(available_characters)
    lhu $a3, %lo(available_characters)($a3)
.L801D1508:
    nop
    srav $v0, $a3, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1574
     nop
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L801D1524:
    lui $at, %hi(character_records)
    addu $at, $at, $v1
    lbu $v0, %lo(character_records)($at)
    nop
    bne $v0, $a1, .L801D1564
     nop
    lbu $v0, 0x0($s1)
    nop
    beq $a1, $v0, .L801D1574
     nop
    lui $at, %hi(D_8009BD89)
    addu $at, $at, $v1
    lbu $v0, %lo(D_8009BD89)($at)
    addiu $a2, $a2, 0x1
    j .L801D1574
     addu $s0, $s0, $v0
.L801D1564:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L801D1524
     addiu $v1, $v1, 0x84
.L801D1574:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x9
    bne $v0, $zero, .L801D1508
     nop
    bne $a2, $zero, .L801D1594
     nop
    ori $a2, $zero, 0x1
    lbu $s0, 0x1($s1)
.L801D1594:
    nop
    div $zero, $s0, $a2
    bne $a2, $zero, .L801D15A8
     nop
    break 7
.L801D15A8:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801D15C0
     lui $at, 0x8000
    bne $s0, $at, .L801D15C0
     nop
    break 6
.L801D15C0:
    mflo $s0
    andi $v0, $s2, 0x1
    beq $v0, $zero, .L801D15E0
     sll $v0, $s2, 24
    lui $s0, %hi(D_8009C8DA)
    lbu $s0, %lo(D_8009C8DA)($s0)
    j .L801D15F4
     nop
.L801D15E0:
    sra $v1, $v0, 24
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addu $s0, $s0, $v1
.L801D15F4:
    bgtz $s0, .L801D1600
     addiu $a0, $sp, 0x10
    ori $s0, $zero, 0x1
.L801D1600:
    jal LoadLevelWork
     addu $a1, $s1, $zero
    andi $v0, $s2, 0x1
    beq $v0, $zero, .L801D1634
     ori $a1, $zero, 0x7
    addiu $v1, $sp, 0x1E
    ori $v0, $zero, 0x1
    sw $zero, 0x3C($sp)
    sb $v0, 0x15($sp)
.L801D1624:
    sh $zero, 0x8($v1)
    addiu $a1, $a1, -0x1
    bgez $a1, .L801D1624
     addiu $v1, $v1, -0x2
.L801D1634:
    jal PrepareLevelWork
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    jal GetExpForLevel
     addiu $a1, $s0, -0x1
    sw $v0, 0x44($sp)
    jal RaiseLevels
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    jal StoreLevelWork
     addu $a1, $s1, $zero
    lw $ra, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop
