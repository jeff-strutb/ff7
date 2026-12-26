# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D93E4 DrawBattleMenuHandLow
# WHAT IT DOES: Draws the hand at the line of the menu that is chosen now.
# HOW: While the screen flashes, the menu gets the colour of the flash first. The window that has the input gives the
#      place: its corner, and the cursor's column and row times the size of an entry. A window that is still opening has no
#      hand, and no hand is drawn while the square button is held.
# Entry: the drawing list. Exit: the place of the hand in menu_hand_x and menu_hand_y.
.section .text.DrawBattleMenuHandLow, "ax", @progbits
.globl DrawBattleMenuHandLow
DrawBattleMenuHandLow:
    lui $v0, %hi(screenFlashOn)
    lbu $v0, %lo(screenFlashOn)($v0)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    beq $v0, $zero, .L800D955C
     sw $s0, 0x18($sp)
    ori $v0, $zero, 0x3
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x140
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4A
    sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(screenFadeRed)
    lhu $v0, %lo(screenFadeRed)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(screenFadeGreen)
    lhu $v0, %lo(screenFadeGreen)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(screenFadeBlue)
    lhu $v0, %lo(screenFadeBlue)($v0)
    addiu $s2, $s3, 0x8C
    sb $v0, 0x6($v1)
    lw $a1, 0x0($s0)
    addu $a0, $s2, $zero
    addiu $v0, $a1, 0x10
    jal AddPrim
     sw $v0, 0x0($s0)
    ori $a2, $zero, 0xA6
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s1, %hi(menu_drawing_environment)
    addiu $s1, $s1, %lo(menu_drawing_environment)
    bne $v0, $zero, .L800D94FC
     nop
    ori $a2, $zero, 0x196
.L800D94FC:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F57EF)
    sb $v0, %lo(D_800F57EF)($at)
    ori $v0, $zero, 0x5F
    lui $at, %hi(D_800F57F0)
    sb $zero, %lo(D_800F57F0)($at)
    lui $at, %hi(D_800F57EC)
    sh $v0, %lo(D_800F57EC)($at)
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
.L800D955C:
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    nop
    sltiu $v0, $v1, 0x1D
    beq $v0, $zero, .L800D9BD4
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0DD4)
    addiu $at, $at, %lo(D_800A0DD4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D9590:
    lui $v1, %hi(commandWindowState)
    lbu $v1, %lo(commandWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(memberListPlaces)
    addiu $at, $at, %lo(memberListPlaces)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    lui $a0, %hi(D_800F1EEC)
    lh $a0, %lo(D_800F1EEC)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    beq $v1, $zero, .L800D95F8
     addiu $v0, $a0, -0x12
    addiu $v0, $a0, -0xA
.L800D95F8:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90BF)
    addiu $at, $at, %lo(D_800F90BF)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(D_800F1EEE)
    lhu $v1, %lo(D_800F1EEE)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x7
    lui $at, %hi(menu_hand_y)
    sh $v1, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D9654:
    lui $v1, %hi(D_800F5164)
    lbu $v1, %lo(D_800F5164)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(limitHandHidden)
    lh $v0, %lo(limitHandHidden)($v0)
    nop
    bne $v0, $zero, .L800D9BD4
     nop
    lui $v0, %hi(D_800F2C94)
    lhu $v0, %lo(D_800F2C94)($v0)
    lui $v1, %hi(limitMember)
    lbu $v1, %lo(limitMember)($v1)
    addiu $v0, $v0, -0x12
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9119)
    addiu $at, $at, %lo(D_800F9119)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $v0, %hi(D_800F2C96)
    lhu $v0, %lo(D_800F2C96)($v0)
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xB
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D96DC:
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(battleWindows)
    addiu $at, $at, %lo(battleWindows)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F1E56)
    addiu $at, $at, %lo(D_800F1E56)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $v1, $v1, -0x12
    addiu $v0, $v0, 0x8
    lui $at, %hi(menu_hand_x)
    sh $v1, %lo(menu_hand_x)($at)
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D973C:
    lui $v1, %hi(itemWindowState)
    lbu $v1, %lo(itemWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     ori $v0, $zero, 0x14
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90D1)
    addiu $at, $at, %lo(D_800F90D1)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    j .L800D98B0
     sll $v0, $v0, 4
.L800D9784:
    lui $v1, %hi(magicWindowState)
    lbu $v1, %lo(magicWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    lui $at, %hi(D_800F90E2)
    addiu $at, $at, %lo(D_800F90E2)
    addu $at, $at, $a0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x3
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F90E3)
    addiu $at, $at, %lo(D_800F90E3)
    addu $at, $at, $a0
    lb $v0, 0x0($at)
    j .L800D98B0
     sll $v0, $v0, 4
.L800D97FC:
    lui $v1, %hi(summonWindowState)
    lbu $v1, %lo(summonWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     ori $v0, $zero, 0x1E
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90F5)
    addiu $at, $at, %lo(D_800F90F5)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    j .L800D98B0
     sll $v0, $v0, 4
