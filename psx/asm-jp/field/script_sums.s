# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C5B48 AndByteOpcode
# WHAT IT DOES: Opcode 8F, and: keeps the bits of a variable that a value has too, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.AndByteOpcode, "ax", @progbits
.globl AndByteOpcode
AndByteOpcode:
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

# @routine field 800C5BC0 AndWordOpcode
# WHAT IT DOES: Opcode 90, and2: keeps the bits of a variable that a value has too, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.AndWordOpcode, "ax", @progbits
.globl AndWordOpcode
AndWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C5C3C OrByteOpcode
# WHAT IT DOES: Opcode 91, or: sets the bits of a variable that a value has, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.OrByteOpcode, "ax", @progbits
.globl OrByteOpcode
OrByteOpcode:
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

# @routine field 800C5CB4 OrWordOpcode
# WHAT IT DOES: Opcode 92, or2: sets the bits of a variable that a value has, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.OrWordOpcode, "ax", @progbits
.globl OrWordOpcode
OrWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C5D30 ExclusiveOrByteOpcode
# WHAT IT DOES: Opcode 93, xor: turns the bits of a variable over that a value has, one byte.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.ExclusiveOrByteOpcode, "ax", @progbits
.globl ExclusiveOrByteOpcode
ExclusiveOrByteOpcode:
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

# @routine field 800C5DA8 ExclusiveOrWordOpcode
# WHAT IT DOES: Opcode 94, xor2: turns the bits of a variable over that a value has, two bytes with a sign.
# HOW: The result goes where the first value came from.
# Entry: nothing. Exit: goes on.
.section .text.ExclusiveOrWordOpcode, "ax", @progbits
.globl ExclusiveOrWordOpcode
ExclusiveOrWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C5E24 AddByteOpcode
# WHAT IT DOES: Opcode 85, plus: adds a value to a variable, one byte.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.AddByteOpcode, "ax", @progbits
.globl AddByteOpcode
AddByteOpcode:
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

# @routine field 800C5E9C AddByteCappedOpcode
# WHAT IT DOES: Opcode 76, plus!: adds a value to a variable, one byte, and stops at a limit.
# HOW: The sum stays at 255 when it would go past it.
# Entry: nothing. Exit: goes on.
.section .text.AddByteCappedOpcode, "ax", @progbits
.globl AddByteCappedOpcode
AddByteCappedOpcode:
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
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    addu $s0, $s0, $v0
    addu $a2, $s0, $zero
    slti $s0, $s0, 0x100
    bne $s0, $zero, .L800C5EE4
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0xFF
.L800C5EE4:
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

# @routine field 800C5F2C AddWordOpcode
# WHAT IT DOES: Opcode 86, plus2: adds a value to a variable, two bytes with a sign.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.AddWordOpcode, "ax", @progbits
.globl AddWordOpcode
AddWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C5FA8 AddWordCappedOpcode
# WHAT IT DOES: Opcode 77, pls2!: adds a value to a variable, two bytes with a sign, and stops at a limit.
# HOW: The sum stays at 32767 when it would go past it.
# Entry: nothing. Exit: goes on.
.section .text.AddWordCappedOpcode, "ax", @progbits
.globl AddWordCappedOpcode
AddWordCappedOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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
    beq $v0, $zero, .L800C5FF8
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x7FFF
.L800C5FF8:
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

# @routine field 800C6044 SubtractByteOpcode
# WHAT IT DOES: Opcode 87, minus: takes a value from a variable, one byte.
# HOW: What goes below the smallest number wraps round.
# Entry: nothing. Exit: goes on.
.section .text.SubtractByteOpcode, "ax", @progbits
.globl SubtractByteOpcode
SubtractByteOpcode:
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

# @routine field 800C60BC SubtractByteCappedOpcode
# WHAT IT DOES: Opcode 78, mins!: takes a value from a variable, one byte, and stops at a limit.
# HOW: The result stays at 0 when it would go below it.
# Entry: nothing. Exit: goes on.
.section .text.SubtractByteCappedOpcode, "ax", @progbits
.globl SubtractByteCappedOpcode
SubtractByteCappedOpcode:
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
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    subu $s0, $s0, $v0
    bgez $s0, .L800C60FC
     addu $a2, $s0, $zero
    addu $a2, $zero, $zero
