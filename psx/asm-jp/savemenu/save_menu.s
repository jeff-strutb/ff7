# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D06EC OpenSaveScreen
# WHAT IT DOES: Makes the save screen ready.
# HOW: It sets the first step and its cursor, puts parts of the video memory aside, loads the portraits
#      and makes the memory cards ready.
# Entry: 1 if the screen runs by itself, 0 if it is part of the menu. Exit: nothing.
.section .text.OpenSaveScreen, "ax", @progbits
.globl OpenSaveScreen
OpenSaveScreen:
    addiu $sp, $sp, -0x40
    andi $v1, $a0, 0xFF
    lui $a0, %hi(save_cursors)
    addiu $a0, $a0, %lo(save_cursors)
    ori $v0, $zero, 0xF0
    lui $at, %hi(save_card_wait)
    sw $v0, %lo(save_card_wait)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(save_separate)
    sw $v1, %lo(save_separate)($at)
    ori $v1, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $ra, 0x38($sp)
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $a0, %hi(save_portrait_backup)
    addiu $a0, $a0, %lo(save_portrait_backup)
    jal MenuPictureAreaStore
     nop
    lui $a0, %hi(save_text_backup)
    addiu $a0, $a0, %lo(save_text_backup)
    jal AllPalettesStore
     nop
    jal PortraitsLoadAll
     nop
    jal PrepareMemoryCards
     nop
    lw $ra, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine savemenu 801D079C CloseSaveScreen
# WHAT IT DOES: Puts the video memory back as it was before the save screen.
# HOW: Two parts of it were put aside.
# Entry: nothing. Exit: nothing.
.section .text.CloseSaveScreen, "ax", @progbits
.globl CloseSaveScreen
CloseSaveScreen:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(save_portrait_backup)
    addiu $a0, $a0, %lo(save_portrait_backup)
    jal MenuPictureAreaLoad
     nop
    lui $a0, %hi(save_text_backup)
    addiu $a0, $a0, %lo(save_text_backup)
    jal AllPalettesLoad
     nop
    jal CloseMemoryCards
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D07DC StepSaveScreen
# WHAT IT DOES: Draws the save screen and does what the buttons ask, for one picture.
# HOW: save_step is the step. The first half draws what belongs to it: the choice of the slot, the list
#      of files, the bar while the files are read, the questions. The second half looks at the buttons,
#      unless a message is open or the screen comes or goes. In the Japanese release a file of the first
#      release counts as empty here, the window of the last question is as wide as its text, and the slots
#      are not shown behind the question about formatting.
# Entry: the frame's number. Exit: nothing.
.section .text.StepSaveScreen, "ax", @progbits
.globl StepSaveScreen
StepSaveScreen:
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    addiu $sp, $sp, -0x68
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    bne $v0, $zero, .L801D081C
     sw $s0, 0x50($sp)
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    jal DrawMenuTitleLow
     nop
    j .L801D086C
     nop
.L801D081C:
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    nop
    bne $v1, $zero, .L801D0848
     ori $v0, $zero, 0x2
    jal FadeTileStep
     addiu $a0, $zero, -0xF
    bne $v0, $zero, .L801D086C
     ori $v0, $zero, 0x1
    j .L801D0864
     nop
.L801D0848:
    bne $v1, $v0, .L801D086C
     nop
    jal FadeTileStep
     ori $a0, $zero, 0xF
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D086C
     addiu $v0, $zero, -0x1
.L801D0864:
    lui $at, %hi(save_screen_state)
    sw $v0, %lo(save_screen_state)($at)
.L801D086C:
    jal GetMenuTransition
     nop
    beq $v0, $zero, .L801D08A4
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D08F4
     ori $v0, $zero, 0x1
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    nop
    bne $v1, $v0, .L801D08F4
     nop
