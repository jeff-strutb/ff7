# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C86D4 GivePlayerToFirstMember
# WHAT IT DOES: Gives the player the model of the party's first member.
# HOW: Leaves things as they are when the place is empty or the character has no entity or model.
# Entry: the field's party. Exit: the player's model in the state of the field.
.section .text.GivePlayerToFirstMember, "ax", @progbits
.globl GivePlayerToFirstMember
GivePlayerToFirstMember:
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800C8740
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    beq $a0, $v1, .L800C8740
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $v1, .L800C8740
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0x2A($v1)
.L800C8740:
    jr $ra
     nop

# @routine field 800C8748 SetEntityCharacterOpcode
# WHAT IT DOES: Opcode A0, pc: says which character the entity is.
# HOW: The first member of the party becomes the player's model. All others are hidden and cannot be touched or
#      spoken to.
# Entry: nothing. Exit: goes on.
.section .text.SetEntityCharacterOpcode, "ax", @progbits
.globl SetEntityCharacterOpcode
SetEntityCharacterOpcode:
    addiu $sp, $sp, -0x8
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addu $a1, $zero, $zero
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a3, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $a2, 0x1($v0)
    lui $t0, %hi(scriptPlace)
    addiu $t0, $t0, %lo(scriptPlace)
    andi $v0, $a2, 0xFF
    addu $v1, $v0, $zero
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
.L800C87A0:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800C88BC
     nop
    beq $a1, $zero, .L800C887C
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
    addu $v0, $v0, $v1
    sb $zero, 0x5C($v0)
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
    sb $a3, 0x59($v0)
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
    j .L800C88A4
     sb $a3, 0x5B($v0)
.L800C887C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0x2A($v1)
.L800C88A4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    j .L800C89B4
     addu $a0, $a0, $t0
