# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CEB20 GivePlayerToFirstMember
# WHAT IT DOES: Gives the player the model of the party's first member.
# HOW: Leaves things as they are when the place is empty or the character has no entity or model.
# Entry: the field's party. Exit: the player's model in the state of the field.
.section .text.GivePlayerToFirstMember, "ax", @progbits
.globl GivePlayerToFirstMember
GivePlayerToFirstMember:
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800CEB8C
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    beq $a0, $v1, .L800CEB8C
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $v1, .L800CEB8C
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sh $v0, 0x2A($v1)
.L800CEB8C:
    jr $ra
     nop

# @routine field 800CEB94 SetEntityCharacterOpcode
# WHAT IT DOES: Opcode A0, pc: says which character the entity is.
# HOW: The first member of the party becomes the player's model. All others are hidden and cannot be touched or
#      spoken to.
# Entry: nothing. Exit: goes on.
.section .text.SetEntityCharacterOpcode, "ax", @progbits
.globl SetEntityCharacterOpcode
SetEntityCharacterOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CEBBC
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0C88)
    addiu $a0, $a0, %lo(D_800A0C88)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CEBBC:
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
.L800CEC10:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800CED2C
     nop
    beq $a1, $zero, .L800CECEC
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
    j .L800CED14
     sb $a3, 0x5B($v0)
.L800CECEC:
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
.L800CED14:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    j .L800CEE24
     addu $a0, $a0, $t0
