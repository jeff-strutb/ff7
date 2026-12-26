# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C1DE4 IfScriptByteOpcode
# WHAT IT DOES: Opcode 14, if: compares two values of one byte and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptByteOpcode, "ax", @progbits
.globl IfScriptByteOpcode
IfScriptByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1E0C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0640)
    addiu $a0, $a0, %lo(D_800A0640)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C1E0C:
    jal CompareScriptBytes
     nop
    beq $v0, $zero, .L800C1E70
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1E44
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0644)
    addiu $a0, $a0, %lo(D_800A0644)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C1E44:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x6
    j .L800C1ED8
     sh $v1, 0x0($v0)
.L800C1E70:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1E98
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A064C)
    addiu $a0, $a0, %lo(D_800A064C)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C1E98:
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
.L800C1ED8:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C1EEC IfScriptByteLongOpcode
# WHAT IT DOES: Opcode 15, lif: compares two values of one byte and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptByteLongOpcode, "ax", @progbits
.globl IfScriptByteLongOpcode
IfScriptByteLongOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1F14
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0658)
    addiu $a0, $a0, %lo(D_800A0658)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800C1F14:
    jal CompareScriptBytes
     nop
    beq $v0, $zero, .L800C1F78
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1F4C
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A065C)
    addiu $a0, $a0, %lo(D_800A065C)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C1F4C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x7
    j .L800C1FEC
     sh $v1, 0x0($v0)
.L800C1F78:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1FA0
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0668)
    addiu $a0, $a0, %lo(D_800A0668)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C1FA0:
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
.L800C1FEC:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2000 CompareScriptBytes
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
    lbu $a1, 0x4($v0)
    nop
    sltiu $v0, $a1, 0xB
    beq $v0, $zero, .L800C224C
     sll $v0, $a1, 2
    lui $at, %hi(D_800A0684)
    addiu $at, $at, %lo(D_800A0684)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C2068:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFF
    j .L800C2274
     sltiu $s0, $s0, 0x1
.L800C2094:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFF
    j .L800C2274
     sltu $s0, $zero, $s0
.L800C20C0:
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
    j .L800C2274
     addu $s0, $v0, $zero
.L800C20F0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    j .L800C2274
     sltu $s0, $s0, $v0
.L800C211C:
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
    j .L800C2274
     xori $s0, $s0, 0x1
.L800C214C:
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
    j .L800C2274
     xori $s0, $v0, 0x1
.L800C217C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800C2274
     and $s0, $s0, $v0
.L800C21A0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800C2274
     xor $s0, $s0, $v0
.L800C21C4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    j .L800C2274
     or $s0, $s0, $v0
.L800C21E8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800C2274
     and $s0, $s0, $v1
.L800C2214:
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
    j .L800C2274
     addu $s0, $v0, $zero
.L800C224C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2278
     andi $v0, $s0, 0xFF
    lui $a0, %hi(D_800A0674)
    addiu $a0, $a0, %lo(D_800A0674)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C2274:
    andi $v0, $s0, 0xFF
.L800C2278:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A0684 D_800A0684
.section .rodata.D_800A0684, "a", @progbits
.globl D_800A0684
D_800A0684:
    .word .L800C2068
    .word .L800C2094
    .word .L800C20C0
    .word .L800C20F0
    .word .L800C211C
    .word .L800C214C
    .word .L800C217C
    .word .L800C21A0
    .word .L800C21C4
    .word .L800C21E8
    .word .L800C2214

# @routine field 800C228C IfScriptWordOpcode
# WHAT IT DOES: Opcode 16, if2: compares two values of two bytes with a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptWordOpcode, "ax", @progbits
.globl IfScriptWordOpcode
IfScriptWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C22B4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A06B0)
    addiu $a0, $a0, %lo(D_800A06B0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800C22B4:
    jal CompareScriptWords
     nop
    beq $v0, $zero, .L800C2318
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C22EC
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06B4)
    addiu $a0, $a0, %lo(D_800A06B4)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C22EC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x8
    j .L800C2380
     sh $v1, 0x0($v0)
.L800C2318:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2340
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06C0)
    addiu $a0, $a0, %lo(D_800A06C0)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2340:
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
.L800C2380:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2394 IfScriptWordLongOpcode
# WHAT IT DOES: Opcode 17, lif2: compares two values of two bytes with a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfScriptWordLongOpcode, "ax", @progbits
.globl IfScriptWordLongOpcode
IfScriptWordLongOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C23BC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A06CC)
    addiu $a0, $a0, %lo(D_800A06CC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C23BC:
    jal CompareScriptWords
     nop
    beq $v0, $zero, .L800C2420
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C23F4
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06D4)
    addiu $a0, $a0, %lo(D_800A06D4)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C23F4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x9
    j .L800C2494
     sh $v1, 0x0($v0)
