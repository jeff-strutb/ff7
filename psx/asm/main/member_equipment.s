# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001FA28 SoundPlayInMenu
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

# @routine main 8001FA68 SoundPlayFirstChannel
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

# @routine main 8001FAAC SoundPlaySecondChannel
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

# @routine main 8001FAF0 EquipmentNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EquipmentNothing, "ax", @progbits
.globl EquipmentNothing
EquipmentNothing:
    jr $ra
     nop

# @routine main 8001FAF8 GetItemRestrictions
# WHAT IT DOES: Gives the bits that say where an item may be used and whether it may be sold.
# HOW: The number says which of the four tables holds the item.
# Entry: the item's number. Exit: the bits.
.section .text.GetItemRestrictions, "ax", @progbits
.globl GetItemRestrictions
GetItemRestrictions:
    slti $v0, $a0, 0x80
    beq $v0, $zero, .L8001FB24
     sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(item_restrictions)
    addiu $at, $at, %lo(item_restrictions)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FBA4
     nop
.L8001FB24:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L8001FB5C
     addiu $v1, $a0, -0x80
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800738CA)
    addiu $at, $at, %lo(D_800738CA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FBA4
     nop
.L8001FB5C:
    slti $v0, $a0, 0x120
    bne $v0, $zero, .L8001FB88
     addiu $v1, $a0, -0x100
    addiu $v0, $a0, -0x120
    sll $v0, $v0, 4
    lui $at, %hi(D_80071C32)
    addiu $at, $at, %lo(D_80071C32)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L8001FBA4
     nop
.L8001FB88:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071E64)
    addiu $at, $at, %lo(D_80071E64)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
.L8001FBA4:
    jr $ra
     nop

# @routine main 8001FBAC GetEquipmentStrength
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
    beq $a1, $v1, .L8001FC74
     addiu $sp, $sp, -0x8
    slti $v0, $a1, 0x2
    beq $v0, $zero, .L8001FC00
     nop
    beq $a1, $zero, .L8001FC1C
     sll $v0, $a3, 2
    j .L8001FCD0
     addu $v0, $a2, $zero
.L8001FC00:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L8001FCC8
     ori $v0, $zero, 0x3
    beq $a1, $v0, .L8001FCC8
     addu $v0, $a2, $zero
    j .L8001FCD0
     nop
.L8001FC1C:
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800738A4)
    addiu $at, $at, %lo(D_800738A4)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    j .L8001FCD0
     addu $v0, $a2, $zero
.L8001FC74:
    sll $v0, $a3, 2
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071E46)
    addiu $at, $at, %lo(D_80071E46)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    j .L8001FCD0
     addu $v0, $a2, $zero
.L8001FCC8:
    addu $a2, $zero, $zero
    addu $v0, $a2, $zero
.L8001FCD0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 8001FCDC AddMemberStat
# WHAT IT DOES: Adds to one of a member's six values what a piece of equipment gives.
# HOW: 0 strength, 1 vitality, 2 magic, 3 spirit, 4 dexterity, 5 luck. Any other kind is no value.
# Entry: the member, the kind, the amount. Exit: nothing.
.section .text.AddMemberStat, "ax", @progbits
.globl AddMemberStat
AddMemberStat:
    sltiu $v0, $a1, 0x6
    beq $v0, $zero, .L8001FE64
     sll $v0, $a1, 2
    lui $at, %hi(D_80010314)
    addiu $at, $at, %lo(D_80010314)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001FD04:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE64
     nop
.L8001FD40:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE64
     nop
.L8001FD7C:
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
    j .L8001FE64
     nop
.L8001FDB8:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE64
     nop
.L8001FDF4:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L8001FE64
     nop
.L8001FE30:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L8001FE64:
    jr $ra
     nop

# @table main 80010314 D_80010314
.section .rodata.D_80010314, "a", @progbits
.globl D_80010314
D_80010314:
    .word .L8001FD04
    .word .L8001FD40
    .word .L8001FD7C
    .word .L8001FDB8
    .word .L8001FDF4
    .word .L8001FE30

# @routine main 8001FE6C AddMemberElementGuard
# WHAT IT DOES: Notes the elements that a member absorbs, nullifies or halves through equipment.
# HOW: Sets the bits in one of three fields.
# Entry: the member, the effect (0 absorbs, 1 nullifies, 2 halves), the elements. Exit: nothing.
.section .text.AddMemberElementGuard, "ax", @progbits
.globl AddMemberElementGuard
AddMemberElementGuard:
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L8001FEDC
     slti $v0, $a1, 0x2
    beq $v0, $zero, .L8001FE90
     nop
    beq $a1, $zero, .L8001FEA4
     sll $v1, $a0, 4
    j .L8001FF48
     nop
