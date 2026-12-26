# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CB378 AddItemOpcode
# WHAT IT DOES: Opcode 58, stitm: puts a number of one item into the stock.
# HOW: The number goes above the item's nine bits.
# Entry: nothing. Exit: goes on.
.section .text.AddItemOpcode, "ax", @progbits
.globl AddItemOpcode
AddItemOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFF
    jal ReadFieldArgumentWord
     sll $s0, $s0, 9
    or $s0, $s0, $v0
    jal AddItem
     andi $a0, $s0, 0xFFFF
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

# @routine field 800CB3EC TakeItemOpcode
# WHAT IT DOES: Opcode 59, dlitm: takes a number of one item out of the stock.
# HOW: The number goes above the item's nine bits.
# Entry: nothing. Exit: goes on.
.section .text.TakeItemOpcode, "ax", @progbits
.globl TakeItemOpcode
TakeItemOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFF
    jal ReadFieldArgumentWord
     sll $s0, $s0, 9
    or $s0, $s0, $v0
    jal TakeItem
     andi $a0, $s0, 0xFFFF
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

# @routine field 800CB460 CountItemOpcode
# WHAT IT DOES: Opcode 5A, ckitm: puts into a variable how many of an item there are.
# HOW: The count is the upper part of the stock's entry.
# Entry: nothing. Exit: goes on.
.section .text.CountItemOpcode, "ax", @progbits
.globl CountItemOpcode
CountItemOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    jal FindItem
     andi $a0, $v0, 0xFFFF
    addu $a2, $v0, $zero
    andi $v1, $a2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L800CB494
     ori $a0, $zero, 0x2
    addu $a2, $zero, $zero
.L800CB494:
    ori $a1, $zero, 0x4
    andi $a2, $a2, 0xFFFF
    jal WriteFieldVariableByte
     srl $a2, $a2, 9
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

# @routine field 800CB4DC SpecialOpcode
# WHAT IT DOES: Opcode 0F, spcal: does one of eleven rarer actions.
# HOW: The first byte says which: hide the pointing hand, write a character's name into the variables, read or set the
#      speed of the messages, give all materia or all items, lock battles or movies, name a character, clear the
#      variables, or take all items away. The place for a name is the start of a bank of variables. Any other number is
#      skipped. In the Japanese release the four that give or take everything or clear the variables do nothing.
# Entry: nothing. Exit: goes on.
.section .text.SpecialOpcode, "ax", @progbits
.globl SpecialOpcode
SpecialOpcode:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sw $ra, 0x20($sp)
    sll $v0, $v0, 1
    addu $a0, $v0, $v1
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x1($v0)
    nop
    addiu $v1, $v0, -0xF5
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800CB858
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0468)
    addiu $at, $at, %lo(D_800A0468)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CB544:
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
    lbu $a0, 0x2($v0)
    lbu $a1, 0x3($v0)
    jal SetCharacterNameFromText
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    j .L800CB864
     addiu $v1, $v1, 0x4
.L800CB5AC:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    nop
    addu $a1, $a1, $v1
    lhu $v1, 0x0($a0)
    lbu $a1, 0x2($a1)
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lui $at, %hi(moviesLocked)
    sb $a1, %lo(moviesLocked)($at)
    j .L800CB868
     addu $v0, $zero, $zero
.L800CB5F8:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    nop
    addu $a1, $a1, $v1
    lhu $v1, 0x0($a0)
    lbu $a1, 0x2($a1)
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lui $at, %hi(battles_are_off)
    sb $a1, %lo(battles_are_off)($at)
    j .L800CB868
     addu $v0, $zero, $zero
.L800CB644:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    j .L800CB868
     sh $a0, 0x0($v1)
.L800CB670:
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nor $v0, $zero, $v0
    lui $at, %hi(fieldMessageSpeed)
    sb $v0, %lo(fieldMessageSpeed)($at)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    j .L800CB864
     addiu $v1, $v1, 0x4
.L800CB6B0:
    ori $a0, $zero, 0x4
    lui $a2, %hi(fieldMessageSpeed)
    lbu $a2, %lo(fieldMessageSpeed)($a2)
    ori $a1, $zero, 0x3
    nor $a2, $zero, $a2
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
    j .L800CB864
     addiu $v1, $v1, 0x4
.L800CB6F4:
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    jal GetCharacterName
     andi $a0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addu $a3, $v0, $zero
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    addu $v1, $v1, $a0
    lbu $v0, 0x2($v1)
    lbu $v1, 0x5($v1)
    andi $a0, $v0, 0xF
    ori $v0, $zero, 0xB
    beq $a0, $v0, .L800CB788
     addu $a1, $zero, $zero
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L800CB76C
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L800CB78C
     andi $a2, $v1, 0xFFFF
    j .L800CB794
     nop
.L800CB76C:
    ori $v0, $zero, 0xD
    beq $a0, $v0, .L800CB784
     ori $v0, $zero, 0xF
    bne $a0, $v0, .L800CB794
     andi $a2, $v1, 0xFFFF
    ori $a1, $zero, 0x100
.L800CB784:
    addiu $a1, $a1, 0x100
.L800CB788:
    addiu $a1, $a1, 0x100
.L800CB78C:
    addiu $a1, $a1, 0x100
    andi $a2, $v1, 0xFFFF
.L800CB794:
    blez $a2, .L800CB7C8
     addu $a0, $zero, $zero
    andi $t0, $a1, 0xFFFF
    lui $t1, %hi(savedVars)
    addiu $t1, $t1, %lo(savedVars)
