# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DD6BC DrawBattleWindowContentsLow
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
    beq $v0, $zero, .L800DD874
     sll $v0, $s0, 2
    lui $at, %hi(D_800A0F44)
    addiu $at, $at, %lo(D_800A0F44)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DD700:
    jal DrawBattleStatusWindowLow
     nop
    j .L800DD874
     nop
.L800DD710:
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
    j .L800DD874
     nop
.L800DD740:
    jal DrawBattleItemsLow
     nop
    j .L800DD874
     nop
.L800DD750:
    jal DrawBattleMagicLow
     nop
    j .L800DD874
     nop
.L800DD760:
    jal DrawBattleEnemySkillsLow
     nop
    j .L800DD874
     nop
.L800DD770:
    jal DrawBattleSummonsLow
     nop
    j .L800DD874
     nop
.L800DD780:
    lui $v1, %hi(D_80163A22)
    lbu $v1, %lo(D_80163A22)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800DD7A4
     ori $s0, $zero, 0x7
    slti $v0, $v1, 0x3
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
.L800DD7A4:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x12
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x9
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     addu $a3, $s0, $zero
    j .L800DD874
     nop
.L800DD7D0:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x13
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x9
    ori $a1, $zero, 0x9
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L800DD874
     nop
.L800DD7FC:
    jal DrawBattleLimitsLow
     nop
    j .L800DD874
     nop
.L800DD80C:
    jal DrawBattleCoinWindowLow
     nop
    j .L800DD874
     nop
.L800DD81C:
    jal DrawTargetInfoWindowLow
     nop
    j .L800DD874
     nop
.L800DD82C:
    jal DrawManipulateCommandsLow
     nop
    j .L800DD874
     nop
.L800DD83C:
    jal DrawCaitSlotsLow
     nop
    j .L800DD874
     nop
.L800DD84C:
    jal DrawTifaReelsLow
     nop
    j .L800DD874
     nop
.L800DD85C:
    jal DrawArenaWindowLow
     nop
    j .L800DD874
     nop
.L800DD86C:
    jal DrawWorryWindowLow
     nop
.L800DD874:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A0F44 D_800A0F44
.section .rodata.D_800A0F44, "a", @progbits
.globl D_800A0F44
D_800A0F44:
    .word .L800DD700
    .word .L800DD710
    .word .L800DD780
    .word .L800DD7D0
    .word .L800DD760
    .word .L800DD740
    .word .L800DD750
    .word .L800DD770
    .word .L800DD874
    .word .L800DD86C
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD874
    .word .L800DD82C
    .word .L800DD80C
    .word .L800DD81C
    .word .L800DD874
    .word .L800DD874
    .word .L800DD7FC
    .word .L800DD874
    .word .L800DD83C
    .word .L800DD84C
    .word .L800DD85C

# @routine battle 800DDC60 DrawWindowPicturesLow
# WHAT IT DOES: Draws the pictures in a window's own list. Nothing is known to call it, and only the Japanese release has it.
# HOW: The list gives their number, then for each its kind, its colours, its place in the page and its place in the window.
#      The kinds are pictures of 8 and of 16 points and those whose size follows. DrawBattleTextWindow does the same itself.
# Entry: the drawing list, the window. Exit: the packets.
.section .text.DrawWindowPicturesLow, "ax", @progbits
.globl DrawWindowPicturesLow
DrawWindowPicturesLow:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(D_800F2470)
    addiu $at, $at, %lo(D_800F2470)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(windowPictureReader)
    addiu $a0, $a0, %lo(windowPictureReader)
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v0, 0x0($v1)
    addu $s3, $zero, $zero
    blez $v0, .L800DE0A4
     addu $s4, $v0, $zero
    addu $s0, $a0, $zero
    lui $s1, %hi(next_packet)
    addiu $s1, $s1, %lo(next_packet)
