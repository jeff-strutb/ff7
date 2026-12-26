# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C9B88 SetSolidRadiusOpcode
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
    beq $v1, $v0, .L800C9C4C
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9BE0
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A28)
    addiu $a0, $a0, %lo(D_800A0A28)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
.L800C9BE0:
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
    bgez $a0, .L800C9C44
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C9C44:
    sra $v0, $a0, 9
    sh $v0, 0x6C($v1)
.L800C9C4C:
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

# @routine field 800C9C84 SetSolidRadiusWideOpcode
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
    beq $v1, $v0, .L800C9D48
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9CDC
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A30)
    addiu $a0, $a0, %lo(D_800A0A30)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
.L800C9CDC:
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
    bgez $a0, .L800C9D40
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C9D40:
    sra $v0, $a0, 9
    sh $v0, 0x6C($v1)
.L800C9D48:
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

# @routine field 800C9D80 SetTalkRadiusOpcode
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
    beq $v1, $v0, .L800C9E44
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9DD8
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A38)
    addiu $a0, $a0, %lo(D_800A0A38)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
    ori $a0, $zero, 0x2
.L800C9DD8:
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
    bgez $a0, .L800C9E3C
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C9E3C:
    sra $v0, $a0, 9
    sh $v0, 0x6E($v1)
.L800C9E44:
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

# @routine field 800C9E7C SetTalkRadiusWideOpcode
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
    beq $v1, $v0, .L800C9F40
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9ED4
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A40)
    addiu $a0, $a0, %lo(D_800A0A40)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
.L800C9ED4:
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
    bgez $a0, .L800C9F38
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800C9F38:
    sra $v0, $a0, 9
    sh $v0, 0x6E($v1)
.L800C9F40:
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

# @routine field 800C9F78 SetWalkSpeedOpcode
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
    beq $v1, $v0, .L800CA03C
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C9FD0
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A48)
    addiu $a0, $a0, %lo(D_800A0A48)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
.L800C9FD0:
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
    bgez $a0, .L800CA034
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x1FF
.L800CA034:
    sra $v0, $a0, 9
    sh $v0, 0x70($v1)
.L800CA03C:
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

# @routine field 800CA074 SetAnimationSpeedOpcode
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
    beq $v1, $v0, .L800CA120
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CA0CC
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0A50)
    addiu $a0, $a0, %lo(D_800A0A50)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x2
.L800CA0CC:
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
.L800CA120:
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
