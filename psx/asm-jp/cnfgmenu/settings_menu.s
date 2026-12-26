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
    lui $at, %hi(D_801D1A25)
    addiu $at, $at, %lo(D_801D1A25)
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
    addiu $sp, $sp, -0x40
    ori $a0, $zero, 0x28
    lui $a2, %hi(config_texts)
    addiu $a2, $a2, %lo(config_texts)
    lui $v0, %hi(D_801D2012)
    lh $v0, %lo(D_801D2012)($v0)
    ori $a3, $zero, 0x5
    sw $s2, 0x28($sp)
    ori $s2, $zero, 0x1
    sw $s1, 0x24($sp)
    addiu $s1, $a2, 0x1C
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    addiu $a1, $v0, 0xE
    jal DrawMenuSignsLow
     addiu $s3, $v0, 0x21
.L801D0218:
    ori $a0, $zero, 0x28
    addu $a1, $s3, $s0
    addu $a2, $s1, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0x1C
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x9
    bne $v0, $zero, .L801D0218
     addiu $s0, $s0, 0x12
    ori $a0, $zero, 0x28
    addiu $v0, $s2, -0x1
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addu $a1, $s3, $a1
    lui $s0, %hi(D_801D1DFC)
    addiu $s0, $s0, %lo(D_801D1DFC)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $s2, $zero, $zero
    addiu $s0, $s0, -0x1F8
    ori $s1, $zero, 0xA5
    addu $a0, $s1, $zero
.L801D027C:
    addu $a1, $s3, $zero
    addu $a2, $s0, $zero
    addiu $s0, $s0, 0x1C
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s1, $s1, 0x41
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D027C
     addu $a0, $s1, $zero
    addu $s2, $zero, $zero
    lui $s1, %hi(D_801D1C58)
    addiu $s1, $s1, %lo(D_801D1C58)
    ori $s0, $zero, 0xA5
    addu $a0, $s0, $zero
.L801D02D0:
    addiu $a1, $s3, 0x12
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x1C
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 2
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D02D0
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s1, %hi(D_801D1C90)
    addiu $s1, $s1, %lo(D_801D1C90)
    ori $s0, $zero, 0xA5
    addu $a0, $s0, $zero
.L801D0328:
    addiu $a1, $s3, 0x24
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x1C
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 4
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D0328
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s1, %hi(D_801D1CC8)
    addiu $s1, $s1, %lo(D_801D1CC8)
    ori $s0, $zero, 0xA5
    addu $a0, $s0, $zero
.L801D0380:
    addiu $a1, $s3, 0x36
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x1C
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 6
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D0380
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s1, %hi(D_801D1D1C)
    addiu $s1, $s1, %lo(D_801D1D1C)
    ori $s0, $zero, 0xA5
    addu $a0, $s0, $zero
.L801D03D8:
    addiu $a1, $s3, 0x7E
    addu $a2, $s1, $zero
    addiu $s1, $s1, 0x1C
    lui $a3, %hi(menu_settings)
    lhu $a3, %lo(menu_settings)($a3)
    addiu $s0, $s0, 0x41
    srl $a3, $a3, 8
    andi $a3, $a3, 0x3
    xor $a3, $a3, $s2
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
     andi $a3, $a3, 0x7
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D03D8
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s4, %hi(config_magic_orders)
    addiu $s4, $s4, %lo(config_magic_orders)
    ori $s0, $zero, 0xD5
    addu $a0, $s0, $zero