.L801D08A4:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D08F4
     nop
    lui $v0, %hi(save_step)
    lw $v0, %lo(save_step)($v0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L801D08D8
     nop
    jal CheckMemoryCards
     addu $a0, $s2, $zero
.L801D08D8:
    lui $v0, %hi(save_card_wait)
    lw $v0, %lo(save_card_wait)($v0)
    nop
    beq $v0, $zero, .L801D08F4
     addiu $v0, $v0, -0x1
    lui $at, %hi(save_card_wait)
    sw $v0, %lo(save_card_wait)($at)
.L801D08F4:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D1000
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0010)
    addiu $at, $at, %lo(D_801D0010)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0930:
    lui $s1, %hi(save_slot_window)
    addiu $s1, $s1, %lo(save_slot_window)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801E380B)
    lb $v0, %lo(D_801E380B)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D505E)
    lh $v0, %lo(D_801D505E)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s0, %hi(D_801E2EBA)
    addiu $s0, $s0, %lo(D_801E2EBA)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a2, $s0, 0x44
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D505E)
    lh $a1, %lo(D_801D505E)($a1)
    lui $a3, %hi(card_states)
    lbu $a3, %lo(card_states)($a3)
    addiu $a0, $a0, 0x8
    addiu $a1, $a1, 0x6
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $a2, $s0, 0x66
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D505E)
    lh $a1, %lo(D_801D505E)($a1)
    lui $a3, %hi(D_801E8F9F)
    lbu $a3, %lo(D_801E8F9F)($a3)
    addiu $a0, $a0, 0x8
    addiu $a1, $a1, 0x12
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    j .L801D0FF8
     addu $a0, $s1, $zero
.L801D0A14:
    lui $s1, %hi(D_801E32FA)
    addiu $s1, $s1, %lo(D_801E32FA)
    jal GetTextWidthLow
     addu $a0, $s1, $zero
    addiu $a1, $v0, 0x10
    srl $v0, $a1, 31
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    ori $v1, $zero, 0xB6
    subu $v1, $v1, $v0
    sll $a0, $v1, 16
    sra $a0, $a0, 16
    addiu $a0, $a0, 0x16
    lui $s0, %hi(save_question_window)
    addiu $s0, $s0, %lo(save_question_window)
    sh $v1, 0x0($s0)
    lui $v1, %hi(D_801E3889)
    lb $v1, %lo(D_801E3889)($v1)
    ori $v0, $zero, 0x56
    lui $at, %hi(D_801D5066)
    sh $v0, %lo(D_801D5066)($at)
    ori $v0, $zero, 0x2F
    lui $at, %hi(D_801D5068)
    sh $a1, %lo(D_801D5068)($at)
    lui $at, %hi(D_801D506A)
    sh $v0, %lo(D_801D506A)($at)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x6B
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D5066)
    lh $a1, %lo(D_801D5066)($a1)
    addiu $a0, $a0, 0xA
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s1, 0x22
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D5066)
    lh $a1, %lo(D_801D5066)($a1)
    addiu $a0, $a0, 0x30
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x13
    addiu $a2, $s1, 0x44
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D5066)
    lh $a1, %lo(D_801D5066)($a1)
    addiu $a0, $a0, 0x30
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1F
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
.L801D0B20:
    lui $v0, %hi(D_801E380B)
    lb $v0, %lo(D_801E380B)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D0B60
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1000
     nop
.L801D0B60:
    jal PacketPlaceKeep
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    bne $v0, $zero, .L801D0B8C
     nop
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    j .L801D0B9C
     sll $a0, $v0, 2
.L801D0B8C:
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 2
.L801D0B9C:
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(save_list_packets)
    addiu $v0, $v0, %lo(save_list_packets)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0BD0
     andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D0BE8
     nop
.L801D0BD0:
    lui $a1, %hi(D_801E381D)
    lb $a1, %lo(D_801E381D)($a1)
    ori $a0, $zero, 0x8
    sll $a1, $a1, 6
    jal DrawWindowHand
     ori $a1, $a1, 0x38
