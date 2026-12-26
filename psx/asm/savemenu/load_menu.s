# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D370C DrawSavePreviewLow
# WHAT IT DOES: Draws one saved game of the list: the party, name, level, time, gil and place.
# HOW: It comes from the file's preview. The three windows get the colours of that game. The Japanese release
#      also shows the HP and MP.
# Entry: a number that is not used, how far down it stands, and the file's number. Exit: nothing.
.section .text.DrawSavePreviewLow, "ax", @progbits
.globl DrawSavePreviewLow
DrawSavePreviewLow:
    addiu $sp, $sp, -0x60
    sw $s4, 0x48($sp)
    addu $s4, $a1, $zero
    addu $a0, $a2, $zero
    sw $ra, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal GetSavePreview
     sw $s0, 0x38($sp)
    ori $a0, $zero, 0xC0
    addiu $a1, $s4, 0x2E
    addu $s6, $v0, $zero
    addiu $a2, $s6, 0x28
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $s2, $zero, $zero
    addiu $s5, $s4, 0x6
    ori $s3, $zero, 0x30
    addu $s0, $s6, $zero
    ori $s1, $zero, 0x16
.L801D376C:
    lbu $v1, 0x5($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D37EC
     sltiu $v0, $v1, 0x5
    bne $v0, $zero, .L801D378C
     addu $a0, $s1, $zero
    j .L801D3790
     sw $s3, 0x10($sp)
.L801D378C:
    sw $zero, 0x10($sp)
.L801D3790:
    lbu $a3, 0x5($s0)
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $a3, $v0
    addu $a1, $s5, $zero
    ori $a2, $zero, 0x30
    sw $s3, 0x18($sp)
    sw $s3, 0x1C($sp)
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
    lbu $v0, 0x5($s0)
    ori $a3, $zero, 0x30
    sw $zero, 0x24($sp)
    jal DrawCharacterPortraitLow
     sw $v0, 0x20($sp)
.L801D37EC:
    addiu $s0, $s0, 0x1
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D376C
     addiu $s1, $s1, 0x34
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s2, $sp, 0x30
    addu $a3, $s2, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    lui $s3, %hi(save_level_label)
    addiu $s3, $s3, %lo(save_level_label)
    jal GetTextWidthLow
     addu $a0, $s3, $zero
    addiu $a0, $v0, 0xC2
    addiu $a1, $s4, 0x1C
    ori $a3, $zero, 0x2
    lbu $a2, 0x4($s6)
    ori $s0, $zero, 0x7
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x152
    addiu $a1, $s4, 0xC
    ori $a2, $zero, 0xD5
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    lw $a0, 0x24($s6)
    jal GetHours
     addu $s7, $zero, $zero
    ori $a0, $zero, 0x144
    addiu $s1, $s4, 0xB
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    lw $a0, 0x24($s6)
    lui $s5, %hi(load_frames)
    addiu $s5, $s5, %lo(load_frames)
    jal GetMinutes
     nop
    ori $a0, $zero, 0x159
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x135
    addiu $a1, $s4, 0x19
    sw $s0, 0x10($sp)
    lw $a2, 0x20($s6)
    jal DrawNumberLow
     ori $a3, $zero, 0x7
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addu $a3, $s2, $zero
    ori $v0, $zero, 0x100
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    ori $a0, $zero, 0xBD
    addiu $a1, $s4, 0x1A
    addu $a2, $s3, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0xB8
    addiu $a1, $s4, 0x8
    addiu $a2, $s6, 0x8
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x11C
    addiu $a1, $s4, 0x9
    lui $s0, %hi(time_and_gil_labels)
    addiu $s0, $s0, %lo(time_and_gil_labels)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x11C
    addiu $a1, $s4, 0x17
    addiu $a2, $s0, 0xC
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal UseWindowColours
     addiu $a0, $s6, 0x48
.L801D3960:
    addiu $a0, $sp, 0x28
    jal CopyMenuRect
     addu $a1, $s5, $zero
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    jal MoveMenuRect
     addu $a2, $s4, $zero
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x3
    bne $v0, $zero, .L801D3960
     addiu $s5, $s5, 0x8
    lw $ra, 0x58($sp)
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

# @routine savemenu 801D39C4 StartLoadScreen
# WHAT IT DOES: Makes the load screen ready.
# HOW: It sets the first step and the colours of the windows, brings the picture behind the screen into
#      the video memory, puts three other parts of it aside, loads the portraits and makes the memory
#      cards ready.
# Entry: nothing. Exit: nothing.
.section .text.StartLoadScreen, "ax", @progbits
.globl StartLoadScreen
StartLoadScreen:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(load_window_colours)
    addiu $a0, $a0, %lo(load_window_colours)
    ori $v0, $zero, 0x7
    sw $ra, 0x38($sp)
    lui $at, %hi(new_game_chosen)
    sw $zero, %lo(new_game_chosen)($at)
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    jal UseWindowColours
     nop
    lui $a0, %hi(save_list_packets)
    addiu $a0, $a0, %lo(save_list_packets)
    ori $a1, $zero, 0x380
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x1E0
    jal PictureFileLoad
     sw $v0, 0x10($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(D_801E3DFE)
    addiu $a0, $a0, %lo(D_801E3DFE)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1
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
    lui $a0, %hi(load_palette_backup)
    addiu $a0, $a0, %lo(load_palette_backup)
    jal PartyPalettesStore
     nop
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

# @routine savemenu 801D3AB0 UpdateLoadScreen
# WHAT IT DOES: Draws the load screen and does what the buttons ask, for one picture.
# HOW: load_step is the step, as in the save screen. It begins with the choice between a new game and
#      a saved one, over a picture. A loaded game must have the right checksum. If a file cannot be
#      loaded the message is the wrong one of the texts, "/15". The Japanese release does not show the
#      slots behind the question about formatting.
# Entry: the frame's number. Exit: 1 if a new game is to begin.
.section .text.UpdateLoadScreen, "ax", @progbits
.globl UpdateLoadScreen
UpdateLoadScreen:
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x50($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sltiu $v0, $v1, 0x2
    bne $v0, $zero, .L801D3AE8
     sw $s1, 0x54($sp)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D3B0C
     nop
.L801D3AE8:
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D3B0C
     nop
    beq $v1, $zero, .L801D3B0C
     nop
    jal CheckMemoryCards
     addu $a0, $s0, $zero
.L801D3B0C:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    nop
    bne $v1, $zero, .L801D3B40
     ori $v0, $zero, 0x2
    jal FadeLoadTileStep
     addiu $a0, $zero, -0xF
    bne $v0, $zero, .L801D3B64
     ori $v0, $zero, 0x1
    j .L801D3B5C
     nop
.L801D3B40:
    bne $v1, $v0, .L801D3B64
     nop
    jal FadeLoadTileStep
     ori $a0, $zero, 0xF
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D3B64
     addiu $v0, $zero, -0x1
.L801D3B5C:
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
.L801D3B64:
    jal IsMenuMessageOpen
     nop
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D4488
     sll $v0, $v1, 2
    lui $at, %hi(D_801D03C8)
    addiu $at, $at, %lo(D_801D03C8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D3BA0:
    lui $s1, %hi(D_801E3668)
    addiu $s1, $s1, %lo(D_801E3668)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801E3D8B)
    lb $v0, %lo(D_801E3D8B)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801E366A)
    lh $v0, %lo(D_801E366A)($v0)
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
    lui $a1, %hi(D_801E366A)
    lh $a1, %lo(D_801E366A)($a1)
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
    lui $a1, %hi(D_801E366A)
    lh $a1, %lo(D_801E366A)($a1)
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
     addu $a0, $s1, $zero
    j .L801D4480
     nop
.L801D3C8C:
    lui $s1, %hi(D_801E3D8B)
    addiu $s1, $s1, %lo(D_801E3D8B)
    lb $v0, 0x0($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D3CD0
     nop
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    j .L801D4480
     nop
.L801D3CD0:
    jal PacketPlaceKeep
     ori $s3, $zero, 0x4
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(save_list_packets)
    addiu $v0, $v0, %lo(save_list_packets)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $a1, %hi(D_801E3D9D)
    lb $a1, %lo(D_801E3D9D)($a1)
    ori $a0, $zero, 0x8
    sll $a1, $a1, 6
    jal DrawWindowHand
     ori $a1, $a1, 0x38
    lui $v0, %hi(D_801E3D9A)
    lh $v0, %lo(D_801E3D9A)($v0)
    nop
    bne $v0, $zero, .L801D3D30
     nop
    ori $s3, $zero, 0x3
.L801D3D30:
    beq $s3, $zero, .L801D3E00
     addu $s0, $zero, $zero
    addiu $s2, $s1, 0x9
    addu $s1, $zero, $zero
.L801D3D40:
    lh $v1, 0x0($s2)
    lui $v0, %hi(used_save_files)
    lhu $v0, %lo(used_save_files)($v0)
    addu $v1, $s0, $v1
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D3D98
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
    j .L801D3DF4
     addiu $s0, $s0, 0x1
.L801D3D98:
    lui $a2, %hi(D_801E2E1C)
    addiu $a2, $a2, %lo(D_801E2E1C)
    lb $a1, 0xD($s2)
    ori $a3, $zero, 0x6
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x37
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
    lui $a1, %hi(D_801E3660)
    addiu $a1, $a1, %lo(D_801E3660)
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
.L801D3DF4:
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D3D40
     nop
.L801D3E00:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    addiu $a1, $sp, 0x40
    lui $v1, %hi(load_picture)
    lw $v1, %lo(load_picture)($v1)
    ori $v0, $zero, 0x1D
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xC3
    sh $v0, 0x46($sp)
    lui $v0, %hi(load_draw_envs)
    addiu $v0, $v0, %lo(load_draw_envs)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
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
    lui $v0, %hi(D_801E3D94)
    lh $v0, %lo(D_801E3D94)($v0)
    lui $v1, %hi(D_801E3D9D)
    lb $v1, %lo(D_801E3D9D)($v1)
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
    j .L801D4480
     nop
.L801D3F00:
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D3F24
     ori $s2, $zero, 0xE0
    ori $s2, $zero, 0x40
    ori $s1, $zero, 0x20
    j .L801D3F2C
     ori $s0, $zero, 0xA0
.L801D3F24:
    ori $s1, $zero, 0x80
    addu $s0, $zero, $zero
.L801D3F2C:
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801E2EAC)
    addiu $a2, $a2, %lo(D_801E2EAC)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v0, %hi(load_files_unknown)
    lw $v0, %lo(load_files_unknown)($v0)
    nop
    bne $v0, $zero, .L801D3FB0
     ori $v0, $zero, 0x18
    ori $a0, $zero, 0x7A
    ori $a1, $zero, 0x75
    lui $a2, %hi(load_file_read)
    lw $a2, %lo(load_file_read)($a2)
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
.L801D3FB0:
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0x70
    ori $a2, $zero, 0x6D
    j .L801D4200
     ori $a3, $zero, 0x8C
.L801D3FC8:
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D4480
     nop
    lui $s2, %hi(D_801E2DD4)
    addiu $s2, $s2, %lo(D_801E2DD4)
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
    j .L801D4200
     addu $a3, $s1, $zero
.L801D4034:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D4074
     nop
    lui $a0, %hi(D_801E3668)
    lh $a0, %lo(D_801E3668)($a0)
    lui $v0, %hi(D_801E3D8B)
    lb $v0, %lo(D_801E3D8B)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801E366A)
    lh $v0, %lo(D_801E366A)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D4074:
    lui $s0, %hi(D_801E3668)
    addiu $s0, $s0, %lo(D_801E3668)
    lui $s3, %hi(D_801E2D68)
    addiu $s3, $s3, %lo(D_801E2D68)
    addu $a2, $s3, $zero
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801E366A)
    lh $a1, %lo(D_801E366A)($a1)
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
    lui $a1, %hi(D_801E366A)
    lh $a1, %lo(D_801E366A)($a1)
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
    lui $a1, %hi(D_801E366E)
    lh $a1, %lo(D_801E366E)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x63
    ori $s0, $zero, 0xE4
    subu $s0, $s0, $s1
    addu $a0, $s0, $zero
    addiu $a2, $s3, 0x45C
    lui $a1, %hi(D_801E366E)
    lh $a1, %lo(D_801E366E)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    addiu $a2, $s3, 0x480
    lui $a1, %hi(D_801E366E)
    lh $a1, %lo(D_801E366E)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x7C
    ori $a0, $zero, 0xC8
    subu $a0, $a0, $s1
    lui $v1, %hi(D_801E3DF7)
    lb $v1, %lo(D_801E3DF7)($v1)
    lui $a1, %hi(D_801E366E)
    lh $a1, %lo(D_801E366E)($a1)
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
    lui $a2, %hi(D_801E366E)
    lh $a2, %lo(D_801E366E)($a2)
    ori $v0, $zero, 0x30
    sw $v0, 0x10($sp)
    addiu $a2, $a2, 0x5D
