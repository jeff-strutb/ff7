# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D8A24 ClearBattleMenuValueList
# WHAT IT DOES: Empties a list of numbers. Nothing is known to call it.
# HOW: Sets their count to 0.
# Entry: nothing. Exit: battle_menu_list_count.
.section .text.ClearBattleMenuValueList, "ax", @progbits
.globl ClearBattleMenuValueList
ClearBattleMenuValueList:
    lui $at, %hi(battle_menu_list_count)
    sw $zero, %lo(battle_menu_list_count)($at)
    jr $ra
     nop

# @routine battle 800D8A34 AddBattleMenuValue
# WHAT IT DOES: Puts a number at the end of that list. Nothing is known to call it.
# HOW: Writes it behind the last one and counts it.
# Entry: the number. Exit: battle_menu_list and battle_menu_list_count.
.section .text.AddBattleMenuValue, "ax", @progbits
.globl AddBattleMenuValue
AddBattleMenuValue:
    lui $v0, %hi(battle_menu_list_count)
    lw $v0, %lo(battle_menu_list_count)($v0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 2
    lui $at, %hi(battle_menu_list_count)
    sw $v1, %lo(battle_menu_list_count)($at)
    lui $at, %hi(battle_menu_list)
    addiu $at, $at, %lo(battle_menu_list)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    jr $ra
     nop

# @routine battle 800D8A68 BattleMenuEmptyCallC
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.BattleMenuEmptyCallC, "ax", @progbits
.globl BattleMenuEmptyCallC
BattleMenuEmptyCallC:
    jr $ra
     nop

# @routine battle 800D8A70 SetBattleMenuRate
# WHAT IT DOES: Sets how many screen refreshes one picture of the battle lasts.
# HOW: Keeps the number for the wait at the change of pictures.
# Entry: the number. Exit: battle_picture_refreshes.
.section .text.SetBattleMenuRate, "ax", @progbits
.globl SetBattleMenuRate
SetBattleMenuRate:
    lui $at, %hi(battle_picture_refreshes)
    sb $a0, %lo(battle_picture_refreshes)($at)
    jr $ra
     nop

# @routine battle 800D8A80 SwapBattleDrawBuffers
# WHAT IT DOES: Makes the other of the two pictures the one that is worked on.
# HOW: Waits until the drawing is done and the picture has been shown long enough.
# Entry: nothing. Exit: what the wait gives back; battle_frame and battle_frame_side.
.section .text.SwapBattleDrawBuffers, "ax", @progbits
.globl SwapBattleDrawBuffers
SwapBattleDrawBuffers:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(battle_picture_refreshes)
    lbu $a0, %lo(battle_picture_refreshes)($a0)
    jal VSync
     nop
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    lui $a0, %hi(battle_frames)
    addiu $a0, $a0, %lo(battle_frames)
    bne $v1, $a0, .L800D8ABC
     nop
    addiu $a0, $a0, 0x40F4
.L800D8ABC:
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $at, %hi(battle_frame)
    sw $a0, %lo(battle_frame)($at)
    xori $v1, $v1, 0x1
    lui $at, %hi(battle_frame_side)
    sw $v1, %lo(battle_frame_side)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D8AE8 PlayBattlePauseSound
# WHAT IT DOES: Plays a sound of the pause.
# HOW: Writes the number three times, as the command, the sound of the left side and that of the right side.
# Entry: the number. Exit: nothing.
.section .text.PlayBattlePauseSound, "ax", @progbits
.globl PlayBattlePauseSound
PlayBattlePauseSound:
    addiu $sp, $sp, -0x18
    lui $at, %hi(sound_command)
    sh $a0, %lo(sound_command)($at)
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D8B24 CancelBattlePause
# WHAT IT DOES: Ends the pause of the battle.
# HOW: Plays its sound only when the battle was paused.
# Entry: nothing. Exit: isBattlePaused.
.section .text.CancelBattlePause, "ax", @progbits
.globl CancelBattlePause
CancelBattlePause:
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800D8B40
     sw $ra, 0x10($sp)
    jal PlayBattlePauseSound
     ori $a0, $zero, 0x98
.L800D8B40:
    lui $at, %hi(isBattlePaused)
    sb $zero, %lo(isBattlePaused)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D8B58 JoinBattleDrawingLists
# WHAT IT DOES: Joins the lists of the complete picture into one.
# HOW: The end of each list gets the address of the next one's beginning. The things by depth stand between the short
#      lists.
# Entry: battle_frame_side says which picture is worked on; the other is complete. Exit: the lists.
.section .text.JoinBattleDrawingLists, "ax", @progbits
.globl JoinBattleDrawingLists
JoinBattleDrawingLists:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8B8C
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_80103554)
    addiu $v0, $v0, %lo(D_80103554)
    j .L800D8B9C
     ori $v1, $v1, 0xFFFF