.L801D0BE8:
    lui $v1, %hi(D_801E381A)
    addiu $v1, $v1, %lo(D_801E381A)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801D0C04
     ori $s3, $zero, 0x4
    ori $s3, $zero, 0x3
.L801D0C04:
    beq $s3, $zero, .L801D0CD8
     addu $s0, $zero, $zero
    addiu $s2, $v1, -0x6
    addu $s1, $zero, $zero
.L801D0C14:
    lh $v0, 0x0($s2)
    lui $v1, %hi(used_save_files)
    lw $v1, %lo(used_save_files)($v1)
    addu $v0, $s0, $v0
    sll $v0, $v0, 1
    srlv $v1, $v1, $v0
    andi $v1, $v1, 0x2
    beq $v1, $zero, .L801D0C70
     ori $a0, $zero, 0x32
    jal SaveWindowColours
     nop
    addu $a0, $zero, $zero
    lb $a1, 0xD($s2)
    lh $a2, 0x0($s2)
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x1D
    addu $a1, $s1, $a1
    jal DrawSavePreviewLow
     addu $a2, $s0, $a2
    jal RestoreWindowColours
     addiu $s1, $s1, 0x40
    j .L801D0CCC
     addiu $s0, $s0, 0x1
.L801D0C70:
    lui $a2, %hi(D_801E2FA8)
    addiu $a2, $a2, %lo(D_801E2FA8)
    lb $a1, 0xD($s2)
    ori $a3, $zero, 0x6
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x37
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
    lui $a1, %hi(D_801DF088)
    addiu $a1, $a1, %lo(D_801DF088)
    jal CopyMenuRect
     addiu $a0, $sp, 0x38
    addiu $a0, $sp, 0x38
    lb $a2, 0xD($s2)
    addu $a1, $zero, $zero
    sll $a2, $a2, 3
    addiu $a2, $a2, 0x1D
    jal MoveMenuRect
     addu $a2, $s1, $a2
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    addiu $s1, $s1, 0x40
    addiu $s0, $s0, 0x1
.L801D0CCC:
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D0C14
     nop
.L801D0CD8:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(save_separate)
    lw $v1, %lo(save_separate)($v1)
    ori $v0, $zero, 0x1D
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xC3
    sh $zero, 0x40($sp)
    bne $v1, $zero, .L801D0D34
     sh $v0, 0x46($sp)
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    addiu $a1, $sp, 0x40
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    j .L801D0D5C
     sll $a0, $a0, 2
.L801D0D34:
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    addiu $a1, $sp, 0x40
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(save_draw_envs)
    addiu $v0, $v0, %lo(save_draw_envs)
.L801D0D5C:
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s0, %hi(D_801E2EDC)
    addiu $s0, $s0, %lo(D_801E2EDC)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xD2
    ori $a1, $zero, 0xB
    addiu $a2, $s0, 0xEE
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
    ori $a0, $zero, 0xFC
    ori $a1, $zero, 0xB
    ori $a3, $zero, 0x7
    addiu $s0, $s0, -0x44
    lui $v0, %hi(D_801E3814)
    lh $v0, %lo(D_801E3814)($v0)
    lui $v1, %hi(D_801E381D)
    lb $v1, %lo(D_801E381D)($v1)
    addiu $v0, $v0, 0xD
    addu $v1, $v1, $v0
    sll $a2, $v1, 4
    addu $a2, $a2, $v1
    sll $a2, $a2, 1
    jal DrawMenuTextLow
     addu $a2, $a2, $s0
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0xC8
    ori $a2, $zero, 0x5
    ori $a3, $zero, 0x4E
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    jal PacketPlaceRestore
     nop
    j .L801D1000
     nop
.L801D0E04:
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D0E28
     ori $s2, $zero, 0xE0
    ori $s2, $zero, 0x40
    ori $s1, $zero, 0x20
    j .L801D0E30
     ori $s0, $zero, 0xA0
