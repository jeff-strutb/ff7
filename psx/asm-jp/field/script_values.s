# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BB7B4 ReadFieldArgumentByte
# WHAT IT DOES: Gives an argument of one byte: a number from the script or a variable.
# HOW: Finds the argument's bank, then reads the byte there. A bank that does not exist stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
.section .text.ReadFieldArgumentByte, "ax", @progbits
.globl ReadFieldArgumentByte
ReadFieldArgumentByte:
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800BB950
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0158)
    addiu $at, $at, %lo(D_800A0158)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BB7E8:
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
    j .L800BB950
     srl $v1, $v0, 4
.L800BB824:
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
    j .L800BB950
     andi $v1, $v0, 0xF
.L800BB860:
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
    j .L800BB950
     srl $v1, $v0, 4
.L800BB89C:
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
    j .L800BB950
     andi $v1, $v0, 0xF
.L800BB8D8:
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
    j .L800BB950
     srl $v1, $v0, 4
.L800BB914:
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
.L800BB950:
    andi $v1, $v1, 0xFF
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800BBBC4
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0170)
    addiu $at, $at, %lo(D_800A0170)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BB97C:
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
    j .L800BBBC8
     nop
.L800BB9BC:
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
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBA10:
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
    ori $v0, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBA68:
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
    ori $v0, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBAC0:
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
    ori $v0, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBB18:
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
    ori $v0, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBB70:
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
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BBBC8
     nop
.L800BBBC4:
    addu $v0, $zero, $zero
.L800BBBC8:
    jr $ra
     nop

# @table field 800A0158 D_800A0158
.section .rodata.D_800A0158, "a", @progbits
.globl D_800A0158
D_800A0158:
    .word .L800BB7E8
    .word .L800BB824
    .word .L800BB860
    .word .L800BB89C
    .word .L800BB8D8
    .word .L800BB914

# @table field 800A0170 D_800A0170
.section .rodata.D_800A0170, "a", @progbits
.globl D_800A0170
D_800A0170:
    .word .L800BB97C
    .word .L800BB9BC
    .word .L800BB9BC
    .word .L800BBA10
    .word .L800BBA10
    .word .L800BBB70
    .word .L800BBB70
    .word .L800BBB18
    .word .L800BBBC4
    .word .L800BBBC4
    .word .L800BBBC4
    .word .L800BBA68
    .word .L800BBA68
    .word .L800BBAC0
    .word .L800BBAC0
    .word .L800BBB18

# @routine field 800BBBD0 WriteFieldVariableByte
# WHAT IT DOES: Puts one byte into the variable an argument names.
# HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
.section .text.WriteFieldVariableByte, "ax", @progbits
.globl WriteFieldVariableByte
WriteFieldVariableByte:
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800BBD6C
     sll $v0, $a0, 2
    lui $at, %hi(D_800A01B0)
    addiu $at, $at, %lo(D_800A01B0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BBC04:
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
    j .L800BBD6C
     srl $v1, $v0, 4
.L800BBC40:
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
    j .L800BBD6C
     andi $v1, $v0, 0xF
.L800BBC7C:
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
    j .L800BBD6C
     srl $v1, $v0, 4
.L800BBCB8:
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
    j .L800BBD6C
     andi $v1, $v0, 0xF
.L800BBCF4:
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
    j .L800BBD6C
     srl $v1, $v0, 4
.L800BBD30:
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
.L800BBD6C:
    andi $v0, $v1, 0xFF
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800BBF9C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A01C8)
    addiu $at, $at, %lo(D_800A01C8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BBD9C:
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
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BBF9C
     nop
.L800BBDF0:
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
    ori $v0, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BBF9C
     nop
.L800BBE48:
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
    ori $v0, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BBF9C
     nop
.L800BBEA0:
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
    ori $v0, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BBF9C
     nop
.L800BBEF8:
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
    ori $v0, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BBF9C
     nop
.L800BBF50:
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
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
.L800BBF9C:
    jr $ra
     nop

# @table field 800A01B0 D_800A01B0
.section .rodata.D_800A01B0, "a", @progbits
.globl D_800A01B0
D_800A01B0:
    .word .L800BBC04
    .word .L800BBC40
    .word .L800BBC7C
    .word .L800BBCB8
    .word .L800BBCF4
    .word .L800BBD30

# @table field 800A01C8 D_800A01C8
.section .rodata.D_800A01C8, "a", @progbits
.globl D_800A01C8
D_800A01C8:
    .word .L800BBD9C
    .word .L800BBD9C
    .word .L800BBDF0
    .word .L800BBDF0
    .word .L800BBF50
    .word .L800BBF50
    .word .L800BBEF8
    .word .L800BBF9C
    .word .L800BBF9C
    .word .L800BBF9C
    .word .L800BBE48
    .word .L800BBE48
    .word .L800BBEA0
    .word .L800BBEA0
    .word .L800BBEF8

# @routine field 800BBFA4 ReadFieldArgumentWord
# WHAT IT DOES: Gives an argument of two bytes: a number from the script or a variable.
# HOW: Finds the argument's bank, then reads one or two bytes there, as the bank has it. One byte counts from 0 to 255.
#      A bank that does not exist stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
.section .text.ReadFieldArgumentWord, "ax", @progbits
.globl ReadFieldArgumentWord
ReadFieldArgumentWord:
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800BC140
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0208)
    addiu $at, $at, %lo(D_800A0208)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BBFD8:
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
    j .L800BC140
     srl $v1, $v0, 4
.L800BC014:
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
    j .L800BC140
     andi $v1, $v0, 0xF
.L800BC050:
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
    j .L800BC140
     srl $v1, $v0, 4
.L800BC08C:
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
    j .L800BC140
     andi $v1, $v0, 0xF