.L800C2420:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2448
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06E0)
    addiu $a0, $a0, %lo(D_800A06E0)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2448:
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
.L800C2494:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C24A8 CompareScriptWords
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
    lbu $a1, 0x6($v0)
    nop
    sltiu $v0, $a1, 0xB
    beq $v0, $zero, .L800C2714
     sll $v0, $a1, 2
    lui $at, %hi(D_800A06EC)
    addiu $at, $at, %lo(D_800A06EC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C2510:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    sll $s0, $s0, 16
    j .L800C273C
     sltiu $s0, $s0, 0x1
.L800C253C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    sll $s0, $s0, 16
    j .L800C273C
     sltu $s0, $zero, $s0
.L800C2568:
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
    j .L800C273C
     addu $s0, $v0, $zero
.L800C25A0:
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
    j .L800C273C
     slt $s0, $s0, $v0
.L800C25D4:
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
    j .L800C273C
     xori $s0, $s0, 0x1
.L800C260C:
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
    j .L800C273C
     xori $s0, $v0, 0x1
.L800C2644:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C273C
     and $s0, $s0, $v0
.L800C2668:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C273C
     xor $s0, $s0, $v0
.L800C268C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C273C
     or $s0, $s0, $v0
.L800C26B0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800C273C
     and $s0, $s0, $v1
.L800C26DC:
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
    j .L800C273C
     addu $s0, $v0, $zero
.L800C2714:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2740
     andi $v0, $s0, 0xFF
    lui $a0, %hi(D_800A0674)
    addiu $a0, $a0, %lo(D_800A0674)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C273C:
    andi $v0, $s0, 0xFF
.L800C2740:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A06EC D_800A06EC
.section .rodata.D_800A06EC, "a", @progbits
.globl D_800A06EC
D_800A06EC:
    .word .L800C2510
    .word .L800C253C
    .word .L800C2568
    .word .L800C25A0
    .word .L800C25D4
    .word .L800C260C
    .word .L800C2644
    .word .L800C2668
    .word .L800C268C
    .word .L800C26B0
    .word .L800C26DC

# @routine field 800C2754 IfUnsignedScriptWordOpcode
# WHAT IT DOES: Opcode 18, if2: compares two values of two bytes without a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is one byte, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfUnsignedScriptWordOpcode, "ax", @progbits
.globl IfUnsignedScriptWordOpcode
IfUnsignedScriptWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C277C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A06B0)
    addiu $a0, $a0, %lo(D_800A06B0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800C277C:
    jal CompareUnsignedScriptWords
     nop
    beq $v0, $zero, .L800C27E0
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C27B4
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06B4)
    addiu $a0, $a0, %lo(D_800A06B4)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C27B4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x8
    j .L800C2848
     sh $v1, 0x0($v0)
.L800C27E0:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2808
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06C0)
    addiu $a0, $a0, %lo(D_800A06C0)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2808:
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
.L800C2848:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C285C IfUnsignedScriptWordLongOpcode
# WHAT IT DOES: Opcode 19, lif2: compares two values of two bytes without a sign and skips a part of the
#      script when the answer is no.
# HOW: The length to skip is two bytes, counted from where it stands itself.
# Entry: nothing. Exit: goes on.
.section .text.IfUnsignedScriptWordLongOpcode, "ax", @progbits
.globl IfUnsignedScriptWordLongOpcode
IfUnsignedScriptWordLongOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2884
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A06CC)
    addiu $a0, $a0, %lo(D_800A06CC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C2884:
    jal CompareUnsignedScriptWords
     nop
    beq $v0, $zero, .L800C28E8
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C28BC
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06D4)
    addiu $a0, $a0, %lo(D_800A06D4)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C28BC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x9
    j .L800C295C
     sh $v1, 0x0($v0)
