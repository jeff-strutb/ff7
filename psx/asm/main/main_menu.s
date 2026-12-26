# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80023050 GetMenuTransition
# WHAT IT DOES: Says where the change from one screen to the next is.
# HOW: 0 when a menu is open and at rest, 1 in the main menu, more while something changes.
# Entry: nothing. Exit: the step.
.section .text.GetMenuTransition, "ax", @progbits
.globl GetMenuTransition
GetMenuTransition:
    lw $v0, %gp_rel(menu_transition)($gp)
    jr $ra
     nop

# @routine main 8002305C StartMenuTransition
# WHAT IT DOES: Starts the change to another screen.
# HOW: Keeps the old title. On the way back to the main menu its cursor goes to the line that was open.
# Entry: the kind of change, the screen's number. Exit: nothing.
.section .text.StartMenuTransition, "ax", @progbits
.globl StartMenuTransition
StartMenuTransition:
    addiu $a1, $a1, -0x1
    lw $v1, %gp_rel(menu_title)($gp)
    ori $v0, $zero, 0x2
    sw $a0, %gp_rel(menu_transition)($gp)
    sw $a1, %gp_rel(menu_title)($gp)
    sw $v1, %gp_rel(last_menu_title)($gp)
    beq $a0, $v0, .L8002309C
     slti $v0, $a0, 0x3
    bne $v0, $zero, .L800230BC
     ori $v0, $zero, 0x4
    beq $a0, $v0, .L800230A4
     ori $v0, $zero, 0x5
    beq $a0, $v0, .L800230AC
     ori $v0, $zero, 0x10
    j .L800230BC
     nop
.L8002309C:
    j .L800230B8
     ori $v0, $zero, 0x10
.L800230A4:
    j .L800230B8
     ori $v0, $zero, 0x10
.L800230AC:
    lui $at, %hi(D_8009A0D3)
    sb $v1, %lo(D_8009A0D3)($at)
    sw $zero, %gp_rel(title_return_step)($gp)
.L800230B8:
    sw $v0, %gp_rel(menu_transition_step)($gp)
.L800230BC:
    jr $ra
     nop

# @routine main 800230C4 DrawMenuTitleLow
# WHAT IT DOES: Draws the title of the open screen or the lines of the main menu, and the change between
# them.
# HOW: The line that is chosen slides up to the title's place while its window gets smaller, and back when
# the screen closes. The rest of the screen gets darker or lighter meanwhile. A new screen starts only when
# its program is loaded.
# Entry: the picture that is drawn. Exit: nothing.
.section .text.DrawMenuTitleLow, "ax", @progbits
.globl DrawMenuTitleLow
DrawMenuTitleLow:
    addiu $sp, $sp, -0x40
    sw $s3, 0x34($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal DiscStep
     sw $s0, 0x28($sp)
    sll $a0, $s3, 1
    addu $a0, $a0, $s3
    sll $a0, $a0, 3
    subu $a0, $a0, $s3
    sll $a0, $a0, 2
    lui $v1, %hi(menu_draw_envs)
    addiu $v1, $v1, %lo(menu_draw_envs)
    addu $a0, $a0, $v1
    addiu $a1, $sp, 0x18
    ori $v1, $zero, 0x5
    sh $v1, 0x1A($sp)
    ori $v1, $zero, 0x16C
    sh $v1, 0x1C($sp)
    ori $v1, $zero, 0xDB
    addu $s0, $v0, $zero
    sh $zero, 0x18($sp)
    jal DrawAreaAdd
     sh $v1, 0x1E($sp)
    lw $v1, %gp_rel(menu_transition)($gp)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800234C8
     addu $s4, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_80010344)
    addiu $at, $at, %lo(D_80010344)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80023164:
    lw $v0, %gp_rel(menu_transition_step)($gp)
    nop
    beq $v0, $zero, .L80023180
     addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(menu_transition_step)($gp)
    j .L800231B8
     nop
