# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80014C70 TextSectionsClear
# WHAT IT DOES: Empties the memory for texts.
# HOW: No section and no byte is in use.
# Entry: nothing. Exit: text_section_count and text_memory_used are 0.
.section .text.TextSectionsClear, "ax", @progbits
.globl TextSectionsClear
TextSectionsClear:
    sw $zero, %gp_rel(text_section_count)($gp)
    sw $zero, %gp_rel(text_memory_used)($gp)
    jr $ra
     nop

# @routine main 80014C80 ReserveKernelText
# WHAT IT DOES: Takes memory for the next section of texts.
# HOW: Notes where the section begins and moves the end of what is in use.
# Entry: the section's size. Exit: where it goes.
.section .text.ReserveKernelText, "ax", @progbits
.globl ReserveKernelText
ReserveKernelText:
    lw $v0, %gp_rel(text_section_count)($gp)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(text_section_count)($gp)
    lw $v1, %gp_rel(text_memory_used)($gp)
    sll $v0, $v0, 1
    addu $a0, $v1, $a0
    lui $at, %hi(text_sections)
    addu $at, $at, $v0
    sh $v1, %lo(text_sections)($at)
    lui $v0, %hi(text_memory)
    addiu $v0, $v0, %lo(text_memory)
    sw $a0, %gp_rel(text_memory_used)($gp)
    jr $ra
     addu $v0, $v1, $v0

# @routine main 80014CBC GetActionTargetInfoKind
# WHAT IT DOES: Finds the look that belongs to an attack or an item.
# HOW: Magic, summons and enemy skills are parts of one table of attacks that begin at different
#      places. Items have a table of their own. Weapons and what comes after them have no look.
# Entry: the kind, 0 to 4, and the number within it. Exit: the look, or -1.
.section .text.GetActionTargetInfoKind, "ax", @progbits
.globl GetActionTargetInfoKind
GetActionTargetInfoKind:
    ori $v1, $zero, 0xFF
    bltz $a0, .L80014D38
     addiu $a2, $zero, -0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L80014CE8
     sll $v0, $a0, 2
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L80014D1C
     slti $v0, $a1, 0x80
    j .L80014D40
     andi $v1, $v1, 0xFF
.L80014CE8:
    lui $at, %hi(attack_kind_starts)
    addu $at, $at, $v0
    lw $v1, %lo(attack_kind_starts)($at)
    nop
    addu $v1, $v1, $a1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800708D4)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800708D4)($at)
    j .L80014D40
     andi $v1, $v1, 0xFF
.L80014D1C:
    beq $v0, $zero, .L80014D38
     sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800722DC)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800722DC)($at)
.L80014D38:
    nop
    andi $v1, $v1, 0xFF
.L80014D40:
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80014D50
     nop
    addu $a2, $v1, $zero
.L80014D50:
    jr $ra
     addu $v0, $a2, $zero

# @routine main 80014D58 AppendGameText
# WHAT IT DOES: Copies a text without its end.
# HOW: Copies up to the end mark, or until the limit is used up.
# Entry: where to, where from, the most letters; -1 for no limit. Exit: the place after the
#        last letter.
.section .text.AppendGameText, "ax", @progbits
.globl AppendGameText
AppendGameText:
    lbu $a3, 0x0($a1)
    ori $v0, $zero, 0xFF
    andi $v1, $a3, 0xFF
    beq $v1, $v0, .L80014D94
     nop
    addiu $v1, $zero, -0x1
.L80014D70:
    sb $a3, 0x0($a0)
    addiu $a1, $a1, 0x1
    addiu $a2, $a2, -0x1
    beq $a2, $v1, .L80014D94
     addiu $a0, $a0, 0x1
    lbu $a3, 0x0($a1)
    nop
    bne $a3, $v0, .L80014D70
     nop
.L80014D94:
    jr $ra
     addu $v0, $a0, $zero

