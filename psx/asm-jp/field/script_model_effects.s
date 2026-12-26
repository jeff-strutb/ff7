# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CCFD0 SetEncounterTableOpcode
# WHAT IT DOES: Opcode 4B, btltb: chooses the table of battles of the field.
# HOW: Puts the argument in the state of the field.
# Entry: nothing. Exit: goes on.
.section .text.SetEncounterTableOpcode, "ax", @progbits
.globl SetEncounterTableOpcode
SetEncounterTableOpcode:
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
    sb $v0, 0x3C($v1)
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

# @routine field 800CD04C SwitchBlinkingOpcode
# WHAT IT DOES: Opcode 26, blink: says whether the entity's model blinks.
# HOW: 0 lets it blink. An entity without a model is ignored.
# Entry: nothing. Exit: goes on.
.section .text.SwitchBlinkingOpcode, "ax", @progbits
.globl SwitchBlinkingOpcode
SwitchBlinkingOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800CD0B0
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
    lbu $v1, 0x1($v1)
    addu $v0, $v0, $a0
    sb $v1, 0x8($v0)
.L800CD0B0:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($v0)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800CD0E0 StartModelEffectOpcode
# WHAT IT DOES: Opcode 28, kawai: starts a drawing effect on the entity's model.
# HOW: The first byte is the length of the opcode, the second the effect; the effect reads the bytes behind these
#      itself. Effect 0 sets the eyes; with both open the model blinks again, else it stops. When the entity has no
#      model, the effect is never set before it is compared.
# Entry: nothing. Exit: goes on.
.section .text.StartModelEffectOpcode, "ax", @progbits
.globl StartModelEffectOpcode
StartModelEffectOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $a3, %hi(scriptPlace)
    addiu $a3, $a3, %lo(scriptPlace)
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $a1, $v0, $v1
    ori $v0, $zero, 0xFF
    lbu $t0, 0x1($a1)
    beq $a0, $v0, .L800CD210
     addiu $sp, $sp, -0x8
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    lbu $a2, 0x2($a1)
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a2, 0x1($v0)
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
    ori $v1, $zero, 0x1
    sh $v1, 0x0($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sh $zero, 0x2($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    addu $a0, $a0, $a3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x0($a0)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a0
    addiu $v1, $v1, 0x3
    sw $v1, 0x4($v0)
.L800CD210:
    bne $a2, $zero, .L800CD30C
     nop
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
    addu $a1, $v0, $v1
    lw $v1, 0x4($a1)
    nop
    lbu $a0, 0x0($v1)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800CD2CC
     nop
    lbu $v0, 0x1($v1)
    nop
    bne $v0, $a0, .L800CD2CC
     nop
    lbu $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800CD2CC
     nop
    sb $zero, 0x8($a1)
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
    j .L800CD30C
     sb $zero, 0x9($v0)
.L800CD2CC:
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
    ori $v1, $zero, 0x1
    sb $v1, 0x8($v0)
.L800CD30C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addu $v1, $t0, $v1
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
