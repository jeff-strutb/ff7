# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BCBE4 OpcodeBad
# WHAT IT DOES: Stands for every opcode that does not exist: stops the scripts with a message.
# HOW: With the trace on it shows the opcode's number, the eight bytes behind it, and makes window 3 red instead.
#      In the Japanese release there is no message; the entity only stands still.
# Entry: nothing. Exit: the turn is over; the script does not move on.
.section .text.OpcodeBad, "ax", @progbits
.globl OpcodeBad
OpcodeBad:
    jr $ra
     ori $v0, $zero, 0x1

# @routine field 800BCBEC NoOperationOpcode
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

# @routine field 800BCC1C WaitFramesOpcode
# WHAT IT DOES: Opcode 24, wait: lets the entity rest for a number of frames.
# HOW: The first time it takes the count from the script. Then it counts down, one each turn, and goes on at 1.
# Entry: nothing. Exit: the turn is over until the wait ends.
.section .text.WaitFramesOpcode, "ax", @progbits
.globl WaitFramesOpcode
WaitFramesOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(entityWait)
    addiu $v1, $v1, %lo(entityWait)
    sll $a2, $v0, 1
    addu $a1, $a2, $v1
    lhu $v1, 0x0($a1)
    nop
    bne $v1, $zero, .L800BCCB4
     ori $v0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    addu $a2, $a2, $v0
    lhu $v0, 0x0($a2)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v0, $v1, $v0
    lbu $a0, 0x1($v0)
    nop
    sh $a0, 0x0($a1)
    lhu $v0, 0x0($a2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x2($v1)
    nop
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sh $a0, 0x0($a1)
    lhu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800BCCF0
     ori $v0, $zero, 0x1
    lhu $v1, 0x0($a2)
    nop
    addiu $v1, $v1, 0x3
    j .L800BCCF0
     sh $v1, 0x0($a2)
.L800BCCB4:
    beq $v1, $v0, .L800BCCD0
     nop
    lhu $v1, 0x0($a1)
    nop
    addiu $v1, $v1, -0x1
    j .L800BCCF0
     sh $v1, 0x0($a1)
.L800BCCD0:
    lui $a0, %hi(scriptPlace)
    addiu $a0, $a0, %lo(scriptPlace)
    addu $a0, $a2, $a0
    sh $zero, 0x0($a1)
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
.L800BCCF0:
    jr $ra
     nop

# @routine field 800BCCF8 SetByteOpcode
# WHAT IT DOES: Opcode 80, set: gives a variable a value of one byte.
# HOW: The second argument goes to the variable the first one names.
# Entry: nothing. Exit: goes on.
.section .text.SetByteOpcode, "ax", @progbits
.globl SetByteOpcode
SetByteOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800BCD54 SetWordOpcode
# WHAT IT DOES: Opcode 81, set2: gives a variable a value of two bytes.
# HOW: The second argument goes to the variable the first one names.
# Entry: nothing. Exit: goes on.
.section .text.SetWordOpcode, "ax", @progbits
.globl SetWordOpcode
SetWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800BCDB4 GetLowByteOpcode
# WHAT IT DOES: Opcode 9A, lbyte: gives a variable the low byte of a value.
# HOW: Reads one byte of the second argument and stores it where the first one names.
# Entry: nothing. Exit: goes on.
.section .text.GetLowByteOpcode, "ax", @progbits
.globl GetLowByteOpcode
GetLowByteOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800BCE10 GetHighByteOpcode
# WHAT IT DOES: Opcode 9B, hbyte: gives a variable the high byte of a value.
# HOW: Reads two bytes of the second argument and stores the upper one where the first names.
# Entry: nothing. Exit: goes on.
.section .text.GetHighByteOpcode, "ax", @progbits
.globl GetHighByteOpcode
GetHighByteOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800BCE70 JoinBytesOpcode
# WHAT IT DOES: Opcode 9C, 2byte: puts two values of one byte together to one of two bytes.
# HOW: The second argument is the low byte, the third the high one; the first names the variable.
# Entry: nothing. Exit: goes on.
.section .text.JoinBytesOpcode, "ax", @progbits
.globl JoinBytesOpcode
JoinBytesOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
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

# @routine field 800BCEF4 SetArrayByteOpcode
# WHAT IT DOES: Opcode 9D, setx: gives a variable a value; which variable is worked out.
# HOW: The place is the byte in the script plus an argument, counted from where the first bank begins. It is held at
#      the last variable there is. The bank must be one of those for single bytes; others are ignored.
# Entry: nothing. Exit: goes on.
.section .text.SetArrayByteOpcode, "ax", @progbits
.globl SetArrayByteOpcode
SetArrayByteOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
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
    beq $v0, $zero, .L800BD028
     sll $v0, $s0, 2
    lui $at, %hi(D_800A02B8)
    addiu $at, $at, %lo(D_800A02B8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BCFB0:
    addiu $s1, $s1, 0x100
.L800BCFB4:
    addiu $s1, $s1, 0x100
.L800BCFB8:
    addiu $s1, $s1, 0x100
.L800BCFBC:
    addiu $s1, $s1, 0x100
.L800BCFC0:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800BCFDC
     sll $v0, $s1, 16
    ori $s1, $zero, 0x4FF
    sll $v0, $s1, 16
.L800BCFDC:
    sra $v0, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800BD028
     nop
.L800BCFF8:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800BD014
     sll $v0, $s1, 16
    ori $s1, $zero, 0xFF
    sll $v0, $s1, 16
.L800BD014:
    sra $v0, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800BD028:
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

# @table field 800A02B8 D_800A02B8
.section .rodata.D_800A02B8, "a", @progbits
.globl D_800A02B8
D_800A02B8:
    .word .L800BCFC0
    .word .L800BD028
    .word .L800BCFBC
    .word .L800BD028
    .word .L800BCFF8
    .word .L800BD028
    .word .L800BD028
    .word .L800BD028
    .word .L800BD028
    .word .L800BD028
    .word .L800BCFB8
    .word .L800BD028
    .word .L800BCFB4
    .word .L800BD028
    .word .L800BCFB0

# @routine field 800BD068 GetArrayByteOpcode
# WHAT IT DOES: Opcode 9E, getx: reads a variable; which one is worked out.
# HOW: Finds the variable as setx does and stores its byte where the last argument names. For a bank that does not
#      count, what it stores was never set.
# Entry: nothing. Exit: goes on.
.section .text.GetArrayByteOpcode, "ax", @progbits
.globl GetArrayByteOpcode
GetArrayByteOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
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
    beq $v0, $zero, .L800BD190
     sll $v0, $s0, 2
    lui $at, %hi(D_800A02F8)
    addiu $at, $at, %lo(D_800A02F8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BD118:
    addiu $v1, $v1, 0x100
.L800BD11C:
    addiu $v1, $v1, 0x100
.L800BD120:
    addiu $v1, $v1, 0x100
.L800BD124:
    addiu $v1, $v1, 0x100
.L800BD128:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800BD140
     ori $a0, $zero, 0x4
    ori $v1, $zero, 0x4FF
.L800BD140:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
    j .L800BD198
     ori $a1, $zero, 0x5
.L800BD160:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800BD17C
     sll $v0, $v1, 16
    ori $v1, $zero, 0xFF
    sll $v0, $v1, 16
.L800BD17C:
    sra $v0, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
.L800BD190:
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x5
.L800BD198:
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

# @table field 800A02F8 D_800A02F8
.section .rodata.D_800A02F8, "a", @progbits
.globl D_800A02F8
D_800A02F8:
    .word .L800BD128
    .word .L800BD190
    .word .L800BD124
    .word .L800BD190
    .word .L800BD160
    .word .L800BD190
    .word .L800BD190
    .word .L800BD190
    .word .L800BD190
    .word .L800BD190
    .word .L800BD120
    .word .L800BD190
    .word .L800BD11C
    .word .L800BD190
    .word .L800BD118

# @routine field 800BD1E0 FindArrayByteOpcode
# WHAT IT DOES: Opcode 9F, srchx: looks for a value in a row of variables and says in which one it stands.
# HOW: The row's two ends are found as setx finds its variable, and both count. The last argument gets the number of
#      the first variable with the value, counted as setx counts, or -1.
# Entry: nothing. Exit: goes on.
.section .text.FindArrayByteOpcode, "ax", @progbits
.globl FindArrayByteOpcode
FindArrayByteOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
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
    beq $v0, $zero, .L800BD428
     sll $v0, $s0, 2
    lui $at, %hi(D_800A0338)
    addiu $at, $at, %lo(D_800A0338)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BD2E0:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800BD2E8:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800BD2F0:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800BD2F8:
    addiu $s2, $s2, 0x100
    addiu $s1, $s1, 0x100
.L800BD300:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800BD318
     sll $v0, $s1, 16
    ori $s2, $zero, 0x4FF
.L800BD318:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x500
    bne $v0, $zero, .L800BD32C
     addu $a0, $s2, $zero
    ori $s1, $zero, 0x4FF
.L800BD32C:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $s1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BD428
     andi $a1, $a1, 0xFF
    sll $v0, $a0, 16
.L800BD34C:
    sra $a2, $v0, 16
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BD38C
     addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800BD34C
     sll $v0, $a0, 16
    j .L800BD42C
     ori $a0, $zero, 0x6
.L800BD38C:
    ori $a0, $zero, 0x6
    j .L800BD434
     ori $a1, $zero, 0xA
.L800BD398:
    ori $a0, $zero, 0x6
    j .L800BD434
     ori $a1, $zero, 0xA
.L800BD3A4:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800BD3BC
     sll $v0, $s1, 16
    ori $s2, $zero, 0xFF
.L800BD3BC:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800BD3D0
     addu $a0, $s2, $zero
    ori $s1, $zero, 0xFF
.L800BD3D0:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $s1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800BD428
     andi $a1, $a1, 0xFF
    sll $v0, $a0, 16
.L800BD3F0:
    sra $a2, $v0, 16
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BD398
     addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800BD3F0
     sll $v0, $a0, 16
.L800BD428:
    ori $a0, $zero, 0x6
.L800BD42C:
    ori $a1, $zero, 0xA
    addiu $a2, $zero, -0x1
.L800BD434:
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

# @table field 800A0338 D_800A0338
.section .rodata.D_800A0338, "a", @progbits
.globl D_800A0338
D_800A0338:
    .word .L800BD300
    .word .L800BD428
    .word .L800BD2F8
    .word .L800BD428
    .word .L800BD3A4
    .word .L800BD428
    .word .L800BD428
    .word .L800BD428
    .word .L800BD428
    .word .L800BD428
    .word .L800BD2F0
    .word .L800BD428
    .word .L800BD2E8
    .word .L800BD428
    .word .L800BD2E0

# @routine field 800BD480 SetBitOpcode
# WHAT IT DOES: Opcode 82, biton: sets one bit of a variable.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.SetBitOpcode, "ax", @progbits
.globl SetBitOpcode
SetBitOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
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

# @routine field 800BD500 ClearBitOpcode
# WHAT IT DOES: Opcode 83, bitof: clears one bit of a variable.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.ClearBitOpcode, "ax", @progbits
.globl ClearBitOpcode
ClearBitOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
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

# @routine field 800BD584 ToggleBitOpcode
# WHAT IT DOES: Opcode 84, bitxr: turns one bit of a variable over.
# HOW: The second argument is the bit's number.
# Entry: nothing. Exit: goes on.
.section .text.ToggleBitOpcode, "ax", @progbits
.globl ToggleBitOpcode
ToggleBitOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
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
