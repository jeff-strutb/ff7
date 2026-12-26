# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BEE10 ReadFieldArgumentByte
# WHAT IT DOES: Gives an argument of one byte: a number from the script or a variable.
# HOW: Finds the argument's bank, then reads the byte there. A bank that does not exist stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
.section .text.ReadFieldArgumentByte, "ax", @progbits
.globl ReadFieldArgumentByte
ReadFieldArgumentByte:
    addiu $sp, $sp, -0x18
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L800BEFB8
     sw $s0, 0x10($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_800A033C)
    addiu $at, $at, %lo(D_800A033C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BEE50:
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
    lbu $v0, 0x1($v0)
    j .L800BEFB8
     srl $v1, $v0, 4
.L800BEE8C:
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
    lbu $v0, 0x1($v0)
    j .L800BEFB8
     andi $v1, $v0, 0xF
.L800BEEC8:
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
    j .L800BEFB8
     srl $v1, $v0, 4
.L800BEF04:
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
    j .L800BEFB8
     andi $v1, $v0, 0xF
.L800BEF40:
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
    lbu $v0, 0x3($v0)
    j .L800BEFB8
     srl $v1, $v0, 4
.L800BEF7C:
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
    lbu $v0, 0x3($v0)
    nop
    andi $v1, $v0, 0xF
.L800BEFB8:
    andi $a0, $v1, 0xFF
    sltiu $v0, $a0, 0x10
    beq $v0, $zero, .L800BF35C
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0354)
    addiu $at, $at, %lo(D_800A0354)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BEFE4:
    sll $a0, $a1, 16
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sra $a0, $a0, 16
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lbu $s0, 0x0($v1)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0300)
    addiu $a0, $a0, %lo(D_800A0300)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF040:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF0C0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x100
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF144:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x200
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF1C8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x300
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF24C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x400
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800BF34C
     addu $a1, $s0, $zero
.L800BF2D0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    beq $v0, $zero, .L800BF398
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0318)
    addiu $a0, $a0, %lo(D_800A0318)
    addu $a1, $s0, $zero
.L800BF34C:
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    j .L800BF398
     addu $v0, $s0, $zero
.L800BF35C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF384
     andi $a1, $v1, 0xFF
    lui $a0, %hi(D_800A0320)
    addiu $a0, $a0, %lo(D_800A0320)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800BF384:
    lui $a0, %hi(D_800A032C)
    addiu $a0, $a0, %lo(D_800A032C)
    jal ScriptErrorShow
     nop
    addu $v0, $zero, $zero
.L800BF398:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A033C D_800A033C
.section .rodata.D_800A033C, "a", @progbits
.globl D_800A033C
D_800A033C:
    .word .L800BEE50
    .word .L800BEE8C
    .word .L800BEEC8
    .word .L800BEF04
    .word .L800BEF40
    .word .L800BEF7C

# @table field 800A0354 D_800A0354
.section .rodata.D_800A0354, "a", @progbits
.globl D_800A0354
D_800A0354:
    .word .L800BEFE4
    .word .L800BF040
    .word .L800BF040
    .word .L800BF0C0
    .word .L800BF0C0
    .word .L800BF2D0
    .word .L800BF2D0
    .word .L800BF24C
    .word .L800BF35C
    .word .L800BF35C
    .word .L800BF35C
    .word .L800BF144
    .word .L800BF144
    .word .L800BF1C8
    .word .L800BF1C8
    .word .L800BF24C

