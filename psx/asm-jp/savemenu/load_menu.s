# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D38B8 DrawSavePreviewLow
# WHAT IT DOES: Draws one saved game of the list: the party, name, level, time, gil and place.
# HOW: It comes from the file's preview. The three windows get the colours of that game. The Japanese release
#      also shows the HP and MP.
# Entry: a number that is not used, how far down it stands, and the file's number. Exit: nothing.
.section .text.DrawSavePreviewLow, "ax", @progbits
.globl DrawSavePreviewLow
DrawSavePreviewLow:
    addiu $sp, $sp, -0x60
    sw $s7, 0x54($sp)
    addu $s7, $a1, $zero
    addu $a0, $a2, $zero
    sw $ra, 0x58($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal GetSavePreview
     sw $s0, 0x38($sp)
    ori $a0, $zero, 0xC0
    addiu $a1, $s7, 0x2E
    addu $s6, $v0, $zero
    addiu $a2, $s6, 0x28
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $s2, $zero, $zero
    addiu $s4, $s7, 0x6
    ori $s3, $zero, 0x30
    addu $s0, $s6, $zero
    ori $s1, $zero, 0x16
.L801D3918:
    lbu $v1, 0x5($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D3998
     sltiu $v0, $v1, 0x5
    bne $v0, $zero, .L801D3938
     addu $a0, $s1, $zero
    j .L801D393C
     sw $s3, 0x10($sp)
.L801D3938:
    sw $zero, 0x10($sp)
.L801D393C:
    lbu $a3, 0x5($s0)
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $a3, $v0
    addu $a1, $s4, $zero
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
.L801D3998:
    addiu $s0, $s0, 0x1
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D3918
     addiu $s1, $s1, 0x34
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s5, $sp, 0x30
    addu $a3, $s5, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    jal MarkMenuPart
     ori $a0, $zero, 0x6
    ori $a0, $zero, 0xB8
    addiu $s0, $s7, 0x8
    addu $a1, $s0, $zero
    addiu $a2, $s6, 0x8
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xEC
    addu $a1, $s0, $zero
    lui $s3, %hi(D_801E3690)
    addiu $s3, $s3, %lo(D_801E3690)
    addu $a2, $s3, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x106
    addu $a1, $s0, $zero
    ori $a3, $zero, 0x2
    lbu $a2, 0x4($s6)
    ori $s2, $zero, 0x7
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0xBC
    addiu $s1, $s7, 0x14
    addu $a1, $s1, $zero
    addiu $a2, $s3, -0x40
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0xD4
    addu $a1, $s1, $zero
    lhu $a2, 0x18($s6)
    ori $a3, $zero, 0x4
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0xF4
    addu $a1, $s1, $zero
    lhu $a2, 0x1A($s6)
    ori $a3, $zero, 0x4
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0xBC
    addiu $s0, $s7, 0x1E
    addu $a1, $s0, $zero
    addiu $a2, $s3, -0x20
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0xDB
    addu $a1, $s0, $zero
    lhu $a2, 0x1C($s6)
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0xFB
    addu $a1, $s0, $zero
    lhu $a2, 0x1E($s6)
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0xF0
    sll $s1, $s1, 16
    sra $a1, $s1, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $s4, $zero, 0x4
    ori $s3, $zero, 0x8
    ori $s1, $zero, 0x1
    sw $s4, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0xF0
    sll $s0, $s0, 16
    sra $a1, $s0, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    sw $s4, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x152
    addiu $s1, $s7, 0xC
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xD5
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    lw $a0, 0x24($s6)
    jal GetHours
     addu $s4, $zero, $zero
    ori $a0, $zero, 0x144
    addiu $s0, $s7, 0xB
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s2, 0x10($sp)
    lw $a0, 0x24($s6)
    lui $s3, %hi(load_frames)
    addiu $s3, $s3, %lo(load_frames)
    jal GetMinutes
     nop
    ori $a0, $zero, 0x159
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0x11C
    addu $a1, $s1, $zero
    lui $s0, %hi(time_and_gil_labels)
    addiu $s0, $s0, %lo(time_and_gil_labels)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x120
    addiu $a1, $s7, 0x19
    sw $s2, 0x10($sp)
    lw $a2, 0x20($s6)
    jal DrawNumberLow
     ori $a3, $zero, 0xA
    ori $a0, $zero, 0x11C
    addiu $a1, $s7, 0x1A
    addiu $a2, $s0, 0xC
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addu $a3, $s5, $zero
    ori $v0, $zero, 0x100
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    jal UseWindowColours
     addiu $a0, $s6, 0x48
.L801D3C00:
    addiu $a0, $sp, 0x28
    jal CopyMenuRect
     addu $a1, $s3, $zero
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    jal MoveMenuRect
     addu $a2, $s7, $zero
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801D3C00
     addiu $s3, $s3, 0x8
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

# @routine savemenu 801D3C64 StartLoadScreen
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
    lui $a0, %hi(D_801E3E62)
    addiu $a0, $a0, %lo(D_801E3E62)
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

# @routine savemenu 801D3D50 UpdateLoadScreen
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
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sltiu $v0, $v1, 0x2
    bne $v0, $zero, .L801D3D84
     sw $s0, 0x50($sp)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D3DA8
     nop
.L801D3D84:
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D3DA8
     nop
    beq $v1, $zero, .L801D3DA8
     nop
    jal CheckMemoryCards
     nop
.L801D3DA8:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    nop
    bne $v1, $zero, .L801D3DDC
     ori $v0, $zero, 0x2
    jal FadeLoadTileStep
     addiu $a0, $zero, -0xF
    bne $v0, $zero, .L801D3E00
     ori $v0, $zero, 0x1
    j .L801D3DF8
     nop
.L801D3DDC:
    bne $v1, $v0, .L801D3E00
     nop
    jal FadeLoadTileStep
     ori $a0, $zero, 0xF
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D3E00
     addiu $v0, $zero, -0x1
.L801D3DF8:
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
.L801D3E00:
    jal IsMenuMessageOpen
     nop
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D461C
     sll $v0, $v1, 2
    lui $at, %hi(D_801D04F4)
    addiu $at, $at, %lo(D_801D04F4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D3E3C:
    lui $s1, %hi(D_801E3634)
    addiu $s1, $s1, %lo(D_801E3634)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801E3DEF)
    lb $v0, %lo(D_801E3DEF)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801E3636)
    lh $v0, %lo(D_801E3636)($v0)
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
    lui $a1, %hi(D_801E3636)
    lh $a1, %lo(D_801E3636)($a1)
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
    lui $a1, %hi(D_801E3636)
    lh $a1, %lo(D_801E3636)($a1)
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
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    j .L801D4614
     nop
.L801D3F28:
    lui $s1, %hi(D_801E3DEF)
    addiu $s1, $s1, %lo(D_801E3DEF)
    lb $v0, 0x0($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D3F6C
     nop
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    j .L801D4614
     nop
.L801D3F6C:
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
    lui $a1, %hi(D_801E3E01)
    lb $a1, %lo(D_801E3E01)($a1)
    ori $a0, $zero, 0x8
    sll $a1, $a1, 6
    jal DrawWindowHand
     ori $a1, $a1, 0x38
    lui $v0, %hi(D_801E3DFE)
    lh $v0, %lo(D_801E3DFE)($v0)
    nop
    bne $v0, $zero, .L801D3FCC
     nop
    ori $s3, $zero, 0x3
.L801D3FCC:
    beq $s3, $zero, .L801D40A4
     addu $s0, $zero, $zero
    addiu $s2, $s1, 0x9
    addu $s1, $zero, $zero
    ori $v1, $zero, 0x3
.L801D3FE0:
    lh $v0, 0x0($s2)
    lui $a0, %hi(used_save_files)
    lw $a0, %lo(used_save_files)($a0)
    addu $v0, $s0, $v0
    sll $v0, $v0, 1
    sllv $v1, $v1, $v0
    and $a0, $a0, $v1
    beq $a0, $zero, .L801D403C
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
    j .L801D4098
     addiu $s0, $s0, 0x1
.L801D403C:
    lui $a2, %hi(D_801E2FA8)
    addiu $a2, $a2, %lo(D_801E2FA8)
    lb $a1, 0xD($s2)
    ori $a3, $zero, 0x6
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x37
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
    lui $a1, %hi(D_801E362C)
    addiu $a1, $a1, %lo(D_801E362C)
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
.L801D4098:
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D3FE0
     ori $v1, $zero, 0x3
.L801D40A4:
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
    lui $v0, %hi(D_801E3DF8)
    lh $v0, %lo(D_801E3DF8)($v0)
    lui $v1, %hi(D_801E3E01)
    lb $v1, %lo(D_801E3E01)($v1)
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
    j .L801D4614
     nop
.L801D4198:
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D41BC
     ori $s2, $zero, 0xE0
    ori $s2, $zero, 0x40
    ori $s1, $zero, 0x20
    j .L801D41C4
     ori $s0, $zero, 0xA0
.L801D41BC:
    ori $s1, $zero, 0x80
    addu $s0, $zero, $zero
.L801D41C4:
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801E3030)
    addiu $a2, $a2, %lo(D_801E3030)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v0, %hi(load_files_unknown)
    lw $v0, %lo(load_files_unknown)($v0)
    nop
    bne $v0, $zero, .L801D4248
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
.L801D4248:
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    ori $a1, $zero, 0x70
    ori $a2, $zero, 0x6D
    j .L801D4394
     ori $a3, $zero, 0x8C
.L801D4260:
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D4614
     nop
    lui $s2, %hi(D_801E2F64)
    addiu $s2, $s2, %lo(D_801E2F64)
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
    j .L801D4394
     addu $a3, $s1, $zero
.L801D42CC:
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
    lui $v0, %hi(D_801E3E5B)
    lb $v0, %lo(D_801E3E5B)($v0)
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
.L801D4394:
    jal SetMenuRect
     nop
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    j .L801D4614
     nop
.L801D43AC:
    lui $s0, %hi(D_801E3634)
    addiu $s0, $s0, %lo(D_801E3634)
    lh $a0, 0x0($s0)
    lui $v0, %hi(D_801E3E6D)
    lb $v0, %lo(D_801E3E6D)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801E3636)
    lh $v0, %lo(D_801E3636)($v0)
    addiu $a1, $a1, 0x6
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $s1, %hi(D_801E32D8)
    addiu $s1, $s1, %lo(D_801E32D8)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801E3636)
    lh $a1, %lo(D_801E3636)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s1, -0x2EC
    lh $v0, 0x0($s0)
    lui $v1, %hi(D_801E3636)
    lh $v1, %lo(D_801E3636)($v1)
    addiu $a0, $v0, 0x8
    lui $v0, %hi(card_states)
    lbu $v0, %lo(card_states)($v0)
    nop
    bne $v0, $zero, .L801D4448
     addiu $a1, $v1, 0x12
    lui $v0, %hi(D_801E8F9F)
    lbu $v0, %lo(D_801E8F9F)($v0)
    nop
    beq $v0, $zero, .L801D444C
     addu $a3, $zero, $zero