.L800C88BC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800C87A0
     andi $v0, $a2, 0xFF
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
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
    sb $zero, 0x5C($v0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a0, 0x59($v0)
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
    sb $a0, 0x5B($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
.L800C89B4:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800C89D0 AddPartyMemberOpcode
# WHAT IT DOES: Opcode C8, prtyp: takes a character into the party.
# HOW: He gets the first empty place, or the last one when there is none, and becomes available. One who is in the
#      party already changes nothing.
# Entry: nothing. Exit: goes on.
.section .text.AddPartyMemberOpcode, "ax", @progbits
.globl AddPartyMemberOpcode
AddPartyMemberOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addu $a0, $zero, $zero
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    andi $v1, $a1, 0xFF
.L800C8A14:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800C8A60
     addiu $a0, $a0, 0x1
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $a2
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    jal GivePlayerToFirstMember
     sh $v0, 0x0($v1)
    j .L800C8B44
     addu $a0, $zero, $zero
.L800C8A60:
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800C8A14
     nop
    addu $a0, $zero, $zero
    lui $t0, %hi(scriptPlace)
    addiu $t0, $t0, %lo(scriptPlace)
    lui $a3, %hi(available_characters)
    addiu $a3, $a3, %lo(available_characters)
    addiu $v1, $a3, -0x3F9
.L800C8A84:
    lbu $v0, 0x0($v1)
    ori $a2, $zero, 0xFF
    bne $v0, $a2, .L800C8AD8
     nop
    beq $a1, $v0, .L800C8AB0
     sb $a1, 0x0($v1)
    ori $v0, $zero, 0x1
    lhu $v1, 0x0($a3)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    sh $v1, 0x0($a3)
.L800C8AB0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $t0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x2
    j .L800C8B38
     sh $v0, 0x0($v1)
.L800C8AD8:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800C8A84
     addiu $v1, $v1, 0x1
    lui $at, %hi(D_8009C9E3)
    sb $a1, %lo(D_8009C9E3)($at)
    beq $a1, $a2, .L800C8B10
     ori $v0, $zero, 0x1
    lui $v1, %hi(available_characters)
    lhu $v1, %lo(available_characters)($v1)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    lui $at, %hi(available_characters)
    sh $v1, %lo(available_characters)($at)
.L800C8B10:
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
.L800C8B38:
    jal GivePlayerToFirstMember
     nop
    ori $a0, $zero, 0x1
.L800C8B44:
    jal SyncMenuParty
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C8B60 RemovePartyMemberOpcode
# WHAT IT DOES: Opcode C9, prtym: takes a character out of the party.
# HOW: Empties his place. He stays available.
# Entry: nothing. Exit: goes on.
.section .text.RemovePartyMemberOpcode, "ax", @progbits
.globl RemovePartyMemberOpcode
RemovePartyMemberOpcode:
    addiu $sp, $sp, -0x20
    ori $a2, $zero, 0xFF
    sw $s0, 0x18($sp)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $a1, %hi(fieldParty)
    addiu $a1, $a1, %lo(fieldParty)
    sw $ra, 0x1C($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $a0, $a1, 0x3
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
.L800C8BB0:
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $v1, .L800C8BFC
     nop
    ori $a0, $zero, 0x1
    jal SyncMenuParty
     sb $a2, 0x0($a1)
    jal GivePlayerToFirstMember
     nop
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    j .L800C8C44
     sh $v1, 0x0($a0)
.L800C8BFC:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $a0
    bne $v0, $zero, .L800C8BB0
     nop
    jal SyncMenuParty
     ori $a0, $zero, 0x1
    jal GivePlayerToFirstMember
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    sh $a0, 0x0($v1)
.L800C8C44:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C8C58 SetPartyOpcode
# WHAT IT DOES: Opcode CA, prtye: sets the whole party.
# HOW: Hands the three bytes behind the opcode to SetFieldParty.
# Entry: nothing. Exit: goes on.
.section .text.SetPartyOpcode, "ax", @progbits
.globl SetPartyOpcode
SetPartyOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    addu $a0, $zero, $zero
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    addiu $a1, $sp, 0x10
.L800C8C70:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    addu $v0, $a0, $v0
    lbu $v0, 0x1($v0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($a1)
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800C8C70
     addiu $a1, $a1, 0x1
    jal SetFieldParty
     addiu $a0, $sp, 0x10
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
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C8CF8 SetPartyFromVariablesOpcode
# WHAT IT DOES: Opcode 0A, sptye: sets the whole party from variables.
# HOW: Hands the three arguments to SetFieldParty.
# Entry: nothing. Exit: goes on.
.section .text.SetPartyFromVariablesOpcode, "ax", @progbits
.globl SetPartyFromVariablesOpcode
SetPartyFromVariablesOpcode:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x20($sp)
    addiu $s2, $sp, 0x10
    sw $ra, 0x24($sp)
    sw $s0, 0x18($sp)
.L800C8D14:
    addiu $s0, $s1, 0x1
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    addiu $a1, $s1, 0x3
    sll $a1, $a1, 16
    jal ReadFieldArgumentByte
     sra $a1, $a1, 16
    addu $v1, $s2, $s1
    sb $v0, 0x0($v1)
    addu $s1, $s0, $zero
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800C8D14
     nop
    jal SetFieldParty
     addiu $a0, $sp, 0x10
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x6
    sh $a0, 0x0($v1)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800C8D94 GetPartyOpcode
# WHAT IT DOES: Opcode 0B, gptye: puts the members of the party into three variables.
# HOW: 255 stands for an empty place.
# Entry: nothing. Exit: goes on.
.section .text.GetPartyOpcode, "ax", @progbits
.globl GetPartyOpcode
GetPartyOpcode:
    addiu $sp, $sp, -0x18
    addu $v1, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
.L800C8DA4:
    addiu $s0, $v1, 0x1
    sll $a0, $s0, 16
    addiu $a1, $v1, 0x3
    sll $a1, $a1, 16
    sra $a0, $a0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     sra $a1, $a1, 16
    addu $v1, $s0, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C8DA4
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C8E20 SetFieldParty
# WHAT IT DOES: Sets the whole party of the field from a list.
# HOW: A 255 in the list is filled with a present member who is not in the list himself; 254 stands for a place that
#      is to be empty. All who are in the party then become available.
# Entry: the list of three; it is changed. Exit: nothing.
.section .text.SetFieldParty, "ax", @progbits
.globl SetFieldParty
SetFieldParty:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $t1, $zero, 0xFF
    addu $a2, $a0, $zero
    addiu $t2, $a0, 0x3
.L800C8E34:
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $t1, .L800C8E7C
     nop
    addu $a3, $a2, $zero
    lui $a1, %hi(fieldParty)
    addiu $a1, $a1, %lo(fieldParty)
    addiu $t0, $a1, 0x3
.L800C8E54:
    lbu $v1, 0x0($a3)
    lbu $v0, 0x0($a1)
    nop
    bne $v1, $v0, .L800C8E6C
     nop
    sb $t1, 0x0($a1)
.L800C8E6C:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $t0
    bne $v0, $zero, .L800C8E54
     nop
.L800C8E7C:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t2
    bne $v0, $zero, .L800C8E34
     ori $a3, $zero, 0xFF
    lui $a2, %hi(fieldParty)
    addiu $a2, $a2, %lo(fieldParty)
    addiu $t0, $a2, 0x3
.L800C8E98:
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $a3, .L800C8EE0
     nop
    addu $a1, $zero, $zero
    addu $v1, $a0, $zero
.L800C8EB0:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L800C8ED4
     addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a2)
    ori $a1, $zero, 0x3
    sb $v0, 0x0($v1)
    addiu $v1, $a0, 0x3
    addiu $a1, $a1, 0x1
.L800C8ED4:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800C8EB0
     addiu $v1, $v1, 0x1
.L800C8EE0:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t0
    bne $v0, $zero, .L800C8E98
     nop
    addu $a1, $zero, $zero
    ori $t1, $zero, 0xFE
    ori $a3, $zero, 0xFF
    lui $a2, %hi(available_characters)
    addiu $a2, $a2, %lo(available_characters)
    ori $t0, $zero, 0x1
.L800C8F08:
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $t1, .L800C8F1C
     nop
    sb $a3, 0x0($a0)
.L800C8F1C:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $a3, .L800C8F58
     addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a0)
    lhu $v1, 0x0($a2)
    sllv $v0, $t0, $v0
    or $v1, $v1, $v0
    sh $v1, 0x0($a2)
.L800C8F58:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800C8F08
     addiu $a0, $a0, 0x1
    jal SyncMenuParty
     ori $a0, $zero, 0x1
    jal GivePlayerToFirstMember
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C8F84 ComparePartyLists
# WHAT IT DOES: Finds who is new in a party and who has left it.
# HOW: Compares two lists of three. The results are filled up with 255.
# Entry: the old party, the new one, where to put the new members and where to put those who are gone. Exit: nothing.
.section .text.ComparePartyLists, "ax", @progbits
.globl ComparePartyLists
ComparePartyLists:
    ori $t1, $zero, 0xFF
    addu $v1, $a3, $zero
    addu $t0, $a2, $zero
    addiu $t2, $a3, 0x3
.L800C8F94:
    sb $t1, 0x0($t0)
    sb $t1, 0x0($v1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $t2
    bne $v0, $zero, .L800C8F94
     addiu $t0, $t0, 0x1
    addu $t1, $a1, $zero
    addiu $t3, $a1, 0x3
    addu $v1, $zero, $zero
.L800C8FB8:
    lbu $t2, 0x0($t1)
    addu $t0, $a0, $zero
.L800C8FC0:
    lbu $v0, 0x0($t0)
    nop
    beq $t2, $v0, .L800C8FF0
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C8FC0
     addiu $t0, $t0, 0x1
    lbu $v0, 0x0($t1)
    nop
    sb $v0, 0x0($a2)
    addiu $a2, $a2, 0x1
.L800C8FF0:
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $t3
    bne $v0, $zero, .L800C8FB8
     addu $v1, $zero, $zero
    addiu $t1, $a0, 0x3
.L800C9004:
    addu $v1, $zero, $zero
    lbu $t0, 0x0($a0)
    addu $a2, $a1, $zero
.L800C9010:
    lbu $v0, 0x0($a2)
    nop
    beq $t0, $v0, .L800C9040
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C9010
     addiu $a2, $a2, 0x1
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
.L800C9040:
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $t1
    bne $v0, $zero, .L800C9004
     nop
    jr $ra
     nop

# @routine field 800C9058 SyncMenuParty
# WHAT IT DOES: Makes the party of the menu the same as the party of the field.
# HOW: Only members who differ are changed, so the others keep their places. The parameter is not used.
# Entry: 1 when the field's party has changed. Exit: party_has_changed, 1 so that the values of the party are worked out again.
.section .text.SyncMenuParty, "ax", @progbits
.globl SyncMenuParty
SyncMenuParty:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    addu $a0, $s0, $zero
    addiu $a1, $s0, 0x7B5
    sw $s1, 0x24($sp)
    addiu $s1, $sp, 0x18
    addiu $a2, $sp, 0x10
    sw $ra, 0x28($sp)
    jal ComparePartyLists
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    jal RemoveFromPartyList
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal AddToPartyList
     addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x1
    lui $at, %hi(party_has_changed)
    sb $v0, %lo(party_has_changed)($at)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800C90C4 SyncFieldParty
# WHAT IT DOES: Makes the party of the field the same as the party of the menu.
# HOW: The other way round than SyncMenuParty.
# Entry: nothing. Exit: nothing.
.section .text.SyncFieldParty, "ax", @progbits
.globl SyncFieldParty
SyncFieldParty:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    lui $s0, %hi(fieldParty)
    addiu $s0, $s0, %lo(fieldParty)
    addu $a0, $s0, $zero
    addiu $a1, $s0, -0x7B5
    sw $s1, 0x24($sp)
    addiu $s1, $sp, 0x18
    addiu $a2, $sp, 0x10
    sw $ra, 0x28($sp)
    jal ComparePartyLists
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    jal RemoveFromPartyList
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal AddToPartyList
     addiu $a1, $sp, 0x10
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800C9124 RemoveFromPartyList
# WHAT IT DOES: Takes characters out of a party.
# HOW: Their places become empty.
# Entry: the party, the list of three who are gone. Exit: nothing.
.section .text.RemoveFromPartyList, "ax", @progbits
.globl RemoveFromPartyList
RemoveFromPartyList:
    addu $a3, $zero, $zero
    ori $t2, $zero, 0xFF
.L800C912C:
    addu $t1, $a1, $a3
    addu $a2, $a0, $zero
    addiu $t0, $a2, 0x3
.L800C9138:
    lbu $v1, 0x0($t1)
    lbu $v0, 0x0($a2)
    nop
    bne $v1, $v0, .L800C9150
     nop
    sb $t2, 0x0($a2)
.L800C9150:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t0
    bne $v0, $zero, .L800C9138
     nop
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800C912C
     nop
    jr $ra
     nop

# @routine field 800C9178 AddToPartyList
# WHAT IT DOES: Puts characters into the empty places of a party.
# HOW: Each gets the first empty place. The 255s at the list's end change nothing.
# Entry: the party, the list of three who are new. Exit: nothing.
.section .text.AddToPartyList, "ax", @progbits
.globl AddToPartyList
AddToPartyList:
    addu $a2, $zero, $zero
    ori $t1, $zero, 0xFF
.L800C9180:
    addu $t0, $a1, $a2
    addu $v1, $a0, $zero
    addiu $a3, $v1, 0x3
.L800C918C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $t1, .L800C91A8
     nop
    lbu $v0, 0x0($t0)
    j .L800C91B8
     sb $v0, 0x0($v1)
.L800C91A8:
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a3
    bne $v0, $zero, .L800C918C
     nop
.L800C91B8:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L800C9180
     nop
    jr $ra
     nop

# @routine field 800C91D0 IfInPartyOpcode
# WHAT IT DOES: Opcode CB, prtyq: skips a part of the script unless a character is in the party.
# HOW: The second argument is how far to go, counted from itself.
# Entry: nothing. Exit: goes on.
.section .text.IfInPartyOpcode, "ax", @progbits
.globl IfInPartyOpcode
IfInPartyOpcode:
    addu $a1, $zero, $zero
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addu $a2, $v1, $zero
    addu $v0, $v0, $a0
    lbu $v1, 0x1($v0)
.L800C9204:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800C9234
     addiu $a1, $a1, 0x1
    lhu $v1, 0x0($a2)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800C9280
     sh $v1, 0x0($a2)
.L800C9234:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800C9204
     nop
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    lhu $v1, 0x0($a1)
    addu $v0, $zero, $zero
    addu $a0, $a0, $v1
    lhu $v1, 0x0($a1)
    lbu $a0, 0x2($a0)
    addiu $v1, $v1, 0x2
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
.L800C9280:
    jr $ra
     nop

# @routine field 800C9288 IfAvailableOpcode
# WHAT IT DOES: Opcode CC, membq: skips a part of the script unless a character is available.
# HOW: The second argument is how far to go, counted from itself.
# Entry: nothing. Exit: goes on.
.section .text.IfAvailableOpcode, "ax", @progbits
.globl IfAvailableOpcode
IfAvailableOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $a1, $v0, $v1
    lhu $v1, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $a0, $v0, $v1
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    lbu $v1, 0x1($a0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800C92EC
     addu $v0, $zero, $zero
    lhu $v1, 0x0($a1)
    lbu $a0, 0x2($a0)
    addiu $v1, $v1, 0x2
    addu $a0, $a0, $v1
    j .L800C92FC
     sh $a0, 0x0($a1)
.L800C92EC:
    lhu $v1, 0x0($a1)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($a1)
.L800C92FC:
    jr $ra
     nop

# @routine field 800C9304 SetAvailableOpcode
# WHAT IT DOES: Opcode CD, mmb+-: makes a character available, or takes that back.
# HOW: The first argument says which; 0 also empties his place in the field's party.
# Entry: nothing. Exit: goes on.
.section .text.SetAvailableOpcode, "ax", @progbits
.globl SetAvailableOpcode
SetAvailableOpcode:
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
    lbu $v1, 0x1($v0)
    lbu $a2, 0x2($v0)
    beq $v1, $zero, .L800C9360
     ori $v1, $zero, 0x1
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $a0, 0x0($v0)
    sllv $v1, $v1, $a2
    or $a0, $a0, $v1
    j .L800C93D8
     sh $a0, 0x0($v0)
.L800C9360:
    addu $a1, $zero, $zero
    addu $v0, $a2, $zero
    ori $a3, $zero, 0xFF
    lui $a0, %hi(available_characters)
    addiu $a0, $a0, %lo(available_characters)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $a2
    lhu $v1, 0x0($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L800C938C:
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a2, .L800C93C0
     addiu $v0, $a1, 0x1
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
.L800C93C0:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800C938C
     nop
.L800C93D8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x3
    sh $v1, 0x0($v0)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800C9408 LockCharacterOpcode
# WHAT IT DOES: Opcode CE, mmblk: locks a character, so the player cannot move him in or out of the party.
# HOW: Sets his bit.
# Entry: nothing. Exit: goes on.
.section .text.LockCharacterOpcode, "ax", @progbits
.globl LockCharacterOpcode
LockCharacterOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $a2, %hi(D_8009CDD8)
    addiu $a2, $a2, %lo(D_8009CDD8)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1
    lbu $a1, 0x1($v0)
    lhu $v0, 0x0($a2)
    sllv $v1, $v1, $a1
    or $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($a0)
    jr $ra
     addu $v0, $zero, $zero

# @routine field 800C9468 UnlockCharacterOpcode
# WHAT IT DOES: Opcode CF, mmbuk: unlocks a character.
# HOW: Clears his bit.
# Entry: nothing. Exit: goes on.
.section .text.UnlockCharacterOpcode, "ax", @progbits
.globl UnlockCharacterOpcode
UnlockCharacterOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $a1, %hi(D_8009CDD8)
    addiu $a1, $a1, %lo(D_8009CDD8)
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lhu $v1, 0x0($a1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($a0)
    jr $ra
     addu $v0, $zero, $zero
