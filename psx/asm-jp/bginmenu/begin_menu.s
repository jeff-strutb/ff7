# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine bginmenu 801D0000 OpenBeginnerScreen
# WHAT IT DOES: Opens the empty menu.
# HOW: It sets two cursors, of three rows and of nine with three seen, and the step to 0.
# Entry: nothing. Exit: nothing.
.section .text.OpenBeginnerScreen, "ax", @progbits
.globl OpenBeginnerScreen
OpenBeginnerScreen:
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(begin_menu_cursors)
    addiu $s2, $s2, %lo(begin_menu_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s1, 0x44($sp)
    ori $s1, $zero, 0x3
    sw $s0, 0x40($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x4C($sp)
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x9
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $at, %hi(begin_menu_step)
    sw $zero, %lo(begin_menu_step)($at)
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine bginmenu 801D00C4 RunBeginnerScreen
# WHAT IT DOES: One picture of the empty menu.
# HOW: The hand, a text whose codes make no word, two windows. Cross goes back to the main menu.
# Entry: nothing. Exit: nothing.
.section .text.RunBeginnerScreen, "ax", @progbits
.globl RunBeginnerScreen
RunBeginnerScreen:
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    jal DrawMenuTitleLow
     sw $s0, 0x20($sp)
    lui $v0, %hi(begin_menu_step)
    lw $v0, %lo(begin_menu_step)($v0)
    nop
    bne $v0, $zero, .L801D0118
     nop
    addu $a0, $zero, $zero
    lui $v0, %hi(D_801D086B)
    lb $v0, %lo(D_801D086B)($v0)
    lui $a1, %hi(D_801D07FE)
    lh $a1, %lo(D_801D07FE)($a1)
    sll $v0, $v0, 6
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x20
.L801D0118:
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    lui $a2, %hi(begin_menu_text)
    addiu $a2, $a2, %lo(begin_menu_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $s1, $zero, $zero
    lui $s0, %hi(begin_menu_windows)
    addiu $s0, $s0, %lo(begin_menu_windows)
.L801D013C:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D013C
     addiu $s0, $s0, 0x8
    lui $v0, %hi(begin_menu_step)
    lw $v0, %lo(begin_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(begin_menu_cursors)
    addiu $v0, $v0, %lo(begin_menu_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D01A4
     ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
.L801D01A4:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine bginmenu 801D01BC IdleBeginnerScreen
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.IdleBeginnerScreen, "ax", @progbits
.globl IdleBeginnerScreen
IdleBeginnerScreen:
    jr $ra
     nop
