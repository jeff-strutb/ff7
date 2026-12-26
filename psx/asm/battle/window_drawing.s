# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DD690 DrawBattleWindowContentsLow
# WHAT IT DOES: Draws what is in a window.
# HOW: Each window has a routine of its own. The two small ones for Change and Defend hold only the command's name; Change
#      is grey in the formations in which it cannot be used.
# Entry: the drawing list, the window. Exit: the packets.
.section .text.DrawBattleWindowContentsLow, "ax", @progbits
.globl DrawBattleWindowContentsLow
DrawBattleWindowContentsLow:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal DrawListSet
     addu $s0, $a1, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sltiu $v0, $s0, 0x1D
    beq $v0, $zero, .L800DD848
     sll $v0, $s0, 2
    lui $at, %hi(D_800A0F44)
    addiu $at, $at, %lo(D_800A0F44)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DD6D4:
    jal DrawBattleStatusWindowLow
     nop
    j .L800DD848
     nop
.L800DD6E4:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    lui $v0, %hi(battleMenuCursors)
    addiu $v0, $v0, %lo(battleMenuCursors)
    jal DrawBattleCommandsLow
     addu $a0, $a0, $v0
    j .L800DD848
     nop
.L800DD714:
    jal DrawBattleItemsLow
     nop
    j .L800DD848
     nop
.L800DD724:
    jal DrawBattleMagicLow
     nop
    j .L800DD848
     nop
.L800DD734:
    jal DrawBattleEnemySkillsLow
     nop
    j .L800DD848
     nop
.L800DD744:
    jal DrawBattleSummonsLow
     nop
    j .L800DD848
     nop
.L800DD754:
    lui $v1, %hi(D_80163626)
    lbu $v1, %lo(D_80163626)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800DD778
     ori $s0, $zero, 0x7
    slti $v0, $v1, 0x3
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
.L800DD778:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x12
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x7
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s0, $zero
    j .L800DD848
     nop
.L800DD7A4:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x13
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x9
    ori $a1, $zero, 0x7
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L800DD848
     nop
.L800DD7D0:
    jal DrawBattleLimitsLow
     nop
    j .L800DD848
     nop
.L800DD7E0:
    jal DrawBattleCoinWindowLow
     nop
    j .L800DD848
     nop
.L800DD7F0:
    jal DrawTargetInfoWindowLow
     nop
    j .L800DD848
     nop
.L800DD800:
    jal DrawManipulateCommandsLow
     nop
    j .L800DD848
     nop
.L800DD810:
    jal DrawCaitSlotsLow
     nop
    j .L800DD848
     nop
.L800DD820:
    jal DrawTifaReelsLow
     nop
    j .L800DD848
     nop
.L800DD830:
    jal DrawArenaWindowLow
     nop
    j .L800DD848
     nop
.L800DD840:
    jal DrawWorryWindowLow
     nop
.L800DD848:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A0F44 D_800A0F44
.section .rodata.D_800A0F44, "a", @progbits
.globl D_800A0F44
D_800A0F44:
    .word .L800DD6D4
    .word .L800DD6E4
    .word .L800DD754
    .word .L800DD7A4
    .word .L800DD734
    .word .L800DD714
    .word .L800DD724
    .word .L800DD744
    .word .L800DD848
    .word .L800DD840
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD848
    .word .L800DD800
    .word .L800DD7E0
    .word .L800DD7F0
    .word .L800DD848
    .word .L800DD848
    .word .L800DD7D0
    .word .L800DD848
    .word .L800DD810
    .word .L800DD820
    .word .L800DD830

# @routine battle 800DD85C SetBattleWindowViewLow
# WHAT IT DOES: Limits the drawing to the part of a window that is seen.
# HOW: The party's window is always drawn. While a list lies over it, only its upper 10 lines are drawn, unless the
#      square button is held.
# Entry: the drawing list, the window. Exit: one packet.
.section .text.SetBattleWindowViewLow, "ax", @progbits
.globl SetBattleWindowViewLow
SetBattleWindowViewLow:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $ra, 0x24($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $at, %hi(D_800F1E56)
    addiu $at, $at, %lo(D_800F1E56)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $v1, $zero, .L800DD8C8
     addu $s2, $a0, $zero
    j .L800DD8CC
     addiu $a2, $a2, 0x196
.L800DD8C8:
    addiu $a2, $a2, 0xA6
.L800DD8CC:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    lui $at, %hi(D_800F1E58)
    addiu $at, $at, %lo(D_800F1E58)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_800F1E5A)
    addiu $at, $at, %lo(D_800F1E5A)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    lui $a0, %hi(menu_drawing_environment)
    addiu $a0, $a0, %lo(menu_drawing_environment)
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $a0, %hi(D_800F57F0)
    addiu $a0, $a0, %lo(D_800F57F0)
    ori $v0, $zero, 0x1
    sb $zero, 0x0($a0)
    lui $at, %hi(D_800F57EF)
    sb $v0, %lo(D_800F57EF)($at)
    lui $at, %hi(D_800F1E5C)
    addiu $at, $at, %lo(D_800F1E5C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(menu_drawing_environment)
    sh $v0, %lo(menu_drawing_environment)($at)
    lui $at, %hi(D_800F1E5E)
    addiu $at, $at, %lo(D_800F1E5E)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800F1E56)
    addiu $at, $at, %lo(D_800F1E56)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    bne $v0, $zero, .L800DD99C
     addiu $a0, $a0, -0x16
    addu $v0, $v1, $a1
    j .L800DD9A4
     addiu $v0, $v0, 0x196
