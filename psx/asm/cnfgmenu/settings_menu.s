# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine cnfgmenu 801D0080 SoundSetSpeakers
# WHAT IT DOES: Tells the sound driver how to use the two speakers.
# HOW: Each setting has a command of its own. The driver is called for any other number too.
# Entry: 0 mono, 1 stereo, 2 wide. Exit: nothing.
.section .text.SoundSetSpeakers, "ax", @progbits
.globl SoundSetSpeakers
SoundSetSpeakers:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801D00D0
     sw $ra, 0x10($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D00AC
     nop
    beq $a0, $zero, .L801D00C0
     ori $v0, $zero, 0x81
    j .L801D0100
     nop
.L801D00AC:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D00E4
     ori $v0, $zero, 0x82
    j .L801D0100
     nop
.L801D00C0:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    j .L801D00F0
     ori $v0, $zero, 0x81
.L801D00D0:
    ori $v0, $zero, 0x80
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    j .L801D00F0
     ori $v0, $zero, 0x80
.L801D00E4:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x82
.L801D00F0:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
.L801D0100:
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine cnfgmenu 801D0118 ButtonFindPressed
# WHAT IT DOES: Finds the button that was pressed.
# HOW: The lowest of the twelve bits that are not directions.
# Entry: the buttons, one bit each. Exit: the number of the button, 255 for none.
.section .text.ButtonFindPressed, "ax", @progbits
.globl ButtonFindPressed
ButtonFindPressed:
    addu $v1, $zero, $zero
    andi $a0, $a0, 0xFFFF
    srav $v0, $a0, $v1
.L801D0124:
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D0144
     andi $v0, $v1, 0xFF
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D0124
     srav $v0, $a0, $v1
    ori $v0, $zero, 0xFF
.L801D0144:
    jr $ra
     nop

# @routine cnfgmenu 801D014C ButtonDrawPicture
# WHAT IT DOES: Draws the picture of a button.
# HOW: The table says where in the menus' picture it lies and which palette it has.
# Entry: the place, the button's number. Exit: nothing.
.section .text.ButtonDrawPicture, "ax", @progbits
.globl ButtonDrawPicture
ButtonDrawPicture:
    addiu $sp, $sp, -0x30
    sll $a2, $a2, 1
    ori $v0, $zero, 0x10
    sll $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a0, $a0, 16
    sw $ra, 0x28($sp)
    lui $at, %hi(button_pictures)
    addiu $at, $at, %lo(button_pictures)
    addu $at, $at, $a2
    lbu $a3, 0x0($at)
    lui $at, %hi(D_801D1AAD)
    addiu $at, $at, %lo(D_801D1AAD)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    sra $a1, $a1, 16
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sw $zero, 0x1C($sp)
    andi $a2, $a3, 0x3
    sll $a2, $a2, 4
    srl $a3, $a3, 2
    sll $a3, $a3, 4
    addiu $a2, $a2, 0x60
    addiu $a3, $a3, 0x40
    jal DrawMenuSpriteLow
     sw $v1, 0x18($sp)
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine cnfgmenu 801D01C8 DrawConfigOptionsLow
# WHAT IT DOES: Draws the ten settings with their choices.
# HOW: The choice that holds is white, the others grey. The three speeds are boxes on a bar. The choices
#      for the turn gauge have places of their own in the Japanese release; in the American one each
#      stands behind the one before it.
# Entry: nothing. Exit: nothing.
.section .text.DrawConfigOptionsLow, "ax", @progbits
.globl DrawConfigOptionsLow
DrawConfigOptionsLow:
    addiu $sp, $sp, -0x48
    ori $a0, $zero, 0x28
    lui $a2, %hi(config_texts)
    addiu $a2, $a2, %lo(config_texts)
    lui $v0, %hi(D_801D24AA)
    lh $v0, %lo(D_801D24AA)($v0)
    ori $a3, $zero, 0x5
    sw $s5, 0x34($sp)
    ori $s5, $zero, 0x1
    sw $s1, 0x24($sp)
    addiu $s1, $a2, 0x30
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    addiu $a1, $v0, 0xE
    jal DrawMenuTextLow
     addiu $s6, $v0, 0x21
.L801D0224:
    ori $a0, $zero, 0x28
    addu $a1, $s6, $s0
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0x30
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x9
    bne $v0, $zero, .L801D0224
     addiu $s0, $s0, 0x12
    ori $a0, $zero, 0x28
    addiu $v0, $s5, -0x1
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addu $a1, $s6, $a1
    lui $s0, %hi(D_801D2118)
    addiu $s0, $s0, %lo(D_801D2118)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $s5, $zero, $zero
    addiu $s0, $s0, -0x360
    ori $s1, $zero, 0xA5
    addu $a0, $s1, $zero
.L801D0288:
    addu $a1, $s6, $zero
    addu $a2, $s0, $zero
    addiu $s0, $s0, 0x30
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s1, $s1, 0x41
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s5
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801D0288
     addu $a0, $s1, $zero
    addu $s5, $zero, $zero
    lui $s1, %hi(D_801D1E48)
    addiu $s1, $s1, %lo(D_801D1E48)
    ori $s0, $zero, 0xA5
    addu $a0, $s0, $zero
.L801D02DC:
    addiu $a1, $s6, 0x12
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x30
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 2
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s5
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801D02DC
     addu $a0, $s0, $zero
    addu $s5, $zero, $zero
    lui $s1, %hi(D_801D1EA8)
    addiu $s1, $s1, %lo(D_801D1EA8)
    ori $s0, $zero, 0xA5
.L801D0330:
    addu $a0, $s0, $zero
    addiu $a1, $s6, 0x24
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x30
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 4
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s5
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801D0330
     ori $a0, $zero, 0xA5
    addiu $s4, $s6, 0x36
    addu $a1, $s4, $zero
    lui $s1, %hi(D_801D1F08)
    addiu $s1, $s1, %lo(D_801D1F08)
    addu $a2, $s1, $zero
    addu $s5, $zero, $zero
    addiu $fp, $s1, 0x90
    lui $s3, %hi(menu_settings)
    addiu $s3, $s3, %lo(menu_settings)
    lhu $a3, 0x0($s3)
    ori $s7, $zero, 0xA5
    srl $a3, $a3, 6
    andi $a3, $a3, 0x3
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    jal GetTextWidthLow
     addu $a0, $s1, $zero
    addu $s0, $v0, $zero
    addiu $a0, $s0, 0xAF
    addu $a1, $s4, $zero
    addiu $s2, $s1, 0x30
    lhu $a3, 0x0($s3)
    addu $a2, $s2, $zero
    srl $a3, $a3, 6
    andi $a3, $a3, 0x3
    xori $a3, $a3, 0x1
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    jal GetTextWidthLow
     addu $a0, $s2, $zero
    addu $s0, $s0, $v0
    addiu $a0, $s0, 0xB9
    addu $a1, $s4, $zero
    lhu $a3, 0x0($s3)
    addiu $a2, $s1, 0x60
    srl $a3, $a3, 6
    andi $a3, $a3, 0x3
    xori $a3, $a3, 0x2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addu $a0, $s7, $zero
.L801D0434:
    addiu $a1, $s6, 0x7E
    addu $a2, $fp, $zero
    addiu $fp, $fp, 0x30
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s7, $s7, 0x41
    srl $a3, $a3, 8
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s5
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801D0434
     addu $a0, $s7, $zero
    addu $s5, $zero, $zero
    lui $s2, %hi(config_magic_orders)
    addiu $s2, $s2, %lo(config_magic_orders)
    ori $s0, $zero, 0xBD
    addu $a0, $s0, $zero
.L801D048C:
    addiu $a1, $s6, 0x90
    ori $a3, $zero, 0x7
    addiu $s0, $s0, 0x34
    lui $v1, %hi(menu_settings)
    lhu $v1, %lo(menu_settings)($v1)
    lui $s1, %hi(D_801D2148)
    addiu $s1, $s1, %lo(D_801D2148)
    srl $v1, $v1, 10
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $s2
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    addiu $s5, $s5, 0x1
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 4
    jal DrawMenuTextLow
     addu $a2, $a2, $s1
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L801D048C
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x95
    addiu $a1, $s6, 0x90
    addiu $a2, $s1, 0xC0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a0, $sp, 0x18
    addu $s5, $zero, $zero
    addiu $s3, $s1, -0xF0
    ori $s2, $zero, 0x48
    addiu $v0, $s6, 0x48
    ori $s1, $zero, 0x8
    sh $v0, 0x1A($sp)
    lui $v0, %hi(game_settings)
    lbu $v0, %lo(game_settings)($v0)
    ori $s0, $zero, 0xB
    sh $s1, 0x1C($sp)
    sh $s0, 0x1E($sp)
    srl $v0, $v0, 1
    addiu $v0, $v0, 0xB8
    jal DrawRaisedBoxLow
     sh $v0, 0x18($sp)
    addiu $a0, $sp, 0x18
    lui $v1, %hi(battleMessageSpeed)
    lbu $v1, %lo(battleMessageSpeed)($v1)
    addiu $v0, $s6, 0x5A
    sh $v0, 0x1A($sp)
    sh $s1, 0x1C($sp)
    sh $s0, 0x1E($sp)
    srl $v1, $v1, 1
    addiu $v1, $v1, 0xB8
    jal DrawRaisedBoxLow
     sh $v1, 0x18($sp)
    addiu $a0, $sp, 0x18
    lui $v1, %hi(fieldMessageSpeed)
    lbu $v1, %lo(fieldMessageSpeed)($v1)
    addiu $v0, $s6, 0x6C
    sh $v0, 0x1A($sp)
    sh $s1, 0x1C($sp)
    sh $s0, 0x1E($sp)
    srl $v1, $v1, 1
    addiu $v1, $v1, 0xB8
    jal DrawRaisedBoxLow
     sh $v1, 0x18($sp)
.L801D0594:
    ori $a0, $zero, 0x9D
    addu $s0, $s6, $s2
    addiu $s0, $s0, 0x2
    addu $a1, $s0, $zero
    addu $a2, $s3, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x144
    addu $a1, $s0, $zero
    addiu $a2, $s3, -0x30
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L801D0594
     addiu $s2, $s2, 0x12
    addu $s5, $zero, $zero
    ori $s3, $zero, 0xB8
    ori $s2, $zero, 0x88
    ori $s1, $zero, 0xB
    ori $s0, $zero, 0x48
.L801D05E8:
    addiu $a0, $sp, 0x18
    addu $v0, $s6, $s0
    sh $s3, 0x18($sp)
    sh $v0, 0x1A($sp)
    sh $s2, 0x1C($sp)
    jal DrawRectFrameLow
     sh $s1, 0x1E($sp)
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L801D05E8
     addiu $s0, $s0, 0x12
    ori $a0, $zero, 0xAD
    addiu $a1, $s6, 0x92
    ori $a3, $zero, 0x1
    lui $a2, %hi(menu_settings)
    lhu $a2, %lo(menu_settings)($a2)
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    srl $a2, $a2, 10
    andi $a2, $a2, 0x7
    jal DrawNumberZerosLow
     addiu $a2, $a2, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0x100
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine cnfgmenu 801D069C ConfigMenuOpen
# WHAT IT DOES: Opens the Config menu.
# HOW: It sets the four cursors and takes a copy of the windows' colours to work on.
# Entry: nothing. Exit: nothing.
.section .text.ConfigMenuOpen, "ax", @progbits
.globl ConfigMenuOpen
ConfigMenuOpen:
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    lui $s1, %hi(config_cursors)
    addiu $s1, $s1, %lo(config_cursors)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $s0, 0x40($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x48($sp)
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
    addiu $a0, $s1, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s1, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x3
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
    addiu $a0, $s1, 0x36
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addu $v1, $zero, $zero
    lui $at, %hi(config_step)
    sw $zero, %lo(config_step)($at)
.L801D07C0:
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D07C0
     nop
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine cnfgmenu 801D080C RunConfigMenu
# WHAT IT DOES: One picture of the Config menu: draws all of it and does what the buttons ask.
# HOW: What is drawn first lies on top, so the settings and the windows come last. The small window
#      has the colours that are being mixed; they are taken over when the corners are left with
#      cross. Start opens the list of button uses. Left or right leaves it, but only when the three
#      uses in config_needed_uses each lie on some button.
# Entry: the number of the picture; a cursor that waits blinks with it. Exit: nothing.
.section .text.RunConfigMenu, "ax", @progbits
.globl RunConfigMenu
RunConfigMenu:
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
    jal PadReadBoth
     sw $s0, 0x38($sp)
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    lui $v1, %hi(config_pad_before)
    lhu $v1, %lo(config_pad_before)($v1)
    lui $at, %hi(config_pad_held)
    sh $v0, %lo(config_pad_held)($at)
    xor $v1, $v1, $v0
    and $v0, $v0, $v1
    lui $at, %hi(config_pad_pressed)
    sh $v0, %lo(config_pad_pressed)($at)
    jal DrawMenuTitleLow
     nop
    lui $v1, %hi(config_step)
    lw $v1, %lo(config_step)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0934
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D089C
     nop
    beq $v1, $zero, .L801D08B8
     nop
    j .L801D0EE0
     nop
.L801D089C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D09E0
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D0D0C
     andi $v0, $fp, 0x2
    j .L801D0EE0
     nop
.L801D08B8:
    ori $a0, $zero, 0x8
    lui $s0, %hi(D_801D24D7)
    addiu $s0, $s0, %lo(D_801D24D7)
    lb $a1, 0x0($s0)
    ori $a2, $zero, 0x8
    jal GetKernelText
     addiu $a1, $a1, 0x37
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lb $v1, 0x0($s0)
    nop
    bne $v1, $zero, .L801D0914
     addiu $v1, $v1, -0x1
    lui $a1, %hi(D_801D24AA)
    lh $a1, %lo(D_801D24AA)($a1)
    ori $a0, $zero, 0xC
    jal DrawWindowHand
     addiu $a1, $a1, 0x10
    j .L801D0EE0
     nop
.L801D0914:
    ori $a0, $zero, 0xC
    lui $a1, %hi(D_801D24AA)
    lh $a1, %lo(D_801D24AA)($a1)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    j .L801D09D0
     addiu $v0, $v0, 0x23
.L801D0934:
    andi $v0, $fp, 0x2
    beq $v0, $zero, .L801D0990
     nop
    lui $v1, %hi(D_801D24D7)
    lb $v1, %lo(D_801D24D7)($v1)
    nop
    bne $v1, $zero, .L801D0968
     addiu $v1, $v1, -0x1
    lui $a1, %hi(D_801D24AA)
    lh $a1, %lo(D_801D24AA)($a1)
    ori $a0, $zero, 0xC
    j .L801D0988
     addiu $a1, $a1, 0x10
.L801D0968:
    ori $a0, $zero, 0xC
    lui $a1, %hi(D_801D24AA)
    lh $a1, %lo(D_801D24AA)($a1)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, 0x25
    addu $a1, $a1, $v0
.L801D0988:
    jal DrawWindowHand
     nop
.L801D0990:
    lui $v0, %hi(D_801D24E8)
    lb $v0, %lo(D_801D24E8)($v0)
    nop
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D24E9)
    lb $v0, %lo(D_801D24E9)($v0)
    addiu $a0, $a0, 0x8D
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    lui $v0, %hi(D_801D24AA)
    lh $v0, %lo(D_801D24AA)($v0)
    addiu $a1, $a1, 0x4
.L801D09D0:
    jal DrawWindowHand
     addu $a1, $v0, $a1
    j .L801D0EE0
     nop
.L801D09E0:
    andi $v0, $fp, 0x2
    beq $v0, $zero, .L801D0A60
     ori $a0, $zero, 0xC
    lui $v0, %hi(D_801D24D7)
    lb $v0, %lo(D_801D24D7)($v0)
    lui $s0, %hi(D_801D24AA)
    addiu $s0, $s0, %lo(D_801D24AA)
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    lh $v0, 0x0($s0)
    addiu $a1, $a1, 0x10
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $v0, %hi(D_801D24E8)
    lb $v0, %lo(D_801D24E8)($v0)
    nop
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D24E9)
    lb $v0, %lo(D_801D24E9)($v0)
    addiu $a0, $a0, 0x8D
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    subu $a1, $a1, $v0
    lh $v0, 0x0($s0)
    addiu $a1, $a1, 0x4
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D0A60:
    ori $a0, $zero, 0x93
    addu $s1, $zero, $zero
    lui $v1, %hi(D_801D24FB)
    addiu $v1, $v1, %lo(D_801D24FB)
    addiu $s5, $v1, -0x13
    lui $v0, %hi(D_801D24AA)
    addiu $v0, $v0, %lo(D_801D24AA)
    addu $s7, $v0, $zero
    addiu $s6, $sp, 0x20
    lb $v0, 0x0($v1)
    ori $s2, $zero, 0x21
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lh $v0, 0x0($s7)
    addiu $a1, $a1, 0x24
    jal DrawWindowHand
     addu $a1, $v0, $a1
    ori $a3, $zero, 0x2
    lui $a2, %hi(config_colour_letters)
    lbu $a2, %lo(config_colour_letters)($a2)
    lui $v0, %hi(D_801D24A8)
    lh $v0, %lo(D_801D24A8)($v0)
    lh $s0, 0x0($s7)
    addiu $s3, $v0, 0xAD
    addiu $s4, $s0, 0x23
    addu $a0, $s3, $zero
    jal DrawMenuSignLow
     addu $a1, $s4, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x2F
    lui $a2, %hi(D_801D247E)
    lbu $a2, %lo(D_801D247E)($a2)
    jal DrawMenuSignLow
     ori $a3, $zero, 0x4
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x3B
    lui $a2, %hi(D_801D2484)
    lbu $a2, %lo(D_801D2484)($a2)
    jal DrawMenuSignLow
     ori $a3, $zero, 0x1
