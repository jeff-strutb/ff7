# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BDAD4 IfScriptByteOpcode
# WHAT IT DOES: Opcode 14, if: compares two values of one byte and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptByteOpcode, "ax", @progbits
.globl IfScriptByteOpcode
IfScriptByteOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareScriptBytes
     nop
    beq $v0, $zero, .L800BDB18
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x6
    j .L800BDB58
     sh $v1, 0x0($v0)
.L800BDB18:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x0($a0)
    lbu $v0, 0x5($v0)
    addiu $v1, $v1, 0x5
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
.L800BDB58:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BDB6C IfScriptByteLongOpcode
# WHAT IT DOES: Opcode 15, lif: compares two values of one byte and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptByteLongOpcode, "ax", @progbits
.globl IfScriptByteLongOpcode
IfScriptByteLongOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareScriptBytes
     nop
    beq $v0, $zero, .L800BDBB0
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x7
    j .L800BDBFC
     sh $v1, 0x0($v0)
.L800BDBB0:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x6($v0)
    lbu $a0, 0x5($v0)
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    addiu $a0, $a0, 0x5
    addu $v0, $v0, $a0
    sh $v0, 0x0($a1)
.L800BDBFC:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BDC10 CompareScriptBytes
# WHAT IT DOES: Compares two values of one byte for an opcode.
# HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
#      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only.
# Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
.section .text.CompareScriptBytes, "ax", @progbits
.globl CompareScriptBytes
CompareScriptBytes:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800BDE54
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0378)
    addiu $at, $at, %lo(D_800A0378)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BDC78:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFF
    j .L800BDE54
     sltiu $s0, $s0, 0x1
.L800BDCA4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFF
    j .L800BDE54
     sltu $s0, $zero, $s0
.L800BDCD0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    j .L800BDE50
     sltu $v0, $v0, $s0
.L800BDCFC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    j .L800BDE54
     sltu $s0, $s0, $v0
.L800BDD28:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    sltu $s0, $s0, $v0
    j .L800BDE54
     xori $s0, $s0, 0x1
.L800BDD58:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    sltu $v0, $v0, $s0
    j .L800BDE54
     xori $s0, $v0, 0x1
.L800BDD88:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800BDE54
     and $s0, $s0, $v0
.L800BDDAC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800BDE54
     xor $s0, $s0, $v0
.L800BDDD0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800BDE54
     or $s0, $s0, $v0
.L800BDDF4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800BDE54
     and $s0, $s0, $v1
.L800BDE20:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    and $s0, $s0, $v1
    andi $v0, $s0, 0xFF
    sltiu $v0, $v0, 0x1
.L800BDE50:
    addu $s0, $v0, $zero
.L800BDE54:
    andi $v0, $s0, 0xFF
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A0378 D_800A0378
.section .rodata.D_800A0378, "a", @progbits
.globl D_800A0378
D_800A0378:
    .word .L800BDC78
    .word .L800BDCA4
    .word .L800BDCD0
    .word .L800BDCFC
    .word .L800BDD28
    .word .L800BDD58
    .word .L800BDD88
    .word .L800BDDAC
    .word .L800BDDD0
    .word .L800BDDF4
    .word .L800BDE20

# @routine field 800BDE6C IfScriptWordOpcode
# WHAT IT DOES: Opcode 16, if2: compares two values of two bytes with a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptWordOpcode, "ax", @progbits
.globl IfScriptWordOpcode
IfScriptWordOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareScriptWords
     nop
    beq $v0, $zero, .L800BDEB0
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x8
    j .L800BDEF0
     sh $v1, 0x0($v0)
.L800BDEB0:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x0($a0)
    lbu $v0, 0x7($v0)
    addiu $v1, $v1, 0x7
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
.L800BDEF0:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BDF04 IfScriptWordLongOpcode
# WHAT IT DOES: Opcode 17, lif2: compares two values of two bytes with a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptWordLongOpcode, "ax", @progbits
.globl IfScriptWordLongOpcode
IfScriptWordLongOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareScriptWords
     nop
    beq $v0, $zero, .L800BDF48
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x9
    j .L800BDF94
     sh $v1, 0x0($v0)