.L800DDCD8:
    lw $v0, 0x0($s0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($s0)
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800DDE2C
     ori $v0, $zero, 0x3
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800DDD14
     nop
    beq $v1, $zero, .L800DDD28
     ori $v0, $zero, 0x3
    j .L800DE084
     addiu $v1, $s3, 0x1
.L800DDD14:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800DDF30
     ori $v0, $zero, 0x4
    j .L800DE084
     addiu $v1, $s3, 0x1
.L800DDD28:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x74
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s1)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xC($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x8($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($v1)
    lw $a1, 0x0($s1)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s1)
    j .L800DE07C
     addiu $v0, $v0, 0x10
.L800DDE2C:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x7C
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s1)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xC($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x8($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($v1)
    lw $a1, 0x0($s1)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s1)
    j .L800DE07C
     addiu $v0, $v0, 0x10
.L800DDF30:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s1)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v1, 0x0($s0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($s0)
    lbu $a1, 0x0($v1)
    ori $a0, $zero, 0x100
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xC($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0xD($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x8($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x10($v1)
    lw $a0, 0x0($s0)
    nop
    addiu $v0, $a0, 0x2
    sw $v0, 0x0($s0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x12($v1)
    lw $a1, 0x0($s1)
    jal AddPrim
     addu $a0, $s2, $zero
    lw $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x14
.L800DE07C:
    sw $v0, 0x0($s1)
    addiu $v1, $s3, 0x1
.L800DE084:
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800DDCD8
     nop
.L800DE0A4:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800DD888 SetBattleWindowViewLow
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
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    bne $v1, $zero, .L800DD8F4
     addu $s2, $a0, $zero
    j .L800DD8F8
     addiu $a2, $a2, 0x196
.L800DD8F4:
    addiu $a2, $a2, 0xA6
.L800DD8F8:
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
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(menu_drawing_environment)
    sh $v0, %lo(menu_drawing_environment)($at)
    lui $at, %hi(D_800F23E6)
    addiu $at, $at, %lo(D_800F23E6)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $at, %hi(D_800F23DE)
    addiu $at, $at, %lo(D_800F23DE)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    bne $v0, $zero, .L800DD9C8
     addiu $a0, $a0, -0x16
    addu $v0, $v1, $a1
    j .L800DD9D0
     addiu $v0, $v0, 0x196
.L800DD9C8:
    addu $v0, $a1, $v1
    addiu $v0, $v0, 0xA6
.L800DD9D0:
    sh $v0, 0x0($a0)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $a0, $v1, 3
    lui $at, %hi(D_800F23E8)
    addiu $at, $at, %lo(D_800F23E8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_800F5BD8)
    sh $v1, %lo(D_800F5BD8)($at)
    bne $v0, $zero, .L800DDA2C
     nop
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800DDA44
     ori $v1, $zero, 0x2
.L800DDA2C:
    lui $at, %hi(D_800F23EA)
    addiu $at, $at, %lo(D_800F23EA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    j .L800DDA9C
     nop
.L800DDA44:
    lui $v0, %hi(itemWindowState)
    lbu $v0, %lo(itemWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA9C
     ori $v0, $zero, 0xA
    lui $v0, %hi(magicWindowState)
    lbu $v0, %lo(magicWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA9C
     ori $v0, $zero, 0xA
    lui $v0, %hi(summonWindowState)
    lbu $v0, %lo(summonWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA9C
     ori $v0, $zero, 0xA
    lui $v0, %hi(enemySkillWindowState)
    lbu $v0, %lo(enemySkillWindowState)($v0)
    nop
    beq $v0, $v1, .L800DDA9C
     ori $v0, $zero, 0xA
    lui $v0, %hi(D_800F23EA)
    lhu $v0, %lo(D_800F23EA)($v0)
.L800DDA9C:
    nop
    lui $at, %hi(D_800F5BDA)
    sh $v0, %lo(D_800F5BDA)($at)
    lui $v1, %hi(D_800F5BE8)
    addiu $v1, $v1, %lo(D_800F5BE8)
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

# @routine battle 800DDB04 DrawBattleWindowFramesLow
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
    lui $at, %hi(D_800F23EC)
    addiu $at, $at, %lo(D_800F23EC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800DDC48
     addu $s0, $zero, $zero
    addu $s1, $v1, $zero
    sll $v0, $s0, 16
.L800DDB98:
    sra $v0, $v0, 13
    addu $v0, $v0, $s1
    addiu $a0, $sp, 0x18
    lui $at, %hi(D_800F23EE)
    addiu $at, $at, %lo(D_800F23EE)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F23F0)
    addiu $at, $at, %lo(D_800F23F0)
    addu $at, $at, $v0
    lhu $t0, 0x0($at)
    lui $at, %hi(D_800F23F2)
    addiu $at, $at, %lo(D_800F23F2)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_800F23F4)
    addiu $at, $at, %lo(D_800F23F4)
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
    lui $at, %hi(D_800F23EC)
    addiu $at, $at, %lo(D_800F23EC)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800DDB98
     sll $v0, $s0, 16
.L800DDC48:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800DE0C8 DrawBattleWindowLow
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

# @routine battle 800DE17C DrawBattlePauseLow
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
    bne $v0, $zero, .L800DE1C8
     nop
    ori $a2, $zero, 0x196
.L800DE1C8:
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
    lui $at, %hi(D_800F5BEC)
    sb $zero, %lo(D_800F5BEC)($at)
    lui $at, %hi(D_800F5BEB)
    sb $s4, %lo(D_800F5BEB)($at)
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
    lui $at, %hi(D_800F5BEC)
    sb $zero, %lo(D_800F5BEC)($at)
    lui $at, %hi(D_800F5BEB)
    sb $s4, %lo(D_800F5BEB)($at)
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