.L800D9844:
    lui $v1, %hi(enemySkillWindowState)
    lbu $v1, %lo(enemySkillWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_800F9106)
    addiu $at, $at, %lo(D_800F9106)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x78
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F9107)
    addiu $at, $at, %lo(D_800F9107)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
.L800D98B0:
    addiu $v0, $v0, 0x10
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D98C4:
    lui $v1, %hi(coinWindowState)
    lbu $v1, %lo(coinWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(D_800F2A34)
    lhu $v0, %lo(D_800F2A34)($v0)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    addiu $v0, $v0, -0x12
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F912B)
    addiu $at, $at, %lo(D_800F912B)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F2A36)
    lhu $v1, %lo(D_800F2A36)($v1)
    addiu $v0, $v0, 0x7
    addu $v1, $v1, $v0
    lui $at, %hi(menu_hand_y)
    sh $v1, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D9940:
    lui $v1, %hi(manipulateWindowState)
    lbu $v1, %lo(manipulateWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(D_800F299C)
    lhu $v0, %lo(D_800F299C)($v0)
    lui $v1, %hi(D_800F92ED)
    lb $v1, %lo(D_800F92ED)($v1)
    addiu $v0, $v0, -0x12
    sll $v1, $v1, 4
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $v0, %hi(D_800F299E)
    lhu $v0, %lo(D_800F299E)($v0)
    addiu $v1, $v1, 0x8
    addu $v0, $v0, $v1
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A64
     nop
.L800D9994:
    lui $v1, %hi(arenaWindowState)
    lbu $v1, %lo(arenaWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    lui $v0, %hi(arenaStep)
    lbu $v0, %lo(arenaStep)($v0)
    nop
    bne $v0, $zero, .L800D9BD4
     nop
    lui $v1, %hi(D_800F913C)
    lb $v1, %lo(D_800F913C)($v1)
    lui $a0, %hi(D_800F2EF6)
    lhu $a0, %lo(D_800F2EF6)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x14
    lui $v1, %hi(D_800F2EF4)
    lhu $v1, %lo(D_800F2EF4)($v1)
    addiu $a0, $a0, 0x1F
    lui $at, %hi(menu_hand_y)
    sh $a0, %lo(menu_hand_y)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(menu_hand_x)
    sh $v1, %lo(menu_hand_x)($at)
    j .L800D9A64
     nop
.L800D9A04:
    lui $v1, %hi(D_800F5155)
    lbu $v1, %lo(D_800F5155)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BD4
     nop
    jal GetWorryAnswerWidthLow
     nop
    lui $v1, %hi(D_800F914E)
    lb $v1, %lo(D_800F914E)($v1)
    addiu $v0, $v0, 0x20
    mult $v1, $v0
    lui $v0, %hi(D_800F23AE)
    lhu $v0, %lo(D_800F23AE)($v0)
    nop
    addiu $v0, $v0, 0x1F
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    lui $v0, %hi(D_800F23AC)
    lhu $v0, %lo(D_800F23AC)($v0)
    mflo $t0
    addiu $v1, $t0, 0xA
    addu $v0, $v0, $v1
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
.L800D9A64:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800D9BD4
     ori $v0, $zero, 0x4
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lw $a0, 0x0($s0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(menu_hand_x)
    lhu $v0, %lo(menu_hand_x)($v0)
    ori $a0, $zero, 0x100
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(menu_hand_y)
    lhu $v0, %lo(menu_hand_y)($v0)
    ori $a1, $zero, 0x1E1
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xE0
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    jal GetClut
     sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $s2, $s3, 0x8C
    sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x18
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x12($v1)
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    ori $a2, $zero, 0xA6
    addiu $v0, $v0, 0x14
    sw $v0, 0x0($s0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s1, %hi(menu_drawing_environment)
    addiu $s1, $s1, %lo(menu_drawing_environment)
    bne $v0, $zero, .L800D9B74
     nop
    ori $a2, $zero, 0x196
.L800D9B74:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F57EF)
    sb $v0, %lo(D_800F57EF)($at)
    ori $v0, $zero, 0x5F
    lui $at, %hi(D_800F57F0)
    sb $zero, %lo(D_800F57F0)($at)
    lui $at, %hi(D_800F57EC)
    sh $v0, %lo(D_800F57EC)($at)
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
.L800D9BD4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table battle 800A0DD4 D_800A0DD4
.section .rodata.D_800A0DD4, "a", @progbits
.globl D_800A0DD4
D_800A0DD4:
    .word .L800D9BD4
    .word .L800D9590
    .word .L800D96DC
    .word .L800D96DC
    .word .L800D9844
    .word .L800D973C
    .word .L800D9784
    .word .L800D97FC
    .word .L800D9BD4
    .word .L800D9A04
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9940
    .word .L800D98C4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9654
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9BD4
    .word .L800D9994
