# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D1F20 AddItemOpcode
# WHAT IT DOES: Opcode 58, stitm: puts a number of one item into the stock.
# HOW: The number goes above the item's nine bits.
# Entry: nothing. Exit: goes on.
.section .text.AddItemOpcode, "ax", @progbits
.globl AddItemOpcode
AddItemOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1F4C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E48)
    addiu $a0, $a0, %lo(D_800A0E48)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D1F4C:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFF
    jal ReadFieldArgumentWord
     sll $s0, $s0, 9
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    nop
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800D1F98
     or $s0, $s0, $v0
    lui $a0, %hi(D_800A0E50)
    addiu $a0, $a0, %lo(D_800A0E50)
    andi $a1, $s0, 0xFFFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D1F98:
    jal AddItem
     andi $a0, $s0, 0xFFFF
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D1FDC TakeItemOpcode
# WHAT IT DOES: Opcode 59, dlitm: takes a number of one item out of the stock.
# HOW: The number goes above the item's nine bits.
# Entry: nothing. Exit: goes on.
.section .text.TakeItemOpcode, "ax", @progbits
.globl TakeItemOpcode
TakeItemOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2008
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E58)
    addiu $a0, $a0, %lo(D_800A0E58)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D2008:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFF
    jal ReadFieldArgumentWord
     sll $s0, $s0, 9
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    nop
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800D2054
     or $s0, $s0, $v0
    lui $a0, %hi(D_800A0E60)
    addiu $a0, $a0, %lo(D_800A0E60)
    andi $a1, $s0, 0xFFFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D2054:
    jal TakeItem
     andi $a0, $s0, 0xFFFF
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D2098 CountItemOpcode
# WHAT IT DOES: Opcode 5A, ckitm: puts into a variable how many of an item there are.
# HOW: The count is the upper part of the stock's entry.
# Entry: nothing. Exit: goes on.
.section .text.CountItemOpcode, "ax", @progbits
.globl CountItemOpcode
CountItemOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D20C4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0E68)
    addiu $a0, $a0, %lo(D_800A0E68)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D20C4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    jal FindItem
     andi $a0, $v0, 0xFFFF
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    nop
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800D2104
     addu $s0, $v0, $zero
    lui $a0, %hi(D_800A0E70)
    addiu $a0, $a0, %lo(D_800A0E70)
    andi $a1, $s0, 0xFFFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D2104:
    andi $v1, $s0, 0xFFFF
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L800D2118
     ori $a0, $zero, 0x2
    addu $s0, $zero, $zero
