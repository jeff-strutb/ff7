# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C43B0 SetSolidRadiusOpcode
# WHAT IT DOES: Opcode C6, slidR: sets how near others can come to the entity's model.
# HOW: The argument, one byte, is meant for a scale of 512 and is changed to the scale the field has.
# Entry: nothing. Exit: goes on.
.section .text.SetSolidRadiusOpcode, "ax", @progbits
.globl SetSolidRadiusOpcode
SetSolidRadiusOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4448
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lh $v1, 0x10($v1)
    andi $v0, $v0, 0xFF
    mult $v0, $v1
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
    mflo $a0
    bgez $a0, .L800C4440
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C4440:
    sra $v0, $a0, 9
    sh $v0, 0x6C($v1)
.L800C4448:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4480 SetSolidRadiusWideOpcode
# WHAT IT DOES: Opcode D7, sldR2: sets how near others can come to the entity's model, as opcode C6 does.
# HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
# Entry: nothing. Exit: goes on.
.section .text.SetSolidRadiusWideOpcode, "ax", @progbits
.globl SetSolidRadiusWideOpcode
SetSolidRadiusWideOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4518
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 16
    lh $v1, 0x10($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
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
    mflo $a0
    bgez $a0, .L800C4510
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C4510:
    sra $v0, $a0, 9
    sh $v0, 0x6C($v1)
.L800C4518:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4550 SetTalkRadiusOpcode
# WHAT IT DOES: Opcode C5, talkR: sets from how far off the player can speak to the entity's model.
# HOW: The argument, one byte, is meant for a scale of 512 and is changed to the scale the field has.
# Entry: nothing. Exit: goes on.
.section .text.SetTalkRadiusOpcode, "ax", @progbits
.globl SetTalkRadiusOpcode
SetTalkRadiusOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C45E8
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentByte
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lh $v1, 0x10($v1)
    andi $v0, $v0, 0xFF
    mult $v0, $v1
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
    mflo $a0
    bgez $a0, .L800C45E0
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C45E0:
    sra $v0, $a0, 9
    sh $v0, 0x6E($v1)
.L800C45E8:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4620 SetTalkRadiusWideOpcode
# WHAT IT DOES: Opcode D6, tlkR2: sets from how far off the player can speak to the entity's model, as opcode C5 does.
# HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
# Entry: nothing. Exit: goes on.
.section .text.SetTalkRadiusWideOpcode, "ax", @progbits
.globl SetTalkRadiusWideOpcode
SetTalkRadiusWideOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C46B8
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 16
    lh $v1, 0x10($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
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
    mflo $a0
    bgez $a0, .L800C46B0
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C46B0:
    sra $v0, $a0, 9
    sh $v0, 0x6E($v1)
.L800C46B8:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C46F0 SetWalkSpeedOpcode
# WHAT IT DOES: Opcode B2, msped: sets how fast the entity's model moves.
# HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
# Entry: nothing. Exit: goes on.
.section .text.SetWalkSpeedOpcode, "ax", @progbits
.globl SetWalkSpeedOpcode
SetWalkSpeedOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4788
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sll $v0, $v0, 16
    lh $v1, 0x10($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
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
    mflo $a0
    bgez $a0, .L800C4780
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C4780:
    sra $v0, $a0, 9
    sh $v0, 0x70($v1)
.L800C4788:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C47C0 SetAnimationSpeedOpcode
# WHAT IT DOES: Opcode BD, asped: sets the speed of the animations of the entity's model.
# HOW: The speed goes to the animation that plays and becomes the usual one for those that follow.
# Entry: nothing. Exit: goes on.
.section .text.SetAnimationSpeedOpcode, "ax", @progbits
.globl SetAnimationSpeedOpcode
SetAnimationSpeedOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4840
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $a0, $a0, 1
    sh $v0, 0x60($v1)
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800C4840:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x4
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
