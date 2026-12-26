# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D05C0 OpenSaveScreen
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

# @routine savemenu 801D0670 CloseSaveScreen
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

# @routine savemenu 801D06B0 StepSaveScreen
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
    bne $v0, $zero, .L801D06F0
     sw $s0, 0x50($sp)
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    jal DrawMenuTitleLow
     nop
    j .L801D0740
     nop
.L801D06F0:
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    nop
    bne $v1, $zero, .L801D071C
     ori $v0, $zero, 0x2
    jal FadeTileStep
     addiu $a0, $zero, -0xF
    bne $v0, $zero, .L801D0740
     ori $v0, $zero, 0x1
    j .L801D0738
     nop
.L801D071C:
    bne $v1, $v0, .L801D0740
     nop
    jal FadeTileStep
     ori $a0, $zero, 0xF
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D0740
     addiu $v0, $zero, -0x1
.L801D0738:
    lui $at, %hi(save_screen_state)
    sw $v0, %lo(save_screen_state)($at)
.L801D0740:
    jal GetMenuTransition
     nop
    beq $v0, $zero, .L801D0778
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D07C8
     ori $v0, $zero, 0x1
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    nop
    bne $v1, $v0, .L801D07C8
     nop
.L801D0778:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D07C8
     nop
    lui $v0, %hi(save_step)
    lw $v0, %lo(save_step)($v0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L801D07AC
     nop
    jal CheckMemoryCards
     addu $a0, $s2, $zero
.L801D07AC:
    lui $v0, %hi(save_card_wait)
    lw $v0, %lo(save_card_wait)($v0)
    nop
    beq $v0, $zero, .L801D07C8
     addiu $v0, $v0, -0x1
    lui $at, %hi(save_card_wait)
    sw $v0, %lo(save_card_wait)($at)
.L801D07C8:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D0FA4
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0010)
    addiu $at, $at, %lo(D_801D0010)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0804:
    lui $s1, %hi(save_slot_window)
    addiu $s1, $s1, %lo(save_slot_window)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801E37A7)
    lb $v0, %lo(D_801E37A7)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D4ECA)
    lh $v0, %lo(D_801D4ECA)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s0, %hi(D_801E2D20)
    addiu $s0, $s0, %lo(D_801E2D20)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a2, $s0, 0x48
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D4ECA)
    lh $a1, %lo(D_801D4ECA)($a1)
    lui $a3, %hi(card_states)
    lbu $a3, %lo(card_states)($a3)
    addiu $a0, $a0, 0xC
    addiu $a1, $a1, 0x5
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $a2, $s0, 0x6C
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D4ECA)
    lh $a1, %lo(D_801D4ECA)($a1)
    lui $a3, %hi(D_801E8F3B)
    lbu $a3, %lo(D_801E8F3B)($a3)
    addiu $a0, $a0, 0xC
    addiu $a1, $a1, 0x11
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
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
    j .L801D0F9C
     addu $a0, $s1, $zero
.L801D08E8:
    lui $s1, %hi(save_question_window)
    addiu $s1, $s1, %lo(save_question_window)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801E3825)
    lb $v0, %lo(D_801E3825)($v0)
    addiu $a0, $a0, 0x16
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D4ED2)
    lh $v0, %lo(D_801D4ED2)($v0)
    addiu $a1, $a1, 0x15
    jal DrawWindowHand
     addu $a1, $v0, $a1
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
    lui $s0, %hi(D_801E31A0)
    addiu $s0, $s0, %lo(D_801E31A0)
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D4ED2)
    lh $a1, %lo(D_801D4ED2)($a1)
    addiu $a0, $a0, 0xA
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s0, 0x24
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D4ED2)
    lh $a1, %lo(D_801D4ED2)($a1)
    addiu $a0, $a0, 0x30
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x13
    addiu $a2, $s0, 0x48
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D4ED2)
    lh $a1, %lo(D_801D4ED2)($a1)
    addiu $a0, $a0, 0x30
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1F
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
.L801D09B8:
    lui $v0, %hi(D_801E37A7)
    lb $v0, %lo(D_801E37A7)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D09F8
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D0FA4
     nop