.L800C60FC:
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

# @routine field 800C6148 SubtractWordOpcode
# WHAT IT DOES: Opcode 88, mins2: takes a value from a variable, two bytes with a sign.
# HOW: What goes below the smallest number wraps round.
# Entry: nothing. Exit: goes on.
.section .text.SubtractWordOpcode, "ax", @progbits
.globl SubtractWordOpcode
SubtractWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C61C4 SubtractWordCappedOpcode
# WHAT IT DOES: Opcode 79, mns2!: takes a value from a variable, two bytes with a sign, and stops at a limit.
# HOW: The lowest number was meant to be the limit, but the test has it without its sign. So every result
#      from 32767 down becomes -32768.
# Entry: nothing. Exit: goes on.
.section .text.SubtractWordCappedOpcode, "ax", @progbits
.globl SubtractWordCappedOpcode
SubtractWordCappedOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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
    bne $v0, $zero, .L800C6214
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x8000
.L800C6214:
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

# @routine field 800C6260 MultiplyByteOpcode
# WHAT IT DOES: Opcode 89, mul: multiplies a variable by a value, one byte.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyByteOpcode, "ax", @progbits
.globl MultiplyByteOpcode
MultiplyByteOpcode:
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

# @routine field 800C62DC MultiplyWordOpcode
# WHAT IT DOES: Opcode 8A, mul2: multiplies a variable by a value, two bytes with a sign.
# HOW: What goes past the largest number is lost.
# Entry: nothing. Exit: goes on.
.section .text.MultiplyWordOpcode, "ax", @progbits
.globl MultiplyWordOpcode
MultiplyWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800C635C DivideByteOpcode
# WHAT IT DOES: Opcode 8B, div: divides a variable by a value, one byte.
# HOW: The remainder is dropped.
# Entry: nothing. Exit: goes on.
.section .text.DivideByteOpcode, "ax", @progbits
.globl DivideByteOpcode
DivideByteOpcode:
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
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    divu $zero, $s0, $v0
    bne $v0, $zero, .L800C639C
     nop
    break 7
.L800C639C:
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

# @routine field 800C63EC DivideWordOpcode
# WHAT IT DOES: Opcode 8C, div2: divides a variable by a value, two bytes with a sign.
# HOW: The remainder is dropped.
# Entry: nothing. Exit: goes on.
.section .text.DivideWordOpcode, "ax", @progbits
.globl DivideWordOpcode
DivideWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $s0, $v0
    bne $v0, $zero, .L800C6434
     nop
    break 7
.L800C6434:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C644C
     lui $at, 0x8000
    bne $s0, $at, .L800C644C
     nop
    break 6
.L800C644C:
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

# @routine field 800C64A0 RemainderByteOpcode
# WHAT IT DOES: Opcode 8D, remai: gives a variable the remainder of its division by a value, one byte.
# HOW: Zero as the divisor is not looked for.
# Entry: nothing. Exit: goes on.
.section .text.RemainderByteOpcode, "ax", @progbits
.globl RemainderByteOpcode
RemainderByteOpcode:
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
    andi $s0, $s0, 0xFF
    andi $v0, $v0, 0xFF
    divu $zero, $s0, $v0
    bne $v0, $zero, .L800C64E0
     nop
    break 7
.L800C64E0:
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

# @routine field 800C652C RemainderWordOpcode
# WHAT IT DOES: Opcode 8E, rema2: gives a variable the remainder of its division by a value, two bytes with a sign.
# HOW: Zero as the divisor is not looked for.
# Entry: nothing. Exit: goes on.
.section .text.RemainderWordOpcode, "ax", @progbits
.globl RemainderWordOpcode
RemainderWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentWord
     addu $s0, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $s0, $v0
    bne $v0, $zero, .L800C6574
     nop
    break 7
.L800C6574:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C658C
     lui $at, 0x8000
    bne $s0, $at, .L800C658C
     nop
    break 6
.L800C658C:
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