.L801D0E28:
    ori $s1, $zero, 0x80
    addu $s0, $zero, $zero
.L801D0E30:
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801E3030)
    addiu $a2, $a2, %lo(D_801E3030)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v0, %hi(save_files_unknown)
    lw $v0, %lo(save_files_unknown)($v0)
    nop
    bne $v0, $zero, .L801D0EB4
     ori $v0, $zero, 0x18
    ori $a0, $zero, 0x7A
    ori $a1, $zero, 0x75
    lui $a2, %hi(save_file_read)
    lw $a2, %lo(save_file_read)($a2)
    ori $a3, $zero, 0x8
    sw $s2, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x18($sp)
    addiu $a2, $a2, 0x1
    jal DrawShadedBarLow
     sll $a2, $a2, 3
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0xFF
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    ori $v0, $zero, 0x18
.L801D0EB4:
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0x70
    ori $a2, $zero, 0x6D
    j .L801D0FEC
     ori $a3, $zero, 0x8C
.L801D0ECC:
    lui $s2, %hi(D_801E2F86)
    addiu $s2, $s2, %lo(D_801E2F86)
    jal GetTextWidthLow
     addu $a0, $s2, $zero
    addiu $s1, $v0, 0x10
    srl $s0, $s1, 31
    addu $s0, $s1, $s0
    sra $s0, $s0, 1
    ori $a0, $zero, 0xBE
    subu $a0, $a0, $s0
    ori $a1, $zero, 0x73
    addu $a2, $s2, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0xB6
    subu $a1, $a1, $s0
    ori $a2, $zero, 0x6D
    j .L801D0FEC
     addu $a3, $s1, $zero
.L801D0F24:
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s0, %hi(D_801E343A)
    addiu $s0, $s0, %lo(D_801E343A)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s0, $s0, 0x1E
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addiu $s3, $v0, 0x10
    srl $s1, $s3, 31
    addu $s1, $s3, $s1
    sra $s1, $s1, 1
    ori $a0, $zero, 0xBE
    subu $a0, $a0, $s1
    ori $a1, $zero, 0x5B
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $s0, $zero, 0xE4
    subu $s0, $s0, $s1
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x68
    lui $s2, %hi(D_801E331C)
    addiu $s2, $s2, %lo(D_801E331C)
    addu $a2, $s2, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x74
    addiu $a2, $s2, 0x22
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xC8
    lui $v0, %hi(D_801E3877)
    lb $v0, %lo(D_801E3877)($v0)
    subu $a0, $a0, $s1
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x6B
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0xB6
    subu $a1, $a1, $s1
    ori $a2, $zero, 0x55
    addu $a3, $s3, $zero
    ori $v0, $zero, 0x30
    sw $v0, 0x10($sp)
.L801D0FEC:
    jal SetMenuRect
     nop
    addiu $a0, $sp, 0x38
.L801D0FF8:
    jal DrawMenuWindowLow
     nop
.L801D1000:
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D1044
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    ori $a0, $zero, 0x126
    ori $a1, $zero, 0xB
    lui $a2, %hi(save_screen_label)
    addiu $a2, $a2, %lo(save_screen_label)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(D_801DF090)
    addiu $a0, $a0, %lo(D_801DF090)
    jal DrawMenuWindowLow
     nop
.L801D1044:
    addiu $a0, $sp, 0x38
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x5
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    bne $v0, $zero, .L801D10A0
     nop
    jal GetMenuTransition
     nop
    beq $v0, $zero, .L801D10B4
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D17B4
     nop
.L801D10A0:
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D17B4
     nop
.L801D10B4:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D17B4
     nop
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D17B4
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0030)
    addiu $at, $at, %lo(D_801D0030)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1100:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1280
     nop
    lui $s0, %hi(D_801E380B)
    addiu $s0, $s0, %lo(D_801E380B)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D1250
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x1
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D11C8
     addiu $a0, $s0, 0x61
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x6
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    j .L801D1240
     sw $v1, 0x30($sp)
