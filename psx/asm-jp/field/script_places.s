# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C4878 GetEntityDirectionOpcode
# WHAT IT DOES: Opcode B7, gtdir: gives a variable the direction of another entity's model.
# HOW: An entity without a model leaves the variable as it is.
# Entry: nothing. Exit: goes on.
.section .text.GetEntityDirectionOpcode, "ax", @progbits
.globl GetEntityDirectionOpcode
GetEntityDirectionOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C48FC
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $a2, 0x38($v0)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x3
.L800C48FC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C4938 GetPartyDirectionOpcode
# WHAT IT DOES: Opcode 73, pgtdr: gives a variable the direction of the model of a member of the party.
# HOW: The argument is the member's place in the party. An empty place, or a member without a model on the field, leaves
#      the variable as it is.
# Entry: nothing. Exit: goes on.
.section .text.GetPartyDirectionOpcode, "ax", @progbits
.globl GetPartyDirectionOpcode
GetPartyDirectionOpcode:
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
    nop
    sltiu $v0, $v1, 0x3
    beq $v0, $zero, .L800C49F8
     ori $a0, $zero, 0xFF
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L800C49F8
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a0, .L800C49F8
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a0, .L800C49F8
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $a2, 0x38($v0)
    jal WriteFieldVariableByte
     ori $a1, $zero, 0x3
.L800C49F8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4A34 GetEntityTriangleOpcode
# WHAT IT DOES: Opcode B9, getai: gives a variable the triangle of the ground another entity's model stands on.
# HOW: An entity without a model leaves the variable as it is.
# Entry: nothing. Exit: goes on.
.section .text.GetEntityTriangleOpcode, "ax", @progbits
.globl GetEntityTriangleOpcode
GetEntityTriangleOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x2($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4AB8
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lh $a2, 0x72($v0)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x3
.L800C4AB8:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C4AF4 GetEntityPlaceOpcode
# WHAT IT DOES: Opcode B8, getaxy: gives two variables the place of another entity's model across the ground.
# HOW: An entity without a model leaves the variables as they are.
# Entry: nothing. Exit: goes on.
.section .text.GetEntityPlaceOpcode, "ax", @progbits
.globl GetEntityPlaceOpcode
GetEntityPlaceOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x2($v0)
    lui $s1, %hi(scriptPlace)
    addiu $s1, $s1, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4BC4
     ori $a0, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0xC($v0)
    ori $a1, $zero, 0x3
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x10($v0)
    ori $a1, $zero, 0x4
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
.L800C4BC4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s1
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x5
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C4C04 GetEntityPositionOpcode
# WHAT IT DOES: Opcode C1, axyzi: gives four variables the place of another entity's model and its triangle of the ground.
# HOW: An entity without a model leaves the variables as they are.
# Entry: nothing. Exit: goes on.
.section .text.GetEntityPositionOpcode, "ax", @progbits
.globl GetEntityPositionOpcode
GetEntityPositionOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x3($v0)
    lui $s1, %hi(scriptPlace)
    addiu $s1, $s1, %lo(scriptPlace)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C4D4C
     ori $a0, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0xC($v0)
    ori $a1, $zero, 0x4
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x10($v0)
    ori $a1, $zero, 0x5
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x14($v0)
    ori $a1, $zero, 0x6
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x4
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a2, 0x72($v0)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x7
.L800C4D4C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s1
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x8
    sh $v0, 0x0($v1)
    addu $v0, $zero, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C4D8C GetPartyPositionOpcode
# WHAT IT DOES: Opcode 75, pxyzi: gives four variables the place of the model of a member of the party and its triangle of
#      the ground.
# HOW: The argument is the member's place in the party. An empty place, or a member without a model on the field, leaves
#      the variables as they are.
# Entry: nothing. Exit: goes on.
.section .text.GetPartyPositionOpcode, "ax", @progbits
.globl GetPartyPositionOpcode
GetPartyPositionOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x3($v0)
    nop
    sltiu $v0, $v1, 0x3
    beq $v0, $zero, .L800C4F0C
     nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L800C4F0C
     ori $v0, $zero, 0xFF
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $s0, 0x0($at)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C4F0C
     ori $a0, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0xC($v0)
    ori $a1, $zero, 0x4
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x10($v0)
    ori $a1, $zero, 0x5
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x14($v0)
    ori $a1, $zero, 0x6
    sll $a2, $a2, 4
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x4
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a2, 0x72($v0)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x7
.L800C4F0C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x8
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C4F4C ShowModelOpcode
# WHAT IT DOES: Opcode A4, visi: shows or hides the entity's model.
# HOW: The argument is 1 to show it.
# Entry: nothing. Exit: goes on.
.section .text.ShowModelOpcode, "ax", @progbits
.globl ShowModelOpcode
ShowModelOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C4FB0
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
    sb $v1, 0x5C($v0)
.L800C4FB0:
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

# @routine field 800C4FE0 SwitchTalkOpcode
# WHAT IT DOES: Opcode 7E, tlkon: says whether the player can speak to the entity's model.
# HOW: The argument is 0 when the player can.
# Entry: nothing. Exit: goes on.
.section .text.SwitchTalkOpcode, "ax", @progbits
.globl SwitchTalkOpcode
SwitchTalkOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C5044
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
    sb $v1, 0x5B($v0)
.L800C5044:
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

# @routine field 800C5074 PlaceModelOpcode
# WHAT IT DOES: Opcode A5, xyzi: puts the entity's model at a place with its height and on a triangle of the ground.
# HOW: The height is the script's, not that of the ground.
# Entry: nothing. Exit: the turn is over.
.section .text.PlaceModelOpcode, "ax", @progbits
.globl PlaceModelOpcode
PlaceModelOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C51BC
     ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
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
     sw $v0, 0xC($v1)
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
     sw $v0, 0x10($v1)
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
     sw $v0, 0x14($v1)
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
    sh $v0, 0x72($v1)
.L800C51BC:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    ori $v0, $zero, 0x1
    addiu $a0, $a0, 0xB
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C51F4 PlaceModelKeepTriangleOpcode
# WHAT IT DOES: Opcode A7, xyz: puts the entity's model at a place with its height.
# HOW: The model keeps the triangle it had.
# Entry: nothing. Exit: the turn is over.
.section .text.PlaceModelKeepTriangleOpcode, "ax", @progbits
.globl PlaceModelKeepTriangleOpcode
PlaceModelKeepTriangleOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C52F4
     ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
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
     sw $v0, 0xC($v1)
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
     sw $v0, 0x10($v1)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    sll $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    sra $v0, $v0, 4
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sw $v0, 0x14($v1)
.L800C52F4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    ori $v0, $zero, 0x1
    addiu $a0, $a0, 0x9
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C532C PlaceModelKeepHeightOpcode
# WHAT IT DOES: Opcode A6, xyi: puts the entity's model at a place on a triangle of the ground.
# HOW: The model keeps the height it had.
# Entry: nothing. Exit: the turn is over.
.section .text.PlaceModelKeepHeightOpcode, "ax", @progbits
.globl PlaceModelKeepHeightOpcode
PlaceModelKeepHeightOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C542C
     ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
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
     sw $v0, 0xC($v1)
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
     sw $v0, 0x10($v1)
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
    sh $v0, 0x72($v1)
.L800C542C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    ori $v0, $zero, 0x1
    addiu $a0, $a0, 0x9
    sh $a0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