# @routine field 800C65E0 IncreaseByteOpcode
# WHAT IT DOES: Opcode 95, inc: adds 1 to a variable, one byte.
# HOW: After the largest number comes the smallest one.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseByteOpcode, "ax", @progbits
.globl IncreaseByteOpcode
IncreaseByteOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800C6640 IncreaseByteCappedOpcode
# WHAT IT DOES: Opcode 7A, inc!: adds 1 to a variable, one byte, and stops at a limit.
# HOW: A variable at 255 stays there.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseByteCappedOpcode, "ax", @progbits
.globl IncreaseByteCappedOpcode
IncreaseByteCappedOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    andi $v0, $v0, 0xFF
    addiu $v0, $v0, 0x1
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800C6670
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0xFF
.L800C6670:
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

# @routine field 800C66B4 IncreaseWordOpcode
# WHAT IT DOES: Opcode 96, inc2: adds 1 to a variable, two bytes with a sign.
# HOW: After the largest number comes the smallest one.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseWordOpcode, "ax", @progbits
.globl IncreaseWordOpcode
IncreaseWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800C6718 IncreaseWordCappedOpcode
# WHAT IT DOES: Opcode 7B, inc2!: adds 1 to a variable, two bytes with a sign, and stops at a limit.
# HOW: A variable at 32767 stays there.
# Entry: nothing. Exit: goes on.
.section .text.IncreaseWordCappedOpcode, "ax", @progbits
.globl IncreaseWordCappedOpcode
IncreaseWordCappedOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, 0x1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800C674C
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x7FFF
.L800C674C:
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

# @routine field 800C6794 DecreaseByteOpcode
# WHAT IT DOES: Opcode 97, dec: takes 1 from a variable, one byte.
# HOW: After the smallest number comes the largest one.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseByteOpcode, "ax", @progbits
.globl DecreaseByteOpcode
DecreaseByteOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800C67F4 DecreaseByteCappedOpcode
# WHAT IT DOES: Opcode 7C, dec!: takes 1 from a variable, one byte, and stops at a limit.
# HOW: A variable at 0 stays there.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseByteCappedOpcode, "ax", @progbits
.globl DecreaseByteCappedOpcode
DecreaseByteCappedOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800C6828
     ori $a0, $zero, 0x2
    addu $a2, $zero, $zero
.L800C6828:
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

# @routine field 800C686C DecreaseWordOpcode
# WHAT IT DOES: Opcode 98, dec2: takes 1 from a variable, two bytes with a sign.
# HOW: After the smallest number comes the largest one.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseWordOpcode, "ax", @progbits
.globl DecreaseWordOpcode
DecreaseWordOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800C68D0 DecreaseWordCappedOpcode
# WHAT IT DOES: Opcode 7D, dec2!: takes 1 from a variable, two bytes with a sign, and stops at a limit.
# HOW: The test has the lowest number without its sign, as in opcode 79. So every result is below it and becomes
#      -32768.
# Entry: nothing. Exit: goes on.
.section .text.DecreaseWordCappedOpcode, "ax", @progbits
.globl DecreaseWordCappedOpcode
DecreaseWordCappedOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800C6904
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x8000
.L800C6904:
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

# @routine field 800C694C RandomNumberOpcode
# WHAT IT DOES: Opcode 99, randm: gives a variable a chance number of one byte.
# HOW: Goes on in the table of 256 numbers by the step opcode 7F sets, and takes the number there.
# Entry: nothing. Exit: goes on.
.section .text.RandomNumberOpcode, "ax", @progbits
.globl RandomNumberOpcode
RandomNumberOpcode:
    lui $v0, %hi(script_random_place)
    lbu $v0, %lo(script_random_place)($v0)
    lui $v1, %hi(script_random_step)
    lbu $v1, %lo(script_random_step)($v1)
    addiu $sp, $sp, -0x18
    addu $v0, $v0, $v1
    lui $at, %hi(script_random_place)
    sb $v0, %lo(script_random_place)($at)
    lui $v0, %hi(script_random_place)
    lbu $v0, %lo(script_random_place)($v0)
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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

# @routine field 800C69D0 SeedRandomOpcode
# WHAT IT DOES: Opcode 7F, rdmsd: sets the step by which opcode 99 goes through its table.
# HOW: The step is 16 times the argument and 1. It is odd, so every number of the table comes up.
# Entry: nothing. Exit: goes on.
.section .text.SeedRandomOpcode, "ax", @progbits
.globl SeedRandomOpcode
SeedRandomOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    sw $ra, 0x10($sp)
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
