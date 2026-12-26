# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800BB320 WriteWorldNumber
# WHAT IT DOES: Writes a number in decimal digits.
# HOW: Divides by 10000 down to 10. Zeros in front are left out.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.WriteWorldNumber, "ax", @progbits
.globl WriteWorldNumber
WriteWorldNumber:
    addu $t0, $a0, $zero
    addu $t1, $zero, $zero
    ori $a2, $zero, 0x2710
    addu $a3, $zero, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
.L800BB338:
    andi $v0, $t0, 0xFFFF
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800BB354
     nop
    break 7
.L800BB354:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800BB36C
     lui $at, 0x8000
    bne $v0, $at, .L800BB36C
     nop
    break 6
.L800BB36C:
    mflo $v1
    bne $t1, $zero, .L800BB384
     addu $a0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800BB3B8
     mult $a0, $a2
.L800BB384:
    ori $t1, $zero, 0x1
    sll $v0, $a3, 16
    addiu $a3, $a3, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    sb $v1, 0x0($v0)
    mult $a0, $a2
.L800BB3B8:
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
    beq $v0, $zero, .L800BB338
     subu $t0, $t0, $a0
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $t0, 0xFFFF
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine world 800BB538 WriteWorldNumberBaseSixteen
# WHAT IT DOES: Writes a number in hexadecimal digits.
# HOW: As WriteWorldNumber, dividing by 4096 down to 16.
# Entry: the number, where the letters go. Exit: they end with 255.
.section .text.WriteWorldNumberBaseSixteen, "ax", @progbits
.globl WriteWorldNumberBaseSixteen
WriteWorldNumberBaseSixteen:
    addu $t1, $zero, $zero
    ori $a2, $zero, 0x1000
    addu $a3, $zero, $zero
    andi $v0, $a0, 0xFFFF
.L800BB548:
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800BB560
     nop
    break 7
.L800BB560:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800BB578
     lui $at, 0x8000
    bne $v0, $at, .L800BB578
     nop
    break 6
.L800BB578:
    mflo $v1
    bne $t1, $zero, .L800BB590
     addu $t0, $v1, $zero
    sll $v0, $v1, 16
    beq $v0, $zero, .L800BB5C4
     mult $t0, $a2
.L800BB590:
    ori $t1, $zero, 0x1
    sll $v0, $a3, 16
    addiu $a3, $a3, 0x1
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $a1, $v0
    sb $v1, 0x0($v0)
    mult $t0, $a2
.L800BB5C4:
    sll $v0, $a2, 16
    sra $v1, $v0, 16
    mflo $v0
    bgez $v1, .L800BB5DC
     subu $a0, $a0, $v0
    addiu $v1, $v1, 0xF
.L800BB5DC:
    sra $v0, $v1, 4
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800BB548
     andi $v0, $a0, 0xFFFF
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $v0, $a1, $v0
    andi $v1, $a0, 0xFFFF
    lui $at, %hi(digit_letters)
    addiu $at, $at, %lo(digit_letters)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0xFF
    sb $v1, 0x1($v0)
    jr $ra
     sb $a0, 0x0($v0)

# @routine world 800BB7AC SetCharacterNameFromWorldText
# WHAT IT DOES: Makes a text of the map the name of a character.
# HOW: Copies every letter; the end is only marked when there is room for it.
# Entry: the character, the text's number. Exit: nothing.
.section .text.SetCharacterNameFromWorldText, "ax", @progbits
.globl SetCharacterNameFromWorldText
SetCharacterNameFromWorldText:
    lui $v0, %hi(message_texts)
    lw $v0, %lo(message_texts)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L800BB7E0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A09AC)
    addiu $a0, $a0, %lo(D_800A09AC)
    jal ReportWorldWindowError
     nop
    j .L800BB868
     nop
.L800BB7E0:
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
    beq $v1, $v0, .L800BB854
     sll $v0, $s1, 16
    ori $v1, $zero, 0xFF
.L800BB830:
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    addiu $s1, $s1, 0x1
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $v1, .L800BB830
     addiu $a0, $a0, 0x1
    sll $v0, $s1, 16
.L800BB854:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800BB868
     ori $v0, $zero, 0xFF
    sb $v0, 0x0($a0)
.L800BB868:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