.L800CED2C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800CEC10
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
.L800CEE24:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    sh $v1, 0x0($a0)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CEE44 AddPartyMemberOpcode
# WHAT IT DOES: Opcode C8, prtyp: takes a character into the party.
# HOW: He gets the first empty place, or the last one when there is none, and becomes available. One who is in the
#      party already changes nothing.
# Entry: nothing. Exit: goes on.
.section .text.AddPartyMemberOpcode, "ax", @progbits
.globl AddPartyMemberOpcode
AddPartyMemberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CEE6C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0C8C)
    addiu $a0, $a0, %lo(D_800A0C8C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CEE6C:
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
    addu $a0, $zero, $zero
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    andi $v1, $a1, 0xFF
.L800CEEAC:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800CEEF8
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
    j .L800CF00C
     addu $a0, $zero, $zero
.L800CEEF8:
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800CEEAC
     andi $a3, $a1, 0xFF
    addu $a0, $zero, $zero
    lui $t0, %hi(available_characters)
    addiu $t0, $t0, %lo(available_characters)
    addiu $v1, $t0, -0x3F9
.L800CEF14:
    lbu $v0, 0x0($v1)
    ori $a2, $zero, 0xFF
    bne $v0, $a2, .L800CEF68
     nop
    beq $a3, $v0, .L800CEF40
     sb $a1, 0x0($v1)
    ori $v0, $zero, 0x1
    lhu $v1, 0x0($t0)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    sh $v1, 0x0($t0)
.L800CEF40:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CEFDC
     nop
    lui $a0, %hi(D_800A0C94)
    addiu $a0, $a0, %lo(D_800A0C94)
    j .L800CEFC4
     nop
.L800CEF68:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800CEF14
     addiu $v1, $v1, 0x1
    lui $at, %hi(D_8009D393)
    sb $a1, %lo(D_8009D393)($at)
    andi $a3, $a1, 0xFF
    beq $a3, $a2, .L800CEFA4
     ori $v0, $zero, 0x1
    lui $v1, %hi(available_characters)
    lhu $v1, %lo(available_characters)($v1)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    lui $at, %hi(available_characters)
    sh $v1, %lo(available_characters)($at)
.L800CEFA4:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CEFDC
     nop
    lui $a0, %hi(D_800A0C9C)
    addiu $a0, $a0, %lo(D_800A0C9C)
.L800CEFC4:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a3
    lbu $a1, 0x0($at)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800CEFDC:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x2
    jal GivePlayerToFirstMember
     sh $v1, 0x0($v0)
    ori $a0, $zero, 0x1
.L800CF00C:
    jal SyncMenuParty
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CF028 RemovePartyMemberOpcode
# WHAT IT DOES: Opcode C9, prtym: takes a character out of the party.
# HOW: Empties his place. He stays available.
# Entry: nothing. Exit: goes on.
.section .text.RemovePartyMemberOpcode, "ax", @progbits
.globl RemovePartyMemberOpcode
RemovePartyMemberOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF054
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0CA4)
    addiu $a0, $a0, %lo(D_800A0CA4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CF054:
    ori $a2, $zero, 0xFF
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $a1, %hi(fieldParty)
    addiu $a1, $a1, %lo(fieldParty)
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
.L800CF098:
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $v1, .L800CF0E4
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
    j .L800CF12C
     sh $v1, 0x0($a0)
.L800CF0E4:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $a0
    bne $v0, $zero, .L800CF098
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
.L800CF12C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CF140 SetPartyOpcode
# WHAT IT DOES: Opcode CA, prtye: sets the whole party.
# HOW: Hands the three bytes behind the opcode to SetFieldParty.
# Entry: nothing. Exit: goes on.
.section .text.SetPartyOpcode, "ax", @progbits
.globl SetPartyOpcode
SetPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF168
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0CAC)
    addiu $a0, $a0, %lo(D_800A0CAC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CF168:
    addu $a0, $zero, $zero
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    addiu $a1, $sp, 0x10
.L800CF178:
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
    bne $v0, $zero, .L800CF178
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

# @routine field 800CF200 SetPartyFromVariablesOpcode
# WHAT IT DOES: Opcode 0A, sptye: sets the whole party from variables.
# HOW: Hands the three arguments to SetFieldParty.
# Entry: nothing. Exit: goes on.
.section .text.SetPartyFromVariablesOpcode, "ax", @progbits
.globl SetPartyFromVariablesOpcode
SetPartyFromVariablesOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF234
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0CB4)
    addiu $a0, $a0, %lo(D_800A0CB4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800CF234:
    addu $s1, $zero, $zero
    addiu $s2, $sp, 0x10
.L800CF23C:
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
    bne $v0, $zero, .L800CF23C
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

# @routine field 800CF2BC GetPartyOpcode
# WHAT IT DOES: Opcode 0B, gptye: puts the members of the party into three variables.
# HOW: 255 stands for an empty place.
# Entry: nothing. Exit: goes on.
.section .text.GetPartyOpcode, "ax", @progbits
.globl GetPartyOpcode
GetPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF2E8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0CBC)
    addiu $a0, $a0, %lo(D_800A0CBC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800CF2E8:
    addu $v1, $zero, $zero
.L800CF2EC:
    addiu $s0, $v1, 0x1
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    addiu $a1, $v1, 0x3
    sll $a1, $a1, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    jal WriteFieldVariableByte
     sra $a1, $a1, 16
    addu $v1, $s0, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800CF2EC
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

# @routine field 800CF368 SetFieldParty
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
.L800CF37C:
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $t1, .L800CF3C4
     nop
    addu $a3, $a2, $zero
    lui $a1, %hi(fieldParty)
    addiu $a1, $a1, %lo(fieldParty)
    addiu $t0, $a1, 0x3
.L800CF39C:
    lbu $v1, 0x0($a3)
    lbu $v0, 0x0($a1)
    nop
    bne $v1, $v0, .L800CF3B4
     nop
    sb $t1, 0x0($a1)
.L800CF3B4:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $t0
    bne $v0, $zero, .L800CF39C
     nop
.L800CF3C4:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t2
    bne $v0, $zero, .L800CF37C
     ori $a3, $zero, 0xFF
    lui $a2, %hi(fieldParty)
    addiu $a2, $a2, %lo(fieldParty)
    addiu $t0, $a2, 0x3
.L800CF3E0:
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $a3, .L800CF428
     nop
    addu $a1, $zero, $zero
    addu $v1, $a0, $zero
.L800CF3F8:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L800CF41C
     addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a2)
    ori $a1, $zero, 0x3
    sb $v0, 0x0($v1)
    addiu $v1, $a0, 0x3
    addiu $a1, $a1, 0x1
.L800CF41C:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800CF3F8
     addiu $v1, $v1, 0x1
