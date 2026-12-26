# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CB7C0 AndByteOpcode
# WHAT IT DOES: Opcode 8F, and: keeps the bits of a variable that a value has too, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.AndByteOpcode, "ax", @progbits
.globl AndByteOpcode
AndByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB7EC
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0AF8)
    addiu $a0, $a0, %lo(D_800A0AF8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CB7EC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    and $s0, $s0, $v0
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

# @routine field 800CB858 AndWordOpcode
# WHAT IT DOES: Opcode 90, and2: keeps the bits of a variable that a value has too, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.AndWordOpcode, "ax", @progbits
.globl AndWordOpcode
AndWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB884
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0AFC)
    addiu $a0, $a0, %lo(D_800A0AFC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CB884:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    and $s0, $s0, $v0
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CB8F4 OrByteOpcode
# WHAT IT DOES: Opcode 91, or: sets the bits of a variable that a value has, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.OrByteOpcode, "ax", @progbits
.globl OrByteOpcode
OrByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB920
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B04)
    addiu $a0, $a0, %lo(D_800A0B04)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CB920:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    or $s0, $s0, $v0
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

# @routine field 800CB98C OrWordOpcode
# WHAT IT DOES: Opcode 92, or2: sets the bits of a variable that a value has, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.OrWordOpcode, "ax", @progbits
.globl OrWordOpcode
OrWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CB9B8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B08)
    addiu $a0, $a0, %lo(D_800A0B08)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CB9B8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBA28 ExclusiveOrByteOpcode
# WHAT IT DOES: Opcode 93, xor: turns the bits of a variable over that a value has, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.ExclusiveOrByteOpcode, "ax", @progbits
.globl ExclusiveOrByteOpcode
ExclusiveOrByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBA54
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B0C)
    addiu $a0, $a0, %lo(D_800A0B0C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBA54:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    xor $s0, $s0, $v0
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

# @routine field 800CBAC0 ExclusiveOrWordOpcode
# WHAT IT DOES: Opcode 94, xor2: turns the bits of a variable over that a value has, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.ExclusiveOrWordOpcode, "ax", @progbits
.globl ExclusiveOrWordOpcode
ExclusiveOrWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBAEC
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B10)
    addiu $a0, $a0, %lo(D_800A0B10)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBAEC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    xor $s0, $s0, $v0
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBB5C AddByteOpcode
# WHAT IT DOES: Opcode 85, plus: adds a value to a variable, one byte.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.AddByteOpcode, "ax", @progbits
.globl AddByteOpcode
AddByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBB88
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B18)
    addiu $a0, $a0, %lo(D_800A0B18)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBB88:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    addu $s0, $s0, $v0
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

# @routine field 800CBBF4 AddByteCappedOpcode
# WHAT IT DOES: Opcode 76, plus!: adds a value to a variable, one byte, and stops at a limit.
# HOW: The sum stays at 255 when it would go past it.
# Entry: nothing. Exit: goes on.
.section .text.AddByteCappedOpcode, "ax", @progbits
.globl AddByteCappedOpcode
AddByteCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBC20
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B20)
    addiu $a0, $a0, %lo(D_800A0B20)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBC20:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    addu $s0, $s0, $v0
    addu $a2, $s0, $zero
    slti $s0, $s0, 0x100
    bne $s0, $zero, .L800CBC5C
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0xFF
.L800CBC5C:
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $a2, 0xFF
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBCA4 AddWordOpcode
# WHAT IT DOES: Opcode 86, plus2: adds a value to a variable, two bytes with a sign.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.AddWordOpcode, "ax", @progbits
.globl AddWordOpcode
AddWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBCD0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B28)
    addiu $a0, $a0, %lo(D_800A0B28)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBCD0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    addu $s0, $s0, $v0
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBD40 AddWordCappedOpcode
# WHAT IT DOES: Opcode 77, pls2!: adds a value to a variable, two bytes with a sign, and stops at a limit.
# HOW: The sum stays at 32767 when it would go past it.
# Entry: nothing. Exit: goes on.
.section .text.AddWordCappedOpcode, "ax", @progbits
.globl AddWordCappedOpcode
AddWordCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBD6C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B30)
    addiu $a0, $a0, %lo(D_800A0B30)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBD6C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a2, $s0, $v0
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800CBDB0
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x7FFF
.L800CBDB0:
    ori $a1, $zero, 0x2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBDFC SubtractByteOpcode
