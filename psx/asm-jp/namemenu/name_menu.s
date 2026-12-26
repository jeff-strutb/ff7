# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine namemenu 801D01EC CheatFillStock
# WHAT IT DOES: Fills the stock with everything and makes all characters available.
# HOW: 99 of each item, and the materia one after the other. The numbers that no materia has become 29.
#      The first piece is 53. It writes 256 materia, though the stock has room for 200: the rest falls on
#      what the saved game keeps behind it.
# Entry: nothing. Exit: nothing.
.section .text.CheatFillStock, "ax", @progbits
.globl CheatFillStock
CheatFillStock:
    addu $a0, $zero, $zero
    addiu $a1, $zero, -0x3A00
    lui $v1, %hi(item_stock)
    addiu $v1, $v1, %lo(item_stock)
.L801D01FC:
    or $v0, $a0, $a1
    sh $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x140
    bne $v0, $zero, .L801D01FC
     addiu $v1, $v1, 0x2
    addu $a0, $zero, $zero
    lui $a2, 0xB40B
    ori $a2, $a2, 0x40B5
    ori $t3, $zero, 0x2D
    ori $t2, $zero, 0x26
    ori $t1, $zero, 0x3F
    ori $t0, $zero, 0x11
    ori $a3, $zero, 0x1D
    lui $a1, %hi(D_8009C4B0)
    addiu $a1, $a1, %lo(D_8009C4B0)
.L801D023C:
    mult $a0, $a2
    sra $v0, $a0, 31
    mfhi $t4
    addu $v1, $t4, $a0
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $v1, $a0, $v0
    addiu $v0, $v1, -0x2E
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L801D02B4
     nop
    beq $v1, $t3, .L801D02B4
     nop
    beq $v1, $t2, .L801D02B4
     nop
    beq $v1, $t1, .L801D02B4
     addiu $v0, $v1, -0x42
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L801D02B4
     nop
    beq $v1, $t0, .L801D02B4
     nop
    j .L801D02B8
     sw $v1, 0x0($a1)
.L801D02B4:
    sw $a3, 0x0($a1)
.L801D02B8:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L801D023C
     addiu $a1, $a1, 0x4
    ori $v0, $zero, 0x35
    lui $at, %hi(D_8009C4B0)
    sw $v0, %lo(D_8009C4B0)($at)
    ori $v0, $zero, 0xFFFF
    lui $at, %hi(available_characters)
    sh $v0, %lo(available_characters)($at)
    jr $ra
     nop

# @routine namemenu 801D02E8 ResetSharedRecord
# WHAT IT DOES: Gives a character the record he begins with.
# HOW: Copies it.
# Entry: the number of the record. Exit: nothing.
.section .text.ResetSharedRecord, "ax", @progbits
.globl ResetSharedRecord
ResetSharedRecord:
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $a3, $v1, $v0
    lui $v0, %hi(starting_records)
    addiu $v0, $v0, %lo(starting_records)
    addu $a2, $v1, $v0
    addiu $t0, $a2, 0x80
.L801D0310:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D0310
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    jr $ra
     sw $v0, 0x0($a3)

# @routine namemenu 801D0348 SetDefaultName
# WHAT IT DOES: Puts in the name a character has at first.
# HOW: Copies up to the end sign and counts. The count stays below NAME_LETTERS.
# Entry: name_menu_character the character. Exit: nothing.
.section .text.SetDefaultName, "ax", @progbits
.globl SetDefaultName
SetDefaultName:
    addu $a0, $zero, $zero
    lui $at, %hi(typed_name_length)
    sb $zero, %lo(typed_name_length)($at)
    lui $a1, %hi(default_names)
    addiu $a1, $a1, %lo(default_names)
    ori $a2, $zero, 0xFF
    ori $a3, $zero, 0x5
.L801D0364:
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $a2, .L801D03F4
     slti $v0, $a0, 0x6
    lui $at, %hi(D_801D9731)
    addiu $at, $at, %lo(D_801D9731)
    addu $at, $at, $a0
    sb $a2, 0x0($at)
    bne $v0, $zero, .L801D0418
     nop
    lui $at, %hi(typed_name_length)
    sb $a3, %lo(typed_name_length)($at)
    j .L801D0418
     nop
