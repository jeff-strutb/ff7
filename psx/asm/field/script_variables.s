# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C0B54 OpcodeBad
# WHAT IT DOES: Stands for every opcode that does not exist: stops the scripts with a message.
# HOW: With the trace on it shows the opcode's number, the eight bytes behind it, and makes window 3 red instead.
#      In the Japanese release there is no message; the entity only stands still.
# Entry: nothing. Exit: the turn is over; the script does not move on.
.section .text.OpcodeBad, "ax", @progbits
.globl OpcodeBad
OpcodeBad:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0BC0
     sw $s0, 0x10($sp)
    lui $a0, %hi(currentOpcode)
    lbu $a0, %lo(currentOpcode)($a0)
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    jal TextHexByte
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A04C0)
    addiu $a1, $a1, %lo(D_800A04C0)
    jal TextAppend
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x7F
    addu $a2, $zero, $zero
    jal DebugWindowColor
     addu $a3, $zero, $zero
    j .L800C0BD4
     ori $v0, $zero, 0x1
.L800C0BC0:
    lui $a0, %hi(D_800A04C4)
    addiu $a0, $a0, %lo(D_800A04C4)
    jal ScriptErrorShow
     nop
    ori $v0, $zero, 0x1
.L800C0BD4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C0BE8 NoOperationOpcode
# WHAT IT DOES: Opcode 5F: does nothing for one turn.
# HOW: Moves the script's place on by one byte.
# Entry: nothing. Exit: the turn is over.
.section .text.NoOperationOpcode, "ax", @progbits
.globl NoOperationOpcode
NoOperationOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    jr $ra
     ori $v0, $zero, 0x1