.L801D4448:
    ori $a3, $zero, 0x7
.L801D444C:
    jal DrawMenuSignsLow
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
.L801D4614:
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
.L801D461C:
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L801D4680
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
.L801D4680:
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D4DAC
     ori $v0, $zero, 0x1
    lui $v1, %hi(load_screen_state)
    lw $v1, %lo(load_screen_state)($v1)
    nop
    bne $v1, $v0, .L801D4DAC
     nop
    lui $v1, %hi(load_step)
    lw $v1, %lo(load_step)($v1)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801D4DAC
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0514)
    addiu $at, $at, %lo(D_801D0514)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D46DC:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D485C
     andi $v0, $v1, 0x40
    lui $s0, %hi(D_801E3DEF)
    addiu $s0, $s0, %lo(D_801E3DEF)
    lb $v1, 0x0($s0)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D4DAC
     nop
    bltz $v1, .L801D4DAC
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D483C
     nop
    jal PlayLoadMenuSound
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
    beq $v0, $zero, .L801D47B4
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
    j .L801D482C
     sw $v1, 0x30($sp)
.L801D47B4:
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
    sw $zero, %lo(used_save_files)($at)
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
.L801D482C:
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D4DAC
     nop
.L801D483C:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E3494)
    addiu $a0, $a0, %lo(D_801E3494)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D4DAC
     nop