.L801D4200:
    jal SetMenuRect
     nop
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    j .L801D4480
     nop
.L801D4218:
    lui $s0, %hi(D_801E3668)
    addiu $s0, $s0, %lo(D_801E3668)
    lh $a0, 0x0($s0)
    lui $v0, %hi(D_801E3E09)
    lb $v0, %lo(D_801E3E09)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801E366A)
    lh $v0, %lo(D_801E366A)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $s1, %hi(D_801E317C)
    addiu $s1, $s1, %lo(D_801E317C)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801E366A)
    lh $a1, %lo(D_801E366A)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s1, -0x318
    lh $v0, 0x0($s0)
    lui $v1, %hi(D_801E366A)
    lh $v1, %lo(D_801E366A)($v1)
    addiu $a0, $v0, 0x8
    lui $v0, %hi(card_states)
    lbu $v0, %lo(card_states)($v0)
    nop
    bne $v0, $zero, .L801D42B4
     addiu $a1, $v1, 0x12
    lui $v0, %hi(D_801E8F3B)
    lbu $v0, %lo(D_801E8F3B)($v0)
    nop
    beq $v0, $zero, .L801D42B8
     addu $a3, $zero, $zero
.L801D42B4:
    ori $a3, $zero, 0x7
.L801D42B8:
    jal DrawMenuTextLow
     nop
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
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    lw $a0, 0x0($s0)
    jal SetPolyFT4
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x60
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x6F
    sh $a1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x54
    sh $v1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x119
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a1, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xEA
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x96
    sb $v1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    sb $v1, 0x24($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $zero, $zero
    jal GetClut
     sb $v1, 0x25($v0)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x380
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addu $a3, $zero, $zero
    jal GetTPage
     sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0x16($v1)
    lw $a1, 0x0($s0)
    jal AddPrim
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x28
    sw $v0, 0x0($s0)
.L801D4480:
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
.L801D4488:
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L801D44EC
     ori $a0, $zero, 0x126
    ori $a1, $zero, 0xB
    lui $a2, %hi(save_texts)
    addiu $a2, $a2, %lo(save_texts)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0x116
    ori $a2, $zero, 0x5
    ori $a3, $zero, 0x56
    ori $s0, $zero, 0x18
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    addiu $a0, $sp, 0x38
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x5
    ori $a3, $zero, 0x16C
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
.L801D44EC:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D4C10
     ori $v0, $zero, 0x1
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    nop
    bne $v1, $v0, .L801D4C10
     nop
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D4C10
     sll $v0, $v1, 2
    lui $at, %hi(D_801D03E8)
    addiu $at, $at, %lo(D_801D03E8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D4548:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D46C8
     andi $v0, $v1, 0x40
    lui $s0, %hi(D_801E3D8B)
    addiu $s0, $s0, %lo(D_801E3D8B)
    lb $v1, 0x0($s0)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D4C10
     nop
    bltz $v1, .L801D4C10
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D46A8
     nop
    jal PlayLoadMenuSound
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
    beq $v0, $zero, .L801D4620
     addiu $a0, $s0, 0x61
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x6
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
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
    j .L801D4698
     sw $v1, 0x30($sp)
.L801D4620:
    addiu $a0, $s0, 0x7
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    ori $v0, $zero, 0x3
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xF
    lui $at, %hi(load_file_read)
    sw $zero, %lo(load_file_read)($at)
    lui $at, %hi(load_unused_flag)
    sw $zero, %lo(load_unused_flag)($at)
    lui $at, %hi(used_save_files)
    sh $zero, %lo(used_save_files)($at)
    lui $at, %hi(load_files_unknown)
    sw $v1, %lo(load_files_unknown)($at)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
.L801D4698:
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D4C10
     nop
.L801D46A8:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E33B0)
    addiu $a0, $a0, %lo(D_801E33B0)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D4C10
     nop
.L801D46C8:
    beq $v0, $zero, .L801D46EC
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x7
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    j .L801D4C10
     nop
.L801D46EC:
    lui $a0, %hi(load_cursors)
    addiu $a0, $a0, %lo(load_cursors)
    j .L801D4C08
     nop
.L801D46FC:
    lui $s0, %hi(D_801E3DA1)
    addiu $s0, $s0, %lo(D_801E3DA1)
    lb $s1, 0x0($s0)
    jal MoveSaveListCursor
     addiu $a0, $s0, -0xF
    lb $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L801D4C10
     nop
    bne $s1, $zero, .L801D4C10
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D4794
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801E3D9D)
    lb $v0, %lo(D_801E3D9D)($v0)
    lui $a0, %hi(D_801E3D94)
    lh $a0, %lo(D_801E3D94)($a0)
    lui $v1, %hi(used_save_files)
    lhu $v1, %lo(used_save_files)($v1)
    addu $v0, $v0, $a0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801D4BF0
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x4
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4C10
     nop