# WHAT IT DOES: Opcode 87, minus: takes a value from a variable, one byte.
# HOW: What goes below the smallest number wraps round.
# Entry: nothing. Exit: goes on.
.section .text.SubtractByteOpcode, "ax", @progbits
.globl SubtractByteOpcode
SubtractByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBE28
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B38)
    addiu $a0, $a0, %lo(D_800A0B38)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBE28:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    subu $s0, $s0, $v0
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

# @routine field 800CBE94 SubtractByteCappedOpcode
# WHAT IT DOES: Opcode 78, mins!: takes a value from a variable, one byte, and stops at a limit.
# HOW: The result stays at 0 when it would go below it.
# Entry: nothing. Exit: goes on.
.section .text.SubtractByteCappedOpcode, "ax", @progbits
.globl SubtractByteCappedOpcode
SubtractByteCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBEC0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B40)
    addiu $a0, $a0, %lo(D_800A0B40)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBEC0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    subu $s0, $s0, $v0
    bgez $s0, .L800CBEF4
     addu $a2, $s0, $zero
    addu $a2, $zero, $zero
.L800CBEF4:
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $a2, 0xFF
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBF40 SubtractWordOpcode
# WHAT IT DOES: Opcode 88, mins2: takes a value from a variable, two bytes with a sign.
# HOW: What goes below the smallest number wraps round.
# Entry: nothing. Exit: goes on.
.section .text.SubtractWordOpcode, "ax", @progbits
.globl SubtractWordOpcode
SubtractWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CBF6C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B48)
    addiu $a0, $a0, %lo(D_800A0B48)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CBF6C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    subu $s0, $s0, $v0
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBFDC SubtractWordCappedOpcode
# WHAT IT DOES: Opcode 79, mns2!: takes a value from a variable, two bytes with a sign, and stops at a limit.
# HOW: The lowest number was meant to be the limit, but the test has it without its sign. So every result
#      from 32767 down becomes -32768.
# Entry: nothing. Exit: goes on.
.section .text.SubtractWordCappedOpcode, "ax", @progbits
.globl SubtractWordCappedOpcode
SubtractWordCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC008
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B50)
    addiu $a0, $a0, %lo(D_800A0B50)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC008:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $a2, $s0, $v0
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800CC04C
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x8000
.L800CC04C:
    ori $a1, $zero, 0x2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC098 MultiplyByteOpcode
# WHAT IT DOES: Opcode 89, mul: multiplies a variable by a value, one byte.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyByteOpcode, "ax", @progbits
.globl MultiplyByteOpcode
MultiplyByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC0C4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B58)
    addiu $a0, $a0, %lo(D_800A0B58)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC0C4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    mult $s0, $v0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    mflo $a2
    jal WriteFieldVariableByte
     andi $a2, $a2, 0xFF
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

# @routine field 800CC134 MultiplyWordOpcode
# WHAT IT DOES: Opcode 8A, mul2: multiplies a variable by a value, two bytes with a sign.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyWordOpcode, "ax", @progbits
.globl MultiplyWordOpcode
MultiplyWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC160
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B5C)
    addiu $a0, $a0, %lo(D_800A0B5C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC160:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    mult $s0, $v0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    mflo $a2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC1D4 DivideByteOpcode
# WHAT IT DOES: Opcode 8B, div: divides a variable by a value, one byte.
# HOW: The remainder is dropped.
# Entry: nothing. Exit: goes on.
.section .text.DivideByteOpcode, "ax", @progbits
.globl DivideByteOpcode
DivideByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC200
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B64)
    addiu $a0, $a0, %lo(D_800A0B64)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC200:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    divu $zero, $s0, $v0
    bne $v0, $zero, .L800CC234
     nop
    break 7