.L800CF428:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t0
    bne $v0, $zero, .L800CF3E0
     nop
    addu $a1, $zero, $zero
    ori $t1, $zero, 0xFE
    ori $a3, $zero, 0xFF
    lui $a2, %hi(available_characters)
    addiu $a2, $a2, %lo(available_characters)
    ori $t0, $zero, 0x1
.L800CF450:
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $t1, .L800CF464
     nop
    sb $a3, 0x0($a0)
.L800CF464:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $a3, .L800CF4A0
     addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a0)
    lhu $v1, 0x0($a2)
    sllv $v0, $t0, $v0
    or $v1, $v1, $v0
    sh $v1, 0x0($a2)
.L800CF4A0:
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800CF450
     addiu $a0, $a0, 0x1
    jal SyncMenuParty
     ori $a0, $zero, 0x1
    jal GivePlayerToFirstMember
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CF4CC ComparePartyLists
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
.L800CF4DC:
    sb $t1, 0x0($t0)
    sb $t1, 0x0($v1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $t2
    bne $v0, $zero, .L800CF4DC
     addiu $t0, $t0, 0x1
    addu $t1, $a1, $zero
    addiu $t3, $a1, 0x3
    addu $v1, $zero, $zero
.L800CF500:
    lbu $t2, 0x0($t1)
    addu $t0, $a0, $zero
.L800CF508:
    lbu $v0, 0x0($t0)
    nop
    beq $t2, $v0, .L800CF538
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800CF508
     addiu $t0, $t0, 0x1
    lbu $v0, 0x0($t1)
    nop
    sb $v0, 0x0($a2)
    addiu $a2, $a2, 0x1
.L800CF538:
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $t3
    bne $v0, $zero, .L800CF500
     addu $v1, $zero, $zero
    addiu $t1, $a0, 0x3
.L800CF54C:
    addu $v1, $zero, $zero
    lbu $t0, 0x0($a0)
    addu $a2, $a1, $zero
.L800CF558:
    lbu $v0, 0x0($a2)
    nop
    beq $t0, $v0, .L800CF588
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800CF558
     addiu $a2, $a2, 0x1
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
.L800CF588:
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $t1
    bne $v0, $zero, .L800CF54C
     nop
    jr $ra
     nop

# @routine field 800CF5A0 SyncMenuParty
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

# @routine field 800CF60C SyncFieldParty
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

# @routine field 800CF66C RemoveFromPartyList
# WHAT IT DOES: Takes characters out of a party.
# HOW: Their places become empty.
# Entry: the party, the list of three who are gone. Exit: nothing.
.section .text.RemoveFromPartyList, "ax", @progbits
.globl RemoveFromPartyList
RemoveFromPartyList:
    addu $a3, $zero, $zero
    ori $t2, $zero, 0xFF
.L800CF674:
    addu $t1, $a1, $a3
    addu $a2, $a0, $zero
    addiu $t0, $a2, 0x3
.L800CF680:
    lbu $v1, 0x0($t1)
    lbu $v0, 0x0($a2)
    nop
    bne $v1, $v0, .L800CF698
     nop
    sb $t2, 0x0($a2)
.L800CF698:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t0
    bne $v0, $zero, .L800CF680
     nop
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800CF674
     nop
    jr $ra
     nop

# @routine field 800CF6C0 AddToPartyList
# WHAT IT DOES: Puts characters into the empty places of a party.
# HOW: Each gets the first empty place. The 255s at the list's end change nothing.
# Entry: the party, the list of three who are new. Exit: nothing.
.section .text.AddToPartyList, "ax", @progbits
.globl AddToPartyList
AddToPartyList:
    addu $a2, $zero, $zero
    ori $t1, $zero, 0xFF
.L800CF6C8:
    addu $t0, $a1, $a2
    addu $v1, $a0, $zero
    addiu $a3, $v1, 0x3
.L800CF6D4:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $t1, .L800CF6F0
     nop
    lbu $v0, 0x0($t0)
    j .L800CF700
     sb $v0, 0x0($v1)
.L800CF6F0:
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a3
    bne $v0, $zero, .L800CF6D4
     nop
.L800CF700:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L800CF6C8
     nop
    jr $ra
     nop

# @routine field 800CF718 IfInPartyOpcode
# WHAT IT DOES: Opcode CB, prtyq: skips a part of the script unless a character is in the party.
# HOW: The second argument is how far to go, counted from itself.
# Entry: nothing. Exit: goes on.
.section .text.IfInPartyOpcode, "ax", @progbits
.globl IfInPartyOpcode
IfInPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF744
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0CC4)
    addiu $a0, $a0, %lo(D_800A0CC4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CF744:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addu $a0, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
.L800CF77C:
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800CF7E8
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF7C0
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0CCC)
    addiu $a0, $a0, %lo(D_800A0CCC)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800CF7C0:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800CF860
     sh $v1, 0x0($a0)
