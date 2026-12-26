# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001F9EC SoundPlayInMenu
# WHAT IT DOES: Plays a sound effect of the menus.
# HOW: Gives the sound driver its command with the number for both sides.
# Entry: the sound's number. Exit: nothing.
.section .text.SoundPlayInMenu, "ax", @progbits
.globl SoundPlayInMenu
SoundPlayInMenu:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001FA2C SoundPlayFirstChannel
# WHAT IT DOES: Plays a sound effect on the first of the two channels kept for the counting after a battle.
# HOW: Command 40 with the place in the middle and the number.
# Entry: the sound's number. Exit: nothing.
.section .text.SoundPlayFirstChannel, "ax", @progbits
.globl SoundPlayFirstChannel
SoundPlayFirstChannel:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001FA70 SoundPlaySecondChannel
# WHAT IT DOES: Plays a sound effect on the second of the two channels.
# HOW: Command 41 with the place in the middle and the number.
# Entry: the sound's number. Exit: nothing.
.section .text.SoundPlaySecondChannel, "ax", @progbits
.globl SoundPlaySecondChannel
SoundPlaySecondChannel:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001FAB4 EquipmentNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EquipmentNothing, "ax", @progbits
.globl EquipmentNothing
EquipmentNothing:
    jr $ra
     nop

# @routine main 8001FABC GetItemRestrictions
# WHAT IT DOES: Gives the bits that say where an item may be used and whether it may be sold.
# HOW: The number says which of the four tables holds the item.
# Entry: the item's number. Exit: the bits.
.section .text.GetItemRestrictions, "ax", @progbits
.globl GetItemRestrictions
GetItemRestrictions:
    slti $v0, $a0, 0x80
    beq $v0, $zero, .L8001FAE8
     sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(item_restrictions)
    addiu $at, $at, %lo(item_restrictions)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FB68
     nop
.L8001FAE8:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L8001FB20
     addiu $v1, $a0, -0x80
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80073732)
    addiu $at, $at, %lo(D_80073732)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FB68
     nop
.L8001FB20:
    slti $v0, $a0, 0x120
    bne $v0, $zero, .L8001FB4C
     addiu $v1, $a0, -0x100
    addiu $v0, $a0, -0x120
    sll $v0, $v0, 4
    lui $at, %hi(D_80071A9A)
    addiu $at, $at, %lo(D_80071A9A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FB68
     nop
.L8001FB4C:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071CCC)
    addiu $at, $at, %lo(D_80071CCC)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
.L8001FB68:
    jr $ra
     nop

# @routine main 8001FB70 GetEquipmentStrength
# WHAT IT DOES: Gives the attack of a member's weapon or the defence of the armour.
# HOW: The number of the character's record goes through its table twice. Kinds 2 and 3 have no value; for
# any other kind the result was never set.
# Entry: the member, the kind of value. Exit: the value.
.section .text.GetEquipmentStrength, "ax", @progbits
.globl GetEquipmentStrength
GetEquipmentStrength:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    lui $a0, %hi(characterRecordNumbers)
    addiu $a0, $a0, %lo(characterRecordNumbers)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $a3, 0x0($at)
    beq $a1, $v1, .L8001FC38
     addiu $sp, $sp, -0x8
    slti $v0, $a1, 0x2
    beq $v0, $zero, .L8001FBC4
     nop
    beq $a1, $zero, .L8001FBE0
     sll $v0, $a3, 2
    j .L8001FC94
     addu $v0, $a2, $zero
.L8001FBC4:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L8001FC8C
     ori $v0, $zero, 0x3
    beq $a1, $v0, .L8001FC8C
     addu $v0, $a2, $zero
    j .L8001FC94
     nop
.L8001FBE0:
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8007370C)
    addiu $at, $at, %lo(D_8007370C)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    j .L8001FC94
     addu $v0, $a2, $zero
.L8001FC38:
    sll $v0, $a3, 2
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071CAE)
    addiu $at, $at, %lo(D_80071CAE)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    j .L8001FC94
     addu $v0, $a2, $zero
.L8001FC8C:
    addu $a2, $zero, $zero
    addu $v0, $a2, $zero
