# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80025604 GetCloudLevel
# WHAT IT DOES: Gives the level of Cloud.
# HOW: Reads the first of the nine characters.
# Entry: nothing. Exit: the level.
.section .text.GetCloudLevel, "ax", @progbits
.globl GetCloudLevel
GetCloudLevel:
    lui $v0, %hi(D_8009BD89)
    lbu $v0, %lo(D_8009BD89)($v0)
    jr $ra
     nop

# @routine main 80025614 GetArmorSlots
# WHAT IT DOES: Gives the materia slots of a member's armour.
# HOW: The character's record holds the number of the armour. For an empty place nothing is returned on
# purpose; 255 is what is left in the register.
# Entry: the member. Exit: the eight slots.
.section .text.GetArmorSlots, "ax", @progbits
.globl GetArmorSlots
GetArmorSlots:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80025680
     nop
    sll $v0, $v1, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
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
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
    addu $v0, $v0, $v1
.L80025680:
    jr $ra
     nop

# @routine main 80025688 GetWeaponSlots
# WHAT IT DOES: Gives the materia slots of a member's weapon.
# HOW: As GetArmorSlots, with the weapon.
# Entry: the member. Exit: the eight slots.
.section .text.GetWeaponSlots, "ax", @progbits
.globl GetWeaponSlots
GetWeaponSlots:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800256FC
     nop
    sll $v0, $v1, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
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
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    addu $v0, $v0, $v1
.L800256FC:
    jr $ra
     nop

# @routine main 80025704 GetArmorRecord
# WHAT IT DOES: Gives the record of a piece of armour.
# HOW: Looks in the table.
# Entry: the number among the armour. Exit: the record.
.section .text.GetArmorRecord, "ax", @progbits
.globl GetArmorRecord
GetArmorRecord:
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(armorRecords)
    addiu $v0, $v0, %lo(armorRecords)
    jr $ra
     addu $v0, $v1, $v0

# @routine main 80025720 GetAccessoryRecord
# WHAT IT DOES: Gives the record of an accessory.
# HOW: Looks in the table.
# Entry: the number among the accessories. Exit: the record.
.section .text.GetAccessoryRecord, "ax", @progbits
.globl GetAccessoryRecord
GetAccessoryRecord:
    sll $a0, $a0, 4
    lui $v0, %hi(accessoryRecords)
    addiu $v0, $v0, %lo(accessoryRecords)
    jr $ra
     addu $v0, $a0, $v0

# @routine main 80025734 GetMemberBattleRecord
# WHAT IT DOES: Gives the values a member fights with.
# HOW: Finds the member's record. For an empty place nothing is returned on purpose; 255 is what is left
# in the register.
# Entry: the member. Exit: the record.
.section .text.GetMemberBattleRecord, "ax", @progbits
.globl GetMemberBattleRecord
GetMemberBattleRecord:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80025768
     nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    addu $v0, $v0, $v1
.L80025768:
    jr $ra
     nop

# @routine main 80025770 MemberNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.MemberNothing, "ax", @progbits
.globl MemberNothing
MemberNothing:
    jr $ra
     nop

# @routine main 80025778 GetCharacterName
# WHAT IT DOES: Gives the name of a character.
# HOW: Finds the character's record.
# Entry: the character's number. Exit: the name.
.section .text.GetCharacterName, "ax", @progbits
.globl GetCharacterName
GetCharacterName:
    sll $a0, $a0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    jr $ra
     addu $v0, $v0, $v1

# @routine main 800257AC TakeMemberHp
# WHAT IT DOES: Takes hit points from a member, down to 0.
# HOW: Changes the member's record and copies the result into the saved character.
# Entry: the member, the points. Exit: nothing.
.section .text.TakeMemberHp, "ax", @progbits
.globl TakeMemberHp
TakeMemberHp:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80025860
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a2, $v0, 6
    sll $v1, $v1, 2
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    subu $v0, $v0, $a1
    bgez $v0, .L80025818
     nop
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    j .L8002582C
     sll $v0, $v1, 5
.L80025818:
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
.L8002582C:
    addu $v0, $v0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80025860:
    jr $ra
     nop

# @routine main 80025868 HealMemberHp
# WHAT IT DOES: Gives hit points to a member, up to the most he can have.
# HOW: Changes the member's record and copies the result into the saved character.
# Entry: the member, the points. Exit: nothing.
.section .text.HealMemberHp, "ax", @progbits
.globl HealMemberHp
HealMemberHp:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80025928
     addiu $sp, $sp, -0x8
    sll $v1, $v1, 2
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a0, $v0, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a1, $v1, $zero
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80025900
     sll $v0, $a2, 5
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L80025900:
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80025928:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80025934 TakeMemberMp
# WHAT IT DOES: Takes magic points from a member, down to 0.
# HOW: As TakeMemberHp.
# Entry: the member, the points. Exit: nothing.
.section .text.TakeMemberMp, "ax", @progbits
.globl TakeMemberMp
TakeMemberMp:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800259E8
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a2, $v0, 6
    sll $v1, $v1, 2
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    subu $v0, $v0, $a1
    bgez $v0, .L800259A0
     nop
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    j .L800259B4
     sll $v0, $v1, 5
.L800259A0:
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
.L800259B4:
    addu $v0, $v0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800259E8:
    jr $ra
     nop

# @routine main 800259F0 HealMemberMp
# WHAT IT DOES: Gives magic points to a member, up to the most he can have.
# HOW: As HealMemberHp.
# Entry: the member, the points. Exit: nothing.
.section .text.HealMemberMp, "ax", @progbits
.globl HealMemberMp
HealMemberMp:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80025AB0
     addiu $sp, $sp, -0x8
    sll $v1, $v1, 2
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a0, $v0, 6
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a1, $v1, $zero
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80025A88
     sll $v0, $a2, 5
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L80025A88:
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80025AB0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80025ABC TakeGil
# WHAT IT DOES: Takes gil from the party, as much as there is.
# HOW: Compares without a sign.
# Entry: the amount. Exit: what was taken.
.section .text.TakeGil, "ax", @progbits
.globl TakeGil
TakeGil:
    lui $a1, %hi(party_gil)
    addiu $a1, $a1, %lo(party_gil)
    lw $v1, 0x0($a1)
    nop
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L80025AE4
     subu $v0, $v1, $a0
    sw $v0, 0x0($a1)
    j .L80025AEC
     addu $v0, $a0, $zero
.L80025AE4:
    sw $zero, 0x0($a1)
    addu $v0, $v1, $zero
.L80025AEC:
    jr $ra
     nop

# @routine main 80025AF4 AddGil
# WHAT IT DOES: Gives gil to the party.
# HOW: When the sum does not fit the word it stays at the highest value.
# Entry: the amount. Exit: nothing.
.section .text.AddGil, "ax", @progbits
.globl AddGil
AddGil:
    lui $a1, %hi(party_gil)
    addiu $a1, $a1, %lo(party_gil)
    lw $v0, 0x0($a1)
    nop
    addu $v1, $v0, $a0
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L80025B1C
     addiu $v0, $zero, -0x1
    j .L80025B20
     sw $v0, 0x0($a1)
.L80025B1C:
    sw $v1, 0x0($a1)
.L80025B20:
    jr $ra
     nop

# @routine main 80025B28 GetGil
# WHAT IT DOES: Gives the party's gil.
# HOW: Reads the saved game.
# Entry: nothing. Exit: the gil.
.section .text.GetGil, "ax", @progbits
.globl GetGil
GetGil:
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    jr $ra
     nop
