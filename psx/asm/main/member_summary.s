# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800206E4 DrawCharacterSummaryLow
# WHAT IT DOES: Draws name, level, HP and MP of any character, also one who is not in the party.
# HOW: Two gauges, then texts and numbers. All is red without HP; HP or MP of a quarter or less are yellow.
# Sadness and fury are written under the name; in the Japanese release they stand beside the level, in small
# signs, and are drawn last.
# Entry: the place, the character's record. Exit: nothing.
.section .text.DrawCharacterSummaryLow, "ax", @progbits
.globl DrawCharacterSummaryLow
DrawCharacterSummaryLow:
    addiu $sp, $sp, -0x70
    sw $s7, 0x64($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x60($sp)
    addu $s6, $a1, $zero
    sw $fp, 0x68($sp)
    addu $fp, $a2, $zero
    addiu $t0, $s7, 0x12
    sw $t0, 0x40($sp)
    addiu $v0, $s6, 0x1F
    sw $s4, 0x58($sp)
    ori $s4, $zero, 0x3C
    sw $s3, 0x54($sp)
    ori $s3, $zero, 0x1
    sh $v0, 0x2A($sp)
    sll $v0, $fp, 5
    lhu $t0, 0x40($sp)
    addu $v0, $v0, $fp
    sw $s5, 0x5C($sp)
    sll $s5, $v0, 2
    sw $s2, 0x50($sp)
    addiu $s2, $sp, 0x28
    sw $ra, 0x6C($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sh $s4, 0x2C($sp)
    sh $s3, 0x2E($sp)
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s1, $zero, 0x80
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009C770)
    addiu $at, $at, %lo(D_8009C770)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s0, $zero, 0xFF
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s1, 0x39($sp)
    sb $s0, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lhu $t0, 0x40($sp)
    addiu $v0, $s6, 0x29
    sh $v0, 0x2A($sp)
    sh $s4, 0x2C($sp)
    sh $s3, 0x2E($sp)
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s3, $zero, 0x6
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009C772)
    addiu $at, $at, %lo(D_8009C772)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s0, 0x39($sp)
    sb $s1, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $s5
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009C770)
    addiu $at, $at, %lo(D_8009C770)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 2
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L8002085C
     sltiu $s1, $v1, 0x1
    ori $s3, $zero, 0x7
.L8002085C:
    lui $at, %hi(D_8009C772)
    addiu $at, $at, %lo(D_8009C772)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $s5
    lhu $v1, 0x0($at)
    srl $v0, $v0, 2
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L80020890
     ori $s2, $zero, 0x6
    ori $s2, $zero, 0x7