.L800CC234:
    mflo $s0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     addu $a2, $s0, $zero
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

# @routine field 800CC284 DivideWordOpcode
# WHAT IT DOES: Opcode 8C, div2: divides a variable by a value, two bytes with a sign.
# HOW: The remainder is dropped.
# Entry: nothing. Exit: goes on.
.section .text.DivideWordOpcode, "ax", @progbits
.globl DivideWordOpcode
DivideWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC2B0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B68)
    addiu $a0, $a0, %lo(D_800A0B68)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC2B0:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $s0, $v0
    bne $v0, $zero, .L800CC2EC
     nop
    break 7
.L800CC2EC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CC304
     lui $at, 0x8000
    bne $s0, $at, .L800CC304
     nop
    break 6
.L800CC304:
    mflo $s0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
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
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC358 RemainderByteOpcode
# WHAT IT DOES: Opcode 8D, remai: gives a variable the remainder of its division by a value, one byte.
# HOW: Zero as the divisor is not looked for.
# Entry: nothing. Exit: goes on.
.section .text.RemainderByteOpcode, "ax", @progbits
.globl RemainderByteOpcode
RemainderByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC384
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B70)
    addiu $a0, $a0, %lo(D_800A0B70)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC384:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     addu $s0, $v0, $zero
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    divu $zero, $s0, $v0
    bne $v0, $zero, .L800CC3B8
     nop
    break 7
.L800CC3B8:
    mfhi $a2
    ori $a0, $zero, 0x1
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x2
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

# @routine field 800CC404 RemainderWordOpcode
# WHAT IT DOES: Opcode 8E, rema2: gives a variable the remainder of its division by a value, two bytes with a sign.
# HOW: Zero as the divisor is not looked for.
# Entry: nothing. Exit: goes on.
.section .text.RemainderWordOpcode, "ax", @progbits
.globl RemainderWordOpcode
RemainderWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC430
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0B78)
    addiu $a0, $a0, %lo(D_800A0B78)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC430:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $s0, $v0
    bne $v0, $zero, .L800CC46C
     nop
    break 7
.L800CC46C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CC484
     lui $at, 0x8000
    bne $s0, $at, .L800CC484
     nop
    break 6
.L800CC484:
    mfhi $a2
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC4D8 IncreaseByteOpcode
# WHAT IT DOES: Opcode 95, inc: adds 1 to a variable, one byte.
# HOW: After the largest number comes the smallest one.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseByteOpcode, "ax", @progbits
.globl IncreaseByteOpcode
IncreaseByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC500
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0B80)
    addiu $a0, $a0, %lo(D_800A0B80)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CC500:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    addiu $v0, $v0, 0x1
    ori $a0, $zero, 0x2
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
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC558 IncreaseByteCappedOpcode
# WHAT IT DOES: Opcode 7A, inc!: adds 1 to a variable, one byte, and stops at a limit.
# HOW: A variable at 255 stays there.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseByteCappedOpcode, "ax", @progbits
.globl IncreaseByteCappedOpcode
IncreaseByteCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC580
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0B84)
    addiu $a0, $a0, %lo(D_800A0B84)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CC580:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    andi $v0, $v0, 0xFF
    addiu $v0, $v0, 0x1
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800CC5A8
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0xFF
.L800CC5A8:
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $a2, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC5EC IncreaseWordOpcode
# WHAT IT DOES: Opcode 96, inc2: adds 1 to a variable, two bytes with a sign.
# HOW: After the largest number comes the smallest one.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseWordOpcode, "ax", @progbits
.globl IncreaseWordOpcode
IncreaseWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC614
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0B8C)
    addiu $a0, $a0, %lo(D_800A0B8C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC614:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addiu $v0, $v0, 0x1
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
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC670 IncreaseWordCappedOpcode
# WHAT IT DOES: Opcode 7B, inc2!: adds 1 to a variable, two bytes with a sign, and stops at a limit.
# HOW: A variable at 32767 stays there.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseWordCappedOpcode, "ax", @progbits
.globl IncreaseWordCappedOpcode
IncreaseWordCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC698
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0B94)
    addiu $a0, $a0, %lo(D_800A0B94)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC698:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, 0x1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800CC6C4
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x7FFF
.L800CC6C4:
    ori $a1, $zero, 0x2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC70C DecreaseByteOpcode