# @routine field 800BF3AC WriteFieldVariableByte
# WHAT IT DOES: Puts one byte into the variable an argument names.
# HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
.section .text.WriteFieldVariableByte, "ax", @progbits
.globl WriteFieldVariableByte
WriteFieldVariableByte:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800BF558
     sw $ra, 0x14($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_800A03BC)
    addiu $at, $at, %lo(D_800A03BC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BF3F0:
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
    lbu $v0, 0x1($v0)
    j .L800BF558
     srl $v1, $v0, 4
.L800BF42C:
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
    lbu $v0, 0x1($v0)
    j .L800BF558
     andi $v1, $v0, 0xF
.L800BF468:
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
    j .L800BF558
     srl $v1, $v0, 4
.L800BF4A4:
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
    j .L800BF558
     andi $v1, $v0, 0xF
.L800BF4E0:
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
    lbu $v0, 0x3($v0)
    j .L800BF558
     srl $v1, $v0, 4
.L800BF51C:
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
    lbu $v0, 0x3($v0)
    nop
    andi $v1, $v0, 0xF
.L800BF558:
    andi $v0, $v1, 0xFF
    addiu $a0, $v0, -0x1
    sltiu $v0, $a0, 0xF
    beq $v0, $zero, .L800BF8BC
     sll $v0, $a0, 2
    lui $at, %hi(D_800A03D4)
    addiu $at, $at, %lo(D_800A03D4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BF588:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    nop
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800BF8AC
     andi $a1, $s0, 0xFF
.L800BF60C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800BF8AC
     andi $a1, $s0, 0xFF
.L800BF694:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800BF8AC
     andi $a1, $s0, 0xFF
.L800BF71C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800BF8AC
     andi $a1, $s0, 0xFF
.L800BF7A4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800BF8AC
     andi $a1, $s0, 0xFF
.L800BF82C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    nop
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8F4
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A03A4)
    addiu $a0, $a0, %lo(D_800A03A4)
    andi $a1, $s0, 0xFF
.L800BF8AC:
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    j .L800BF8F4
     nop
.L800BF8BC:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BF8E4
     andi $a1, $v1, 0xFF
    lui $a0, %hi(D_800A03AC)
    addiu $a0, $a0, %lo(D_800A03AC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800BF8E4:
    lui $a0, %hi(D_800A032C)
    addiu $a0, $a0, %lo(D_800A032C)
    jal ScriptErrorShow
     nop
.L800BF8F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A03BC D_800A03BC
.section .rodata.D_800A03BC, "a", @progbits
.globl D_800A03BC
D_800A03BC:
    .word .L800BF3F0
    .word .L800BF42C
    .word .L800BF468
    .word .L800BF4A4
    .word .L800BF4E0
    .word .L800BF51C

# @table field 800A03D4 D_800A03D4
.section .rodata.D_800A03D4, "a", @progbits
.globl D_800A03D4
D_800A03D4:
    .word .L800BF588
    .word .L800BF588
    .word .L800BF60C
    .word .L800BF60C
    .word .L800BF82C
    .word .L800BF82C
    .word .L800BF7A4
    .word .L800BF8BC
    .word .L800BF8BC
    .word .L800BF8BC
    .word .L800BF694
    .word .L800BF694
    .word .L800BF71C
    .word .L800BF71C
    .word .L800BF7A4

# @routine field 800BF908 ReadFieldArgumentWord
# WHAT IT DOES: Gives an argument of two bytes: a number from the script or a variable.
# HOW: Finds the argument's bank, then reads one or two bytes there, as the bank has it. One byte counts from 0 to 255.
#      A bank that does not exist stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
.section .text.ReadFieldArgumentWord, "ax", @progbits
.globl ReadFieldArgumentWord
ReadFieldArgumentWord:
    addiu $sp, $sp, -0x18
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L800BFAB0
     sw $s0, 0x10($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_800A0414)
    addiu $at, $at, %lo(D_800A0414)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BF948:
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
    lbu $v0, 0x1($v0)
    j .L800BFAB0
     srl $v1, $v0, 4
.L800BF984:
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
    lbu $v0, 0x1($v0)
    j .L800BFAB0
     andi $v1, $v0, 0xF
.L800BF9C0:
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
    j .L800BFAB0
     srl $v1, $v0, 4
.L800BF9FC:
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
    j .L800BFAB0
     andi $v1, $v0, 0xF
.L800BFA38:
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
    lbu $v0, 0x3($v0)
    j .L800BFAB0
     srl $v1, $v0, 4
.L800BFA74:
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
    lbu $v0, 0x3($v0)
    nop
    andi $v1, $v0, 0xF
.L800BFAB0:
    andi $a0, $v1, 0xFF
    sltiu $v0, $a0, 0x10
    beq $v0, $zero, .L800C01F8
     sll $v0, $a0, 2
    lui $at, %hi(D_800A042C)
    addiu $at, $at, %lo(D_800A042C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BFADC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
    lbu $s0, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0300)
    addiu $a0, $a0, %lo(D_800A0300)
    j .L800C01E0
     sll $a1, $s0, 16
.L800BFB40:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C0140
     addu $a1, $s0, $zero
.L800BFBC0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    sll $v1, $v1, 8
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C01E0
     sll $a1, $s0, 16
.L800BFC54:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x100
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C0140
     addu $a1, $s0, $zero
.L800BFCD8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x100
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C01E0
     sll $a1, $s0, 16
.L800BFD70:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x200
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C0140
     addu $a1, $s0, $zero
.L800BFDF4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x200
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C01E0
     sll $a1, $s0, 16
.L800BFE8C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x300
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C0140
     addu $a1, $s0, $zero
.L800BFF10:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x300
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C01E0
     sll $a1, $s0, 16
.L800BFFA8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x400
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C0140
     addu $a1, $s0, $zero
.L800C002C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x400
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    sll $v1, $v1, 8
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0310)
    addiu $a0, $a0, %lo(D_800A0310)
    j .L800C01E0
     sll $a1, $s0, 16
.L800C00C4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    beq $v0, $zero, .L800C0234
     addu $v0, $s0, $zero
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0318)
    addiu $a0, $a0, %lo(D_800A0318)
    addu $a1, $s0, $zero
