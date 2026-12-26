# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D33FC RefreshPartyValues
# WHAT IT DOES: Works out the values of all members of the party from their level, equipment and materia.
# HOW: Goes through the places that are not empty, then adds up what counts for the whole party.
# Entry: nothing. Exit: nothing.
.section .text.RefreshPartyValues, "ax", @progbits
.globl RefreshPartyValues
RefreshPartyValues:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0xFF
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    sll $v0, $s1, 16
.L800D341C:
    sra $s0, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L800D3450
     addiu $v0, $s1, 0x1
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     addu $a0, $s0, $zero
    addiu $v0, $s1, 0x1
.L800D3450:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800D341C
     sll $v0, $s1, 16
    jal UpdatePartyWideBonuses
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D348C HealWholeParty
# WHAT IT DOES: Heals the whole party: hit points, magic points, sadness and fury.
# HOW: Gives each more points than he can have. The status is in the saved record of the character.
# Entry: nothing. Exit: nothing.
.section .text.HealWholeParty, "ax", @progbits
.globl HealWholeParty
HealWholeParty:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
    lui $s1, %hi(characterRecordNumbers)
    addiu $s1, $s1, %lo(characterRecordNumbers)
    addu $a0, $s0, $zero
.L800D34B8:
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L800D3520
     addiu $s0, $s0, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $v1, 0x0($v0)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800D3524
     slti $v0, $s0, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800D3520:
    slti $v0, $s0, 0x3
.L800D3524:
    bne $v0, $zero, .L800D34B8
     addu $a0, $s0, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D3548 HealEverybodyOpcode
# WHAT IT DOES: Opcode 3E, mhmmx: heals all nine characters.
# HOW: Puts them into the party three at a time, heals it, then brings the old party back and heals that once more.
# Entry: nothing. Exit: goes on.
.section .text.HealEverybodyOpcode, "ax", @progbits
.globl HealEverybodyOpcode
HealEverybodyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3570
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A0F60)
    addiu $a0, $a0, %lo(D_800A0F60)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800D3570:
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
.L800D3578:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    sb $v0, 0x0($a0)
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800D3578
     addiu $a0, $a0, 0x1
    ori $v1, $zero, 0x2
    lui $v0, %hi(D_8009CBDE)
    addiu $v0, $v0, %lo(D_8009CBDE)
.L800D35A8:
    sb $v1, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800D35A8
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x5
.L800D35C8:
    lui $at, %hi(D_8009CBD9)
    addiu $at, $at, %lo(D_8009CBD9)
    addu $at, $at, $v0
    sb $v0, 0x0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800D35C8
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x8
.L800D35F4:
    lui $at, %hi(D_8009CBD6)
    addiu $at, $at, %lo(D_8009CBD6)
    addu $at, $at, $v0
    sb $v0, 0x0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800D35F4
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
.L800D3620:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800D3620
     addiu $a0, $a0, 0x1
    jal HealWholeParty
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D368C HealPartyOpcode
# WHAT IT DOES: Opcode 3C, hmpmx: fills up the hit points and magic points of the party.
# HOW: Gives each more points than he can have. The opcodes 3D and 3F come here too.
# Entry: nothing. Exit: goes on.
.section .text.HealPartyOpcode, "ax", @progbits
.globl HealPartyOpcode
HealPartyOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D36B8
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F68)
    addiu $a0, $a0, %lo(D_800A0F68)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800D36B8:
    jal RefreshPartyValues
     addu $s0, $zero, $zero
    addu $a0, $s0, $zero
