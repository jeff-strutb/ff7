# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800206A8 DrawCharacterSummaryLow
# WHAT IT DOES: Draws name, level, HP and MP of any character, also one who is not in the party.
# HOW: Two gauges, then texts and numbers. All is red without HP; HP or MP of a quarter or less are yellow.
# Sadness and fury are written under the name; in the Japanese release they stand beside the level, in small
# signs, and are drawn last.
# Entry: the place, the character's record. Exit: nothing.
.section .text.DrawCharacterSummaryLow, "ax", @progbits
.globl DrawCharacterSummaryLow
DrawCharacterSummaryLow:
    addiu $sp, $sp, -0x70
    sw $fp, 0x68($sp)
    addu $fp, $a0, $zero
    sw $s6, 0x60($sp)
    addu $s6, $a1, $zero
    sw $s7, 0x64($sp)
    addu $s7, $a2, $zero
    addiu $t0, $fp, 0x12
    sw $t0, 0x40($sp)
    addiu $v0, $s6, 0x1F
    sw $s4, 0x58($sp)
    ori $s4, $zero, 0x3C
    sw $s3, 0x54($sp)
    ori $s3, $zero, 0x1
    sh $v0, 0x2A($sp)
    sll $v0, $s7, 5
    lhu $t0, 0x40($sp)
    addu $v0, $v0, $s7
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
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s1, $zero, 0x80
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009BDC0)
    addiu $at, $at, %lo(D_8009BDC0)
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
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s3, $zero, 0x6
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009BDC2)
    addiu $at, $at, %lo(D_8009BDC2)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s0, 0x39($sp)
    sb $s1, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $s5
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BDC0)
    addiu $at, $at, %lo(D_8009BDC0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 2
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L80020820
     sltiu $s1, $v1, 0x1
    ori $s3, $zero, 0x7
.L80020820:
    lui $at, %hi(D_8009BDC2)
    addiu $at, $at, %lo(D_8009BDC2)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $s5
    lhu $v1, 0x0($at)
    srl $v0, $v0, 2
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L80020854
     ori $s2, $zero, 0x6
    ori $s2, $zero, 0x7
.L80020854:
    ori $a3, $zero, 0x7
    lui $v0, %hi(D_8009BD98)
    addiu $v0, $v0, %lo(D_8009BD98)
    beq $s1, $zero, .L8002086C
     addu $a2, $s5, $v0
    ori $a3, $zero, 0x2
.L8002086C:
    addu $a0, $fp, $zero
    jal DrawMenuTextLow
     addu $a1, $s6, $zero
    addu $a0, $fp, $zero
    addiu $s0, $s6, 0xD
    addu $a1, $s0, $zero
    lui $a2, %hi(level_signs)
    addiu $a2, $a2, %lo(level_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    lw $a0, 0x40($sp)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $s5
    lbu $a2, 0x0($at)
    beq $s1, $zero, .L800208B8
     addu $a1, $s0, $zero
    j .L800208BC
     ori $v0, $zero, 0x2
.L800208B8:
    ori $v0, $zero, 0x7
.L800208BC:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $fp, $zero
    addiu $a1, $s6, 0x18
    lui $a2, %hi(hp_signs)
    addiu $a2, $a2, %lo(hp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $fp, 0x12
    sll $v0, $s7, 5
    addu $v0, $v0, $s7
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    bne $s1, $zero, .L80020910
     addiu $a1, $s6, 0x17
    j .L80020918
     sw $s3, 0x10($sp)
.L80020910:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020918:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $fp, 0x32
    sll $v0, $s7, 5
    addu $v0, $v0, $s7
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDC0)
    addiu $at, $at, %lo(D_8009BDC0)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    beq $s1, $zero, .L80020950
     addiu $a1, $s6, 0x17
    j .L80020954
     ori $v0, $zero, 0x2
.L80020950:
    ori $v0, $zero, 0x7
.L80020954:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $fp, $zero
    addiu $a1, $s6, 0x22
    lui $a2, %hi(mp_signs)
    addiu $a2, $a2, %lo(mp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $fp, 0x12
    sll $v0, $s7, 5
    addu $v0, $v0, $s7
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    bne $s1, $zero, .L800209A8
     addiu $a1, $s6, 0x21
    j .L800209B0
     sw $s2, 0x10($sp)
.L800209A8:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L800209B0:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $fp, 0x32
    sll $v0, $s7, 5
    addu $v0, $v0, $s7
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDC2)
    addiu $at, $at, %lo(D_8009BDC2)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    beq $s1, $zero, .L800209E8
     addiu $a1, $s6, 0x21
    j .L800209EC
     ori $v0, $zero, 0x2
.L800209E8:
    ori $v0, $zero, 0x7
.L800209EC:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $s0, $fp, 0x2E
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
    sll $v0, $s7, 5
    addu $v0, $v0, $s7
    sll $s0, $v0, 2
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L80020AA8
     addiu $a0, $fp, 0x32
    addiu $a1, $s6, 0xD
    lui $a2, %hi(sadness_text)
    addiu $a2, $a2, %lo(sadness_text)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x3
.L80020AA8:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80020ADC
     addiu $a0, $fp, 0x32
    addiu $a1, $s6, 0xD
    lui $a2, %hi(fury_text)
    addiu $a2, $a2, %lo(fury_text)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x3
.L80020ADC:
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

# @routine main 80020B38 DrawMemberSummaryLow
# WHAT IT DOES: Draws name, level, HP and MP of a member of the party.
# HOW: As DrawCharacterSummaryLow, but the points come from the member's record for battle.
# Entry: the place, the member. Exit: nothing.
.section .text.DrawMemberSummaryLow, "ax", @progbits
.globl DrawMemberSummaryLow
DrawMemberSummaryLow:
    addiu $sp, $sp, -0x78
    sw $fp, 0x70($sp)
    addu $fp, $a0, $zero
    sw $s7, 0x6C($sp)
    addu $s7, $a1, $zero
    sw $s6, 0x68($sp)
    addu $s6, $a2, $zero
    addiu $t0, $fp, 0x12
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
    addu $at, $at, $s6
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
    addiu $v0, $s7, 0x1F
    sh $v0, 0x2A($sp)
    sll $v0, $s6, 4
    addu $v0, $v0, $s6
    sll $s5, $v0, 6
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s1, $zero, 0x80
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    ori $s0, $zero, 0xFF
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s1, 0x39($sp)
    sb $s0, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lhu $t0, 0x48($sp)
    addiu $v0, $s7, 0x29
    sh $v0, 0x2A($sp)
    sh $s4, 0x2C($sp)
    sh $s3, 0x2E($sp)
    sh $t0, 0x28($sp)
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x30($sp)
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x36($sp)
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $s2, $zero
    sh $zero, 0x34($sp)
    sb $zero, 0x38($sp)
    sb $s0, 0x39($sp)
    sb $s1, 0x3A($sp)
    jal DrawGaugeLow
     sh $v0, 0x32($sp)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s5
    lh $v1, 0x0($at)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L80020CD0
     sltiu $s2, $v1, 0x1
    addiu $v0, $v0, 0x3
.L80020CD0:
    sra $v0, $v0, 2
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80020CE4
     ori $s3, $zero, 0x6
    ori $s3, $zero, 0x7
.L80020CE4:
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L80020D04
     nop
    addiu $v0, $v0, 0x3
.L80020D04:
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $s5
    lh $v1, 0x0($at)
    sra $v0, $v0, 2
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80020D28
     ori $s4, $zero, 0x6
    ori $s4, $zero, 0x7
.L80020D28:
    lw $t0, 0x40($sp)
    ori $a3, $zero, 0x7
    sll $v0, $t0, 5
    addu $v0, $v0, $t0
    sll $s1, $v0, 2
    lui $v0, %hi(D_8009BD98)
    addiu $v0, $v0, %lo(D_8009BD98)
    beq $s2, $zero, .L80020D50
     addu $a2, $s1, $v0
    ori $a3, $zero, 0x2
.L80020D50:
    addu $a0, $fp, $zero
    jal DrawMenuTextLow
     addu $a1, $s7, $zero
    addu $a0, $fp, $zero
    addiu $s0, $s7, 0xD
    addu $a1, $s0, $zero
    lui $a2, %hi(level_signs)
    addiu $a2, $a2, %lo(level_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    lw $a0, 0x48($sp)
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    beq $s2, $zero, .L80020D9C
     addu $a1, $s0, $zero
    j .L80020DA0
     ori $v0, $zero, 0x2
.L80020D9C:
    ori $v0, $zero, 0x7
.L80020DA0:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $fp, $zero
    addiu $a1, $s7, 0x18
    lui $a2, %hi(hp_signs)
    addiu $a2, $a2, %lo(hp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $fp, 0x12
    sll $v0, $s6, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $s2, $zero, .L80020DF4
     addiu $a1, $s7, 0x17
    j .L80020DFC
     sw $s3, 0x10($sp)
.L80020DF4:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020DFC:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $fp, 0x32
    sll $v0, $s6, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    beq $s2, $zero, .L80020E34
     addiu $a1, $s7, 0x17
    j .L80020E38
     ori $v0, $zero, 0x2
.L80020E34:
    ori $v0, $zero, 0x7
.L80020E38:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addu $a0, $fp, $zero
    addiu $a1, $s7, 0x22
    lui $a2, %hi(mp_signs)
    addiu $a2, $a2, %lo(mp_signs)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $fp, 0x12
    sll $v0, $s6, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $s2, $zero, .L80020E8C
     addiu $a1, $s7, 0x21
    j .L80020E94
     sw $s4, 0x10($sp)
.L80020E8C:
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
.L80020E94:
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $a0, $fp, 0x32
    sll $v0, $s6, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    beq $s2, $zero, .L80020ECC
     addiu $a1, $s7, 0x21
    j .L80020ED0
     ori $v0, $zero, 0x2
.L80020ECC:
    ori $v0, $zero, 0x7
.L80020ED0:
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     ori $a3, $zero, 0x4
    addiu $s0, $fp, 0x2E
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addiu $a1, $s7, 0x21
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
    addiu $a1, $s7, 0x17
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lw $t0, 0x40($sp)
    nop
    sll $v0, $t0, 5
    addu $v0, $v0, $t0
    sll $s0, $v0, 2
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L80020F94
     addiu $a0, $fp, 0x32
    addiu $a1, $s7, 0xD
    lui $a2, %hi(sadness_text)
    addiu $a2, $a2, %lo(sadness_text)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x3
.L80020F94:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80020FC8
     addiu $a0, $fp, 0x32
    addiu $a1, $s7, 0xD
    lui $a2, %hi(fury_text)
    addiu $a2, $a2, %lo(fury_text)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x3
.L80020FC8:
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