.L801D0B04:
    addiu $a0, $s3, 0x10
    addu $a1, $s4, $zero
    ori $a3, $zero, 0x3
    addiu $s4, $s4, 0xC
    lui $t0, %hi(config_colours)
    addiu $t0, $t0, %lo(config_colours)
    lb $v0, 0x1($s5)
    lb $a2, 0x0($s5)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    addu $v1, $v1, $v0
    addu $v1, $v1, $s1
    addu $v1, $v1, $t0
    lbu $a2, 0x0($v1)
    ori $v0, $zero, 0x7
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    addu $a0, $s6, $zero
    lui $t0, %hi(config_colours)
    addiu $t0, $t0, %lo(config_colours)
    lb $v0, 0x1($s5)
    lb $a1, 0x0($s5)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    addu $v1, $v1, $v0
    addu $v1, $v1, $s1
    addiu $s1, $s1, 0x1
    addu $v1, $v1, $t0
    lhu $v0, 0x0($s7)
    lbu $v1, 0x0($v1)
    ori $t0, $zero, 0xB
    sh $t0, 0x26($sp)
    addu $v0, $v0, $s2
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x8
    srl $v1, $v1, 1
    addiu $v1, $v1, 0xD5
    sh $v0, 0x24($sp)
    jal DrawRaisedBoxLow
     sh $v1, 0x20($sp)
    addu $a0, $s6, $zero
    ori $v0, $zero, 0xD5
    sh $v0, 0x20($sp)
    ori $v0, $zero, 0x88
    lhu $v1, 0x0($s7)
    ori $t0, $zero, 0xB
    sh $v0, 0x24($sp)
    sh $t0, 0x26($sp)
    addu $v1, $v1, $s2
    jal DrawRectFrameLow
     sh $v1, 0x22($sp)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0B04
     addiu $s2, $s2, 0xC
    sh $zero, 0x20($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addu $a3, $s6, $zero
    ori $v0, $zero, 0x100
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    addiu $a0, $sp, 0x18
    ori $a3, $zero, 0xC0
    ori $v0, $zero, 0x2B
    lui $s0, %hi(D_801D24A8)
    addiu $s0, $s0, %lo(D_801D24A8)
    sw $v0, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(D_801D24AA)
    lh $a2, %lo(D_801D24AA)($a2)
    addiu $a1, $a1, 0xA5
    jal SetMenuRect
     addiu $a2, $a2, 0x1D
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    addiu $a0, $sp, 0x18
    ori $a3, $zero, 0x1A
    ori $v0, $zero, 0x12
    sw $v0, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(D_801D24AA)
    lh $a2, %lo(D_801D24AA)($a2)
    addiu $a1, $a1, 0xF8
    jal SetMenuRect
     addiu $a2, $a2, 0x7
    lui $v0, %hi(D_801D24E9)
    lb $v0, %lo(D_801D24E9)($v0)
    lui $a0, %hi(D_801D24E8)
    lb $a0, %lo(D_801D24E8)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_801D252D)
    addiu $at, $at, %lo(D_801D252D)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    lui $at, %hi(D_801D252E)
    addiu $at, $at, %lo(D_801D252E)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    jal DrawColourRect
     addiu $a0, $sp, 0x18
    addiu $a0, $sp, 0x18
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(D_801D24AA)
    lh $a2, %lo(D_801D24AA)($a2)
    addiu $a1, $a1, 0xF5
    jal SetMenuRect
     addiu $a2, $a2, 0x4
    j .L801D0ED8
     nop
