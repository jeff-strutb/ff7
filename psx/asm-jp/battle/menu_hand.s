# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D93DC DrawBattleMenuHandLow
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
    beq $v0, $zero, .L800D9554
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
    bne $v0, $zero, .L800D94F4
     nop
    ori $a2, $zero, 0x196
.L800D94F4:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F5BEB)
    sb $v0, %lo(D_800F5BEB)($at)
    ori $v0, $zero, 0x5F
    lui $at, %hi(D_800F5BEC)
    sb $zero, %lo(D_800F5BEC)($at)
    lui $at, %hi(D_800F5BE8)
    sh $v0, %lo(D_800F5BE8)($at)
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
.L800D9554:
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    nop
    sltiu $v0, $v1, 0x1D
    beq $v0, $zero, .L800D9BF0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0DD4)
    addiu $at, $at, %lo(D_800A0DD4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D9588:
    lui $v1, %hi(commandWindowState)
    lbu $v1, %lo(commandWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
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
    lui $a0, %hi(D_800F2474)
    lh $a0, %lo(D_800F2474)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    beq $v1, $zero, .L800D95F0
     addiu $v0, $a0, -0x12
    addiu $v0, $a0, -0xA
.L800D95F0:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F94BB)
    addiu $at, $at, %lo(D_800F94BB)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(D_800F2476)
    lhu $v1, %lo(D_800F2476)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x7
    lui $at, %hi(menu_hand_y)
    sh $v1, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D964C:
    lui $v1, %hi(D_800F5560)
    lbu $v1, %lo(D_800F5560)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(limitHandHidden)
    lh $v0, %lo(limitHandHidden)($v0)
    nop
    bne $v0, $zero, .L800D9BF0
     nop
    lui $v0, %hi(D_800F321C)
    lhu $v0, %lo(D_800F321C)($v0)
    lui $v1, %hi(limitMember)
    lbu $v1, %lo(limitMember)($v1)
    addiu $v0, $v0, -0x12
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9515)
    addiu $at, $at, %lo(D_800F9515)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    lui $v0, %hi(D_800F321E)
    lhu $v0, %lo(D_800F321E)($v0)
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xB
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D96D4:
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
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $v1, $v1, -0x12
    addiu $v0, $v0, 0x8
    lui $at, %hi(menu_hand_x)
    sh $v1, %lo(menu_hand_x)($at)
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D9734:
    lui $v1, %hi(itemWindowState)
    lbu $v1, %lo(itemWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_800F94CC)
    addiu $at, $at, %lo(D_800F94CC)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x9B
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F94CD)
    addiu $at, $at, %lo(D_800F94CD)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    j .L800D98EC
     sll $v0, $v0, 4
.L800D97A0:
    lui $v1, %hi(magicWindowState)
    lbu $v1, %lo(magicWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    lui $at, %hi(D_800F94DE)
    addiu $at, $at, %lo(D_800F94DE)
    addu $at, $at, $a0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F94DF)
    addiu $at, $at, %lo(D_800F94DF)
    addu $at, $at, $a0
    lb $v0, 0x0($at)
    j .L800D98EC
     sll $v0, $v0, 4
.L800D9814:
    lui $v1, %hi(summonWindowState)
    lbu $v1, %lo(summonWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_800F94F0)
    addiu $at, $at, %lo(D_800F94F0)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x78
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F94F1)
    addiu $at, $at, %lo(D_800F94F1)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    j .L800D98EC
     sll $v0, $v0, 4
.L800D9880:
    lui $v1, %hi(enemySkillWindowState)
    lbu $v1, %lo(enemySkillWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_800F9502)
    addiu $at, $at, %lo(D_800F9502)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x78
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $at, %hi(D_800F9503)
    addiu $at, $at, %lo(D_800F9503)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
.L800D98EC:
    addiu $v0, $v0, 0x10
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D9900:
    lui $v1, %hi(coinWindowState)
    lbu $v1, %lo(coinWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(D_800F2FBC)
    lhu $v0, %lo(D_800F2FBC)($v0)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    addiu $v0, $v0, -0x12
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9527)
    addiu $at, $at, %lo(D_800F9527)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F2FBE)
    lhu $v1, %lo(D_800F2FBE)($v1)
    addiu $v0, $v0, 0x7
    addu $v1, $v1, $v0
    lui $at, %hi(menu_hand_y)
    sh $v1, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D997C:
    lui $v1, %hi(manipulateWindowState)
    lbu $v1, %lo(manipulateWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(D_800F2F24)
    lhu $v0, %lo(D_800F2F24)($v0)
    lui $v1, %hi(D_800F96E9)
    lb $v1, %lo(D_800F96E9)($v1)
    addiu $v0, $v0, -0x12
    sll $v1, $v1, 4
    lui $at, %hi(menu_hand_x)
    sh $v0, %lo(menu_hand_x)($at)
    lui $v0, %hi(D_800F2F26)
    lhu $v0, %lo(D_800F2F26)($v0)
    addiu $v1, $v1, 0x8
    addu $v0, $v0, $v1
    lui $at, %hi(menu_hand_y)
    sh $v0, %lo(menu_hand_y)($at)
    j .L800D9A80
     nop
.L800D99D0:
    lui $v1, %hi(arenaWindowState)
    lbu $v1, %lo(arenaWindowState)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v0, %hi(arenaStep)
    lbu $v0, %lo(arenaStep)($v0)
    nop
    bne $v0, $zero, .L800D9BF0
     nop
    lui $v1, %hi(D_800F9538)
    lb $v1, %lo(D_800F9538)($v1)
    lui $a0, %hi(D_800F347E)
    lhu $a0, %lo(D_800F347E)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_800F347C)
    lhu $v1, %lo(D_800F347C)($v1)
    j .L800D9A68
     addiu $v0, $v0, 0x14
.L800D9A24:
    lui $v1, %hi(D_800F5551)
    lbu $v1, %lo(D_800F5551)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D9BF0
     nop
    lui $v1, %hi(D_800F954A)
    lb $v1, %lo(D_800F954A)($v1)
    lui $a0, %hi(D_800F2936)
    lhu $a0, %lo(D_800F2936)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x55
    lui $v1, %hi(D_800F2934)
    lhu $v1, %lo(D_800F2934)($v1)
.L800D9A68:
    addiu $a0, $a0, 0x1F
    lui $at, %hi(menu_hand_y)
    sh $a0, %lo(menu_hand_y)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(menu_hand_x)
    sh $v1, %lo(menu_hand_x)($at)
.L800D9A80:
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800D9BF0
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
    bne $v0, $zero, .L800D9B90
     nop
    ori $a2, $zero, 0x196
.L800D9B90:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x4A
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lw $a0, 0x0($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F5BEB)
    sb $v0, %lo(D_800F5BEB)($at)
    ori $v0, $zero, 0x5F
    lui $at, %hi(D_800F5BEC)
    sb $zero, %lo(D_800F5BEC)($at)
    lui $at, %hi(D_800F5BE8)
    sh $v0, %lo(D_800F5BE8)($at)
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lw $a1, 0x0($s0)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x40
    sw $v0, 0x0($s0)
.L800D9BF0:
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
    .word .L800D9BF0
    .word .L800D9588
    .word .L800D96D4
    .word .L800D96D4
    .word .L800D9880
    .word .L800D9734
    .word .L800D97A0
    .word .L800D9814
    .word .L800D9BF0
    .word .L800D9A24
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D997C
    .word .L800D9900
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D964C
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D9BF0
    .word .L800D99D0
