# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine patymenu 801D0198 PartyEditOpen
# WHAT IT DOES: Opens the screen.
# HOW: Keeps the parts of video memory that the portraits of all characters take, then loads those.
# Entry: nothing. Exit: nothing.
.section .text.PartyEditOpen, "ax", @progbits
.globl PartyEditOpen
PartyEditOpen:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lui $a0, %hi(party_edit_kept_pictures)
    addiu $a0, $a0, %lo(party_edit_kept_pictures)
    jal MenuPictureAreaStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(party_edit_kept_palettes)
    addiu $a0, $a0, %lo(party_edit_kept_palettes)
    jal AllPalettesStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal PortraitsLoadAll
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine patymenu 801D01F0 PartyEditRestoreVideo
# WHAT IT DOES: Puts video memory back as the other menus need it.
# HOW: The palettes of the new party, then the parts that were kept.
# Entry: nothing. Exit: nothing.
.section .text.PartyEditRestoreVideo, "ax", @progbits
.globl PartyEditRestoreVideo
PartyEditRestoreVideo:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(party_edit_kept_pictures)
    addiu $a0, $a0, %lo(party_edit_kept_pictures)
    jal MenuPictureAreaLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(party_edit_kept_palettes)
    addiu $a0, $a0, %lo(party_edit_kept_palettes)
    jal AllPalettesLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine patymenu 801D0250 PartyEditUpdate
# WHAT IT DOES: One picture of the screen: draws the three places of the party and does what the buttons
#      ask.
# HOW: Up and down choose the place, left and right the character, Circle changes between front and back
#      row. After 10 comes the empty place, 255. Cross leaves and works out the values of the new party.
# Entry: nothing. Exit: nothing.
.section .text.PartyEditUpdate, "ax", @progbits
.globl PartyEditUpdate
PartyEditUpdate:
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    addiu $sp, $sp, -0x60
    sw $s4, 0x58($sp)
    ori $s4, $zero, 0x30
    sw $s2, 0x50($sp)
    ori $s2, $zero, 0x20
    sw $s0, 0x48($sp)
    lui $s0, %hi(party_members)
    addiu $s0, $s0, %lo(party_members)
    sw $s3, 0x54($sp)
    ori $s3, $zero, 0x24
    sw $s1, 0x4C($sp)
    sw $ra, 0x5C($sp)
    jal DrawMenuTitleLow
     ori $s1, $zero, 0x38
    lui $v0, %hi(party_edit_row)
    lw $v0, %lo(party_edit_row)($v0)
    ori $a0, $zero, 0x10
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x34
.L801D02B0:
    lb $v1, 0x0($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D02FC
     addu $a2, $v1, $zero
    andi $v1, $a2, 0xFF
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801D02FC
     addu $a1, $s1, $zero
    ori $a0, $zero, 0xA0
    sll $a2, $v1, 5
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    lui $v0, %hi(D_8009BD98)
    addiu $v0, $v0, %lo(D_8009BD98)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L801D0318
     nop
.L801D02FC:
    ori $a0, $zero, 0xA0
    addu $a1, $s1, $zero
    ori $a3, $zero, 0x5
    lbu $a2, 0x0($s0)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
.L801D0318:
    lb $v1, 0x0($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D03E0
     addu $a0, $v1, $zero
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x9
    beq $v0, $zero, .L801D03E0
     sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA8)
    addiu $at, $at, %lo(D_8009BDA8)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    xori $v1, $v1, 0x1
    andi $v1, $v1, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $v0, 0x50
    sltiu $v0, $a0, 0x5
    bne $v0, $zero, .L801D0380
     addu $a1, $s3, $zero
    j .L801D0384
     sw $s4, 0x10($sp)
.L801D0380:
    sw $zero, 0x10($sp)
.L801D0384:
    lbu $a3, 0x0($s0)
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $a3, $v0
    addu $a0, $v1, $zero
    ori $a2, $zero, 0x30
    sw $s4, 0x18($sp)
    sw $s4, 0x1C($sp)
    mfhi $t0
    srl $v1, $t0, 2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a3, $a3, $v0
    andi $a3, $a3, 0xFF
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 4
    sw $v0, 0x14($sp)
    lbu $v0, 0x0($s0)
    ori $a3, $zero, 0x30
    sw $zero, 0x24($sp)
    jal DrawCharacterPortraitLow
     sw $v0, 0x20($sp)
.L801D03E0:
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
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x38
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $s2, $s2, 0x38
    addiu $s0, $s0, 0x1
    addiu $s3, $s3, 0x38
    slti $v0, $s2, 0xC8
    bne $v0, $zero, .L801D02B0
     addiu $s1, $s1, 0x38
    lui $a1, %hi(menu_pad_repeated)
    lhu $a1, %lo(menu_pad_repeated)($a1)
    nop
    andi $v0, $a1, 0x4000
    beq $v0, $zero, .L801D0494
     ori $a2, $zero, 0x2
    lui $v0, 0x5555
    lui $a0, %hi(party_edit_row)
    lw $a0, %lo(party_edit_row)($a0)
    ori $v0, $v0, 0x5556
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v1, $a0, 31
    mfhi $t0
    subu $v1, $t0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    lui $at, %hi(party_edit_row)
    sw $a0, %lo(party_edit_row)($at)
.L801D0494:
    andi $v0, $a1, 0x1000
    beq $v0, $zero, .L801D04C8
     nop
    lui $v0, %hi(party_edit_row)
    lw $v0, %lo(party_edit_row)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(party_edit_row)
    sw $v0, %lo(party_edit_row)($at)
    bgez $v0, .L801D04C8
     nop
    lui $at, %hi(party_edit_row)
    sw $a2, %lo(party_edit_row)($at)
.L801D04C8:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D0528
     nop
    lui $v1, %hi(party_edit_row)
    lw $v1, %lo(party_edit_row)($v1)
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    addu $v1, $v1, $a0
    lbu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(party_edit_row)
    lw $v0, %lo(party_edit_row)($v0)
    nop
    addu $a0, $v0, $a0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L801D0528
     ori $v0, $zero, 0xFF
    sb $v0, 0x0($a0)
.L801D0528:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D0588
     nop
    lui $v1, %hi(party_edit_row)
    lw $v1, %lo(party_edit_row)($v1)
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    addu $v1, $v1, $a0
    lbu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(party_edit_row)
    lw $v0, %lo(party_edit_row)($v0)
    nop
    addu $a0, $v0, $a0
    lb $v1, 0x0($a0)
    addiu $v0, $zero, -0x2
    bne $v1, $v0, .L801D0588
     ori $v0, $zero, 0xA
    sb $v0, 0x0($a0)
.L801D0588:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D05F4
     nop
    lui $v0, %hi(party_edit_row)
    lw $v0, %lo(party_edit_row)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009BDA8)
    addiu $at, $at, %lo(D_8009BDA8)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_8009BDA8)
    addiu $at, $at, %lo(D_8009BDA8)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L801D05F4:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D0638
     ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    jal ComputePartyStats
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(party_limits_stale)
    sw $v0, %lo(party_limits_stale)($at)
    jal PartyEditRestoreVideo
     nop
.L801D0638:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
