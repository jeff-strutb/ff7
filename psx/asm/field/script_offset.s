# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C8B98 ShiftModelOpcode
# WHAT IT DOES: Opcode C3, ofstd, ofstl and ofstc: shifts the drawn model of the entity to an offset.
# HOW: The third byte says how: 0 at once, 1 in even steps, 2 with a slow start and end. The program makes the steps.
# Entry: nothing. Exit: goes on.
.section .text.ShiftModelOpcode, "ax", @progbits
.globl ShiftModelOpcode
ShiftModelOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C8F2C
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C8C68
     sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x3($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C8C48
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C8C24
     nop
    beq $v1, $zero, .L800C8C38
     nop
    j .L800C8C68
     nop
.L800C8C24:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C8C58
     nop
    j .L800C8C68
     nop
.L800C8C38:
    lui $a0, %hi(D_800A09CC)
    addiu $a0, $a0, %lo(D_800A09CC)
    j .L800C8C60
     nop
.L800C8C48:
    lui $a0, %hi(D_800A09D4)
    addiu $a0, $a0, %lo(D_800A09D4)
    j .L800C8C60
     nop
.L800C8C58:
    lui $a0, %hi(D_800A09DC)
    addiu $a0, $a0, %lo(D_800A09DC)
.L800C8C60:
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C8C68:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x4
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0xA
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    jal ReadFieldArgumentWord
     sh $zero, 0x54($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    ori $a0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    ori $a1, $zero, 0x4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sh $v0, 0x52($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    ori $a0, $zero, 0x2
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    ori $a1, $zero, 0x6
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sh $v0, 0x44($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    ori $a0, $zero, 0x3
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    ori $a1, $zero, 0x8
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sh $v0, 0x4A($v1)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sh $v0, 0x50($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sll $a1, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $a0
    lbu $v1, 0x3($v1)
    addu $v0, $v0, $a2
    beq $v1, $zero, .L800C8E8C
     sb $v1, 0x56($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x40($v0)
    nop
    sh $v1, 0x42($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x46($v0)
    nop
    sh $v1, 0x48($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x4C($v0)
    j .L800C8F2C
     sh $v1, 0x4E($v0)
.L800C8E8C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x44($v0)
    nop
    sh $v1, 0x40($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x4A($v0)
    nop
    sh $v1, 0x46($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x50($v0)
    nop
    sh $v1, 0x4C($v0)
.L800C8F2C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0xC
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C8F64 WaitForShiftOpcode
# WHAT IT DOES: Opcode C4, ofstw: waits until the shift of the entity's drawn model has ended.
# HOW: Looks at the shift's mode, 0 for none and 3 for done, and clears it.
# Entry: nothing. Exit: goes on, or the turn is over while the shift runs.
.section .text.WaitForShiftOpcode, "ax", @progbits
.globl WaitForShiftOpcode
WaitForShiftOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C8F8C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09E4)
    addiu $a0, $a0, %lo(D_800A09E4)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800C8F8C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C8FC4
     sll $v0, $v1, 5
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C905C
     sll $a0, $a0, 1
.L800C8FC4:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x56($a0)
    nop
    beq $v1, $zero, .L800C8FF0
     ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C9070
     ori $v0, $zero, 0x1
.L800C8FF0:
    sb $zero, 0x56($a0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sh $zero, 0x54($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sh $zero, 0x52($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
.L800C905C:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
.L800C9070:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
