# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BEAD4 ScriptTraceOpcode
# WHAT IT DOES: Traces an opcode: its name in the first line of window 3, its bytes in the lines below.
# HOW: When the trace keeps to chosen entities, the others are passed over. The way to a file ends in an empty routine.
# Entry: the name, the number of argument bytes. Exit: nothing.
.section .text.ScriptTraceOpcode, "ax", @progbits
.globl ScriptTraceOpcode
ScriptTraceOpcode:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BEB30
     sw $s0, 0x10($sp)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BEC80
     nop
.L800BEB30:
    lui $s0, %hi(script_trace_line)
    addiu $s0, $s0, %lo(script_trace_line)
    lui $a1, %hi(word_title)
    addiu $a1, $a1, %lo(word_title)
    jal TextCopyLine
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal TextAppend
     addu $a1, $s2, $zero
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BEB78
     ori $a0, $zero, 0x3
    addu $a1, $zero, $zero
    jal DebugWindowSetLine
     addu $a2, $s0, $zero
.L800BEB78:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BEB98
     addiu $s4, $s1, 0x1
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BEB98:
    beq $s1, $zero, .L800BEC80
     addu $s2, $s0, $zero
    lui $s3, %hi(script_trace_text)
    addiu $s3, $s3, %lo(script_trace_text)
.L800BEBA8:
    lui $a1, %hi(D_800A02F8)
    addiu $a1, $a1, %lo(D_800A02F8)
    jal TextCopyLine
     addu $a0, $s2, $zero
    subu $s0, $s4, $s1
    addu $a0, $s0, $zero
    jal TextHexDigit
     addu $a1, $s3, $zero
    addu $a0, $s2, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $a1, %hi(D_800A02FC)
    addiu $a1, $a1, %lo(D_800A02FC)
    jal TextAppend
     addu $a0, $s2, $zero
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
    addu $v0, $v0, $s0
    lbu $a0, 0x0($v0)
    jal TextHexByte
     addu $a1, $s3, $zero
    addu $a0, $s2, $zero
    jal TextAppend
     addu $a1, $s3, $zero
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BEC58
     ori $a0, $zero, 0x3
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    jal DebugWindowSetLine
     addu $a2, $s2, $zero
.L800BEC58:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BEC78
     addiu $s1, $s1, -0x1
    jal ScriptTracePrint
     addu $a0, $s2, $zero
.L800BEC78:
    bne $s1, $zero, .L800BEBA8
     nop
.L800BEC80:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800BECA4 ScriptTraceValue
# WHAT IT DOES: Traces a value: a new line in window 2 with a title and the value in hexadecimal digits.
# HOW: When the trace keeps to chosen entities, the others are passed over.
# Entry: the title, the value, the number of digits: 1, 2, 4 or 0 for the title alone. Exit: nothing.
.section .text.ScriptTraceValue, "ax", @progbits
.globl ScriptTraceValue
ScriptTraceValue:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    addu $v1, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BECF8
     sw $ra, 0x18($sp)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BEDF8
     nop
.L800BECF8:
    lui $a0, %hi(script_trace_line)
    addiu $a0, $a0, %lo(script_trace_line)
    jal TextCopyLine
     addu $a1, $v1, $zero
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L800BED58
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L800BED2C
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L800BED40
     nop
    j .L800BED88
     nop
.L800BED2C:
    ori $v0, $zero, 0x4
    beq $s0, $v0, .L800BED70
     nop
    j .L800BED88
     nop
.L800BED40:
    lui $a1, %hi(script_trace_text)
    addiu $a1, $a1, %lo(script_trace_text)
    jal TextHexDigit
     addu $a0, $s1, $zero
    j .L800BEDA0
     nop
.L800BED58:
    lui $a1, %hi(script_trace_text)
    addiu $a1, $a1, %lo(script_trace_text)
    jal TextHexByte
     addu $a0, $s1, $zero
    j .L800BEDA0
     nop
.L800BED70:
    lui $a1, %hi(script_trace_text)
    addiu $a1, $a1, %lo(script_trace_text)
    jal TextHexWord
     addu $a0, $s1, $zero
    j .L800BEDA0
     nop
.L800BED88:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0270)
    addiu $a1, $a1, %lo(D_800A0270)
    jal TextCopyLine
     nop
.L800BEDA0:
    lui $s0, %hi(script_trace_line)
    addiu $s0, $s0, %lo(script_trace_line)
    lui $a1, %hi(script_trace_text)
    addiu $a1, $a1, %lo(script_trace_text)
    jal TextAppend
     addu $a0, $s0, $zero
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BEDD8
     ori $a0, $zero, 0x2
    jal DebugWindowPrint
     addu $a1, $s0, $zero
.L800BEDD8:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BEDF8
     nop
    jal ScriptTracePrint
     addu $a0, $s0, $zero
.L800BEDF8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
