# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A5B64 RunFortHelp
# WHAT IT DOES: Shows the picture of help until a button closes it.
# HOW: The help had taken the place of the map in the video memory. The button brings back the view, the part of the
#      map and its palette from the copies in memory, and draws three frames before the screen is turned on again.
# Entry: nothing. Exit: the battle runs again after the button.
.section .text.RunFortHelp, "ax", @progbits
.globl RunFortHelp
RunFortHelp:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x1
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(fort_paused)
    sh $s1, %lo(fort_paused)($at)
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800A5DEC
     nop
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
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $s0, %hi(fort_picture_area)
    addiu $s0, $s0, %lo(fort_picture_area)
    addu $a0, $s0, $zero
    lui $a1, 0x8015
    lui $v1, %hi(fort_kept_view_x)
    lhu $v1, %lo(fort_kept_view_x)($v1)
    lui $a2, %hi(fort_kept_view_y)
    lhu $a2, %lo(fort_kept_view_y)($a2)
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
    lui $at, %hi(fort_view_x)
    sh $v1, %lo(fort_view_x)($at)
    lui $at, %hi(fort_view_y)
    sh $a2, %lo(fort_view_y)($at)
    jal LoadImage
     ori $a1, $a1, 0x220
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x8015
    ori $v0, $zero, 0x1F0
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s1, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x14
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    jal GetClut
     ori $a1, $zero, 0x1F0
    addu $a3, $v0, $zero
    addu $a2, $zero, $zero
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A5CAC:
    addiu $v1, $s0, 0x4
.L800A5CB0:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A5CB0
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A5CAC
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
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A5D1C:
    addiu $v1, $s0, 0x4
.L800A5D20:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A5D20
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A5D1C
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
    ori $a1, $zero, 0x80
    addiu $s0, $s0, 0x5330
    addu $a0, $zero, $zero
.L800A5D8C:
    addiu $v1, $s0, 0x4
.L800A5D90:
    sh $a3, 0xA($v1)
    sb $a1, 0x2($v1)
    sb $a1, 0x1($v1)
    sb $a1, 0x0($v1)
    addiu $v1, $v1, 0x10
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x15
    bne $v0, $zero, .L800A5D90
     addiu $s0, $s0, 0x10
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xE
    bne $v0, $zero, .L800A5D8C
     addu $a0, $zero, $zero
    jal BeginFortFrame
     nop
    jal DrawFortPanels
     nop
    jal VSync
     addu $a0, $zero, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
.L800A5DEC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800A5E04 RunFortPause
# WHAT IT DOES: Lets the player look round the map while the battle stands still.
# HOW: The arrows move the view four times a frame, eight times with a second button. The start button goes on with the
#      battle, or leaves it when it was opened for another battle number.
# Entry: nothing. Exit: fort_way_out is 1 when the battle is left.
.section .text.RunFortPause, "ax", @progbits
.globl RunFortPause
RunFortPause:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    ori $v0, $zero, 0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(fort_paused)
    sh $v0, %lo(fort_paused)($at)
    andi $v0, $a0, 0xF000
    beq $v0, $zero, .L800A5EB8
     nop
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    nop
    andi $v0, $a0, 0x80
    beq $v0, $zero, .L800A5EB8
     nop
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    jal ScrollFortView
     nop
.L800A5EB8:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A6034
     ori $s0, $zero, 0x1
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
    lui $v1, %hi(fort_battle_number)
    lh $v1, %lo(fort_battle_number)($v1)
    lui $v0, %hi(fort_battle_before_look)
    lh $v0, %lo(fort_battle_before_look)($v0)
    nop
    beq $v1, $v0, .L800A5F24
     nop
    lui $at, %hi(fort_way_out)
    sw $s0, %lo(fort_way_out)($at)
    j .L800A6034
     nop
.L800A5F24:
    lui $v0, %hi(fort_fade_before_look)
    lhu $v0, %lo(fort_fade_before_look)($v0)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s0, .L800A5F64
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    j .L800A5FD0
     nop