.L801D03F4:
    lui $v0, %hi(typed_name_length)
    lbu $v0, %lo(typed_name_length)($v0)
    addiu $a0, $a0, 0x1
    addiu $v0, $v0, 0x1
    lui $at, %hi(typed_name_length)
    sb $v0, %lo(typed_name_length)($at)
    slti $v0, $a0, 0xF
    bne $v0, $zero, .L801D0364
     nop
.L801D0418:
    jr $ra
     nop

# @routine namemenu 801D0420 OpenNameScreen
# WHAT IT DOES: Makes the screen ready.
# HOW: Sets the two cursors, loads the portrait and puts in the first name. Young Cloud and Sephiroth get
#      their first records here. The Japanese release begins with Japanese signs.
# Entry: name_menu_character the character. Exit: nothing.
.section .text.OpenNameScreen, "ax", @progbits
.globl OpenNameScreen
OpenNameScreen:
    addiu $sp, $sp, -0x20
    ori $v1, $zero, 0x1
    lui $at, %hi(D_801D9716)
    sb $v1, %lo(D_801D9716)($at)
    lui $at, %hi(D_801D971B)
    sb $v1, %lo(D_801D971B)($at)
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D9704)
    sb $v0, %lo(D_801D9704)($at)
    ori $v0, $zero, 0x9
    lui $at, %hi(D_801D9705)
    sb $v0, %lo(D_801D9705)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D96FC)
    sh $v0, %lo(D_801D96FC)($at)
    ori $v0, $zero, 0x9
    lui $at, %hi(D_801D96FE)
    sh $v0, %lo(D_801D96FE)($at)
    ori $v0, $zero, 0x7
    lui $at, %hi(D_801D9717)
    sb $v0, %lo(D_801D9717)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801D970E)
    sh $v0, %lo(D_801D970E)($at)
    ori $v0, $zero, 0x7
    lui $at, %hi(D_801D9710)
    sh $v0, %lo(D_801D9710)($at)
    ori $v0, $zero, 0x6
    sw $ra, 0x18($sp)
    lui $at, %hi(name_menu_part)
    sw $zero, %lo(name_menu_part)($at)
    lui $at, %hi(name_menu_signs)
    sw $zero, %lo(name_menu_signs)($at)
    lui $at, %hi(D_801D9702)
    sb $zero, %lo(D_801D9702)($at)
    lui $at, %hi(D_801D9703)
    sb $zero, %lo(D_801D9703)($at)
    lui $at, %hi(name_menu_cursors)
    sh $zero, %lo(name_menu_cursors)($at)
    lui $at, %hi(D_801D96FA)
    sh $zero, %lo(D_801D96FA)($at)
    lui $at, %hi(D_801D9708)
    sb $zero, %lo(D_801D9708)($at)
    lui $at, %hi(D_801D9709)
    sb $zero, %lo(D_801D9709)($at)
    lui $at, %hi(D_801D9706)
    sb $zero, %lo(D_801D9706)($at)
    lui $at, %hi(D_801D9707)
    sb $zero, %lo(D_801D9707)($at)
    lui $at, %hi(D_801D9700)
    sh $zero, %lo(D_801D9700)($at)
    lui $at, %hi(D_801D9714)
    sb $zero, %lo(D_801D9714)($at)
    lui $at, %hi(D_801D9715)
    sb $zero, %lo(D_801D9715)($at)
    lui $at, %hi(D_801D970A)
    sh $zero, %lo(D_801D970A)($at)
    lui $at, %hi(D_801D970C)
    sh $zero, %lo(D_801D970C)($at)
    lui $at, %hi(D_801D971A)
    sb $zero, %lo(D_801D971A)($at)
    lui $at, %hi(D_801D9718)
    sb $zero, %lo(D_801D9718)($at)
    lui $at, %hi(D_801D9719)
    sb $zero, %lo(D_801D9719)($at)
    lui $at, %hi(D_801D9712)
    sh $zero, %lo(D_801D9712)($at)
    bne $v1, $v0, .L801D0544
     nop
    jal ResetSharedRecord
     ori $a0, $zero, 0x6
.L801D0544:
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0560
     nop
    jal ResetSharedRecord
     ori $a0, $zero, 0x7
.L801D0560:
    lui $v0, %hi(name_menu_character)
    lw $v0, %lo(name_menu_character)($v0)
    nop
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801D0580
     ori $v0, $zero, 0x9
    lui $at, %hi(name_menu_character)
    sw $v0, %lo(name_menu_character)($at)