.L800BC0C8:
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
    j .L800BC140
     srl $v1, $v0, 4
.L800BC104:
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
.L800BC140:
    andi $v1, $v1, 0xFF
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800BC62C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0220)
    addiu $at, $at, %lo(D_800A0220)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BC16C:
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
    lbu $v0, 0x1($v1)
    lbu $v1, 0x0($v1)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC1B0:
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
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC204:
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
    lbu $v1, 0x0($v0)
    nop
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC268:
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
    ori $v0, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC2C0:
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
    lbu $v1, 0x0($v0)
    nop
    ori $v1, $v1, 0x100
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC328:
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
    ori $v0, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC380:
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
    lbu $v1, 0x0($v0)
    nop
    ori $v1, $v1, 0x200
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC3E8:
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
    ori $v0, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC440:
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
    lbu $v1, 0x0($v0)
    nop
    ori $v1, $v1, 0x300
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC4A8:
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
    ori $v0, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC500:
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
    lbu $v1, 0x0($v0)
    nop
    ori $v1, $v1, 0x400
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    j .L800BC61C
     sll $v0, $v0, 8
.L800BC568:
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
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    j .L800BC630
     nop
.L800BC5BC:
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
    lbu $v1, 0x0($v0)
    nop
    lui $at, %hi(D_80075C89)
    addiu $at, $at, %lo(D_80075C89)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 8
.L800BC61C:
    or $v0, $v1, $v0
    sll $v0, $v0, 16
    j .L800BC630
     sra $v0, $v0, 16
.L800BC62C:
    addu $v0, $zero, $zero
.L800BC630:
    jr $ra
     nop

# @table field 800A0208 D_800A0208
.section .rodata.D_800A0208, "a", @progbits
.globl D_800A0208
D_800A0208:
    .word .L800BBFD8
    .word .L800BC014
    .word .L800BC050
    .word .L800BC08C
    .word .L800BC0C8
    .word .L800BC104

# @table field 800A0220 D_800A0220
.section .rodata.D_800A0220, "a", @progbits
.globl D_800A0220
D_800A0220:
    .word .L800BC16C
    .word .L800BC1B0
    .word .L800BC204
    .word .L800BC268
    .word .L800BC2C0
    .word .L800BC568
    .word .L800BC5BC
    .word .L800BC500
    .word .L800BC62C
    .word .L800BC62C
    .word .L800BC62C
    .word .L800BC328
    .word .L800BC380
    .word .L800BC3E8
    .word .L800BC440
    .word .L800BC4A8

# @routine field 800BC638 WriteFieldVariableWord
# WHAT IT DOES: Puts a number into the variable an argument names, one byte of it or both as the bank has it.
# HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
# Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
.section .text.WriteFieldVariableWord, "ax", @progbits
.globl WriteFieldVariableWord
WriteFieldVariableWord:
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800BC7D4
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0260)
    addiu $at, $at, %lo(D_800A0260)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BC66C:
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
    j .L800BC7D4
     srl $v1, $v0, 4
.L800BC6A8:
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
    j .L800BC7D4
     andi $v1, $v0, 0xF
.L800BC6E4:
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
    j .L800BC7D4
     srl $v1, $v0, 4
.L800BC720:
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
    j .L800BC7D4
     andi $v1, $v0, 0xF
.L800BC75C:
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
    j .L800BC7D4
     srl $v1, $v0, 4
.L800BC798:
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
.L800BC7D4:
    andi $v0, $v1, 0xFF
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800BCBDC
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0278)
    addiu $at, $at, %lo(D_800A0278)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BC804:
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
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BC858:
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
    j .L800BCB04
     srl $v1, $a2, 8
.L800BC898:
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
    ori $v0, $v0, 0x100
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BC8F0:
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
    srl $v1, $a2, 8
    j .L800BCB04
     ori $v0, $v0, 0x100
.L800BC934:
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
    ori $v0, $v0, 0x200
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BC98C:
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
    srl $v1, $a2, 8
    j .L800BCB04
     ori $v0, $v0, 0x200
.L800BC9D0:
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
    ori $v0, $v0, 0x300
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BCA28:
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
    srl $v1, $a2, 8
    j .L800BCB04
     ori $v0, $v0, 0x300
.L800BCA6C:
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
    ori $v0, $v0, 0x400
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BCAC4:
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
    srl $v1, $a2, 8
    ori $v0, $v0, 0x400
.L800BCB04:
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800BCBDC
     nop
.L800BCB2C:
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
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    j .L800BCBDC
     nop
.L800BCB80:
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
    srl $v1, $a2, 8
    lui $at, %hi(tempVars)
    addiu $at, $at, %lo(tempVars)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    lui $at, %hi(D_80075C89)
    addiu $at, $at, %lo(D_80075C89)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800BCBDC:
    jr $ra
     nop

# @table field 800A0260 D_800A0260
.section .rodata.D_800A0260, "a", @progbits
.globl D_800A0260
D_800A0260:
    .word .L800BC66C
    .word .L800BC6A8
    .word .L800BC6E4
    .word .L800BC720
    .word .L800BC75C
    .word .L800BC798

# @table field 800A0278 D_800A0278
.section .rodata.D_800A0278, "a", @progbits
.globl D_800A0278
D_800A0278:
    .word .L800BC804
    .word .L800BC858
    .word .L800BC898
    .word .L800BC8F0
    .word .L800BCB2C
    .word .L800BCB80
    .word .L800BCAC4
    .word .L800BCBDC
    .word .L800BCBDC
    .word .L800BCBDC
    .word .L800BC934
    .word .L800BC98C
    .word .L800BC9D0
    .word .L800BCA28
    .word .L800BCA6C