.L801D485C:
    beq $v0, $zero, .L801D4880
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x7
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    j .L801D4DAC
     nop
.L801D4880:
    lui $a0, %hi(load_cursors)
    addiu $a0, $a0, %lo(load_cursors)
    j .L801D4DA4
     nop
.L801D4890:
    lui $s0, %hi(D_801E3E05)
    addiu $s0, $s0, %lo(D_801E3E05)
    lb $s1, 0x0($s0)
    jal MoveSaveListCursor
     addiu $a0, $s0, -0xF
    lb $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L801D4DAC
     nop
    bne $s1, $zero, .L801D4DAC
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D4930
     andi $v0, $v1, 0x40
    lui $a0, %hi(D_801E3E01)
    lb $a0, %lo(D_801E3E01)($a0)
    lui $v0, %hi(D_801E3DF8)
    lh $v0, %lo(D_801E3DF8)($v0)
    lui $v1, %hi(used_save_files)
    lw $v1, %lo(used_save_files)($v1)
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    ori $v0, $zero, 0x3
    sllv $v0, $v0, $a0
    and $v1, $v1, $v0
    beq $v1, $zero, .L801D4D8C
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x4
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4DAC
     nop
.L801D4930:
    beq $v0, $zero, .L801D4DAC
     nop
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    j .L801D4DAC
     nop