.L801D11C8:
    addiu $a0, $s0, 0x7
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0x3C
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    ori $v0, $zero, 0x3
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xF
    lui $at, %hi(save_file_read)
    sw $zero, %lo(save_file_read)($at)
    lui $at, %hi(save_unused_flag)
    sw $zero, %lo(save_unused_flag)($at)
    lui $at, %hi(used_save_files)
    sw $zero, %lo(used_save_files)($at)
    lui $at, %hi(save_files_unknown)
    sw $v1, %lo(save_files_unknown)($at)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
.L801D1240:
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D17B4
     nop
.L801D1250:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    lui $v0, %hi(save_card_wait)
    lw $v0, %lo(save_card_wait)($v0)
    lui $a0, %hi(D_801E3476)
    addiu $a0, $a0, %lo(D_801E3476)
    bne $v0, $zero, .L801D15EC
     nop
    lui $a0, %hi(D_801E3494)
    addiu $a0, $a0, %lo(D_801E3494)
    j .L801D15EC
     nop
.L801D1280:
    lui $a0, %hi(save_cursors)
    addiu $a0, $a0, %lo(save_cursors)
    jal MenuCursorMove
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D12D8
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D17B4
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x2
    lui $at, %hi(save_screen_state)
    sw $v0, %lo(save_screen_state)($at)
    j .L801D17B4
     nop
.L801D12D8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D17B4
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    jal CloseSaveScreen
     nop
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D17B4
     nop
.L801D131C:
    lui $s1, %hi(D_801E3821)
    addiu $s1, $s1, %lo(D_801E3821)
    lb $s0, 0x0($s1)
    jal MoveSaveListCursor
     addiu $a0, $s1, -0xF
    lb $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L801D17B4
     nop
    bne $s0, $zero, .L801D17B4
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D13BC
     addiu $a0, $s1, 0x5D
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x7
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x1
    j .L801D17B4
     nop
.L801D13BC:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D17B4
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D17B4
     nop
.L801D13E0:
    lui $v0, %hi(save_wait)
    lw $v0, %lo(save_wait)($v0)
    nop
    bne $v0, $zero, .L801D1538
     addiu $v0, $v0, -0x1
    lui $v0, %hi(save_files_unknown)
    lw $v0, %lo(save_files_unknown)($v0)
    nop
    beq $v0, $zero, .L801D1438
     ori $v1, $zero, 0x3
    lui $a0, %hi(D_801E380B)
    lb $a0, %lo(D_801E380B)($a0)
    lui $at, %hi(save_wait)
    sw $zero, %lo(save_wait)($at)
    lui $at, %hi(save_files_unknown)
    sw $zero, %lo(save_files_unknown)($at)
    jal FindSaveFiles
     nop
    lui $at, %hi(used_save_files)
    sw $v0, %lo(used_save_files)($at)
    j .L801D17B4
     nop
.L801D1438:
    lui $a1, %hi(save_file_read)
    lw $a1, %lo(save_file_read)($a1)
    lui $a0, %hi(used_save_files)
    lw $a0, %lo(used_save_files)($a0)
    sll $v0, $a1, 1
    sllv $v1, $v1, $v0
    and $a0, $a0, $v1
    beq $a0, $zero, .L801D1470
     addu $s0, $zero, $zero
    lui $a0, %hi(D_801E380B)
    lb $a0, %lo(D_801E380B)($a0)
    jal TryReadSavePreview
     nop
    addu $s0, $v0, $zero
.L801D1470:
    lui $v0, %hi(save_file_read)
    lw $v0, %lo(save_file_read)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(save_file_read)
    sw $v0, %lo(save_file_read)($at)
    beq $s0, $zero, .L801D14A8
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    lui $a0, %hi(D_801E3584)
    addiu $a0, $a0, %lo(D_801E3584)
    jal OpenMenuMessage
     ori $a1, $zero, 0x2