.L801D4794:
    beq $v0, $zero, .L801D4C10
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    j .L801D4C10
     nop
.L801D47B4:
    lui $v0, %hi(load_wait)
    lw $v0, %lo(load_wait)($v0)
    nop
    bne $v0, $zero, .L801D4910
     addiu $v0, $v0, -0x1
    lui $v0, %hi(load_files_unknown)
    lw $v0, %lo(load_files_unknown)($v0)
    nop
    beq $v0, $zero, .L801D480C
     nop
    lui $a0, %hi(D_801E3D8B)
    lb $a0, %lo(D_801E3D8B)($a0)
    lui $at, %hi(load_wait)
    sw $zero, %lo(load_wait)($at)
    lui $at, %hi(load_files_unknown)
    sw $zero, %lo(load_files_unknown)($at)
    jal FindSaveFiles
     nop
    lui $at, %hi(used_save_files)
    sh $v0, %lo(used_save_files)($at)
    j .L801D4C10
     nop
.L801D480C:
    lui $v0, %hi(used_save_files)
    lhu $v0, %lo(used_save_files)($v0)
    lui $a1, %hi(load_file_read)
    lw $a1, %lo(load_file_read)($a1)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D4844
     addu $s1, $zero, $zero
    lui $a0, %hi(D_801E3D8B)
    lb $a0, %lo(D_801E3D8B)($a0)
    jal TryReadSavePreview
     nop
    addu $s1, $v0, $zero