.L801D0D0C:
    beq $v0, $zero, .L801D0D44
     ori $a0, $zero, 0xC
    lui $v0, %hi(D_801D24D7)
    lb $v0, %lo(D_801D24D7)($v0)
    nop
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    lui $v0, %hi(D_801D24AA)
    lh $v0, %lo(D_801D24AA)($v0)
    addiu $a1, $a1, 0xA
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D0D44:
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D0D68
     ori $a0, $zero, 0x10
    lui $a2, %hi(D_801D23E8)
    addiu $a2, $a2, %lo(D_801D23E8)
    j .L801D0D74
     ori $a1, $zero, 0xB
.L801D0D68:
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801D2418)
    addiu $a2, $a2, %lo(D_801D2418)
.L801D0D74:
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(D_801D24A8)
    lh $a0, %lo(D_801D24A8)($a0)
    lui $v0, %hi(D_801D24AA)
    lh $v0, %lo(D_801D24AA)($v0)
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    addiu $s3, $a0, 0x8C
    beq $v1, $zero, .L801D0DC0
     addiu $s4, $v0, 0x3
    addiu $a0, $a0, 0x78
    addiu $v0, $v1, -0x1
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addiu $a1, $a1, 0xA
    jal DrawWindowHand
     addu $a1, $s4, $a1
