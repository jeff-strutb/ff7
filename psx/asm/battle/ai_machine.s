# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B1368 ReadAiScriptWord
# WHAT IT DOES: Reads a number of 16 bits from the battle script.
# HOW: The low byte comes first; the script moves on by two.
# Entry: nothing. Exit: the number.
.section .text.ReadAiScriptWord, "ax", @progbits
.globl ReadAiScriptWord
ReadAiScriptWord:
    lui $a2, %hi(aiMachine)
    lw $a2, %lo(aiMachine)($a2)
    nop
    lw $v1, 0x4($a2)
    lui $a1, %hi(aiScript)
    lw $a1, %lo(aiScript)($a1)
    addiu $a3, $v1, 0x1
    addu $v0, $a1, $v1
    addiu $v1, $v1, 0x2
    sw $a3, 0x4($a2)
    lbu $a0, 0x0($v0)
    addu $a1, $a1, $a3
    sw $v1, 0x4($a2)
    lbu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 8
    jr $ra
     or $v0, $a0, $v0

# @routine battle 800B13B0 FindAiVariableBlock
# WHAT IT DOES: Finds the block of variables that an address of a battle script lies in.
# HOW: Up to 0x2000 it is a variable of the actor's own, up to 0x4000 one that all share, and above that a value
#      of an actor.
# Entry: the actor, the address in bits, where the block's address goes. Exit: the address within the block.
.section .text.FindAiVariableBlock, "ax", @progbits
.globl FindAiVariableBlock
FindAiVariableBlock:
    slti $v0, $a1, 0x2000
    beq $v0, $zero, .L800B13D0
     sll $v0, $a0, 7
    lui $v1, %hi(actorScriptVars)
    addiu $v1, $v1, %lo(actorScriptVars)
    addu $v0, $v0, $v1
    j .L800B1414
     sw $v0, 0x0($a2)
.L800B13D0:
    slti $v0, $a1, 0x4000
    beq $v0, $zero, .L800B13F0
     sll $v0, $a0, 1
    lui $v0, %hi(battleScriptVars)
    addiu $v0, $v0, %lo(battleScriptVars)
    sw $v0, 0x0($a2)
    j .L800B1414
     addiu $a1, $a1, -0x2000
.L800B13F0:
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(actorValues)
    addiu $v1, $v1, %lo(actorValues)
    addu $v0, $v0, $v1
    sw $v0, 0x0($a2)
    addiu $a1, $a1, -0x4000
.L800B1414:
    jr $ra
     addu $v0, $a1, $zero

# @routine battle 800B141C WriteAiVariable
# WHAT IT DOES: Writes a value into a variable of the battle scripts.
# HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is written.
# Entry: the actor, the size, the address, the value. Exit: nothing.
.section .text.WriteAiVariable, "ax", @progbits
.globl WriteAiVariable
WriteAiVariable:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a3, $zero
    addu $a1, $a2, $zero
    sw $ra, 0x20($sp)
    jal FindAiVariableBlock
     addiu $a2, $sp, 0x10
    ori $a1, $zero, 0x1
    beq $s0, $a1, .L800B14BC
     addu $v1, $v0, $zero
    slti $v0, $s0, 0x2
    beq $v0, $zero, .L800B1468
     nop
    beq $s0, $zero, .L800B1488
     sra $v0, $v1, 3
    j .L800B1524
     nop
.L800B1468:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L800B14DC
     nop
    ori $v0, $zero, 0x3
    beq $s0, $v0, .L800B1500
     addu $v0, $v1, $zero
    j .L800B1524
     nop
.L800B1488:
    lw $a0, 0x10($sp)
    nop
    addu $a0, $a0, $v0
    andi $v0, $v1, 0x7
    sllv $a1, $a1, $v0
    lbu $v1, 0x0($a0)
    nor $v0, $zero, $a1
    and $v0, $v1, $v0
    beq $s1, $zero, .L800B1524
     sb $v0, 0x0($a0)
    or $v0, $v0, $a1
    j .L800B1524
     sb $v0, 0x0($a0)
.L800B14BC:
    lw $a0, 0x10($sp)
    bgez $v1, .L800B14CC
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L800B14CC:
    sra $v0, $v0, 3
    addu $a0, $a0, $v0
    j .L800B1524
     sb $s1, 0x0($a0)
.L800B14DC:
    lw $a0, 0x10($sp)
    bgez $v1, .L800B14EC
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0xF
.L800B14EC:
    sra $v0, $v0, 4
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
    j .L800B1524
     sh $s1, 0x0($a0)
.L800B1500:
    bgez $v0, .L800B150C
     nop
    addiu $v0, $v0, 0x1F
.L800B150C:
    sra $v0, $v0, 5
    lw $v1, 0x10($sp)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x10($sp)
    sw $s1, 0x0($v1)
.L800B1524:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B153C ReadAiVariable
# WHAT IT DOES: Reads a variable of the battle scripts.
# HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is read.
# Entry: the actor, the size, the address. Exit: the value.
.section .text.ReadAiVariable, "ax", @progbits
.globl ReadAiVariable
ReadAiVariable:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    addu $a1, $a2, $zero
    addiu $a2, $sp, 0x10
    sw $ra, 0x20($sp)
    jal FindAiVariableBlock
     sw $s1, 0x1C($sp)
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L800B15C0
     slti $v0, $s0, 0x2
    beq $v0, $zero, .L800B1584
     nop
    beq $s0, $zero, .L800B15A0
     sra $v0, $v1, 3
    j .L800B160C
     addu $v0, $s1, $zero
