# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C3A8C WaitForTurnOpcode
# WHAT IT DOES: Opcode DE, turnw: waits until the entity's model has turned.
# HOW: Looks at the turn's mode, 0 for none and 3 for done, and clears a turn that is done.
# Entry: nothing. Exit: goes on, or the turn is over while the model still turns.
.section .text.WaitForTurnOpcode, "ax", @progbits
.globl WaitForTurnOpcode
WaitForTurnOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C3B64
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    lbu $v1, 0x3B($a1)
    nop
    beq $v1, $zero, .L800C3B64
     ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C3B84
     ori $v0, $zero, 0x1
    sb $zero, 0x3B($a1)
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
.L800C3B64:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
.L800C3B84:
    jr $ra
     nop

# @routine field 800C3B8C TurnToAngleOpcode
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
    beq $v1, $v0, .L800C3E3C
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x3B($a0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C3C68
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
    j .L800C3E3C
     nop
.L800C3C68:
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
    beq $v1, $zero, .L800C3D18
     addu $a2, $v0, $zero
    sll $v0, $a2, 16
    lh $v1, 0x3E($a0)
    sra $v0, $v0, 16
    bne $v0, $v1, .L800C3D18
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
    bne $v1, $v0, .L800C3D18
     nop
    lbu $v1, 0x39($a0)
    lbu $v0, 0x4($a1)
    nop
    beq $v1, $v0, .L800C3E64
     ori $v0, $zero, 0x1
.L800C3D18:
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
    j .L800C3E60
     sh $a2, 0x3E($v0)
.L800C3E3C:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C3E64
     sh $v1, 0x0($a0)
.L800C3E60:
    ori $v0, $zero, 0x1
.L800C3E64:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C3E74 TurnToDirectionOpcode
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
    beq $v1, $v0, .L800C423C
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    lbu $a2, 0x3B($a1)
    ori $v0, $zero, 0x3
    bne $a2, $v0, .L800C3F50
     nop
    sb $zero, 0x3B($a1)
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
    j .L800C423C
     nop
.L800C3F50:
    lbu $v0, 0x3A($a1)
    nop
    beq $v0, $zero, .L800C3FA4
     sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a0, $v0, $v1
    lbu $v0, 0x5($a0)
    nop
    bne $a2, $v0, .L800C3FA4
     nop
    lbu $v1, 0x39($a1)
    lbu $v0, 0x4($a0)
    nop
    beq $v1, $v0, .L800C4264
     ori $v0, $zero, 0x1
.L800C3FA4:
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
    ori $a1, $zero, 0x2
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
    ori $a0, $zero, 0x2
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
    beq $v1, $v0, .L800C41B0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C4118
     nop
    beq $v1, $zero, .L800C41F8
     ori $v0, $zero, 0x1
    j .L800C4264
     nop
.L800C4118:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C4264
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
    bgez $v0, .L800C416C
     addu $a0, $v1, $zero
    nor $v0, $zero, $v1
    addiu $a0, $v0, 0x1
.L800C416C:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800C4264
     ori $v0, $zero, 0x1
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C41A4
     addiu $v0, $a1, -0x100
    j .L800C4260
     sh $v0, 0x3E($a2)
.L800C41A4:
    addiu $v0, $a1, 0x100
    j .L800C4260
     sh $v0, 0x3E($a2)
.L800C41B0:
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
    beq $v0, $zero, .L800C4260
     addu $a1, $v1, $zero
    addiu $v0, $a1, -0x100
    j .L800C4260
     sh $v0, 0x3E($a0)
.L800C41F8:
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
    beq $v0, $zero, .L800C4260
     addiu $v0, $a1, 0x100
    j .L800C4260
     sh $v0, 0x3E($a0)
.L800C423C:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C4264
     sh $v1, 0x0($a0)
.L800C4260:
    ori $v0, $zero, 0x1
.L800C4264:
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800C4274 SetDirectionOpcode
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
    bne $v1, $v0, .L800C42B8
     sll $a0, $a0, 1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    j .L800C4398
     addu $v0, $zero, $zero
.L800C42B8:
    ori $a0, $zero, 0x2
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
    ori $v0, $zero, 0x1
.L800C4398:
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