.L801D4950:
    lui $v0, %hi(load_wait)
    lw $v0, %lo(load_wait)($v0)
    nop
    bne $v0, $zero, .L801D4AAC
     addiu $v0, $v0, -0x1
    lui $v0, %hi(load_files_unknown)
    lw $v0, %lo(load_files_unknown)($v0)
    nop
    beq $v0, $zero, .L801D49A8
     ori $v1, $zero, 0x3
    lui $a0, %hi(D_801E3DEF)
    lb $a0, %lo(D_801E3DEF)($a0)
    lui $at, %hi(load_wait)
    sw $zero, %lo(load_wait)($at)
    lui $at, %hi(load_files_unknown)
    sw $zero, %lo(load_files_unknown)($at)
    jal FindSaveFiles
     nop
    lui $at, %hi(used_save_files)
    sw $v0, %lo(used_save_files)($at)
    j .L801D4DAC
     nop
.L801D49A8:
    lui $a1, %hi(load_file_read)
    lw $a1, %lo(load_file_read)($a1)
    lui $a0, %hi(used_save_files)
    lw $a0, %lo(used_save_files)($a0)
    sll $v0, $a1, 1
    sllv $v1, $v1, $v0
    and $a0, $a0, $v1
    beq $a0, $zero, .L801D49E0
     addu $s1, $zero, $zero
    lui $a0, %hi(D_801E3DEF)
    lb $a0, %lo(D_801E3DEF)($a0)
    jal TryReadSavePreview
     nop
    addu $s1, $v0, $zero