.L801D0580:
    lui $a0, %hi(name_menu_kept_palettes)
    addiu $a0, $a0, %lo(name_menu_kept_palettes)
    jal AllPalettesStore
     nop
    ori $a1, $zero, 0x340
    lui $v0, %hi(name_menu_character)
    lw $v0, %lo(name_menu_character)($v0)
    ori $a2, $zero, 0x100
    sw $zero, 0x10($sp)
    sll $v0, $v0, 2
    lui $at, %hi(name_portraits)
    addiu $at, $at, %lo(name_portraits)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal PictureFileLoad
     ori $a3, $zero, 0x180
    jal SetDefaultName
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine namemenu 801D05D8 GetPageLetter
# WHAT IT DOES: Tells which letter stands at a place of the table.
# HOW: Each of the three kinds of signs has a table of ten columns.
# Entry: the kind of signs, the column, the row. Exit: the letter.
.section .text.GetPageLetter, "ax", @progbits
.globl GetPageLetter
GetPageLetter:
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801D0638
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D05FC
     nop
    beq $a0, $zero, .L801D0610
     nop
    j .L801D0680
     nop
.L801D05FC:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D0660
     nop
    j .L801D0680
     nop
.L801D0610:
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(hiragana_letters)
    addiu $at, $at, %lo(hiragana_letters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L801D0680
     nop
.L801D0638:
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(katakana_letters)
    addiu $at, $at, %lo(katakana_letters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    j .L801D0680
     nop
.L801D0660:
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(latin_letters)
    addiu $at, $at, %lo(latin_letters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
.L801D0680:
    jr $ra
     addu $v0, $v1, $zero

# @routine namemenu 801D0688 AddNameLetter
# WHAT IT DOES: Adds a letter to the name.
# HOW: When the name is as long as it can be, the last letter is written over. The chocobo's name is
#      shorter, but not in the Japanese release: there all names have six letters.
# Entry: the letter. Exit: nothing.
.section .text.AddNameLetter, "ax", @progbits
.globl AddNameLetter
AddNameLetter:
    lui $v1, %hi(typed_name_length)
    lbu $v1, %lo(typed_name_length)($v1)
    ori $v0, $zero, 0x5
    andi $a1, $v1, 0xFF
    beq $a1, $v0, .L801D06DC
     addiu $v0, $v1, 0x1
    lui $at, %hi(typed_name_length)
    sb $v0, %lo(typed_name_length)($at)
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $a1
    sb $a0, 0x0($at)
    lui $v1, %hi(typed_name_length)
    lbu $v1, %lo(typed_name_length)($v1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L801D06F0
     nop
.L801D06DC:
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_801D9735)
    sb $a0, %lo(D_801D9735)($at)
    lui $at, %hi(D_801D9736)
    sb $v0, %lo(D_801D9736)($at)
.L801D06F0:
    jr $ra
     nop

# @routine namemenu 801D06F8 DeleteNameLetter
# WHAT IT DOES: Takes the last letter of the name away.
# HOW: At the last place the letter goes first and the cursor stays; the next time the cursor goes back.
# Entry: nothing. Exit: nothing.
.section .text.DeleteNameLetter, "ax", @progbits
.globl DeleteNameLetter
DeleteNameLetter:
    lui $a0, %hi(typed_name_length)
    lbu $a0, %lo(typed_name_length)($a0)
    nop
    andi $v1, $a0, 0xFF
    beq $v1, $zero, .L801D0760
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L801D0730
     addiu $v0, $a0, -0x1
    lui $v1, %hi(D_801D9735)
    lbu $v1, %lo(D_801D9735)($v1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801D0758
     ori $v0, $zero, 0xFF
    addiu $v0, $a0, -0x1
.L801D0730:
    lui $at, %hi(typed_name_length)
    sb $v0, %lo(typed_name_length)($at)
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xFF
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L801D0760
     nop
.L801D0758:
    lui $at, %hi(D_801D9735)
    sb $v0, %lo(D_801D9735)($at)
.L801D0760:
    jr $ra
     nop

# @routine namemenu 801D0768 CheatByName
# WHAT IT DOES: Gives things to a player who typed one of five names. Nothing is known to reach it.
# HOW: The names are written with the signs of the Japanese game. When all places are the same, the
#      first name gives everything, the others a kind of materia, each piece with all its AP.
# Entry: the number of the name. Exit: nothing, though a value is declared.
.section .text.CheatByName, "ax", @progbits
.globl CheatByName
CheatByName:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s6, 0x28($sp)
    lui $s6, %hi(D_801D0000)
    addiu $s6, $s6, %lo(D_801D0000)
    sw $s5, 0x24($sp)
    lui $s5, %hi(cheat_magic_materia)
    addiu $s5, $s5, %lo(cheat_magic_materia)
    lui $v1, %hi(cheat_names)
    addiu $v1, $v1, %lo(cheat_names)
    sll $v0, $s4, 4
    sw $s3, 0x1C($sp)
    addu $s3, $v0, $v1
    sw $ra, 0x2C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801D07B4:
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    addu $v0, $v0, $v1
    addu $v0, $v0, $s2
    lbu $v1, 0x0($s3)
    lbu $v0, 0x0($v0)
    nop
    bne $v1, $v0, .L801D0900
     nop
    ori $v0, $zero, 0x5
    bne $s2, $v0, .L801D08EC
     sltiu $v0, $s4, 0x5
    beq $v0, $zero, .L801D08EC
     sll $v0, $s4, 2
    addu $v0, $v0, $s6
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
    jal CheatFillStock
     addiu $s3, $s3, 0x1
    j .L801D08F4
     addiu $s2, $s2, 0x1
    addu $s0, $zero, $zero
    addu $s1, $s5, $zero
.L801D0830:
    lw $a0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    jal AddMateria
     addiu $a0, $a0, -0x100
    slti $v0, $s0, 0x15
    bne $v0, $zero, .L801D0830
     nop
    j .L801D08F0
     addiu $s3, $s3, 0x1
    addu $s0, $zero, $zero
    lui $s1, %hi(cheat_summon_materia)
    addiu $s1, $s1, %lo(cheat_summon_materia)
.L801D0864:
    lw $a0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    jal AddMateria
     addiu $a0, $a0, -0x100
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L801D0864
     nop
    j .L801D08F0
     addiu $s3, $s3, 0x1
    addu $s0, $zero, $zero
    lui $s1, %hi(cheat_command_materia)
    addiu $s1, $s1, %lo(cheat_command_materia)
.L801D0898:
    lw $a0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    jal AddMateria
     addiu $a0, $a0, -0x100
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L801D0898
     nop
    j .L801D08F0
     addiu $s3, $s3, 0x1
    addu $s0, $zero, $zero
    lui $s1, %hi(cheat_bahamut_materia)
    addiu $s1, $s1, %lo(cheat_bahamut_materia)
.L801D08CC:
    lw $a0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    jal AddMateria
     addiu $a0, $a0, -0x100
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D08CC
     nop
.L801D08EC:
    addiu $s3, $s3, 0x1
.L801D08F0:
    addiu $s2, $s2, 0x1
.L801D08F4:
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D07B4
     nop
.L801D0900:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine namemenu 801D092C StepNameScreen
# WHAT IT DOES: One picture of the screen: draws it and does what the buttons ask.
# HOW: Fades in and out. The cursor moves over the letters or over the four words beside them. The word
#      that ends it copies the name to the character's record, or to the place of the chocobo's name.
#      Cloud's name goes to the young Cloud as well. In the Japanese release L1, R1 and three more words
#      change the kind of signs, and the word for the kind that is shown is green.
# Entry: the number of the picture. Exit: nothing; name_menu_state becomes -1 when the picture is dark.
.section .text.StepNameScreen, "ax", @progbits
.globl StepNameScreen
StepNameScreen:
    lui $v1, %hi(name_menu_state)
    lw $v1, %lo(name_menu_state)($v1)
    addiu $sp, $sp, -0x60
    sw $fp, 0x58($sp)
    addu $fp, $a0, $zero
    sw $ra, 0x5C($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    bne $v1, $zero, .L801D0980
     sw $s0, 0x38($sp)
    jal FadeTileStep
     addiu $a0, $zero, -0xA
    bne $v0, $zero, .L801D09A8
     ori $v0, $zero, 0x1
    j .L801D09A0
     nop
.L801D0980:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D09A8
     nop
    jal FadeTileStep
     ori $a0, $zero, 0xA
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D09A8
     addiu $v0, $zero, -0x1
.L801D09A0:
    lui $at, %hi(name_menu_state)
    sw $v0, %lo(name_menu_state)($at)
.L801D09A8:
    lui $v1, %hi(name_menu_state)
    lw $v1, %lo(name_menu_state)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D0EC4
     addu $s3, $zero, $zero
    lui $v1, %hi(name_menu_part)
    lw $v1, %lo(name_menu_part)($v1)
    lui $a0, %hi(name_menu_cursors)
    addiu $a0, $a0, %lo(name_menu_cursors)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801D9702)
    addiu $at, $at, %lo(D_801D9702)
    addu $at, $at, $v0
    lb $s2, 0x0($at)
    jal MenuCursorMove
     addu $a0, $v0, $a0
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D0A40
     andi $v0, $v1, 0x8
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(name_menu_signs)
    lw $v0, %lo(name_menu_signs)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(name_menu_signs)
    sw $v0, %lo(name_menu_signs)($at)
    bgez $v0, .L801D0A88
     ori $v0, $zero, 0x2
    lui $at, %hi(name_menu_signs)
    sw $v0, %lo(name_menu_signs)($at)
    j .L801D0A88
     nop
.L801D0A40:
    beq $v0, $zero, .L801D0A88
     nop
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    lui $v0, 0x5555
    lui $a0, %hi(name_menu_signs)
    lw $a0, %lo(name_menu_signs)($a0)
    ori $v0, $v0, 0x5556
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v1, $a0, 31
    mfhi $t0
    subu $v1, $t0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    lui $at, %hi(name_menu_signs)
    sw $a0, %lo(name_menu_signs)($at)
.L801D0A88:
    lui $v1, %hi(name_menu_signs)
    lw $v1, %lo(name_menu_signs)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D0ABC
     nop
    lui $v1, %hi(D_801D9703)
    addiu $v1, $v1, %lo(D_801D9703)
    lb $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801D0ABC
     ori $v0, $zero, 0x4
    sb $v0, 0x0($v1)
.L801D0ABC:
    lui $v1, %hi(name_menu_part)
    lw $v1, %lo(name_menu_part)($v1)
    nop
    beq $v1, $zero, .L801D0AE0
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0BF8
     ori $a0, $zero, 0x114
    j .L801D0E8C
     nop
.L801D0AE0:
    lui $v0, %hi(D_801D9702)
    lb $v0, %lo(D_801D9702)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(D_801D9703)
    lb $v0, %lo(D_801D9703)($v0)
    addiu $a0, $a0, 0x14
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    jal DrawWindowHand
     addiu $a1, $a1, 0x64
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D0B98
     nop
    lui $v0, %hi(name_menu_part)
    lw $v0, %lo(name_menu_part)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_801D9702)
    addiu $at, $at, %lo(D_801D9702)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    bne $s2, $v0, .L801D0B98
     nop
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x5000
    bne $v0, $zero, .L801D0B98
     nop
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(name_menu_part)
    sw $v0, %lo(name_menu_part)($at)
    j .L801D0E8C
     nop
.L801D0B98:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D0BD8
     andi $v0, $v1, 0x40
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(name_menu_signs)
    lw $a0, %lo(name_menu_signs)($a0)
    lui $a1, %hi(D_801D9702)
    lb $a1, %lo(D_801D9702)($a1)
    lui $a2, %hi(D_801D9703)
    lb $a2, %lo(D_801D9703)($a2)
    j .L801D0D44
     nop
.L801D0BD8:
    beq $v0, $zero, .L801D0E8C
     nop
    jal PlayNameMenuSound
     ori $a0, $zero, 0x4
.L801D0BE8:
    jal DeleteNameLetter
     nop
    j .L801D0E8C
     nop
.L801D0BF8:
    lui $v0, %hi(D_801D9715)
    lb $v0, %lo(D_801D9715)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(name_menu_word_lines)
    addiu $at, $at, %lo(name_menu_word_lines)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    jal DrawWindowHand
     addiu $a1, $a1, 0x63
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D0C8C
     nop
    lui $v0, %hi(name_menu_part)
    lw $v0, %lo(name_menu_part)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_801D9702)
    addiu $at, $at, %lo(D_801D9702)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    bne $s2, $v0, .L801D0C8C
     nop
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(name_menu_part)
    sw $zero, %lo(name_menu_part)($at)
.L801D0C8C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D0E8C
     nop
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(name_menu_part)
    lw $v0, %lo(name_menu_part)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_801D9703)
    addiu $at, $at, %lo(D_801D9703)
    addu $at, $at, $v1
    lb $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801D0E8C
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0018)
    addiu $at, $at, %lo(D_801D0018)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0D00:
    lui $at, %hi(name_menu_signs)
    sw $zero, %lo(name_menu_signs)($at)
    j .L801D0E8C
     nop