# @routine field 800C0C18 WaitFramesOpcode
# WHAT IT DOES: Opcode 24, wait: lets the entity rest for a number of frames.
# HOW: The first time it takes the count from the script. Then it counts down, one each turn, and goes on at 1.
# Entry: nothing. Exit: the turn is over until the wait ends.
.section .text.WaitFramesOpcode, "ax", @progbits
.globl WaitFramesOpcode
WaitFramesOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0C48
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A04D4)
    addiu $a0, $a0, %lo(D_800A04D4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C0C48:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $s0, %hi(entityWait)
    addiu $s0, $s0, %lo(entityWait)
    sll $v0, $v0, 1
    addu $a2, $v0, $s0
    lhu $a1, 0x0($a2)
    nop
    bne $a1, $zero, .L800C0D10
     nop
    lui $s1, %hi(scriptPlace)
    addiu $s1, $s1, %lo(scriptPlace)
    addu $a1, $v0, $s1
    lhu $v0, 0x0($a1)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v0, $v1, $v0
    lbu $a0, 0x1($v0)
    nop
    sh $a0, 0x0($a2)
    lhu $v0, 0x0($a1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x2($v1)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800C0CDC
     sh $a0, 0x0($a2)
    lui $a0, %hi(D_800A04DC)
    addiu $a0, $a0, %lo(D_800A04DC)
    lhu $a1, 0x0($a2)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800C0CDC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $a0, $v0, 1
    addu $v0, $a0, $s0
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800C0DC8
     ori $v0, $zero, 0x1
    addu $a0, $a0, $s1
    lhu $v1, 0x0($a0)
    j .L800C0DC4
     addiu $v1, $v1, 0x3
.L800C0D10:
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800C0D7C
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0D44
     ori $a1, $zero, 0x1
    lui $a0, %hi(D_800A04E8)
    addiu $a0, $a0, %lo(D_800A04E8)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800C0D44:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v0, $v1, $s0
    sh $zero, 0x0($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    j .L800C0DC8
     sh $a0, 0x0($v1)
.L800C0D7C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0DA4
     nop
    lui $a0, %hi(D_800A04F4)
    addiu $a0, $a0, %lo(D_800A04F4)
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800C0DA4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    addiu $v1, $v1, -0x1
.L800C0DC4:
    sh $v1, 0x0($a0)
.L800C0DC8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C0DE0 SetByteOpcode
# WHAT IT DOES: Opcode 80, set: gives a variable a value of one byte.
# HOW: The second argument goes to the variable the first one names.
# Entry: nothing. Exit: goes on.
.section .text.SetByteOpcode, "ax", @progbits
.globl SetByteOpcode
SetByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0E08
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A04FC)
    addiu $a0, $a0, %lo(D_800A04FC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C0E08:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C0E5C SetWordOpcode
# WHAT IT DOES: Opcode 81, set2: gives a variable a value of two bytes.
# HOW: The second argument goes to the variable the first one names.
# Entry: nothing. Exit: goes on.
.section .text.SetWordOpcode, "ax", @progbits
.globl SetWordOpcode
SetWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0E84
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0500)
    addiu $a0, $a0, %lo(D_800A0500)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800C0E84:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    jal WriteFieldVariableWord
     sra $a2, $v0, 16
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C0EDC GetLowByteOpcode
# WHAT IT DOES: Opcode 9A, lbyte: gives a variable the low byte of a value.
# HOW: Reads one byte of the second argument and stores it where the first one names.
# Entry: nothing. Exit: goes on.
.section .text.GetLowByteOpcode, "ax", @progbits
.globl GetLowByteOpcode
GetLowByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0F04
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0508)
    addiu $a0, $a0, %lo(D_800A0508)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C0F04:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C0F58 GetHighByteOpcode
# WHAT IT DOES: Opcode 9B, hbyte: gives a variable the high byte of a value.
# HOW: Reads two bytes of the second argument and stores the upper one where the first names.
# Entry: nothing. Exit: goes on.
.section .text.GetHighByteOpcode, "ax", @progbits
.globl GetHighByteOpcode
GetHighByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C0F80
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0510)
    addiu $a0, $a0, %lo(D_800A0510)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800C0F80:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    srl $v0, $v0, 8
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $v0, 0xFF
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C0FD8 JoinBytesOpcode
# WHAT IT DOES: Opcode 9C, 2byte: puts two values of one byte together to one of two bytes.
# HOW: The second argument is the low byte, the third the high one; the first names the variable.
# Entry: nothing. Exit: goes on.
.section .text.JoinBytesOpcode, "ax", @progbits
.globl JoinBytesOpcode
JoinBytesOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1004
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0518)
    addiu $a0, $a0, %lo(D_800A0518)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C1004:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentByte
     andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $s0, $s0, $v0
    sll $s0, $s0, 16
    jal WriteFieldVariableWord
     sra $a2, $s0, 16
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C107C SetArrayByteOpcode
# WHAT IT DOES: Opcode 9D, setx: gives a variable a value; which variable is worked out.
# HOW: The place is the byte in the script plus an argument, counted from where the first bank begins. It is held at
#      the last variable there is. The bank must be one of those for single bytes; others are ignored.
# Entry: nothing. Exit: goes on.
.section .text.SetArrayByteOpcode, "ax", @progbits
.globl SetArrayByteOpcode
SetArrayByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C10AC
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0520)
    addiu $a0, $a0, %lo(D_800A0520)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800C10AC:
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
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $s0, 0x1($v0)
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     srl $s0, $s0, 4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    ori $a0, $zero, 0x4
    addu $v1, $v1, $a1
    lbu $v1, 0x3($v1)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentByte
     addu $s1, $v1, $v0
    addu $v1, $v0, $zero
    addiu $s0, $s0, -0x1
    sltiu $v0, $s0, 0xF
    beq $v0, $zero, .L800C11D4
     sll $v0, $s0, 2
    lui $at, %hi(D_800A052C)
    addiu $at, $at, %lo(D_800A052C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C115C:
    addiu $s1, $s1, 0x100
.L800C1160:
    addiu $s1, $s1, 0x100
.L800C1164:
    addiu $s1, $s1, 0x100
.L800C1168:
    addiu $s1, $s1, 0x100
.L800C116C:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800C1188
     sll $v0, $s1, 16
    ori $s1, $zero, 0x4FF
    sll $v0, $s1, 16
.L800C1188:
    sra $v0, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800C11D4
     nop
.L800C11A4:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800C11C0
     sll $v0, $s1, 16
    ori $s1, $zero, 0xFF
    sll $v0, $s1, 16
.L800C11C0:
    sra $v0, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800C11D4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x7
    sh $a0, 0x0($v1)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table field 800A052C D_800A052C
.section .rodata.D_800A052C, "a", @progbits
.globl D_800A052C
D_800A052C:
    .word .L800C116C
    .word .L800C11D4
    .word .L800C1168
    .word .L800C11D4
    .word .L800C11A4
    .word .L800C11D4
    .word .L800C11D4
    .word .L800C11D4
    .word .L800C11D4
    .word .L800C11D4
    .word .L800C1164
    .word .L800C11D4
    .word .L800C1160
    .word .L800C11D4
    .word .L800C115C

# @routine field 800C1214 GetArrayByteOpcode
# WHAT IT DOES: Opcode 9E, getx: reads a variable; which one is worked out.
# HOW: Finds the variable as setx does and stores its byte where the last argument names. For a bank that does not
#      count, what it stores was never set.
# Entry: nothing. Exit: goes on.
.section .text.GetArrayByteOpcode, "ax", @progbits
.globl GetArrayByteOpcode
GetArrayByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1244
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0568)
    addiu $a0, $a0, %lo(D_800A0568)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800C1244:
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
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $s0, 0x1($v0)
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     srl $s0, $s0, 4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v1, $v1, $a0
    lbu $v1, 0x3($v1)
    addiu $s0, $s0, -0x1
    addu $v1, $v1, $v0
    sltiu $v0, $s0, 0xF
    beq $v0, $zero, .L800C1360
     sll $v0, $s0, 2
    lui $at, %hi(D_800A0574)
    addiu $at, $at, %lo(D_800A0574)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C12E8:
    addiu $v1, $v1, 0x100