.L8001FE90:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L8001FF18
     sll $v1, $a0, 4
    j .L8001FF48
     nop
.L8001FEA4:
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88E)
    addiu $at, $at, %lo(D_8009D88E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009D88E)
    addiu $at, $at, %lo(D_8009D88E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L8001FF48
     nop
.L8001FEDC:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88C)
    addiu $at, $at, %lo(D_8009D88C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009D88C)
    addiu $at, $at, %lo(D_8009D88C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L8001FF48
     nop
.L8001FF18:
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88A)
    addiu $at, $at, %lo(D_8009D88A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    or $v0, $v0, $a2
    lui $at, %hi(D_8009D88A)
    addiu $at, $at, %lo(D_8009D88A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L8001FF48:
    jr $ra
     nop

# @routine main 8001FF50 AddMemberAttackElements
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

# @routine main 8001FF8C AddMemberAttackStatus
# WHAT IT DOES: Notes the state that a member's weapon can cause.
# HOW: Sets the state's bit. A number above 64 means that there is none.
# Entry: the member, the state's number. Exit: nothing.
.section .text.AddMemberAttackStatus, "ax", @progbits
.globl AddMemberAttackStatus
AddMemberAttackStatus:
    slti $v0, $a1, 0x41
    beq $v0, $zero, .L8001FFCC
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8009D890)
    addiu $at, $at, %lo(D_8009D890)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sllv $v1, $v1, $a1
    or $a0, $a0, $v1
    lui $at, %hi(D_8009D890)
    addiu $at, $at, %lo(D_8009D890)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L8001FFCC:
    jr $ra
     nop

# @routine main 8001FFD4 AddMemberResistedStatus
# WHAT IT DOES: Notes a state that a member's armour keeps away.
# HOW: Sets the state's bit. A number above 64 means that there is none.
# Entry: the member, the state's number. Exit: nothing.
.section .text.AddMemberResistedStatus, "ax", @progbits
.globl AddMemberResistedStatus
AddMemberResistedStatus:
    slti $v0, $a1, 0x41
    beq $v0, $zero, .L80020014
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sllv $v1, $v1, $a1
    or $a0, $a0, $v1
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
.L80020014:
    jr $ra
     nop

# @routine main 8002001C AddMemberResistedStatuses
# WHAT IT DOES: Notes the states that a member's accessory keeps away.
# HOW: Sets all their bits at once.
# Entry: the member, the states. Exit: nothing.
.section .text.AddMemberResistedStatuses, "ax", @progbits
.globl AddMemberResistedStatuses
AddMemberResistedStatuses:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    or $v0, $v0, $a1
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    jr $ra
     nop

# @routine main 80020058 ComputeMemberStats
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
    beq $a0, $v0, .L800206BC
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
    lui $at, %hi(D_8009D88A)
    addiu $at, $at, %lo(D_8009D88A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009D88C)
    addiu $at, $at, %lo(D_8009D88C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009D88E)
    addiu $at, $at, %lo(D_8009D88E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8009D890)
    addiu $at, $at, %lo(D_8009D890)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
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
    beq $v0, $zero, .L800201C0
     addiu $t0, $a2, 0x20
.L8002016C:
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
    bne $a2, $t0, .L8002016C
     addiu $a3, $a3, 0x10
    j .L800201EC
     nop
.L800201C0:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800201C0
     addiu $a3, $a3, 0x10
.L800201EC:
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
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s0, $zero, $zero
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s1, $v0, $zero
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009C766)
    addiu $at, $at, %lo(D_8009C766)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $s5, %hi(D_8009DC68)
    addiu $s5, $s5, %lo(D_8009DC68)
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $s5, 0x4
    lui $at, %hi(D_8009C76A)
    addiu $at, $at, %lo(D_8009C76A)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s2, $s1, $v0
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    addu $a0, $s3, $zero
.L80020330:
    lbu $a2, 0x0($s2)
    addiu $s2, $s2, 0x1
    addu $v0, $s1, $s5
    addu $v0, $v0, $s0
    lbu $a1, 0x0($v0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L80020330
     addu $a0, $s3, $zero
    sll $s0, $s3, 4
    addu $s0, $s0, $s3
    sll $s0, $s0, 6
    lui $at, %hi(D_8009DC64)
    addiu $at, $at, %lo(D_8009DC64)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    jal AddMemberAttackElements
     addu $a0, $s3, $zero
    lui $at, %hi(D_8009DC59)
    addiu $at, $at, %lo(D_8009DC59)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal AddMemberAttackStatus
     addu $a0, $s3, $zero
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal GetArmorRecord
     addu $s0, $zero, $zero
    addu $s1, $v0, $zero
    addu $a0, $s3, $zero
.L800203C0:
    addu $v0, $s1, $s0
    lbu $a1, 0x18($v0)
    lbu $a2, 0x1C($v0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800203C0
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
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L80020478
     sll $v1, $s4, 5
    jal GetAccessoryRecord
     nop
    addu $s1, $v0, $zero
    addu $s0, $v0, $zero
    addiu $s2, $s1, 0x2
.L80020438:
    addu $a0, $s3, $zero
    lbu $a1, 0x0($s0)
    lbu $a2, 0x2($s0)
    jal AddMemberStat
     addiu $s0, $s0, 0x1
    slt $v0, $s0, $s2
    bne $v0, $zero, .L80020438
     nop
    lbu $a1, 0x4($s1)
    lhu $a2, 0x6($s1)
    jal AddMemberElementGuard
     addu $a0, $s3, $zero
    lw $a1, 0x8($s1)
    jal AddMemberResistedStatuses
     addu $a0, $s3, $zero
    sll $v1, $s4, 5
.L80020478:
    addu $v1, $v1, $s4
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C73A)
    addiu $at, $at, %lo(D_8009C73A)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009C740)
    addiu $at, $at, %lo(D_8009C740)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_8009C744)
    addiu $at, $at, %lo(D_8009C744)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $a1, $a1, $v0
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $a3, $v0, 6
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009C73E)
    addiu $at, $at, %lo(D_8009C73E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $t3, $a1, $a2
    addu $v0, $v0, $a0
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009C73B)
    addiu $at, $at, %lo(D_8009C73B)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8009C741)
    addiu $at, $at, %lo(D_8009C741)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    addu $t2, $v0, $a2
    addu $a0, $a0, $a1
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009C73D)
    addiu $at, $at, %lo(D_8009C73D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_8009C743)
    addiu $at, $at, %lo(D_8009C743)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    addu $t1, $a0, $a2
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009C73C)
    addiu $at, $at, %lo(D_8009C73C)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009C742)
    addiu $at, $at, %lo(D_8009C742)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $t0, $v0, $a2
    addu $a1, $a1, $a0
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $a3
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8009C73F)
    addiu $at, $at, %lo(D_8009C73F)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8009C745)
    addiu $at, $at, %lo(D_8009C745)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a2, $a1, $a2
    addu $a0, $a0, $v0
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $a3
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x139
    addiu $v0, $v0, 0x120
    bne $v0, $v1, .L80020610
     addu $a0, $a0, $a1
    addiu $t3, $t3, 0xF
    addiu $t2, $t2, 0xF
    addiu $t1, $t1, 0xF
    addiu $t0, $t0, 0xF
    addiu $a2, $a2, 0xF
    addiu $a0, $a0, 0xA