.L801D09F8:
    jal PacketPlaceKeep
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    bne $v0, $zero, .L801D0A24
     nop
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    j .L801D0A34
     sll $a0, $v0, 2
.L801D0A24:
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 2
.L801D0A34:
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(save_list_packets)
    addiu $v0, $v0, %lo(save_list_packets)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0A68
     andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D0A80
     nop
.L801D0A68:
    lui $a1, %hi(D_801E37B9)
    lb $a1, %lo(D_801E37B9)($a1)
    ori $a0, $zero, 0x8
    sll $a1, $a1, 6
    jal DrawWindowHand
     ori $a1, $a1, 0x38
.L801D0A80:
    lui $v1, %hi(D_801E37B6)
    addiu $v1, $v1, %lo(D_801E37B6)
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801D0A9C
     ori $s3, $zero, 0x4
    ori $s3, $zero, 0x3
.L801D0A9C:
    beq $s3, $zero, .L801D0B6C
     addu $s0, $zero, $zero
    addiu $s2, $v1, -0x6
    addu $s1, $zero, $zero
.L801D0AAC:
    lh $v1, 0x0($s2)
    lui $v0, %hi(used_save_files)
    lhu $v0, %lo(used_save_files)($v0)
    addu $v1, $s0, $v1
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0B04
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
    j .L801D0B60
     addiu $s0, $s0, 0x1
.L801D0B04:
    lui $a2, %hi(D_801E2E1C)
    addiu $a2, $a2, %lo(D_801E2E1C)
    lb $a1, 0xD($s2)
    ori $a3, $zero, 0x6
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x37
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
    lui $a1, %hi(D_801DEEF4)
    addiu $a1, $a1, %lo(D_801DEEF4)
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
.L801D0B60:
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D0AAC
     nop
.L801D0B6C:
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
    bne $v1, $zero, .L801D0BC8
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
    j .L801D0BF0
     sll $a0, $a0, 2
.L801D0BC8:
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
.L801D0BF0:
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s1, %hi(D_801E2D44)
    addiu $s1, $s1, %lo(D_801E2D44)
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xCE
    ori $a1, $zero, 0xB
    addiu $s0, $s1, 0xFC
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addiu $a0, $v0, 0xD0
    ori $a1, $zero, 0xB
    ori $a3, $zero, 0x7
    addiu $s1, $s1, -0x48
    lui $v0, %hi(D_801E37B0)
    lh $v0, %lo(D_801E37B0)($v0)
    lui $v1, %hi(D_801E37B9)
    lb $v1, %lo(D_801E37B9)($v1)
    addiu $v0, $v0, 0xD
    addu $v1, $v1, $v0
    sll $a2, $v1, 3
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    jal DrawMenuTextLow
     addu $a2, $a2, $s1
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
    j .L801D0FA4
     nop
.L801D0CA4:
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D0CC8
     ori $s2, $zero, 0xE0
    ori $s2, $zero, 0x40
    ori $s1, $zero, 0x20
    j .L801D0CD0
     ori $s0, $zero, 0xA0
.L801D0CC8:
    ori $s1, $zero, 0x80
    addu $s0, $zero, $zero
.L801D0CD0:
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801E2EAC)
    addiu $a2, $a2, %lo(D_801E2EAC)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v0, %hi(save_files_unknown)
    lw $v0, %lo(save_files_unknown)($v0)
    nop
    bne $v0, $zero, .L801D0D54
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
.L801D0D54:
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0x70
    ori $a2, $zero, 0x6D
    j .L801D0F90
     ori $a3, $zero, 0x8C
.L801D0D6C:
    lui $s2, %hi(D_801E2DF8)
    addiu $s2, $s2, %lo(D_801E2DF8)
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
    j .L801D0F90
     addu $a3, $s1, $zero