.L800C12EC:
    addiu $v1, $v1, 0x100
.L800C12F0:
    addiu $v1, $v1, 0x100
.L800C12F4:
    addiu $v1, $v1, 0x100
.L800C12F8:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800C1310
     ori $a0, $zero, 0x4
    ori $v1, $zero, 0x4FF
.L800C1310:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
    j .L800C1368
     ori $a1, $zero, 0x5
.L800C1330:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800C134C
     sll $v0, $v1, 16
    ori $v1, $zero, 0xFF
    sll $v0, $v1, 16
.L800C134C:
    sra $v0, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
.L800C1360:
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x5
.L800C1368:
    jal WriteFieldVariableByte
     andi $a2, $s1, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x7
    sh $a0, 0x0($v1)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table field 800A0574 D_800A0574
.section .rodata.D_800A0574, "a", @progbits
.globl D_800A0574
D_800A0574:
    .word .L800C12F8
    .word .L800C1360
    .word .L800C12F4
    .word .L800C1360
    .word .L800C1330
    .word .L800C1360
    .word .L800C1360
    .word .L800C1360
    .word .L800C1360
    .word .L800C1360
    .word .L800C12F0
    .word .L800C1360
    .word .L800C12EC
    .word .L800C1360
    .word .L800C12E8

# @routine field 800C13B0 FindArrayByteOpcode
# WHAT IT DOES: Opcode 9F, srchx: looks for a value in a row of variables and says in which one it stands.
# HOW: The row's two ends are found as setx finds its variable, and both count. The last argument gets the number of
#      the first variable with the value, counted as setx counts, or -1.
# Entry: nothing. Exit: goes on.
.section .text.FindArrayByteOpcode, "ax", @progbits
.globl FindArrayByteOpcode
FindArrayByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C13E4
     sw $s0, 0x20($sp)
    lui $a0, %hi(D_800A05B0)
    addiu $a0, $a0, %lo(D_800A05B0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C13E4:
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
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $s0, 0x1($v0)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentWord
     srl $s0, $s0, 4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    ori $a0, $zero, 0x3
    addu $v1, $v1, $a1
    lbu $v1, 0x4($v1)
    ori $a1, $zero, 0x7
    jal ReadFieldArgumentWord
     addu $s2, $v1, $v0
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    ori $a0, $zero, 0x4
    addu $v1, $v1, $a1
    lbu $v1, 0x4($v1)
    ori $a1, $zero, 0x9
    jal ReadFieldArgumentByte
     addu $s1, $v1, $v0
    addu $a1, $v0, $zero
    addiu $s0, $s0, -0x1
    sltiu $v0, $s0, 0xF
    beq $v0, $zero, .L800C161C
     sll $v0, $s0, 2
    lui $at, %hi(D_800A05BC)
    addiu $at, $at, %lo(D_800A05BC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C14D4:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800C14DC:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800C14E4:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800C14EC:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800C14F4:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800C150C
     sll $v0, $s1, 16
    ori $s2, $zero, 0x4FF
.L800C150C:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800C1520
     addu $a0, $s2, $zero
    ori $s1, $zero, 0x4FF
.L800C1520:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $s1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800C161C
     andi $a1, $a1, 0xFF
    sll $v0, $a0, 16
.L800C1540:
    sra $a2, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800C1580
     addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800C1540
     sll $v0, $a0, 16
    j .L800C1620
     ori $a0, $zero, 0x6
.L800C1580:
    ori $a0, $zero, 0x6
    j .L800C1628
     ori $a1, $zero, 0xA
.L800C158C:
    ori $a0, $zero, 0x6
    j .L800C1628
     ori $a1, $zero, 0xA
.L800C1598:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800C15B0
     sll $v0, $s1, 16
    ori $s2, $zero, 0xFF
.L800C15B0:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800C15C4
     addu $a0, $s2, $zero
    ori $s1, $zero, 0xFF
.L800C15C4:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $s1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800C161C
     andi $a1, $a1, 0xFF
    sll $v0, $a0, 16
.L800C15E4:
    sra $a2, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800C158C
     addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800C15E4
     sll $v0, $a0, 16
.L800C161C:
    ori $a0, $zero, 0x6
.L800C1620:
    ori $a1, $zero, 0xA
    addiu $a2, $zero, -0x1
.L800C1628:
    jal WriteFieldVariableWord
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xB
    sh $a0, 0x0($v1)
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table field 800A05BC D_800A05BC
.section .rodata.D_800A05BC, "a", @progbits
.globl D_800A05BC
D_800A05BC:
    .word .L800C14F4
    .word .L800C161C
    .word .L800C14EC
    .word .L800C161C
    .word .L800C1598
    .word .L800C161C
    .word .L800C161C
    .word .L800C161C
    .word .L800C161C
    .word .L800C161C
    .word .L800C14E4
    .word .L800C161C
    .word .L800C14DC
    .word .L800C161C
    .word .L800C14D4

# @routine field 800C1674 SetBitOpcode
# WHAT IT DOES: Opcode 82, biton: sets one bit of a variable.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.SetBitOpcode, "ax", @progbits
.globl SetBitOpcode
SetBitOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C16A0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A05F8)
    addiu $a0, $a0, %lo(D_800A05F8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C16A0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    or $s0, $s0, $v1
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $s0, 0xFF
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C1714 ClearBitOpcode
# WHAT IT DOES: Opcode 83, bitof: clears one bit of a variable.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.ClearBitOpcode, "ax", @progbits
.globl ClearBitOpcode
ClearBitOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C1740
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0600)
    addiu $a0, $a0, %lo(D_800A0600)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C1740:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    nor $v1, $zero, $v1
    and $s0, $s0, $v1
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $s0, 0xFF
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C17B8 ToggleBitOpcode
# WHAT IT DOES: Opcode 84, bitxr: turns one bit of a variable over.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.ToggleBitOpcode, "ax", @progbits
.globl ToggleBitOpcode
ToggleBitOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C17E4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0608)
    addiu $a0, $a0, %lo(D_800A0608)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800C17E4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $v0
    xor $s0, $s0, $v1
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $s0, 0xFF
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