.L800A5F64:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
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
    bne $v0, $zero, .L800A5FB8
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x1
.L800A5FB8:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
.L800A5FD0:
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    jal UpdateFortUnitCounts
     nop
    jal DropFortChoice
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_moved)
    sh $v0, %lo(fort_cursor_moved)($at)
    lui $v0, %hi(fort_cursor_view_x)
    lhu $v0, %lo(fort_cursor_view_x)($v0)
    lui $a0, %hi(fort_view_x)
    lhu $a0, %lo(fort_view_x)($a0)
    lui $v1, %hi(fort_cursor_view_y)
    lhu $v1, %lo(fort_cursor_view_y)($v1)
    lui $a1, %hi(fort_view_y)
    lhu $a1, %lo(fort_view_y)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(fort_cursor)
    sh $v0, %lo(fort_cursor)($at)
    lui $at, %hi(D_8012C3A6)
    sh $v1, %lo(D_8012C3A6)($at)
.L800A6034:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800A6048 RunFortStartQuestion
# WHAT IT DOES: Asks whether the battle shall be left.
# HOW: Up and down move between the two answers, 16 lines apart. The first answer leaves; the second and the button for
#      going back close the question.
# Entry: nothing. Exit: fort_way_out is 3 when the battle is left.
.section .text.RunFortStartQuestion, "ax", @progbits
.globl RunFortStartQuestion
RunFortStartQuestion:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A6110
     sw $ra, 0x10($sp)
    lui $v0, %hi(fort_answer_y)
    lh $v0, %lo(fort_answer_y)($v0)
    nop
    bne $v0, $zero, .L800A60B0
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
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_way_out)
    sw $v0, %lo(fort_way_out)($at)
    j .L800A6110
     nop
.L800A60B0:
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
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
.L800A6110:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A6188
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
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
.L800A6188:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A61F4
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
    lui $v0, %hi(fort_answer_y)
    lhu $v0, %lo(fort_answer_y)($v0)
    nop
    addiu $v0, $v0, -0x10
    lui $at, %hi(fort_answer_y)
    sh $v0, %lo(fort_answer_y)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A61F4
     ori $v0, $zero, 0x10
    lui $at, %hi(fort_answer_y)
    sh $v0, %lo(fort_answer_y)($at)
.L800A61F4:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800A6268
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
    lui $v0, %hi(fort_answer_y)
    lhu $v0, %lo(fort_answer_y)($v0)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(fort_answer_y)
    sh $v0, %lo(fort_answer_y)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L800A6268
     nop
    lui $at, %hi(fort_answer_y)
    sh $zero, %lo(fort_answer_y)($at)
.L800A6268:
    lui $v0, %hi(fort_answer_y)
    lhu $v0, %lo(fort_answer_y)($v0)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    addiu $v0, $v0, 0x4C
    addu $v1, $v1, $v0
    lui $at, %hi(D_8010BC44)
    sh $v1, %lo(D_8010BC44)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800A6298 GlideFortCursorToNotice
# WHAT IT DOES: Lets the cursor walk to the unit of a notice or back from it.
# HOW: Takes more steps each frame. At the end it depends on the notice: 0 goes on with the unit under the cursor, 1
#      starts the fight with its first blow, any other ends the notice.
# Entry: nothing. Exit: always 0.
.section .text.GlideFortCursorToNotice, "ax", @progbits
.globl GlideFortCursorToNotice
GlideFortCursorToNotice:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    lui $v1, %hi(fort_cursor_steps_limit)
    lh $v1, %lo(fort_cursor_steps_limit)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A62DC
     addu $a0, $v1, $zero
    addiu $v0, $a1, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    j .L800A62E4
     nop
.L800A62DC:
    lui $at, %hi(fort_cursor_steps)
    sh $a0, %lo(fort_cursor_steps)($at)
.L800A62E4:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    nop
    blez $v0, .L800A6414
     addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
