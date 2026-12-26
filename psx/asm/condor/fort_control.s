# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A93A0 OpenFortOrders
# WHAT IT DOES: Opens the menu of orders for the chosen unit.
# HOW: Writes its health, puts the hand on the first line, dims the map and lists the orders. The original has this both
#      as a routine and copied into the last routine of this file.
# Entry: nothing. Exit: 1 while the units are placed, else 0; fort_cursor_mode is 2 when the menu is open.
.section .text.OpenFortOrders, "ax", @progbits
.globl OpenFortOrders
OpenFortOrders:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A94A0
     sw $ra, 0x10($sp)
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A94A0
     addu $v0, $zero, $zero
    jal UpdateFortUnitHealth
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    addiu $v0, $zero, -0x8
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
    lui $at, %hi(fort_order_line)
    sh $zero, %lo(fort_order_line)($at)
    lui $at, %hi(fort_order_hand_x_copy)
    sh $v0, %lo(fort_order_hand_x_copy)($at)
    lui $at, %hi(fort_order_hand_x)
    sh $v0, %lo(fort_order_hand_x)($at)
    lui $at, %hi(fort_order_top_y)
    sh $a1, %lo(fort_order_top_y)($at)
    lui $at, %hi(fort_answer_y)
    sh $a1, %lo(fort_answer_y)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800A946C
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800A9478
     ori $v0, $zero, 0x2
.L800A946C:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
.L800A9478:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    jal ListFortOrders
     nop
    addu $v0, $zero, $zero
.L800A94A0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800A94B0 CheckFortPlaceToHire
# WHAT IT DOES: Finds out whether a unit can be hired at the cursor.
# HOW: It cannot while something else goes on, on a chosen unit, with twenty units on the field, or behind the line,
#      which lies at 672 as long as the units are placed. At last the place itself must be free and have ground.
# Entry: nothing. Exit: 0 and fort_target_allowed is 1 when it can, else 1.
.section .text.CheckFortPlaceToHire, "ax", @progbits
.globl CheckFortPlaceToHire
CheckFortPlaceToHire:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    addiu $sp, $sp, -0x20
    bne $v0, $zero, .L800A95AC
     sw $ra, 0x18($sp)
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800A95B0
     ori $v0, $zero, 0x1
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800A95B0
     ori $v0, $zero, 0x1
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800A95AC
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    bne $v1, $v0, .L800A9538
     nop
    lui $v0, %hi(D_8012C3A6)
    lh $v0, %lo(D_8012C3A6)($v0)
    nop
    slti $v0, $v0, 0x2A0
    bne $v0, $zero, .L800A9558
     addiu $v0, $zero, -0x28
    j .L800A95B0
     ori $v0, $zero, 0x1
.L800A9538:
    lui $v0, %hi(D_8012C3A6)
    lh $v0, %lo(D_8012C3A6)($v0)
    lui $v1, %hi(fort_place_limit)
    lw $v1, %lo(fort_place_limit)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A95AC
     addiu $v0, $zero, -0x28
.L800A9558:
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x400
    lui $v1, %hi(fort_cursor)
    lhu $v1, %lo(fort_cursor)($v1)
    addu $a0, $zero, $zero
    sh $v1, 0x10($sp)
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal IsFortPlaceBlocked
     sh $v0, 0x12($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A95AC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_target_allowed)
    sh $v0, %lo(fort_target_allowed)($at)
    j .L800A95B0
     addu $v0, $zero, $zero
.L800A95AC:
    ori $v0, $zero, 0x1
.L800A95B0:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800A95C0 DropFortChoice
# WHAT IT DOES: Drops the choice of a unit.
# HOW: Also sets two numbers back that nothing in the program is known to read. The original has this both as a routine
#      and copied into the last routine of this file.
# Entry: nothing. Exit: chosen_fort_unit is -1.
.section .text.DropFortChoice, "ax", @progbits
.globl DropFortChoice
DropFortChoice:
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(fort_no_choice_first)
    sw $v0, %lo(fort_no_choice_first)($at)
    lui $at, %hi(fort_no_choice_second)
    sw $zero, %lo(fort_no_choice_second)($at)
    jr $ra
     nop

# @routine condor 800A95E8 OpenFortHelp
# WHAT IT DOES: Shows the picture of help in the place of the map.
# HOW: Ends the sounds, keeps the view, and copies the part of the map in the video memory and its palette to memory. The
#      palette goes black and three frames are drawn. With the screen off the help and its palette are loaded, and
#      three more frames are drawn with it before the screen is turned on.
# Entry: nothing. Exit: fort_state is the state of help.
.section .text.OpenFortHelp, "ax", @progbits
.globl OpenFortHelp
OpenFortHelp:
    addiu $sp, $sp, -0x228
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
    sw $ra, 0x220($sp)
    sw $s3, 0x21C($sp)
    sw $s2, 0x218($sp)
    sw $s1, 0x214($sp)
    sw $s0, 0x210($sp)
    sll $v0, $v1, 16