.L801D0D10:
    ori $v0, $zero, 0x1
    lui $at, %hi(name_menu_signs)
    sw $v0, %lo(name_menu_signs)($at)
    j .L801D0E8C
     nop
.L801D0D24:
    ori $v0, $zero, 0x2
    lui $at, %hi(name_menu_signs)
    sw $v0, %lo(name_menu_signs)($at)
    j .L801D0E8C
     nop
.L801D0D38:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x8
    ori $a2, $zero, 0x4
.L801D0D44:
    jal GetPageLetter
     nop
    jal AddNameLetter
     addu $a0, $v0, $zero
    j .L801D0E8C
     nop
.L801D0D5C:
    lui $v0, %hi(typed_name_length)
    lbu $v0, %lo(typed_name_length)($v0)
    nop
    beq $v0, $zero, .L801D0E8C
     ori $v0, $zero, 0x9
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    beq $v1, $v0, .L801D0E2C
     addu $s2, $zero, $zero
    lui $a1, %hi(D_8009BD98)
    addiu $a1, $a1, %lo(D_8009BD98)
    lui $a0, %hi(typed_name)
    addiu $a0, $a0, %lo(typed_name)
.L801D0D94:
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lbu $v1, 0x0($a0)
    addu $v0, $v0, $s2
    sb $v1, 0x0($v0)
    lui $v0, %hi(name_menu_character)
    lw $v0, %lo(name_menu_character)($v0)
    nop
    bne $v0, $zero, .L801D0DE8
     nop
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(D_8009C0B0)
    addiu $at, $at, %lo(D_8009C0B0)
    addu $at, $at, $s2
    sb $v0, 0x0($at)