.L801D0DC4:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D0E04
     nop
    lui $a0, %hi(save_slot_window)
    lh $a0, %lo(save_slot_window)($a0)
    lui $v0, %hi(D_801E37A7)
    lb $v0, %lo(D_801E37A7)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D4ECA)
    lh $v0, %lo(D_801D4ECA)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D0E04:
    lui $s0, %hi(save_slot_window)
    addiu $s0, $s0, %lo(save_slot_window)
    lui $s3, %hi(D_801E2D68)
    addiu $s3, $s3, %lo(D_801E2D68)
    addu $a2, $s3, $zero
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D4ECA)
    lh $a1, %lo(D_801D4ECA)($a1)
    lui $a3, %hi(card_states)
    lbu $a3, %lo(card_states)($a3)
    addiu $a0, $a0, 0xC
    addiu $a1, $a1, 0x5
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $a2, $s3, 0x24
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D4ECA)
    lh $a1, %lo(D_801D4ECA)($a1)
    lui $a3, %hi(D_801E8F3B)
    lbu $a3, %lo(D_801E8F3B)($a3)
    addiu $a0, $a0, 0xC
    addiu $a1, $a1, 0x11
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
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
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $s0, %hi(D_801E3320)
    addiu $s0, $s0, %lo(D_801E3320)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s0, $s0, 0x30
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addiu $s2, $v0, 0x10
    srl $s1, $s2, 31
    addu $s1, $s2, $s1
    sra $s1, $s1, 1
    ori $a0, $zero, 0xBE
    subu $a0, $a0, $s1
    addu $a2, $s0, $zero
    lui $a1, %hi(D_801D4ECE)
    lh $a1, %lo(D_801D4ECE)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x63
    ori $s0, $zero, 0xE4
    subu $s0, $s0, $s1
    addu $a0, $s0, $zero
    addiu $a2, $s3, 0x45C
    lui $a1, %hi(D_801D4ECE)
    lh $a1, %lo(D_801D4ECE)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    addiu $a2, $s3, 0x480
    lui $a1, %hi(D_801D4ECE)
    lh $a1, %lo(D_801D4ECE)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x7C
    ori $a0, $zero, 0xC8
    subu $a0, $a0, $s1
    lui $v1, %hi(D_801E3813)
    lb $v1, %lo(D_801E3813)($v1)
    lui $a1, %hi(D_801D4ECE)
    lh $a1, %lo(D_801D4ECE)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $a1, $a1, 0x73
    jal DrawWindowHand
     addu $a1, $v0, $a1
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0xB6
    subu $a1, $a1, $s1
    addu $a3, $s2, $zero
    lui $a2, %hi(D_801D4ECE)
    lh $a2, %lo(D_801D4ECE)($a2)
    ori $v0, $zero, 0x30
    sw $v0, 0x10($sp)
    addiu $a2, $a2, 0x5D
.L801D0F90:
    jal SetMenuRect
     nop
    addiu $a0, $sp, 0x38
.L801D0F9C:
    jal DrawMenuWindowLow
     nop
.L801D0FA4:
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D0FE8
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    ori $a0, $zero, 0x126
    ori $a1, $zero, 0xB
    lui $a2, %hi(save_screen_label)
    addiu $a2, $a2, %lo(save_screen_label)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(D_801DEEFC)
    addiu $a0, $a0, %lo(D_801DEEFC)
    jal DrawMenuWindowLow
     nop
.L801D0FE8:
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
    bne $v0, $zero, .L801D1044
     nop
    jal GetMenuTransition
     nop
    beq $v0, $zero, .L801D1058
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D1754
     nop
.L801D1044:
    lui $v1, %hi(save_screen_state)
    lw $v1, %lo(save_screen_state)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D1754
     nop
.L801D1058:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D1754
     nop
    lui $v1, %hi(save_step)
    lw $v1, %lo(save_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D1754
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0030)
    addiu $at, $at, %lo(D_801D0030)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D10A4:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1224
     nop
    lui $s0, %hi(D_801E37A7)
    addiu $s0, $s0, %lo(D_801E37A7)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D11F4
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x1
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E8F3A)
    addiu $at, $at, %lo(D_801E8F3A)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D116C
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
    j .L801D11E4
     sw $v1, 0x30($sp)
.L801D116C:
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
    sh $zero, %lo(used_save_files)($at)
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
.L801D11E4:
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D1754
     nop