.L800C0140:
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    j .L800C0234
     addu $v0, $s0, $zero
.L800C0150:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    lui $at, %hi(D_80075E25)
    addiu $at, $at, %lo(D_80075E25)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    sll $v1, $v1, 8
    beq $v0, $zero, .L800C01EC
     or $s0, $s0, $v1
    lui $a0, %hi(D_800A0308)
    addiu $a0, $a0, %lo(D_800A0308)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A0318)
    addiu $a0, $a0, %lo(D_800A0318)
    sll $a1, $s0, 16
.L800C01E0:
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800C01EC:
    sll $v0, $s0, 16
    j .L800C0234
     sra $v0, $v0, 16
.L800C01F8:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0220
     andi $a1, $v1, 0xFF
    lui $a0, %hi(D_800A0320)
    addiu $a0, $a0, %lo(D_800A0320)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C0220:
    lui $a0, %hi(D_800A032C)
    addiu $a0, $a0, %lo(D_800A032C)
    jal ScriptErrorShow
     nop
    addu $v0, $zero, $zero
.L800C0234:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A0414 D_800A0414
.section .rodata.D_800A0414, "a", @progbits
.globl D_800A0414
D_800A0414:
    .word .L800BF948
    .word .L800BF984
    .word .L800BF9C0
    .word .L800BF9FC
    .word .L800BFA38
    .word .L800BFA74

# @table field 800A042C D_800A042C
.section .rodata.D_800A042C, "a", @progbits
.globl D_800A042C
D_800A042C:
    .word .L800BFADC
    .word .L800BFB40
    .word .L800BFBC0
    .word .L800BFC54
    .word .L800BFCD8
    .word .L800C00C4
    .word .L800C0150
    .word .L800C002C
    .word .L800C01F8
    .word .L800C01F8
    .word .L800C01F8
    .word .L800BFD70
    .word .L800BFDF4
    .word .L800BFE8C
    .word .L800BFF10
    .word .L800BFFA8

# @routine field 800C0248 WriteFieldVariableWord
# WHAT IT DOES: Puts a number into the variable an argument names, one byte of it or both as the bank has it.
# HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
.section .text.WriteFieldVariableWord, "ax", @progbits
.globl WriteFieldVariableWord
WriteFieldVariableWord:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800C03F4
     sw $ra, 0x14($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_800A046C)
    addiu $at, $at, %lo(D_800A046C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C028C:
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
    lbu $v0, 0x1($v0)
    j .L800C03F4
     srl $v1, $v0, 4
.L800C02C8:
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
    lbu $v0, 0x1($v0)
    j .L800C03F4
     andi $v1, $v0, 0xF
.L800C0304:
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
    j .L800C03F4
     srl $v1, $v0, 4
.L800C0340:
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
    j .L800C03F4
     andi $v1, $v0, 0xF
.L800C037C:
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
    lbu $v0, 0x3($v0)
    j .L800C03F4
     srl $v1, $v0, 4
.L800C03B8:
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
    lbu $v0, 0x3($v0)
    nop
    andi $v1, $v0, 0xF
.L800C03F4:
    andi $v0, $v1, 0xFF
    addiu $a0, $v0, -0x1
    sltiu $v0, $a0, 0xF
    beq $v0, $zero, .L800C0B08
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0484)
    addiu $at, $at, %lo(D_800A0484)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C0424:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    nop
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0A50
     sll $a1, $s0, 16