.L801D4844:
    lui $v0, %hi(load_file_read)
    lw $v0, %lo(load_file_read)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(load_file_read)
    sw $v0, %lo(load_file_read)($at)
    beq $s1, $zero, .L801D4884
     nop
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    lui $a0, %hi(D_801E3530)
    addiu $a0, $a0, %lo(D_801E3530)
    jal OpenMenuMessage
     ori $a1, $zero, 0x2
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
.L801D4884:
    lui $v1, %hi(load_file_read)
    lw $v1, %lo(load_file_read)($v1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801D4C10
     ori $v0, $zero, 0xE
    lui $at, %hi(load_file_read)
    sw $v0, %lo(load_file_read)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x2
    j .L801D4C10
     nop
.L801D48C8:
    lui $v1, %hi(load_wait)
    lw $v1, %lo(load_wait)($v1)
    nop
    bne $v1, $zero, .L801D48EC
     addiu $v0, $v1, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    addiu $v0, $v1, -0x1
.L801D48EC:
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4C10
     nop
.L801D48FC:
    lui $v0, %hi(load_wait)
    lw $v0, %lo(load_wait)($v0)
    nop
    beq $v0, $zero, .L801D4920
     addiu $v0, $v0, -0x1
.L801D4910:
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4C10
     nop
.L801D4920:
    lui $a0, %hi(D_801E3D9D)
    lb $a0, %lo(D_801E3D9D)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(isBattlePaused)
    sb $v0, %lo(isBattlePaused)($at)
    lui $v0, %hi(D_801E3D94)
    lh $v0, %lo(D_801E3D94)($v0)
    lui $v1, %hi(D_801E3D8B)
    lb $v1, %lo(D_801E3D8B)($v1)
    nop
    beq $v1, $zero, .L801D4954
     addu $a0, $a0, $v0
    ori $a0, $a0, 0x10
.L801D4954:
    jal ReadSaveFile
     nop
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    bne $s1, $zero, .L801D49DC
     ori $v0, $zero, 0x1
    ori $a0, $zero, 0x10F0
    lui $s0, %hi(savedGame)
    addiu $s0, $s0, %lo(savedGame)
    jal ComputeSaveChecksum
     addiu $a1, $s0, 0x4
    lw $v1, 0x0($s0)
    andi $v0, $v0, 0xFFFF
    beq $v1, $v0, .L801D49B0
     ori $v0, $zero, 0x1
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E3158)
    addiu $a0, $a0, %lo(D_801E3158)
    j .L801D49F8
     addu $a1, $zero, $zero
