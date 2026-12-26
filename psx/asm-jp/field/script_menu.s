# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CBC9C OpenMenuOpcode
# WHAT IT DOES: Opcode 49, menu: opens a menu and waits until it is left.
# HOW: Closes the windows and asks the main loop for the menu. The main menu itself is not waited for: its opcode is
#      left behind at once. When a menu is left, the party of the field is brought in line with the menu's.
# Entry: nothing. Exit: the turn is over until the request is carried out.
.section .text.OpenMenuOpcode, "ax", @progbits
.globl OpenMenuOpcode
OpenMenuOpcode:
    lui $a3, %hi(fieldState)
    lw $a3, %lo(fieldState)($a3)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    lbu $a1, 0x1($a3)
    nop
    bne $a1, $zero, .L800CBD68
     ori $a0, $zero, 0x2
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
    ori $a1, $zero, 0x3
    jal ReadFieldArgumentByte
     sb $v0, 0x1($a3)
    ori $v1, $zero, 0x1
    lui $at, %hi(closeWindowsPending)
    sb $v1, %lo(closeWindowsPending)($at)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    andi $v0, $v0, 0xFF
    sh $v0, 0x2($v1)
    lw $v0, 0x0($v1)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    sh $zero, 0x26($v1)
    addiu $v1, $zero, -0x100
    and $v0, $v0, $v1
    ori $v1, $zero, 0x900
    bne $v0, $v1, .L800CBE14
     ori $v0, $zero, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    j .L800CBE10
     sh $v0, 0x0($v1)
.L800CBD68:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $a0, $v0, $v1
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a2, $v0, $v1
    lbu $v1, 0x2($a2)
    nop
    bne $a1, $v1, .L800CBDE0
     ori $v0, $zero, 0x14
    lh $v1, 0x26($a3)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800CBE10
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($a0)
    sb $zero, 0x1($a3)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    jal SyncFieldParty
     sh $zero, 0x26($v0)
    j .L800CBE14
     addu $v0, $zero, $zero
.L800CBDE0:
    bne $v1, $v0, .L800CBE14
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x4
    bne $a1, $v0, .L800CBE14
     ori $v0, $zero, 0x1
    lbu $v0, 0x2($a2)
    nop
    sb $v0, 0x1($a3)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sh $zero, 0x26($v0)
.L800CBE10:
    ori $v0, $zero, 0x1
.L800CBE14:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CBE28 SwitchMenuOpcode
# WHAT IT DOES: Opcode 4A, menu: keeps the player from opening the menu, or lets him.
# HOW: Puts the argument in the state of the field; 0 lets him.
# Entry: nothing. Exit: goes on.
.section .text.SwitchMenuOpcode, "ax", @progbits
.globl SwitchMenuOpcode
SwitchMenuOpcode:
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
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    nop
    sb $v0, 0x34($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800CBEA4 GetPartyCharacterOpcode
# WHAT IT DOES: Opcode 74, getpc: puts a member of the party into a variable.
# HOW: The argument is the place in the menu's party. A place over 2 leaves the variable alone.
# Entry: nothing. Exit: goes on.
.section .text.GetPartyCharacterOpcode, "ax", @progbits
.globl GetPartyCharacterOpcode
GetPartyCharacterOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x2($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800CBF0C
     ori $a0, $zero, 0x2
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x3
.L800CBF0C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CBF48 SetMessageVariableOpcode
# WHAT IT DOES: Opcode 41, mpara: names a variable of one byte for a number in a window's text.
# HOW: Keeps the variable's bank and its place there. The arguments are the window and which of its eight numbers.
# Entry: nothing. Exit: goes on.
.section .text.SetMessageVariableOpcode, "ax", @progbits
.globl SetMessageVariableOpcode
SetMessageVariableOpcode:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x2($v0)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    lui $a2, %hi(messageVarBank)
    addiu $a2, $a2, %lo(messageVarBank)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $a0, $s0, 3
    sll $v1, $v1, 1
    addu $a0, $a0, $a2
    addu $a0, $a0, $v0
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $s0, $s0, 4
    addu $v1, $v1, $a1
    lui $a1, %hi(messageVarPlace)
    addiu $a1, $a1, %lo(messageVarPlace)
    lbu $v1, 0x1($v1)
    addu $s0, $s0, $a1
    andi $v1, $v1, 0xF
    sb $v1, 0x0($a0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lhu $a1, 0x0($a0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 1
    addu $v1, $v1, $a1
    lbu $v1, 0x4($v1)
    addu $v0, $v0, $s0
    sh $v1, 0x0($v0)
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x5
    sh $v1, 0x0($a0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CC048 SetMessageVariableWideOpcode
# WHAT IT DOES: Opcode 42, mpra2: names a variable for a number in a window's text, its place two bytes long.
# HOW: As SetMessageVariableOpcode; the low byte of the place comes first.
# Entry: nothing. Exit: goes on.
.section .text.SetMessageVariableWideOpcode, "ax", @progbits
.globl SetMessageVariableWideOpcode
SetMessageVariableWideOpcode:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x2($v0)
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    andi $v0, $v0, 0xFF
    lui $a2, %hi(messageVarBank)
    addiu $a2, $a2, %lo(messageVarBank)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $a0, $s0, 3
    sll $v1, $v1, 1
    addu $a0, $a0, $a2
    addu $a0, $a0, $v0
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $s0, $s0, 4
    addu $v1, $v1, $a1
    lui $a1, %hi(messageVarPlace)
    addiu $a1, $a1, %lo(messageVarPlace)
    lbu $v1, 0x1($v1)
    addu $s0, $s0, $a1
    andi $v1, $v1, 0xF
    sb $v1, 0x0($a0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 1
    addu $v1, $a1, $v1
    lbu $a2, 0x4($v1)
    addu $v0, $v0, $s0
    sh $a2, 0x0($v0)
    lhu $v1, 0x0($a0)
    nop
    addu $a1, $a1, $v1
    lbu $v1, 0x5($a1)
    nop
    sll $v1, $v1, 8
    or $a2, $a2, $v1
    sh $a2, 0x0($v0)
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CC168 SineOpcode
# WHAT IT DOES: Opcode D4, sin: works out a sine.
# HOW: The variable gets (sine of the first argument * the second + the third) / 4096; a sine of 4096 is one.
# Entry: nothing. Exit: goes on.
.section .text.SineOpcode, "ax", @progbits
.globl SineOpcode
SineOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
    sll $v0, $v0, 16
    jal rsin
     sra $a0, $v0, 16
    addu $s0, $v0, $zero
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $s0, $v0
    ori $a0, $zero, 0x3
    mflo $s0
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $s0, $s0, $v0
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x9
    sll $s0, $s0, 4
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
    addiu $v1, $v1, 0xA
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CC214 CosineOpcode
# WHAT IT DOES: Opcode D5, cos: works out a cosine.
# HOW: As SineOpcode.
# Entry: nothing. Exit: goes on.
.section .text.CosineOpcode, "ax", @progbits
.globl CosineOpcode
CosineOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
    sll $v0, $v0, 16
    jal rcos
     sra $a0, $v0, 16
    addu $s0, $v0, $zero
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $s0, $v0
    ori $a0, $zero, 0x3
    mflo $s0
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $s0, $s0, $v0
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x9
    sll $s0, $s0, 4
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
    addiu $v1, $v1, 0xA
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