.L80020890:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $s5
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800208C4
     addiu $a0, $s7, 0x24
    addiu $a1, $s6, 0xB
    lui $a2, %hi(sadness_text)
    addiu $a2, $a2, %lo(sadness_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x3
.L800208C4:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $s5
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800208F8
     addiu $a0, $s7, 0x24
    addiu $a1, $s6, 0xB
    lui $a2, %hi(fury_text)
    addiu $a2, $a2, %lo(fury_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x3
.L800208F8:
    ori $a3, $zero, 0x7
    lui $v0, %hi(D_8009C748)
    addiu $v0, $v0, %lo(D_8009C748)
    beq $s1, $zero, .L80020910
     addu $a2, $s5, $v0
    ori $a3, $zero, 0x2
.L80020910:
    addu $a0, $s7, $zero
    jal DrawMenuTextLow
     addu $a1, $s6, $zero
    addu $a0, $s7, $zero
    addiu $s0, $s6, 0xD
    addu $a1, $s0, $zero
    lui $a2, %hi(level_signs)
    addiu $a2, $a2, %lo(level_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    lw $a0, 0x40($sp)
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $s5
    lbu $a2, 0x0($at)
    beq $s1, $zero, .L8002095C
     addu $a1, $s0, $zero
    j .L80020960
     ori $v0, $zero, 0x2
.L8002095C:
    ori $v0, $zero, 0x7
.L80020960:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x2
    addu $a0, $s7, $zero
    addiu $a1, $s6, 0x18
    lui $a2, %hi(hp_signs)
    addiu $a2, $a2, %lo(hp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $s7, 0x12
    sll $v0, $fp, 5
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    bne $s1, $zero, .L800209B4
     addiu $a1, $s6, 0x17
    j .L800209BC
     sw $s3, 0x10($sp)
.L800209B4:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L800209BC:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $s7, 0x32
    sll $v0, $fp, 5
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C770)
    addiu $at, $at, %lo(D_8009C770)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    beq $s1, $zero, .L800209F4
     addiu $a1, $s6, 0x17
    j .L800209F8
     ori $v0, $zero, 0x2
.L800209F4:
    ori $v0, $zero, 0x7
.L800209F8:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $s7, $zero
    addiu $a1, $s6, 0x22
    lui $a2, %hi(mp_signs)
    addiu $a2, $a2, %lo(mp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $s7, 0x12
    sll $v0, $fp, 5
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    bne $s1, $zero, .L80020A4C
     addiu $a1, $s6, 0x21
    j .L80020A54
     sw $s2, 0x10($sp)
.L80020A4C:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020A54:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $s7, 0x32
    sll $v0, $fp, 5
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C772)
    addiu $at, $at, %lo(D_8009C772)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    beq $s1, $zero, .L80020A8C
     addiu $a1, $s6, 0x21
    j .L80020A90
     ori $v0, $zero, 0x2
.L80020A8C:
    ori $v0, $zero, 0x7
.L80020A90:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $s0, $s7, 0x2E
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addiu $a1, $s6, 0x21
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $s3, $zero, 0x4
    ori $s2, $zero, 0x8
    ori $s1, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $s6, 0x17
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine main 80020B68 DrawMemberSummaryLow
# WHAT IT DOES: Draws name, level, HP and MP of a member of the party.
# HOW: As DrawCharacterSummaryLow, but the points come from the member's record for battle.
# Entry: the place, the member. Exit: nothing.
.section .text.DrawMemberSummaryLow, "ax", @progbits
.globl DrawMemberSummaryLow
DrawMemberSummaryLow:
    addiu $sp, $sp, -0x78
    sw $s7, 0x6C($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x68($sp)
    addu $s6, $a1, $zero
    sw $fp, 0x70($sp)
    addu $fp, $a2, $zero
    addiu $t0, $s7, 0x12
    sw $s4, 0x60($sp)
    ori $s4, $zero, 0x3C
    sw $ra, 0x74($sp)
    sw $s5, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $fp
    lbu $v0, 0x0($at)
    ori $s3, $zero, 0x1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $s2, $sp, 0x28
    sw $t0, 0x48($sp)
    lhu $t0, 0x48($sp)
    addu $a0, $s2, $zero
    sh $s4, 0x2C($sp)
    sh $s3, 0x2E($sp)
    sw $v0, 0x40($sp)
    addiu $v0, $s6, 0x1F
    sh $v0, 0x2A($sp)
    sll $v0, $fp, 4
    addu $v0, $v0, $fp
    sll $s5, $v0, 6
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s1, $zero, 0x80
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s0, $zero, 0xFF
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s1, 0x39($sp)
    sb $s0, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lhu $t0, 0x48($sp)
    addiu $v0, $s6, 0x29
    sh $v0, 0x2A($sp)
    sh $s4, 0x2C($sp)
    sh $s3, 0x2E($sp)
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s0, 0x39($sp)
    sb $s1, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s5
    lh $v1, 0x0($at)
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L80020D00
     sltiu $s2, $v1, 0x1
    addiu $v0, $v0, 0x3
.L80020D00:
    sra $v0, $v0, 2
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80020D14
     ori $s3, $zero, 0x6
    ori $s3, $zero, 0x7
.L80020D14:
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L80020D34
     nop
    addiu $v0, $v0, 0x3
.L80020D34:
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $s5
    lh $v1, 0x0($at)
    sra $v0, $v0, 2
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80020D58
     ori $s4, $zero, 0x6
    ori $s4, $zero, 0x7
.L80020D58:
    lw $t0, 0x40($sp)
    nop
    sll $v0, $t0, 5
    addu $v0, $v0, $t0
    sll $s1, $v0, 2
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L80020DA0
     addiu $a0, $s7, 0x24
    addiu $a1, $s6, 0xB
    lui $a2, %hi(sadness_text)
    addiu $a2, $a2, %lo(sadness_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x3
.L80020DA0:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80020DD4
     addiu $a0, $s7, 0x24
    addiu $a1, $s6, 0xB
    lui $a2, %hi(fury_text)
    addiu $a2, $a2, %lo(fury_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x3
.L80020DD4:
    ori $a3, $zero, 0x7
    lui $v0, %hi(D_8009C748)
    addiu $v0, $v0, %lo(D_8009C748)
    beq $s2, $zero, .L80020DEC
     addu $a2, $s1, $v0
    ori $a3, $zero, 0x2
.L80020DEC:
    addu $a0, $s7, $zero
    jal DrawMenuTextLow
     addu $a1, $s6, $zero
    addu $a0, $s7, $zero
    addiu $s0, $s6, 0xD
    addu $a1, $s0, $zero
    lui $a2, %hi(level_signs)
    addiu $a2, $a2, %lo(level_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    lw $a0, 0x48($sp)
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    beq $s2, $zero, .L80020E38
     addu $a1, $s0, $zero
    j .L80020E3C
     ori $v0, $zero, 0x2
.L80020E38:
    ori $v0, $zero, 0x7
.L80020E3C:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x2
    addu $a0, $s7, $zero
    addiu $a1, $s6, 0x18
    lui $a2, %hi(hp_signs)
    addiu $a2, $a2, %lo(hp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $s7, 0x12
    sll $v0, $fp, 4
    addu $v0, $v0, $fp
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $s2, $zero, .L80020E90
     addiu $a1, $s6, 0x17
    j .L80020E98
     sw $s3, 0x10($sp)
.L80020E90:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020E98:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $s7, 0x32
    sll $v0, $fp, 4
    addu $v0, $v0, $fp
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    beq $s2, $zero, .L80020ED0
     addiu $a1, $s6, 0x17
    j .L80020ED4
     ori $v0, $zero, 0x2
.L80020ED0:
    ori $v0, $zero, 0x7
.L80020ED4:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $s7, $zero
    addiu $a1, $s6, 0x22
    lui $a2, %hi(mp_signs)
    addiu $a2, $a2, %lo(mp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $s7, 0x12
    sll $v0, $fp, 4
    addu $v0, $v0, $fp
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $s2, $zero, .L80020F28
     addiu $a1, $s6, 0x21
    j .L80020F30
     sw $s4, 0x10($sp)
.L80020F28:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020F30:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $s7, 0x32
    sll $v0, $fp, 4
    addu $v0, $v0, $fp
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    beq $s2, $zero, .L80020F68
     addiu $a1, $s6, 0x21
    j .L80020F6C
     ori $v0, $zero, 0x2
.L80020F68:
    ori $v0, $zero, 0x7
.L80020F6C:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $s0, $s7, 0x2E
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addiu $a1, $s6, 0x21
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $s3, $zero, 0x4
    ori $s2, $zero, 0x8
    ori $s1, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $s6, 0x17
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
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