.L8001FC94:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 8001FCA0 AddMemberStat
# WHAT IT DOES: Adds to one of a member's six values what a piece of equipment gives.
# HOW: 0 strength, 1 vitality, 2 magic, 3 spirit, 4 dexterity, 5 luck. Any other kind is no value.
# Entry: the member, the kind, the amount. Exit: nothing.
.section .text.AddMemberStat, "ax", @progbits
.globl AddMemberStat
AddMemberStat:
    sltiu $v0, $a1, 0x6
    beq $v0, $zero, .L8001FE28
     sll $v0, $a1, 2
    lui $at, %hi(D_80010314)
    addiu $at, $at, %lo(D_80010314)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001FCC8:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE28
     nop
.L8001FD04:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE28
     nop
.L8001FD40:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE28
     nop
.L8001FD7C:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE28
     nop
.L8001FDB8:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE28
     nop
.L8001FDF4:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L8001FE28:
    jr $ra
     nop

# @table main 80010314 D_80010314
.section .rodata.D_80010314, "a", @progbits
.globl D_80010314
D_80010314:
    .word .L8001FCC8
    .word .L8001FD04
    .word .L8001FD40
    .word .L8001FD7C
    .word .L8001FDB8
    .word .L8001FDF4

# @routine main 8001FE30 AddMemberElementGuard
# WHAT IT DOES: Notes the elements that a member absorbs, nullifies or halves through equipment.
# HOW: Sets the bits in one of three fields.
# Entry: the member, the effect (0 absorbs, 1 nullifies, 2 halves), the elements. Exit: nothing.
.section .text.AddMemberElementGuard, "ax", @progbits
.globl AddMemberElementGuard
AddMemberElementGuard:
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L8001FEA0
     slti $v0, $a1, 0x2
    beq $v0, $zero, .L8001FE54
     nop
    beq $a1, $zero, .L8001FE68
     sll $v1, $a0, 4
    j .L8001FF0C
     nop
.L8001FE54:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L8001FEDC
     sll $v1, $a0, 4
    j .L8001FF0C
     nop
.L8001FE68:
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEDE)
    addiu $at, $at, %lo(D_8009CEDE)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009CEDE)
    addiu $at, $at, %lo(D_8009CEDE)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L8001FF0C
     nop
.L8001FEA0:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEDC)
    addiu $at, $at, %lo(D_8009CEDC)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009CEDC)
    addiu $at, $at, %lo(D_8009CEDC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L8001FF0C
     nop
.L8001FEDC:
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEDA)
    addiu $at, $at, %lo(D_8009CEDA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009CEDA)
    addiu $at, $at, %lo(D_8009CEDA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L8001FF0C:
    jr $ra
     nop

# @routine main 8001FF14 AddMemberAttackElements
# WHAT IT DOES: Notes the elements of a member's attack.
# HOW: Sets their bits.
# Entry: the member, the elements. Exit: nothing.
.section .text.AddMemberAttackElements, "ax", @progbits
.globl AddMemberAttackElements
AddMemberAttackElements:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(member_properties)
    addiu $at, $at, %lo(member_properties)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a1
    lui $at, %hi(member_properties)
    addiu $at, $at, %lo(member_properties)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jr $ra
     nop

# @routine main 8001FF50 AddMemberAttackStatus
# WHAT IT DOES: Notes the state that a member's weapon can cause.
# HOW: Sets the state's bit. A number above 64 means that there is none.
# Entry: the member, the state's number. Exit: nothing.
.section .text.AddMemberAttackStatus, "ax", @progbits
.globl AddMemberAttackStatus
AddMemberAttackStatus:
    slti $v0, $a1, 0x41
    beq $v0, $zero, .L8001FF90
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8009CEE0)
    addiu $at, $at, %lo(D_8009CEE0)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sllv $v1, $v1, $a1
    or $a0, $a0, $v1
    lui $at, %hi(D_8009CEE0)
    addiu $at, $at, %lo(D_8009CEE0)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L8001FF90:
    jr $ra
     nop