.L801D49B0:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    lui $a0, %hi(menu_settings)
    lhu $a0, %lo(menu_settings)($a0)
    ori $v0, $zero, 0x2
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
    jal SoundSetSpeakers
     andi $a0, $a0, 0x3
    j .L801D4A00
     nop
.L801D49DC:
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E2E88)
    addiu $a0, $a0, %lo(D_801E2E88)
    addu $a1, $s1, $zero
.L801D49F8:
    jal OpenMenuMessage
     nop
.L801D4A00:
    lui $at, %hi(isBattlePaused)
    sb $zero, %lo(isBattlePaused)($at)
    j .L801D4C10
     nop
.L801D4A10:
    lui $a0, %hi(D_801E3DEC)
    addiu $a0, $a0, %lo(D_801E3DEC)
    jal MenuCursorMove
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D4AE8
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801E3DF7)
    lb $v0, %lo(D_801E3DF7)($v0)
    nop
    bne $v0, $zero, .L801D4AF0
     nop
    lui $v0, %hi(D_801E3D8B)
    lb $v0, %lo(D_801E3D8B)($v0)
    lui $a0, %hi(D_801D03C0)
    addiu $a0, $a0, %lo(D_801D03C0)
    beq $v0, $zero, .L801D4A6C
     nop
    lui $a0, %hi(D_801D03B8)
    addiu $a0, $a0, %lo(D_801D03B8)
