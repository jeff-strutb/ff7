# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DE324 DrawBattleWindowsLow
# WHAT IT DOES: Draws every open window of the battle menu.
# HOW: The word Pause comes first while the battle is paused. When the member of the command window has left
#      the party, all windows are closed. While the square button is held only the status window is
#      drawn. The hand comes last.
# Entry: the drawing list. Exit: nothing.
.section .text.DrawBattleWindowsLow, "ax", @progbits
.globl DrawBattleWindowsLow
DrawBattleWindowsLow:
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    beq $v0, $zero, .L800DE34C
     sw $s0, 0x10($sp)
    jal DrawBattlePauseLow
     nop
.L800DE34C:
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    nop
    beq $v0, $zero, .L800DE3D0
     nop
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800DE3D0
     ori $s0, $zero, 0x1
    sll $v0, $s0, 16
.L800DE38C:
    sra $a0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800DE3B8
     addiu $v0, $s0, 0x1
    jal CloseBattleWindow
     nop
    addiu $v0, $s0, 0x1
.L800DE3B8:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800DE38C
     sll $v0, $s0, 16
.L800DE3D0:
    lui $at, %hi(drawnWindowCount)
    sb $zero, %lo(drawnWindowCount)($at)
    addu $s0, $zero, $zero
    sll $v0, $s0, 16
.L800DE3E0:
    sra $a1, $v0, 16
    beq $a1, $zero, .L800DE420
     nop
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800DE448
     addiu $v0, $s0, 0x1
    lui $v0, %hi(heldButtons)
    lhu $v0, %lo(heldButtons)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800DE448
     addiu $v0, $s0, 0x1
.L800DE420:
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800DE448
     addiu $v0, $s0, 0x1
    jal DrawBattleWindowLow
     addu $a0, $s1, $zero
    addiu $v0, $s0, 0x1
.L800DE448:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800DE3E0
     sll $v0, $s0, 16
    jal DrawBattleMenuHandLow
     addu $a0, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DE480 GiveBattleCommand
# WHAT IT DOES: Puts the chosen command, with its action and targets, in the line of commands that wait, and
#      closes the menu.
# HOW: The unit is the member of the command window, or the manipulated enemy when its window is open. All open
#      windows are closed; the enemy skill window is asked for twice. The mask of targets depends on how the
#      target was chosen: one unit, all, the party's side or the enemies' side. When a side stands on both ends
#      of the field, only the group that is aimed at is taken.
# Entry: the choices made in the menu. Exit: nothing; no window has the input any more.
.section .text.GiveBattleCommand, "ax", @progbits
.globl GiveBattleCommand
GiveBattleCommand:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(commandMember)
    lbu $s1, %lo(commandMember)($s1)
    ori $a0, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal SoundPlayBothSides
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    lui $v0, %hi(manipulateWindowState)
    lbu $v0, %lo(manipulateWindowState)($v0)
    ori $s2, $zero, 0x2
    bne $v0, $s2, .L800DE4E0
     ori $a0, $zero, 0x13
    lui $v0, %hi(manipulatedEnemy)
    lbu $v0, %lo(manipulatedEnemy)($v0)
    jal CloseBattleWindow
     addiu $s1, $v0, 0x4
