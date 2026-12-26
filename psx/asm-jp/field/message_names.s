# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CFCE0 NumberToFieldText
# WHAT IT DOES: Writes a number in decimal digits.
# HOW: Divides by 10000 down to 10. Zeros in front are left out.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.NumberToFieldText, "ax", @progbits
.globl NumberToFieldText
NumberToFieldText:
    addu $t0, $a0, $zero
    addu $t1, $zero, $zero
    ori $a2, $zero, 0x2710
    addu $a3, $zero, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L800CFCF8:
    andi $v0, $t0, 0xFFFF
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CFD14
     nop
    break 7
.L800CFD14:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFD2C
     lui $at, 0x8000
    bne $v0, $at, .L800CFD2C
     nop
    break 6
.L800CFD2C:
    mflo $v1
    bne $t1, $zero, .L800CFD44
     addu $a0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800CFD78
     mult $a0, $a2
.L800CFD44:
    ori $t1, $zero, 0x1
    sll $v0, $a3, 16
    addiu $a3, $a3, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    sb $v1, 0x0($v0)
    mult $a0, $a2
.L800CFD78:
    mflo $a0
    sll $v1, $a2, 16
    sra $v0, $v1, 16
    mult $v0, $t2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800CFCF8
     subu $t0, $t0, $a0
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $t0, 0xFFFF
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine field 800CFDE0 NumberToPaddedFieldText
# WHAT IT DOES: Writes a number in five places.
# HOW: As NumberToFieldText, with a space for each zero in front.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.NumberToPaddedFieldText, "ax", @progbits
.globl NumberToPaddedFieldText
NumberToPaddedFieldText:
    addu $t0, $a0, $zero
    addu $t1, $zero, $zero
    ori $a3, $zero, 0x2710
    addu $a2, $zero, $zero
    ori $t3, $zero, 0x3F
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L800CFDFC:
    andi $v0, $t0, 0xFFFF
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CFE18
     nop
    break 7
.L800CFE18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFE30
     lui $at, 0x8000
    bne $v0, $at, .L800CFE30
     nop
    break 6
.L800CFE30:
    mflo $v1
    bne $t1, $zero, .L800CFE48
     addu $a0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800CFE7C
     sll $v0, $a2, 16
.L800CFE48:
    ori $t1, $zero, 0x1
    sll $v0, $a2, 16
    addiu $a2, $a2, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    j .L800CFE8C
     sb $v1, 0x0($v0)
.L800CFE7C:
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    sb $t3, 0x0($v0)
    addiu $a2, $a2, 0x1
.L800CFE8C:
    mult $a0, $a3
    mflo $a0
    sll $v1, $a3, 16
    sra $v0, $v1, 16
    mult $v0, $t2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800CFDFC
     subu $t0, $t0, $a0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $t0, 0xFFFF
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine field 800CFEF8 NumberToHexFieldText
# WHAT IT DOES: Writes a number in hexadecimal digits.
# HOW: As NumberToFieldText, dividing by 4096 down to 16.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.NumberToHexFieldText, "ax", @progbits
.globl NumberToHexFieldText
NumberToHexFieldText:
    addu $t1, $zero, $zero
    ori $a2, $zero, 0x1000
    addu $a3, $zero, $zero
    andi $v0, $a0, 0xFFFF
.L800CFF08:
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CFF20
     nop
    break 7
.L800CFF20:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFF38
     lui $at, 0x8000
    bne $v0, $at, .L800CFF38
     nop
    break 6
.L800CFF38:
    mflo $v1
    bne $t1, $zero, .L800CFF50
     addu $t0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800CFF84
     mult $t0, $a2
.L800CFF50:
    ori $t1, $zero, 0x1
    sll $v0, $a3, 16
    addiu $a3, $a3, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    sb $v1, 0x0($v0)
    mult $t0, $a2
.L800CFF84:
    sll $v0, $a2, 16
    sra $v1, $v0, 16
    mflo $v0
    bgez $v1, .L800CFF9C
     subu $a0, $a0, $v0
    addiu $v1, $v1, 0xF