# @routine main 8001FF98 AddMemberResistedStatus
# WHAT IT DOES: Notes a state that a member's armour keeps away.
# HOW: Sets the state's bit. A number above 64 means that there is none.
# Entry: the member, the state's number. Exit: nothing.
.section .text.AddMemberResistedStatus, "ax", @progbits
.globl AddMemberResistedStatus
AddMemberResistedStatus:
    slti $v0, $a1, 0x41
    beq $v0, $zero, .L8001FFD8
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sllv $v1, $v1, $a1
    or $a0, $a0, $v1
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L8001FFD8:
    jr $ra
     nop

# @routine main 8001FFE0 AddMemberResistedStatuses
# WHAT IT DOES: Notes the states that a member's accessory keeps away.
# HOW: Sets all their bits at once.
# Entry: the member, the states. Exit: nothing.
.section .text.AddMemberResistedStatuses, "ax", @progbits
.globl AddMemberResistedStatuses
AddMemberResistedStatuses:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    or $v0, $v0, $a1
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    jr $ra
     nop

# @routine main 8002001C ComputeMemberStats
# WHAT IT DOES: Works out a member's values from the saved character and the equipment.
# HOW: Copies the weapon's record and the points, adds up what weapon, armour and accessory give, then the
# character's own values and those won with Sources. The Tetra Elemental gives 15 to each, and 10 to luck.
# No value goes above 255. An empty place is left alone.
# Entry: the member. Exit: the member's record is filled.
.section .text.ComputeMemberStats, "ax", @progbits
.globl ComputeMemberStats
ComputeMemberStats:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s3
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L80020680
     sll $a0, $a0, 2
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $v1, %hi(member_weapons)
    addiu $v1, $v1, %lo(member_weapons)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $a0
    lw $s4, 0x0($at)
    addu $a3, $v0, $v1
    lui $at, %hi(member_properties)
    addiu $at, $at, %lo(member_properties)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009CEDA)
    addiu $at, $at, %lo(D_8009CEDA)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009CEDC)
    addiu $at, $at, %lo(D_8009CEDC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009CEDE)
    addiu $at, $at, %lo(D_8009CEDE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009CEE0)
    addiu $at, $at, %lo(D_8009CEE0)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(weaponTable)
    addiu $a0, $a0, %lo(weaponTable)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a2, $v0, $a0
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L80020184
     addiu $t0, $a2, 0x20
.L80020130:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L80020130
     addiu $a3, $a3, 0x10
    j .L800201B0
     nop
.L80020184:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L80020184
     addiu $a3, $a3, 0x10