.L800A960C:
    sra $v0, $v0, 15
    addu $v0, $v0, $a0
    sh $zero, 0x0($v0)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A960C
     sll $v0, $v1, 16
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0x2B
    ori $s0, $zero, 0x40
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     ori $s3, $zero, 0x1F0
    ori $v0, $zero, 0x28
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     ori $s2, $zero, 0x100
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     ori $s1, $zero, 0x1
    lui $s0, %hi(fort_picture_area)
    addiu $s0, $s0, %lo(fort_picture_area)
    addu $a0, $s0, $zero
    lui $a1, 0x8015
    lui $v1, %hi(fort_view_x)
    lhu $v1, %lo(fort_view_x)($v1)
    lui $a2, %hi(fort_view_y)
    lhu $a2, %lo(fort_view_y)($a2)
    ori $v0, $zero, 0x140
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0xDC
    lui $at, %hi(D_8012AF3E)
    sh $zero, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    lui $at, %hi(fort_kept_view_x)
    sh $v1, %lo(fort_kept_view_x)($at)
    lui $at, %hi(fort_kept_view_y)
    sh $a2, %lo(fort_kept_view_y)($at)
    jal StoreImage
     ori $a1, $a1, 0x220
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x8015
    sh $zero, 0x0($s0)
    lui $at, %hi(D_8012AF3E)
    sh $s3, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s1, %lo(D_8012AF42)($at)
    jal StoreImage
     ori $a1, $a1, 0x14
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $s3, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s1, %lo(D_8012AF42)($at)
    jal LoadImage
     addiu $a1, $sp, 0x10
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F8
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A97B8:
    addiu $v1, $s0, 0x4
.L800A97BC:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A97BC
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A97B8
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F8
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A9828:
    addiu $v1, $s0, 0x4
.L800A982C:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A982C
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A9828
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F8
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
.L800A9894:
    addu $a0, $zero, $zero
    addiu $v1, $s0, 0x4
.L800A989C:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A989C
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A9894
     nop
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    ori $v0, $zero, 0xE
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $s0, %hi(fort_picture_area)
    addiu $s0, $s0, %lo(fort_picture_area)
    addu $a0, $s0, $zero
    lui $a1, 0x8016
    ori $v0, $zero, 0x6
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    ori $v0, $zero, 0x140
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0xDC
    lui $at, %hi(fort_view_x)
    sh $zero, %lo(fort_view_x)($at)
    lui $at, %hi(D_8012AF3E)
    sh $zero, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x8220
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x8016
    ori $v0, $zero, 0x1F0
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x8014
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F0
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0xA0
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A99C8:
    addiu $v1, $s0, 0x4
.L800A99CC:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A99CC
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A99C8
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F0
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0xA0
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A9A38:
    addiu $v1, $s0, 0x4
.L800A9A3C:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A9A3C
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A9A38
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    jal GetClut
     ori $a1, $zero, 0x1F0
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0xA0
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A9AA8:
    addiu $v1, $s0, 0x4
.L800A9AAC:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A9AAC
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A9AA8
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    jal VSync
     addu $a0, $zero, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    lw $ra, 0x220($sp)
    lw $s3, 0x21C($sp)
    lw $s2, 0x218($sp)
    lw $s1, 0x214($sp)
    lw $s0, 0x210($sp)
    addiu $sp, $sp, 0x228
    jr $ra
     nop

# @routine condor 800A9B20 ControlFortBattle
# WHAT IT DOES: Reads the buttons and does what they say in the battle.
# HOW: Arrows repeat after 10 frames and then every 4. A state other than the battle itself takes the buttons for itself.
#      A notice is answered with a walk to its unit or closed. Else the buttons work by what the cursor is used for:
#      choosing a unit or a place, going through the menu of orders, or aiming an order. Then come the buttons for
#      looking round, for help and for the speed, which has two pairs. At last the camera is set for the drawing.
# Entry: the view matrix; the second one is not used. Exit: how the battle was ended, or 0.
.section .text.ControlFortBattle, "ax", @progbits
.globl ControlFortBattle
ControlFortBattle:
    addiu $sp, $sp, -0x50
    sw $s3, 0x44($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal PadReadBoth
     sw $s0, 0x38($sp)
    lui $v1, %hi(last_fort_buttons)
    lw $v1, %lo(last_fort_buttons)($v1)
    lui $a0, %hi(fort_way_out)
    lw $a0, %lo(fort_way_out)($a0)
    lui $at, %hi(fort_buttons_held)
    sw $v0, %lo(fort_buttons_held)($at)
    lui $at, %hi(last_fort_buttons)
    sw $v0, %lo(last_fort_buttons)($at)
    lui $at, %hi(fort_buttons_repeated)
    sw $zero, %lo(fort_buttons_repeated)($at)
    xor $v1, $v0, $v1
    and $a1, $v1, $v0
    sltu $v1, $zero, $a0
    subu $v1, $zero, $v1
    and $s4, $a0, $v1
    andi $v1, $v0, 0xF00F
    lui $at, %hi(fort_buttons_pressed)
    sw $a1, %lo(fort_buttons_pressed)($at)
    beq $v1, $zero, .L800A9BE8
     andi $v0, $a1, 0xF00F
    beq $v0, $zero, .L800A9BAC
     ori $v0, $zero, 0xA
    lui $at, %hi(fort_button_wait)
    sh $v0, %lo(fort_button_wait)($at)
    lui $at, %hi(fort_buttons_repeated)
    sw $a1, %lo(fort_buttons_repeated)($at)
.L800A9BAC:
    lui $v0, %hi(fort_button_wait)
    lhu $v0, %lo(fort_button_wait)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_button_wait)
    sh $v0, %lo(fort_button_wait)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A9BF4
     ori $v0, $zero, 0x3
    lui $at, %hi(fort_button_wait)
    sh $v0, %lo(fort_button_wait)($at)
    lui $at, %hi(fort_buttons_repeated)
    sw $v1, %lo(fort_buttons_repeated)($at)
    j .L800A9BF4
     nop