.L800D8B8C:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF460)
    addiu $v0, $v0, %lo(D_800FF460)
.L800D8B9C:
    and $v1, $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800FF494)
    addiu $at, $at, %lo(D_800FF494)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8BE4
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_8010355C)
    addiu $v0, $v0, %lo(D_8010355C)
    j .L800D8BF4
     ori $v1, $v1, 0xFFFF
.L800D8BE4:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF468)
    addiu $v0, $v0, %lo(D_800FF468)
.L800D8BF4:
    and $v1, $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800FF464)
    addiu $at, $at, %lo(D_800FF464)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8C3C
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_80103550)
    addiu $v0, $v0, %lo(D_80103550)
    j .L800D8C4C
     ori $v1, $v1, 0xFFFF
.L800D8C3C:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF45C)
    addiu $v0, $v0, %lo(D_800FF45C)
.L800D8C4C:
    and $v1, $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800FF46C)
    addiu $at, $at, %lo(D_800FF46C)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8C94
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_80103584)
    addiu $v0, $v0, %lo(D_80103584)
    j .L800D8CA4
     ori $v1, $v1, 0xFFFF
.L800D8C94:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF490)
    addiu $v0, $v0, %lo(D_800FF490)
.L800D8CA4:
    and $v1, $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800FB460)
    addiu $at, $at, %lo(D_800FB460)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8CEC
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_801035C8)
    addiu $v0, $v0, %lo(D_801035C8)
    j .L800D8CFC
     ori $v1, $v1, 0xFFFF
.L800D8CEC:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF4D4)
    addiu $v0, $v0, %lo(D_800FF4D4)
.L800D8CFC:
    and $v1, $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800FF470)
    addiu $at, $at, %lo(D_800FF470)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    bne $v1, $zero, .L800D8D44
     andi $a0, $v0, 0x40F4
    lui $v1, 0xFF
    lui $v0, %hi(D_801035D0)
    addiu $v0, $v0, %lo(D_801035D0)
    j .L800D8D54
     ori $v1, $v1, 0xFFFF
.L800D8D44:
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_800FF4DC)
    addiu $v0, $v0, %lo(D_800FF4DC)
.L800D8D54:
    and $v0, $v0, $v1
    lui $at, %hi(D_800FF4D8)
    addiu $at, $at, %lo(D_800FF4D8)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800D8D70 RunBattleMenu
# WHAT IT DOES: Draws the battle menu, reads the buttons and works the menu for one step.
# HOW: It runs beside the battle, also while the battle's own picture is still being drawn. When the battle has
#      finished a picture, that is shown and its drawing begins. The menu's lists are then pushed in between: the
#      drawing is broken off, the menu's list is drawn and the rest goes on behind it. First the hand at the target, then
#      the black ground and the windows. The start button pauses the battle, which also stops the gauges.
# Entry: nothing. Exit: how many steps there were; battleMenuFrame.
.section .text.RunBattleMenu, "ax", @progbits
.globl RunBattleMenu
RunBattleMenu:
    lui $v1, %hi(shown_frame_side)
    lw $v1, %lo(shown_frame_side)($v1)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $at, %hi(battle_picture_changed)
    sw $zero, %lo(battle_picture_changed)($at)
    beq $v1, $v0, .L800D8E50
     ori $v0, $zero, 0x1
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $at, %hi(battle_picture_changed)
    sw $v0, %lo(battle_picture_changed)($at)
    jal PutDispEnv
     addiu $a0, $a0, 0x5C
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    jal PutDrawEnv
     nop
    lui $v0, %hi(hitsShownStart)
    lbu $v0, %lo(hitsShownStart)($v0)
    nop
    bne $v0, $zero, .L800D8E00
     nop
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    nop
    lbu $a1, 0x19($a0)
    lbu $a2, 0x1A($a0)
    lbu $a3, 0x1B($a0)
    jal ClearImage
     nop
.L800D8E00:
    jal JoinBattleDrawingLists
     nop
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $a0, %hi(D_800FF4D0)
    addiu $a0, $a0, %lo(D_800FF4D0)
    bne $v0, $zero, .L800D8E24
     nop
    addiu $a0, $a0, 0x40F4
.L800D8E24:
    jal DrawOTag
     nop
    lui $v0, %hi(D_80163B5E)
    lhu $v0, %lo(D_80163B5E)($v0)
    nop
    lui $at, %hi(readyMembersShown)
    sh $v0, %lo(readyMembersShown)($at)
    jal HideBattlePointer
     nop
    lui $at, %hi(battle_menu_list_count)
    sw $zero, %lo(battle_menu_list_count)($at)