.L801D49E0:
    lui $v0, %hi(load_file_read)
    lw $v0, %lo(load_file_read)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(load_file_read)
    sw $v0, %lo(load_file_read)($at)
    beq $s1, $zero, .L801D4A20
     nop
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    lui $a0, %hi(D_801E3584)
    addiu $a0, $a0, %lo(D_801E3584)
    jal OpenMenuMessage
     ori $a1, $zero, 0x2
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
.L801D4A20:
    lui $v1, %hi(load_file_read)
    lw $v1, %lo(load_file_read)($v1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801D4DAC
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
    j .L801D4DAC
     nop
.L801D4A64:
    lui $v1, %hi(load_wait)
    lw $v1, %lo(load_wait)($v1)
    nop
    bne $v1, $zero, .L801D4A88
     addiu $v0, $v1, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    addiu $v0, $v1, -0x1
.L801D4A88:
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4DAC
     nop
.L801D4A98:
    lui $v0, %hi(load_wait)
    lw $v0, %lo(load_wait)($v0)
    nop
    beq $v0, $zero, .L801D4ABC
     addiu $v0, $v0, -0x1
.L801D4AAC:
    lui $at, %hi(load_wait)
    sw $v0, %lo(load_wait)($at)
    j .L801D4DAC
     nop
.L801D4ABC:
    lui $a0, %hi(D_801E3E01)
    lb $a0, %lo(D_801E3E01)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(isBattlePaused)
    sb $v0, %lo(isBattlePaused)($at)
    lui $v0, %hi(D_801E3DF8)
    lh $v0, %lo(D_801E3DF8)($v0)
    lui $v1, %hi(D_801E3DEF)
    lb $v1, %lo(D_801E3DEF)($v1)
    nop
    beq $v1, $zero, .L801D4AF0
     addu $a0, $a0, $v0
    ori $a0, $a0, 0x10
.L801D4AF0:
    jal ReadSaveFile
     nop
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    bne $s1, $zero, .L801D4B78
     ori $v0, $zero, 0x1
    ori $a0, $zero, 0x10F0
    lui $s0, %hi(savedGame)
    addiu $s0, $s0, %lo(savedGame)
    jal ComputeSaveChecksum
     addiu $a1, $s0, 0x4
    lw $v1, 0x0($s0)
    andi $v0, $v0, 0xFFFF
    beq $v1, $v0, .L801D4B4C
     ori $v0, $zero, 0x1
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E32B6)
    addiu $a0, $a0, %lo(D_801E32B6)
    j .L801D4B94
     addu $a1, $zero, $zero
.L801D4B4C:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    lui $a0, %hi(menu_settings)
    lhu $a0, %lo(menu_settings)($a0)
    ori $v0, $zero, 0x2
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
    jal SoundSetSpeakers
     andi $a0, $a0, 0x3
    j .L801D4B9C
     nop
.L801D4B78:
    lui $at, %hi(load_step)
    sw $v0, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    lui $a0, %hi(D_801E300E)
    addiu $a0, $a0, %lo(D_801E300E)
    addu $a1, $s1, $zero
.L801D4B94:
    jal OpenMenuMessage
     nop
.L801D4B9C:
    lui $at, %hi(isBattlePaused)
    sb $zero, %lo(isBattlePaused)($at)
    j .L801D4DAC
     nop
.L801D4BAC:
    lui $a0, %hi(D_801E3E50)
    addiu $a0, $a0, %lo(D_801E3E50)
    jal MenuCursorMove
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D4C84
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801E3E5B)
    lb $v0, %lo(D_801E3E5B)($v0)
    nop
    bne $v0, $zero, .L801D4C8C
     nop
    lui $v0, %hi(D_801E3DEF)
    lb $v0, %lo(D_801E3DEF)($v0)
    lui $a0, %hi(D_801D04EC)
    addiu $a0, $a0, %lo(D_801D04EC)
    beq $v0, $zero, .L801D4C08
     nop
    lui $a0, %hi(D_801D04E4)
    addiu $a0, $a0, %lo(D_801D04E4)