.L800CF7E8:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800CF77C
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF820
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0CD8)
    addiu $a0, $a0, %lo(D_800A0CD8)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800CF820:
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
.L800CF860:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CF874 IfAvailableOpcode
# WHAT IT DOES: Opcode CC, membq: skips a part of the script unless a character is available.
# HOW: The second argument is how far to go, counted from itself.
# Entry: nothing. Exit: goes on.
.section .text.IfAvailableOpcode, "ax", @progbits
.globl IfAvailableOpcode
IfAvailableOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF8A0
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0CE4)
    addiu $a0, $a0, %lo(D_800A0CE4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CF8A0:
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
    lui $v1, %hi(available_characters)
    lhu $v1, %lo(available_characters)($v1)
    lbu $v0, 0x1($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800CF944
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF91C
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0CEC)
    addiu $a0, $a0, %lo(D_800A0CEC)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800CF91C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800CF9A4
     sh $v1, 0x0($a0)
.L800CF944:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF96C
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0CF8)
    addiu $a0, $a0, %lo(D_800A0CF8)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800CF96C:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $a1, $a1, 1
    addu $a1, $a1, $s0
    lhu $v1, 0x0($a1)
    addu $v0, $zero, $zero
    addu $a0, $a0, $v1
    lhu $v1, 0x0($a1)
    lbu $a0, 0x2($a0)
    addiu $v1, $v1, 0x2
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
.L800CF9A4:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CF9B8 SetAvailableOpcode
# WHAT IT DOES: Opcode CD, mmb+-: makes a character available, or takes that back.
# HOW: The first argument says which; 0 also empties his place in the field's party.
# Entry: nothing. Exit: goes on.
.section .text.SetAvailableOpcode, "ax", @progbits
.globl SetAvailableOpcode
SetAvailableOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CF9E0
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0D04)
    addiu $a0, $a0, %lo(D_800A0D04)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CF9E0:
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
    beq $v1, $zero, .L800CFA3C
     ori $v1, $zero, 0x1
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $a0, 0x0($v0)
    sllv $v1, $v1, $a2
    or $a0, $a0, $v1
    j .L800CFAB4
     sh $a0, 0x0($v0)
.L800CFA3C:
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
    sll $v0, $a1, 16
.L800CFA6C:
    sra $v1, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a2, .L800CFA9C
     addiu $v0, $a1, 0x1
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
.L800CFA9C:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800CFA6C
     sll $v0, $a1, 16
.L800CFAB4:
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
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CFAF0 LockCharacterOpcode
# WHAT IT DOES: Opcode CE, mmblk: locks a character, so the player cannot move him in or out of the party.
# HOW: Sets his bit.
# Entry: nothing. Exit: goes on.
.section .text.LockCharacterOpcode, "ax", @progbits
.globl LockCharacterOpcode
LockCharacterOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CFB18
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0D0C)
    addiu $a0, $a0, %lo(D_800A0D0C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CFB18:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $a2, %hi(D_8009D788)
    addiu $a2, $a2, %lo(D_8009D788)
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
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CFB84 UnlockCharacterOpcode
# WHAT IT DOES: Opcode CF, mmbuk: unlocks a character.
# HOW: Clears his bit.
# Entry: nothing. Exit: goes on.
.section .text.UnlockCharacterOpcode, "ax", @progbits
.globl UnlockCharacterOpcode
UnlockCharacterOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CFBAC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0D14)
    addiu $a0, $a0, %lo(D_800A0D14)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800CFBAC:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $a1, %hi(D_8009D788)
    addiu $a1, $a1, %lo(D_8009D788)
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
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