.L801D0DE8:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D0D94
     addiu $a0, $a0, 0x1
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BD98)
    addiu $v1, $v1, %lo(D_8009BD98)
    addu $v0, $v0, $v1
    addu $v0, $v0, $s2
    ori $v1, $zero, 0xFF
    j .L801D0E70
     sb $v1, 0x0($v0)
.L801D0E2C:
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(race_entry)
    addiu $at, $at, %lo(race_entry)
    addu $at, $at, $s2
    sb $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D0E2C
     ori $v0, $zero, 0xFF
    lui $at, %hi(race_entry)
    addiu $at, $at, %lo(race_entry)
    addu $at, $at, $s2
    sb $v0, 0x0($at)
.L801D0E70:
    ori $v0, $zero, 0x2
    lui $at, %hi(name_menu_state)
    sw $v0, %lo(name_menu_state)($at)
    j .L801D0E8C
     nop
.L801D0E84:
    jal SetDefaultName
     nop
.L801D0E8C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L801D0EC0
     ori $v0, $zero, 0x1
    lui $at, %hi(name_menu_part)
    sw $v0, %lo(name_menu_part)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_801D9715)
    sb $v0, %lo(D_801D9715)($at)
    jal PlayNameMenuSound
     ori $a0, $zero, 0x1
