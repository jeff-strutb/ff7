# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CFC1C SwitchSolidOpcode
# WHAT IT DOES: Opcode C7, solid: says whether others can walk through the entity's model.
# HOW: 0 makes it solid. An entity without a model is ignored.
# Entry: nothing. Exit: goes on.
.section .text.SwitchSolidOpcode, "ax", @progbits
.globl SwitchSolidOpcode
SwitchSolidOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CFC44
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0D1C)
    addiu $a0, $a0, %lo(D_800A0D1C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CFC44:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800CFCA8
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
    sb $v1, 0x59($v0)
.L800CFCA8:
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

# @routine field 800CFCE4 SetFocusHeightOpcode
# WHAT IT DOES: Opcode 6A, vwoft: changes the height above a model that the view looks at.
# HOW: The arguments are the height, the number of steps and the way to go there; way 0 sets it at once.
# Entry: nothing. Exit: goes on.
.section .text.SetFocusHeightOpcode, "ax", @progbits
.globl SetFocusHeightOpcode
SetFocusHeightOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CFD10
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0D24)
    addiu $a0, $a0, %lo(D_800A0D24)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x6
.L800CFD10:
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
    lbu $v0, 0x6($v0)
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
    beq $v0, $zero, .L800CFDFC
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
    j .L800CFE54
     addu $a0, $a0, $s0
.L800CFDFC:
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
.L800CFE54:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x7
    sh $v1, 0x0($a0)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CFE78 GatherPartyOpcode
