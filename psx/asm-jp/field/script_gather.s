# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C94CC SwitchSolidOpcode
# WHAT IT DOES: Opcode C7, solid: says whether others can walk through the entity's model.
# HOW: 0 makes it solid. An entity without a model is ignored.
# Entry: nothing. Exit: goes on.
.section .text.SwitchSolidOpcode, "ax", @progbits
.globl SwitchSolidOpcode
SwitchSolidOpcode:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C9530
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
    sb $v1, 0x59($v0)
.L800C9530:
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

# @routine field 800C9560 SetFocusHeightOpcode
# WHAT IT DOES: Opcode 6A, vwoft: changes the height above a model that the view looks at.
# HOW: The arguments are the height, the number of steps and the way to go there; way 0 sets it at once.
# Entry: nothing. Exit: goes on.
.section .text.SetFocusHeightOpcode, "ax", @progbits
.globl SetFocusHeightOpcode
SetFocusHeightOpcode:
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
    lbu $v0, 0x6($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    beq $v0, $zero, .L800C9654
     ori $a0, $zero, 0x1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lhu $v0, 0x16($v1)
    ori $a1, $zero, 0x2
    jal ReadFieldArgumentWord
     sh $v0, 0x18($v1)
    ori $a0, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a1, $zero, 0x4
    jal ReadFieldArgumentWord
     sh $v0, 0x1A($v1)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $v0, 0x12($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s0
    lhu $v1, 0x0($v0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x6($v0)
    nop
    sb $v0, 0x14($v1)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x13($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    j .L800C96AC
     addu $a0, $a0, $s0
.L800C9654:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    sb $zero, 0x12($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    sh $v0, 0x16($v1)
    sb $zero, 0x13($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x14($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    sll $a0, $a0, 1
    addu $a0, $a0, $s0
    sh $zero, 0x18($v0)
    sh $zero, 0x1A($v0)
.L800C96AC:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x7
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C96D0 GatherPartyOpcode
# WHAT IT DOES: Opcode 08, join: lets the party walk into its first member.
# HOW: Moves the second and the third one step on each time. The player is locked until both are done; then the first
#      member is solid again.
# Entry: nothing. Exit: goes on, or the turn is over while they walk.
.section .text.GatherPartyOpcode, "ax", @progbits
.globl GatherPartyOpcode
GatherPartyOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $a0, %hi(D_8009C9E2)
    lbu $a0, %lo(D_8009C9E2)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(partyGatherEntity)
    sb $v0, %lo(partyGatherEntity)($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C974C
     ori $s0, $zero, 0x1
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
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    jal GatherPartyMember
     nop
    addu $s0, $v0, $zero
.L800C974C:
    lui $a0, %hi(D_8009C9E3)
    lbu $a0, %lo(D_8009C9E3)($a0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800C97B0
     nop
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
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    jal GatherPartyMember
     nop
    j .L800C97B4
     addu $v1, $v0, $zero
.L800C97B0:
    ori $v1, $zero, 0x1
.L800C97B4:
    sll $v0, $s0, 16
    beq $v0, $zero, .L800C98D0
     sll $v0, $v1, 16
    beq $v0, $zero, .L800C98D0
     addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $a1, 16
.L800C97D0:
    sra $a0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a2, .L800C986C
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    bne $a0, $zero, .L800C986C
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800C9868
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sb $zero, 0x59($v1)
.L800C9868:
    addiu $v0, $a1, 0x1
.L800C986C:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800C97D0
     sll $v0, $a1, 16
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    lui $v1, %hi(scriptLocksPlayer)
    lbu $v1, %lo(scriptLocksPlayer)($v1)
    addu $v0, $zero, $zero
    sb $v1, 0x32($a0)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v1
    lhu $v1, 0x0($a1)
    ori $a0, $zero, 0xFF
    lui $at, %hi(partyGatherEntity)
    sb $a0, %lo(partyGatherEntity)($at)
    addiu $v1, $v1, 0x2
    j .L800C99A4
     sh $v1, 0x0($a1)
.L800C98D0:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $a2, $zero, 0x1
    sb $a2, 0x32($v0)
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800C99A0
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $v1, .L800C99A4
     ori $v0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $a1
    sb $a2, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x5D($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $zero, 0x6A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $a2, 0x59($v0)
.L800C99A0:
    ori $v0, $zero, 0x1
.L800C99A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C99B8 SpreadPartyOpcode
# WHAT IT DOES: Opcode 09, split: lets the party walk out of its first member.
# HOW: The second and the third have a place, a direction and share the number of frames. The rest is as in
#      GatherPartyOpcode.
# Entry: nothing. Exit: goes on, or the turn is over while they walk.
.section .text.SpreadPartyOpcode, "ax", @progbits
.globl SpreadPartyOpcode
SpreadPartyOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_8009C9E2)
    lbu $s2, %lo(D_8009C9E2)($s2)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(partyGatherEntity)
    sb $v0, %lo(partyGatherEntity)($at)
    ori $v0, $zero, 0xFF
    bne $s2, $v0, .L800C99FC
     ori $a0, $zero, 0x1
    j .L800C9A80
     ori $s2, $zero, 0x1
.L800C99FC:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x6
    sll $s1, $v0, 16
    jal ReadFieldArgumentWord
     sra $s1, $s1, 16
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x8
    sll $s0, $v0, 16
    jal ReadFieldArgumentByte
     sra $s0, $s0, 16
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addu $a1, $s1, $zero
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    andi $a3, $v0, 0xFF
    addu $v1, $v1, $a0
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $s2
    lbu $a0, 0x0($at)
    lbu $v0, 0xE($v1)
    addu $a2, $s0, $zero
    jal SpreadPartyMember
     sw $v0, 0x10($sp)
    addu $s2, $v0, $zero
.L800C9A80:
    lui $s3, %hi(D_8009C9E3)
    lbu $s3, %lo(D_8009C9E3)($s3)
    ori $v0, $zero, 0xFF
    bne $s3, $v0, .L800C9A9C
     ori $a0, $zero, 0x4
    j .L800C9B20
     ori $v1, $zero, 0x1
.L800C9A9C:
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x9
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0xB
    sll $s1, $v0, 16
    jal ReadFieldArgumentWord
     sra $s1, $s1, 16
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0xD
    sll $s0, $v0, 16
    jal ReadFieldArgumentByte
     sra $s0, $s0, 16
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    addu $a1, $s1, $zero
    sll $v1, $v1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    andi $a3, $v0, 0xFF
    addu $v1, $v1, $a0
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $s3
    lbu $a0, 0x0($at)
    lbu $v0, 0xE($v1)
    addu $a2, $s0, $zero
    jal SpreadPartyMember
     sw $v0, 0x10($sp)
    addu $v1, $v0, $zero
.L800C9B20:
    sll $v0, $s2, 16
    beq $v0, $zero, .L800C9C3C
     sll $v0, $v1, 16
    beq $v0, $zero, .L800C9C3C
     addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $a1, 16
.L800C9B3C:
    sra $a0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a2, .L800C9BD8
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    bne $a0, $zero, .L800C9BD8
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800C9BD4
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sb $zero, 0x59($v1)
.L800C9BD4:
    addiu $v0, $a1, 0x1
.L800C9BD8:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800C9B3C
     sll $v0, $a1, 16
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    lui $v1, %hi(scriptLocksPlayer)
    lbu $v1, %lo(scriptLocksPlayer)($v1)
    addu $v0, $zero, $zero
    sb $v1, 0x32($a0)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v1
    lhu $v1, 0x0($a1)
    ori $a0, $zero, 0xFF
    lui $at, %hi(partyGatherEntity)
    sb $a0, %lo(partyGatherEntity)($at)
    addiu $v1, $v1, 0xF
    j .L800C9D10
     sh $v1, 0x0($a1)
.L800C9C3C:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $a2, $zero, 0x1
    sb $a2, 0x32($v0)
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800C9D0C
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $v1, .L800C9D10
     ori $v0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $a1
    sb $a2, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x5D($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $zero, 0x6A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $a2, 0x59($v0)
.L800C9D0C:
    ori $v0, $zero, 0x1
.L800C9D10:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800C9D30 GatherPartyMember
# WHAT IT DOES: Moves one member of the party a step on his way to the first one.
# HOW: He turns to him, walks there, and is hidden and no longer solid when he has arrived.
# Entry: his entity, the time for the walk. Exit: 1 when he is done or cannot walk, else 0.
.section .text.GatherPartyMember, "ax", @progbits
.globl GatherPartyMember
GatherPartyMember:
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    addu $s2, $a1, $zero
    lui $v1, %hi(fieldParty)
    lbu $v1, %lo(fieldParty)($v1)
    ori $a1, $zero, 0xFF
    sw $ra, 0x4C($sp)
    sw $s1, 0x44($sp)
    beq $v1, $a1, .L800CA09C
     sw $s0, 0x40($sp)
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $s1, 0x0($at)
    nop
    beq $s1, $a1, .L800CA09C
     sll $v0, $a0, 16
    sra $s0, $v0, 16
    beq $s0, $a1, .L800CA09C
     ori $v0, $zero, 0x1
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800C9F64
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C9DB4
     nop
    beq $v1, $zero, .L800C9DD0
     addiu $a0, $sp, 0x18
    j .L800CA0A8
     addu $v0, $zero, $zero
.L800C9DB4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CA020
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800CA0A8
     ori $v0, $zero, 0x1
    j .L800CA0A8
     addu $v0, $zero, $zero
.L800C9DD0:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0xC($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x10($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x1C($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x20($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0xC($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x28($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x10($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x2C($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    addiu $a1, $sp, 0x28
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    addiu $a2, $sp, 0x38
    sra $v0, $v0, 12
    jal GetFieldDirection
     sw $v0, 0x30($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    addu $a0, $s0, $zero
    sll $v1, $a1, 5
    addu $v1, $v1, $a1
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    lbu $a1, 0x38($v1)
    jal StartPartyTurn
     andi $a2, $v0, 0xFF
    ori $v0, $zero, 0x2
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CA0A8
     addu $v0, $zero, $zero
.L800C9F64:
    jal EndPartyWalk
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800CA0A4
     ori $a0, $zero, 0x1
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a0, 0x59($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a0, 0x5B($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sb $zero, 0x5C($v1)
    ori $v1, $zero, 0x3
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v1, 0x0($at)
    j .L800CA0A8
     ori $v0, $zero, 0x1
.L800CA020:
    jal EndPartyTurn
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800CA0A4
     addu $a0, $s0, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    sll $a3, $s2, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a1, 0xC($v0)
    lw $a2, 0x10($v0)
    sra $a3, $a3, 16
    sw $zero, 0x10($sp)
    sll $a1, $a1, 4
    sra $a1, $a1, 16
    sll $a2, $a2, 4
    jal StartPartyWalk
     sra $a2, $a2, 16
    ori $v0, $zero, 0x1
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CA0A8
     addu $v0, $zero, $zero
.L800CA09C:
    j .L800CA0A8
     ori $v0, $zero, 0x1
.L800CA0A4:
    addu $v0, $zero, $zero
.L800CA0A8:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine field 800CA0C4 SpreadPartyMember
# WHAT IT DOES: Moves one member of the party a step on his way out of the first one.
# HOW: He appears where the first one stands, walks to his place, becomes solid there and turns.
# Entry: his entity, the place, the direction to look in at the end, the time for the walk. Exit: 1 when he is done, else 0.
.section .text.SpreadPartyMember, "ax", @progbits
.globl SpreadPartyMember
SpreadPartyMember:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a3, $zero
    sll $a0, $a0, 16
    sw $s0, 0x18($sp)
    sra $s0, $a0, 16
    lw $t0, 0x38($sp)
    ori $v0, $zero, 0xFF
    bne $s0, $v0, .L800CA0F4
     sw $ra, 0x20($sp)
    j .L800CA270
     ori $v0, $zero, 0x1
.L800CA0F4:
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $a3, $zero, 0x1
    beq $v1, $a3, .L800CA180
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800CA128
     nop
    beq $v1, $zero, .L800CA144
     addu $a0, $s0, $zero
    j .L800CA270
     addu $v0, $zero, $zero
.L800CA128:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CA244
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800CA270
     ori $v0, $zero, 0x1
    j .L800CA270
     addu $v0, $zero, $zero
.L800CA144:
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sw $a3, 0x10($sp)
    sll $a3, $t0, 16
    jal StartPartyWalk
     sra $a3, $a3, 16
    ori $v0, $zero, 0x1
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CA270
     addu $v0, $zero, $zero
.L800CA180:
    jal EndPartyWalk
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800CA26C
     addu $a0, $s0, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x59($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x5B($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $a1, 0x38($v0)
    jal StartPartyTurn
     andi $a2, $s1, 0xFF
    ori $v0, $zero, 0x2
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CA270
     addu $v0, $zero, $zero
.L800CA244:
    jal EndPartyTurn
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800CA26C
     ori $v0, $zero, 0x3
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CA270
     ori $v0, $zero, 0x1
.L800CA26C:
    addu $v0, $zero, $zero
.L800CA270:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800CA288 StartPartyWalk
# WHAT IT DOES: Sends a member of the party to a place, in a given time.
# HOW: Shows his model, which nobody can touch or speak to, and works the speed out from the distance and the time.
#      His usual speed is kept for later. Over a speed of 0x600 he runs.
# Entry: his entity, the place, the time in frames, and whether he starts where the first member stands. Exit: nothing.
.section .text.StartPartyWalk, "ax", @progbits
.globl StartPartyWalk
StartPartyWalk:
    addiu $sp, $sp, -0x50
    addu $t0, $a1, $zero
    sw $s2, 0x40($sp)
    addu $s2, $a3, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a0, $zero
    lui $v1, %hi(fieldParty)
    lbu $v1, %lo(fieldParty)($v1)
    lw $a1, 0x60($sp)
    ori $v0, $zero, 0xFF
    sw $ra, 0x48($sp)
    sw $s1, 0x3C($sp)
    beq $v1, $v0, .L800CA898
     sw $s0, 0x38($sp)
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    nop
    beq $a3, $v0, .L800CA898
     sll $v0, $a0, 16
    sra $s0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $s1, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $s1, 0x5C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $s1, 0x59($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $s1, 0x5B($v0)
    sll $v0, $a1, 16
    beq $v0, $zero, .L800CA4A4
     sll $a2, $a2, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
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
    sw $v0, 0xC($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
    sw $v0, 0x10($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
    lw $v0, 0x14($v0)
    addu $v1, $v1, $a1
    sw $v0, 0x14($v1)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
    lhu $v0, 0x72($v0)
    addu $v1, $v1, $a1
    sh $v0, 0x72($v1)
.L800CA4A4:
    sll $a3, $t0, 16
    sra $a3, $a3, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $zero, 0x68($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $zero, 0x37($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v1, $a3, 12
    sw $v1, 0x78($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    sra $a2, $a2, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v1, $a2, 12
    sw $v1, 0x7C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v0, 0x70($v0)
    sll $v1, $v1, 1
    lui $at, %hi(walkSpeedKept)
    addiu $at, $at, %lo(walkSpeedKept)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0xC($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x10($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x10($v0)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x14($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x14($v0)
    addiu $a0, $sp, 0x10
    sw $a3, 0x20($sp)
    sw $a2, 0x24($sp)
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addiu $a2, $sp, 0x30
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x14($v0)
    addiu $a1, $sp, 0x20
    sra $v0, $v0, 12
    jal GetFieldDirection
     sw $v0, 0x28($sp)
    sll $v0, $s2, 16
    lw $a0, 0x30($sp)
    sra $v0, $v0, 16
    sll $a0, $a0, 8
    div $zero, $a0, $v0
    bne $v0, $zero, .L800CA68C
     nop
    break 7
.L800CA68C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CA6A4
     lui $at, 0x8000
    bne $a0, $at, .L800CA6A4
     nop
    break 6
.L800CA6A4:
    mflo $a0
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sh $a0, 0x70($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a1
    lhu $v0, 0x70($a0)
    nop
    sltiu $v0, $v0, 0x601
    bne $v0, $zero, .L800CA724
     ori $v0, $zero, 0x1
    lbu $v1, 0x5E($a0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CA810
     ori $v0, $zero, 0x2
    j .L800CA738
     sb $v0, 0x5E($a0)
.L800CA724:
    lbu $v1, 0x5E($a0)
    nop
    beq $v1, $v0, .L800CA814
     sll $v1, $s3, 16
    sb $s1, 0x5E($a0)
.L800CA738:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
.L800CA810:
    sll $v1, $s3, 16
.L800CA814:
    sra $v1, $v1, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $a1, $zero, 0x1
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $a1, 0x5D($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $zero, 0x6A($v0)
.L800CA898:
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine field 800CA8B8 EndPartyWalk
# WHAT IT DOES: Tells whether a member of the party has reached his place, and ends the walk.
# HOW: Frees his model and its animation and gives him his usual speed back.
# Entry: his entity. Exit: 1 when he is there, else 0.
.section .text.EndPartyWalk, "ax", @progbits
.globl EndPartyWalk
EndPartyWalk:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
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
    addu $a1, $v0, $v1
    lh $v1, 0x6A($a1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800CA994
     addu $v0, $zero, $zero
    sb $zero, 0x5D($a1)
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
    lbu $v1, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $a0, $a0, 1
    lui $a1, %hi(scriptModels)
    lw $a1, %lo(scriptModels)($a1)
    lui $at, %hi(walkSpeedKept)
    addiu $at, $at, %lo(walkSpeedKept)
    addu $at, $at, $a0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    sh $a0, 0x70($v1)
.L800CA994:
    jr $ra
     nop

# @routine field 800CA99C StartPartyTurn
# WHAT IT DOES: Starts a smooth turn of an entity's model.
# HOW: It takes 16 steps and goes the shorter way round.
# Entry: the entity, the direction it begins at, the one it ends at. Exit: nothing.
.section .text.StartPartyTurn, "ax", @progbits
.globl StartPartyTurn
StartPartyTurn:
    sll $a0, $a0, 16
    sra $a3, $a0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800CAB18
     sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    andi $v1, $a1, 0xFF
    addu $v0, $v0, $a0
    sh $v1, 0x3C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    ori $v1, $zero, 0x2
    sb $v1, 0x3B($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x3A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x10
    sb $v1, 0x39($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    andi $v1, $a2, 0xFF
    sh $v1, 0x3E($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a2, $v0, $a0
    lhu $a1, 0x3E($a2)
    lhu $a3, 0x3C($a2)
    nop
    subu $v1, $a1, $a3
    sll $v0, $v1, 16
    bgez $v0, .L800CAAE4
     addu $a0, $v1, $zero
    nor $v0, $zero, $v1
    addiu $a0, $v0, 0x1
.L800CAAE4:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800CAB18
     sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800CAB14
     addiu $v0, $a1, -0x100
    addiu $v0, $a1, 0x100
.L800CAB14:
    sh $v0, 0x3E($a2)
.L800CAB18:
    jr $ra
     nop

# @routine field 800CAB20 EndPartyTurn
# WHAT IT DOES: Tells whether an entity's model has finished its turn, and ends the turn.
# HOW: An entity without a model is always done.
# Entry: the entity. Exit: 1 when it is done, else 0.
.section .text.EndPartyTurn, "ax", @progbits
.globl EndPartyTurn
EndPartyTurn:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800CAB4C
     sll $v0, $v1, 5
    j .L800CABD4
     ori $v0, $zero, 0x1
.L800CAB4C:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    lbu $v1, 0x3B($a1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800CABD4
     addu $v0, $zero, $zero
    sb $zero, 0x3B($a1)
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
    sb $zero, 0x3A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sb $zero, 0x39($v1)
.L800CABD4:
    jr $ra
     nop