.L800B1584:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L800B15D8
     ori $v0, $zero, 0x3
    beq $s0, $v0, .L800B15F4
     sra $v0, $v1, 5
    j .L800B160C
     addu $v0, $s1, $zero
.L800B15A0:
    lw $a0, 0x10($sp)
    nop
    addu $v0, $a0, $v0
    lbu $v0, 0x0($v0)
    andi $v1, $v1, 0x7
    srav $v0, $v0, $v1
    j .L800B1604
     andi $s1, $v0, 0x1
.L800B15C0:
    lw $a0, 0x10($sp)
    sra $v0, $v1, 3
    addu $v0, $a0, $v0
    lbu $s1, 0x0($v0)
    j .L800B160C
     addu $v0, $s1, $zero
.L800B15D8:
    sra $v0, $v1, 4
    lw $v1, 0x10($sp)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $s1, 0x0($v0)
    j .L800B160C
     addu $v0, $s1, $zero
.L800B15F4:
    lw $v1, 0x10($sp)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $s1, 0x0($v0)
.L800B1604:
    nop
    addu $v0, $s1, $zero
.L800B160C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B1624 PushAiValue
# WHAT IT DOES: Pushes a value of one, two or three bytes on the stack of the battle script.
# HOW: The cases run into each other: the low byte goes first and the value is shifted down.
# Entry: the size, 3 for three bytes, 2 for two, else one; the value. Exit: nothing.
.section .text.PushAiValue, "ax", @progbits
.globl PushAiValue
PushAiValue:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800B167C
     slti $v0, $a0, 0x3
    beq $v0, $zero, .L800B1648
     nop
    bltz $a0, .L800B16C8
     nop
    j .L800B16A4
     nop