.L801D0EC0:
    addu $s3, $zero, $zero
.L801D0EC4:
    lui $s7, %hi(hiragana_letters)
    addiu $s7, $s7, %lo(hiragana_letters)
    addu $s6, $zero, $zero
    addu $s5, $zero, $zero
.L801D0ED4:
    addu $s2, $zero, $zero
    addu $s4, $s5, $zero
    addu $s1, $s6, $zero
    ori $s0, $zero, 0x30
.L801D0EE4:
    lui $v1, %hi(name_menu_signs)
    lw $v1, %lo(name_menu_signs)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0F34
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D0F10
     nop
    beq $v1, $zero, .L801D0F24
     addu $a0, $s0, $zero
    j .L801D0F78
     addiu $s1, $s1, 0x1
.L801D0F10:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D0F50
     slti $v0, $s3, 0x5
    j .L801D0F78
     addiu $s1, $s1, 0x1
.L801D0F24:
    addu $v0, $s1, $s7
    lbu $a2, 0x0($v0)
    j .L801D0F6C
     addiu $a1, $s4, 0x62
.L801D0F34:
    addu $a0, $s0, $zero
    lui $at, %hi(katakana_letters)
    addiu $at, $at, %lo(katakana_letters)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    j .L801D0F6C
     addiu $a1, $s4, 0x62
