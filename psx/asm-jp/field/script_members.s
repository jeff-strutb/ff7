# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CC2C0 RefreshPartyValues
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
.L800CC2E0:
    sra $s0, $v0, 16
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L800CC314
     addiu $v0, $s1, 0x1
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     addu $a0, $s0, $zero
    addiu $v0, $s1, 0x1
.L800CC314:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800CC2E0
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

# @routine field 800CC350 HealWholeParty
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
.L800CC37C:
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
    beq $v0, $s2, .L800CC3E4
     addiu $s0, $s0, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $v1, 0x0($v0)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800CC3E8
     slti $v0, $s0, 0x3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800CC3E4:
    slti $v0, $s0, 0x3
.L800CC3E8:
    bne $v0, $zero, .L800CC37C
     addu $a0, $s0, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800CC40C HealEverybodyOpcode
# WHAT IT DOES: Opcode 3E, mhmmx: heals all nine characters.
# HOW: Puts them into the party three at a time, heals it, then brings the old party back and heals that once more.
# Entry: nothing. Exit: goes on.
.section .text.HealEverybodyOpcode, "ax", @progbits
.globl HealEverybodyOpcode
HealEverybodyOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
.L800CC41C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    sb $v0, 0x0($a0)
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800CC41C
     addiu $a0, $a0, 0x1
    ori $v1, $zero, 0x2
    lui $v0, %hi(D_8009C22E)
    addiu $v0, $v0, %lo(D_8009C22E)
.L800CC44C:
    sb $v1, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800CC44C
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x5
.L800CC46C:
    lui $at, %hi(D_8009C229)
    addiu $at, $at, %lo(D_8009C229)
    addu $at, $at, $v0
    sb $v0, 0x0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800CC46C
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x8
.L800CC498:
    lui $at, %hi(D_8009C226)
    addiu $at, $at, %lo(D_8009C226)
    addu $at, $at, $v0
    sb $v0, 0x0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800CC498
     addiu $v0, $v0, -0x1
    jal HealWholeParty
     nop
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
.L800CC4C4:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800CC4C4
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

# @routine field 800CC530 HealPartyOpcode
# WHAT IT DOES: Opcode 3C, hmpmx: fills up the hit points and magic points of the party.
# HOW: Gives each more points than he can have. The opcodes 3D and 3F come here too.
# Entry: nothing. Exit: goes on.
.section .text.HealPartyOpcode, "ax", @progbits
.globl HealPartyOpcode
HealPartyOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    addu $a0, $s0, $zero
.L800CC548:
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800CC548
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

# @routine field 800CC5AC AddMpOpcode
# WHAT IT DOES: Opcode 45, mp+: gives magic points to a member of the party.
# HOW: The arguments are the place in the field's party and the points. Finds the same character in the menu's
#      party.
# Entry: nothing. Exit: goes on.
.section .text.AddMpOpcode, "ax", @progbits
.globl AddMpOpcode
AddMpOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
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
    beq $v1, $v0, .L800CC660
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800CC61C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800CC650
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal HealMemberMp
     sra $a1, $v0, 16
.L800CC650:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800CC61C
     nop
.L800CC660:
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

# @routine field 800CC6A0 TakeMpOpcode
# WHAT IT DOES: Opcode 47, mp-: takes magic points from a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.TakeMpOpcode, "ax", @progbits
.globl TakeMpOpcode
TakeMpOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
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
    beq $v1, $v0, .L800CC754
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800CC710:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800CC744
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal TakeMemberMp
     sra $a1, $v0, 16
.L800CC744:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800CC710
     nop
.L800CC754:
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

# @routine field 800CC794 AddHpOpcode
# WHAT IT DOES: Opcode 4D, hp+: gives hit points to a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.AddHpOpcode, "ax", @progbits
.globl AddHpOpcode
AddHpOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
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
    beq $v1, $v0, .L800CC848
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800CC804:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800CC838
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal HealMemberHp
     sra $a1, $v0, 16
.L800CC838:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800CC804
     nop
.L800CC848:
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

# @routine field 800CC888 TakeHpOpcode
# WHAT IT DOES: Opcode 4F, hp-: takes hit points from a member of the party.
# HOW: As AddMpOpcode.
# Entry: nothing. Exit: goes on.
.section .text.TakeHpOpcode, "ax", @progbits
.globl TakeHpOpcode
TakeHpOpcode:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshPartyValues
     sw $s0, 0x10($sp)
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
    beq $v1, $v0, .L800CC93C
     nop
    addu $s1, $v1, $zero
    addu $s0, $zero, $zero
.L800CC8F8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800CC92C
     ori $a0, $zero, 0x2
    jal ReadFieldArgumentWord
     ori $a1, $zero, 0x3
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    jal TakeMemberHp
     sra $a1, $v0, 16
.L800CC92C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800CC8F8
     nop
.L800CC93C:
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

# @routine field 800CC97C AddGilOpcode
# WHAT IT DOES: Opcode 39, gold+: gives money to the party.
# HOW: The amount comes in two halves, the low one first.
# Entry: nothing. Exit: goes on.
.section .text.AddGilOpcode, "ax", @progbits
.globl AddGilOpcode
AddGilOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800CC9EC TakeGilOpcode
# WHAT IT DOES: Opcode 3A, gold-: takes money from the party.
# HOW: The amount comes in two halves, the low one first.
# Entry: nothing. Exit: goes on.
.section .text.TakeGilOpcode, "ax", @progbits
.globl TakeGilOpcode
TakeGilOpcode:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    sw $ra, 0x14($sp)
    jal ReadFieldArgumentWord
     sw $s0, 0x10($sp)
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

# @routine field 800CCA5C GetGilOpcode
# WHAT IT DOES: Opcode 3B, chgld: puts the party's money into two variables.
# HOW: The low half goes into the first, the high half into the second.
# Entry: nothing. Exit: goes on.
.section .text.GetGilOpcode, "ax", @progbits
.globl GetGilOpcode
GetGilOpcode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal GetGil
     sw $s0, 0x10($sp)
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