.L800DD99C:
    addu $v0, $a1, $v1
    addiu $v0, $v0, 0xA6
.L800DD9A4:
    sh $v0, 0x0($a0)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $a0, $v1, 3
    lui $at, %hi(D_800F1E60)
    addiu $at, $at, %lo(D_800F1E60)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_800F57DC)
    sh $v1, %lo(D_800F57DC)($at)
    bne $v0, $zero, .L800DDA00
     nop
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800DDA18
     ori $v1, $zero, 0x2
.L800DDA00:
    lui $at, %hi(D_800F1E62)
    addiu $at, $at, %lo(D_800F1E62)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    j .L800DDA70
     nop
.L800DDA18:
    lui $v0, %hi(itemWindowState)
    lbu $v0, %lo(itemWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA70
     ori $v0, $zero, 0xA
    lui $v0, %hi(magicWindowState)
    lbu $v0, %lo(magicWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA70
     ori $v0, $zero, 0xA
    lui $v0, %hi(summonWindowState)
    lbu $v0, %lo(summonWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA70
     ori $v0, $zero, 0xA
    lui $v0, %hi(enemySkillWindowState)
    lbu $v0, %lo(enemySkillWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA70
     ori $v0, $zero, 0xA
    lui $v0, %hi(D_800F1E62)
    lhu $v0, %lo(D_800F1E62)($v0)
.L800DDA70:
    nop
    lui $at, %hi(D_800F57DE)
    sh $v0, %lo(D_800F57DE)($at)
    lui $v1, %hi(D_800F57EC)
    addiu $v1, $v1, %lo(D_800F57EC)
    addiu $a1, $v1, -0x14
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0x5F
    jal SetDrawEnv
     sh $v0, 0x0($v1)
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800DDAD8 DrawBattleWindowFramesLow
# WHAT IT DOES: Draws the frames of a window.
# HOW: The window's record lists them by their edges; the frame routine wants width and height.
# Entry: the drawing list, the window. Exit: the packets.
.section .text.DrawBattleWindowFramesLow, "ax", @progbits
.globl DrawBattleWindowFramesLow
DrawBattleWindowFramesLow:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x30($sp)
    jal DrawListSet
     sw $s1, 0x2C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xFF
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal GetTPage
     sh $v0, 0x26($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x20
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $v1, $v0, 3
    lui $at, %hi(D_800F1E64)
    addiu $at, $at, %lo(D_800F1E64)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800DDC1C
     addu $s0, $zero, $zero
    addu $s1, $v1, $zero
    sll $v0, $s0, 16
.L800DDB6C:
    sra $v0, $v0, 13
    addu $v0, $v0, $s1
    addiu $a0, $sp, 0x18
    lui $at, %hi(D_800F1E66)
    addiu $at, $at, %lo(D_800F1E66)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F1E68)
    addiu $at, $at, %lo(D_800F1E68)
    addu $at, $at, $v0
    lhu $t0, 0x0($at)
    lui $at, %hi(D_800F1E6A)
    addiu $at, $at, %lo(D_800F1E6A)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_800F1E6C)
    addiu $at, $at, %lo(D_800F1E6C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    sll $a2, $t0, 16
    sra $a2, $a2, 16
    subu $a3, $a3, $v1
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    subu $v0, $v0, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    lui $at, %hi(D_800F1E64)
    addiu $at, $at, %lo(D_800F1E64)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800DDB6C
     sll $v0, $s0, 16
.L800DDC1C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800DDC34 DrawBattleWindowLow
# WHAT IT DOES: Draws a window.
# HOW: Its places in the drawing list are its own, so that later windows lie over earlier ones: the area in the first,
#      the frames in the third, what is in it in the fifth.
# Entry: the drawing list, the window. Exit: the packets; the window is counted in drawnWindowCount.
.section .text.DrawBattleWindowLow, "ax", @progbits
.globl DrawBattleWindowLow
DrawBattleWindowLow:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    sll $s0, $a1, 16
    sra $s0, $s0, 16
    lui $v0, %hi(drawnWindowCount)
    lbu $v0, %lo(drawnWindowCount)($v0)
    addu $a1, $s0, $zero
    sw $ra, 0x18($sp)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetBattleWindowViewLow
     addu $a0, $s1, $a0
    lui $v0, %hi(drawnWindowCount)
    lbu $v0, %lo(drawnWindowCount)($v0)
    addu $a1, $s0, $zero
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x8
    jal DrawBattleWindowFramesLow
     addu $a0, $s1, $a0
    lui $v0, %hi(drawnWindowCount)
    lbu $v0, %lo(drawnWindowCount)($v0)
    addu $a1, $s0, $zero
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x10
    jal DrawBattleWindowContentsLow
     addu $a0, $s1, $a0
    lui $v0, %hi(drawnWindowCount)
    lbu $v0, %lo(drawnWindowCount)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(drawnWindowCount)
    sb $v0, %lo(drawnWindowCount)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DDCE8 DrawBattlePauseLow
# WHAT IT DOES: Writes the word for the pause into the middle of the stage.
# HOW: The word blinks between white and grey in a small window. The drawing area is the stage for it and the menu again
#      behind it. What is hung in last is drawn first.
# Entry: the drawing list. Exit: the packets.
.section .text.DrawBattlePauseLow, "ax", @progbits
.globl DrawBattlePauseLow
DrawBattlePauseLow:
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    addu $s5, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    jal DrawListSet
     sw $s0, 0x20($sp)
    ori $a2, $zero, 0xA6
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s6, %hi(menu_drawing_environment)
    addiu $s6, $s6, %lo(menu_drawing_environment)
    bne $v0, $zero, .L800DDD34
     nop
    ori $a2, $zero, 0x196
.L800DDD34:
    addu $a0, $s6, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $s1, %hi(next_packet)
    addiu $s1, $s1, %lo(next_packet)
    lw $a0, 0x0($s1)
    ori $s4, $zero, 0x1
    lui $at, %hi(D_800F57F0)
    sb $zero, %lo(D_800F57F0)($at)
    lui $at, %hi(D_800F57EF)
    sb $s4, %lo(D_800F57EF)($at)
    jal SetDrawEnv
     addu $a1, $s6, $zero
    lw $a1, 0x0($s1)
    jal AddPrim
     addu $a0, $s5, $zero
    lui $s3, %hi(battle_pause_text)
    addiu $s3, $s3, %lo(battle_pause_text)
    lw $v0, 0x0($s1)
    addu $a0, $s3, $zero
    addiu $v0, $v0, 0x40
    jal GetTextWidthLow
     sw $v0, 0x0($s1)
    addu $s2, $v0, $zero
    srl $s0, $s2, 31
    addu $s0, $s2, $s0
    sra $s0, $s0, 1
    ori $a0, $zero, 0xA2
    subu $a0, $a0, $s0
    ori $a1, $zero, 0x59
    lui $a3, %hi(battleMenuFrame)
    lw $a3, %lo(battleMenuFrame)($a3)
    addu $a2, $s3, $zero
    andi $a3, $a3, 0x20
    sltu $a3, $zero, $a3
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    addiu $a0, $sp, 0x18
    ori $a1, $zero, 0x9C
    subu $a1, $a1, $s0
    ori $a2, $zero, 0x53
    addiu $a3, $s2, 0xA
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    addu $a0, $s6, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    lui $a2, %hi(battle_frame_side)
    lw $a2, %lo(battle_frame_side)($a2)
    ori $v0, $zero, 0xA6
    sw $v0, 0x10($sp)
    sltiu $a2, $a2, 0x1
    subu $a2, $zero, $a2
    jal SetDefDrawEnv
     andi $a2, $a2, 0xF0
    lw $a0, 0x0($s1)
    lui $at, %hi(D_800F57F0)
    sb $zero, %lo(D_800F57F0)($at)
    lui $at, %hi(D_800F57EF)
    sb $s4, %lo(D_800F57EF)($at)
    jal SetDrawEnv
     addu $a1, $s6, $zero
    lw $a1, 0x0($s1)
    jal AddPrim
     addu $a0, $s5, $zero
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s1)
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