.L801D0430:
    addiu $a1, $s3, 0x90
    ori $a3, $zero, 0x7
    addiu $s0, $s0, 0x28
    lui $v1, %hi(menu_settings)
    lhu $v1, %lo(menu_settings)($v1)
    lui $s1, %hi(D_801D1E18)
    addiu $s1, $s1, %lo(D_801D1E18)
    srl $v1, $v1, 10
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $s4
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    addiu $s2, $s2, 0x1
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    jal DrawMenuSignsLow
     addu $a2, $a2, $s1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D0430
     addu $a0, $s0, $zero
    ori $a0, $zero, 0xA5
    addiu $s0, $s3, 0x90
    addu $a1, $s0, $zero
    addiu $a2, $s1, 0x70
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xBD
    addu $a1, $s0, $zero
    ori $a3, $zero, 0x1
    addu $s2, $zero, $zero
    addiu $s5, $s1, -0x8C
    ori $s4, $zero, 0x48
    lui $a2, %hi(menu_settings)
    lhu $a2, %lo(menu_settings)($a2)
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    srl $a2, $a2, 10
    andi $a2, $a2, 0x7
    jal DrawNumberZerosLow
     addiu $a2, $a2, 0x1
    addiu $a0, $sp, 0x18
    addiu $v0, $s3, 0x48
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
    addiu $v0, $s3, 0x5A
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
    addiu $v0, $s3, 0x6C
    sh $v0, 0x1A($sp)
    sh $s1, 0x1C($sp)
    sh $s0, 0x1E($sp)
    srl $v1, $v1, 1
    addiu $v1, $v1, 0xB8
    jal DrawRaisedBoxLow
     sh $v1, 0x18($sp)
.L801D0568:
    ori $a0, $zero, 0x9D
    addu $s1, $s3, $s4
    addiu $s0, $s1, 0x2
    addu $a1, $s0, $zero
    addu $a2, $s5, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x144
    addu $a1, $s0, $zero
    addiu $a2, $s5, -0x1C
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    addiu $a0, $sp, 0x18
    ori $v0, $zero, 0xB8
    sh $v0, 0x18($sp)
    ori $v0, $zero, 0x88
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xB
    sh $s1, 0x1A($sp)
    jal DrawRectFrameLow
     sh $v0, 0x1E($sp)
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D0568
     addiu $s4, $s4, 0x12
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
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine cnfgmenu 801D061C ConfigMenuOpen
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
.L801D0740:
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
    bne $v0, $zero, .L801D0740
     nop
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine cnfgmenu 801D078C RunConfigMenu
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
    beq $v1, $v0, .L801D08B4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D081C
     nop
    beq $v1, $zero, .L801D0838
     nop
    j .L801D0E58
     nop
.L801D081C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D0960
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D0C8C
     andi $v0, $fp, 0x2
    j .L801D0E58
     nop
.L801D0838:
    ori $a0, $zero, 0x8
    lui $s0, %hi(D_801D203F)
    addiu $s0, $s0, %lo(D_801D203F)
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
    bne $v1, $zero, .L801D0894
     addiu $v1, $v1, -0x1
    lui $a1, %hi(D_801D2012)
    lh $a1, %lo(D_801D2012)($a1)
    ori $a0, $zero, 0xC
    jal DrawWindowHand
     addiu $a1, $a1, 0x10
    j .L801D0E58
     nop
.L801D0894:
    ori $a0, $zero, 0xC
    lui $a1, %hi(D_801D2012)
    lh $a1, %lo(D_801D2012)($a1)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    j .L801D0950
     addiu $v0, $v0, 0x23
.L801D08B4:
    andi $v0, $fp, 0x2
    beq $v0, $zero, .L801D0910
     nop
    lui $v1, %hi(D_801D203F)
    lb $v1, %lo(D_801D203F)($v1)
    nop
    bne $v1, $zero, .L801D08E8
     addiu $v1, $v1, -0x1
    lui $a1, %hi(D_801D2012)
    lh $a1, %lo(D_801D2012)($a1)
    ori $a0, $zero, 0xC
    j .L801D0908
     addiu $a1, $a1, 0x10
.L801D08E8:
    ori $a0, $zero, 0xC
    lui $a1, %hi(D_801D2012)
    lh $a1, %lo(D_801D2012)($a1)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, 0x25
    addu $a1, $a1, $v0
.L801D0908:
    jal DrawWindowHand
     nop
.L801D0910:
    lui $v0, %hi(D_801D2050)
    lb $v0, %lo(D_801D2050)($v0)
    nop
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2051)
    lb $v0, %lo(D_801D2051)($v0)
    addiu $a0, $a0, 0x8D
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    lui $v0, %hi(D_801D2012)
    lh $v0, %lo(D_801D2012)($v0)
    addiu $a1, $a1, 0x4
.L801D0950:
    jal DrawWindowHand
     addu $a1, $v0, $a1
    j .L801D0E58
     nop
.L801D0960:
    andi $v0, $fp, 0x2
    beq $v0, $zero, .L801D09E0
     ori $a0, $zero, 0xC
    lui $v0, %hi(D_801D203F)
    lb $v0, %lo(D_801D203F)($v0)
    lui $s0, %hi(D_801D2012)
    addiu $s0, $s0, %lo(D_801D2012)
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    lh $v0, 0x0($s0)
    addiu $a1, $a1, 0x10
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $v0, %hi(D_801D2050)
    lb $v0, %lo(D_801D2050)($v0)
    nop
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2051)
    lb $v0, %lo(D_801D2051)($v0)
    addiu $a0, $a0, 0x8D
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    subu $a1, $a1, $v0
    lh $v0, 0x0($s0)
    addiu $a1, $a1, 0x4
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D09E0:
    ori $a0, $zero, 0x93
    addu $s1, $zero, $zero
    lui $v1, %hi(D_801D2063)
    addiu $v1, $v1, %lo(D_801D2063)
    addiu $s5, $v1, -0x13
    lui $v0, %hi(D_801D2012)
    addiu $v0, $v0, %lo(D_801D2012)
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
    lui $v0, %hi(D_801D2010)
    lh $v0, %lo(D_801D2010)($v0)
    lh $s0, 0x0($s7)
    addiu $s4, $v0, 0xAD
    addiu $s3, $s0, 0x23
    addu $a0, $s4, $zero
    jal DrawMenuSignLow
     addu $a1, $s3, $zero
    addu $a0, $s4, $zero
    addiu $a1, $s0, 0x2F
    lui $a2, %hi(D_801D1DC4)
    lbu $a2, %lo(D_801D1DC4)($a2)
    jal DrawMenuSignLow
     ori $a3, $zero, 0x4
    addu $a0, $s4, $zero
    addiu $a1, $s0, 0x3B
    lui $a2, %hi(D_801D1DE0)
    lbu $a2, %lo(D_801D1DE0)($a2)
    jal DrawMenuSignLow
     ori $a3, $zero, 0x1
.L801D0A84:
    addiu $a0, $s4, 0x10
    addu $a1, $s3, $zero
    ori $a3, $zero, 0x3
    addiu $s3, $s3, 0xC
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
    bne $v0, $zero, .L801D0A84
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
    lui $s0, %hi(D_801D2010)
    addiu $s0, $s0, %lo(D_801D2010)
    sw $v0, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(D_801D2012)
    lh $a2, %lo(D_801D2012)($a2)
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
    lui $a2, %hi(D_801D2012)
    lh $a2, %lo(D_801D2012)($a2)
    addiu $a1, $a1, 0xF8
    jal SetMenuRect
     addiu $a2, $a2, 0x7
    lui $v0, %hi(D_801D2051)
    lb $v0, %lo(D_801D2051)($v0)
    lui $a0, %hi(D_801D2050)
    lb $a0, %lo(D_801D2050)($a0)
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
    lui $at, %hi(D_801D2095)
    addiu $at, $at, %lo(D_801D2095)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    lui $at, %hi(D_801D2096)
    addiu $at, $at, %lo(D_801D2096)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    jal DrawColourRect
     addiu $a0, $sp, 0x18
    addiu $a0, $sp, 0x18
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(D_801D2012)
    lh $a2, %lo(D_801D2012)($a2)
    addiu $a1, $a1, 0xF5
    jal SetMenuRect
     addiu $a2, $a2, 0x4
    j .L801D0E50
     nop
.L801D0C8C:
    beq $v0, $zero, .L801D0CC4
     ori $a0, $zero, 0xC
    lui $v0, %hi(D_801D203F)
    lb $v0, %lo(D_801D203F)($v0)
    nop
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    lui $v0, %hi(D_801D2012)
    lh $v0, %lo(D_801D2012)($v0)
    addiu $a1, $a1, 0xA
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D0CC4:
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D0CE8
     ori $a0, $zero, 0x10
    lui $a2, %hi(D_801D1FA0)
    addiu $a2, $a2, %lo(D_801D1FA0)
    j .L801D0CF4
     ori $a1, $zero, 0xB
.L801D0CE8:
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801D1FBC)
    addiu $a2, $a2, %lo(D_801D1FBC)
.L801D0CF4:
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(D_801D2010)
    lh $a0, %lo(D_801D2010)($a0)
    lui $v0, %hi(D_801D2012)
    lh $v0, %lo(D_801D2012)($v0)
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    addiu $s4, $a0, 0x8C
    beq $v1, $zero, .L801D0D40
     addiu $s3, $v0, 0x3
    addiu $a0, $a0, 0x78
    addiu $v0, $v1, -0x1
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addiu $a1, $a1, 0xA
    jal DrawWindowHand
     addu $a1, $s3, $a1
.L801D0D40:
    addu $s1, $zero, $zero
    ori $s0, $zero, 0xA
.L801D0D48:
    addiu $a0, $s4, 0x22
    addu $a1, $s3, $s0
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D0D48
     addiu $s0, $s0, 0x12
    ori $v0, $zero, 0xBB
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s4, $zero
    addu $a2, $s3, $zero
    jal SetMenuRect
     ori $a3, $zero, 0x78
    addiu $s3, $s3, 0x6
    addiu $s4, $s4, 0xA
    addu $s1, $zero, $zero
    lui $s0, %hi(config_button_order)
    addiu $s0, $s0, %lo(config_button_order)
    ori $s5, $zero, 0x4
    addu $s2, $s3, $zero
.L801D0DA4:
    addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    lbu $a2, 0x0($s0)
    jal ButtonDrawPicture
     addiu $s1, $s1, 0x1
    addiu $a0, $s4, 0x2C
    lbu $v0, 0x0($s0)
    addu $a1, $s2, $zero
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal ButtonDrawPicture
     addiu $s2, $s2, 0x12
    addiu $a0, $s4, 0x3E
    addu $a1, $s3, $s5
    ori $a3, $zero, 0x6
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s5, $s5, 0x12
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D1EA4)
    addiu $v0, $v0, %lo(D_801D1EA4)
    jal DrawMenuSignsLow
     addu $a2, $a2, $v0
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D0DA4
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
.L801D0E50:
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
.L801D0E58:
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
    lui $v1, %hi(D_801D2010)
    addiu $v1, $v1, %lo(D_801D2010)
    addiu $s0, $v1, -0x8
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    lh $a1, 0x0($v1)
    lui $a2, %hi(D_801D2012)
    lh $a2, %lo(D_801D2012)($a2)
    addiu $a1, $a1, 0xA5
    jal SetMenuRect
     addiu $a2, $a2, 0x4
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    jal RestoreWindowColours
     nop
.L801D0EE4:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D0EE4
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D19D0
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
    beq $v0, $zero, .L801D19D0
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0F68:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D0FA4
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D19D0
     nop
.L801D0FA4:
    lui $v1, %hi(D_801D203F)
    lb $v1, %lo(D_801D203F)($v1)
    nop
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801D19D0
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0018)
    addiu $at, $at, %lo(D_801D0018)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0FD8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D19D0
     ori $v0, $zero, 0x1
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D19C8
     ori $a0, $zero, 0x1
.L801D1000:
    lui $s1, %hi(menu_settings)
    addiu $s1, $s1, %lo(menu_settings)
    lhu $v0, 0x0($s1)
    nop
    andi $s0, $v0, 0x3
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1064
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1064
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
.L801D1064:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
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
    j .L801D19D0
     nop
.L801D10B8:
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
    beq $v0, $zero, .L801D111C
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x3
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    lui $at, %hi(config_button_row)
    sw $zero, %lo(config_button_row)($at)
    j .L801D19D0
     nop
.L801D111C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1164
     andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1164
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
.L801D1164:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 2
    j .L801D15D4
     andi $v1, $v1, 0xFFF3
.L801D11A8:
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
    beq $v0, $zero, .L801D120C
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D120C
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
.L801D120C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 4
    j .L801D15D4
     andi $v1, $v1, 0xFFCF
.L801D1250:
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
    beq $v0, $zero, .L801D12B0
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D12B0
     ori $a0, $zero, 0x1
    jal PlayConfigMenuSound
     addiu $s0, $s0, 0x1
    addu $s2, $s0, $zero
    lhu $v0, 0x0($s1)
    sll $s0, $s0, 6
    andi $v0, $v0, 0xFF3F
    or $v0, $v0, $s0
    sh $v0, 0x0($s1)
.L801D12B0:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 6
    j .L801D15D4
     andi $v1, $v1, 0xFF3F
.L801D12F4:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1344
     ori $v0, $zero, 0xFF
    lui $s0, %hi(game_settings)
    addiu $s0, $s0, %lo(game_settings)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D1344
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1334
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1334:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D1344:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     nop
    lui $s0, %hi(game_settings)
    addiu $s0, $s0, %lo(game_settings)
    j .L801D1454
     nop
.L801D136C:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D13BC
     ori $v0, $zero, 0xFF
    lui $s0, %hi(battleMessageSpeed)
    addiu $s0, $s0, %lo(battleMessageSpeed)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D13BC
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D13AC
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D13AC:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D13BC:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     nop
    lui $s0, %hi(battleMessageSpeed)
    addiu $s0, $s0, %lo(battleMessageSpeed)
    j .L801D1454
     nop
.L801D13E4:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D1434
     ori $v0, $zero, 0xFF
    lui $s0, %hi(fieldMessageSpeed)
    addiu $s0, $s0, %lo(fieldMessageSpeed)
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801D1434
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1424
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1424:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
.L801D1434:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     nop
    lui $s0, %hi(fieldMessageSpeed)
    addiu $s0, $s0, %lo(fieldMessageSpeed)
.L801D1454:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801D19D0
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1474
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1474:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L801D19D0
     sb $v0, 0x0($s0)
.L801D1488:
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
    beq $v0, $zero, .L801D14EC
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D14EC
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
.L801D14EC:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 8
    j .L801D15D4
     andi $v1, $v1, 0xFCFF
.L801D1530:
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
    beq $v0, $zero, .L801D1594
     addu $s2, $s0, $zero
    andi $v1, $s2, 0xFFFF
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L801D1594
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
.L801D1594:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D19D0
     andi $v0, $s2, 0xFFFF
    beq $v0, $zero, .L801D19D0
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(menu_settings)
    addiu $a0, $a0, %lo(menu_settings)
    addiu $v0, $s2, -0x1
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 10
    andi $v1, $v1, 0xE3FF
.L801D15D4:
    or $v1, $v1, $v0
    j .L801D19D0
     sh $v1, 0x0($a0)
.L801D15E0:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1634
     addu $s1, $zero, $zero
.L801D15F8:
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
    beq $v0, $zero, .L801D17BC
     nop
    j .L801D15F8
     nop
.L801D1634:
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D19D0
     ori $v0, $zero, 0x2
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D19C8
     ori $a0, $zero, 0x1
.L801D1650:
    lui $v0, %hi(D_801D2050)
    lb $v0, %lo(D_801D2050)($v0)
    lui $a0, %hi(D_801D2051)
    lb $a0, %lo(D_801D2051)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $a0, %hi(D_801D2063)
    lb $a0, %lo(D_801D2063)($a0)
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D16B4
     addu $s0, $v1, $a0
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(config_step)
    sw $v0, %lo(config_step)($at)
    j .L801D19D0
     nop
.L801D16B4:
    lui $v1, %hi(heldButtons)
    lhu $v1, %lo(heldButtons)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L801D1728
     ori $v0, $zero, 0xFF
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L801D19D0
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D16F8
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D16F8:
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
    j .L801D19D0
     nop
.L801D1728:
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L801D19D0
     nop
    lui $at, %hi(config_colours)
    addiu $at, $at, %lo(config_colours)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D19D0
     andi $v0, $fp, 0x4
    beq $v0, $zero, .L801D1760
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
.L801D1760:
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
    j .L801D19D0
     nop
.L801D1790:
    lui $v1, %hi(config_pad_pressed)
    lhu $v1, %lo(config_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D17D4
     nop
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D1800
     nop
.L801D17BC:
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(config_step)
    sw $zero, %lo(config_step)($at)
    j .L801D19D0
     nop
.L801D17D4:
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    bne $v0, $zero, .L801D1800
     andi $v0, $v1, 0x800
    beq $v0, $zero, .L801D19D0
     ori $v0, $zero, 0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D19D0
     nop
.L801D1800:
    lui $a0, %hi(config_pad_pressed)
    lhu $a0, %lo(config_pad_pressed)($a0)
    nop
    beq $a0, $zero, .L801D19D0
     nop
    jal ButtonFindPressed
     nop
    andi $v0, $v0, 0xFF
    ori $v1, $zero, 0xFF
    beq $v0, $v1, .L801D1874
     nop
    lui $a0, %hi(config_pad_pressed)
    lhu $a0, %lo(config_pad_pressed)($a0)
    jal ButtonFindPressed
     nop
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    lui $at, %hi(D_801D1A53)
    addiu $at, $at, %lo(D_801D1A53)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L801D19D0
     nop
.L801D1874:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D18C8
     ori $v0, $zero, 0x1
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    beq $v1, $v0, .L801D18C8
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D19D0
     nop
.L801D18C8:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L801D191C
     ori $v0, $zero, 0xA
    lui $v1, %hi(config_button_row)
    lw $v1, %lo(config_button_row)($v1)
    nop
    beq $v1, $v0, .L801D191C
     nop
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(config_button_row)
    lw $v0, %lo(config_button_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(config_button_row)
    sw $v0, %lo(config_button_row)($at)
    j .L801D19D0
     nop
.L801D191C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0xA000
    beq $v0, $zero, .L801D19D0
     addu $a1, $zero, $zero
    addu $s2, $zero, $zero
    lui $a3, %hi(config_needed_uses)
    addiu $a3, $a3, %lo(config_needed_uses)
    ori $a2, $zero, 0x1
.L801D1944:
    addu $s1, $zero, $zero
    andi $v1, $s2, 0xFFFF
    sll $v0, $v1, 2
    addu $v0, $v0, $a3
    lw $a0, 0x0($v0)
    sllv $v1, $a2, $v1
.L801D195C:
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    bne $a0, $v0, .L801D197C
     nop
    or $a1, $a1, $v1
.L801D197C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801D195C
     nop
    addiu $s2, $s2, 0x1
    andi $v0, $s2, 0xFFFF
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L801D1944
     ori $v0, $zero, 0x7
    bne $a1, $v0, .L801D19C8
     ori $a0, $zero, 0x3
    jal PlayConfigMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(config_button_row)
    sw $zero, %lo(config_button_row)($at)
    lui $at, %hi(config_step)
    sw $zero, %lo(config_step)($at)
    j .L801D19D0
     nop
.L801D19C8:
    jal PlayConfigMenuSound
     nop
.L801D19D0:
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
    .word .L801D0F68
    .word .L801D15E0
    .word .L801D1650
    .word .L801D1790
    .word .L801D19D0

# @table cnfgmenu 801D0018 D_801D0018
.section .rodata.D_801D0018, "a", @progbits
.globl D_801D0018
D_801D0018:
    .word .L801D0FD8
    .word .L801D1000
    .word .L801D10B8
    .word .L801D11A8
    .word .L801D1250
    .word .L801D12F4
    .word .L801D136C
    .word .L801D13E4
    .word .L801D1488
    .word .L801D1530

# @routine cnfgmenu 801D1A18 ConfigMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ConfigMenuClose, "ax", @progbits
.globl ConfigMenuClose
ConfigMenuClose:
    jr $ra
     nop