.L800A9BE8:
    ori $v0, $zero, 0xA
    lui $at, %hi(fort_button_wait)
    sh $v0, %lo(fort_button_wait)($at)
.L800A9BF4:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    beq $v0, $zero, .L800A9C18
     nop
    jal RunFortState
     nop
    j .L800AB584
     nop
.L800A9C18:
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    beq $v0, $zero, .L800A9F24
     nop
    lui $v1, %hi(fort_buttons_pressed)
    lw $v1, %lo(fort_buttons_pressed)($v1)
    nop
    andi $v0, $v1, 0xA0
    beq $v0, $zero, .L800A9EB0
     andi $v0, $v1, 0x20
    beq $v0, $zero, .L800A9C5C
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_skips_orders)
    sh $zero, %lo(fort_skips_orders)($at)
    j .L800A9C64
     nop
.L800A9C5C:
    lui $at, %hi(fort_skips_orders)
    sh $v0, %lo(fort_skips_orders)($at)
.L800A9C64:
    lui $v0, %hi(fort_notice_unit)
    lh $v0, %lo(fort_notice_unit)($v0)
    lui $a0, %hi(fort_cursor)
    lh $a0, %lo(fort_cursor)($a0)
    lui $a1, %hi(D_8012C3A6)
    lh $a1, %lo(D_8012C3A6)($a1)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    addu $v1, $v1, $v0
    lh $v0, 0x48($v1)
    lh $v1, 0x4A($v1)
    subu $a0, $v0, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $a0, %lo(fort_walk_left_x)($at)
    bgez $a0, .L800A9CE8
     subu $v1, $v1, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800A9CE8:
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800A9D0C
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800A9D0C:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A9DA4
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800A9D48
     nop
    j .L800A9D74
     ori $v0, $zero, 0x1
.L800A9D48:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A9D58
     nop
    break 7
.L800A9D58:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A9D70
     lui $at, 0x8000
    bne $v0, $at, .L800A9D70
     nop
    break 6
.L800A9D70:
    mflo $v0
.L800A9D74:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800A9E14
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800A9E14
     nop
.L800A9DA4:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800A9DC0
     nop
    j .L800A9DEC
     ori $v0, $zero, 0x1
.L800A9DC0:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A9DD0
     nop
    break 7
.L800A9DD0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A9DE8
     lui $at, 0x8000
    bne $v0, $at, .L800A9DE8
     nop
    break 6
.L800A9DE8:
    mflo $v0
.L800A9DEC:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800A9E14
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A9E14:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800A9E40
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A9E40:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800A9E6C
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A9E6C:
    lui $v1, %hi(fort_step_x)
    lw $v1, %lo(fort_step_x)($v1)
    lui $a0, %hi(fort_step_y)
    lw $a0, %lo(fort_step_y)($a0)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_steps_limit)
    sh $v0, %lo(fort_cursor_steps_limit)($at)
    lui $at, %hi(fort_walk_step_x)
    sw $v1, %lo(fort_walk_step_x)($at)
    lui $at, %hi(fort_walk_step_y)
    sw $a0, %lo(fort_walk_step_y)($at)
.L800A9EB0:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x50
    beq $v0, $zero, .L800AB584
     ori $v0, $zero, 0x1
    lui $a1, %hi(chosen_fort_unit)
    lh $a1, %lo(chosen_fort_unit)($a1)
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(fort_notice)
    sh $zero, %lo(fort_notice)($at)
    jal SetFortUnitTitle
     nop
    j .L800AB584
     nop
.L800A9F24:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AA530
     ori $s2, $zero, 0x2
    lui $s0, %hi(fort_cursor_mode)
    lw $s0, %lo(fort_cursor_mode)($s0)
    nop
    beq $s0, $s2, .L800AA290
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L800A9F68
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L800AA330
     addiu $s1, $zero, -0x1
    j .L800AA530
     nop
.L800A9F68:
    ori $v0, $zero, 0x3
    bne $s0, $v0, .L800AA530
     nop
    lui $v0, %hi(fort_target_allowed)
    lhu $v0, %lo(fort_target_allowed)($v0)
    nop
    beq $v0, $zero, .L800AA26C
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    ori $s1, $zero, 0x1
    lui $at, %hi(fort_target_allowed)
    sh $zero, %lo(fort_target_allowed)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $at, %hi(fort_list_answer)
    sh $zero, %lo(fort_list_answer)($at)
    jal GiveFortOrder
     nop
    lui $v0, %hi(fort_list_answer)
    lh $v0, %lo(fort_list_answer)($v0)
    nop
    beq $v0, $s2, .L800AA530
     addiu $v0, $zero, -0x1
    lui $a0, %hi(fort_target)
    lh $a0, %lo(fort_target)($a0)
    lui $v1, %hi(fort_cursor)
    lh $v1, %lo(fort_cursor)($v1)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_paused)
    sh $v0, %lo(fort_paused)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(fort_target_mark_time)
    sh $v0, %lo(fort_target_mark_time)($at)
    ori $v0, $zero, 0xFFF8
    lui $at, %hi(D_8010BCB2)
    sh $v0, %lo(D_8010BCB2)($at)
    ori $v0, $zero, 0xFFE7
    lui $at, %hi(D_8010BCB4)
    sh $v0, %lo(D_8010BCB4)($at)
    subu $v0, $v1, $a0
    lui $a0, %hi(D_8012C3AE)
    lh $a0, %lo(D_8012C3AE)($a0)
    lui $v1, %hi(D_8012C3A6)
    lh $v1, %lo(D_8012C3A6)($v1)
    ori $a1, $zero, 0x100
    lui $at, %hi(fort_no_choice_first)
    sw $a1, %lo(fort_no_choice_first)($at)
    lui $at, %hi(fort_no_choice_second)
    sw $zero, %lo(fort_no_choice_second)($at)
    lui $at, %hi(fort_state)
    sw $s0, %lo(fort_state)($at)
    lui $at, %hi(fort_cursor_mode)
    sw $s1, %lo(fort_cursor_mode)($at)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
    bgez $v0, .L800AA09C
     subu $v0, $zero, $v0
    lui $at, %hi(fort_walk_goes_left)
    sw $s1, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800AA09C:
    subu $v0, $v1, $a0
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
    bgez $v0, .L800AA0C0
     subu $v0, $zero, $v0
    lui $at, %hi(fort_walk_goes_up)
    sw $s1, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800AA0C0:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800AA160
     sll $v0, $a0, 8
    lui $at, %hi(fort_step_x)
    sw $a1, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800AA104
     nop
    lui $at, %hi(fort_step_y)
    sw $s1, %lo(fort_step_y)($at)
    j .L800AA13C
     nop
.L800AA104:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AA114
     nop
    break 7
.L800AA114:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AA12C
     lui $at, 0x8000
    bne $v0, $at, .L800AA12C
     nop
    break 6
.L800AA12C:
    mflo $v0
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AA13C:
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800AA1D4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800AA1D4
     nop
.L800AA160:
    lui $at, %hi(fort_step_y)
    sw $a1, %lo(fort_step_y)($at)
    bne $v0, $zero, .L800AA180
     nop
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
    j .L800AA1B8
     nop
.L800AA180:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AA190
     nop
    break 7
.L800AA190:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AA1A8
     lui $at, 0x8000
    bne $v0, $at, .L800AA1A8
     nop
    break 6
.L800AA1A8:
    mflo $v0
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA1B8:
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800AA1D4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA1D4:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800AA200
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA200:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800AA22C
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AA22C:
    lui $v1, %hi(fort_step_x)
    lw $v1, %lo(fort_step_x)($v1)
    lui $a0, %hi(fort_step_y)
    lw $a0, %lo(fort_step_y)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_steps_limit)
    sh $v0, %lo(fort_cursor_steps_limit)($at)
    lui $at, %hi(fort_walk_step_x)
    sw $v1, %lo(fort_walk_step_x)($at)
    lui $at, %hi(fort_walk_step_y)
    sw $a0, %lo(fort_walk_step_y)($at)
    j .L800AA530
     nop
.L800AA26C:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    j .L800AA528
     nop
.L800AA290:
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0x2B
    ori $s0, $zero, 0x40
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x28
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    jal ChooseFortOrder
     nop
    j .L800AA530
     nop
.L800AA330:
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    beq $v0, $s1, .L800AA4CC
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(fort_cursor)
    addiu $a0, $a0, %lo(fort_cursor)
    jal FindFortUnitsAt
     nop
    lui $a0, %hi(found_fort_unit_count)
    lh $a0, %lo(found_fort_unit_count)($a0)
    nop
    beq $a0, $zero, .L800AA530
     nop
    bne $a0, $s0, .L800AA4BC
     nop
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800AA530
     nop
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    nop
    beq $v0, $a0, .L800AA530
     nop
    beq $v1, $s1, .L800AA530
     nop
    jal UpdateFortUnitHealth
     nop
    addiu $v0, $zero, -0x8
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $s2, %lo(fort_cursor_mode)($at)
    lui $at, %hi(fort_order_line)
    sh $zero, %lo(fort_order_line)($at)
    lui $at, %hi(fort_order_hand_x_copy)
    sh $v0, %lo(fort_order_hand_x_copy)($at)
    lui $at, %hi(fort_order_hand_x)
    sh $v0, %lo(fort_order_hand_x)($at)
    lui $at, %hi(fort_order_top_y)
    sh $a1, %lo(fort_order_top_y)($at)
    lui $at, %hi(fort_answer_y)
    sh $a1, %lo(fort_answer_y)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800AA484
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800AA490
     ori $v0, $zero, 0x2
.L800AA484:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
.L800AA490:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    jal ListFortOrders
     nop
    j .L800AA530
     nop
.L800AA4BC:
    jal RunFortUnitList
     nop
    j .L800AA530
     nop
.L800AA4CC:
    lui $v1, %hi(fort_target_allowed)
    lhu $v1, %lo(fort_target_allowed)($v1)
    ori $v0, $zero, 0xC0
    lui $at, %hi(fort_limit_glow)
    sh $v0, %lo(fort_limit_glow)($at)
    beq $v1, $zero, .L800AA508
     ori $v0, $zero, 0x2B
    lui $v0, %hi(fort_hire_request)
    lhu $v0, %lo(fort_hire_request)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_hire_request)
    sh $v0, %lo(fort_hire_request)($at)
    j .L800AA530
     nop
.L800AA508:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
.L800AA528:
    jal RunSoundCommand
     nop
.L800AA530:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AA98C
     ori $s0, $zero, 0x1
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    nop
    bne $v0, $s0, .L800AA6B0
     ori $s1, $zero, 0x2
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(fort_paused)
    sh $a1, %lo(fort_paused)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800AA604
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800AA60C
     nop
.L800AA604:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800AA60C:
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    lui $a1, 0x8019
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    ori $v1, $zero, 0x10
    lui $at, %hi(fort_answer_y)
    sh $v1, %lo(fort_answer_y)($at)
    lui $at, %hi(D_8012AF42)
    sh $v1, %lo(D_8012AF42)($at)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    addiu $v0, $v0, 0x30
    addiu $v1, $v1, 0x5C
    lui $at, %hi(D_8010BC42)
    sh $v0, %lo(D_8010BC42)($at)
    lui $at, %hi(D_8010BC44)
    sh $v1, %lo(D_8010BC44)($at)
    jal LoadImage
     ori $a1, $a1, 0x6840
    addiu $a0, $zero, -0x1
    jal SetFortUnitTitle
     addu $a1, $zero, $zero
    j .L800AA98C
     nop
.L800AA6B0:
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    nop
    beq $v1, $s1, .L800AA6D4
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AA72C
     ori $v0, $zero, 0x2B
    j .L800AA99C
     slti $v0, $v1, 0x2
.L800AA6D4:
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $s0, %lo(fort_cursor_mode)($at)
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    j .L800AA98C
     nop
.L800AA72C:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(fort_target)
    lh $v1, %lo(fort_target)($v1)
    lui $v0, %hi(fort_cursor)
    lh $v0, %lo(fort_cursor)($v0)
    lui $a0, %hi(D_8012C3AE)
    lh $a0, %lo(D_8012C3AE)($a0)
    subu $v0, $v0, $v1
    lui $v1, %hi(D_8012C3A6)
    lh $v1, %lo(D_8012C3A6)($v1)
    lui $at, %hi(fort_state)
    sw $s1, %lo(fort_state)($at)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
    bgez $v0, .L800AA7C0
     subu $v0, $zero, $v0
    lui $at, %hi(fort_walk_goes_left)
    sw $s0, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800AA7C0:
    subu $v0, $v1, $a0
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
    bgez $v0, .L800AA7E4
     subu $v0, $zero, $v0
    lui $at, %hi(fort_walk_goes_up)
    sw $s0, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800AA7E4:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800AA884
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800AA828
     nop
    lui $at, %hi(fort_step_y)
    sw $s0, %lo(fort_step_y)($at)
    j .L800AA860
     nop
.L800AA828:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AA838
     nop
    break 7
.L800AA838:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AA850
     lui $at, 0x8000
    bne $v0, $at, .L800AA850
     nop
    break 6
.L800AA850:
    mflo $v0
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AA860:
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800AA8FC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800AA8FC
     nop
.L800AA884:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800AA8A8
     nop
    lui $at, %hi(fort_step_x)
    sw $s0, %lo(fort_step_x)($at)
    j .L800AA8E0
     nop
.L800AA8A8:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AA8B8
     nop
    break 7
.L800AA8B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AA8D0
     lui $at, 0x8000
    bne $v0, $at, .L800AA8D0
     nop
    break 6
.L800AA8D0:
    mflo $v0
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA8E0:
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800AA8FC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA8FC:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800AA928
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AA928:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800AA954
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AA954:
    lui $v1, %hi(fort_step_x)
    lw $v1, %lo(fort_step_x)($v1)
    lui $a0, %hi(fort_step_y)
    lw $a0, %lo(fort_step_y)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_steps_limit)
    sh $v0, %lo(fort_cursor_steps_limit)($at)
    lui $at, %hi(fort_walk_step_x)
    sw $v1, %lo(fort_walk_step_x)($at)
    lui $at, %hi(fort_walk_step_y)
    sw $a0, %lo(fort_walk_step_y)($at)
.L800AA98C:
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    nop
    slti $v0, $v1, 0x2
.L800AA99C:
    beq $v0, $zero, .L800AAE08
     ori $v0, $zero, 0x2
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    lui $at, %hi(fort_target_allowed)
    sh $zero, %lo(fort_target_allowed)($at)
    andi $v0, $a0, 0xF000
    beq $v0, $zero, .L800AAB54
     ori $v0, $zero, 0x1
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x11
    bne $v0, $zero, .L800AA9F8
     ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
.L800AA9F8:
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800AAA60
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AAA60
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
.L800AAA60:
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    nop
    andi $v0, $a0, 0x80
    beq $v0, $zero, .L800AAB18
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x11
    bne $v0, $zero, .L800AAAB0
     ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
.L800AAAB0:
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800AAB18
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AAB18
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
.L800AAB18:
    jal CheckFortPlaceToHire
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(fort_no_choice_first)
    sw $v0, %lo(fort_no_choice_first)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_no_choice_second)
    sw $zero, %lo(fort_no_choice_second)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $v0, %lo(fort_cursor_moved)($at)
    j .L800AB228
     nop
.L800AAB54:
    lui $s1, %hi(fort_cursor_moved)
    lh $s1, %lo(fort_cursor_moved)($s1)
    lui $at, %hi(fort_cursor_hold_time)
    sh $zero, %lo(fort_cursor_hold_time)($at)
    bne $s1, $v0, .L800AAD0C
     nop
    lui $s0, %hi(fort_cursor)
    addiu $s0, $s0, %lo(fort_cursor)
    lui $at, %hi(fort_cursor_moved)
    sh $zero, %lo(fort_cursor_moved)($at)
    jal FindFortUnitsAt
     addu $a0, $s0, $zero
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal UpdateFortUnitHealth
     nop
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    lhu $v0, 0x0($s0)
    lui $at, %hi(D_8012C3C6)
    sh $v1, %lo(D_8012C3C6)($at)
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $a0, $zero, -0x1
    lui $at, %hi(last_fort_cursor)
    sh $v0, %lo(last_fort_cursor)($at)
    beq $v1, $a0, .L800AAD0C
     sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800AABF0
     addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
.L800AABF0:
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    beq $v0, $a0, .L800AAD0C
     slti $v0, $v0, 0x14
    bne $v0, $zero, .L800AAC1C
     nop
    lui $at, %hi(chosen_fort_side)
    sw $s1, %lo(chosen_fort_side)($at)
    j .L800AAC24
     nop
.L800AAC1C:
    lui $at, %hi(chosen_fort_side)
    sw $zero, %lo(chosen_fort_side)($at)
.L800AAC24:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    lui $a3, %hi(last_fort_cursor)
    addiu $a3, $a3, %lo(last_fort_cursor)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $a2, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    lh $v0, 0x0($a3)
    nop
    slt $v1, $a0, $v0
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800AAC6C
     sll $a1, $v1, 15
    ori $a1, $a1, 0x2000
.L800AAC6C:
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    lh $v1, 0x2($a3)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800AAC94
     slt $v0, $v1, $a0
    ori $a1, $a1, 0x1000
.L800AAC94:
    beq $v0, $zero, .L800AACA0
     nop
    ori $a1, $a1, 0x4000
.L800AACA0:
    lui $s0, %hi(fort_cursor)
    addiu $s0, $s0, %lo(fort_cursor)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x2($s0)
    sh $v0, 0x0($a3)
    beq $a1, $zero, .L800AACC4
     sh $v1, 0x2($a3)
    jal MoveFortCursor
     addu $a0, $a1, $zero
.L800AACC4:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x2($s0)
.L800AAD0C:
    jal CheckFortPlaceToHire
     nop
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800AB228
     sll $v0, $v1, 4
    lui $s0, %hi(fort_cursor)
    addiu $s0, $s0, %lo(fort_cursor)
    lui $t1, %hi(last_fort_cursor)
    addiu $t1, $t1, %lo(last_fort_cursor)
    subu $v0, $v0, $v1
    sll $t0, $v0, 3
    lhu $a2, 0x0($s0)
    lhu $a3, 0x2($s0)
    sll $v0, $a2, 16
    sh $a2, 0x0($t1)
    sh $a3, 0x2($t1)
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $t0
    lh $a0, 0x0($at)
    sra $v0, $v0, 16
    slt $v1, $a0, $v0
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800AAD7C
     sll $a1, $v1, 15
    ori $a1, $a1, 0x2000
.L800AAD7C:
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $t0
    lh $a0, 0x0($at)
    sll $v0, $a3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800AADA4
     slt $v0, $v1, $a0
    ori $a1, $a1, 0x1000
.L800AADA4:
    beq $v0, $zero, .L800AADB0
     sh $a2, 0x0($t1)
    ori $a1, $a1, 0x4000
.L800AADB0:
    beq $a1, $zero, .L800AADC0
     sh $a3, 0x2($t1)
    jal MoveFortCursor
     addu $a0, $a1, $zero
.L800AADC0:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800AB228
     sh $v0, 0x2($s0)
.L800AAE08:
    bne $v1, $v0, .L800AAF68
     nop
    lui $v0, %hi(fort_buttons_repeated)
    lw $v0, %lo(fort_buttons_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800AAEC0
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_order_line)
    lh $v0, %lo(fort_order_line)($v0)
    nop
    bne $v0, $zero, .L800AAE98
     nop
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    nop
    lui $at, %hi(fort_order_line)
    sh $v0, %lo(fort_order_line)($at)
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    lui $v1, %hi(fort_order_top_y)
    lhu $v1, %lo(fort_order_top_y)($v1)
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    lui $at, %hi(fort_answer_y)
    sh $v1, %lo(fort_answer_y)($at)
.L800AAE98:
    lui $v0, %hi(fort_order_line)
    lhu $v0, %lo(fort_order_line)($v0)
    lui $v1, %hi(fort_answer_y)
    lhu $v1, %lo(fort_answer_y)($v1)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x10
    lui $at, %hi(fort_order_line)
    sh $v0, %lo(fort_order_line)($at)
    lui $at, %hi(fort_answer_y)
    sh $v1, %lo(fort_answer_y)($at)
.L800AAEC0:
    lui $v0, %hi(fort_buttons_repeated)
    lw $v0, %lo(fort_buttons_repeated)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800AB228
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    lui $v1, %hi(fort_order_line)
    lh $v1, %lo(fort_order_line)($v1)
    addiu $v0, $v0, -0x1
    bne $v1, $v0, .L800AAF38
     addiu $v1, $zero, -0x1
    lui $v0, %hi(fort_order_top_y)
    lhu $v0, %lo(fort_order_top_y)($v0)
    lui $at, %hi(fort_order_line)
    sh $v1, %lo(fort_order_line)($at)
    addiu $v0, $v0, -0x10
    lui $at, %hi(fort_answer_y)
    sh $v0, %lo(fort_answer_y)($at)
.L800AAF38:
    lui $v0, %hi(fort_order_line)
    lhu $v0, %lo(fort_order_line)($v0)
    lui $v1, %hi(fort_answer_y)
    lhu $v1, %lo(fort_answer_y)($v1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x10
    lui $at, %hi(fort_order_line)
    sh $v0, %lo(fort_order_line)($at)
    lui $at, %hi(fort_answer_y)
    sh $v1, %lo(fort_answer_y)($at)
    j .L800AB228
     nop
.L800AAF68:
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    lui $at, %hi(fort_target_allowed)
    sh $zero, %lo(fort_target_allowed)($at)
    andi $v0, $a0, 0xF000
    beq $v0, $zero, .L800AB0E4
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x11
    bne $v0, $zero, .L800AAFBC
     ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
.L800AAFBC:
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800AB024
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AB024
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
.L800AB024:
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    nop
    andi $v0, $a0, 0x80
    beq $v0, $zero, .L800AB1C0
     ori $v0, $zero, 0x3
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x11
    bne $v0, $zero, .L800AB074
     ori $v0, $zero, 0x10
    lui $at, %hi(fort_cursor_hold_time)
    sh $v0, %lo(fort_cursor_hold_time)($at)
.L800AB074:
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L800AB1C0
     ori $v0, $zero, 0x3
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_cursor_hold_time)
    lhu $v0, %lo(fort_cursor_hold_time)($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AB1C0
     ori $v0, $zero, 0x3
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal MoveFortCursor
     nop
    j .L800AB1C0
     ori $v0, $zero, 0x3
.L800AB0E4:
    lui $s0, %hi(fort_target)
    addiu $s0, $s0, %lo(fort_target)
    lui $at, %hi(fort_cursor_hold_time)
    sh $zero, %lo(fort_cursor_hold_time)($at)
    jal FindFortUnitsAt
     addu $a0, $s0, $zero
    lui $at, %hi(fort_target_unit)
    sh $v0, %lo(fort_target_unit)($at)
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800AB1BC
     sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v1, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a0, %hi(chosen_fort_unit)
    lh $a0, %lo(chosen_fort_unit)($a0)
    sh $v0, 0x0($s0)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8012C3AE)
    sh $v0, %lo(D_8012C3AE)($at)
    beq $a0, $a1, .L800AB1C0
     ori $v0, $zero, 0x4
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800AB1AC
     sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L800AB1C0
     ori $v0, $zero, 0x3
    j .L800AB1C0
     ori $v0, $zero, 0x2
.L800AB1AC:
    lui $at, %hi(fort_order)
    sb $zero, %lo(fort_order)($at)
    j .L800AB1C8
     nop
.L800AB1BC:
    ori $v0, $zero, 0x3
.L800AB1C0:
    lui $at, %hi(fort_order)
    sb $v0, %lo(fort_order)($at)