.L800C04A8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $v1, $s0, 16
    lbu $a1, 0x0($v0)
    srl $v0, $v1, 24
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $v1, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0AF8
     addu $a1, $s0, $zero
.L800C0540:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0A50
     sll $a1, $s0, 16
.L800C05C8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $a0, $s0, 16
    lbu $v0, 0x0($v0)
    srl $v1, $a0, 24
    ori $a1, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $a0, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0AF8
     addu $a1, $s0, $zero
.L800C0664:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0A50
     sll $a1, $s0, 16
.L800C06EC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $a0, $s0, 16
    lbu $v0, 0x0($v0)
    srl $v1, $a0, 24
    ori $a1, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $a0, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0AF8
     addu $a1, $s0, $zero
.L800C0788:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0A50
     sll $a1, $s0, 16
.L800C0810:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $a0, $s0, 16
    lbu $v0, 0x0($v0)
    srl $v1, $a0, 24
    ori $a1, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $a0, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0AF8
     addu $a1, $s0, $zero
.L800C08AC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    ori $a1, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0A50
     sll $a1, $s0, 16
.L800C0934:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $a0, $s0, 16
    lbu $v0, 0x0($v0)
    srl $v1, $a0, 24
    ori $a1, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $a0, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A039C)
    addiu $a0, $a0, %lo(D_800A039C)
    j .L800C0AF8
     addu $a1, $s0, $zero
.L800C09D0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $a1, 0x0($v0)
    nop
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     nop
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A03A4)
    addiu $a0, $a0, %lo(D_800A03A4)
    sll $a1, $s0, 16
.L800C0A50:
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    j .L800C0B40
     nop
.L800C0A64:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    sll $v1, $a1, 16
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sra $v1, $v1, 16
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $v1, $s0, 16
    lbu $a1, 0x0($v0)
    srl $v0, $v1, 24
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a1
    sb $s0, 0x0($at)
    lui $at, %hi(D_80075E25)
    addiu $at, $at, %lo(D_80075E25)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B40
     sra $s0, $v1, 16
    lui $a0, %hi(D_800A0394)
    addiu $a0, $a0, %lo(D_800A0394)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $a0, %hi(D_800A03A4)
    addiu $a0, $a0, %lo(D_800A03A4)
    addu $a1, $s0, $zero
.L800C0AF8:
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    j .L800C0B40
     nop
.L800C0B08:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0B30
     andi $a1, $v1, 0xFF
    lui $a0, %hi(D_800A03AC)
    addiu $a0, $a0, %lo(D_800A03AC)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C0B30:
    lui $a0, %hi(D_800A032C)
    addiu $a0, $a0, %lo(D_800A032C)
    jal ScriptErrorShow
     nop
.L800C0B40:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table field 800A046C D_800A046C
.section .rodata.D_800A046C, "a", @progbits
.globl D_800A046C
D_800A046C:
    .word .L800C028C
    .word .L800C02C8
    .word .L800C0304
    .word .L800C0340
    .word .L800C037C
    .word .L800C03B8

# @table field 800A0484 D_800A0484
.section .rodata.D_800A0484, "a", @progbits
.globl D_800A0484
D_800A0484:
    .word .L800C0424
    .word .L800C04A8
    .word .L800C0540
    .word .L800C05C8
    .word .L800C09D0
    .word .L800C0A64
    .word .L800C0934
    .word .L800C0B08
    .word .L800C0B08
    .word .L800C0B08
    .word .L800C0664
    .word .L800C06EC
    .word .L800C0788
    .word .L800C0810
    .word .L800C08AC