.L801D4A6C:
    jal func_80042B60
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D4AD0
     nop
    lui $a0, %hi(D_801E32C0)
    addiu $a0, $a0, %lo(D_801E32C0)
    lui $v1, %hi(D_801E3D8B)
    lb $v1, %lo(D_801E3D8B)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E8F3A)
    addiu $at, $at, %lo(D_801E8F3A)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    j .L801D4C10
     nop
.L801D4AD0:
    lui $a0, %hi(D_801E32F0)
    addiu $a0, $a0, %lo(D_801E32F0)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D4BF0
     nop
.L801D4AE8:
    beq $v0, $zero, .L801D4C10
     nop
.L801D4AF0:
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    j .L801D4C10
     nop
.L801D4B08:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D4C00
     nop
    lui $s1, %hi(D_801E3E09)
    addiu $s1, $s1, %lo(D_801E3E09)
    lb $s0, 0x0($s1)
    nop
    beq $s0, $zero, .L801D4B48
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D4B70
     nop
    j .L801D4C10
     nop
.L801D4B48:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    ori $v0, $zero, 0x1
    lui $at, %hi(new_game_chosen)
    sw $v0, %lo(new_game_chosen)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
    j .L801D4C10
     nop
.L801D4B70:
    lui $v0, %hi(card_states)
    lbu $v0, %lo(card_states)($v0)
    nop
    bne $v0, $zero, .L801D4B98
     nop
    lui $v0, %hi(D_801E8F3B)
    lbu $v0, %lo(D_801E8F3B)($v0)
    nop
    beq $v0, $zero, .L801D4BF0
     nop
.L801D4B98:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x1
    addiu $a0, $s1, -0x89
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    j .L801D4C10
     nop
.L801D4BF0:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    j .L801D4C10
     nop
.L801D4C00:
    lui $a0, %hi(D_801E3DFE)
    addiu $a0, $a0, %lo(D_801E3DFE)
.L801D4C08:
    jal MenuCursorMove
     nop