.L800CFF9C:
    sra $v0, $v1, 4
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800CFF08
     andi $v0, $a0, 0xFFFF
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $a0, 0xFFFF
    lui $at, %hi(number_letters)
    addiu $at, $at, %lo(number_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine field 800CFFE0 SetMapName
# WHAT IT DOES: Makes a text of the field the name of the place, which the menu shows.
# HOW: Copies up to 23 letters and puts names in for their codes. Codes from FA to FE are copied with the
#      letter after them. E2 to E4 stand for two letters, but not in the Japanese release.
# Entry: the text's number. Exit: 1, or 0 when the field has no texts.
.section .text.SetMapName, "ax", @progbits
.globl SetMapName
SetMapName:
    lui $v1, %hi(field_texts)
    lw $v1, %lo(field_texts)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v1, $zero, .L800D0018
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0548)
    addiu $a0, $a0, %lo(D_800A0548)
    jal ScriptErrorShow
     nop
    j .L800D0150
     addu $v0, $zero, $zero
.L800D0018:
    addu $s0, $v1, $zero
    addu $s2, $zero, $zero
    addu $s1, $zero, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 15
    addu $v1, $v0, $s0
    addu $v0, $v0, $s0
    lbu $v1, 0x2($v1)
    lbu $v0, 0x3($v0)
    addu $s0, $s0, $v1
    sll $v0, $v0, 8
    addu $s0, $s0, $v0
.L800D0048:
    lbu $v0, 0x0($s0)
    nop
    addiu $v1, $v0, -0xEA
    sltiu $v0, $v1, 0x16
    beq $v0, $zero, .L800D00F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0664)
    addiu $at, $at, %lo(D_800A0664)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D007C:
    lbu $a0, 0x0($s0)
    ori $v0, $zero, 0xFF16
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    jal GetCharacterName
     sra $a0, $a0, 16
    sll $v1, $s2, 16
    sra $a0, $v1, 16
    addu $a1, $v0, $a0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D00B8
     slti $v0, $a0, 0x6
    bne $v0, $zero, .L800D00C4
     addiu $s2, $s2, 0x1
.L800D00B8:
    addiu $s0, $s0, 0x1
    j .L800D011C
     addu $s2, $zero, $zero
.L800D00C4:
    sll $v0, $s1, 16
    lbu $v1, 0x0($a1)
    j .L800D0108
     addiu $s1, $s1, 0x1
.L800D00D4:
    lbu $v1, 0x0($s0)
    addiu $s0, $s0, 0x1
    sll $v0, $s1, 16
    addiu $s1, $s1, 0x1
    sra $v0, $v0, 16
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800D00F8:
    lbu $v1, 0x0($s0)
    addiu $s0, $s0, 0x1
    sll $v0, $s1, 16
    addiu $s1, $s1, 0x1
.L800D0108:
    sra $v0, $v0, 16
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800D011C:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L800D0048
     nop
.L800D0130:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0xFF
    lui $at, %hi(mapName)
    addiu $at, $at, %lo(mapName)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v0, $zero, 0x1
.L800D0150:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table field 800A0664 D_800A0664
.section .rodata.D_800A0664, "a", @progbits
.globl D_800A0664
D_800A0664:
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D007C
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00F8
    .word .L800D00D4
    .word .L800D00D4
    .word .L800D00D4
    .word .L800D00D4
    .word .L800D00D4
    .word .L800D0130

# @routine field 800D016C SetCharacterNameFromText
# WHAT IT DOES: Makes a text of the field the name of a character.
# HOW: Copies every letter; the end is only marked when there is room for it.
# Entry: the character, the text's number. Exit: nothing.
.section .text.SetCharacterNameFromText, "ax", @progbits
.globl SetCharacterNameFromText
SetCharacterNameFromText:
    lui $v0, %hi(field_texts)
    lw $v0, %lo(field_texts)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L800D01A0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0548)
    addiu $a0, $a0, %lo(D_800A0548)
    jal ScriptErrorShow
     nop
    j .L800D0228
     nop
.L800D01A0:
    addu $s0, $v0, $zero
    addu $s1, $zero, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a1, 16
    sra $v0, $v0, 15
    addu $v1, $v0, $s0
    addu $v0, $v0, $s0
    lbu $v1, 0x2($v1)
    lbu $v0, 0x3($v0)
    addu $s0, $s0, $v1
    sll $v0, $v0, 8
    jal GetCharacterName
     addu $s0, $s0, $v0
    addu $a0, $v0, $zero
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D0214
     sll $v0, $s1, 16
    ori $v1, $zero, 0xFF
.L800D01F0:
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    addiu $s1, $s1, 0x1
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $v1, .L800D01F0
     addiu $a0, $a0, 0x1
    sll $v0, $s1, 16
.L800D0214:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800D0228
     ori $v0, $zero, 0xFF
    sb $v0, 0x0($a0)
.L800D0228:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