.L800D36C4:
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800D36C4
     addu $a0, $s0, $zero
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    addu $v0, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D3728 AddMpOpcode
# WHAT IT DOES: Opcode 45, mp+: gives magic points to a member of the party.
# HOW: The arguments are the place in the field's party and the points. Finds the same character in the menu's
#      party.
# Entry: nothing. Exit: goes on.
.section .text.AddMpOpcode, "ax", @progbits
.globl AddMpOpcode
AddMpOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3758
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F70)
    addiu $a0, $a0, %lo(D_800A0F70)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D3758:
    jal RefreshPartyValues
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
    nop
    addu $v0, $v0, $v1
    lbu $s1, 0x2($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D3800
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800D37BC:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800D37F0
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal HealMemberMp
     sra $a1, $v0, 16
.L800D37F0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800D37BC
     nop
.L800D3800:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D3840 TakeMpOpcode
# WHAT IT DOES: Opcode 47, mp-: takes magic points from a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.TakeMpOpcode, "ax", @progbits
.globl TakeMpOpcode
TakeMpOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3870
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F74)
    addiu $a0, $a0, %lo(D_800A0F74)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D3870:
    jal RefreshPartyValues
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
    nop
    addu $v0, $v0, $v1
    lbu $s1, 0x2($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D3918
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800D38D4:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800D3908
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal TakeMemberMp
     sra $a1, $v0, 16
.L800D3908:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800D38D4
     nop
.L800D3918:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D3958 AddHpOpcode
# WHAT IT DOES: Opcode 4D, hp+: gives hit points to a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.AddHpOpcode, "ax", @progbits
.globl AddHpOpcode
AddHpOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3988
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F78)
    addiu $a0, $a0, %lo(D_800A0F78)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D3988:
    jal RefreshPartyValues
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
    nop
    addu $v0, $v0, $v1
    lbu $s1, 0x2($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D3A30
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800D39EC:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800D3A20
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal HealMemberHp
     sra $a1, $v0, 16
.L800D3A20:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800D39EC
     nop
.L800D3A30:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D3A70 TakeHpOpcode
# WHAT IT DOES: Opcode 4F, hp-: takes hit points from a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.TakeHpOpcode, "ax", @progbits
.globl TakeHpOpcode
TakeHpOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3AA0
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F7C)
    addiu $a0, $a0, %lo(D_800A0F7C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x4
.L800D3AA0:
    jal RefreshPartyValues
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
    nop
    addu $v0, $v0, $v1
    lbu $s1, 0x2($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D3B48
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800D3B04:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800D3B38
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal TakeMemberHp
     sra $a1, $v0, 16
.L800D3B38:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800D3B04
     nop
.L800D3B48:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x5
    sh $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D3B88 AddGilOpcode
# WHAT IT DOES: Opcode 39, gold+: gives money to the party.
# HOW: The amount comes in two halves, the low one first.
# Entry: nothing. Exit: goes on.
.section .text.AddGilOpcode, "ax", @progbits
.globl AddGilOpcode
AddGilOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3BB4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F80)
    addiu $a0, $a0, %lo(D_800A0F80)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800D3BB4:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFFFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x4
    sll $v0, $v0, 16
    jal AddGil
     or $a0, $s0, $v0
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D3C18 TakeGilOpcode
# WHAT IT DOES: Opcode 3A, gold-: takes money from the party.
# HOW: The amount comes in two halves, the low one first.
# Entry: nothing. Exit: goes on.
.section .text.TakeGilOpcode, "ax", @progbits
.globl TakeGilOpcode
TakeGilOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3C44
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F88)
    addiu $a0, $a0, %lo(D_800A0F88)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x5
.L800D3C44:
    ori $a0, $zero, 0x1
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x2
    andi $s0, $v0, 0xFFFF
    ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x4
    sll $v0, $v0, 16
    jal TakeGil
     or $a0, $s0, $v0
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x6
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800D3CA8 GetGilOpcode
# WHAT IT DOES: Opcode 3B, chgld: puts the party's money into two variables.
# HOW: The low half goes into the first, the high half into the second.
# Entry: nothing. Exit: goes on.
.section .text.GetGilOpcode, "ax", @progbits
.globl GetGilOpcode
GetGilOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D3CD4
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800A0F90)
    addiu $a0, $a0, %lo(D_800A0F90)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x3
.L800D3CD4:
    jal GetGil
     nop
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    addu $s0, $v0, $zero
    sll $a2, $s0, 16
    jal WriteFieldVariableWord
     sra $a2, $a2, 16
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x3
    jal WriteFieldVariableWord
     sra $a2, $s0, 16
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x4
    sh $v1, 0x0($a0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