.L800DE4E0:
    lui $v0, %hi(magicWindowState)
    lbu $v0, %lo(magicWindowState)($v0)
    nop
    bne $v0, $s2, .L800DE4FC
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x6
.L800DE4FC:
    lui $v0, %hi(itemWindowState)
    lbu $v0, %lo(itemWindowState)($v0)
    nop
    bne $v0, $s2, .L800DE518
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x5
.L800DE518:
    lui $v0, %hi(summonWindowState)
    lbu $v0, %lo(summonWindowState)($v0)
    nop
    bne $v0, $s2, .L800DE534
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x7
.L800DE534:
    lui $s0, %hi(enemySkillWindowState)
    lbu $s0, %lo(enemySkillWindowState)($s0)
    nop
    bne $s0, $s2, .L800DE56C
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x4
    lui $v0, %hi(enemySkillWindowState)
    lbu $v0, %lo(enemySkillWindowState)($v0)
    nop
    bne $v0, $s0, .L800DE56C
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x4
.L800DE56C:
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    ori $s0, $zero, 0x2
    bne $v0, $s0, .L800DE588
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x1
.L800DE588:
    lui $v0, %hi(coinWindowState)
    lbu $v0, %lo(coinWindowState)($v0)
    nop
    bne $v0, $s0, .L800DE5A4
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x14
.L800DE5A4:
    lui $v1, %hi(targetMode)
    lbu $v1, %lo(targetMode)($v1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800DE72C
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0FBC)
    addiu $at, $at, %lo(D_800A0FBC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DE5DC:
    addu $a0, $s1, $zero
    ori $a3, $zero, 0x1
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    sllv $a3, $a3, $v0
    j .L800DE724
     andi $a3, $a3, 0xFFFF
.L800DE608:
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    j .L800DE724
     addu $a0, $s1, $zero
.L800DE628:
    lui $a3, %hi(D_80163A22)
    addiu $a3, $a3, %lo(D_80163A22)
    lbu $v1, 0x0($a3)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800DE65C
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800DE698
     addu $a0, $s1, $zero
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800DE698
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800DE698
     nop
.L800DE65C:
    addu $a0, $s1, $zero
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    lhu $v0, 0x148($v0)
    andi $a3, $a3, 0xF
    j .L800DE724
     and $a3, $v0, $a3
.L800DE698:
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    j .L800DE724
     andi $a3, $a3, 0xF
.L800DE6B8:
    lui $a3, %hi(D_80163A22)
    addiu $a3, $a3, %lo(D_80163A22)
    lbu $v1, 0x0($a3)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800DE708
     addu $a0, $s1, $zero
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    lhu $a3, 0x148($v0)
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    andi $a3, $a3, 0xFFF0
    j .L800DE724
     and $a3, $v0, $a3
.L800DE708:
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    andi $a3, $a3, 0xFFF0
.L800DE724:
    jal QueuePlayerCommand
     nop
.L800DE72C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A0FBC D_800A0FBC
.section .rodata.D_800A0FBC, "a", @progbits
.globl D_800A0FBC
D_800A0FBC:
    .word .L800DE5DC
    .word .L800DE5DC
    .word .L800DE5DC
    .word .L800DE72C
    .word .L800DE608
    .word .L800DE628
    .word .L800DE6B8

# @routine battle 800DE748 GiveDoubleBattleCommand
# WHAT IT DOES: Gives both commands of W-Magic, W-Summon or W-Item, one after the other.
# HOW: Puts the second choice aside, brings back the first and gives it, then gives the second.
# Entry: both choices, from the menu. Exit: nothing.
.section .text.GiveDoubleBattleCommand, "ax", @progbits
.globl GiveDoubleBattleCommand
GiveDoubleBattleCommand:
    lui $a0, %hi(firstChoiceMode)
    lbu $a0, %lo(firstChoiceMode)($a0)
    lui $a2, %hi(firstChoiceAction)
    lhu $a2, %lo(firstChoiceAction)($a2)
    lui $a3, %hi(firstChoiceEntry)
    lhu $a3, %lo(firstChoiceEntry)($a3)
    lui $v0, %hi(firstChoiceMask)
    lhu $v0, %lo(firstChoiceMask)($v0)
    lui $v1, %hi(firstChoiceTarget)
    lbu $v1, %lo(firstChoiceTarget)($v1)
    lui $a1, %hi(firstChoiceGroup)
    lbu $a1, %lo(firstChoiceGroup)($a1)
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    lui $s4, %hi(chosenAction)
    lhu $s4, %lo(chosenAction)($s4)
    sw $s5, 0x24($sp)
    lui $s5, %hi(chosenEntry)
    lhu $s5, %lo(chosenEntry)($s5)
    sw $s0, 0x10($sp)
    lui $s0, %hi(targetMode)
    lbu $s0, %lo(targetMode)($s0)
    sw $s1, 0x14($sp)
    lui $s1, %hi(selectableTargets)
    lhu $s1, %lo(selectableTargets)($s1)
    sw $s2, 0x18($sp)
    lui $s2, %hi(chosenTarget)
    lbu $s2, %lo(chosenTarget)($s2)
    sw $s3, 0x1C($sp)
    lui $s3, %hi(chosenTargetGroup)
    lbu $s3, %lo(chosenTargetGroup)($s3)
    sw $ra, 0x28($sp)
    lui $at, %hi(targetMode)
    sb $a0, %lo(targetMode)($at)
    lui $at, %hi(selectableTargets)
    sh $v0, %lo(selectableTargets)($at)
    lui $at, %hi(chosenTarget)
    sb $v1, %lo(chosenTarget)($at)
    lui $at, %hi(chosenAction)
    sh $a2, %lo(chosenAction)($at)
    lui $at, %hi(chosenEntry)
    sh $a3, %lo(chosenEntry)($at)
    lui $at, %hi(chosenTargetGroup)
    sb $a1, %lo(chosenTargetGroup)($at)
    jal GiveBattleCommand
     nop
    lui $at, %hi(targetMode)
    sb $s0, %lo(targetMode)($at)
    lui $at, %hi(selectableTargets)
    sh $s1, %lo(selectableTargets)($at)
    lui $at, %hi(chosenTarget)
    sb $s2, %lo(chosenTarget)($at)
    lui $at, %hi(chosenAction)
    sh $s4, %lo(chosenAction)($at)
    lui $at, %hi(chosenEntry)
    sh $s5, %lo(chosenEntry)($at)
    lui $at, %hi(chosenTargetGroup)
    sb $s3, %lo(chosenTargetGroup)($at)
    jal GiveBattleCommand
     nop
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