.L800AB1C8:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800AB228
     addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v1, %hi(fort_target)
    lhu $v1, %lo(fort_target)($v1)
    addiu $v0, $zero, -0x28
    sh $v0, 0x14($sp)
    sh $v1, 0x10($sp)
    lui $v1, %hi(D_8012C3AE)
    lhu $v1, %lo(D_8012C3AE)($v1)
    ori $v0, $zero, 0x400
    subu $v0, $v0, $v1
    jal IsFortGroundMissing
     sh $v0, 0x12($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800AB228
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_target_allowed)
    sh $v0, %lo(fort_target_allowed)($at)
.L800AB228:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800AB394
     nop
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800AB394
     ori $v1, $zero, 0x1
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    nop
    beq $v0, $v1, .L800AB394
     ori $v0, $zero, 0x2B
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $s0, $zero, 0x40
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(last_fort_fade)
    lhu $v1, %lo(last_fort_fade)($v1)
    lui $a0, %hi(fort_battle_number)
    lhu $a0, %lo(fort_battle_number)($a0)
    ori $v0, $zero, 0x9
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_fade_before_look)
    sh $v1, %lo(fort_fade_before_look)($at)
    lui $at, %hi(fort_battle_before_look)
    sh $a0, %lo(fort_battle_before_look)($at)
    jal UpdateFortUnitCounts
     nop
    ori $v0, $zero, 0x28
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a2, %hi(fort_cursor)
    addiu $a2, $a2, %lo(fort_cursor)
    lhu $v0, 0x0($a2)
    lui $a0, %hi(fort_view_x)
    lhu $a0, %lo(fort_view_x)($a0)
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    lui $a1, %hi(fort_view_y)
    lhu $a1, %lo(fort_view_y)($a1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    addiu $a0, $a0, 0xA0
    addiu $a1, $a1, 0x68
    lui $at, %hi(fort_cursor_view_x)
    sh $v0, %lo(fort_cursor_view_x)($at)
    lui $at, %hi(fort_cursor_view_y)
    sh $v1, %lo(fort_cursor_view_y)($at)
    sh $a0, 0x0($a2)
    lui $at, %hi(D_8012C3A6)
    sh $a1, %lo(D_8012C3A6)($at)
.L800AB394:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800AB3F4
     nop
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800AB3F4
     nop
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800AB3F4
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    beq $v1, $v0, .L800AB3F4
     nop
    jal OpenFortHelp
     nop
.L800AB3F4:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB458
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AB458
     addiu $v0, $v1, -0x1
    lui $at, %hi(fort_speed)
    sh $v0, %lo(fort_speed)($at)
.L800AB458:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AB4BC
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800AB4BC
     addiu $v0, $v1, 0x1
    lui $at, %hi(fort_speed)
    sh $v0, %lo(fort_speed)($at)
.L800AB4BC:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AB520
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AB520
     addiu $v0, $v1, -0x1
    lui $at, %hi(fort_speed)
    sh $v0, %lo(fort_speed)($at)
.L800AB520:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800AB584
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800AB584
     addiu $v0, $v1, 0x1
    lui $at, %hi(fort_speed)
    sh $v0, %lo(fort_speed)($at)
.L800AB584:
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addu $v0, $s4, $zero
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine condor 800AB5BC ListFortOrders
# WHAT IT DOES: Lists the orders the chosen unit can get, by its role.
# HOW: One or two of them: 2 sends it away, 3 sends it to a place, 5 turns it, 0 holds it where it is.
# Entry: nothing. Exit: fort_order_count is the number of orders, fort_order_first the first and fort_order_second the second.
.section .text.ListFortOrders, "ax", @progbits
.globl ListFortOrders
ListFortOrders:
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800BE8D3)
    addiu $at, $at, %lo(D_800BE8D3)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800AB6A0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0148)
    addiu $at, $at, %lo(D_800A0148)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AB610:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_order_count)
    sb $v0, %lo(fort_order_count)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
    j .L800AB6A8
     nop
.L800AB630:
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x5
    lui $at, %hi(fort_order_count)
    sb $v1, %lo(fort_order_count)($at)
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
    lui $at, %hi(fort_order_second)
    sb $v1, %lo(fort_order_second)($at)
    j .L800AB6A8
     nop
.L800AB658:
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_order_count)
    sb $v0, %lo(fort_order_count)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
    j .L800AB6A8
     nop
.L800AB678:
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_order_count)
    sb $v0, %lo(fort_order_count)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
    lui $at, %hi(fort_order_second)
    sb $zero, %lo(fort_order_second)($at)
    j .L800AB6A8
     nop
.L800AB6A0:
    lui $at, %hi(fort_order_count)
    sb $zero, %lo(fort_order_count)($at)
.L800AB6A8:
    jr $ra
     nop

# @table condor 800A0148 D_800A0148
.section .rodata.D_800A0148, "a", @progbits
.globl D_800A0148
D_800A0148:
    .word .L800AB610
    .word .L800AB658
    .word .L800AB658
    .word .L800AB630
    .word .L800AB630
    .word .L800AB658
    .word .L800AB678
    .word .L800AB6A0