.L801D0F50:
    beq $v0, $zero, .L801D0F74
     addu $a0, $s0, $zero
    addiu $a1, $s4, 0x62
    lui $at, %hi(latin_letters)
    addiu $at, $at, %lo(latin_letters)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
.L801D0F6C:
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
.L801D0F74:
    addiu $s1, $s1, 0x1
.L801D0F78:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801D0EE4
     addiu $s0, $s0, 0x14
    addiu $s6, $s6, 0xA
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x9
    bne $v0, $zero, .L801D0ED4
     addiu $s5, $s5, 0xE
    addu $s3, $zero, $zero
    addu $s1, $zero, $zero
    ori $s2, $zero, 0x3
    ori $s0, $zero, 0x62
.L801D0FAC:
    beq $s3, $s2, .L801D0FFC
     ori $v0, $zero, 0x6
    beq $s3, $v0, .L801D0FFC
     sltiu $v0, $s3, 0x3
    beq $v0, $zero, .L801D0FD8
     nop
    lui $v0, %hi(name_menu_signs)
    lw $v0, %lo(name_menu_signs)($v0)
    nop
    beq $v0, $s3, .L801D0FDC
     ori $a3, $zero, 0x6
.L801D0FD8:
    ori $a3, $zero, 0x7
.L801D0FDC:
    ori $a0, $zero, 0x130
    addu $a1, $s0, $zero
    sll $v0, $s1, 3
    lui $a2, %hi(name_menu_words)
    addiu $a2, $a2, %lo(name_menu_words)
    jal DrawMenuSignsLow
     addu $a2, $v0, $a2
    addiu $s1, $s1, 0x1
.L801D0FFC:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x9
    bne $v0, $zero, .L801D0FAC
     addiu $s0, $s0, 0xE
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    ori $v0, $zero, 0x100
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    addu $s2, $zero, $zero
    andi $s3, $fp, 0x4
    ori $s1, $zero, 0x6F
    ori $s0, $zero, 0x64
.L801D1044:
    lui $v0, %hi(typed_name_length)
    lbu $v0, %lo(typed_name_length)($v0)
    nop
    bne $s2, $v0, .L801D107C
     addu $a0, $s0, $zero
    lui $a3, 0x80
    beq $s3, $zero, .L801D1070
     ori $a3, $a3, 0x8000
    lui $a3, 0xFF
    ori $a3, $a3, 0xFF00
    addu $a0, $s0, $zero
.L801D1070:
    addu $a1, $s1, $zero
    j .L801D108C
     ori $a2, $zero, 0x42
.L801D107C:
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x42
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
.L801D108C:
    jal DrawLevelLine
     addiu $s1, $s1, 0xD
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D1044
     addiu $s0, $s0, 0xD
    addu $s2, $zero, $zero
    ori $s1, $zero, 0xFF
    ori $s0, $zero, 0x64
.L801D10B0:
    lui $at, %hi(typed_name)
    addiu $at, $at, %lo(typed_name)
    addu $at, $at, $s2
    lbu $a3, 0x0($at)
    nop
    beq $a3, $s1, .L801D10E8
     ori $a1, $zero, 0x34
    addu $a0, $s0, $zero
    jal DrawMenuLetterLow
     ori $a2, $zero, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D10B0
     addiu $s0, $s0, 0xD