.L801D11F4:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    lui $v0, %hi(save_card_wait)
    lw $v0, %lo(save_card_wait)($v0)
    lui $a0, %hi(D_801E3380)
    addiu $a0, $a0, %lo(D_801E3380)
    bne $v0, $zero, .L801D158C
     nop
    lui $a0, %hi(D_801E33B0)
    addiu $a0, $a0, %lo(D_801E33B0)
    j .L801D158C
     nop
.L801D1224:
    lui $a0, %hi(save_cursors)
    addiu $a0, $a0, %lo(save_cursors)
    jal MenuCursorMove
     nop
    lui $v0, %hi(save_separate)
    lw $v0, %lo(save_separate)($v0)
    nop
    beq $v0, $zero, .L801D127C
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1754
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x2
    lui $at, %hi(save_screen_state)
    sw $v0, %lo(save_screen_state)($at)
    j .L801D1754
     nop
.L801D127C:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1754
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
    j .L801D1754
     nop
.L801D12C0:
    lui $s1, %hi(D_801E37BD)
    addiu $s1, $s1, %lo(D_801E37BD)
    lb $s0, 0x0($s1)
    jal MoveSaveListCursor
     addiu $a0, $s1, -0xF
    lb $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L801D1754
     nop
    bne $s0, $zero, .L801D1754
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1360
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
    j .L801D1754
     nop
.L801D1360:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1754
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1754
     nop
.L801D1384:
    lui $v0, %hi(save_wait)
    lw $v0, %lo(save_wait)($v0)
    nop
    bne $v0, $zero, .L801D14E0
     addiu $v0, $v0, -0x1
    lui $v0, %hi(save_files_unknown)
    lw $v0, %lo(save_files_unknown)($v0)
    nop
    beq $v0, $zero, .L801D13DC
     nop
    lui $a0, %hi(D_801E37A7)
    lb $a0, %lo(D_801E37A7)($a0)
    lui $at, %hi(save_wait)
    sw $zero, %lo(save_wait)($at)
    lui $at, %hi(save_files_unknown)
    sw $zero, %lo(save_files_unknown)($at)
    jal FindSaveFiles
     nop
    lui $at, %hi(used_save_files)
    sh $v0, %lo(used_save_files)($at)
    j .L801D1754
     nop
.L801D13DC:
    lui $v0, %hi(used_save_files)
    lhu $v0, %lo(used_save_files)($v0)
    lui $a1, %hi(save_file_read)
    lw $a1, %lo(save_file_read)($a1)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1414
     addu $s0, $zero, $zero
    lui $a0, %hi(D_801E37A7)
    lb $a0, %lo(D_801E37A7)($a0)
    jal TryReadSavePreview
     nop
    addu $s0, $v0, $zero
.L801D1414:
    lui $v0, %hi(save_file_read)
    lw $v0, %lo(save_file_read)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(save_file_read)
    sw $v0, %lo(save_file_read)($at)
    beq $s0, $zero, .L801D144C
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    lui $a0, %hi(D_801E3530)
    addiu $a0, $a0, %lo(D_801E3530)
    jal OpenMenuMessage
     ori $a1, $zero, 0x2
.L801D144C:
    lui $v1, %hi(save_file_read)
    lw $v1, %lo(save_file_read)($v1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801D1754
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
    j .L801D1754
     nop
.L801D1494:
    lui $v1, %hi(save_wait)
    lw $v1, %lo(save_wait)($v1)
    nop
    bne $v1, $zero, .L801D14B8
     addiu $v0, $v1, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    addiu $v0, $v1, -0x1
.L801D14B8:
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D1754
     nop
.L801D14C8:
    lui $v0, %hi(save_wait)
    lw $v0, %lo(save_wait)($v0)
    nop
    beq $v0, $zero, .L801D14F0
     ori $s1, $zero, 0x1
    addiu $v0, $v0, -0x1
.L801D14E0:
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D1754
     nop
.L801D14F0:
    lui $s0, %hi(D_801E37B9)
    addiu $s0, $s0, %lo(D_801E37B9)
    lui $at, %hi(save_step)
    sw $s1, %lo(save_step)($at)
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    lui $a0, %hi(D_801E37A7)
    lb $a0, %lo(D_801E37A7)($a0)
    nop
    beq $a0, $zero, .L801D1520
     addu $v0, $v0, $v1
    ori $v0, $v0, 0x10
.L801D1520:
    jal SaveGameToFile
     addu $a0, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L801D157C
     nop
    jal PlaySaveMenuSound
     ori $a0, $zero, 0xD0
    lui $a0, %hi(D_801E30EC)
    addiu $a0, $a0, %lo(D_801E30EC)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(used_save_files)
    lhu $v1, %lo(used_save_files)($v1)
    sllv $v0, $s1, $v0
    or $v1, $v1, $v0
    lui $at, %hi(used_save_files)
    sh $v1, %lo(used_save_files)($at)
    j .L801D1754
     nop
.L801D157C:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E3440)
    addiu $a0, $a0, %lo(D_801E3440)
