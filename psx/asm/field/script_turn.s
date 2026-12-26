# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C9080 WaitForTurnOpcode
# WHAT IT DOES: Opcode DE, turnw: waits until the entity's model has turned.
# HOW: Looks at the turn's mode, 0 for none and 3 for done, and clears a turn that is done.
# Entry: nothing. Exit: goes on, or the turn is over while the model still turns.
.section .text.WaitForTurnOpcode, "ax", @progbits
.globl WaitForTurnOpcode
WaitForTurnOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C91A8
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C90D4
     nop
    lui $a0, %hi(D_800A09EC)
    addiu $a0, $a0, %lo(D_800A09EC)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800C90D4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lbu $a1, 0x3B($v1)
    nop
    beq $a1, $zero, .L800C91A8
     ori $v0, $zero, 0x3
    bne $a1, $v0, .L800C91C8
     ori $v0, $zero, 0x1
    sb $zero, 0x3B($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x39($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
.L800C91A8:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
.L800C91C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C91D8 TurnToAngleOpcode
# WHAT IT DOES: Opcode B5, turn and turnc: turns the entity's model to a direction step by step.
# HOW: The arguments are the direction, which may lie outside 0 to 255 to choose the way round, the number of steps and
#      the mode, 1 for even steps or 2 for a slow start and end. The turn is set up in the first turn, or when the
#      arguments are others than those it runs with. The program makes the steps.
# Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
.section .text.TurnToAngleOpcode, "ax", @progbits
.globl TurnToAngleOpcode
TurnToAngleOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C9524
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C927C
     sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x5($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C925C
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C926C
     nop
    j .L800C927C
     nop
.L800C925C:
    lui $a0, %hi(D_800A09F4)
    addiu $a0, $a0, %lo(D_800A09F4)
    j .L800C9274
     nop
.L800C926C:
    lui $a0, %hi(D_800A09FC)
    addiu $a0, $a0, %lo(D_800A09FC)
.L800C9274:
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C927C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x3B($a0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C9350
     nop
    sb $zero, 0x3B($a0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x39($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    j .L800C9524
     nop
.L800C9350:
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    nop
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $a0, $v1, $a0
    lbu $v1, 0x3A($a0)
    nop
    beq $v1, $zero, .L800C9400
     addu $a2, $v0, $zero
    sll $v0, $a2, 16
    lh $v1, 0x3E($a0)
    sra $v0, $v0, 16
    bne $v0, $v1, .L800C9400
     sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a1, $v0, $v1
    lbu $v1, 0x3B($a0)
    lbu $v0, 0x5($a1)
    nop
    bne $v1, $v0, .L800C9400
     nop
    lbu $v1, 0x39($a0)
    lbu $v0, 0x4($a1)
    nop
    beq $v1, $v0, .L800C954C
     ori $v0, $zero, 0x1
.L800C9400:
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
    lbu $v1, 0x38($v0)
    nop
    sh $v1, 0x3C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $a0
    lhu $a0, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $a0
    lbu $v1, 0x5($v1)
    addu $v0, $v0, $a1
    sb $v1, 0x3B($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    sll $v1, $v1, 1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    lbu $v1, 0x4($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x39($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    j .L800C9548
     sh $a2, 0x3E($v0)
.L800C9524:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C954C
     sh $v1, 0x0($a0)
.L800C9548:
    ori $v0, $zero, 0x1
.L800C954C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C955C TurnToDirectionOpcode
# WHAT IT DOES: Opcode B4, turnl, turnr, trnlc and trnrc: turns the entity's model to a direction, with a way round.
# HOW: The arguments are the direction, the way round, the number of steps and the mode, 1 for even steps or 2 for a slow
#      start and end. The end lies above 255 or below 0 when the way asked for passes 0: way 0 goes up, way 1 down,
#      way 2 the shorter way. The program makes the steps.
# Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
.section .text.TurnToDirectionOpcode, "ax", @progbits
.globl TurnToDirectionOpcode
TurnToDirectionOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C99E8
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9628
     sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v1, $v0, $v1
    lbu $a0, 0x5($v1)
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C95E0
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C9604
     nop
    j .L800C9628
     nop
.L800C95E0:
    lbu $v0, 0x3($v1)
    lui $a0, %hi(D_800A0A0C)
    addiu $a0, $a0, %lo(D_800A0A0C)
    beq $v0, $zero, .L800C9620
     nop
    lui $a0, %hi(D_800A0A04)
    addiu $a0, $a0, %lo(D_800A0A04)
    j .L800C9620
     nop
.L800C9604:
    lbu $v0, 0x3($v1)
    lui $a0, %hi(D_800A0A1C)
    addiu $a0, $a0, %lo(D_800A0A1C)
    beq $v0, $zero, .L800C9620
     nop
    lui $a0, %hi(D_800A0A14)
    addiu $a0, $a0, %lo(D_800A0A14)
.L800C9620:
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C9628:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $a2, 0x3B($a0)
    ori $v0, $zero, 0x3
    bne $a2, $v0, .L800C96FC
     nop
    sb $zero, 0x3B($a0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x39($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    j .L800C99E8
     nop
.L800C96FC:
    lbu $v0, 0x3A($a0)
    nop
    beq $v0, $zero, .L800C9750
     sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a1, $v0, $v1
    lbu $v0, 0x5($a1)
    nop
    bne $a2, $v0, .L800C9750
     nop
    lbu $v1, 0x39($a0)
    lbu $v0, 0x4($a1)
    nop
    beq $v1, $v0, .L800C9A10
     ori $v0, $zero, 0x1
.L800C9750:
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
    lbu $v1, 0x38($v0)
    nop
    sh $v1, 0x3C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $a0
    lhu $a0, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a0
    lbu $v1, 0x5($v1)
    ori $a1, $zero, 0x2
    sb $v1, 0x3B($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    ori $a0, $zero, 0x2
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sll $v1, $v1, 1
    sll $v0, $a2, 5
    addu $v0, $v0, $a2
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a2, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    lbu $v1, 0x4($v1)
    addu $v0, $v0, $a2
    jal ReadFieldArgumentByte
     sb $v1, 0x39($v0)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    andi $v0, $v0, 0xFF
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $v0, 0x3E($v1)
    sll $v0, $a1, 1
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
    beq $v1, $v0, .L800C995C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C98C4
     nop
    beq $v1, $zero, .L800C99A4
     ori $v0, $zero, 0x1
    j .L800C9A10
     nop
.L800C98C4:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C9A10
     ori $v0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $v1, $a0
    lhu $a1, 0x3E($a2)
    lhu $a3, 0x3C($a2)
    nop
    subu $v1, $a1, $a3
    sll $v0, $v1, 16
    bgez $v0, .L800C9918
     addu $a0, $v1, $zero
    nor $v0, $zero, $v1
    addiu $a0, $v0, 0x1
.L800C9918:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800C9A10
     ori $v0, $zero, 0x1
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C9950
     addiu $v0, $a1, -0x100
    j .L800C9A0C
     sh $v0, 0x3E($a2)
.L800C9950:
    addiu $v0, $a1, 0x100
    j .L800C9A0C
     sh $v0, 0x3E($a2)
.L800C995C:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a0
    lh $v1, 0x3E($a0)
    lbu $v0, 0x38($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C9A0C
     addu $a1, $v1, $zero
    addiu $v0, $a1, -0x100
    j .L800C9A0C
     sh $v0, 0x3E($a0)
.L800C99A4:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a0
    lh $v0, 0x3E($a0)
    lbu $v1, 0x38($a0)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C9A0C
     addiu $v0, $a1, 0x100
    j .L800C9A0C
     sh $v0, 0x3E($a0)
.L800C99E8:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C9A10
     sh $v1, 0x0($a0)
.L800C9A0C:
    ori $v0, $zero, 0x1
.L800C9A10:
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800C9A20 SetDirectionOpcode
# WHAT IT DOES: Opcode B3, dir: gives the entity's model a direction at once.
# HOW: A turn that still runs is dropped.
# Entry: nothing. Exit: the turn is over, or goes on when the entity has no model.
.section .text.SetDirectionOpcode, "ax", @progbits
.globl SetDirectionOpcode
SetDirectionOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C9B58
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9A78
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A24)
    addiu $a0, $a0, %lo(D_800A0A24)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
.L800C9A78:
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sb $v0, 0x38($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3B($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    j .L800C9B70
     ori $v0, $zero, 0x1
.L800C9B58:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
.L800C9B70:
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