.L800CB7A8:
    lbu $v0, 0x0($a3)
    addu $v1, $t0, $a0
    addiu $a0, $a0, 0x1
    addu $v1, $v1, $t1
    sb $v0, 0x0($v1)
    slt $v0, $a0, $a2
    bne $v0, $zero, .L800CB7A8
     addiu $a3, $a3, 0x1
.L800CB7C8:
    andi $v0, $a1, 0xFFFF
    addu $v0, $v0, $a0
    ori $v1, $zero, 0xFF
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    j .L800CB864
     addiu $v1, $v1, 0x6
.L800CB80C:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    nop
    addu $a1, $a1, $v1
    lhu $v1, 0x0($a0)
    lbu $a1, 0x2($a1)
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lui $at, %hi(pointerHidden)
    sb $a1, %lo(pointerHidden)($at)
    j .L800CB868
     addu $v0, $zero, $zero
.L800CB858:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
.L800CB864:
    sh $v1, 0x0($a0)
.L800CB868:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table field 800A0468 D_800A0468
.section .rodata.D_800A0468, "a", @progbits
.globl D_800A0468
D_800A0468:
    .word .L800CB80C
    .word .L800CB6F4
    .word .L800CB6B0
    .word .L800CB670
    .word .L800CB644
    .word .L800CB644
    .word .L800CB5F8
    .word .L800CB5AC
    .word .L800CB544
    .word .L800CB644
    .word .L800CB644

# @routine field 800CB878 SetLayerSpeedOpcode
# WHAT IT DOES: Opcode 2D, bgscr: lets a far layer of the background move by itself.
# HOW: The first argument is the layer, 2 for the third and 3 for the fourth; then come the two speeds.
# Entry: nothing. Exit: goes on.
.section .text.SetLayerSpeedOpcode, "ax", @progbits
.globl SetLayerSpeedOpcode
SetLayerSpeedOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CB8CC
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800CB900
     ori $a0, $zero, 0x1
    j .L800CB930
     nop
.L800CB8CC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentWord
     sh $v0, 0xA6($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    j .L800CB930
     sh $v0, 0xA8($v1)
.L800CB900:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x5
    jal ReadFieldArgumentWord
     sh $v0, 0xAA($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sh $v0, 0xAC($v1)
.L800CB930:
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
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CB968 SetLayerDepthOpcode
# WHAT IT DOES: Opcode 2C, bgdph: sets the depth of a far layer of the background.
# HOW: The first argument is the layer, 2 for the third and 3 for the fourth.
# Entry: nothing. Exit: goes on.
.section .text.SetLayerDepthOpcode, "ax", @progbits
.globl SetLayerDepthOpcode
SetLayerDepthOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CB9BC
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800CB9D8
     ori $a0, $zero, 0x1
    j .L800CB9F0
     nop
.L800CB9BC:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    j .L800CB9F0
     sh $v0, 0xB0($v1)
.L800CB9D8:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sh $v0, 0xAE($v1)
.L800CB9F0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBA28 AddMateriaOpcode
# WHAT IT DOES: Opcode 5B, smtra: puts a piece of materia into the stock.
# HOW: The four arguments make one word: the kind and its AP. The variables note 1
#      when there was no place for it.
# Entry: nothing. Exit: goes on.
.section .text.AddMateriaOpcode, "ax", @progbits
.globl AddMateriaOpcode
AddMateriaOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x10($sp)
    andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $s0, $s0, $v0
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 16
    or $s0, $s0, $v0
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
    sll $v0, $v0, 24
    jal AddMateria
     or $a0, $s0, $v0
    addiu $v1, $zero, -0x1
    bne $v0, $v1, .L800CBAA8
     ori $v0, $zero, 0x1
    lui $at, %hi(D_8009CBF7)
    sb $zero, %lo(D_8009CBF7)($at)
    j .L800CBAB0
     nop
.L800CBAA8:
    lui $at, %hi(D_8009CBF7)
    sb $v0, %lo(D_8009CBF7)($at)
.L800CBAB0:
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CBAEC TakeMateriaOpcode
# WHAT IT DOES: Opcode 5C, dmtra: is meant to take a piece of materia out of the stock.
# HOW: Hands the word and a number to TakeMateria, which is empty, so nothing happens.
# Entry: nothing. Exit: goes on.
.section .text.TakeMateriaOpcode, "ax", @progbits
.globl TakeMateriaOpcode
TakeMateriaOpcode:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x3
    sw $ra, 0x1C($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x18($sp)
    andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $s0, $s0, $v0
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 16
    or $s0, $s0, $v0
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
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
    sll $v0, $v0, 24
    addu $v1, $v1, $a0
    lbu $a1, 0x7($v1)
    jal TakeMateria
     or $a0, $s0, $v0
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x8
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CBBBC CountMateriaOpcode
# WHAT IT DOES: Opcode 5D, cmtra: is meant to count a kind of materia in the stock.
# HOW: Hands the word and a byte to CountMateria, which is empty, and puts what is left in the result's register into
#      a variable.
# Entry: nothing. Exit: goes on.
.section .text.CountMateriaOpcode, "ax", @progbits
.globl CountMateriaOpcode
CountMateriaOpcode:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x4
    sw $ra, 0x1C($sp)
    jal ReadFieldArgumentByte
     sw $s0, 0x18($sp)
    andi $s0, $v0, 0xFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x5
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $s0, $s0, $v0
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x6
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 16
    or $s0, $s0, $v0
    ori $a0, $zero, 0x4
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x7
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
    sll $v0, $v0, 24
    addu $v1, $v1, $a0
    lbu $a1, 0x8($v1)
    jal CountMateria
     or $a0, $s0, $v0
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0x9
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
    addiu $v1, $v1, 0xA
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