.L80020610:
    slti $v0, $t3, 0x100
    bne $v0, $zero, .L80020620
     slti $v0, $t2, 0x100
    ori $t3, $zero, 0xFF
.L80020620:
    bne $v0, $zero, .L8002062C
     slti $v0, $t1, 0x100
    ori $t2, $zero, 0xFF
.L8002062C:
    bne $v0, $zero, .L80020638
     slti $v0, $t0, 0x100
    ori $t1, $zero, 0xFF
.L80020638:
    bne $v0, $zero, .L80020644
     slti $v0, $a2, 0x100
    ori $t0, $zero, 0xFF
.L80020644:
    bne $v0, $zero, .L80020650
     slti $v0, $a0, 0x100
    ori $a2, $zero, 0xFF
.L80020650:
    bne $v0, $zero, .L8002065C
     nop
    ori $a0, $zero, 0xFF
.L8002065C:
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
    addu $at, $at, $a3
    sb $t3, 0x0($at)
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $a3
    sb $t2, 0x0($at)
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
    addu $at, $at, $a3
    sb $t1, 0x0($at)
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
    addu $at, $at, $a3
    sb $t0, 0x0($at)
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $a3
    sb $a2, 0x0($at)
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $a3
    sb $a0, 0x0($at)
.L800206BC:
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