.L800201B0:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $a0, $s4, 5
    addu $a0, $a0, $s4
    sll $a0, $a0, 2
    sll $v0, $v0, 6
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s0, $zero, $zero
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s1, $v0, $zero
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009BDB6)
    addiu $at, $at, %lo(D_8009BDB6)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $s5, %hi(D_8009D2B8)
    addiu $s5, $s5, %lo(D_8009D2B8)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $s5, 0x4
    lui $at, %hi(D_8009BDBA)
    addiu $at, $at, %lo(D_8009BDBA)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s2, $s1, $v0
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    addu $a0, $s3, $zero
.L800202F4:
    lbu $a2, 0x0($s2)
    addiu $s2, $s2, 0x1
    addu $v0, $s1, $s5
    addu $v0, $v0, $s0
    lbu $a1, 0x0($v0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800202F4
     addu $a0, $s3, $zero
    sll $s0, $s3, 4
    addu $s0, $s0, $s3
    sll $s0, $s0, 6
    lui $at, %hi(D_8009D2B4)
    addiu $at, $at, %lo(D_8009D2B4)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    jal AddMemberAttackElements
     addu $a0, $s3, $zero
    lui $at, %hi(D_8009D2A9)
    addiu $at, $at, %lo(D_8009D2A9)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal AddMemberAttackStatus
     addu $a0, $s3, $zero
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal GetArmorRecord
     addu $s0, $zero, $zero
    addu $s1, $v0, $zero
    addu $a0, $s3, $zero
.L80020384:
    addu $v0, $s1, $s0
    lbu $a1, 0x18($v0)
    lbu $a2, 0x1C($v0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L80020384
     addu $a0, $s3, $zero
    lbu $a1, 0x1($s1)
    lhu $a2, 0x14($s1)
    jal AddMemberElementGuard
     addu $a0, $s3, $zero
    lbu $a1, 0x6($s1)
    jal AddMemberResistedStatus
     addu $a0, $s3, $zero
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA6)
    addiu $at, $at, %lo(D_8009BDA6)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L8002043C
     sll $v1, $s4, 5
    jal GetAccessoryRecord
     nop
    addu $s1, $v0, $zero
    addu $s0, $v0, $zero
    addiu $s2, $s1, 0x2
.L800203FC:
    addu $a0, $s3, $zero
    lbu $a1, 0x0($s0)
    lbu $a2, 0x2($s0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slt $v0, $s0, $s2
    bne $v0, $zero, .L800203FC
     nop
    lbu $a1, 0x4($s1)
    lhu $a2, 0x6($s1)
    jal AddMemberElementGuard
     addu $a0, $s3, $zero
    lw $a1, 0x8($s1)
    jal AddMemberResistedStatuses
     addu $a0, $s3, $zero
    sll $v1, $s4, 5
.L8002043C:
    addu $v1, $v1, $s4
    sll $v1, $v1, 2
    lui $at, %hi(D_8009BD8A)
    addiu $at, $at, %lo(D_8009BD8A)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009BD90)
    addiu $at, $at, %lo(D_8009BD90)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_8009BD94)
    addiu $at, $at, %lo(D_8009BD94)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $a1, $a1, $v0
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $a3, $v0, 6
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009BD8E)
    addiu $at, $at, %lo(D_8009BD8E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $t3, $a1, $a2
    addu $v0, $v0, $a0
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009BD8B)
    addiu $at, $at, %lo(D_8009BD8B)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8009BD91)
    addiu $at, $at, %lo(D_8009BD91)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    addu $t2, $v0, $a2
    addu $a0, $a0, $a1
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009BD8D)
    addiu $at, $at, %lo(D_8009BD8D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_8009BD93)
    addiu $at, $at, %lo(D_8009BD93)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    addu $t1, $a0, $a2
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009BD8C)
    addiu $at, $at, %lo(D_8009BD8C)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009BD92)
    addiu $at, $at, %lo(D_8009BD92)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $t0, $v0, $a2
    addu $a1, $a1, $a0
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009BD8F)
    addiu $at, $at, %lo(D_8009BD8F)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8009BD95)
    addiu $at, $at, %lo(D_8009BD95)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a2, $a1, $a2
    addu $a0, $a0, $v0
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $a3
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009BDA6)
    addiu $at, $at, %lo(D_8009BDA6)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x139
    addiu $v0, $v0, 0x120
    bne $v0, $v1, .L800205D4
     addu $a0, $a0, $a1
    addiu $t3, $t3, 0xF
    addiu $t2, $t2, 0xF
    addiu $t1, $t1, 0xF
    addiu $t0, $t0, 0xF
    addiu $a2, $a2, 0xF
    addiu $a0, $a0, 0xA
.L800205D4:
    slti $v0, $t3, 0x100
    bne $v0, $zero, .L800205E4
     slti $v0, $t2, 0x100
    ori $t3, $zero, 0xFF
.L800205E4:
    bne $v0, $zero, .L800205F0
     slti $v0, $t1, 0x100
    ori $t2, $zero, 0xFF
.L800205F0:
    bne $v0, $zero, .L800205FC
     slti $v0, $t0, 0x100
    ori $t1, $zero, 0xFF
.L800205FC:
    bne $v0, $zero, .L80020608
     slti $v0, $a2, 0x100
    ori $t0, $zero, 0xFF
.L80020608:
    bne $v0, $zero, .L80020614
     slti $v0, $a0, 0x100
    ori $a2, $zero, 0xFF
.L80020614:
    bne $v0, $zero, .L80020620
     nop
    ori $a0, $zero, 0xFF
.L80020620:
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $a3
    sb $t3, 0x0($at)
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $a3
    sb $t2, 0x0($at)
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $a3
    sb $t1, 0x0($at)
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $a3
    sb $t0, 0x0($at)
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $a3
    sb $a2, 0x0($at)
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $a3
    sb $a0, 0x0($at)
.L80020680:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