.L800D8E50:
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(menu_buffer_side)
    sw $v0, %lo(menu_buffer_side)($at)
    jal BattleMenuPrepareDraw
     nop
    ori $a1, $zero, 0x2
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    lui $s1, %hi(target_hand_lists)
    addiu $s1, $s1, %lo(target_hand_lists)
    sll $a0, $a0, 4
    jal ClearOTag
     addu $a0, $a0, $s1
    ori $a1, $zero, 0x40
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    lui $v0, %hi(battle_menu_lists)
    addiu $v0, $v0, %lo(battle_menu_lists)
    sll $a0, $a0, 8
    jal ClearOTag
     addu $a0, $a0, $v0
    jal BreakDraw
     nop
    addu $s0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L800D8F10
     ori $v1, $zero, 0x3
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    nop
    sll $a0, $a0, 4
    jal DrawBattleTargetPointerLow
     addu $a0, $a0, $s1
.L800D8EE0:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800D8EE0
     addu $a1, $s0, $zero
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    lui $v0, %hi(target_hand_lists)
    addiu $v0, $v0, %lo(target_hand_lists)
    sll $a0, $a0, 4
    jal ContinueDraw
     addu $a0, $a0, $v0
    ori $v1, $zero, 0x3
.L800D8F10:
    lui $a2, %hi(menu_ground_tiles)
    addiu $a2, $a2, %lo(menu_ground_tiles)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $a0, $zero, 0x4A
    sll $v0, $v0, 4
    lui $at, %hi(D_800F552B)
    addiu $at, $at, %lo(D_800F552B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $v1, $zero, 0x60
    sll $v0, $v0, 4
    lui $at, %hi(D_800F552F)
    addiu $at, $at, %lo(D_800F552F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $v1, $zero, 0x140
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    sh $v1, 0xC($v0)
    sb $zero, 0x4($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s1, %hi(battle_menu_lists)
    addiu $s1, $s1, %lo(battle_menu_lists)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $a0, 0xE($v0)
    sll $v1, $v1, 4
    addu $v1, $v1, $a2
    sb $zero, 0x5($v1)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    sb $zero, 0x6($v0)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    nop
    sll $a0, $a1, 8
    addu $a0, $a0, $s1
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $a2
    ori $a2, $zero, 0xA6
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s2, %hi(menu_drawing_environment)
    addiu $s2, $s2, %lo(menu_drawing_environment)
    bne $v0, $zero, .L800D8FF4
     nop
    ori $a2, $zero, 0x196
.L800D8FF4:
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $s0, %hi(menu_area_packet)
    addiu $s0, $s0, %lo(menu_area_packet)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F5BEC)
    sb $zero, %lo(D_800F5BEC)($at)
    lui $at, %hi(D_800F5BEB)
    sb $v0, %lo(D_800F5BEB)($at)
    jal SetDrawEnv
     addu $a1, $s2, $zero
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    addu $a1, $s0, $zero
    sll $a0, $a0, 8
    jal AddPrim
     addu $a0, $a0, $s1
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    addiu $v0, $s1, 0x4
    sll $a0, $a0, 8
    jal DrawBattleWindowsLow
     addu $a0, $a0, $v0
    jal BreakDraw
     nop
    addu $s0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L800D90A8
     nop
.L800D907C:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800D907C
     addu $a1, $s0, $zero
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    lui $v0, %hi(battle_menu_lists)
    addiu $v0, $v0, %lo(battle_menu_lists)
    sll $a0, $a0, 8
    jal ContinueDraw
     addu $a0, $a0, $v0
.L800D90A8:
    jal PadUpdateMenus
     nop
    lui $v1, %hi(shown_frame_side)
    lw $v1, %lo(shown_frame_side)($v1)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    beq $v1, $v0, .L800D90FC
     nop
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    lui $at, %hi(shown_frame_side)
    sw $v0, %lo(shown_frame_side)($at)
    jal PadUpdateBattle
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    lui $at, %hi(battle_paused)
    sb $v0, %lo(battle_paused)($at)
.L800D90FC:
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800D9118
     nop
    jal UpdateBattleMenu
     nop
.L800D9118:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800D917C
     ori $v0, $zero, 0x4
    lui $v1, %hi(battleShowState)
    lbu $v1, %lo(battleShowState)($v1)
    nop
    bne $v1, $v0, .L800D917C
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(isBattlePaused)
    sb $v0, %lo(isBattlePaused)($at)
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    beq $v0, $zero, .L800D9174
     ori $a0, $zero, 0x98
    ori $a0, $zero, 0x99
.L800D9174:
    jal PlayBattlePauseSound
     nop
.L800D917C:
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800D9198
     nop
    jal UpdateAtbGauges
     nop
.L800D9198:
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(battleMenuFrame)
    sw $v0, %lo(battleMenuFrame)($at)
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800D91D4 SetBattleMenuScreen
# WHAT IT DOES: Sets the screen up for a battle.
# HOW: The middle of the picture is where the middle of the view is drawn. Both pictures lie one above the other, 240
#      lines apart, each drawn while the other is shown. Everything is made black once. The stage leaves out the lowest 74
#      lines, which the menu has, and the upper and lower 8 of the rest.
# Entry: width and height of the screen, how far away it is, the colour behind the stage. Exit: battle_frames.
.section .text.SetBattleMenuScreen, "ax", @progbits
.globl SetBattleMenuScreen
SetBattleMenuScreen:
    addiu $sp, $sp, -0x40
    sw $s6, 0x30($sp)
    lbu $s6, 0x50($sp)
    sw $s7, 0x34($sp)
    lbu $s7, 0x54($sp)
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a2, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a3, $zero
    sw $ra, 0x38($sp)
    sw $s2, 0x20($sp)
    jal PadUpdateMenus
     sw $s1, 0x1C($sp)
    jal PadUpdateBattle
     ori $s2, $zero, 0x1
    jal InitGeom
     nop
    srl $a0, $s3, 31
    addu $a0, $s3, $a0
    sra $a0, $a0, 1
    srl $a1, $s4, 31
    addu $a1, $s4, $a1
    jal SetGeomOffset
     sra $a1, $a1, 1
    jal SetGeomScreen
     addu $a0, $s0, $zero
    lui $s1, %hi(battle_frames)
    addiu $s1, $s1, %lo(battle_frames)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x1D8
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $at, %hi(D_800FB408)
    sb $s2, %lo(D_800FB408)($at)
    lui $at, %hi(D_800FB407)
    sb $s2, %lo(D_800FB407)($at)
    jal PutDrawEnv
     addu $a0, $s1, $zero
    jal VSync
     addu $a0, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    addiu $s0, $s4, -0x4A
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s1, 0x40F4
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    addu $a3, $s3, $zero
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s1, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    addu $a3, $s3, $zero
    jal SetDefDispEnv
     sw $s4, 0x10($sp)
    addiu $a0, $s1, 0x4150
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    jal SetDefDispEnv
     sw $s4, 0x10($sp)
    lui $v0, %hi(D_800FB3F2)
    lhu $v0, %lo(D_800FB3F2)($v0)
    lui $v1, %hi(D_800FB3F6)
    lhu $v1, %lo(D_800FB3F6)($v1)
    addiu $v0, $v0, 0x8
    lui $at, %hi(D_800FB3F2)
    sh $v0, %lo(D_800FB3F2)($at)
    lui $v0, %hi(D_800FF4E6)
    lhu $v0, %lo(D_800FF4E6)($v0)
    addiu $v1, $v1, -0x8
    lui $at, %hi(D_800FB3F6)
    sh $v1, %lo(D_800FB3F6)($at)
    lui $v1, %hi(D_800FF4EA)
    lhu $v1, %lo(D_800FF4EA)($v1)
    lui $at, %hi(D_800FF4FC)
    sb $zero, %lo(D_800FF4FC)($at)
    lui $at, %hi(D_800FB408)
    sb $zero, %lo(D_800FB408)($at)
    lui $at, %hi(D_800FF4FB)
    sb $zero, %lo(D_800FF4FB)($at)
    lui $at, %hi(D_800FB407)
    sb $zero, %lo(D_800FB407)($at)
    lui $at, %hi(D_800FF4FA)
    sb $s2, %lo(D_800FF4FA)($at)
    lui $at, %hi(D_800FB406)
    sb $s2, %lo(D_800FB406)($at)
    lui $at, %hi(D_800FB409)
    sb $s5, %lo(D_800FB409)($at)
    lui $at, %hi(D_800FF4FD)
    sb $s5, %lo(D_800FF4FD)($at)
    lui $at, %hi(D_800FB40A)
    sb $s6, %lo(D_800FB40A)($at)
    lui $at, %hi(D_800FB40B)
    sb $s7, %lo(D_800FB40B)($at)
    lui $at, %hi(D_800FF4FE)
    sb $s6, %lo(D_800FF4FE)($at)
    lui $at, %hi(D_800FF4FF)
    sb $s7, %lo(D_800FF4FF)($at)
    addiu $v0, $v0, 0x8
    addiu $v1, $v1, -0x8
    lui $at, %hi(D_800FF4E6)
    sh $v0, %lo(D_800FF4E6)($at)
    lui $at, %hi(D_800FF4EA)
    sh $v1, %lo(D_800FF4EA)($at)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D93D4 BattleMenuFrameNothing
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.BattleMenuFrameNothing, "ax", @progbits
.globl BattleMenuFrameNothing
BattleMenuFrameNothing:
    jr $ra
     nop