.L800A62FC:
    jal StepFortCursorGlide
     nop
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800A63FC
     nop
    lui $v0, %hi(fort_notice_unit)
    lhu $v0, %lo(fort_notice_unit)($v0)
    nop
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal ListFortOrders
     nop
    jal UpdateFortUnitHealth
     nop
    lui $a0, %hi(fort_notice)
    lh $a0, %lo(fort_notice)($a0)
    nop
    bne $a0, $zero, .L800A6388
     addiu $v0, $zero, -0x1
    lui $a0, %hi(fort_cursor)
    addiu $a0, $a0, %lo(fort_cursor)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $s1, %lo(fort_cursor_moved)($at)
    jal FindFortUnitsAt
     nop
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal OpenFortOrders
     nop
    j .L800A6418
     addu $v0, $zero, $zero
.L800A6388:
    bne $a0, $s1, .L800A63D4
     ori $v0, $zero, 0x2
    lui $v1, %hi(fort_fight_unit)
    lh $v1, %lo(fort_fight_unit)($v1)
    ori $v0, $zero, 0x5
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800BE8ED)
    addiu $at, $at, %lo(D_800BE8ED)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(fort_cursor_mode)
    sw $a0, %lo(fort_cursor_mode)($at)
    j .L800A6418
     addu $v0, $zero, $zero
.L800A63D4:
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_notice)
    sh $zero, %lo(fort_notice)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    j .L800A6418
     addu $v0, $zero, $zero
.L800A63FC:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A62FC
     nop
.L800A6414:
    addu $v0, $zero, $zero
