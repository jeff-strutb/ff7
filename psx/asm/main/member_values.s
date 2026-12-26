# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80025658 GetCloudLevel
# WHAT IT DOES: Gives the level of Cloud.
# HOW: Reads the first of the nine characters.
# Entry: nothing. Exit: the level.
.section .text.GetCloudLevel, "ax", @progbits
.globl GetCloudLevel
GetCloudLevel:
    lui $v0, %hi(D_8009C739)
    lbu $v0, %lo(D_8009C739)($v0)
    jr $ra
     nop

# @routine main 80025668 GetArmorSlots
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
    beq $v1, $v0, .L800256D4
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
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80071E4D)
    addiu $v1, $v1, %lo(D_80071E4D)
    addu $v0, $v0, $v1
.L800256D4:
    jr $ra
     nop

# @routine main 800256DC GetWeaponSlots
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
    beq $v1, $v0, .L80025750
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
    lui $v1, %hi(D_800738BC)
    addiu $v1, $v1, %lo(D_800738BC)
    addu $v0, $v0, $v1
.L80025750:
    jr $ra
     nop

# @routine main 80025758 GetArmorRecord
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

# @routine main 80025774 GetAccessoryRecord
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

# @routine main 80025788 GetMemberBattleRecord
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
    beq $v1, $v0, .L800257BC
     nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    addu $v0, $v0, $v1
.L800257BC:
    jr $ra
     nop

# @routine main 800257C4 MemberNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.MemberNothing, "ax", @progbits
.globl MemberNothing
MemberNothing:
    jr $ra
     nop

# @routine main 800257CC GetCharacterName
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
    lui $v1, %hi(D_8009C748)
    addiu $v1, $v1, %lo(D_8009C748)
    jr $ra
     addu $v0, $v0, $v1

# @routine main 80025800 TakeMemberHp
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
    beq $v1, $v0, .L800258B4
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a2, $v0, 6
    sll $v1, $v1, 2
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    subu $v0, $v0, $a1
    bgez $v0, .L8002586C
     nop
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    j .L80025880
     sll $v0, $v1, 5
.L8002586C:
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
.L80025880:
    addu $v0, $v0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800258B4:
    jr $ra
     nop

# @routine main 800258BC HealMemberHp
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
    beq $v1, $v0, .L8002597C
     addiu $sp, $sp, -0x8
    sll $v1, $v1, 2
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a0, $v0, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a1, $v1, $zero
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80025954
     sll $v0, $a2, 5
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L80025954:
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L8002597C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80025988 TakeMemberMp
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
    beq $v1, $v0, .L80025A3C
     sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a2, $v0, 6
    sll $v1, $v1, 2
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    subu $v0, $v0, $a1
    bgez $v0, .L800259F4
     nop
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    j .L80025A08
     sll $v0, $v1, 5
.L800259F4:
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
.L80025A08:
    addu $v0, $v0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80025A3C:
    jr $ra
     nop

# @routine main 80025A44 HealMemberMp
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
    beq $v1, $v0, .L80025B04
     addiu $sp, $sp, -0x8
    sll $v1, $v1, 2
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $a0, $v0, 6
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $v0, $v0, $a1
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $a1, $v1, $zero
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80025ADC
     sll $v0, $a2, 5
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
.L80025ADC:
    addu $v0, $v0, $a2
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80025B04:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80025B10 TakeGil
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
    bne $v0, $zero, .L80025B38
     subu $v0, $v1, $a0
    sw $v0, 0x0($a1)
    j .L80025B40
     addu $v0, $a0, $zero
.L80025B38:
    sw $zero, 0x0($a1)
    addu $v0, $v1, $zero
.L80025B40:
    jr $ra
     nop

# @routine main 80025B48 AddGil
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
    beq $v0, $zero, .L80025B70
     addiu $v0, $zero, -0x1
    j .L80025B74
     sw $v0, 0x0($a1)
.L80025B70:
    sw $v1, 0x0($a1)
.L80025B74:
    jr $ra
     nop

# @routine main 80025B7C GetGil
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
