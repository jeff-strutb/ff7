# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C15E0 WalkToOpcode
# WHAT IT DOES: Opcode A8, move: walks the entity's model to a place.
# HOW: A model whose speed is more than three times the field's scale runs, a slower one walks. The program
#      moves it; the opcode runs again each turn until it is there.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToOpcode, "ax", @progbits
.globl WalkToOpcode
WalkToOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C161C
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C1958
     sll $a0, $a1, 1
.L800C161C:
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
    beq $v0, $zero, .L800C1748
     ori $v0, $zero, 0x2
    lbu $v1, 0x5E($a1)
    nop
    beq $v1, $v0, .L800C1840
     ori $v0, $zero, 0x2
    j .L800C175C
     sb $v0, 0x5E($a1)
.L800C1748:
    lbu $v1, 0x5E($a1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C1840
     ori $v0, $zero, 0x1
    sb $v0, 0x5E($a1)
.L800C175C:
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
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
.L800C1840:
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
    bne $a1, $v0, .L800C1970
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C18D8
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C18E0
     nop
    j .L800C1970
     nop
.L800C18D8:
    j .L800C19EC
     ori $v0, $zero, 0x1
.L800C18E0:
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
.L800C1958:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C19EC
     sh $v1, 0x0($a0)
.L800C1970:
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
.L800C19EC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C19FC WalkToKeepAnimationOpcode
# WHAT IT DOES: Opcode AD, fmove: moves the entity's model to a place and leaves its animation as it is.
# HOW: As opcode A8, but for the animation.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToKeepAnimationOpcode, "ax", @progbits
.globl WalkToKeepAnimationOpcode
WalkToKeepAnimationOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C1A38
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C1BA8
     sll $a0, $a1, 1
.L800C1A38:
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
    bne $a1, $v0, .L800C1BC0
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C1B58
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C1B60
     nop
    j .L800C1BC0
     nop
.L800C1B58:
    j .L800C1C3C
     ori $v0, $zero, 0x1
.L800C1B60:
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
.L800C1BA8:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C1C3C
     sh $v1, 0x0($a0)
.L800C1BC0:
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
.L800C1C3C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C1C4C WalkToKeepFacingOpcode
# WHAT IT DOES: Opcode A9, cmove: moves the entity's model to a place without turning it or changing its animation.
# HOW: As opcode AD, with the model's facing kept until it is there.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToKeepFacingOpcode, "ax", @progbits
.globl WalkToKeepFacingOpcode
WalkToKeepFacingOpcode:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C1C88
     ori $a0, $zero, 0x1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C1E38
     sll $a0, $a1, 1
.L800C1C88:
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
    bne $a1, $v0, .L800C1E50
     nop
    lh $a0, 0x6A($v1)
    nop
    beq $a0, $a1, .L800C1DAC
     ori $v0, $zero, 0x2
    beq $a0, $v0, .L800C1DB4
     nop
    j .L800C1E50
     nop
.L800C1DAC:
    j .L800C1ECC
     ori $v0, $zero, 0x1
.L800C1DB4:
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
.L800C1E38:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    j .L800C1ECC
     sh $v1, 0x0($a0)
.L800C1E50:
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
.L800C1ECC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C1EDC KeepFacingOpcode
# WHAT IT DOES: Opcode DB, fcfix: says whether the entity's model keeps its facing while it moves.
# HOW: Notes the argument in the model's record.
# Entry: nothing. Exit: goes on.
.section .text.KeepFacingOpcode, "ax", @progbits
.globl KeepFacingOpcode
KeepFacingOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C1F40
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
    sb $v1, 0x37($v0)
.L800C1F40:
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

# @routine field 800C1F70 JumpToOpcode
# WHAT IT DOES: Opcode C0, jump: lets the entity's model jump to a place.
# HOW: The arguments are the place, its triangle of the ground and the number of steps. The program moves the model.
# Entry: nothing. Exit: goes on when the model has landed, else the turn is over.
.section .text.JumpToOpcode, "ax", @progbits
.globl JumpToOpcode
JumpToOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C1FAC
     sll $v0, $v1, 5
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C2030
     sll $a0, $a0, 1
.L800C1FAC:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C2048
     ori $v0, $zero, 0x1
    lh $v1, 0x6A($a0)
    nop
    beq $v1, $v0, .L800C21D4
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C2048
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
.L800C2030:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xB
    j .L800C21D8
     sh $v1, 0x0($a0)
.L800C2048:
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
.L800C21D4:
    ori $v0, $zero, 0x1
.L800C21D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C21E8 ClimbLadderOpcode
# WHAT IT DOES: Opcode C2, lader: puts the entity's model on a ladder.
# HOW: The arguments are the place of the other end and its triangle of the ground, the way the buttons work, the
#      animation, the direction and what the usual speed is divided by. Of the four ways 0 and 1 are for ladders that
#      go up and down, 2 and 3 for those that go across; the odd ones change the two buttons over. The program
#      moves the model.
# Entry: nothing. Exit: goes on when the model has left the ladder, else the turn is over.
.section .text.ClimbLadderOpcode, "ax", @progbits
.globl ClimbLadderOpcode
ClimbLadderOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C2224
     sll $v0, $v1, 5
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C22C4
     sll $a0, $a0, 1
.L800C2224:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L800C22DC
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800C22DC
     ori $v0, $zero, 0x1
    lh $v1, 0x6A($a0)
    nop
    beq $v1, $v0, .L800C2274
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C227C
     nop
    j .L800C22DC
     nop
.L800C2274:
    j .L800C2800
     ori $v0, $zero, 0x1
.L800C227C:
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
.L800C22C4:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0xF
    j .L800C2800
     sh $v1, 0x0($a0)
.L800C22DC:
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
    beq $v1, $v0, .L800C2384
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C2334
     nop
    beq $v1, $zero, .L800C2350
     nop
    j .L800C24A0
     nop
.L800C2334:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C23B8
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800C242C
     nop
    j .L800C24A0
     nop
.L800C2350:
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
    j .L800C23E8
     ori $v1, $zero, 0x4
.L800C2384:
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
    j .L800C245C
     ori $v1, $zero, 0x4
.L800C23B8:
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
.L800C23E8:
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
    j .L800C24A0
     sh $zero, 0x68($v0)
.L800C242C:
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
.L800C245C:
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
.L800C24A0:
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
    bne $v0, $zero, .L800C26A0
     nop
    break 7
.L800C26A0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C26B8
     lui $at, 0x8000
    bne $v1, $at, .L800C26B8
     nop
    break 6
.L800C26B8:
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
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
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
.L800C2800:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C2810 WalkToPartyMemberOpcode
# WHAT IT DOES: Opcode 2A, pmova: walks the entity's model to a member of the party.
# HOW: The argument is the member's place in the party. An empty place gives an entity without a model.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToPartyMemberOpcode, "ax", @progbits
.globl WalkToPartyMemberOpcode
WalkToPartyMemberOpcode:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L800C2870
     nop
    j .L800C2880
     ori $a0, $zero, 0xFF
.L800C2870:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
.L800C2880:
    jal WalkToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2898 WalkToEntityOpcode
# WHAT IT DOES: Opcode AA, mova: walks the entity's model to another entity's.
# HOW: The argument is the other entity.
# Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
.section .text.WalkToEntityOpcode, "ax", @progbits
.globl WalkToEntityOpcode
WalkToEntityOpcode:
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
    lbu $a0, 0x1($v0)
    jal WalkToModelOfEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C28E8 WalkToModelOfEntity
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
    beq $v0, $v1, .L800C292C
     andi $a3, $a0, 0xFF
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    nop
    bne $a0, $v1, .L800C293C
     sll $v1, $v0, 5
.L800C292C:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    j .L800C2C3C
     sll $a0, $a1, 1
.L800C293C:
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
    bne $v1, $v0, .L800C2C54
     nop
    lh $a2, 0x6A($a1)
    nop
    beq $a2, $v1, .L800C2A84
     ori $v0, $zero, 0x2
    beq $a2, $v0, .L800C2BF4
     nop
    j .L800C2C54
     nop
.L800C2A84:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lh $v1, 0x10($v0)
    lhu $a0, 0x70($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800C2AC4
     ori $v0, $zero, 0x2
    lbu $v1, 0x5E($a1)
    nop
    beq $v1, $v0, .L800C2BBC
     ori $v0, $zero, 0x2
    j .L800C2AD8
     sb $v0, 0x5E($a1)
.L800C2AC4:
    lbu $v0, 0x5E($a1)
    nop
    beq $v0, $a2, .L800C2BBC
     ori $v0, $zero, 0x1
    sb $v0, 0x5E($a1)
.L800C2AD8:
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
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($v1)
.L800C2BBC:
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
    j .L800C2CD0
     ori $v0, $zero, 0x1
.L800C2BF4:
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
.L800C2C3C:
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    j .L800C2CD0
     sh $v1, 0x0($a0)
.L800C2C54:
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
.L800C2CD0:
    jr $ra
     nop