.L800D2118:
    ori $a1, $zero, 0x4
    andi $a2, $s0, 0xFFFF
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
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D2164 SpecialOpcode
# WHAT IT DOES: Opcode 0F, spcal: does one of eleven rarer actions.
# HOW: The first byte says which: hide the pointing hand, write a character's name into the variables, read or set the
#      speed of the messages, give all materia or all items, lock battles or movies, name a character, clear the
#      variables, or take all items away. The place for a name is the start of a bank of variables. Any other number is
#      skipped. In the Japanese release the four that give or take everything or clear the variables do nothing.
# Entry: nothing. Exit: goes on.
.section .text.SpecialOpcode, "ax", @progbits
.globl SpecialOpcode
SpecialOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2190
     sw $s0, 0x28($sp)
    lui $a0, %hi(D_800A0E78)
    addiu $a0, $a0, %lo(D_800A0E78)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D2190:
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
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    addiu $v1, $v0, -0xF5
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800D2734
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0EE4)
    addiu $at, $at, %lo(D_800A0EE4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D21F8:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2220
     addu $s0, $zero, $zero
    lui $a0, %hi(D_800A0E80)
    addiu $a0, $a0, %lo(D_800A0E80)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D2220:
    ori $a0, $s0, 0xC600
.L800D2224:
    jal TakeItem
     andi $a0, $a0, 0xFFFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x200
    bne $v0, $zero, .L800D2224
     ori $a0, $s0, 0xC600
    j .L800D2480
     nop
.L800D2244:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D226C
     nop
    lui $a0, %hi(D_800A0E88)
    addiu $a0, $a0, %lo(D_800A0E88)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D226C:
    jal ResetSavedVars
     nop
    j .L800D2480
     nop
.L800D227C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D22A4
     nop
    lui $a0, %hi(D_800A0E90)
    addiu $a0, $a0, %lo(D_800A0E90)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D22A4:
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
    j .L800D277C
     addiu $v1, $v1, 0x4
.L800D230C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2334
     nop
    lui $a0, %hi(D_800A0E98)
    addiu $a0, $a0, %lo(D_800A0E98)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800D2334:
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
    j .L800D2780
     addu $v0, $zero, $zero
.L800D2380:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D23A8
     nop
    lui $a0, %hi(D_800A0EA0)
    addiu $a0, $a0, %lo(D_800A0EA0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800D23A8:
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
    j .L800D2780
     addu $v0, $zero, $zero
.L800D23F4:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D241C
     addu $s0, $zero, $zero
    lui $a0, %hi(D_800A0EA8)
    addiu $a0, $a0, %lo(D_800A0EA8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D241C:
    ori $a0, $s0, 0xC600
.L800D2420:
    jal AddItem
     andi $a0, $a0, 0xFFFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x200
    bne $v0, $zero, .L800D2420
     ori $a0, $s0, 0xC600
    j .L800D2480
     nop
.L800D2440:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2468
     addu $s0, $zero, $zero
    lui $a0, %hi(D_800A0EB0)
    addiu $a0, $a0, %lo(D_800A0EB0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D2468:
    jal AddMateria
     addu $a0, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x50
    bne $v0, $zero, .L800D2468
     nop
.L800D2480:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    j .L800D2780
     sh $a0, 0x0($v1)
.L800D24AC:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D24D8
     ori $a0, $zero, 0x4
    lui $a0, %hi(D_800A0EB8)
    addiu $a0, $a0, %lo(D_800A0EB8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x4
.L800D24D8:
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
    j .L800D277C
     addiu $v1, $v1, 0x4
.L800D2514:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2540
     ori $a0, $zero, 0x4
    lui $a0, %hi(D_800A0EC0)
    addiu $a0, $a0, %lo(D_800A0EC0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x4
.L800D2540:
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
    j .L800D277C
     addiu $v1, $v1, 0x4
.L800D2580:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D25A8
     nop
    lui $a0, %hi(D_800A0EC8)
    addiu $a0, $a0, %lo(D_800A0EC8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D25A8:
    ori $a0, $zero, 0x3
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
    jal GetCharacterName
     andi $a0, $v0, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addu $a2, $v0, $zero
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
    beq $a0, $v0, .L800D263C
     addu $a1, $zero, $zero
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L800D2620
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L800D2640
     andi $a0, $v1, 0xFFFF
    j .L800D2648
     nop
.L800D2620:
    ori $v0, $zero, 0xD
    beq $a0, $v0, .L800D2638
     ori $v0, $zero, 0xF
    bne $a0, $v0, .L800D2648
     andi $a0, $v1, 0xFFFF
    ori $a1, $zero, 0x100
.L800D2638:
    addiu $a1, $a1, 0x100
.L800D263C:
    addiu $a1, $a1, 0x100
.L800D2640:
    addiu $a1, $a1, 0x100
    andi $a0, $v1, 0xFFFF
.L800D2648:
    blez $a0, .L800D267C
     addu $s0, $zero, $zero
    andi $a3, $a1, 0xFFFF
    lui $t0, %hi(savedVars)
    addiu $t0, $t0, %lo(savedVars)
.L800D265C:
    lbu $v0, 0x0($a2)
    addu $v1, $a3, $s0
    addiu $s0, $s0, 0x1
    addu $v1, $v1, $t0
    sb $v0, 0x0($v1)
    slt $v0, $s0, $a0
    bne $v0, $zero, .L800D265C
     addiu $a2, $a2, 0x1
.L800D267C:
    andi $v0, $a1, 0xFFFF
    addu $v0, $v0, $s0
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
    j .L800D277C
     addiu $v1, $v1, 0x6
.L800D26C0:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D26E8
     nop
    lui $a0, %hi(D_800A0ED0)
    addiu $a0, $a0, %lo(D_800A0ED0)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D26E8:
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
    j .L800D2780
     addu $v0, $zero, $zero
.L800D2734:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D275C
     nop
    lui $a0, %hi(D_800A0ED8)
    addiu $a0, $a0, %lo(D_800A0ED8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D275C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
.L800D277C:
    sh $v1, 0x0($a0)
.L800D2780:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table field 800A0EE4 D_800A0EE4
.section .rodata.D_800A0EE4, "a", @progbits
.globl D_800A0EE4
D_800A0EE4:
    .word .L800D26C0
    .word .L800D2580
    .word .L800D2514
    .word .L800D24AC
    .word .L800D2440
    .word .L800D23F4
    .word .L800D2380
    .word .L800D230C
    .word .L800D227C
    .word .L800D2244
    .word .L800D21F8

# @routine field 800D2794 SetLayerSpeedOpcode
# WHAT IT DOES: Opcode 2D, bgscr: lets a far layer of the background move by itself.
# HOW: The first argument is the layer, 2 for the third and 3 for the fourth; then come the two speeds.
# Entry: nothing. Exit: goes on.
.section .text.SetLayerSpeedOpcode, "ax", @progbits
.globl SetLayerSpeedOpcode
SetLayerSpeedOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D27BC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0F10)
    addiu $a0, $a0, %lo(D_800A0F10)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D27BC:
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
    lbu $v1, 0x2($v0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D280C
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800D2840
     ori $a0, $zero, 0x1
    j .L800D2870
     nop
.L800D280C:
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
    j .L800D2870
     sh $v0, 0xA8($v1)
.L800D2840:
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
.L800D2870:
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

# @routine field 800D28A8 SetLayerDepthOpcode
# WHAT IT DOES: Opcode 2C, bgdph: sets the depth of a far layer of the background.
# HOW: The first argument is the layer, 2 for the third and 3 for the fourth.
# Entry: nothing. Exit: goes on.
.section .text.SetLayerDepthOpcode, "ax", @progbits
.globl SetLayerDepthOpcode
SetLayerDepthOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D28D0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0F18)
    addiu $a0, $a0, %lo(D_800A0F18)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D28D0:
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
    lbu $v1, 0x2($v0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D2920
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800D293C
     ori $a0, $zero, 0x1
    j .L800D2954
     nop
.L800D2920:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    j .L800D2954
     sh $v0, 0xB0($v1)
.L800D293C:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sh $v0, 0xAE($v1)
.L800D2954:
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

# @routine field 800D298C AddMateriaOpcode
# WHAT IT DOES: Opcode 5B, smtra: puts a piece of materia into the stock.
# HOW: The four arguments make one word: the kind and its AP. The variables note 1
#      when there was no place for it.
# Entry: nothing. Exit: goes on.
.section .text.AddMateriaOpcode, "ax", @progbits
.globl AddMateriaOpcode
AddMateriaOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D29B8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F20)
    addiu $a0, $a0, %lo(D_800A0F20)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800D29B8:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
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
    bne $v0, $v1, .L800D2A2C
     ori $v0, $zero, 0x1
    lui $at, %hi(D_8009D5A7)
    sb $zero, %lo(D_8009D5A7)($at)
    j .L800D2A34
     nop
.L800D2A2C:
    lui $at, %hi(D_8009D5A7)
    sb $v0, %lo(D_8009D5A7)($at)
.L800D2A34:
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

# @routine field 800D2A70 TakeMateriaOpcode
# WHAT IT DOES: Opcode 5C, dmtra: is meant to take a piece of materia out of the stock.
# HOW: Hands the word and a number to TakeMateria, which is empty, so nothing happens.
# Entry: nothing. Exit: goes on.
.section .text.TakeMateriaOpcode, "ax", @progbits
.globl TakeMateriaOpcode
TakeMateriaOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2A9C
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0F28)
    addiu $a0, $a0, %lo(D_800A0F28)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x7
.L800D2A9C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x3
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

# @routine field 800D2B60 CountMateriaOpcode
# WHAT IT DOES: Opcode 5D, cmtra: is meant to count a kind of materia in the stock.
# HOW: Hands the word and a byte to CountMateria, which is empty, and puts what is left in the result's register into
#      a variable.
# Entry: nothing. Exit: goes on.
.section .text.CountMateriaOpcode, "ax", @progbits
.globl CountMateriaOpcode
CountMateriaOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D2B8C
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0F30)
    addiu $a0, $a0, %lo(D_800A0F30)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D2B8C:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x4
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