.L80023180:
    bne $s0, $zero, .L800231B8
     nop
    lw $v0, %gp_rel(menu_screen)($gp)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(menu_screen_starts)
    addiu $at, $at, %lo(menu_screen_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x3
    sw $v0, %gp_rel(menu_transition)($gp)
.L800231B8:
    lw $v1, %gp_rel(menu_transition_step)($gp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, %gp_rel(menu_title)($gp)
    sll $v0, $v0, 2
    mult $v1, $v0
    mflo $a1
    bgez $a1, .L800231E4
     nop
    addiu $a1, $a1, 0xF
.L800231E4:
    sra $a1, $a1, 4
    ori $a0, $zero, 0x126
    addiu $a1, $a1, 0xB
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    lui $v0, %hi(main_menu_titles)
    addiu $v0, $v0, %lo(main_menu_titles)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lw $v1, %gp_rel(menu_transition_step)($gp)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    bgez $v0, .L80023238
     nop
    addiu $v0, $v0, 0xF
.L80023238:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x18
    sw $v0, %gp_rel(menu_title_height)($gp)
    j .L800234C8
     nop
.L8002324C:
    lw $v0, %gp_rel(menu_transition_step)($gp)
    nop
    beq $v0, $zero, .L80023268
     addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(menu_transition_step)($gp)
    j .L800233D4
     ori $a0, $zero, 0x126
.L80023268:
    lw $v0, %gp_rel(menu_screen)($gp)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(menu_screen_starts)
    addiu $at, $at, %lo(menu_screen_starts)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x3
    sw $v0, %gp_rel(menu_transition)($gp)
    jalr $v1
     nop
    j .L800233D4
     ori $a0, $zero, 0x126
.L8002329C:
    lw $v1, %gp_rel(menu_transition_step)($gp)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L800232BC
     addiu $v0, $v1, 0x1
    sw $v0, %gp_rel(menu_transition_step)($gp)
    j .L800232C4
     ori $a0, $zero, 0x126
.L800232BC:
    sw $zero, %gp_rel(menu_transition)($gp)
.L800232C0:
    ori $a0, $zero, 0x126
.L800232C4:
    ori $a1, $zero, 0xB
    ori $a3, $zero, 0x7
    lw $v1, %gp_rel(menu_title)($gp)
    ori $v0, $zero, 0x18
    sw $v0, %gp_rel(menu_title_height)($gp)
    lui $v0, %hi(main_menu_titles)
    addiu $v0, $v0, %lo(main_menu_titles)
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    j .L800234C8
     nop
.L800232FC:
    lw $v1, %gp_rel(main_menu_state)($gp)
    ori $v0, $zero, 0x84
    sw $v0, %gp_rel(menu_title_height)($gp)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80023328
     addu $s0, $zero, $zero
    lh $v1, %gp_rel(menu_slide)($gp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    addiu $s4, $v0, -0x64
.L80023328:
    lui $s2, %hi(main_menu_titles)
    addiu $s2, $s2, %lo(main_menu_titles)
    ori $s1, $zero, 0xB
.L80023334:
    lhu $v0, %gp_rel(visible_menu_items)($gp)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80023370
     ori $a0, $zero, 0x126
    addu $a1, $s4, $s1
    lhu $a3, %gp_rel(locked_menu_items)($gp)
    addu $a2, $s2, $zero
    srav $a3, $a3, $s0
    andi $a3, $a3, 0x1
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
.L80023370:
    addiu $s2, $s2, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L80023334
     addiu $s1, $s1, 0xC
    j .L800234C8
     nop
.L8002338C:
    lw $v0, %gp_rel(menu_transition_step)($gp)
    nop
    beq $v0, $zero, .L800233C8
     addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(menu_transition_step)($gp)
    bne $v0, $zero, .L800233D4
     ori $a0, $zero, 0x126
    lw $v1, %gp_rel(main_menu_state)($gp)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800233D8
     ori $a1, $zero, 0xB
    addiu $v0, $zero, -0x1
    sw $v0, %gp_rel(main_menu_state)($gp)
    j .L800233CC
     ori $v0, $zero, 0x1
.L800233C8:
    ori $v0, $zero, 0x6
.L800233CC:
    sw $v0, %gp_rel(menu_transition)($gp)
    ori $a0, $zero, 0x126
.L800233D4:
    ori $a1, $zero, 0xB
.L800233D8:
    lw $v0, %gp_rel(last_menu_title)($gp)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(main_menu_titles)
    addiu $v0, $v0, %lo(main_menu_titles)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    ori $v0, $zero, 0x18
    sw $v0, %gp_rel(menu_title_height)($gp)
    j .L800234C8
     nop
.L8002340C:
    lw $v1, %gp_rel(menu_transition_step)($gp)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L8002342C
     addiu $v0, $v1, 0x1
    sw $v0, %gp_rel(menu_transition_step)($gp)
    j .L80023434
     nop
.L8002342C:
    ori $v0, $zero, 0x1
    sw $v0, %gp_rel(menu_transition)($gp)
.L80023434:
    lw $v1, %gp_rel(title_return_step)($gp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, %gp_rel(last_menu_title)($gp)
    sll $v0, $v0, 2
    mult $v1, $v0
    mflo $a1
    bgez $a1, .L80023460
     nop
    addiu $a1, $a1, 0xF
.L80023460:
    sra $a1, $a1, 4
    ori $a0, $zero, 0x126
    addiu $a1, $a1, 0xB
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    lui $v0, %hi(main_menu_titles)
    addiu $v0, $v0, %lo(main_menu_titles)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lw $v1, %gp_rel(title_return_step)($gp)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    bgez $v0, .L800234B4
     nop
    addiu $v0, $v0, 0xF
.L800234B4:
    sra $v0, $v0, 4
    addiu $v0, $v0, 0x18
    sw $v0, %gp_rel(menu_title_height)($gp)
    addiu $v0, $v1, 0x1
    sw $v0, %gp_rel(title_return_step)($gp)
.L800234C8:
    lw $v1, %gp_rel(main_menu_state)($gp)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80023528
     addiu $s0, $sp, 0x20
    sll $a0, $s3, 1
    addu $a0, $a0, $s3
    sll $a0, $a0, 3
    subu $a0, $a0, $s3
    sll $a0, $a0, 2
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    addu $a0, $a0, $v0
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x11A
    sh $v0, 0x18($sp)
    addiu $v0, $s4, 0x8
    sh $v0, 0x1A($sp)
    lw $v0, %gp_rel(menu_title_height)($gp)
    ori $v1, $zero, 0x56
    sh $v1, 0x1C($sp)
    addiu $v0, $v0, -0x6
    jal DrawAreaAdd
     sh $v0, 0x1E($sp)
    addiu $s0, $sp, 0x20
.L80023528:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x116
    addiu $a2, $s4, 0x5
    lw $v0, %gp_rel(menu_title_height)($gp)
    ori $a3, $zero, 0x56
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $v0, %gp_rel(menu_transition)($gp)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800235F8
     ori $s0, $zero, 0xFF
    lui $s1, %hi(shade_tiles)
    addiu $s1, $s1, %lo(shade_tiles)
    lw $a0, %gp_rel(menu_picture)($gp)
    lw $v0, %gp_rel(menu_transition_step)($gp)
    sll $a0, $a0, 4
    addu $a0, $a0, $s1
    sll $v0, $v0, 4
    jal SetTile
     subu $s0, $s0, $v0
    lw $a0, %gp_rel(menu_picture)($gp)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s1
    lw $v0, %gp_rel(menu_picture)($gp)
    ori $v1, $zero, 0x180
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sh $v1, 0xC($v0)
    sb $s0, 0x4($v0)
    lw $v1, %gp_rel(menu_picture)($gp)
    ori $a0, $zero, 0xE0
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $a0, 0xE($v0)
    sll $v1, $v1, 4
    addu $v1, $v1, $s1
    sb $s0, 0x5($v1)
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sb $s0, 0x6($v0)
    lw $a1, %gp_rel(menu_picture)($gp)
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s1
.L800235F8:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addiu $a1, $sp, 0x18
    lw $v1, %gp_rel(menu_picture)($gp)
    ori $v0, $zero, 0x5
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x1E($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x18($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @table main 80010344 D_80010344
.section .rodata.D_80010344, "a", @progbits
.globl D_80010344
D_80010344:
    .word .L800232C0
    .word .L800232FC
    .word .L80023164
    .word .L8002329C
    .word .L8002324C
    .word .L8002338C
    .word .L8002340C

# @routine main 8002368C OpenMainMenu
# WHAT IT DOES: Sets up the three cursors of the main menu.
# HOW: One for the ten lines, two for the three members. Each goes round at its ends.
# Entry: nothing. Exit: nothing.
.section .text.OpenMainMenu, "ax", @progbits
.globl OpenMainMenu
OpenMainMenu:
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(main_menu_cursors)
    addiu $s2, $s2, %lo(main_menu_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x1
    sw $ra, 0x44($sp)
    sw $s0, 0x38($sp)
    sw $zero, %gp_rel(main_menu_cursor)($gp)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $s0, $zero, 0x3
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine main 80023788 GetHours
# WHAT IT DOES: Gives the hours of a time.
# HOW: Tens and ones are divided out one after the other. The time stops at 99:59:59.
# Entry: the time in seconds. Exit: the hours.
.section .text.GetHours, "ax", @progbits
.globl GetHours
GetHours:
    lui $v0, 0x5
    ori $v0, $v0, 0x7E3F
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800237A4
     nop
    lui $a0, 0x5
    ori $a0, $a0, 0x7E3F
.L800237A4:
    lui $v1, %hi(seconds_in_ten_hours)
    lw $v1, %lo(seconds_in_ten_hours)($v1)
    nop
    div $zero, $a0, $v1
    bne $v1, $zero, .L800237C0
     nop
    break 7
.L800237C0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800237D8
     lui $at, 0x8000
    bne $a0, $at, .L800237D8
     nop
    break 6
.L800237D8:
    mflo $v1
    mfhi $a0
    lui $v0, %hi(seconds_in_hour)
    lw $v0, %lo(seconds_in_hour)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800237FC
     nop
    break 7
.L800237FC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023814
     lui $at, 0x8000
    bne $a0, $at, .L80023814
     nop
    break 6
.L80023814:
    mflo $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jr $ra
     addu $v0, $v0, $a0

# @routine main 8002382C GetMinutes
# WHAT IT DOES: Gives the minutes of a time.
# HOW: Takes the hours away and divides out tens and ones.
# Entry: the time in seconds. Exit: the minutes, 0 to 59.
.section .text.GetMinutes, "ax", @progbits
.globl GetMinutes
GetMinutes:
    lui $v0, 0x5
    ori $v0, $v0, 0x7E3F
    slt $v0, $v0, $a0
    beq $v0, $zero, .L80023848
     nop
    lui $a0, 0x5
    ori $a0, $a0, 0x7E3F
.L80023848:
    lui $v0, %hi(seconds_in_ten_hours)
    lw $v0, %lo(seconds_in_ten_hours)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L80023864
     nop
    break 7
.L80023864:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8002387C
     lui $at, 0x8000
    bne $a0, $at, .L8002387C
     nop
    break 6
.L8002387C:
    mfhi $a0
    lui $v0, %hi(seconds_in_hour)
    lw $v0, %lo(seconds_in_hour)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L8002389C
     nop
    break 7
.L8002389C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800238B4
     lui $at, 0x8000
    bne $a0, $at, .L800238B4
     nop
    break 6
.L800238B4:
    mfhi $a0
    lui $v1, %hi(seconds_in_ten_minutes)
    lw $v1, %lo(seconds_in_ten_minutes)($v1)
    nop
    div $zero, $a0, $v1
    bne $v1, $zero, .L800238D4
     nop
    break 7
.L800238D4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800238EC
     lui $at, 0x8000
    bne $a0, $at, .L800238EC
     nop
    break 6
.L800238EC:
    mflo $v1
    mfhi $a0
    lui $v0, %hi(seconds_in_minute)
    lw $v0, %lo(seconds_in_minute)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L80023910
     nop
    break 7
.L80023910:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023928
     lui $at, 0x8000
    bne $a0, $at, .L80023928
     nop
    break 6
.L80023928:
    mflo $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jr $ra
     addu $v0, $v0, $a0

# @routine main 80023940 GetClockSeconds
# WHAT IT DOES: Gives the seconds of a time.
# HOW: Takes hours and minutes away and divides out tens and ones.
# Entry: the time in seconds. Exit: the seconds, 0 to 59.
.section .text.GetClockSeconds, "ax", @progbits
.globl GetClockSeconds
GetClockSeconds:
    lui $v0, 0x5
    ori $v0, $v0, 0x7E3F
    slt $v0, $v0, $a0
    beq $v0, $zero, .L8002395C
     nop
    lui $a0, 0x5
    ori $a0, $a0, 0x7E3F
.L8002395C:
    lui $v0, %hi(seconds_in_ten_hours)
    lw $v0, %lo(seconds_in_ten_hours)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L80023978
     nop
    break 7
.L80023978:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023990
     lui $at, 0x8000
    bne $a0, $at, .L80023990
     nop
    break 6
.L80023990:
    mfhi $a0
    lui $v0, %hi(seconds_in_hour)
    lw $v0, %lo(seconds_in_hour)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800239B0
     nop
    break 7
.L800239B0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800239C8
     lui $at, 0x8000
    bne $a0, $at, .L800239C8
     nop
    break 6
.L800239C8:
    mfhi $a0
    lui $v0, %hi(seconds_in_ten_minutes)
    lw $v0, %lo(seconds_in_ten_minutes)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800239E8
     nop
    break 7
.L800239E8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023A00
     lui $at, 0x8000
    bne $a0, $at, .L80023A00
     nop
    break 6
.L80023A00:
    mfhi $a0
    lui $v0, %hi(seconds_in_minute)
    lw $v0, %lo(seconds_in_minute)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L80023A20
     nop
    break 7
.L80023A20:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023A38
     lui $at, 0x8000
    bne $a0, $at, .L80023A38
     nop
    break 6
.L80023A38:
    mfhi $a0
    lui $v1, %hi(seconds_in_ten)
    lw $v1, %lo(seconds_in_ten)($v1)
    nop
    div $zero, $a0, $v1
    bne $v1, $zero, .L80023A58
     nop
    break 7
.L80023A58:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80023A70
     lui $at, 0x8000
    bne $a0, $at, .L80023A70
     nop
    break 6
.L80023A70:
    mflo $v1
    mfhi $a0
    lui $v0, %hi(seconds_in_one)
    lw $v0, %lo(seconds_in_one)($v0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L80023A94
     nop
    break 7
.L80023A94:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L80023AAC
     lui $at, 0x8000
    bne $a0, $at, .L80023AAC
     nop
    break 6
.L80023AAC:
    mflo $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jr $ra
     addu $v0, $v0, $a0

# @routine main 80023AC4 CloseMainMenu
# WHAT IT DOES: Starts to close the main menu.
# HOW: Sets its state. The windows leave in the next pictures.
# Entry: nothing. Exit: nothing.
.section .text.CloseMainMenu, "ax", @progbits
.globl CloseMainMenu
CloseMainMenu:
    ori $v0, $zero, 0x2
    sw $v0, %gp_rel(main_menu_state)($gp)
    jr $ra
     nop

# @routine main 80023AD4 RunMainMenuScreen
# WHAT IT DOES: The main menu's screen: moves its cursors, opens the menus, changes the order of the party
# and draws the members, the time, the gil and the place.
# HOW: Some lines open their screen at once, others ask for a member first. In the order, choosing the same
# member twice changes the row, and two different ones change places: their places in the party, their
# records for battle, their palettes and their portraits in video memory. Picked places blink. The windows
# slide in when the menu opens and out when it closes. In the Japanese release the words beside the time, the
# gil and the gauges are in small signs, and no colon stands between minutes and seconds.
# Entry: the number of the picture. Exit: nothing.
.section .text.RunMainMenuScreen, "ax", @progbits
.globl RunMainMenuScreen
RunMainMenuScreen:
    lw $v0, %gp_rel(party_limits_stale)($gp)
    addiu $sp, $sp, -0x4C0
    sw $ra, 0x4BC($sp)
    sw $fp, 0x4B8($sp)
    sw $s7, 0x4B4($sp)
    sw $s6, 0x4B0($sp)
    sw $s5, 0x4AC($sp)
    sw $s4, 0x4A8($sp)
    sw $s3, 0x4A4($sp)
    sw $s2, 0x4A0($sp)
    sw $s1, 0x49C($sp)
    sw $s0, 0x498($sp)
    beq $v0, $zero, .L80023B14
     sw $a0, 0x478($sp)
    jal UpdatePartyLimits
     nop
.L80023B14:
    lui $s1, %hi(visible_menu_items_low)
    addiu $s1, $s1, %lo(visible_menu_items_low)
    lbu $v1, 0x0($s1)
    lui $v0, %hi(visible_menu_items_high)
    lbu $v0, %lo(visible_menu_items_high)($v0)
    lui $a1, %hi(D_8009D2A6)
    lbu $a1, %lo(D_8009D2A6)($a1)
    lui $a0, %hi(D_8009D2A7)
    lbu $a0, %lo(D_8009D2A7)($a0)
    sll $v0, $v0, 8
    sh $v1, %gp_rel(visible_menu_items)($gp)
    or $v1, $v1, $v0
    lui $v0, %hi(D_8009D4F7)
    lbu $v0, %lo(D_8009D4F7)($v0)
    sll $a0, $a0, 8
    sh $a1, %gp_rel(locked_menu_items)($gp)
    or $a1, $a1, $a0
    sh $v1, %gp_rel(visible_menu_items)($gp)
    sh $a1, %gp_rel(locked_menu_items)($gp)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80023B70
     ori $v0, $a1, 0x41
    sh $v0, %gp_rel(locked_menu_items)($gp)
.L80023B70:
    jal GetMenuTransition
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800241D8
     nop
    lw $s0, %gp_rel(main_menu_state)($gp)
    nop
    bne $s0, $v1, .L800241D8
     nop
    lw $v0, %gp_rel(main_menu_cursor)($gp)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(main_menu_cursors)
    addiu $v0, $v0, %lo(main_menu_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lw $v1, %gp_rel(main_menu_cursor)($gp)
    nop
    beq $v1, $s0, .L80023D50
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80023BE4
     nop
    beq $v1, $zero, .L80023BF8
     nop
    j .L800241D8
     nop
.L80023BE4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80023E20
     nop
    j .L800241D8
     nop
.L80023BF8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80023D18
     nop
    lhu $v0, %gp_rel(visible_menu_items)($gp)
    lui $v1, %hi(D_8009A0D3)
    lb $v1, %lo(D_8009A0D3)($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80023D18
     nop
    lhu $v0, %gp_rel(locked_menu_items)($gp)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L80023D18
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L80023C60
     ori $v0, $zero, 0x2
    sw $v0, %gp_rel(main_menu_cursor)($gp)
    sw $zero, %gp_rel(order_member_picked)($gp)
    j .L800241D8
     nop
.L80023C60:
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    nop
    lui $at, %hi(main_menu_line_kinds)
    addiu $at, $at, %lo(main_menu_line_kinds)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $s0, .L80023CAC
     nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800241D8
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L80023D0C
     nop
    j .L800241D8
     nop
.L80023CAC:
    lui $at, %hi(main_menu_line_screens)
    addiu $at, $at, %lo(main_menu_line_screens)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal StartMenuTransition
     ori $a0, $zero, 0x2
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    nop
    lui $at, %hi(main_menu_line_screens)
    addiu $at, $at, %lo(main_menu_line_screens)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal SetMenuScreen
     nop
    lui $v1, %hi(D_8009A0D3)
    lb $v1, %lo(D_8009A0D3)($v1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800241D8
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1C3
    j .L800241D8
     nop
.L80023D0C:
    sw $s0, %gp_rel(main_menu_cursor)($gp)
    j .L800241D8
     nop
.L80023D18:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800241D8
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x3
    sh $v0, %gp_rel(menu_slide_speed)($gp)
    ori $v0, $zero, 0x2
    sw $v0, %gp_rel(main_menu_state)($gp)
    j .L800241D8
     nop
.L80023D50:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80023E08
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_8009A0E5)
    lb $v0, %lo(D_8009A0E5)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L80023DA0
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x3
    j .L800241D8
     nop
.L80023DA0:
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    nop
    lui $at, %hi(main_menu_line_screens)
    addiu $at, $at, %lo(main_menu_line_screens)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal StartMenuTransition
     ori $a0, $zero, 0x2
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    nop
    lui $at, %hi(main_menu_line_screens)
    addiu $at, $at, %lo(main_menu_line_screens)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal SetMenuScreen
     nop
    lui $v0, %hi(D_8009A0E5)
    lb $v0, %lo(D_8009A0E5)($v0)
    sw $zero, %gp_rel(main_menu_cursor)($gp)
    sw $v0, %gp_rel(menu_member)($gp)
    j .L800241D8
     nop
.L80023E08:
    beq $v0, $zero, .L800241D8
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x4
    j .L800241D4
     nop
.L80023E20:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800241A8
     andi $v0, $v1, 0x40
    lw $v0, %gp_rel(order_member_picked)($gp)
    nop
    bne $v0, $zero, .L80023E70
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    lw $v0, %gp_rel(order_member_picked)($gp)
    lui $v1, %hi(D_8009A0F7)
    lb $v1, %lo(D_8009A0F7)($v1)
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(order_member_picked)($gp)
    sw $v1, %gp_rel(order_picked_member)($gp)
    j .L800241D8
     nop
.L80023E70:
    lui $v0, %hi(D_8009A0F7)
    lb $v0, %lo(D_8009A0F7)($v0)
    lw $v1, %gp_rel(order_picked_member)($gp)
    sw $zero, %gp_rel(order_member_picked)($gp)
    bne $v1, $v0, .L80023EF0
     addu $v0, $s1, $v1
    lbu $v1, -0x6C8($v0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800241D8
     sll $v0, $v1, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C758)
    addiu $at, $at, %lo(D_8009C758)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_8009C758)
    addiu $at, $at, %lo(D_8009C758)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    j .L800241D8
     nop
.L80023EF0:
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    addiu $a0, $s1, -0x6C8
    lw $v0, %gp_rel(order_picked_member)($gp)
    lui $v1, %hi(D_8009A0F7)
    lb $v1, %lo(D_8009A0F7)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    lbu $a0, 0x0($v0)
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_8009A0F7)
    lb $v0, %lo(D_8009A0F7)($v0)
    addiu $a3, $sp, 0x38
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(D_8009A0F7)
    lb $v1, %lo(D_8009A0F7)($v1)
    lui $a0, %hi(memberBattleRecords)
    addiu $a0, $a0, %lo(memberBattleRecords)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a2, $v0, $a0
    addiu $t0, $a2, 0x440
.L80023F64:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L80023F64
     addiu $a3, $a3, 0x10
    lui $v1, %hi(D_8009A0F7)
    lb $v1, %lo(D_8009A0F7)($v1)
    lui $a0, %hi(memberBattleRecords)
    addiu $a0, $a0, %lo(memberBattleRecords)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lw $v1, %gp_rel(order_picked_member)($gp)
    addu $a3, $v0, $a0
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $a2, $v0, $a0
    addiu $t0, $a2, 0x440
.L80023FC8:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L80023FC8
     addiu $a3, $a3, 0x10
    addiu $a3, $sp, 0x38
    addiu $t0, $sp, 0x478
    lw $v0, %gp_rel(order_picked_member)($gp)
    lui $a0, %hi(memberBattleRecords)
    addiu $a0, $a0, %lo(memberBattleRecords)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $a2, $v1, $a0
.L80024018:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    sw $a1, 0xC($a2)
    addiu $a3, $a3, 0x10
    bne $a3, $t0, .L80024018
     addiu $a2, $a2, 0x10
    addiu $s2, $sp, 0x30
    addu $a0, $s2, $zero
    ori $s3, $zero, 0x100
    lui $s5, %hi(D_8009A0F7)
    addiu $s5, $s5, %lo(D_8009A0F7)
    ori $s0, $zero, 0x1
    sh $s3, 0x30($sp)
    sh $s3, 0x34($sp)
    lbu $v0, 0x0($s5)
    lw $a1, %gp_rel(order_picked_member)($gp)
    lui $s6, %hi(party_palettes)
    addiu $s6, $s6, %lo(party_palettes)
    sh $s0, 0x36($sp)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $a1, $a1, 9
    addu $a1, $a1, $s6
    addiu $v0, $v0, 0x1ED
    jal StoreImage
     sh $v0, 0x32($sp)
    lb $a1, 0x0($s5)
    lw $v0, %gp_rel(order_picked_member)($gp)
    addu $a0, $s2, $zero
    sh $s3, 0x30($sp)
    sh $s3, 0x34($sp)
    sh $s0, 0x36($sp)
    sll $a1, $a1, 9
    addu $a1, $a1, $s6
    addiu $v0, $v0, 0x1ED
    jal StoreImage
     sh $v0, 0x32($sp)
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x340
    ori $a2, $zero, 0x100
    ori $s4, $zero, 0x3C0
    ori $s1, $zero, 0x18
    lw $v1, %gp_rel(order_picked_member)($gp)
    ori $s0, $zero, 0x30
    sh $s4, 0x30($sp)
    sh $s1, 0x34($sp)
    sh $s0, 0x36($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x138
    jal MoveImage
     sh $v0, 0x32($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s2, $zero
    lw $v0, %gp_rel(order_picked_member)($gp)
    ori $a1, $zero, 0x3C0
    sh $s4, 0x30($sp)
    sh $s1, 0x34($sp)
    sh $s0, 0x36($sp)
    lb $v1, 0x0($s5)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 4
    addiu $a2, $a2, 0x138
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x138
    jal MoveImage
     sh $v0, 0x32($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x3C0
    lb $v1, 0x0($s5)
    ori $v0, $zero, 0x340
    sh $v0, 0x30($sp)
    sh $s3, 0x32($sp)
    sh $s1, 0x34($sp)
    sh $s0, 0x36($sp)
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 4
    jal MoveImage
     addiu $a2, $a2, 0x138
    jal DrawSync
     addu $a0, $zero, $zero
    jal PartyPalettesLoad
     addu $a0, $s6, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    j .L800241D8
     nop
.L800241A8:
    beq $v0, $zero, .L800241D8
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x4
    lw $v0, %gp_rel(order_member_picked)($gp)
    nop
    beq $v0, $zero, .L800241D4
     addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(order_member_picked)($gp)
    j .L800241D8
     nop
.L800241D4:
    sw $zero, %gp_rel(main_menu_cursor)($gp)
.L800241D8:
    jal GetMenuTransition
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80024314
     addiu $s2, $sp, 0x30
    lw $v0, %gp_rel(main_menu_state)($gp)
    nop
    bne $v0, $v1, .L80024318
     addu $a1, $s2, $zero
    lw $v1, %gp_rel(main_menu_cursor)($gp)
    nop
    beq $v1, $v0, .L8002429C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80024228
     nop
    beq $v1, $zero, .L8002423C
     nop
    j .L80024310
     nop
.L80024228:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002425C
     addiu $s2, $sp, 0x30
    j .L80024314
     nop
.L8002423C:
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    ori $a0, $zero, 0x10B
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    j .L80024308
     addiu $a1, $a1, 0xD
.L8002425C:
    lw $t3, 0x478($sp)
    nop
    andi $v0, $t3, 0x2
    beq $v0, $zero, .L800242D0
     nop
    lw $v0, %gp_rel(order_member_picked)($gp)
    nop
    beq $v0, $zero, .L800242A0
     addiu $a0, $zero, -0x4
    lw $v0, %gp_rel(order_picked_member)($gp)
    nop
    sll $a1, $v0, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x2B
.L8002429C:
    lw $t3, 0x478($sp)
.L800242A0:
    nop
    andi $v0, $t3, 0x2
    beq $v0, $zero, .L800242D0
     nop
    lui $v0, %hi(D_8009A0D3)
    lb $v0, %lo(D_8009A0D3)($v0)
    ori $a0, $zero, 0x10B
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0xD
.L800242D0:
    lw $v1, %gp_rel(main_menu_cursor)($gp)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_8009A0D3)
    addiu $at, $at, %lo(D_8009A0D3)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    addu $a0, $zero, $zero
    sll $a1, $v0, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x2F
.L80024308:
    jal DrawWindowHand
     nop
.L80024310:
    addiu $s2, $sp, 0x30
.L80024314:
    addu $a1, $s2, $zero
.L80024318:
    lw $v1, %gp_rel(menu_picture)($gp)
    ori $v0, $zero, 0x5
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x34($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x36($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x30($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lw $a0, %gp_rel(menu_picture)($gp)
    jal DrawMenuTitleLow
     lui $s1, 0x6666
    lh $v1, %gp_rel(menu_slide)($gp)
    ori $s1, $s1, 0x6667
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    mult $v0, $s1
    ori $a0, $zero, 0xC0
    lui $a2, %hi(mapName)
    addiu $a2, $a2, %lo(mapName)
    ori $a3, $zero, 0x7
    sra $v0, $v0, 31
    mfhi $t3
    sra $v1, $t3, 3
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x11C
    subu $v0, $v0, $v1
    addiu $a1, $v0, 0x6
    jal DrawMenuTextLow
     sw $v0, 0x480($sp)
    addiu $a0, $sp, 0x28
    ori $a1, $zero, 0xB8
    ori $a3, $zero, 0xB4
    lw $a2, 0x480($sp)
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    lh $v1, %gp_rel(menu_slide)($gp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    mult $v0, $s1
    ori $a1, $zero, 0xAA
    lui $s0, %hi(time_and_gil_labels)
    addiu $s0, $s0, %lo(time_and_gil_labels)
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x7
    sra $v0, $v0, 31
    mfhi $t3
    sra $v1, $t3, 3
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1CE
    subu $s3, $v0, $v1
    jal DrawMenuTextLow
     addiu $a0, $s3, 0x4
    addiu $a0, $s3, 0x5
    ori $a1, $zero, 0xB8
    addiu $a2, $s0, 0xC
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(play_seconds)
    lw $a0, %lo(play_seconds)($a0)
    jal GetHours
     ori $s0, $zero, 0x7
    addiu $a0, $s3, 0x1F
    ori $a1, $zero, 0xAC
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addiu $a0, $s3, 0x2C
    ori $a1, $zero, 0xAD
    ori $a2, $zero, 0xD5
    lui $v0, %hi(game_time_fraction)
    lw $v0, %lo(game_time_fraction)($v0)
    ori $a3, $zero, 0x7FFF
    sltu $a3, $a3, $v0
    xori $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignLow
     andi $a3, $a3, 0x7
    lui $a0, %hi(play_seconds)
    lw $a0, %lo(play_seconds)($a0)
    jal GetMinutes
     ori $fp, $zero, 0x1D
    addiu $a0, $s3, 0x32
    ori $a1, $zero, 0xAC
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    addiu $a0, $s3, 0x3E
    ori $a1, $zero, 0xAD
    ori $a2, $zero, 0xD5
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(play_seconds)
    lw $a0, %lo(play_seconds)($a0)
    jal GetClockSeconds
     ori $s7, $zero, 0x1F
    addiu $a0, $s3, 0x43
    ori $a1, $zero, 0xAC
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    addiu $a0, $s3, 0xB
    ori $a1, $zero, 0xBA
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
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
    addiu $a0, $sp, 0x28
    addu $a1, $s3, $zero
    ori $a2, $zero, 0xA4
    ori $a3, $zero, 0x56
    ori $v0, $zero, 0x24
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    lh $v0, %gp_rel(menu_slide)($gp)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    mult $v1, $s1
    addu $s2, $zero, $zero
    ori $t3, $zero, 0x2E
    ori $s6, $zero, 0x12
    sw $t3, 0x490($sp)
    ori $t3, $zero, 0x11
    sw $t3, 0x480($sp)
    sra $v1, $v1, 31
    mfhi $t3
    sra $v0, $t3, 3
    subu $v0, $v0, $v1
    addiu $s3, $v0, -0xB8
    addiu $v0, $v0, 0x13
    sw $v0, 0x488($sp)
.L800245BC:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    ori $t3, $zero, 0xFF
    beq $v0, $t3, .L80024908
     addiu $a0, $s3, 0x66
    sll $v0, $v0, 2
    lui $t3, %hi(characterRecordNumbers)
    addiu $t3, $t3, %lo(characterRecordNumbers)
    addu $v0, $v0, $t3
    lbu $s5, 0x0($v0)
    addu $a1, $s7, $zero
    sll $v0, $s5, 5
    addu $v0, $v0, $s5
    sll $s1, $v0, 2
    lui $at, %hi(D_8009C758)
    addiu $at, $at, %lo(D_8009C758)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    addu $a2, $s2, $zero
    xori $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sll $s0, $v0, 1
    addu $s0, $s0, $v0
    jal DrawMemberSummaryLow
     sll $s0, $s0, 3
    addu $s0, $s3, $s0
    addiu $a0, $s0, 0x16
    addu $a1, $fp, $zero
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x38
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x30
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    addiu $v0, $s2, 0xD
    sw $zero, 0x10($sp)
    sw $v0, 0x20($sp)
    jal DrawPartyPortraitLow
     sw $zero, 0x24($sp)
    addiu $a0, $s3, 0xCB
    ori $a3, $zero, 0x6
    lw $a1, 0x490($sp)
    lui $at, %hi(D_8009C759)
    addiu $at, $at, %lo(D_8009C759)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    ori $v0, $zero, 0x80
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
    sw $v0, 0x14($sp)
    jal DrawShadedBarLow
     sw $v0, 0x18($sp)
    lui $at, %hi(D_8009C747)
    addiu $at, $at, %lo(D_8009C747)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    ori $t3, $zero, 0xFF
    bne $v0, $t3, .L80024710
     addu $s4, $s6, $zero
    lw $t3, 0x478($sp)
    nop
    sra $v0, $t3, 1
    andi $v0, $v0, 0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(limit_gauge_colours)
    addiu $at, $at, %lo(limit_gauge_colours)
    addu $at, $at, $v1
    lbu $t2, 0x0($at)
    lui $at, %hi(D_8004948D)
    addiu $at, $at, %lo(D_8004948D)
    addu $at, $at, $v1
    lbu $t1, 0x0($at)
    lui $at, %hi(D_8004948E)
    addiu $at, $at, %lo(D_8004948E)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    j .L80024784
     sll $v0, $s5, 5
.L80024710:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L80024750
     andi $v0, $v1, 0x20
    lui $t2, %hi(limit_gauge_colours)
    lbu $t2, %lo(limit_gauge_colours)($t2)
    lui $t1, %hi(D_8004948D)
    lbu $t1, %lo(D_8004948D)($t1)
    lui $t0, %hi(D_8004948E)
    lbu $t0, %lo(D_8004948E)($t0)
    j .L80024784
     sll $v0, $s5, 5
.L80024750:
    beq $v0, $zero, .L80024778
     ori $t2, $zero, 0x80
    lui $t2, %hi(D_80049492)
    lbu $t2, %lo(D_80049492)($t2)
    lui $t1, %hi(D_80049493)
    lbu $t1, %lo(D_80049493)($t1)
    lui $t0, %hi(D_80049494)
    lbu $t0, %lo(D_80049494)($t0)
    j .L80024784
     sll $v0, $s5, 5
.L80024778:
    ori $t1, $zero, 0x20
    ori $t0, $zero, 0x50
    sll $v0, $s5, 5
.L80024784:
    addu $v0, $v0, $s5
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C747)
    addiu $at, $at, %lo(D_8009C747)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    bgez $v0, .L800247BC
     addiu $a1, $s4, 0x31
    addiu $v0, $v0, 0xFF
.L800247BC:
    sra $a2, $v0, 8
    lw $a0, 0x488($sp)
    ori $a3, $zero, 0x6
    sw $t2, 0x10($sp)
    sw $t1, 0x14($sp)
    jal DrawShadedBarLow
     sw $t0, 0x18($sp)
    addiu $s0, $s3, 0xCA
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addiu $a1, $s4, 0x1B
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $t3, $zero, 0x40
    sw $t3, 0x10($sp)
    ori $t3, $zero, 0x8
    sw $t3, 0x14($sp)
    ori $t3, $zero, 0x7
    sw $t3, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $s4, 0x30
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $t3, $zero, 0x40
    sw $t3, 0x10($sp)
    ori $t3, $zero, 0x8
    sw $t3, 0x14($sp)
    ori $t3, $zero, 0x7
    sw $t3, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s3, 0xFA
    lui $t3, %hi(characterRecordNumbers)
    addiu $t3, $t3, %lo(characterRecordNumbers)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    addiu $a1, $s4, 0x27
    sll $v0, $v0, 2
    addu $v0, $v0, $t3
    lw $v1, 0x0($v0)
    ori $a3, $zero, 0x1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C746)
    addiu $at, $at, %lo(D_8009C746)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $t3, $zero, 0x7
    jal DrawNumberLow
     sw $t3, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x30
    ori $v0, $zero, 0x100
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    addiu $s1, $s3, 0xBA
    addu $a0, $s1, $zero
    addiu $a1, $s4, 0x10
    lui $s0, %hi(next_and_limit_labels)
    addiu $s0, $s0, %lo(next_and_limit_labels)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $a0, $s1, $zero
    addiu $a1, $s4, 0x25
    addiu $a2, $s0, 0xC
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L80024908:
    addiu $fp, $fp, 0x3C
    addiu $s7, $s7, 0x3C
    addiu $s6, $s6, 0x3C
    addiu $s2, $s2, 0x1
    lw $t3, 0x490($sp)
    slti $v0, $s2, 0x3
    addiu $t3, $t3, 0x3C
    bne $v0, $zero, .L800245BC
     sw $t3, 0x490($sp)
    addiu $a0, $sp, 0x28
    addu $a1, $s3, $zero
    ori $a3, $zero, 0x12C
    lw $a2, 0x480($sp)
    ori $v0, $zero, 0xBE
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x28
    lw $v0, %gp_rel(main_menu_state)($gp)
    nop
    beq $v0, $zero, .L80024970
     ori $s0, $zero, 0x2
    beq $v0, $s0, .L800249A4
     nop
    j .L800249D0
     nop
.L80024970:
    lhu $v0, %gp_rel(menu_slide)($gp)
    lhu $v1, %gp_rel(menu_slide_speed)($gp)
    nop
    addu $v0, $v0, $v1
    sh $v0, %gp_rel(menu_slide)($gp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800249D0
     ori $v0, $zero, 0x14
    sh $v0, %gp_rel(menu_slide)($gp)
    j .L800249CC
     ori $v0, $zero, 0x1
.L800249A4:
    lhu $v0, %gp_rel(menu_slide)($gp)
    lhu $v1, %gp_rel(menu_slide_speed)($gp)
    nop
    addu $v0, $v0, $v1
    sh $v0, %gp_rel(menu_slide)($gp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x65
    bne $v0, $zero, .L800249D0
     addiu $v0, $zero, -0x1
.L800249CC:
    sw $v0, %gp_rel(main_menu_state)($gp)
.L800249D0:
    lw $ra, 0x4BC($sp)
    lw $fp, 0x4B8($sp)
    lw $s7, 0x4B4($sp)
    lw $s6, 0x4B0($sp)
    lw $s5, 0x4AC($sp)
    lw $s4, 0x4A8($sp)
    lw $s3, 0x4A4($sp)
    lw $s2, 0x4A0($sp)
    lw $s1, 0x49C($sp)
    lw $s0, 0x498($sp)
    addiu $sp, $sp, 0x4C0
    jr $ra
     nop

# @routine main 80024A04 MainMenuShowLastPicture
# WHAT IT DOES: Leaves the menu with the second picture drawn and the first one shown.
# HOW: Gives the chip the records of the two.
# Entry: nothing. Exit: nothing.
.section .text.MainMenuShowLastPicture, "ax", @progbits
.globl MainMenuShowLastPicture
MainMenuShowLastPicture:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(menu_display_envs)
    addiu $a0, $a0, %lo(menu_display_envs)
    jal PutDispEnv
     nop
    lui $a0, %hi(D_80070700)
    addiu $a0, $a0, %lo(D_80070700)
    jal PutDrawEnv
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024A3C RunMainMenu
# WHAT IT DOES: Runs the main menu and all menus below it until it is closed.
# HOW: Works out the values of the party, keeps the palettes of video memory and gives them back at the
# end. Each picture runs the routine of the screen that is open, or of the last one while the change to the
# next has not come to its middle. With a message the menu opens for a special case, and a text blinks.
# Entry: a message, or nothing. Exit: 0.
.section .text.RunMainMenu, "ax", @progbits
.globl RunMainMenu
RunMainMenu:
    addiu $sp, $sp, -0x750
    sw $s0, 0x738($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x74C($sp)
    sw $s4, 0x748($sp)
    sw $s3, 0x744($sp)
    sw $s2, 0x740($sp)
    sw $s1, 0x73C($sp)
    sw $s0, %gp_rel(menu_transition)($gp)
    sw $zero, %gp_rel(main_menu_state)($gp)
    sw $zero, %gp_rel(last_menu_title)($gp)
    sw $zero, %gp_rel(menu_title)($gp)
    sw $zero, %gp_rel(last_menu_screen)($gp)
    sw $zero, %gp_rel(menu_screen)($gp)
    lui $at, %hi(menu_draw_flag)
    sb $zero, %lo(menu_draw_flag)($at)
    bne $a0, $zero, .L80024AA0
     addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    jal SetMenuMessagePlace
     addu $a2, $zero, $zero
    lui $at, %hi(button_script_running)
    sw $zero, %lo(button_script_running)($at)
    j .L80024AB0
     nop
.L80024AA0:
    jal StartMenuTutorial
     nop
    lui $at, %hi(button_script_running)
    sw $s0, %lo(button_script_running)($at)
.L80024AB0:
    lui $s0, %hi(visible_menu_items_low)
    lbu $s0, %lo(visible_menu_items_low)($s0)
    nop
    andi $v0, $s0, 0x4
    beq $v0, $zero, .L80024AD4
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(materia_menu_visible)($gp)
    j .L80024ADC
     addu $s0, $zero, $zero
.L80024AD4:
    sb $zero, %gp_rel(materia_menu_visible)($gp)
    addu $s0, $zero, $zero
.L80024ADC:
    ori $s1, $zero, 0xFF
.L80024AE0:
    andi $a0, $s0, 0xFFFF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s1, .L80024B18
     nop
    jal ComputeMemberStats
     nop
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
    jal UpdatePartyWideBonuses
     nop
.L80024B18:
    addiu $s0, $s0, 0x1
    andi $v0, $s0, 0xFFFF
    sltiu $v0, $v0, 0x3
    bne $v0, $zero, .L80024AE0
     nop
    lui $a0, %hi(menu_draw_envs)
    addiu $a0, $a0, %lo(menu_draw_envs)
    lui $a1, %hi(menu_display_envs)
    addiu $a1, $a1, %lo(menu_display_envs)
    jal MenuPicturesSetUp
     addu $s0, $zero, $zero
    ori $v0, $zero, 0x64
    sh $v0, %gp_rel(menu_slide)($gp)
    addiu $v0, $zero, -0x3
    sh $v0, %gp_rel(menu_slide_speed)($gp)
    jal PartyPalettesStore
     addiu $a0, $sp, 0x20
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesLoad
     addiu $s4, $zero, -0x1
    sw $zero, %gp_rel(main_menu_state)($gp)
    jal OpenMainMenu
     nop
    lui $s3, %hi(main_menu_message)
    addiu $s3, $s3, %lo(main_menu_message)
    addiu $s1, $sp, 0x720
    lui $s2, %hi(menu_screen_runs)
    addiu $s2, $s2, %lo(menu_screen_runs)
    sw $zero, %gp_rel(menu_picture)($gp)
.L80024B90:
    jal PadUpdateMenus
     nop
    lw $v0, %gp_rel(menu_picture)($gp)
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
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    lui $v0, %hi(main_menu_draw_lists)
    addiu $v0, $v0, %lo(main_menu_draw_lists)
    addu $a0, $a0, $v0
    sw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal ClearOTag
     ori $a1, $zero, 0x14
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal DrawListSet
     nop
    lui $v0, %hi(button_script_running)
    lw $v0, %lo(button_script_running)($v0)
    nop
    beq $v0, $zero, .L80024C64
     nop
    lw $v0, %gp_rel(main_menu_state)($gp)
    nop
    beq $v0, $s4, .L80024C64
     andi $v0, $s0, 0x10
    beq $v0, $zero, .L80024C64
     ori $a0, $zero, 0x28
    ori $a1, $zero, 0xCE
    addu $a2, $s3, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x4
    jal GetTextWidthLow
     addu $a0, $s3, $zero
    ori $v1, $zero, 0x18
    sw $v1, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x20
    ori $a2, $zero, 0xC8
    jal SetMenuRect
     addiu $a3, $v0, 0x10
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
.L80024C64:
    jal DrawMenuMessageLow
     nop
    jal GetMenuTransition
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80024C90
     addiu $v0, $v1, -0x4
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80024C9C
     nop
.L80024C90:
    lw $v0, %gp_rel(last_menu_screen)($gp)
    j .L80024CA8
     sll $v0, $v0, 2
.L80024C9C:
    lw $v0, %gp_rel(menu_screen)($gp)
    nop
    sll $v0, $v0, 2
.L80024CA8:
    addu $v0, $v0, $s2
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_display_envs)
    addiu $v0, $v0, %lo(menu_display_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal DrawOTag
     addiu $s0, $s0, 0x1
    lw $v0, %gp_rel(menu_picture)($gp)
    lw $v1, %gp_rel(main_menu_state)($gp)
    xori $v0, $v0, 0x1
    sw $v0, %gp_rel(menu_picture)($gp)
    bne $v1, $s4, .L80024B90
     nop
    jal PartyPalettesLoad
     addiu $a0, $sp, 0x20
    jal MainMenuShowLastPicture
     nop
    lui $at, %hi(button_script_running)
    sw $zero, %lo(button_script_running)($at)
    jal VSync
     ori $a0, $zero, 0x4
    addu $v0, $zero, $zero
    lw $ra, 0x74C($sp)
    lw $s4, 0x748($sp)
    lw $s3, 0x744($sp)
    lw $s2, 0x740($sp)
    lw $s1, 0x73C($sp)
    lw $s0, 0x738($sp)
    addiu $sp, $sp, 0x750
    jr $ra
     nop