.L800BDF48:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x8($v0)
    lbu $a0, 0x7($v0)
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    addiu $a0, $a0, 0x7
    addu $v0, $v0, $a0
    sh $v0, 0x0($a1)
.L800BDF94:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BDFA8 CompareScriptWords
# WHAT IT DOES: Compares two values of two bytes with a sign for an opcode.
# HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
#      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only, so with two bytes
#      the answers of 6 to 9 can lose what lies above.
# Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
.section .text.CompareScriptWords, "ax", @progbits
.globl CompareScriptWords
CompareScriptWords:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x6($v0)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800BE20C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A03A8)
    addiu $at, $at, %lo(D_800A03A8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BE010:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    sll $s0, $s0, 16
    j .L800BE20C
     sltiu $s0, $s0, 0x1
.L800BE03C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    sll $s0, $s0, 16
    j .L800BE20C
     sltu $s0, $zero, $s0
.L800BE068:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    j .L800BE208
     slt $v0, $v0, $s0
.L800BE09C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    j .L800BE20C
     slt $s0, $s0, $v0
.L800BE0D0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $s0, $s0, $v0
    j .L800BE20C
     xori $s0, $s0, 0x1
.L800BE108:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s0
    j .L800BE20C
     xori $s0, $v0, 0x1
.L800BE140:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE20C
     and $s0, $s0, $v0
.L800BE164:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE20C
     xor $s0, $s0, $v0
.L800BE188:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE20C
     or $s0, $s0, $v0
.L800BE1AC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800BE20C
     and $s0, $s0, $v1
.L800BE1D8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    and $s0, $s0, $v1
    andi $v0, $s0, 0xFF
    sltiu $v0, $v0, 0x1
.L800BE208:
    addu $s0, $v0, $zero
.L800BE20C:
    andi $v0, $s0, 0xFF
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A03A8 D_800A03A8
.section .rodata.D_800A03A8, "a", @progbits
.globl D_800A03A8
D_800A03A8:
    .word .L800BE010
    .word .L800BE03C
    .word .L800BE068
    .word .L800BE09C
    .word .L800BE0D0
    .word .L800BE108
    .word .L800BE140
    .word .L800BE164
    .word .L800BE188
    .word .L800BE1AC
    .word .L800BE1D8

# @routine field 800BE224 IfUnsignedScriptWordOpcode
# WHAT IT DOES: Opcode 18, if2: compares two values of two bytes without a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfUnsignedScriptWordOpcode, "ax", @progbits
.globl IfUnsignedScriptWordOpcode
IfUnsignedScriptWordOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareUnsignedScriptWords
     nop
    beq $v0, $zero, .L800BE268
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x8
    j .L800BE2A8
     sh $v1, 0x0($v0)
.L800BE268:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x0($a0)
    lbu $v0, 0x7($v0)
    addiu $v1, $v1, 0x7
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
.L800BE2A8:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE2BC IfUnsignedScriptWordLongOpcode
# WHAT IT DOES: Opcode 19, lif2: compares two values of two bytes without a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfUnsignedScriptWordLongOpcode, "ax", @progbits
.globl IfUnsignedScriptWordLongOpcode
IfUnsignedScriptWordLongOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CompareUnsignedScriptWords
     nop
    beq $v0, $zero, .L800BE300
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x9
    j .L800BE34C
     sh $v1, 0x0($v0)
.L800BE300:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x8($v0)
    lbu $a0, 0x7($v0)
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    addiu $a0, $a0, 0x7
    addu $v0, $v0, $a0
    sh $v0, 0x0($a1)
.L800BE34C:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE360 CompareUnsignedScriptWords
# WHAT IT DOES: Compares two values of two bytes without a sign for an opcode.
# HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
#      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only, so with two bytes
#      the answers of 6 to 9 can lose what lies above.
# Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
.section .text.CompareUnsignedScriptWords, "ax", @progbits
.globl CompareUnsignedScriptWords
CompareUnsignedScriptWords:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x6($v0)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800BE5A4
     sll $v0, $v1, 2
    lui $at, %hi(D_800A03D8)
    addiu $at, $at, %lo(D_800A03D8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BE3C8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFFFF
    j .L800BE5A4
     sltiu $s0, $s0, 0x1
.L800BE3F4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFFFF
    j .L800BE5A4
     sltu $s0, $zero, $s0
.L800BE420:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    j .L800BE5A0
     sltu $v0, $v0, $s0
.L800BE44C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    j .L800BE5A4
     sltu $s0, $s0, $v0
.L800BE478:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    sltu $s0, $s0, $v0
    j .L800BE5A4
     xori $s0, $s0, 0x1
.L800BE4A8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    sltu $v0, $v0, $s0
    j .L800BE5A4
     xori $s0, $v0, 0x1
.L800BE4D8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE5A4
     and $s0, $s0, $v0
.L800BE4FC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE5A4
     xor $s0, $s0, $v0
.L800BE520:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800BE5A4
     or $s0, $s0, $v0
.L800BE544:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800BE5A4
     and $s0, $s0, $v1
.L800BE570:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    and $s0, $s0, $v1
    andi $v0, $s0, 0xFF
    sltiu $v0, $v0, 0x1
.L800BE5A0:
    addu $s0, $v0, $zero
.L800BE5A4:
    andi $v0, $s0, 0xFF
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A03D8 D_800A03D8
.section .rodata.D_800A03D8, "a", @progbits
.globl D_800A03D8
D_800A03D8:
    .word .L800BE3C8
    .word .L800BE3F4
    .word .L800BE420
    .word .L800BE44C
    .word .L800BE478
    .word .L800BE4A8
    .word .L800BE4D8
    .word .L800BE4FC
    .word .L800BE520
    .word .L800BE544
    .word .L800BE570

# @routine field 800BE5BC IfKeyHeldOpcode
# WHAT IT DOES: Opcode 30, key!: skips a part of the script unless a key is held.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyHeldOpcode, "ax", @progbits
.globl IfKeyHeldOpcode
IfKeyHeldOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800BE61C
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x68($v0)
    j .L800BE62C
     nop
.L800BE61C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x78($v0)
.L800BE62C:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE644 IfKeyPressedOpcode
# WHAT IT DOES: Opcode 31, keyon: skips a part of the script unless a key has just been pressed.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyPressedOpcode, "ax", @progbits
.globl IfKeyPressedOpcode
IfKeyPressedOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800BE6A4
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x70($v0)
    j .L800BE6B4
     nop
.L800BE6A4:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x80($v0)
.L800BE6B4:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE6CC IfKeyReleasedOpcode
# WHAT IT DOES: Opcode 32, keyof: skips a part of the script unless a key has just been let go.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyReleasedOpcode, "ax", @progbits
.globl IfKeyReleasedOpcode
IfKeyReleasedOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800BE72C
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x74($v0)
    j .L800BE73C
     nop
.L800BE72C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x84($v0)
.L800BE73C:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE754 JumpOnKeys
# WHAT IT DOES: Skips a part of the script unless one of the keys an opcode names is among those given.
# HOW: Two bytes behind the opcode are the keys, a bit for each; the third is the length to skip.
# Entry: the keys as they are. Exit: goes on.
.section .text.JumpOnKeys, "ax", @progbits
.globl JumpOnKeys
JumpOnKeys:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $a2, $v0, $v1
    lhu $v1, 0x0($a2)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a1, $v0, $v1
    lbu $v0, 0x2($a1)
    lbu $v1, 0x1($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    and $a0, $a0, $v1
    beq $a0, $zero, .L800BE7B0
     nop
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x4
    j .L800BE7C4
     sh $v0, 0x0($a2)
.L800BE7B0:
    lhu $v0, 0x0($a2)
    lbu $v1, 0x3($a1)
    addiu $v0, $v0, 0x3
    addu $v1, $v1, $v0
    sh $v1, 0x0($a2)
.L800BE7C4:
    jr $ra
     addu $v0, $zero, $zero