.L801D14A8:
    lui $v1, %hi(save_file_read)
    lw $v1, %lo(save_file_read)($v1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801D17B4
     nop
    ori $v0, $zero, 0xE
    lui $at, %hi(save_file_read)
    sw $v0, %lo(save_file_read)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x2
    j .L801D17B4
     nop
.L801D14F0:
    lui $v1, %hi(save_wait)
    lw $v1, %lo(save_wait)($v1)
    nop
    bne $v1, $zero, .L801D1514
     addiu $v0, $v1, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    addiu $v0, $v1, -0x1
.L801D1514:
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D17B4
     nop
.L801D1524:
    lui $v0, %hi(save_wait)
    lw $v0, %lo(save_wait)($v0)
    nop
    beq $v0, $zero, .L801D1548
     addiu $v0, $v0, -0x1
.L801D1538:
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D17B4
     nop
.L801D1548:
    ori $v0, $zero, 0x1
    lui $s0, %hi(D_801E381D)
    addiu $s0, $s0, %lo(D_801E381D)
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    lb $a0, 0x0($s0)
    lh $v0, -0x9($s0)
    lui $v1, %hi(D_801E380B)
    lb $v1, %lo(D_801E380B)($v1)
    nop
    beq $v1, $zero, .L801D157C
     addu $a0, $a0, $v0
    ori $a0, $a0, 0x10
.L801D157C:
    jal SaveGameToFile
     nop
    sll $v0, $v0, 16
    bne $v0, $zero, .L801D15DC
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0xD0
    lui $a0, %hi(D_801E3250)
    addiu $a0, $a0, %lo(D_801E3250)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    lb $a0, 0x0($s0)
    lh $v0, -0x9($s0)
    lui $v1, %hi(used_save_files)
    lw $v1, %lo(used_save_files)($v1)
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    ori $v0, $zero, 0x2
    sllv $v0, $v0, $a0
    or $v1, $v1, $v0
    lui $at, %hi(used_save_files)
    sw $v1, %lo(used_save_files)($at)
    j .L801D17B4
     nop
.L801D15DC:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E34EE)
    addiu $a0, $a0, %lo(D_801E34EE)
.L801D15EC:
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D17B4
     nop
.L801D15FC:
    lui $a0, %hi(D_801E386C)
    addiu $a0, $a0, %lo(D_801E386C)
    jal MenuCursorMove
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D16EC
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801E3877)
    lb $v0, %lo(D_801E3877)($v0)
    nop
    beq $v0, $zero, .L801D1648
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1794
     nop
.L801D1648:
    lui $v0, %hi(D_801E380B)
    lb $v0, %lo(D_801E380B)($v0)
    lui $a0, %hi(D_801D0008)
    addiu $a0, $a0, %lo(D_801D0008)
    beq $v0, $zero, .L801D1668
     nop
    lui $a0, %hi(D_801D0000)
    addiu $a0, $a0, %lo(D_801D0000)
.L801D1668:
    jal func_80042998
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D16CC
     nop
    lui $a0, %hi(D_801E33FE)
    addiu $a0, $a0, %lo(D_801E33FE)
    lui $v1, %hi(D_801E380B)
    lb $v1, %lo(D_801E380B)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlaySaveMenuSound
     ori $a0, $zero, 0xD0
    j .L801D17B4
     nop
.L801D16CC:
    lui $a0, %hi(D_801E341C)
    addiu $a0, $a0, %lo(D_801E341C)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    j .L801D17B4
     nop
.L801D16EC:
    beq $v0, $zero, .L801D17B4
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1794
     nop
.L801D1704:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1780
     nop
    lui $s0, %hi(D_801E3889)
    lb $s0, %lo(D_801E3889)($s0)
    nop
    beq $s0, $zero, .L801D1740
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D1768
     nop
    j .L801D17B4
     nop
.L801D1740:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D17B4
     nop
.L801D1768:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $s0, %lo(save_step)($at)
    j .L801D17B4
     nop
.L801D1780:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D17A4
     ori $v0, $zero, 0x1
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
.L801D1794:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    j .L801D17B4
     nop
.L801D17A4:
    lui $a0, %hi(D_801E387E)
    addiu $a0, $a0, %lo(D_801E387E)
    jal MenuCursorMove
     nop
.L801D17B4:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @table savemenu 801D0010 D_801D0010
.section .rodata.D_801D0010, "a", @progbits
.globl D_801D0010
D_801D0010:
    .word .L801D0930
    .word .L801D0B20
    .word .L801D0E04
    .word .L801D0E04
    .word .L801D0ECC
    .word .L801D1000
    .word .L801D0F24
    .word .L801D0A14

# @table savemenu 801D0030 D_801D0030
.section .rodata.D_801D0030, "a", @progbits
.globl D_801D0030
D_801D0030:
    .word .L801D1100
    .word .L801D131C
    .word .L801D13E0
    .word .L801D14F0
    .word .L801D1524
    .word .L801D17B4
    .word .L801D15FC
    .word .L801D1704

# @routine savemenu 801D17D4 RunSaveMenu
# WHAT IT DOES: Runs the save screen by itself, until the player leaves it.
# HOW: It draws one picture while the other is shown and changes them over.
# Entry: nothing. Exit: whatever StepSaveScreen leaves behind; it returns nothing of meaning.
.section .text.RunSaveMenu, "ax", @progbits
.globl RunSaveMenu
RunSaveMenu:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(save_draw_envs)
    addiu $a0, $a0, %lo(save_draw_envs)
    lui $a1, %hi(save_disp_envs)
    addiu $a1, $a1, %lo(save_disp_envs)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal MenuPicturesSetUp
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $at, %hi(save_screen_state)
    sw $zero, %lo(save_screen_state)($at)
    jal OpenSaveScreen
     ori $a0, $zero, 0x1
    lui $at, %hi(save_picture)
    sw $zero, %lo(save_picture)($at)
.L801D1818:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $a0, %hi(save_picture)
    lw $a0, %lo(save_picture)($a0)
    lui $v0, %hi(save_draw_lists)
    addiu $v0, $v0, %lo(save_draw_lists)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $at, %hi(save_draw_list)
    sw $a0, %lo(save_draw_list)($at)
    jal ClearOTag
     ori $a1, $zero, 0x1
    lui $a0, %hi(save_draw_list)
    lw $a0, %lo(save_draw_list)($a0)
    jal DrawListSet
     nop
    jal DrawMenuMessageLow
     nop
    jal StepSaveScreen
     addu $a0, $s0, $zero
    addu $s2, $v0, $zero
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D1940
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(save_disp_envs)
    addiu $v0, $v0, %lo(save_disp_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(save_draw_envs)
    addiu $v0, $v0, %lo(save_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(save_draw_list)
    lw $a0, %lo(save_draw_list)($a0)
    jal DrawOTag
     addiu $s0, $s0, 0x1
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(save_picture)
    sw $v0, %lo(save_picture)($at)
    j .L801D1818
     nop
.L801D1940:
    jal CloseSaveScreen
     nop
    jal VSync
     addu $a0, $zero, $zero
    lui $s1, %hi(save_disp_envs)
    addiu $s1, $s1, %lo(save_disp_envs)
    jal PutDispEnv
     addu $a0, $s1, $zero
    lui $s0, %hi(save_draw_envs)
    addiu $s0, $s0, %lo(save_draw_envs)
    jal PutDrawEnv
     addu $a0, $s0, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal PutDispEnv
     addiu $a0, $s1, 0x14
    jal PutDrawEnv
     addiu $a0, $s0, 0x5C
    addu $v0, $s2, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