.L800A6418:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800A6430 GlideFortCursorHome
# WHAT IT DOES: Lets the cursor walk to a place the player has chosen from the menu.
# HOW: While fort_target_mark_time runs, only a picture moves up and down. Then the cursor takes more steps each frame, or stops at
#      once for order 4. At its end the unit under it is the chosen one.
# Entry: nothing. Exit: always 0.
.section .text.GlideFortCursorHome, "ax", @progbits
.globl GlideFortCursorHome
GlideFortCursorHome:
    lui $a0, %hi(fort_target_mark_time)
    lhu $a0, %lo(fort_target_mark_time)($a0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    beq $a0, $zero, .L800A6494
     sw $s0, 0x28($sp)
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    srl $a0, $a0, 2
    multu $a0, $v0
    ori $v0, $zero, 0xFFF8
    lui $at, %hi(D_8010BCB2)
    sh $v0, %lo(D_8010BCB2)($at)
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    ori $v0, $zero, 0xFFE0
    subu $v0, $v0, $a0
    lui $at, %hi(D_8010BCB4)
    sh $v0, %lo(D_8010BCB4)($at)
    j .L800A65A4
     addu $v0, $zero, $zero
.L800A6494:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    lui $v1, %hi(fort_cursor_steps_limit)
    lh $v1, %lo(fort_cursor_steps_limit)($v1)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A6528
     addu $a0, $v1, $zero
    addiu $v0, $a1, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    j .L800A6530
     nop
.L800A64C8:
    ori $v1, $zero, 0x1
    addiu $v0, $zero, -0x1
    lui $a0, %hi(fort_cursor)
    addiu $a0, $a0, %lo(fort_cursor)
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $v1, %lo(fort_cursor_moved)($at)
    jal FindFortUnitsAt
     nop
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal UpdateFortUnitHealth
     nop
    j .L800A65A4
     addu $v0, $zero, $zero
.L800A6528:
    lui $at, %hi(fort_cursor_steps)
    sh $a0, %lo(fort_cursor_steps)($at)
.L800A6530:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    nop
    blez $v0, .L800A65A0
     addu $s0, $zero, $zero
    ori $s1, $zero, 0x4
.L800A6548:
    lui $v0, %hi(fort_order)
    lbu $v0, %lo(fort_order)($v0)
    nop
    bne $v0, $s1, .L800A656C
     nop
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    j .L800A6574
     nop
.L800A656C:
    jal StepFortCursorGlide
     nop
.L800A6574:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    beq $v0, $zero, .L800A64C8
     addiu $s0, $s0, 0x1
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A6548
     nop
.L800A65A0:
    addu $v0, $zero, $zero
.L800A65A4:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800A65BC RunFortOpening
# WHAT IT DOES: Opens the battle: the map gets bright, the message leaves, and the view goes down to the fort's foot.
# HOW: The brightness goes up by 2 a frame to 128 and waits until the tiles have the same palette in both draw buffers. The
#      message moves up until it is off the screen, but not in the first part. Then the cursor is moved down three times
#      a frame until the view reaches line 328.
# Entry: nothing. Exit: the battle runs at the end.
.section .text.RunFortOpening, "ax", @progbits
.globl RunFortOpening
RunFortOpening:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(fort_state_time)
    lh $v1, %lo(fort_state_time)($v1)
    ori $a2, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(fort_paused)
    sh $a2, %lo(fort_paused)($at)
    bne $v1, $zero, .L800A6748
     addu $a1, $v1, $zero
    lui $v0, %hi(fort_brightness)
    lhu $v0, %lo(fort_brightness)($v0)
    nop
    sltiu $v0, $v0, 0x80
    beq $v0, $zero, .L800A66FC
     ori $v0, $zero, 0x80
    addu $a2, $zero, $zero
    lui $t0, %hi(D_80121EEC)
    addiu $t0, $t0, %lo(D_80121EEC)
    lui $a3, %hi(fort_brightness)
    addiu $a3, $a3, %lo(fort_brightness)
.L800A6610:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    sll $a1, $a2, 4
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $a1, $v0
    lbu $v1, 0x0($a3)
    addu $v0, $v0, $t0
    sb $v1, 0x4($v0)
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $a1, $v0
    lbu $v1, 0x0($a3)
    addu $v0, $v0, $t0
    sb $v1, 0x5($v0)
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    addiu $a2, $a2, 0x1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a1, $a1, $v0
    lbu $v0, 0x0($a3)
    addu $a1, $a1, $t0
    sb $v0, 0x6($a1)
    slti $v0, $a2, 0x126
    bne $v0, $zero, .L800A6610
     nop
    lui $v0, %hi(fort_brightness)
    lhu $v0, %lo(fort_brightness)($v0)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(fort_brightness)
    sh $v0, %lo(fort_brightness)($at)
    j .L800A67F4
     nop
.L800A66FC:
    lui $a0, %hi(D_80121EFA)
    lhu $a0, %lo(D_80121EFA)($a0)
    lui $v1, %hi(D_801288B6)
    lhu $v1, %lo(D_801288B6)($v1)
    lui $at, %hi(fort_brightness)
    sh $v0, %lo(fort_brightness)($at)
    bne $a0, $v1, .L800A67F4
     nop
    addiu $v0, $a1, 0x1
    lui $at, %hi(fort_fade)
    sh $a2, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $a2, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $a2, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_state_time)
    sh $v0, %lo(fort_state_time)($at)
    j .L800A67F4
     nop
.L800A6748:
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A67A4
     ori $a0, $zero, 0x4000
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    nop
    beq $v0, $v1, .L800A6790
     addiu $v1, $zero, -0x18
    lui $v0, %hi(fort_message_y)
    lhu $v0, %lo(fort_message_y)($v0)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A67F4
     nop
.L800A6790:
    addiu $v0, $a1, 0x1
    lui $at, %hi(fort_state_time)
    sh $v0, %lo(fort_state_time)($at)
    j .L800A67F4
     nop
.L800A67A4:
    lui $s0, %hi(fort_cursor)
    addiu $s0, $s0, %lo(fort_cursor)
    jal MoveFortCursorPlace
     addu $a1, $s0, $zero
    ori $a0, $zero, 0x4000
    jal MoveFortCursorPlace
     addu $a1, $s0, $zero
    ori $a0, $zero, 0x4000
    jal MoveFortCursorPlace
     addu $a1, $s0, $zero
    lui $v0, %hi(fort_view_y)
    lhu $v0, %lo(fort_view_y)($v0)
    nop
    sltiu $v0, $v0, 0x148
    bne $v0, $zero, .L800A67F4
     nop
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
.L800A67F4:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