# @routine main 80014D9C FindKernelText
# WHAT IT DOES: Finds a packed text.
# HOW: A section begins with a table of offsets, one for each text.
# Entry: the section, the text's number, what to add to the section. Exit: the text.
.section .text.FindKernelText, "ax", @progbits
.globl FindKernelText
FindKernelText:
    addu $a0, $a0, $a2
    sll $a0, $a0, 1
    lui $v0, %hi(text_memory)
    addiu $v0, $v0, %lo(text_memory)
    lui $at, %hi(text_sections)
    addu $at, $at, $a0
    lhu $v1, %lo(text_sections)($at)
    sll $a1, $a1, 1
    addu $v1, $v1, $v0
    addu $a1, $a1, $v1
    lhu $v0, 0x0($a1)
    jr $ra
     addu $v0, $v1, $v0

# @routine main 80014DD0 AppendKernelText
# WHAT IT DOES: Puts a text of a section into another text.
# HOW: Finds it and copies it as a whole.
# Entry: the section, the text's number, where to. Exit: the place after it.
.section .text.AppendKernelText, "ax", @progbits
.globl AppendKernelText
AppendKernelText:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x14($sp)
    jal FindKernelText
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    jal AppendGameText
     addiu $a2, $zero, -0x1
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014E0C AppendCharacterName
# WHAT IT DOES: Puts a character's name into a text.
# HOW: Looks for the character in the saved game. One who is not there has no name.
# Entry: the character, where to. Exit: the place after the name.
.section .text.AppendCharacterName, "ax", @progbits
.globl AppendCharacterName
AppendCharacterName:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a3, $a0, $zero
    addu $a0, $a1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8009C748)
    addiu $a1, $a1, %lo(D_8009C748)
    addu $v1, $zero, $zero
.L80014E2C:
    lui $at, %hi(character_records)
    addu $at, $at, $v1
    lbu $v0, %lo(character_records)($at)
    nop
    bne $v0, $a3, .L80014E54
     addiu $a2, $a2, 0x1
    jal AppendGameText
     ori $a2, $zero, 0xC
    j .L80014E64
     addu $a0, $v0, $zero
.L80014E54:
    addiu $a1, $a1, 0x84
    slti $v0, $a2, 0x9
    bne $v0, $zero, .L80014E2C
     addiu $v1, $v1, 0x84
.L80014E64:
    lw $ra, 0x10($sp)
    addu $v0, $a0, $zero
    jr $ra
     addiu $sp, $sp, 0x18