# WHAT IT DOES: Opcode 08, join: lets the party walk into its first member.
# HOW: Moves the second and the third one step on each time. The player is locked until both are done; then the first
#      member is solid again.
# Entry: nothing. Exit: goes on, or the turn is over while they walk.
.section .text.GatherPartyOpcode, "ax", @progbits
.globl GatherPartyOpcode
GatherPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CFEA4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0D2C)
    addiu $a0, $a0, %lo(D_800A0D2C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CFEA4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $a0, %hi(D_8009D392)
    lbu $a0, %lo(D_8009D392)($a0)
    lui $at, %hi(partyGatherEntity)
    sb $v0, %lo(partyGatherEntity)($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800CFF14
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
.L800CFF14:
    lui $a0, %hi(D_8009D393)
    lbu $a0, %lo(D_8009D393)($a0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800CFF78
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
    j .L800CFF7C
     addu $v1, $v0, $zero
.L800CFF78:
    ori $v1, $zero, 0x1
.L800CFF7C:
    sll $v0, $s0, 16
    beq $v0, $zero, .L800D0098
     sll $v0, $v1, 16
    beq $v0, $zero, .L800D0098
     addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $a1, 16
.L800CFF98:
    sra $a0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a2, .L800D0034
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
    bne $a0, $zero, .L800D0034
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800D0030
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
.L800D0030:
    addiu $v0, $a1, 0x1
.L800D0034:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800CFF98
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
    j .L800D016C
     sh $v1, 0x0($a1)
.L800D0098:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $a2, $zero, 0x1
    sb $a2, 0x32($v0)
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800D0168
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $v1, .L800D016C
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
.L800D0168:
    ori $v0, $zero, 0x1
.L800D016C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D0180 SpreadPartyOpcode
# WHAT IT DOES: Opcode 09, split: lets the party walk out of its first member.
# HOW: The second and the third have a place, a direction and share the number of frames. The rest is as in
#      GatherPartyOpcode.
# Entry: nothing. Exit: goes on, or the turn is over while they walk.
.section .text.SpreadPartyOpcode, "ax", @progbits
.globl SpreadPartyOpcode
SpreadPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D01B8
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_800A0D34)
    addiu $a0, $a0, %lo(D_800A0D34)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x8
.L800D01B8:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $s2, %hi(D_8009D392)
    lbu $s2, %lo(D_8009D392)($s2)
    lui $at, %hi(partyGatherEntity)
    sb $v0, %lo(partyGatherEntity)($at)
    ori $v0, $zero, 0xFF
    bne $s2, $v0, .L800D01E4
     ori $a0, $zero, 0x1
    j .L800D0268
     ori $s2, $zero, 0x1
.L800D01E4:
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
.L800D0268:
    lui $s3, %hi(D_8009D393)
    lbu $s3, %lo(D_8009D393)($s3)
    ori $v0, $zero, 0xFF
    bne $s3, $v0, .L800D0284
     ori $a0, $zero, 0x4
    j .L800D0308
     ori $v1, $zero, 0x1
.L800D0284:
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
.L800D0308:
    sll $v0, $s2, 16
    beq $v0, $zero, .L800D0424
     sll $v0, $v1, 16
    beq $v0, $zero, .L800D0424
     addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $a1, 16
.L800D0324:
    sra $a0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a2, .L800D03C0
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
    bne $a0, $zero, .L800D03C0
     addiu $v0, $a1, 0x1
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800D03BC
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
.L800D03BC:
    addiu $v0, $a1, 0x1
.L800D03C0:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800D0324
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
    j .L800D04F8
     sh $v1, 0x0($a1)
.L800D0424:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    ori $a2, $zero, 0x1
    sb $a2, 0x32($v0)
    lui $v0, %hi(fieldParty)
    lbu $v0, %lo(fieldParty)($v0)
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L800D04F4
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $v1, .L800D04F8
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
.L800D04F4:
    ori $v0, $zero, 0x1
.L800D04F8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800D0518 GatherPartyMember
# WHAT IT DOES: Moves one member of the party a step on his way to the first one.
# HOW: He turns to him, walks there, and is hidden and no longer solid when he has arrived.
# Entry: his entity, the time for the walk. Exit: 1 when he is done or cannot walk, else 0.
.section .text.GatherPartyMember, "ax", @progbits
.globl GatherPartyMember
GatherPartyMember:
    addiu $sp, $sp, -0x58
    sw $s1, 0x44($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x48($sp)
    addu $s2, $s1, $zero
    sw $s3, 0x4C($sp)
    addu $s3, $a1, $zero
    lui $a1, %hi(fieldParty)
    lbu $a1, %lo(fieldParty)($a1)
    ori $v0, $zero, 0xFF
    sw $ra, 0x50($sp)
    beq $a1, $v0, .L800D090C
     sw $s0, 0x40($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D05AC
     addu $a1, $s0, $zero
    lui $a0, %hi(D_800A0D3C)
    addiu $a0, $a0, %lo(D_800A0D3C)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D05AC
     sll $a1, $s1, 16
    lui $a0, %hi(D_800A0D48)
    addiu $a0, $a0, %lo(D_800A0D48)
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800D05AC:
    addu $s1, $s0, $zero
    ori $v1, $zero, 0xFF
    beq $s1, $v1, .L800D090C
     sll $v0, $s2, 16
    sra $s0, $v0, 16
    beq $s0, $v1, .L800D090C
     ori $v0, $zero, 0x1
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800D07AC
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800D05FC
     nop
    beq $v1, $zero, .L800D0618
     addiu $a0, $sp, 0x18
    j .L800D0918
     addu $v0, $zero, $zero
.L800D05FC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D0868
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800D0918
     ori $v0, $zero, 0x1
    j .L800D0918
     addu $v0, $zero, $zero
.L800D0618:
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
    j .L800D0918
     addu $v0, $zero, $zero
.L800D07AC:
    jal EndPartyWalk
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800D0914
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
    j .L800D0918
     ori $v0, $zero, 0x1
.L800D0868:
    jal EndPartyTurn
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800D0914
     addu $a0, $s0, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    sll $a3, $s3, 16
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
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D0914
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0D54)
    addiu $a0, $a0, %lo(D_800A0D54)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
    j .L800D0918
     addu $v0, $zero, $zero
.L800D090C:
    j .L800D0918
     ori $v0, $zero, 0x1
.L800D0914:
    addu $v0, $zero, $zero
.L800D0918:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine field 800D0938 SpreadPartyMember
# WHAT IT DOES: Moves one member of the party a step on his way out of the first one.
# HOW: He appears where the first one stands, walks to his place, becomes solid there and turns.
# Entry: his entity, the place, the direction to look in at the end, the time for the walk. Exit: 1 when he is done, else 0.
.section .text.SpreadPartyMember, "ax", @progbits
.globl SpreadPartyMember
SpreadPartyMember:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lw $s3, 0x40($sp)
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a3, $zero
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D0990
     sw $ra, 0x2C($sp)
    lui $a0, %hi(D_800A0D60)
    addiu $a0, $a0, %lo(D_800A0D60)
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800D0990:
    sll $v0, $s0, 16
    sra $s0, $v0, 16
    ori $v0, $zero, 0xFF
    bne $s0, $v0, .L800D09AC
     ori $a3, $zero, 0x1
    j .L800D0B28
     ori $v0, $zero, 0x1
.L800D09AC:
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $a3, .L800D0A38
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800D09E0
     nop
    beq $v1, $zero, .L800D09FC
     addu $a0, $s0, $zero
    j .L800D0B28
     addu $v0, $zero, $zero
.L800D09E0:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D0AFC
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800D0B28
     ori $v0, $zero, 0x1
    j .L800D0B28
     addu $v0, $zero, $zero
.L800D09FC:
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    sll $a2, $s2, 16
    sra $a2, $a2, 16
    sw $a3, 0x10($sp)
    sll $a3, $s3, 16
    jal StartPartyWalk
     sra $a3, $a3, 16
    ori $v0, $zero, 0x1
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800D0B28
     addu $v0, $zero, $zero
.L800D0A38:
    jal EndPartyWalk
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800D0B24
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
     andi $a2, $s4, 0xFF
    ori $v0, $zero, 0x2
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800D0B28
     addu $v0, $zero, $zero
.L800D0AFC:
    jal EndPartyTurn
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800D0B24
     ori $v0, $zero, 0x3
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800D0B28
     ori $v0, $zero, 0x1
.L800D0B24:
    addu $v0, $zero, $zero
.L800D0B28:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800D0B4C StartPartyWalk
# WHAT IT DOES: Sends a member of the party to a place, in a given time.
# HOW: Shows his model, which nobody can touch or speak to, and works the speed out from the distance and the time.
#      His usual speed is kept for later. Over a speed of 0x600 he runs.
# Entry: his entity, the place, the time in frames, and whether he starts where the first member stands. Exit: nothing.
.section .text.StartPartyWalk, "ax", @progbits
.globl StartPartyWalk
StartPartyWalk:
    addiu $sp, $sp, -0x60
    sw $s0, 0x38($sp)
    addu $s0, $a2, $zero
    lui $a2, %hi(fieldParty)
    lbu $a2, %lo(fieldParty)($a2)
    sw $s7, 0x54($sp)
    addu $s7, $a0, $zero
    sw $s4, 0x48($sp)
    addu $s4, $a1, $zero
    sw $s5, 0x4C($sp)
    addu $s5, $s0, $zero
    sw $s6, 0x50($sp)
    addu $s6, $a3, $zero
    sw $s2, 0x40($sp)
    lhu $s2, 0x70($sp)
    ori $v0, $zero, 0xFF
    sw $ra, 0x58($sp)
    sw $s3, 0x44($sp)
    beq $a2, $v0, .L800D11D0
     sw $s1, 0x3C($sp)
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a2
    lbu $s1, 0x0($at)
    nop
    beq $s1, $v0, .L800D11D0
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D0C14
     ori $s3, $zero, 0x1
    lui $a0, %hi(D_800A0D6C)
    addiu $a0, $a0, %lo(D_800A0D6C)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D0C14
     sll $a1, $s0, 16
    lui $a0, %hi(D_800A0D78)
    addiu $a0, $a0, %lo(D_800A0D78)
    sra $a1, $a1, 16
    jal ScriptTraceValue
     ori $a2, $zero, 0x4
.L800D0C14:
    sll $v0, $s7, 16
    sra $s0, $v0, 16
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
    sb $s3, 0x5C($v0)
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
    sb $s3, 0x59($v0)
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
    beq $s2, $zero, .L800D0DDC
     sb $s3, 0x5B($v0)
    addu $a2, $s1, $zero
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a2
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
    addu $at, $at, $a2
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
    addu $at, $at, $a2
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
    addu $at, $at, $a2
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
.L800D0DDC:
    sll $a3, $s4, 16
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
    sll $a1, $s5, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sb $zero, 0x37($v0)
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
    sll $v1, $a3, 12
    sw $v1, 0x78($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    sra $a1, $a1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v1, $a1, 12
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
    addu $v0, $v0, $a2
    lhu $v0, 0x70($v0)
    sll $v1, $v1, 1
    lui $at, %hi(walkSpeedKept)
    addiu $at, $at, %lo(walkSpeedKept)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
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
    addu $v0, $v0, $a2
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
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    addiu $a0, $sp, 0x10
    sw $a3, 0x20($sp)
    sw $a1, 0x24($sp)
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addiu $a1, $sp, 0x20
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x14($v0)
    addiu $a2, $sp, 0x30
    sra $v0, $v0, 12
    jal GetFieldDirection
     sw $v0, 0x28($sp)
    sll $v0, $s6, 16
    lw $a0, 0x30($sp)
    sra $v0, $v0, 16
    sll $a0, $a0, 8
    div $zero, $a0, $v0
    bne $v0, $zero, .L800D0FC4
     nop
    break 7
.L800D0FC4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800D0FDC
     lui $at, 0x8000
    bne $a0, $at, .L800D0FDC
     nop
    break 6
.L800D0FDC:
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
    bne $v0, $zero, .L800D105C
     ori $v0, $zero, 0x1
    lbu $v1, 0x5E($a0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D1148
     ori $v0, $zero, 0x2
    j .L800D1070
     sb $v0, 0x5E($a0)
.L800D105C:
    lbu $v1, 0x5E($a0)
    nop
    beq $v1, $v0, .L800D114C
     sll $v1, $s7, 16
    sb $s3, 0x5E($a0)
.L800D1070:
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
.L800D1148:
    sll $v1, $s7, 16
.L800D114C:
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
.L800D11D0:
    lw $ra, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine field 800D1200 EndPartyWalk
# WHAT IT DOES: Tells whether a member of the party has reached his place, and ends the walk.
# HOW: Frees his model and its animation and gives him his usual speed back.
# Entry: his entity. Exit: 1 when he is there, else 0.
.section .text.EndPartyWalk, "ax", @progbits
.globl EndPartyWalk
EndPartyWalk:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sw $s0, 0x10($sp)
    sra $s0, $a0, 16
    sw $ra, 0x14($sp)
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
    lh $v1, 0x6A($v0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D133C
     addu $v0, $zero, $zero
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1278
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0D84)
    addiu $a0, $a0, %lo(D_800A0D84)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800D1278:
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
    sb $zero, 0x5D($v0)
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
    sh $zero, 0x6A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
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
.L800D133C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D1350 StartPartyTurn
# WHAT IT DOES: Starts a smooth turn of an entity's model.
# HOW: It takes 16 steps and goes the shorter way round.
# Entry: the entity, the direction it begins at, the one it ends at. Exit: nothing.
.section .text.StartPartyTurn, "ax", @progbits
.globl StartPartyTurn
StartPartyTurn:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D1394
     sw $ra, 0x1C($sp)
    lui $a0, %hi(D_800A0D90)
    addiu $a0, $a0, %lo(D_800A0D90)
    andi $a1, $s2, 0xFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800D1394:
    sll $v0, $s0, 16
    sra $a1, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D1510
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    andi $v1, $s1, 0xFF
    addu $v0, $v0, $a0
    sh $v1, 0x3C($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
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
    addu $at, $at, $a1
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
    addu $at, $at, $a1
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
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    andi $v1, $s2, 0xFF
    sh $v1, 0x3E($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a1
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
    bgez $v0, .L800D14DC
     addu $a0, $v1, $zero
    nor $v0, $zero, $v1
    addiu $a0, $v0, 0x1
.L800D14DC:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800D1510
     sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D150C
     addiu $v0, $a1, -0x100
    addiu $v0, $a1, 0x100
.L800D150C:
    sh $v0, 0x3E($a2)
.L800D1510:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D152C EndPartyTurn
# WHAT IT DOES: Tells whether an entity's model has finished its turn, and ends the turn.
# HOW: An entity without a model is always done.
# Entry: the entity. Exit: 1 when it is done, else 0.
.section .text.EndPartyTurn, "ax", @progbits
.globl EndPartyTurn
EndPartyTurn:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sw $s0, 0x10($sp)
    sra $s0, $a0, 16
    sw $ra, 0x14($sp)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800D1564
     sll $v0, $v1, 5
    j .L800D1640
     ori $v0, $zero, 0x1
.L800D1564:
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $v1, 0x3B($v0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800D1640
     addu $v0, $zero, $zero
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D15B0
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0D9C)
    addiu $a0, $a0, %lo(D_800A0D9C)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800D15B0:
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
    sb $zero, 0x3B($v0)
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
    sb $zero, 0x3A($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sb $zero, 0x39($v1)
.L800D1640:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