.L801D10E8:
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0xA
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0xE
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x16
    ori $a1, $zero, 0x24
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x20($sp)
    jal DrawCharacterPortraitLow
     sw $zero, 0x24($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x5
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x1B
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x20
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x38
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x58
    ori $a3, $zero, 0x11C
    ori $s0, $zero, 0x88
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $a0, $sp, 0x28
    ori $a1, $zero, 0x118
    ori $a2, $zero, 0x58
    ori $a3, $zero, 0x54
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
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

# @table namemenu 801D0018 D_801D0018
.section .rodata.D_801D0018, "a", @progbits
.globl D_801D0018
D_801D0018:
    .word .L801D0D00
    .word .L801D0D10
    .word .L801D0D24
    .word .L801D0D38
    .word .L801D0BE8
    .word .L801D0D5C
    .word .L801D0E84

# @routine namemenu 801D1224 FinishNaming
# WHAT IT DOES: Ends the screen: the character joins.
# HOW: Anybody but Cloud and the chocobo comes to the level of the others, with all HP and MP. Then the
#      palettes go back to video memory.
# Entry: name_menu_character the character. Exit: nothing.
.section .text.FinishNaming, "ax", @progbits
.globl FinishNaming
FinishNaming:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801D12CC
     sw $ra, 0x10($sp)
    beq $v1, $zero, .L801D12CC
     sll $v0, $v1, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    jal LevelUpToParty
     addu $a0, $a0, $v0
    lui $v1, %hi(name_menu_character)
    lw $v1, %lo(name_menu_character)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDB6)
    addiu $at, $at, %lo(D_8009BDB6)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009BDBA)
    addiu $at, $at, %lo(D_8009BDBA)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
.L801D12CC:
    lui $a0, %hi(name_menu_kept_palettes)
    addiu $a0, $a0, %lo(name_menu_kept_palettes)
    jal AllPalettesLoad
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine namemenu 801D12EC RunNameMenu
# WHAT IT DOES: Runs the screen where a name is chosen.
# HOW: Has two pictures of its own and shows one while it draws the other, until the screen is done.
# Entry: the character, or 100 and more for the chocobo. Exit: nothing.
.section .text.RunNameMenu, "ax", @progbits
.globl RunNameMenu
RunNameMenu:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(name_menu_draw_envs)
    addiu $a0, $a0, %lo(name_menu_draw_envs)
    lui $a1, %hi(name_menu_display_envs)
    addiu $a1, $a1, %lo(name_menu_display_envs)
    sw $ra, 0x18($sp)
    jal MenuPicturesSetUp
     sw $s1, 0x14($sp)
    lui $at, %hi(name_menu_character)
    sw $s0, %lo(name_menu_character)($at)
    lui $at, %hi(name_menu_state)
    sw $zero, %lo(name_menu_state)($at)
    jal OpenNameScreen
     addu $s1, $zero, $zero
    lui $at, %hi(name_menu_picture)
    sw $zero, %lo(name_menu_picture)($at)
.L801D1334:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(name_menu_picture)
    lw $v0, %lo(name_menu_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $a0, %hi(name_menu_picture)
    lw $a0, %lo(name_menu_picture)($a0)
    lui $v0, %hi(name_menu_lists)
    addiu $v0, $v0, %lo(name_menu_lists)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $at, %hi(name_menu_list)
    sw $a0, %lo(name_menu_list)($at)
    jal ClearOTag
     ori $a1, $zero, 0x1
    lui $a0, %hi(name_menu_list)
    lw $a0, %lo(name_menu_list)($a0)
    jal DrawListSet
     nop
    jal StepNameScreen
     addu $a0, $s1, $zero
    lui $v1, %hi(name_menu_state)
    lw $v1, %lo(name_menu_state)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D1450
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(name_menu_picture)
    lw $v0, %lo(name_menu_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(name_menu_display_envs)
    addiu $v0, $v0, %lo(name_menu_display_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(name_menu_picture)
    lw $v0, %lo(name_menu_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(name_menu_draw_envs)
    addiu $v0, $v0, %lo(name_menu_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(name_menu_list)
    lw $a0, %lo(name_menu_list)($a0)
    jal DrawOTag
     addiu $s1, $s1, 0x1
    lui $v0, %hi(name_menu_picture)
    lw $v0, %lo(name_menu_picture)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(name_menu_picture)
    sw $v0, %lo(name_menu_picture)($at)
    j .L801D1334
     nop
.L801D1450:
    jal VSync
     addu $a0, $zero, $zero
    jal FinishNaming
     nop
    lui $s1, %hi(name_menu_display_envs)
    addiu $s1, $s1, %lo(name_menu_display_envs)
    jal PutDispEnv
     addu $a0, $s1, $zero
    lui $s0, %hi(name_menu_draw_envs)
    addiu $s0, $s0, %lo(name_menu_draw_envs)
    jal PutDrawEnv
     addu $a0, $s0, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal PutDispEnv
     addiu $a0, $s1, 0x14
    jal PutDrawEnv
     addiu $a0, $s0, 0x5C
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