# @routine main 80014E74 ExpandTextValues
# WHAT IT DOES: Copies a text and puts in the names, numbers and other texts it calls for.
# HOW: A byte from 234 to 241 says what is wanted and the two after it say which: a character, the
#      name of an item, a number, one who fights, a text of section 9, an enemy's letter, a text of
#      section 16, or a text of any section. Repeats are copied as they stand.
# Entry: where to, the text. Exit: where to.
.section .text.ExpandTextValues, "ax", @progbits
.globl ExpandTextValues
ExpandTextValues:
    addiu $sp, $sp, -0x68
    sw $s4, 0x60($sp)
    addu $s4, $a0, $zero
    sw $s0, 0x50($sp)
    addu $s0, $s4, $zero
    sw $s3, 0x5C($sp)
    addiu $s3, $sp, 0x10
    sw $s1, 0x54($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x64($sp)
    sw $s2, 0x58($sp)
.L80014EA0:
    lbu $s2, 0x0($s1)
    nop
    addiu $v0, $s2, 0x16
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L8001508C
     addiu $s1, $s1, 0x1
    lbu $v0, 0x0($s1)
    addiu $s1, $s1, 0x1
    lbu $v1, 0x0($s1)
    addiu $a0, $s2, -0xEA
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sltiu $v0, $a0, 0x8
    beq $v0, $zero, .L800150B0
     addiu $s1, $s1, 0x1
    sll $v0, $a0, 2
    lui $at, %hi(D_80010138)
    addu $at, $at, $v0
    lw $v0, %lo(D_80010138)($at)
    nop
    jr $v0
     nop
.L80014EFC:
    j .L80014FD4
     andi $a0, $v1, 0xFFFF
.L80014F04:
    ori $a0, $zero, 0x4
    andi $a1, $v1, 0xFFFF
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    j .L80015028
     addiu $a2, $zero, -0x1
.L80014F24:
    addu $a1, $zero, $zero
    lui $a3, 0xCCCC
    ori $a3, $a3, 0xCCCD
    addu $a2, $s3, $zero
.L80014F34:
    andi $v1, $v1, 0xFFFF
    multu $v1, $a3
    addiu $a1, $a1, 0x1
    mfhi $t0
    srl $a0, $t0, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    andi $v1, $v1, 0xFFFF
    sw $v1, 0x0($a2)
    addu $v1, $a0, $zero
    andi $v0, $v1, 0xFFFF
    beq $v0, $zero, .L80014F7C
     addiu $a2, $a2, 0x4
    sltiu $v0, $a1, 0x10
    bne $v0, $zero, .L80014F34
     nop
.L80014F7C:
    blez $a1, .L800150B4
     andi $v1, $s2, 0xFF
    sll $v0, $a1, 2
    addu $a0, $v0, $s3
.L80014F8C:
    lw $v0, -0x4($a0)
    addiu $a0, $a0, -0x4
    lui $v1, %hi(digitZeroChar)
    lw $v1, %lo(digitZeroChar)($v1)
    addiu $a1, $a1, -0x1
    addu $v0, $v0, $v1
    sb $v0, 0x0($s0)
    bgtz $a1, .L80014F8C
     addiu $s0, $s0, 0x1
    j .L800150B4
     andi $v1, $s2, 0xFF
.L80014FB8:
    andi $v1, $v1, 0xFFFF
    sltiu $v0, $v1, 0x3
    beq $v0, $zero, .L80014FE4
     sll $v0, $v1, 4
    lui $at, %hi(shown_actors)
    addu $at, $at, $v0
    lb $a0, %lo(shown_actors)($at)
.L80014FD4:
    jal AppendCharacterName
     addu $a1, $s0, $zero
    j .L800150B0
     addu $s0, $v0, $zero
.L80014FE4:
    sltiu $v0, $v1, 0x4
    bne $v0, $zero, .L800150B0
     addu $a0, $s0, $zero
    addiu $v0, $v1, -0x4
    sll $v0, $v0, 4
    lui $at, %hi(formationEnemies)
    addu $at, $at, $v0
    lh $v0, %lo(formationEnemies)($at)
    ori $a2, $zero, 0x20
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    lui $v0, %hi(sceneEnemies)
    addiu $v0, $v0, %lo(sceneEnemies)
    addu $a1, $a1, $v0
.L80015028:
    jal AppendGameText
     nop
    j .L800150B0
     addu $s0, $v0, $zero
.L80015038:
    ori $a0, $zero, 0x9
    j .L8001507C
     andi $a1, $v1, 0xFFFF
.L80015044:
    andi $v0, $v1, 0xFFFF
    sltiu $v0, $v0, 0x1A
    beq $v0, $zero, .L800150B0
     nop
    lui $v0, %hi(battleLetterACode)
    lw $v0, %lo(battleLetterACode)($v0)
    j .L800150A8
     addu $v0, $v1, $v0
.L80015064:
    ori $a0, $zero, 0x10
    j .L8001507C
     andi $a1, $v1, 0xFFFF
.L80015070:
    andi $a0, $v1, 0xFFFF
    srl $a0, $a0, 8
    andi $a1, $v1, 0xFF
.L8001507C:
    jal AppendKernelText
     addu $a2, $s0, $zero
    j .L800150B0
     addu $s0, $v0, $zero
.L8001508C:
    sb $s2, 0x0($s0)
    andi $v1, $s2, 0xFF
    ori $v0, $zero, 0xF9
    bne $v1, $v0, .L800150B4
     addiu $s0, $s0, 0x1
    lbu $v0, 0x0($s1)
    addiu $s1, $s1, 0x1
.L800150A8:
    sb $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
.L800150B0:
    andi $v1, $s2, 0xFF
.L800150B4:
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L80014EA0
     addu $v0, $s4, $zero
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @table main 80010138 D_80010138
.section .rodata.D_80010138, "a", @progbits
.globl D_80010138
D_80010138:
    .word .L80014EFC
    .word .L80014F04
    .word .L80014F24
    .word .L80014FB8
    .word .L80015038
    .word .L80015044
    .word .L80015064
    .word .L80015070

# @routine main 800150E4 UnpackKernelText
# WHAT IT DOES: Unpacks a text.
# HOW: After 249 comes a byte that says how far back, up to 66 bytes, and how many letters, 4 to 10,
#      to take again from the text as it was packed. Everything else is copied. At most 256 letters
#      are written.
# Entry: the packed text, the text the distances count in. Exit: the text at unpacked_text.
.section .text.UnpackKernelText, "ax", @progbits
.globl UnpackKernelText
UnpackKernelText:
    addiu $sp, $sp, -0x8
    addu $t2, $zero, $zero
    addu $t3, $zero, $zero
    lui $a3, %hi(unpacked_text)
    addiu $a3, $a3, %lo(unpacked_text)
    addu $t5, $a3, $zero
.L800150FC:
    lbu $t1, 0x0($a0)
    addiu $a0, $a0, 0x1
    ori $v0, $zero, 0xF9
    andi $v1, $t1, 0xFF
    bne $v1, $v0, .L80015174
     addiu $t3, $t3, 0x1
    lbu $t1, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $t3, $t3, 0x1
    addiu $v1, $t3, -0x3
    andi $v0, $t1, 0x3F
    subu $v1, $v1, $v0
    srl $v0, $t1, 6
    sll $v0, $v0, 1
    addiu $t4, $v0, 0x4
    beq $t4, $zero, .L800151C8
     addu $t0, $zero, $zero
    addu $a2, $t2, $t5
    addu $v1, $v1, $a1
.L80015148:
    lbu $t1, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a3, $a3, 0x1
    addiu $t2, $t2, 0x1
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $t4
    sb $t1, 0x0($a2)
    bne $v0, $zero, .L80015148
     addiu $a2, $a2, 0x1
    j .L800151CC
     andi $v1, $t1, 0xFF
.L80015174:
    addiu $v0, $t1, 0x16
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L800151BC
     nop
    sb $t1, 0x0($a3)
    addiu $a3, $a3, 0x1
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $t3, $t3, 0x2
    addiu $t2, $t2, 0x3
    sb $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($a3)
    j .L800151C8
     addiu $a3, $a3, 0x1
.L800151BC:
    sb $t1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $t2, $t2, 0x1
.L800151C8:
    andi $v1, $t1, 0xFF
.L800151CC:
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800151E0
     sltiu $v0, $t2, 0x100
    bne $v0, $zero, .L800150FC
     nop
.L800151E0:
    lui $v0, %hi(unpacked_text)
    addiu $v0, $v0, %lo(unpacked_text)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 800151F4 GetBattleText
# WHAT IT DOES: Finds a text of the battle, still packed.
# HOW: These are section 16.
# Entry: the text's number. Exit: the packed text.
.section .text.GetBattleText, "ax", @progbits
.globl GetBattleText
GetBattleText:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    ori $a0, $zero, 0x10
    jal FindKernelText
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001521C GetUnpackedBattleText
# WHAT IT DOES: Gives a text of the battle.
# HOW: Finds it and unpacks it.
# Entry: the text's number. Exit: the text at unpacked_text.
.section .text.GetUnpackedBattleText, "ax", @progbits
.globl GetUnpackedBattleText
GetUnpackedBattleText:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetBattleText
     nop
    addu $a0, $v0, $zero
    jal UnpackKernelText
     addu $a1, $a0, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80015248 GetKernelText
# WHAT IT DOES: Gives the name or the description of nearly anything: a command, an attack, an item,
#      an enemy, a message of the battle.
# HOW: Kind 4 is all that can be in the bag. Its number says whether it is an item, a weapon, armour,
#      an accessory or something after these, and becomes a kind and a number of its own. Kinds 0 to
#      3 are parts of one section. Kind 6 is a command. Kind 7 is an enemy: the letter is added when
#      there are several of its kind, a note when a certain state is set, and HP and MP when it was
#      sensed. Kind 8 is a message with names and numbers put in. Kind 9 is a name of the scene.
# Entry: the kind, the number, 0 for a name or 8 for a description. Exit: the text; an empty one when
#        there is none.
.section .text.GetKernelText, "ax", @progbits
.globl GetKernelText
GetKernelText:
    addiu $sp, $sp, -0x130
    addu $v1, $a1, $zero
    sw $s0, 0x118($sp)
    addu $s0, $a2, $zero
    lui $t0, %hi(no_text)
    addiu $t0, $t0, %lo(no_text)
    ori $v0, $zero, 0x4
    sw $ra, 0x128($sp)
    sw $s3, 0x124($sp)
    sw $s2, 0x120($sp)
    bne $a0, $v0, .L800152AC
     sw $s1, 0x11C($sp)
    addu $a1, $zero, $zero
    lui $t1, %hi(D_8001010E)
    addiu $t1, $t1, %lo(D_8001010E)
    addu $a2, $t1, $zero
.L80015288:
    lhu $v0, 0x0($a2)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L80015334
     sll $a3, $a1, 1
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x5
    bne $v0, $zero, .L80015288
     addiu $a2, $a2, 0x2
.L800152AC:
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L800152C8
     ori $v0, $zero, 0xFF
    ori $v0, $zero, 0x7F
    bne $v1, $v0, .L800152C8
     ori $v0, $zero, 0xFF
    ori $v1, $zero, 0xFF
.L800152C8:
    beq $v1, $v0, .L80015580
     sltiu $v0, $a0, 0x4
    beq $v0, $zero, .L800152FC
     nop
    lui $at, %hi(attack_text_starts)
    addu $at, $at, $a0
    lbu $v0, %lo(attack_text_starts)($at)
    nop
    addu $a1, $v1, $v0
    slti $v0, $a1, 0xE0
    beq $v0, $zero, .L800152FC
     nop
    addu $v1, $a1, $zero
.L800152FC:
    lui $at, %hi(text_kind_sections)
    addu $at, $at, $a0
    lbu $s2, %lo(text_kind_sections)($at)
    ori $v0, $zero, 0xFF
    beq $s2, $v0, .L80015350
     addu $a1, $v1, $zero
    addu $a0, $s2, $s0
    jal FindKernelText
     addu $a2, $zero, $zero
    bne $s0, $zero, .L80015580
     addu $t0, $v0, $zero
    addu $a0, $t0, $zero
    j .L80015564
     addu $a1, $a0, $zero
.L80015334:
    addu $v0, $t1, $a3
    lhu $v0, -0x2($v0)
    lui $at, %hi(bag_text_kinds)
    addu $at, $at, $a1
    lbu $a0, %lo(bag_text_kinds)($at)
    j .L800152AC
     subu $v1, $v1, $v0
.L80015350:
    ori $v0, $zero, 0x7
    beq $a0, $v0, .L800153B0
     slti $v0, $a0, 0x8
    beq $v0, $zero, .L80015374
     ori $v0, $zero, 0x6
    beq $a0, $v0, .L80015390
     slti $v0, $v1, 0x10
    j .L80015584
     addu $v0, $t0, $zero
.L80015374:
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L80015528
     ori $v0, $zero, 0x9
    beq $a0, $v0, .L80015574
     sll $v1, $v1, 5
    j .L80015584
     addu $v0, $t0, $zero
.L80015390:
    beq $v0, $zero, .L8001539C
     ori $a0, $zero, 0x9
    ori $a0, $zero, 0x11
.L8001539C:
    addu $a1, $v1, $zero
    jal FindKernelText
     addu $a2, $zero, $zero
    j .L80015580
     addu $t0, $v0, $zero
.L800153B0:
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L80015580
     sll $v0, $v1, 4
    lui $a0, %hi(enemy_name_text)
    addiu $a0, $a0, %lo(enemy_name_text)
    ori $a2, $zero, 0x20
    lui $at, %hi(formationEnemies)
    addu $at, $at, $v0
    lh $v0, %lo(formationEnemies)($at)
    addiu $s1, $v1, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    lui $v0, %hi(sceneEnemies)
    addiu $v0, $v0, %lo(sceneEnemies)
    jal AppendGameText
     addu $a1, $a1, $v0
    sll $v1, $s1, 4
    addu $v1, $v1, $s1
    sll $s3, $v1, 2
    lui $at, %hi(D_800F5BC7)
    addu $at, $at, $s3
    lbu $v1, %lo(D_800F5BC7)($at)
    nop
    beq $v1, $s2, .L80015438
     addu $s0, $v0, $zero
    lui $v0, %hi(battleLetterACode)
    lw $v0, %lo(battleLetterACode)($v0)
    nop
    addu $v0, $v1, $v0
    sb $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
.L80015438:
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $s1, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80015484
     nop
    jal GetUnpackedBattleText
     ori $a0, $zero, 0x71
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    jal AppendGameText
     addiu $a2, $zero, -0x1
    addu $s0, $v0, $zero
.L80015484:
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $s3
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80015514
     ori $a0, $zero, 0x7F
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $s3
    lhu $v0, %lo(D_800F5BF4)($at)
    nop
    sh $v0, 0x110($sp)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $s1
    lw $v0, %lo(D_800F8410)($at)
    jal GetUnpackedBattleText
     sh $v0, 0x112($sp)
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    jal AppendGameText
     addiu $a2, $zero, -0x1
    addu $s0, $v0, $zero
    jal GetUnpackedBattleText
     ori $a0, $zero, 0x72
    addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    jal func_800A5E0C
     addiu $a2, $sp, 0x110
    addiu $a0, $sp, 0x10
    jal ExpandTextValues
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal AppendGameText
     addiu $a2, $zero, -0x1
    addu $s0, $v0, $zero
.L80015514:
    ori $v0, $zero, 0xFF
    lui $t0, %hi(enemy_name_text)
    addiu $t0, $t0, %lo(enemy_name_text)
    j .L80015580
     sb $v0, 0x0($s0)
.L80015528:
    slti $v0, $v1, 0x100
    bne $v0, $zero, .L80015544
     nop
    jal func_800A5F90
     addiu $a0, $v1, -0x100
    j .L80015550
     addu $s0, $v0, $zero
.L80015544:
    jal GetBattleText
     addu $a0, $v1, $zero
    addu $s0, $v0, $zero
.L80015550:
    addiu $a0, $sp, 0x10
    jal ExpandTextValues
     addu $a1, $s0, $zero
    addu $a0, $v0, $zero
    addu $a1, $s0, $zero
.L80015564:
    jal UnpackKernelText
     nop
    j .L80015580
     addu $t0, $v0, $zero
.L80015574:
    lui $v0, %hi(sceneAttackNames)
    addiu $v0, $v0, %lo(sceneAttackNames)
    addu $t0, $v1, $v0
.L80015580:
    addu $v0, $t0, $zero
.L80015584:
    lw $ra, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop
