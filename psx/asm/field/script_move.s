# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C6924 WalkToOpcode
# WHAT IT DOES: Opcode A8, move: walks the entity's model to a place.
# HOW: A model whose speed is more than three times the field's scale runs, a slower one walks. The program
#      moves it; the opcode runs again each turn until it is there.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToOpcode, "ax", @progbits
.globl WalkToOpcode
WalkToOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C694C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A096C)
    addiu $a0, $a0, %lo(D_800A096C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C694C:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C6984
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C6CC0
     sll $a0, $a1, 1
.L800C6984:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x68($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    jal ReadFieldArgumentWord
     sb $zero, 0x37($v0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x78($v1)
    sll $v0, $v0, 16
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    sra $v0, $v0, 4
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
    sw $v0, 0x7C($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    addu $a1, $v0, $a2
    lh $a0, 0x10($v1)
    lhu $v1, 0x70($a1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C6AB0
     ori $v0, $zero, 0x2
    lbu $v1, 0x5E($a1)
    nop
    beq $v1, $v0, .L800C6BA8
     ori $v0, $zero, 0x2
    j .L800C6AC4
     sb $v0, 0x5E($a1)
.L800C6AB0:
    lbu $v1, 0x5E($a1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C6BA8
     ori $v0, $zero, 0x1
    sb $v0, 0x5E($a1)
.L800C6AC4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x10
    sh $v1, 0x60($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $a1, 0x4($v0)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a1, 0x1A($v0)
    lw $a0, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
.L800C6BA8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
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
    addu $v1, $v0, $v1
    lbu $a1, 0x5D($v1)
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800C6CD8
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C6C40
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C6C48
     nop
    j .L800C6CD8
     nop
.L800C6C40:
    j .L800C6D54
     ori $v0, $zero, 0x1
.L800C6C48:
    sb $zero, 0x5D($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
.L800C6CC0:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C6D54
     sh $v1, 0x0($a0)
.L800C6CD8:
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
    sb $v1, 0x5D($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $zero, 0x6A($v1)
.L800C6D54:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C6D64 WalkToKeepAnimationOpcode
# WHAT IT DOES: Opcode AD, fmove: moves the entity's model to a place and leaves its animation as it is.
# HOW: As opcode A8, but for the animation.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToKeepAnimationOpcode, "ax", @progbits
.globl WalkToKeepAnimationOpcode
WalkToKeepAnimationOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C6D8C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0974)
    addiu $a0, $a0, %lo(D_800A0974)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C6D8C:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C6DC4
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C6F34
     sll $a0, $a1, 1
.L800C6DC4:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x68($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    jal ReadFieldArgumentWord
     sb $zero, 0x37($v0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x78($v1)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sw $v0, 0x7C($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v1, $v0, $a0
    lbu $a1, 0x5D($v1)
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800C6F4C
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C6EE4
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C6EEC
     nop
    j .L800C6F4C
     nop
.L800C6EE4:
    j .L800C6FC8
     ori $v0, $zero, 0x1
.L800C6EEC:
    sb $zero, 0x5D($v1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
.L800C6F34:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C6FC8
     sh $v1, 0x0($a0)
.L800C6F4C:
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
    sb $v1, 0x5D($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $zero, 0x6A($v1)
.L800C6FC8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C6FD8 WalkToKeepFacingOpcode
# WHAT IT DOES: Opcode A9, cmove: moves the entity's model to a place without turning it or changing its animation.
# HOW: As opcode AD, with the model's facing kept until it is there.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToKeepFacingOpcode, "ax", @progbits
.globl WalkToKeepFacingOpcode
WalkToKeepFacingOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C7000
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A097C)
    addiu $a0, $a0, %lo(D_800A097C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800C7000:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C7038
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C71E8
     sll $a0, $a1, 1
.L800C7038:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x68($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x1
    jal ReadFieldArgumentWord
     sb $v1, 0x37($v0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x78($v1)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sw $v0, 0x7C($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v1, $v0, $a0
    lbu $a1, 0x5D($v1)
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800C7200
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C715C
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C7164
     nop
    j .L800C7200
     nop
.L800C715C:
    j .L800C727C
     ori $v0, $zero, 0x1
.L800C7164:
    sb $zero, 0x37($v1)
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
    sb $zero, 0x5D($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
.L800C71E8:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C727C
     sh $v1, 0x0($a0)
.L800C7200:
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
    sb $v1, 0x5D($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $zero, 0x6A($v1)
.L800C727C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C728C KeepFacingOpcode
# WHAT IT DOES: Opcode DB, fcfix: says whether the entity's model keeps its facing while it moves.
# HOW: Notes the argument in the model's record.
# Entry: nothing. Exit: goes on.
.section .text.KeepFacingOpcode, "ax", @progbits
.globl KeepFacingOpcode
KeepFacingOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C72B4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0984)
    addiu $a0, $a0, %lo(D_800A0984)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C72B4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C7318
     sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v1, $v1, 1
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
    sb $v1, 0x37($v0)
.L800C7318:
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
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C7354 JumpToOpcode
# WHAT IT DOES: Opcode C0, jump: lets the entity's model jump to a place.
# HOW: The arguments are the place, its triangle of the ground and the number of steps. The program moves the model.
# Entry: nothing. Exit: goes on when the model has landed, else the turn is over.
.section .text.JumpToOpcode, "ax", @progbits
.globl JumpToOpcode
JumpToOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C737C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A098C)
    addiu $a0, $a0, %lo(D_800A098C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C737C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C73B4
     sll $v0, $v1, 5
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C7438
     sll $a0, $a0, 1
.L800C73B4:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C7450
     ori $v0, $zero, 0x1
    lh $v1, 0x6A($a0)
    nop
    beq $v1, $v0, .L800C75DC
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C7450
     nop
    sb $zero, 0x5D($a0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
.L800C7438:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xB
    j .L800C75E0
     sh $v1, 0x0($a0)
.L800C7450:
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
    ori $v1, $zero, 0x3
    sb $v1, 0x5D($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    jal ReadFieldArgumentWord
     sh $zero, 0x6A($v0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x78($v1)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x7
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x7C($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    ori $a0, $zero, 0x4
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    ori $a1, $zero, 0x9
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sh $v0, 0x74($v1)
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
    sh $v0, 0x30($v1)
.L800C75DC:
    ori $v0, $zero, 0x1
.L800C75E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C75F0 ClimbLadderOpcode
# WHAT IT DOES: Opcode C2, lader: puts the entity's model on a ladder.
# HOW: The arguments are the place of the other end and its triangle of the ground, the way the buttons work, the
#      animation, the direction and what the usual speed is divided by. Of the four ways 0 and 1 are for ladders that
#      go up and down, 2 and 3 for those that go across; the odd ones change the two buttons over. The program
#      moves the model.
# Entry: nothing. Exit: goes on when the model has left the ladder, else the turn is over.
.section .text.ClimbLadderOpcode, "ax", @progbits
.globl ClimbLadderOpcode
ClimbLadderOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C7618
     sw $ra, 0x20($sp)
    lui $a0, %hi(D_800A0994)
    addiu $a0, $a0, %lo(D_800A0994)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800C7618:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C7650
     sll $v0, $v1, 5
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C76F0
     sll $a0, $a0, 1
.L800C7650:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L800C7708
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C7708
     ori $v0, $zero, 0x1
    lh $v1, 0x6A($a0)
    nop
    beq $v1, $v0, .L800C76A0
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C76A8
     nop
    j .L800C7708
     nop
.L800C76A0:
    j .L800C7C2C
     ori $v0, $zero, 0x1
.L800C76A8:
    sb $zero, 0x5D($a0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a0, $a0, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
.L800C76F0:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xF
    j .L800C7C2C
     sh $v1, 0x0($a0)
.L800C7708:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0xB($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C77B0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C7760
     nop
    beq $v1, $zero, .L800C777C
     nop
    j .L800C78CC
     nop
.L800C7760:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C77E4
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800C7858
     nop
    j .L800C78CC
     nop
.L800C777C:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    j .L800C7814
     ori $v1, $zero, 0x4
.L800C77B0:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    j .L800C7888
     ori $v1, $zero, 0x4
.L800C77E4:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x5
.L800C7814:
    sb $v1, 0x5D($v0)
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
    j .L800C78CC
     sh $zero, 0x68($v0)
.L800C7858:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x5
.L800C7888:
    sb $v1, 0x5D($v0)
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
    sh $v1, 0x68($v0)
.L800C78CC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $a1, $zero, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    jal ReadFieldArgumentWord
     sh $zero, 0x6A($v0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x5
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x78($v1)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x7
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x7C($v1)
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x9
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a2, 5
    addu $v1, $v1, $a2
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    jal ReadFieldArgumentWord
     sw $v0, 0x80($v1)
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
    sh $v0, 0x74($v1)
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
    lbu $v1, 0xC($v1)
    addu $v0, $v0, $a2
    sb $v1, 0x5E($v0)
    lui $a2, %hi(currentEntity)
    lbu $a2, %lo(currentEntity)($a2)
    nop
    sll $v0, $a2, 1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $a0, 0x0($at)
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $v1, $a0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    lbu $v0, 0xE($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800C7ACC
     nop
    break 7
.L800C7ACC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C7AE4
     lui $at, 0x8000
    bne $v1, $at, .L800C7AE4
     nop
    break 6
.L800C7AE4:
    mflo $v1
    lui $a3, %hi(scriptModels)
    lw $a3, %lo(scriptModels)($a3)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $v1, 0x60($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $a1, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a1, 5
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lhu $a0, 0x1A($v0)
    lw $a1, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a0, $a0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    sll $a0, $a0, 1
    sll $v1, $a1, 5
    addu $v1, $v1, $a1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $a0
    lhu $a1, 0x0($at)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $v1, $v1, 2
    addu $a0, $a0, $a1
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    lbu $a0, 0xD($a0)
    addu $v1, $v1, $a1
    sb $a0, 0x38($v1)
.L800C7C2C:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C7C3C WalkToPartyMemberOpcode
# WHAT IT DOES: Opcode 2A, pmova: walks the entity's model to a member of the party.
# HOW: The argument is the member's place in the party. An empty place gives an entity without a model.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToPartyMemberOpcode, "ax", @progbits
.globl WalkToPartyMemberOpcode
WalkToPartyMemberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C7C64
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A099C)
    addiu $a0, $a0, %lo(D_800A099C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C7C64:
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
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L800C7CC0
     nop
    j .L800C7CD0
     ori $a0, $zero, 0xFF
.L800C7CC0:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
.L800C7CD0:
    jal WalkToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C7CE8 WalkToEntityOpcode
# WHAT IT DOES: Opcode AA, mova: walks the entity's model to another entity's.
# HOW: The argument is the other entity.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToEntityOpcode, "ax", @progbits
.globl WalkToEntityOpcode
WalkToEntityOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C7D10
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A09A4)
    addiu $a0, $a0, %lo(D_800A09A4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C7D10:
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
    lbu $a0, 0x1($v0)
    jal WalkToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C7D5C WalkToModelOfEntity
# WHAT IT DOES: Walks the running entity's model to another entity's for an opcode.
# HOW: The goal is where the other one stands in this turn. The walk ends as far off as the other's solid radius says.
#      The animation, walk or run, is chosen by the speed once the model is on its way.
# Entry: the other entity. Exit: goes on when the model has arrived or one of the two has none, else the turn is over.
.section .text.WalkToModelOfEntity, "ax", @progbits
.globl WalkToModelOfEntity
WalkToModelOfEntity:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800C7DA0
     andi $a3, $a0, 0xFF
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    nop
    bne $a0, $v1, .L800C7DB0
     sll $v1, $v0, 5
.L800C7DA0:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C80B0
     sll $a0, $a1, 1
.L800C7DB0:
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lhu $v0, 0x6C($v0)
    addu $v1, $v1, $a0
    sh $v0, 0x68($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $zero, 0x37($v0)
    lui $a2, %hi(currentEntity)
    lbu $a2, %lo(currentEntity)($a2)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0xC($v0)
    addu $v1, $v1, $a1
    sw $v0, 0x78($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x10($v0)
    addu $v1, $v1, $a1
    sw $v0, 0x7C($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $a1
    lbu $v1, 0x5D($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C80C8
     nop
    lh $a2, 0x6A($a1)
    nop
    beq $a2, $v1, .L800C7EF8
     ori $v0, $zero, 0x2
    beq $a2, $v0, .L800C8068
     nop
    j .L800C80C8
     nop
.L800C7EF8:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lh $v1, 0x10($v0)
    lhu $a0, 0x70($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800C7F38
     ori $v0, $zero, 0x2
    lbu $v1, 0x5E($a1)
    nop
    beq $v1, $v0, .L800C8030
     ori $v0, $zero, 0x2
    j .L800C7F4C
     sb $v0, 0x5E($a1)
.L800C7F38:
    lbu $v0, 0x5E($a1)
    nop
    beq $v0, $a2, .L800C8030
     ori $v0, $zero, 0x1
    sb $v0, 0x5E($a1)
.L800C7F4C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x10
    sh $v1, 0x60($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $a1, 0x4($v0)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a1, 0x1A($v0)
    lw $a0, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
.L800C8030:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v1, $zero, 0x1
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    j .L800C8144
     ori $v0, $zero, 0x1
.L800C8068:
    sb $zero, 0x5D($a1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
.L800C80B0:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    j .L800C8144
     sh $v1, 0x0($a0)
.L800C80C8:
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
    sb $v1, 0x5D($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sh $zero, 0x6A($v1)
.L800C8144:
    jr $ra
     nop