.L801D4C08:
    jal func_80042998
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D4C6C
     nop
    lui $a0, %hi(D_801E33FE)
    addiu $a0, $a0, %lo(D_801E33FE)
    lui $v1, %hi(D_801E3DEF)
    lb $v1, %lo(D_801E3DEF)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    j .L801D4DAC
     nop
.L801D4C6C:
    lui $a0, %hi(D_801E341C)
    addiu $a0, $a0, %lo(D_801E341C)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D4D8C
     nop
.L801D4C84:
    beq $v0, $zero, .L801D4DAC
     nop
.L801D4C8C:
    lui $at, %hi(load_step)
    sw $zero, %lo(load_step)($at)
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x4
    j .L801D4DAC
     nop
.L801D4CA4:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D4D9C
     nop
    lui $s1, %hi(D_801E3E6D)
    addiu $s1, $s1, %lo(D_801E3E6D)
    lb $s0, 0x0($s1)
    nop
    beq $s0, $zero, .L801D4CE4
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D4D0C
     nop
    j .L801D4DAC
     nop
.L801D4CE4:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0xD0
    ori $v0, $zero, 0x1
    lui $at, %hi(new_game_chosen)
    sw $v0, %lo(new_game_chosen)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(load_screen_state)
    sw $v0, %lo(load_screen_state)($at)
    j .L801D4DAC
     nop
.L801D4D0C:
    lui $v0, %hi(card_states)
    lbu $v0, %lo(card_states)($v0)
    nop
    bne $v0, $zero, .L801D4D34
     nop
    lui $v0, %hi(D_801E8F9F)
    lbu $v0, %lo(D_801E8F9F)($v0)
    nop
    beq $v0, $zero, .L801D4D8C
     nop
.L801D4D34:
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
    j .L801D4DAC
     nop
.L801D4D8C:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x3
    j .L801D4DAC
     nop
.L801D4D9C:
    lui $a0, %hi(D_801E3E62)
    addiu $a0, $a0, %lo(D_801E3E62)
.L801D4DA4:
    jal MenuCursorMove
     nop
.L801D4DAC:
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

# @table savemenu 801D04F4 D_801D04F4
.section .rodata.D_801D04F4, "a", @progbits
.globl D_801D04F4
D_801D04F4:
    .word .L801D3E3C
    .word .L801D3F28
    .word .L801D4198
    .word .L801D4198
    .word .L801D4260
    .word .L801D4614
    .word .L801D42CC
    .word .L801D43AC

# @table savemenu 801D0514 D_801D0514
.section .rodata.D_801D0514, "a", @progbits
.globl D_801D0514
D_801D0514:
    .word .L801D46DC
    .word .L801D4890
    .word .L801D4950
    .word .L801D4A64
    .word .L801D4A98
    .word .L801D4DAC
    .word .L801D4BAC
    .word .L801D4CA4

# @routine savemenu 801D4DD4 CloseLoadScreen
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

# @routine savemenu 801D4E5C RunLoadMenu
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
.L801D4E9C:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(load_picture)
    lw $v0, %lo(load_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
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
    beq $v1, $v0, .L801D4FC4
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
    j .L801D4E9C
     nop
.L801D4FC4:
    jal CloseLoadScreen
     addu $s0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $a0, %hi(D_801E3F64)
    addiu $a0, $a0, %lo(D_801E3F64)
    jal PutDispEnv
     ori $s1, $zero, 0xFF
    lui $a0, %hi(D_801E3EF4)
    addiu $a0, $a0, %lo(D_801E3EF4)
    jal PutDrawEnv
     nop
.L801D4FF4:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s1, .L801D5020
     nop
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
.L801D5020:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D4FF4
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