.L801D0DC0:
    addu $s1, $zero, $zero
    ori $s0, $zero, 0xA
.L801D0DC8:
    addiu $a0, $s3, 0x22
    addu $a1, $s4, $s0
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D0DC8
     addiu $s0, $s0, 0x12
    ori $v0, $zero, 0xBB
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s3, $zero
    addu $a2, $s4, $zero
    jal SetMenuRect
     ori $a3, $zero, 0x78
    addiu $s4, $s4, 0x6
    addiu $s3, $s3, 0xA
    addu $s1, $zero, $zero
    ori $s6, $zero, 0x100
    lui $s0, %hi(config_button_order)
    addiu $s0, $s0, %lo(config_button_order)
    ori $s5, $zero, 0x4
    addu $s2, $s4, $zero
.L801D0E28:
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    lbu $a2, 0x0($s0)
    jal ButtonDrawPicture
     addiu $s1, $s1, 0x1
    addiu $a0, $s3, 0x2C
    lbu $v0, 0x0($s0)
    addu $a1, $s2, $zero
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal ButtonDrawPicture
     addiu $s2, $s2, 0x12
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addiu $a3, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $s6, 0x24($sp)
    jal DrawModeAdd
     sh $s6, 0x26($sp)
    addiu $a0, $s3, 0x3E
    addu $a1, $s4, $s5
    addiu $a1, $a1, -0x2
    ori $a3, $zero, 0x6
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s5, $s5, 0x12
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 4
    lui $v0, %hi(D_801D2238)
    addiu $v0, $v0, %lo(D_801D2238)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D0E28
     nop
.L801D0ED8:
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
.L801D0EE0:
    jal DrawConfigOptionsLow
     addu $s1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0xFF
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    jal SaveWindowColours
     nop
    lui $a0, %hi(config_colours)
    addiu $a0, $a0, %lo(config_colours)
    jal UseWindowColours
     nop
    addiu $a0, $sp, 0x18
    ori $a3, $zero, 0x40
    lui $v1, %hi(D_801D24A8)
    addiu $v1, $v1, %lo(D_801D24A8)
    addiu $s0, $v1, -0x8
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    lh $a1, 0x0($v1)
    lui $a2, %hi(D_801D24AA)
    lh $a2, %lo(D_801D24AA)($a2)
    addiu $a1, $a1, 0xA5
    jal SetMenuRect
     addiu $a2, $a2, 0x4
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    jal RestoreWindowColours
     nop
.L801D0F6C:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D0F6C
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1A58
     nop
    lui $v0, %hi(config_step)
    lw $v0, %lo(config_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(config_cursors)
    addiu $v0, $v0, %lo(config_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $v1, %hi(config_step)
    lw $v1, %lo(config_step)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D1A58
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0FF0:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D102C
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D1A58
     nop
.L801D102C:
    lui $v1, %hi(D_801D24D7)
    lb $v1, %lo(D_801D24D7)($v1)
    nop
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801D1A58
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0018)
    addiu $at, $at, %lo(D_801D0018)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1060:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1A58
     ori $v0, $zero, 0x1
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D1A50
     ori $a0, $zero, 0x1
.L801D1088:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D10EC
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D10EC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v1, $s0, 0x1
    addu $s2, $v1, $zero
    lhu $v0, 0x0($s1)
    addu $a0, $s2, $zero
    andi $v0, $v0, 0xFFFC
    or $v0, $v0, $v1
    jal SoundSetSpeakers
     sh $v0, 0x0($s1)
.L801D10EC:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v0, $s2, -0x1
    lui $a1, %hi(menu_settings)
    addiu $a1, $a1, %lo(menu_settings)
    lhu $v1, 0x0($a1)
    andi $a0, $v0, 0xFFFF
    andi $v1, $v1, 0xFFFC
    or $v1, $v1, $v0
    jal SoundSetSpeakers
     sh $v1, 0x0($a1)
    j .L801D1A58
     nop
.L801D1140:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    srl $v0, $v0, 2
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D11A4
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x3
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    lui $at, %hi(config_button_row)
    sw $zero, %lo(config_button_row)($at)
    j .L801D1A58
     nop
.L801D11A4:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D11EC
     andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D11EC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v1, $s0, 0x1
    addu $s2, $v1, $zero
    lhu $v0, 0x0($s1)
    sll $v1, $v1, 2
    andi $v0, $v0, 0xFFF3
    or $v0, $v0, $v1
    sh $v0, 0x0($s1)
.L801D11EC:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 2
    j .L801D165C
     andi $v1, $v1, 0xFFF3
.L801D1230:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    srl $v0, $v0, 4
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1294
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1294
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v1, $s0, 0x1
    addu $s2, $v1, $zero
    lhu $v0, 0x0($s1)
    sll $v1, $v1, 4
    andi $v0, $v0, 0xFFCF
    or $v0, $v0, $v1
    sh $v0, 0x0($s1)
.L801D1294:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 4
    j .L801D165C
     andi $v1, $v1, 0xFFCF
.L801D12D8:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    srl $v0, $v0, 6
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1338
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1338
     ori $a0, $zero, 0x1
    jal PlayConfigMenuSound
     addiu $s0, $s0, 0x1
    addu $s2, $s0, $zero
    lhu $v0, 0x0($s1)
    sll $s0, $s0, 6
    andi $v0, $v0, 0xFF3F
    or $v0, $v0, $s0
    sh $v0, 0x0($s1)
.L801D1338:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 6
    j .L801D165C
     andi $v1, $v1, 0xFF3F
.L801D137C:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D13CC
     ori $v0, $zero, 0xFF
    lui $s0, %hi(game_settings)
    addiu $s0, $s0, %lo(game_settings)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D13CC
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D13BC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D13BC:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D13CC:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     nop
    lui $s0, %hi(game_settings)
    addiu $s0, $s0, %lo(game_settings)
    j .L801D14DC
     nop
.L801D13F4:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1444
     ori $v0, $zero, 0xFF
    lui $s0, %hi(battleMessageSpeed)
    addiu $s0, $s0, %lo(battleMessageSpeed)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D1444
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1434
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1434:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D1444:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     nop
    lui $s0, %hi(battleMessageSpeed)
    addiu $s0, $s0, %lo(battleMessageSpeed)
    j .L801D14DC
     nop
.L801D146C:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D14BC
     ori $v0, $zero, 0xFF
    lui $s0, %hi(fieldMessageSpeed)
    addiu $s0, $s0, %lo(fieldMessageSpeed)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D14BC
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D14AC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D14AC:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D14BC:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     nop
    lui $s0, %hi(fieldMessageSpeed)
    addiu $s0, $s0, %lo(fieldMessageSpeed)
.L801D14DC:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801D1A58
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D14FC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D14FC:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L801D1A58
     sb $v0, 0x0($s0)
.L801D1510:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    srl $v0, $v0, 8
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1574
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1574
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v1, $s0, 0x1
    addu $s2, $v1, $zero
    lhu $v0, 0x0($s1)
    sll $v1, $v1, 8
    andi $v0, $v0, 0xFCFF
    or $v0, $v0, $v1
    sh $v0, 0x0($s1)
.L801D1574:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 8
    j .L801D165C
     andi $v1, $v1, 0xFCFF
.L801D15B8:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    srl $v0, $v0, 10
    andi $s0, $v0, 0x7
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D161C
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L801D161C
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    addiu $v1, $s0, 0x1
    addu $s2, $v1, $zero
    lhu $v0, 0x0($s1)
    sll $v1, $v1, 10
    andi $v0, $v0, 0xE3FF
    or $v0, $v0, $v1
    sh $v0, 0x0($s1)
.L801D161C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D1A58
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D1A58
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 10
    andi $v1, $v1, 0xE3FF
.L801D165C:
    or $v1, $v1, $v0
    j .L801D1A58
     sh $v1, 0x0($a0)
.L801D1668:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D16BC
     addu $s1, $zero, $zero
.L801D1680:
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xC
    beq $v0, $zero, .L801D1844
     nop
    j .L801D1680
     nop
.L801D16BC:
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1A58
     ori $v0, $zero, 0x2
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D1A50
     ori $a0, $zero, 0x1
.L801D16D8:
    lui $v0, %hi(D_801D24E8)
    lb $v0, %lo(D_801D24E8)($v0)
    lui $a0, %hi(D_801D24E9)
    lb $a0, %lo(D_801D24E9)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $a0, %hi(D_801D24FB)
    lb $a0, %lo(D_801D24FB)($a0)
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D173C
     addu $s0, $v1, $a0
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D1A58
     nop
.L801D173C:
    lui $v1, %hi(heldButtons)
    lhu $v1, %lo(heldButtons)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L801D17B0
     ori $v0, $zero, 0xFF
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D1A58
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1780
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1780:
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L801D1A58
     nop
.L801D17B0:
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L801D1A58
     nop
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D1A58
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D17E8
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D17E8:
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L801D1A58
     nop
.L801D1818:
    lui $v1, %hi(config_pad_pressed)
    lhu $v1, %lo(config_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D185C
     nop
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D1888
     nop
.L801D1844:
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(config_step)
    sw $zero, %lo(config_step)($at)
    j .L801D1A58
     nop
.L801D185C:
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D1888
     andi $v0, $v1, 0x800
    beq $v0, $zero, .L801D1A58
     ori $v0, $zero, 0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D1A58
     nop
.L801D1888:
    lui $a0, %hi(config_pad_pressed)
    lhu $a0, %lo(config_pad_pressed)($a0)
    nop
    beq $a0, $zero, .L801D1A58
     nop
    jal ButtonFindPressed
     nop
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L801D18FC
     nop
    lui $a0, %hi(config_pad_pressed)
    lhu $a0, %lo(config_pad_pressed)($a0)
    jal ButtonFindPressed
     nop
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    lui $at, %hi(D_801D1ADB)
    addiu $at, $at, %lo(D_801D1ADB)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L801D1A58
     nop
.L801D18FC:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D1950
     ori $v0, $zero, 0x1
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    beq $v1, $v0, .L801D1950
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D1A58
     nop
.L801D1950:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L801D19A4
     ori $v0, $zero, 0xA
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    beq $v1, $v0, .L801D19A4
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D1A58
     nop
.L801D19A4:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0xA000
    beq $v0, $zero, .L801D1A58
     addu $a1, $zero, $zero
    addu $s2, $zero, $zero
    lui $a3, %hi(config_needed_uses)
    addiu $a3, $a3, %lo(config_needed_uses)
    ori $a2, $zero, 0x1
.L801D19CC:
    addu $s1, $zero, $zero
    andi $v1, $s2, 0xFFFF
    sll $v0, $v1, 2
    addu $v0, $v0, $a3
    lw $a0, 0x0($v0)
    sllv $v1, $a2, $v1
.L801D19E4:
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    bne $a0, $v0, .L801D1A04
     nop
    or $a1, $a1, $v1
.L801D1A04:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801D19E4
     nop
    addiu $s2, $s2, 0x1
    andi $v0, $s2, 0xFFFF
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L801D19CC
     ori $v0, $zero, 0x7
    bne $a1, $v0, .L801D1A50
     ori $a0, $zero, 0x3
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(config_button_row)
    sw $zero, %lo(config_button_row)($at)
    lui $at, %hi(config_step)
    sw $zero, %lo(config_step)($at)
    j .L801D1A58
     nop
.L801D1A50:
    jal PlayConfigMenuSound
     nop
.L801D1A58:
    lui $v0, %hi(config_pad_held)
    lhu $v0, %lo(config_pad_held)($v0)
    nop
    lui $at, %hi(config_pad_before)
    sh $v0, %lo(config_pad_before)($at)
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

# @table cnfgmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D0FF0
    .word .L801D1668
    .word .L801D16D8
    .word .L801D1818
    .word .L801D1A58

# @table cnfgmenu 801D0018 D_801D0018
.section .rodata.D_801D0018, "a", @progbits
.globl D_801D0018
D_801D0018:
    .word .L801D1060
    .word .L801D1088
    .word .L801D1140
    .word .L801D1230
    .word .L801D12D8
    .word .L801D137C
    .word .L801D13F4
    .word .L801D146C
    .word .L801D1510
    .word .L801D15B8

# @routine cnfgmenu 801D1AA0 ConfigMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ConfigMenuClose, "ax", @progbits
.globl ConfigMenuClose
ConfigMenuClose:
    jr $ra
     nop