.L801D158C:
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D1754
     nop
.L801D159C:
    lui $a0, %hi(D_801E3808)
    addiu $a0, $a0, %lo(D_801E3808)
    jal MenuCursorMove
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D168C
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801E3813)
    lb $v0, %lo(D_801E3813)($v0)
    nop
    beq $v0, $zero, .L801D15E8
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1734
     nop
.L801D15E8:
    lui $v0, %hi(D_801E37A7)
    lb $v0, %lo(D_801E37A7)($v0)
    lui $a0, %hi(D_801D0008)
    addiu $a0, $a0, %lo(D_801D0008)
    beq $v0, $zero, .L801D1608
     nop
    lui $a0, %hi(D_801D0000)
    addiu $a0, $a0, %lo(D_801D0000)
.L801D1608:
    jal func_80042B60
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D166C
     nop
    lui $a0, %hi(D_801E32C0)
    addiu $a0, $a0, %lo(D_801E32C0)
    lui $v1, %hi(D_801E37A7)
    lb $v1, %lo(D_801E37A7)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E8F3A)
    addiu $at, $at, %lo(D_801E8F3A)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlaySaveMenuSound
     ori $a0, $zero, 0xD0
    j .L801D1754
     nop
.L801D166C:
    lui $a0, %hi(D_801E32F0)
    addiu $a0, $a0, %lo(D_801E32F0)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x3
    j .L801D1754
     nop
.L801D168C:
    beq $v0, $zero, .L801D1754
     nop
    lui $at, %hi(save_step)
    sw $zero, %lo(save_step)($at)
    j .L801D1734
     nop
.L801D16A4:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1720
     nop
    lui $s0, %hi(D_801E3825)
    lb $s0, %lo(D_801E3825)($s0)
    nop
    beq $s0, $zero, .L801D16E0
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D1708
     nop
    j .L801D1754
     nop
.L801D16E0:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(save_wait)
    sw $v0, %lo(save_wait)($at)
    j .L801D1754
     nop
.L801D1708:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(save_step)
    sw $s0, %lo(save_step)($at)
    j .L801D1754
     nop
.L801D1720:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1744
     ori $v0, $zero, 0x1
    lui $at, %hi(save_step)
    sw $v0, %lo(save_step)($at)
.L801D1734:
    jal PlaySaveMenuSound
     ori $a0, $zero, 0x4
    j .L801D1754
     nop
.L801D1744:
    lui $a0, %hi(D_801E381A)
    addiu $a0, $a0, %lo(D_801E381A)
    jal MenuCursorMove
     nop
.L801D1754:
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
    .word .L801D0804
    .word .L801D09B8
    .word .L801D0CA4
    .word .L801D0CA4
    .word .L801D0D6C
    .word .L801D0FA4
    .word .L801D0DC4
    .word .L801D08E8

# @table savemenu 801D0030 D_801D0030
.section .rodata.D_801D0030, "a", @progbits
.globl D_801D0030
D_801D0030:
    .word .L801D10A4
    .word .L801D12C0
    .word .L801D1384
    .word .L801D1494
    .word .L801D14C8
    .word .L801D1754
    .word .L801D159C
    .word .L801D16A4

# @routine savemenu 801D1774 RunSaveMenu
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
.L801D17B8:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(save_picture)
    lw $v0, %lo(save_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 10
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
    beq $v1, $v0, .L801D18E8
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
    j .L801D17B8
     nop
.L801D18E8:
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