.L800B1648:
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L800B16C8
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x8($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($v1)
    addu $v1, $v1, $v0
    sb $a1, 0x7C($v1)
    srl $a1, $a1, 8
.L800B167C:
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x8($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($v1)
    addu $v1, $v1, $v0
    sb $a1, 0x7C($v1)
    srl $a1, $a1, 8
.L800B16A4:
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x8($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($v1)
    addu $v1, $v1, $v0
    sb $a1, 0x7C($v1)
.L800B16C8:
    jr $ra
     nop

# @routine battle 800B16D0 PushAiOperand
# WHAT IT DOES: Pushes the left operand of the battle script on the stack.
# HOW: The high half of the type says whether it is one value, an address or a value for each actor; those are
#      pushed from the last actor to the first, then their mask. The type goes on top.
# Entry: the type. Exit: nothing.
.section .text.PushAiOperand, "ax", @progbits
.globl PushAiOperand
PushAiOperand:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sra $v1, $s2, 4
    sw $s1, 0x14($sp)
    andi $s1, $s2, 0xF
    ori $v0, $zero, 0x1
    sw $ra, 0x1C($sp)
    beq $v1, $v0, .L800B1740
     sw $s0, 0x10($sp)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B1714
     nop
    beq $v1, $zero, .L800B1728
     nop
    j .L800B17B0
     nop
.L800B1714:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B1758
     ori $v1, $zero, 0xA
    j .L800B17B0
     nop
.L800B1728:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a1, 0x2C($v0)
    j .L800B17A8
     addu $a0, $s1, $zero
.L800B1740:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a1, 0x2C($v0)
    j .L800B17A8
     ori $a0, $zero, 0x2
.L800B1758:
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    nop
    lhu $v0, 0x28($a0)
    addiu $s0, $v1, -0x1
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B178C
     sll $v0, $v1, 2
    addu $v0, $a0, $v0
    lw $a1, 0x28($v0)
    jal PushAiValue
     addu $a0, $s1, $zero
.L800B178C:
    addu $v1, $s0, $zero
    bgtz $v1, .L800B1758
     ori $a0, $zero, 0x2
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lhu $a1, 0x28($v0)
.L800B17A8:
    jal PushAiValue
     nop
.L800B17B0:
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x8($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($v1)
    addu $v1, $v1, $v0
    sb $s2, 0x7C($v1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B17F0 PopAiValue
# WHAT IT DOES: Takes a value of one, two or three bytes from the stack of the battle script.
# HOW: The cases run into each other: the high byte comes first and is shifted up.
# Entry: the size, 3 for three bytes, 2 for two, else one. Exit: the value.
.section .text.PopAiValue, "ax", @progbits
.globl PopAiValue
PopAiValue:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800B1848
     addu $a1, $zero, $zero
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800B1818
     nop
    bltz $a0, .L800B18A0
     nop
    j .L800B1874
     nop
.L800B1818:
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L800B18A0
     nop
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x8($v0)
    nop
    addiu $v1, $a0, 0x1
    sw $v1, 0x8($v0)
    addu $v0, $v0, $a0
    lbu $a1, 0x7C($v0)
.L800B1848:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x8($v0)
    nop
    addiu $v1, $a0, 0x1
    sw $v1, 0x8($v0)
    addu $v0, $v0, $a0
    lbu $v0, 0x7C($v0)
    sll $a1, $a1, 8
    or $a1, $a1, $v0
.L800B1874:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x8($v0)
    nop
    addiu $v1, $a0, 0x1
    sw $v1, 0x8($v0)
    addu $v0, $v0, $a0
    lbu $v0, 0x7C($v0)
    sll $a1, $a1, 8
    or $a1, $a1, $v0
.L800B18A0:
    jr $ra
     addu $v0, $a1, $zero

# @routine battle 800B18A8 PopAiOperand
# WHAT IT DOES: Takes one operand of the battle script from the stack.
# HOW: One value is written for all ten actors, an address only for the first, and a value for each actor goes to
#      those in the mask that comes with it.
# Entry: which operand it becomes, 0 left or 1 right. Exit: its type.
.section .text.PopAiOperand, "ax", @progbits
.globl PopAiOperand
PopAiOperand:
    lui $a1, %hi(aiMachine)
    lw $a1, %lo(aiMachine)($a1)
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x8($a1)
    sll $s3, $s1, 2
    addiu $v1, $v0, 0x1
    addu $v0, $a1, $v0
    sw $v1, 0x8($a1)
    lbu $s5, 0x7C($v0)
    addu $v0, $s3, $a1
    sra $v1, $s5, 4
    andi $s4, $s5, 0xF
    sw $v1, 0x18($v0)
    sw $s4, 0x20($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B1984
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B1924
     nop
    beq $v1, $zero, .L800B1938
     addu $a0, $s4, $zero
    j .L800B1A34
     addu $v0, $s5, $zero
.L800B1924:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B19A8
     addu $v0, $s5, $zero
    j .L800B1A34
     nop
.L800B1938:
    sll $v0, $s1, 1
    addu $v0, $v0, $a1
    ori $v1, $zero, 0x3FF
    jal PopAiValue
     sh $v1, 0x28($v0)
    addu $a0, $v0, $zero
    ori $s0, $zero, 0x9
    addu $v0, $s3, $s1
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x50
.L800B196C:
    sw $a0, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L800B196C
     addiu $v0, $v0, -0x4
    j .L800B1A34
     addu $v0, $s5, $zero
.L800B1984:
    jal PopAiValue
     ori $a0, $zero, 0x2
    addu $v1, $s3, $s1
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    sll $v1, $v1, 3
    addu $a0, $a0, $v1
    j .L800B1A30
     sw $v0, 0x2C($a0)
.L800B19A8:
    jal PopAiValue
     ori $a0, $zero, 0x2
    addu $s0, $zero, $zero
    sll $v1, $s1, 1
    addu $s2, $v1, $zero
    addu $a0, $s3, $s1
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $s1, $a0, 3
    addu $v1, $s2, $v1
    sh $v0, 0x28($v1)
.L800B19D4:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    addu $v0, $s2, $v0
    lhu $v0, 0x28($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B1A20
     nop
    jal PopAiValue
     addu $a0, $s4, $zero
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    sll $v1, $s0, 2
    addu $a0, $s1, $a0
    addiu $a0, $a0, 0x2C
    addu $v1, $v1, $a0
    sw $v0, 0x0($v1)
.L800B1A20:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B19D4
     nop
.L800B1A30:
    addu $v0, $s5, $zero
.L800B1A34:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800B1A5C PeekAiOperand
# WHAT IT DOES: Reads one operand of the battle script and leaves it on the stack.
# HOW: Takes it and sets the stack back.
# Entry: which operand it becomes. Exit: its type.
.section .text.PeekAiOperand, "ax", @progbits
.globl PeekAiOperand
PeekAiOperand:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x8($v0)
    jal PopAiOperand
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    sw $s0, 0x8($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B1AA0 CalculateAiValue
# WHAT IT DOES: Works out one sum of a battle script.
# HOW: The opcode chooses between plus, minus, times, divided by, rest, and, or, not.
# Entry: the actor whose left value is taken, the one whose right value is taken. Exit: the result.
.section .text.CalculateAiValue, "ax", @progbits
.globl CalculateAiValue
CalculateAiValue:
    sll $a0, $a0, 2
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    sll $a1, $a1, 2
    addu $a0, $a0, $v0
    addu $a1, $a1, $v0
    lw $v1, 0xC($v0)
    lw $a2, 0x2C($a0)
    lw $a0, 0x54($a1)
    addiu $v1, $v1, -0x30
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800B1B5C
     addu $a3, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0500)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0500)($at)
    nop
    jr $v0
     nop
.L800B1AF0:
    j .L800B1B5C
     addu $a3, $a2, $a0
.L800B1AF8:
    j .L800B1B5C
     subu $a3, $a2, $a0
.L800B1B00:
    mult $a2, $a0
    mflo $a3
    j .L800B1B5C
     nop
.L800B1B10:
    divu $zero, $a2, $a0
    bne $a0, $zero, .L800B1B20
     nop
    break 7
.L800B1B20:
    mflo $a3
    j .L800B1B5C
     nop
.L800B1B2C:
    divu $zero, $a2, $a0
    bne $a0, $zero, .L800B1B3C
     nop
    break 7
.L800B1B3C:
    mfhi $a3
    j .L800B1B5C
     nop
.L800B1B48:
    j .L800B1B5C
     and $a3, $a2, $a0
.L800B1B50:
    j .L800B1B5C
     or $a3, $a2, $a0
.L800B1B58:
    nor $a3, $zero, $a2
.L800B1B5C:
    jr $ra
     addu $v0, $a3, $zero

# @table battle 800A0500 D_800A0500
.section .rodata.D_800A0500, "a", @progbits
.globl D_800A0500
D_800A0500:
    .word .L800B1AF0
    .word .L800B1AF8
    .word .L800B1B00
    .word .L800B1B10
    .word .L800B1B2C
    .word .L800B1B48
    .word .L800B1B50
    .word .L800B1B58

# @routine battle 800B1B64 CompareAiValues
# WHAT IT DOES: Compares two values of a battle script.
# HOW: The opcode chooses the comparison. The values have no sign.
# Entry: the actor whose left value is taken, the one whose right value is taken. Exit: 1 when it is true, else 0.
.section .text.CompareAiValues, "ax", @progbits
.globl CompareAiValues
CompareAiValues:
    sll $a0, $a0, 2
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    sll $a1, $a1, 2
    addu $a0, $a0, $v0
    addu $a1, $a1, $v0
    lw $v1, 0xC($v0)
    lw $a2, 0x2C($a0)
    lw $a0, 0x54($a1)
    addiu $v1, $v1, -0x40
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800B1C14
     addu $a3, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0520)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0520)($at)
    nop
    jr $v0
     nop
.L800B1BB4:
    bne $a2, $a0, .L800B1C14
     nop
    j .L800B1C14
     ori $a3, $zero, 0x1
.L800B1BC4:
    beq $a2, $a0, .L800B1C14
     nop
    j .L800B1C14
     ori $a3, $zero, 0x1
.L800B1BD4:
    sltu $v0, $a2, $a0
    bne $v0, $zero, .L800B1C14
     nop
    j .L800B1C14
     ori $a3, $zero, 0x1
.L800B1BE8:
    sltu $v0, $a0, $a2
    bne $v0, $zero, .L800B1C14
     nop
    j .L800B1C14
     ori $a3, $zero, 0x1
.L800B1BFC:
    j .L800B1C08
     sltu $v0, $a0, $a2
.L800B1C04:
    sltu $v0, $a2, $a0
.L800B1C08:
    beq $v0, $zero, .L800B1C14
     nop
    ori $a3, $zero, 0x1
.L800B1C14:
    jr $ra
     addu $v0, $a3, $zero

# @table battle 800A0520 D_800A0520
.section .rodata.D_800A0520, "a", @progbits
.globl D_800A0520
D_800A0520:
    .word .L800B1BB4
    .word .L800B1BC4
    .word .L800B1BD4
    .word .L800B1BE8
    .word .L800B1BFC
    .word .L800B1C04

# @routine battle 800B1C1C IsAiOperandTrue
# WHAT IT DOES: Says whether an operand of the battle script is true for any actor.
# HOW: Collects a bit for each actor that is in the mask and has a value other than 0.
# Entry: which operand. Exit: 1 or 0.
.section .text.IsAiOperandTrue, "ax", @progbits
.globl IsAiOperandTrue
IsAiOperandTrue:
    addu $a3, $zero, $zero
    addu $a1, $zero, $zero
    ori $t0, $zero, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x2C
    addu $a0, $a0, $v1
    lhu $v1, 0x28($a0)
.L800B1C50:
    nop
    srav $v0, $v1, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B1C78
     nop
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B1C78
     sllv $v0, $t0, $a1
    or $a3, $a3, $v0
.L800B1C78:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800B1C50
     addiu $a2, $a2, 0x4
    andi $v0, $a3, 0xFFFF
    jr $ra
     sltu $v0, $zero, $v0

# @routine battle 800B1C94 SpreadAiOperand
# WHAT IT DOES: Makes one value for all actors out of an operand with a value for each.
# HOW: Takes the value of the first actor in the mask, 0 when the mask is empty.
# Entry: which operand. Exit: 1 when the operand was of that kind, otherwise 0.
.section .text.SpreadAiOperand, "ax", @progbits
.globl SpreadAiOperand
SpreadAiOperand:
    lui $a2, %hi(aiMachine)
    lw $a2, %lo(aiMachine)($a2)
    sll $t0, $a0, 2
    addu $v0, $t0, $a2
    lw $v1, 0x18($v0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B1D40
     addu $a1, $zero, $zero
    addu $a3, $zero, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a2
    lhu $t1, 0x28($v0)
    addu $v0, $t0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    addiu $v1, $v0, 0x2C
.L800B1CD4:
    srav $v0, $t1, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B1CF0
     addiu $a1, $a1, 0x1
    lw $a3, 0x0($v1)
    j .L800B1D00
     ori $a1, $zero, 0x9
.L800B1CF0:
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800B1CD4
     addiu $v1, $v1, 0x4
    ori $a1, $zero, 0x9
.L800B1D00:
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x50
    sll $v0, $a0, 1
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3FF
    sh $v1, 0x28($v0)
.L800B1D2C:
    sw $a3, 0x0($a2)
    addiu $a1, $a1, -0x1
    bgez $a1, .L800B1D2C
     addiu $a2, $a2, -0x4
    ori $a1, $zero, 0x1
.L800B1D40:
    jr $ra
     addu $v0, $a1, $zero

# @routine battle 800B1D48 RunAiBytecode
# WHAT IT DOES: Runs the byte code of a battle script to its end.
# HOW: A machine with a stack. The high half of each opcode chooses a group: variables, constants, sums,
#      comparisons, logic, jumps, questions about masks, orders, and a note that skips a text and takes its values
#      off the stack. A value can be one for all or one for each of the ten actors.
# Entry: the actor that runs it, the script, the character whose scripts it may change or a number below 0.
# Exit: nothing.
.section .text.RunAiBytecode, "ax", @progbits
.globl RunAiBytecode
RunAiBytecode:
    addiu $sp, $sp, -0x180
    sw $s5, 0x174($sp)
    addu $s5, $a2, $zero
    sw $s6, 0x178($sp)
    addu $s6, $zero, $zero
    sw $s4, 0x170($sp)
    ori $s4, $zero, 0x1
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x200
    sw $ra, 0x17C($sp)
    sw $s3, 0x16C($sp)
    sw $s2, 0x168($sp)
    sw $s1, 0x164($sp)
    sw $s0, 0x160($sp)
    lui $at, %hi(aiScript)
    sw $a1, %lo(aiScript)($at)
    lui $at, %hi(aiMachine)
    sw $v1, %lo(aiMachine)($at)
    sw $a0, 0x0($v1)
    sw $zero, 0x4($v1)
    sw $v0, 0x8($v1)
.L800B1DA0:
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    nop
    lw $a1, 0x4($a0)
    lui $v1, %hi(aiScript)
    lw $v1, %lo(aiScript)($v1)
    addiu $v0, $a1, 0x1
    addu $v1, $v1, $a1
    sw $v0, 0x4($a0)
    lbu $v0, 0x0($v1)
    nop
    sw $v0, 0xC($a0)
    lw $v1, 0xC($a0)
    andi $v0, $v0, 0xF
    sw $v0, 0x10($a0)
    sra $v1, $v1, 4
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800B29F8
     sw $v1, 0x14($a0)
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0538)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0538)($at)
    nop
    jr $v0
     nop
.L800B1E08:
    jal ReadAiScriptWord
     nop
    andi $s1, $v0, 0xFFFF
    slti $v0, $s1, 0x4000
    bne $v0, $zero, .L800B1E78
     addu $s0, $zero, $zero
.L800B1E20:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    addu $a0, $s0, $zero
    lw $a1, 0xC($v0)
    jal ReadAiVariable
     addu $a2, $s1, $zero
    sll $v1, $s0, 2
    lui $a1, %hi(aiMachine)
    lw $a1, %lo(aiMachine)($a1)
    addiu $s0, $s0, 0x1
    addu $v1, $v1, $a1
    sw $v0, 0x2C($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B1E20
     ori $v0, $zero, 0x3FF
    lw $a0, 0x10($a1)
    sh $v0, 0x28($a1)
    addiu $a0, $a0, 0x20
.L800B1E68:
    jal PushAiOperand
     nop
    j .L800B29F8
     nop
.L800B1E78:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x0($v0)
    lw $a1, 0xC($v0)
    jal ReadAiVariable
     addu $a2, $s1, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $a0, 0xC($v1)
    j .L800B1E68
     sw $v0, 0x2C($v1)
.L800B1EAC:
    jal ReadAiScriptWord
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $a0, 0xC($v1)
    j .L800B2608
     andi $v0, $v0, 0xFFFF
.L800B1ECC:
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    ori $v0, $zero, 0x3FF
    sw $zero, 0x24($v1)
    sw $zero, 0x1C($v1)
    sh $v0, 0x2A($v1)
    lw $v1, 0x10($v1)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L800B1EFC
     nop
    jal PopAiOperand
     ori $a0, $zero, 0x1
.L800B1EFC:
    jal PopAiOperand
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
.L800B1F08:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lhu $v1, 0x28($v0)
    lhu $v0, 0x2A($v0)
    nop
    and $v0, $v0, $v1
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B1F50
     addu $a0, $s0, $zero
    jal CalculateAiValue
     addu $a1, $s0, $zero
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    sll $v1, $s0, 2
    addu $v1, $v1, $a0
    sw $v0, 0x2C($v1)
.L800B1F50:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B1F08
     nop
    lui $a1, %hi(aiMachine)
    lw $a1, %lo(aiMachine)($a1)
    nop
    lw $a0, 0x20($a1)
    lw $v1, 0x24($a1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800B1F88
     nop
    addu $a0, $v1, $zero
.L800B1F88:
    lw $v0, 0x18($a1)
    nop
    bne $v0, $zero, .L800B1FA8
     nop
    lw $v0, 0x1C($a1)
    nop
    beq $v0, $zero, .L800B1E68
     nop
.L800B1FA8:
    lhu $v0, 0x28($a1)
    lhu $v1, 0x2A($a1)
    ori $a0, $a0, 0x20
    and $v0, $v0, $v1
    j .L800B1E68
     sh $v0, 0x28($a1)
.L800B1FC0:
    addu $s1, $zero, $zero
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
.L800B1FD8:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lhu $v1, 0x28($v0)
    lhu $v0, 0x2A($v0)
    nop
    and $v0, $v0, $v1
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B2018
     addu $a0, $s0, $zero
    jal CompareAiValues
     addu $a1, $s0, $zero
    beq $v0, $zero, .L800B2018
     sllv $v0, $s4, $s0
    or $s1, $s1, $v0
.L800B2018:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B1FD8
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x18($v1)
    nop
    bne $v0, $zero, .L800B2060
     nop
    lw $v0, 0x1C($v1)
    nop
    bne $v0, $zero, .L800B2060
     sltu $v0, $zero, $s1
    sw $v0, 0x2C($v1)
    j .L800B1E68
     addu $a0, $zero, $zero
.L800B2060:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    ori $a0, $zero, 0x2
    j .L800B1E68
     sw $s1, 0x2C($v0)
.L800B2074:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v1, 0x10($v0)
    nop
    beq $v1, $s4, .L800B20F4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B20A8
     nop
    beq $v1, $zero, .L800B20BC
     nop
    j .L800B29F8
     nop
.L800B20A8:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B2130
     nop
    j .L800B29F8
     nop
.L800B20BC:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal IsAiOperandTrue
     ori $a0, $zero, 0x1
    addu $a0, $zero, $zero
    jal IsAiOperandTrue
     addu $s0, $v0, $zero
    addu $a0, $zero, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2128
     and $s0, $s0, $v0
.L800B20F4:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal IsAiOperandTrue
     ori $a0, $zero, 0x1
    addu $a0, $zero, $zero
    jal IsAiOperandTrue
     addu $s0, $v0, $zero
    addu $a0, $zero, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    or $s0, $s0, $v0
.L800B2128:
    j .L800B1E68
     sw $s0, 0x2C($v1)
.L800B2130:
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal IsAiOperandTrue
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     sltiu $v0, $v0, 0x1
.L800B2154:
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    nop
    lw $v1, 0x10($a0)
    addu $a2, $zero, $zero
    beq $v1, $s4, .L800B21BC
     sw $zero, 0x2C($a0)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B218C
     nop
    beq $v1, $zero, .L800B21EC
     nop
    j .L800B29F8
     nop
.L800B218C:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B29F8
     ori $a2, $zero, 0x1
    lw $v0, 0x4($a0)
    lui $v1, %hi(aiScript)
    lw $v1, %lo(aiScript)($v1)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    nop
    sll $v0, $v0, 16
    sw $v0, 0x2C($a0)
.L800B21BC:
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    lui $v1, %hi(aiScript)
    lw $v1, %lo(aiScript)($v1)
    lw $v0, 0x4($a0)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $v1
    lbu $v0, 0x1($v0)
    lw $v1, 0x2C($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sw $v1, 0x2C($a0)
.L800B21EC:
    lui $a1, %hi(aiMachine)
    lw $a1, %lo(aiMachine)($a1)
    lui $v1, %hi(aiScript)
    lw $v1, %lo(aiScript)($v1)
    lw $a0, 0x4($a1)
    lw $v0, 0x4($a1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    lbu $a0, 0x0($v1)
    lw $v1, 0x2C($a1)
    addu $v0, $v0, $a2
    sw $v0, 0x4($a1)
    sll $v0, $a2, 2
    or $v1, $v1, $a0
    sw $v1, 0x2C($a1)
    lui $at, %hi(aiConstantTypes)
    addu $at, $at, $v0
    lw $a0, %lo(aiConstantTypes)($at)
    j .L800B1E68
     nop
.L800B223C:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v1, 0x10($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800B29F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0568)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0568)($at)
    nop
    jr $v0
     nop
.L800B2274:
    jal ReadAiScriptWord
     nop
    addu $a0, $zero, $zero
    jal PopAiOperand
     andi $s0, $v0, 0xFFFF
    jal SpreadAiOperand
     addu $a0, $zero, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x2C($v1)
    nop
    bne $v0, $zero, .L800B29F8
     nop
    j .L800B29F8
     sw $s0, 0x4($v1)
.L800B22B4:
    jal ReadAiScriptWord
     nop
    ori $a0, $zero, 0x1
    jal PopAiOperand
     andi $s0, $v0, 0xFFFF
    jal SpreadAiOperand
     ori $a0, $zero, 0x1
    jal PeekAiOperand
     addu $a0, $zero, $zero
    jal SpreadAiOperand
     addu $a0, $zero, $zero
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    nop
    lw $v1, 0x2C($a0)
    lw $v0, 0x54($a0)
    nop
    beq $v1, $v0, .L800B29F8
     nop
    j .L800B29F8
     sw $s0, 0x4($a0)
.L800B2308:
    jal ReadAiScriptWord
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    andi $v0, $v0, 0xFFFF
    j .L800B29F8
     sw $v0, 0x4($v1)
.L800B2324:
    j .L800B29F8
     ori $s6, $zero, 0x1
.L800B232C:
    jal PopAiOperand
     addu $a0, $zero, $zero
    bltz $s5, .L800B29F8
     nop
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a1, 0x2C($v0)
    jal SetCharacterAiScript
     addu $a0, $s5, $zero
    j .L800B29F8
     nop
.L800B235C:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v1, 0x10($v0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800B29F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0580)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0580)($at)
    nop
    jr $v0
     nop
.L800B2394:
    jal PeekAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v0, 0x18($v0)
    nop
    beq $v0, $s4, .L800B29F8
     nop
    jal PopAiOperand
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $s0, $v0, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $a1, 0x54($v1)
    lhu $v0, 0x28($v1)
    addu $a0, $s0, $zero
    and $v0, $v0, $a1
    j .L800B1E68
     sh $v0, 0x28($v1)
.L800B23F0:
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lhu $a0, 0x2C($v0)
    jal PickRandomMaskBit
     nop
    ori $a0, $zero, 0x2
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     andi $v0, $v0, 0xFFFF
.L800B2424:
    jal AiRandomWord
     nop
    ori $a0, $zero, 0x2
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     andi $v0, $v0, 0xFFFF
.L800B2440:
    ori $s0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal SpreadAiOperand
     addu $a0, $zero, $zero
    beq $v0, $zero, .L800B2474
     nop
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $s0, 0x20($v0)
    j .L800B1E68
     addu $a0, $s0, $zero
.L800B2474:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x2C($v0)
    jal CountMaskBits
     andi $a0, $a0, 0x3FF
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    sw $v0, 0x2C($v1)
    j .L800B1E68
     addu $a0, $s0, $zero
.L800B24A4:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    addu $a0, $zero, $zero
    addu $a1, $v0, $zero
    lhu $a2, 0x28($a1)
.L800B24C8:
    nop
    srav $v0, $a2, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B2508
     nop
    lw $v1, 0x2C($a1)
    nop
    bne $v1, $s1, .L800B24F8
     sltu $v0, $s1, $v1
    sllv $v0, $s4, $a0
    j .L800B2508
     or $s0, $s0, $v0
.L800B24F8:
    beq $v0, $zero, .L800B2508
     nop
    addu $s1, $v1, $zero
    sllv $s0, $s4, $a0
.L800B2508:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800B24C8
     addiu $a1, $a1, 0x4
    ori $a0, $zero, 0x2
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     andi $v0, $s0, 0xFFFF
.L800B252C:
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    addu $s0, $zero, $zero
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    addu $a0, $zero, $zero
    addu $a1, $v0, $zero
    lhu $a2, 0x28($a1)
.L800B2554:
    nop
    srav $v0, $a2, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B2594
     nop
    lw $v1, 0x2C($a1)
    nop
    bne $v1, $s1, .L800B2584
     sltu $v0, $v1, $s1
    sllv $v0, $s4, $a0
    j .L800B2594
     or $s0, $s0, $v0
.L800B2584:
    beq $v0, $zero, .L800B2594
     nop
    addu $s1, $v1, $zero
    sllv $s0, $s4, $a0
.L800B2594:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800B2554
     addiu $a1, $a1, 0x4
    ori $a0, $zero, 0x2
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     andi $v0, $s0, 0xFFFF
.L800B25B8:
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x2C($v0)
    jal GetAttackMpCost
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    j .L800B2608
     ori $a0, $zero, 0x2
.L800B25E8:
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $v0, 0x2C($v1)
    ori $a0, $zero, 0x2
    sllv $v0, $s4, $v0
.L800B2608:
    j .L800B1E68
     sw $v0, 0x2C($v1)
.L800B2610:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v1, 0x10($v0)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800B29F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05A0)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A05A0)($at)
    nop
    jr $v0
     nop
.L800B2648:
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal SpreadAiOperand
     addu $a0, $zero, $zero
    jal PopAiOperand
     ori $a0, $zero, 0x1
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    nop
    lw $a2, 0x54($v1)
    lw $s2, 0x24($v1)
    sltiu $v0, $a2, 0x4000
    bne $v0, $zero, .L800B26EC
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $s3, $a2, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x0($v0)
    lw $a1, 0x24($v0)
    lw $a2, 0x54($v0)
    jal ReadAiVariable
     addu $s0, $zero, $zero
    addu $s1, $v0, $zero
    sllv $v0, $s4, $s0
.L800B26B0:
    and $v0, $v0, $s1
    beq $v0, $zero, .L800B26D4
     addu $a0, $s0, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    addu $a1, $s2, $zero
    lw $a3, 0x2C($v0)
    jal WriteAiVariable
     addu $a2, $s3, $zero
.L800B26D4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B26B0
     sllv $v0, $s4, $s0
    j .L800B29F8
     nop
.L800B26EC:
    lw $a0, 0x0($v1)
    lw $a3, 0x2C($v1)
    jal WriteAiVariable
     addu $a1, $s2, $zero
    j .L800B29F8
     nop
.L800B2704:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $a0, %hi(aiSelfMask)
    lhu $a0, %lo(aiSelfMask)($a0)
    jal GetHighestBit
     nop
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $v0, $v0, 16
    lh $a1, 0x2C($v1)
    lh $a2, 0x54($v1)
    jal QueueAiAction
     sra $a0, $v0, 16
    j .L800B29F8
     nop
.L800B2748:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    lui $v1, %hi(aiScript)
    lw $v1, %lo(aiScript)($v1)
    lw $a0, 0x4($v0)
    lui $a1, %hi(aiMessageValues)
    addiu $a1, $a1, %lo(aiMessageValues)
    jal MakeBattleMessage
     addu $a0, $v1, $a0
    ori $a1, $zero, 0x21
    addiu $v0, $v0, 0x100
    lui $v1, %hi(aiMachine)
    lw $v1, %lo(aiMachine)($v1)
    sll $v0, $v0, 16
    lh $a0, 0x0($v1)
    jal QueueAiAction
     sra $a2, $v0, 16
    lui $a1, %hi(aiMachine)
    lw $a1, %lo(aiMachine)($a1)
    nop
    lw $v1, 0x4($a1)
    lui $a2, %hi(aiScript)
    lw $a2, %lo(aiScript)($a2)
    addiu $v0, $v1, 0x1
    addu $v1, $a2, $v1
    sw $v0, 0x4($a1)
    lbu $a0, 0x0($v1)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800B29F8
     ori $a3, $zero, 0xFF
    addiu $v0, $a0, 0x16
.L800B27C8:
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L800B27E8
     nop
    lw $v0, 0x4($a1)
    nop
    addiu $v0, $v0, 0x2
    sw $v0, 0x4($a1)
.L800B27E8:
    lw $v1, 0x4($a1)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a2, $v1
    sw $v0, 0x4($a1)
    lbu $a0, 0x0($v1)
    nop
    bne $a0, $a3, .L800B27C8
     addiu $v0, $a0, 0x16
    j .L800B29F8
     nop
.L800B2814:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    addu $s1, $zero, $zero
.L800B2828:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v0, 0x54($v0)
    sllv $v1, $s4, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L800B2888
     addu $s0, $zero, $zero
.L800B2848:
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v1, 0x2C($v0)
    sllv $v0, $s4, $s0
    and $v1, $v1, $v0
    beq $v1, $zero, .L800B2870
     addu $a0, $s0, $zero
    jal ReplaceActor
     addu $a1, $s1, $zero
.L800B2870:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B2848
     nop
    j .L800B29F8
     nop
.L800B2888:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L800B2828
     nop
    j .L800B29F8
     nop
.L800B28A0:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x2C($v0)
    lw $a1, 0x54($v0)
    jal MoveAiSavedByte
     nop
    j .L800B29F8
     nop
.L800B28D4:
    jal PopAiOperand
     ori $a0, $zero, 0x1
    jal PopAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $a0, 0x2C($v0)
    lw $a1, 0x54($v0)
    jal MarkElementReactions
     addu $a2, $zero, $zero
    j .L800B29F8
     nop
.L800B2908:
    lui $a0, %hi(aiMachine)
    lw $a0, %lo(aiMachine)($a0)
    nop
    lw $v0, 0x10($a0)
    nop
    beq $v0, $zero, .L800B2934
     nop
    beq $v0, $s4, .L800B29E8
     nop
    j .L800B29F8
     nop
.L800B2934:
    lw $v0, 0x4($a0)
    lui $a1, %hi(aiScript)
    lw $a1, %lo(aiScript)($a1)
    addiu $v1, $v0, 0x1
    addu $v0, $a1, $v0
    sw $v1, 0x4($a0)
    lbu $s2, 0x0($v0)
    addu $v1, $a1, $v1
    sw $v1, 0x10($sp)
    lw $v1, 0x4($a0)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a1, $v1
    sw $v0, 0x4($a0)
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B29A0
     nop
.L800B297C:
    lw $v0, 0x4($a0)
    nop
    addiu $v1, $v0, 0x1
    addu $v0, $a1, $v0
    sw $v1, 0x4($a0)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800B297C
     nop
.L800B29A0:
    beq $s2, $zero, .L800B29F8
     addu $s0, $zero, $zero
    addiu $s1, $sp, 0x10
.L800B29AC:
    jal PopAiOperand
     addu $a0, $zero, $zero
    jal SpreadAiOperand
     addu $a0, $zero, $zero
    lui $v0, %hi(aiMachine)
    lw $v0, %lo(aiMachine)($v0)
    nop
    lw $v0, 0x2C($v0)
    addiu $s0, $s0, 0x1
    sw $v0, 0x4($s1)
    slt $v0, $s0, $s2
    bne $v0, $zero, .L800B29AC
     addiu $s1, $s1, 0x4
    j .L800B29F8
     nop
.L800B29E8:
    jal PopAiOperand
     ori $a0, $zero, 0x1
.L800B29F0:
    jal PopAiOperand
     addu $a0, $zero, $zero
.L800B29F8:
    beq $s6, $zero, .L800B1DA0
     nop
    lw $ra, 0x17C($sp)
    lw $s6, 0x178($sp)
    lw $s5, 0x174($sp)
    lw $s4, 0x170($sp)
    lw $s3, 0x16C($sp)
    lw $s2, 0x168($sp)
    lw $s1, 0x164($sp)
    lw $s0, 0x160($sp)
    addiu $sp, $sp, 0x180
    jr $ra
     nop

# @table battle 800A0538 D_800A0538
.section .rodata.D_800A0538, "a", @progbits
.globl D_800A0538
D_800A0538:
    .word .L800B1E08
    .word .L800B1EAC
    .word .L800B29F8
    .word .L800B1ECC
    .word .L800B1FC0
    .word .L800B2074
    .word .L800B2154
    .word .L800B223C
    .word .L800B235C
    .word .L800B2610
    .word .L800B2908

# @table battle 800A0568 D_800A0568
.section .rodata.D_800A0568, "a", @progbits
.globl D_800A0568
D_800A0568:
    .word .L800B2274
    .word .L800B22B4
    .word .L800B2308
    .word .L800B2324
    .word .L800B29F0
    .word .L800B232C

# @table battle 800A0580 D_800A0580
.section .rodata.D_800A0580, "a", @progbits
.globl D_800A0580
D_800A0580:
    .word .L800B2394
    .word .L800B2424
    .word .L800B23F0
    .word .L800B2440
    .word .L800B24A4
    .word .L800B252C
    .word .L800B25B8
    .word .L800B25E8

# @table battle 800A05A0 D_800A05A0
.section .rodata.D_800A05A0, "a", @progbits
.globl D_800A05A0
D_800A05A0:
    .word .L800B2648
    .word .L800B29F0
    .word .L800B2704
    .word .L800B2748
    .word .L800B2814
    .word .L800B28A0
    .word .L800B28D4