.L801D4C10:
    lui $v0, %hi(new_game_chosen)
    lw $v0, %lo(new_game_chosen)($v0)
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @table savemenu 801D03C8 D_801D03C8
.section .rodata.D_801D03C8, "a", @progbits
.globl D_801D03C8
D_801D03C8:
    .word .L801D3BA0
    .word .L801D3C8C
    .word .L801D3F00
    .word .L801D3F00
    .word .L801D3FC8
    .word .L801D4480
    .word .L801D4034
    .word .L801D4218

# @table savemenu 801D03E8 D_801D03E8
.section .rodata.D_801D03E8, "a", @progbits
.globl D_801D03E8
D_801D03E8:
    .word .L801D4548
    .word .L801D46FC
    .word .L801D47B4
    .word .L801D48C8
    .word .L801D48FC
    .word .L801D4C10
    .word .L801D4A10
    .word .L801D4B08

# @routine savemenu 801D4C38 CloseLoadScreen
# WHAT IT DOES: Puts the video memory back as it was before the load screen.
# HOW: The party's portraits come back, then the parts that were put aside. The first picture is shown.
# Entry: nothing. Exit: nothing.
.section .text.CloseLoadScreen, "ax", @progbits
.globl CloseLoadScreen
CloseLoadScreen:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PortraitsPutParty
     nop
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesStore
     nop
    lui $a0, %hi(load_palette_backup)
    addiu $a0, $a0, %lo(load_palette_backup)
    jal PartyPalettesLoad
     nop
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
    lui $a0, %hi(load_disp_envs)
    addiu $a0, $a0, %lo(load_disp_envs)
    jal PutDispEnv
     nop
    lui $a0, %hi(load_draw_envs)
    addiu $a0, $a0, %lo(load_draw_envs)
    jal PutDrawEnv
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D4CC0 RunLoadMenu
# WHAT IT DOES: Runs the load screen until a game is loaded or a new one is chosen.
# HOW: It draws one picture while the other is shown and changes them over. At the end it works out the
#      figures of the party.
# Entry: nothing. Exit: 1 if a new game is to begin.
.section .text.RunLoadMenu, "ax", @progbits
.globl RunLoadMenu
RunLoadMenu:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(load_draw_envs)
    addiu $a0, $a0, %lo(load_draw_envs)
    lui $a1, %hi(load_disp_envs)
    addiu $a1, $a1, %lo(load_disp_envs)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal MenuPicturesSetUp
     sw $s0, 0x10($sp)
    lui $at, %hi(load_screen_state)
    sw $zero, %lo(load_screen_state)($at)
    jal StartLoadScreen
     addu $s0, $zero, $zero
    lui $at, %hi(load_picture)
    sw $zero, %lo(load_picture)($at)
.L801D4D00:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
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
    lui $a0, %hi(load_picture)
    lw $a0, %lo(load_picture)($a0)
    lui $v0, %hi(load_draw_lists)
    addiu $v0, $v0, %lo(load_draw_lists)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    lui $at, %hi(load_draw_list)
    sw $a0, %lo(load_draw_list)($at)
    jal ClearOTag
     ori $a1, $zero, 0x1
    lui $a0, %hi(load_draw_list)
    lw $a0, %lo(load_draw_list)($a0)
    jal DrawListSet
     nop
    jal DrawMenuMessageLow
     nop
    jal UpdateLoadScreen
     addu $a0, $s0, $zero
    addu $s2, $v0, $zero
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D4E30
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(load_disp_envs)
    addiu $v0, $v0, %lo(load_disp_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(load_draw_envs)
    addiu $v0, $v0, %lo(load_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(load_draw_list)
    lw $a0, %lo(load_draw_list)($a0)
    jal DrawOTag
     addiu $s0, $s0, 0x1
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(load_picture)
    sw $v0, %lo(load_picture)($at)
    j .L801D4D00
     nop
.L801D4E30:
    jal CloseLoadScreen
     addu $s0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $a0, %hi(D_801E3F00)
    addiu $a0, $a0, %lo(D_801E3F00)
    jal PutDispEnv
     ori $s1, $zero, 0xFF
    lui $a0, %hi(D_801E3E90)
    addiu $a0, $a0, %lo(D_801E3E90)
    jal PutDrawEnv
     nop
.L801D4E60:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s1, .L801D4E8C
     nop
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
.L801D4E8C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D4E60
     nop
    jal UpdatePartyWideBonuses
     nop
    addu $v0, $s2, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
