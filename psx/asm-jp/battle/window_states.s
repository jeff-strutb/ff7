# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D9C10 LimitDrawingToBattleWindow
# WHAT IT DOES: Limits the drawing to the inside of a window's list, so that a list that moves is cut at the frame.
# HOW: The part of the window that is seen, 3 lines less above and below.
# Entry: the window. Exit: one packet in the kernel's drawing list.
.section .text.LimitDrawingToBattleWindow, "ax", @progbits
.globl LimitDrawingToBattleWindow
LimitDrawingToBattleWindow:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $v1, $zero, .L800D9C78
     nop
    j .L800D9C7C
     addiu $a2, $a2, 0x196
.L800D9C78:
    addiu $a2, $a2, 0xA6
.L800D9C7C:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    lui $a0, %hi(menu_drawing_environment)
    addiu $a0, $a0, %lo(menu_drawing_environment)
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $a0, %hi(D_800F5BEC)
    addiu $a0, $a0, %lo(D_800F5BEC)
    ori $v0, $zero, 0x1
    sb $zero, 0x0($a0)
    lui $at, %hi(D_800F5BEB)
    sb $v0, %lo(D_800F5BEB)($at)
    lui $at, %hi(D_800F23E4)
    addiu $at, $at, %lo(D_800F23E4)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $a1, $a0, -0x16
    addu $v0, $v0, $v1
    lui $at, %hi(menu_drawing_environment)
    sh $v0, %lo(menu_drawing_environment)($at)
    lui $at, %hi(D_800F23E6)
    addiu $at, $at, %lo(D_800F23E6)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    bne $v0, $zero, .L800D9D48
     addu $v0, $v1, $a0
    j .L800D9D50
     addiu $v0, $v0, 0x199
.L800D9D48:
    addu $v0, $a0, $v1
    addiu $v0, $v0, 0xA9
.L800D9D50:
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    lui $a2, %hi(D_800F5BD8)
    addiu $a2, $a2, %lo(D_800F5BD8)
    sll $v1, $s1, 16
    lw $a0, 0x0($s0)
    sra $v1, $v1, 16
    sh $v0, 0x0($a1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($a2)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x5F
    lui $at, %hi(D_800F5BE8)
    sh $v1, %lo(D_800F5BE8)($at)
    addiu $v0, $v0, -0x6
    lui $at, %hi(D_800F5BDA)
    sh $v0, %lo(D_800F5BDA)($at)
    jal SetDrawEnv
     addiu $a1, $a2, -0x4
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    lw $a1, 0x0($s0)
    jal AddPrim
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D9E08 GetBattleWindowState
# WHAT IT DOES: Gives the state of a window.
# HOW: Reads it from the table.
# Entry: the window. Exit: 0 closed, 1 opening, 2 running, 3 closing.
.section .text.GetBattleWindowState, "ax", @progbits
.globl GetBattleWindowState
GetBattleWindowState:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800D9E28 OpenBattleWindow
# WHAT IT DOES: Starts to open a window.
# HOW: A place is taken over unless one of its numbers is -1. The window starts as one point in its middle and gets
#      its full size on later steps. Its own routine prepares what is in it.
# Entry: the place, the window. Exit: the window's record and state.
.section .text.OpenBattleWindow, "ax", @progbits
.globl OpenBattleWindow
OpenBattleWindow:
    addiu $sp, $sp, -0x18
    sll $v0, $a2, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    addu $t0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a3, $zero, -0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    beq $a0, $a3, .L800D9EA4
     addu $t1, $a1, $zero
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    beq $v0, $a3, .L800D9EA4
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $v0
    sh $t0, 0x0($at)
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $v0
    sh $t1, 0x0($at)
.L800D9EA4:
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 2
    addu $a0, $a1, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $at, %hi(D_800F23E0)
    addiu $at, $at, %lo(D_800F23E0)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F23E2)
    addiu $at, $at, %lo(D_800F23E2)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 1
    lui $at, %hi(D_800F23E4)
    addiu $at, $at, %lo(D_800F23E4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_800F23E6)
    addiu $at, $at, %lo(D_800F23E6)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(battle_window_openers)
    addiu $at, $at, %lo(battle_window_openers)
    addu $at, $at, $a1
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D9F78 CloseBattleWindow
# WHAT IT DOES: Starts to close a window.
# HOW: Only its state is set; it closes on later steps.
# Entry: the window. Exit: battleWindowStates.
.section .text.CloseBattleWindow, "ax", @progbits
.globl CloseBattleWindow
CloseBattleWindow:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x3
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800D9F9C HideBattlePointer
# WHAT IT DOES: Forgets where the hand at the target was drawn.
# HOW: A place off the screen means that nothing has to be put back.
# Entry: nothing. Exit: target_hand_drawn, target_hand_x and target_hand_y.
.section .text.HideBattlePointer, "ax", @progbits
.globl HideBattlePointer
HideBattlePointer:
    addiu $v0, $zero, -0x100
    lui $at, %hi(target_hand_drawn)
    sw $zero, %lo(target_hand_drawn)($at)
    lui $at, %hi(target_hand_x)
    sw $v0, %lo(target_hand_x)($at)
    lui $at, %hi(target_hand_y)
    sw $v0, %lo(target_hand_y)($at)
    jr $ra
     nop