.L800C28E8:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2910
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A06E0)
    addiu $a0, $a0, %lo(D_800A06E0)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2910:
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
.L800C295C:
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2970 CompareUnsignedScriptWords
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
    lbu $a1, 0x6($v0)
    nop
    sltiu $v0, $a1, 0xB
    beq $v0, $zero, .L800C2BBC
     sll $v0, $a1, 2
    lui $at, %hi(D_800A071C)
    addiu $at, $at, %lo(D_800A071C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C29D8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFFFF
    j .L800C2BE4
     sltiu $s0, $s0, 0x1
.L800C2A04:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
    andi $s0, $s0, 0xFFFF
    j .L800C2BE4
     sltu $s0, $zero, $s0
.L800C2A30:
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
    j .L800C2BE4
     addu $s0, $v0, $zero
.L800C2A60:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    j .L800C2BE4
     sltu $s0, $s0, $v0
.L800C2A8C:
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
    j .L800C2BE4
     xori $s0, $s0, 0x1
.L800C2ABC:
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
    j .L800C2BE4
     xori $s0, $v0, 0x1
.L800C2AEC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C2BE4
     and $s0, $s0, $v0
.L800C2B10:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C2BE4
     xor $s0, $s0, $v0
.L800C2B34:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    j .L800C2BE4
     or $s0, $s0, $v0
.L800C2B58:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    j .L800C2BE4
     and $s0, $s0, $v1
.L800C2B84:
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
    j .L800C2BE4
     addu $s0, $v0, $zero
.L800C2BBC:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2BE8
     andi $v0, $s0, 0xFF
    lui $a0, %hi(D_800A0674)
    addiu $a0, $a0, %lo(D_800A0674)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C2BE4:
    andi $v0, $s0, 0xFF
.L800C2BE8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A071C D_800A071C
.section .rodata.D_800A071C, "a", @progbits
.globl D_800A071C
D_800A071C:
    .word .L800C29D8
    .word .L800C2A04
    .word .L800C2A30
    .word .L800C2A60
    .word .L800C2A8C
    .word .L800C2ABC
    .word .L800C2AEC
    .word .L800C2B10
    .word .L800C2B34
    .word .L800C2B58
    .word .L800C2B84

# @routine field 800C2BFC IfKeyHeldOpcode
# WHAT IT DOES: Opcode 30, key!: skips a part of the script unless a key is held.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyHeldOpcode, "ax", @progbits
.globl IfKeyHeldOpcode
IfKeyHeldOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2C24
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0748)
    addiu $a0, $a0, %lo(D_800A0748)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C2C24:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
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
    bne $v0, $zero, .L800C2C80
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x68($v0)
    j .L800C2C90
     nop
.L800C2C80:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x78($v0)
.L800C2C90:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2CA8 IfKeyPressedOpcode
# WHAT IT DOES: Opcode 31, keyon: skips a part of the script unless a key has just been pressed.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyPressedOpcode, "ax", @progbits
.globl IfKeyPressedOpcode
IfKeyPressedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2CD0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0750)
    addiu $a0, $a0, %lo(D_800A0750)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C2CD0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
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
    bne $v0, $zero, .L800C2D2C
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x70($v0)
    j .L800C2D3C
     nop
.L800C2D2C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x80($v0)
.L800C2D3C:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2D54 IfKeyReleasedOpcode
# WHAT IT DOES: Opcode 32, keyof: skips a part of the script unless a key has just been let go.
# HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
# Entry: nothing. Exit: goes on.
.section .text.IfKeyReleasedOpcode, "ax", @progbits
.globl IfKeyReleasedOpcode
IfKeyReleasedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2D7C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0758)
    addiu $a0, $a0, %lo(D_800A0758)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C2D7C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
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
    bne $v0, $zero, .L800C2DD8
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x74($v0)
    j .L800C2DE8
     nop
.L800C2DD8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lhu $a0, 0x84($v0)
.L800C2DE8:
    jal JumpOnKeys
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2E00 JumpOnKeys
# WHAT IT DOES: Skips a part of the script unless one of the keys an opcode names is among those given.
# HOW: Two bytes behind the opcode are the keys, a bit for each; the third is the length to skip.
# Entry: the keys as they are. Exit: goes on.
.section .text.JumpOnKeys, "ax", @progbits
.globl JumpOnKeys
JumpOnKeys:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addu $a1, $s3, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $s1, %hi(scriptPlace)
    addiu $s1, $s1, %lo(scriptPlace)
    addu $v0, $v0, $v1
    lbu $v1, 0x2($v0)
    lbu $s0, 0x1($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    or $s2, $s0, $v1
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2E9C
     addu $s0, $s2, $zero
    lui $a0, %hi(D_800A0760)
    addiu $a0, $a0, %lo(D_800A0760)
    andi $a1, $a1, 0xFFFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A076C)
    addiu $a0, $a0, %lo(D_800A076C)
    addu $a1, $s0, $zero
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800C2E9C:
    and $v0, $s3, $s2
    beq $v0, $zero, .L800C2EF8
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2ED0
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0778)
    addiu $a0, $a0, %lo(D_800A0778)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2ED0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s1
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    j .L800C2F58
     sh $v0, 0x0($v1)
.L800C2EF8:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2F20
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0784)
    addiu $a0, $a0, %lo(D_800A0784)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C2F20:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $a0, $a0, 1
    addu $a0, $a0, $s1
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x0($a0)
    lbu $v0, 0x3($v0)
    addiu $v1, $v1, 0x3
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
.L800C2F58:
    addu $v0, $zero, $zero
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