# WHAT IT DOES: Opcode 97, dec: takes 1 from a variable, one byte.
# HOW: After the smallest number comes the largest one.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseByteOpcode, "ax", @progbits
.globl DecreaseByteOpcode
DecreaseByteOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC734
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0B9C)
    addiu $a0, $a0, %lo(D_800A0B9C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CC734:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    addiu $v0, $v0, -0x1
    ori $a0, $zero, 0x2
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
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC78C DecreaseByteCappedOpcode
# WHAT IT DOES: Opcode 7C, dec!: takes 1 from a variable, one byte, and stops at a limit.
# HOW: A variable at 0 stays there.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseByteCappedOpcode, "ax", @progbits
.globl DecreaseByteCappedOpcode
DecreaseByteCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC7B4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BA0)
    addiu $a0, $a0, %lo(D_800A0BA0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CC7B4:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800CC7E0
     ori $a0, $zero, 0x2
    addu $a2, $zero, $zero
.L800CC7E0:
    ori $a1, $zero, 0x2
    jal WriteFieldVariableByte
     andi $a2, $a2, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC824 DecreaseWordOpcode
# WHAT IT DOES: Opcode 98, dec2: takes 1 from a variable, two bytes with a sign.
# HOW: After the smallest number comes the largest one.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseWordOpcode, "ax", @progbits
.globl DecreaseWordOpcode
DecreaseWordOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC84C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BA8)
    addiu $a0, $a0, %lo(D_800A0BA8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC84C:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addiu $v0, $v0, -0x1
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
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC8A8 DecreaseWordCappedOpcode
# WHAT IT DOES: Opcode 7D, dec2!: takes 1 from a variable, two bytes with a sign, and stops at a limit.
# HOW: The test has the lowest number without its sign, as in opcode 79. So every result is below it and becomes
#      -32768.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseWordCappedOpcode, "ax", @progbits
.globl DecreaseWordCappedOpcode
DecreaseWordCappedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC8D0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BB0)
    addiu $a0, $a0, %lo(D_800A0BB0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CC8D0:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800CC8FC
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x8000
.L800CC8FC:
    ori $a1, $zero, 0x2
    sll $a2, $a2, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC944 RandomNumberOpcode
# WHAT IT DOES: Opcode 99, randm: gives a variable a chance number of one byte.
# HOW: Goes on in the table of 256 numbers by the step opcode 7F sets, and takes the number there.
# Entry: nothing. Exit: goes on.
.section .text.RandomNumberOpcode, "ax", @progbits
.globl RandomNumberOpcode
RandomNumberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CC96C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BB8)
    addiu $a0, $a0, %lo(D_800A0BB8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CC96C:
    lui $v0, %hi(script_random_place)
    lbu $v0, %lo(script_random_place)($v0)
    lui $v1, %hi(script_random_step)
    lbu $v1, %lo(script_random_step)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(script_random_place)
    sb $v0, %lo(script_random_place)($at)
    lui $v0, %hi(script_random_place)
    lbu $v0, %lo(script_random_place)($v0)
    ori $a0, $zero, 0x2
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x3
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC9EC SeedRandomOpcode
# WHAT IT DOES: Opcode 7F, rdmsd: sets the step by which opcode 99 goes through its table.
# HOW: The step is 16 times the argument and 1. It is odd, so every number of the table comes up.
# Entry: nothing. Exit: goes on.
.section .text.SeedRandomOpcode, "ax", @progbits
.globl SeedRandomOpcode
SeedRandomOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCA14
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BC0)
    addiu $a0, $a0, %lo(D_800A0BC0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CCA14:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    sll $a1, $v0, 4
    addu $v0, $zero, $zero
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lhu $v1, 0x0($a0)
    addiu $a1, $a1, 0x1
    lui $at, %hi(script_random_step)
    sb $a1, %lo(script_random_step)($at)
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
