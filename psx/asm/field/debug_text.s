# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800DA334 TextCopyLine
# WHAT IT DOES: Copies a text.
# HOW: Letter by letter up to the 0, which is written too.
# Entry: where it goes, the text. Exit: nothing.
.section .text.TextCopyLine, "ax", @progbits
.globl TextCopyLine
TextCopyLine:
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800DA360
     nop
.L800DA344:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800DA344
     addiu $a0, $a0, 0x1
.L800DA360:
    jr $ra
     sb $zero, 0x0($a0)

# @routine field 800DA368 TextAppend
# WHAT IT DOES: Puts a text behind another one.
# HOW: Looks for the end of the first and copies there.
# Entry: the first text, the second. Exit: nothing.
.section .text.TextAppend, "ax", @progbits
.globl TextAppend
TextAppend:
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800DA390
     nop
    addiu $a0, $a0, 0x1
.L800DA37C:
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800DA37C
     addiu $a0, $a0, 0x1
    addiu $a0, $a0, -0x1
.L800DA390:
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800DA3BC
     nop
.L800DA3A0:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800DA3A0
     addiu $a0, $a0, 0x1
.L800DA3BC:
    jr $ra
     sb $zero, 0x0($a0)

# @routine field 800DA3C4 TextLength
# WHAT IT DOES: Counts the letters of a text. Nothing is known to call it.
# HOW: Up to the 0.
# Entry: the text. Exit: the count.
.section .text.TextLength, "ax", @progbits
.globl TextLength
TextLength:
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800DA3E8
     addu $v1, $zero, $zero
.L800DA3D4:
    addiu $a0, $a0, 0x1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800DA3D4
     addiu $v1, $v1, 0x1
.L800DA3E8:
    jr $ra
     addu $v0, $v1, $zero

# @routine field 800DA3F0 TextCopyBytes
# WHAT IT DOES: Copies a number of bytes. Nothing is known to call it.
# HOW: One by one.
# Entry: where they go, where they come from, how many. Exit: nothing.
.section .text.TextCopyBytes, "ax", @progbits
.globl TextCopyBytes
TextCopyBytes:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L800DA418
     addiu $v1, $a2, -0x1
    addiu $a2, $zero, -0x1
.L800DA400:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L800DA400
     addiu $a0, $a0, 0x1
.L800DA418:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800DA424 TextHexDigit
# WHAT IT DOES: Writes a value as one hexadecimal digit.
# HOW: Takes the lowest 4 bits.
# Entry: the value, where the text goes. Exit: nothing.
.section .text.TextHexDigit, "ax", @progbits
.globl TextHexDigit
TextHexDigit:
    andi $a0, $a0, 0xF
    sb $zero, 0x1($a1)
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     sb $v0, 0x0($a1)

# @routine field 800DA444 TextHexByte
# WHAT IT DOES: Writes a value as two hexadecimal digits.
# HOW: Takes the lowest 8 bits.
# Entry: the value, where the text goes. Exit: nothing.
.section .text.TextHexByte, "ax", @progbits
.globl TextHexByte
TextHexByte:
    andi $v0, $a0, 0xF0
    sra $v0, $v0, 4
    sb $zero, 0x2($a1)
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    andi $a0, $a0, 0xF
    sb $v0, 0x0($a1)
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     sb $v0, 0x1($a1)

# @routine field 800DA480 TextHexWord
# WHAT IT DOES: Writes a value as four hexadecimal digits.
# HOW: Takes the lowest 16 bits.
# Entry: the value, where the text goes. Exit: nothing.
.section .text.TextHexWord, "ax", @progbits
.globl TextHexWord
TextHexWord:
    andi $v0, $a0, 0xF000
    sra $v0, $v0, 12
    sb $zero, 0x4($a1)
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x0($a1)
    andi $v0, $a0, 0xF00
    sra $v0, $v0, 8
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1($a1)
    andi $v0, $a0, 0xF0
    sra $v0, $v0, 4
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    andi $a0, $a0, 0xF
    sb $v0, 0x2($a1)
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     sb $v0, 0x3($a1)

# @routine field 800DA4FC TextDecimal
# WHAT IT DOES: Writes a number in decimal digits. Nothing is known to call it.
# HOW: Divides by 10000 down to 10. Zeros in front are left out.
# Entry: the number, up to 99999, where the text goes. Exit: nothing.
.section .text.TextDecimal, "ax", @progbits
.globl TextDecimal
TextDecimal:
    addu $t1, $zero, $zero
    ori $v1, $zero, 0x2710
    addu $t0, $zero, $zero
    lui $t2, 0x6666
    ori $t2, $t2, 0x6667
    addu $a3, $a1, $zero
.L800DA514:
    div $zero, $a0, $v1
    bne $v1, $zero, .L800DA524
     nop
    break 7
.L800DA524:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800DA53C
     lui $at, 0x8000
    bne $a0, $at, .L800DA53C
     nop
    break 6
.L800DA53C:
    mflo $a2
    bne $t1, $zero, .L800DA550
     nop
    beq $a2, $zero, .L800DA574
     mult $a2, $v1
.L800DA550:
    ori $t1, $zero, 0x1
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addiu $t0, $t0, 0x1
    sb $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
    mult $a2, $v1
.L800DA574:
    mflo $v0
    mult $v1, $t2
    subu $a0, $a0, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800DA514
     addu $v0, $a1, $t0
    lui $at, %hi(hex_digits)
    addiu $at, $at, %lo(hex_digits)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sb $zero, 0x1($v0)
    jr $ra
     sb $v1, 0x0($v0)
