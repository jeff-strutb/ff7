# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DF6DC StartItemWindow
# WHAT IT DOES: Prepares the item list of the battle.
# HOW: Sets the cursor for one column with three rows in sight, in the Japanese release for two. Keeps the place
#      unless the cursor is not remembered.
# Entry: nothing. Exit: nothing.
.section .text.StartItemWindow, "ax", @progbits
.globl StartItemWindow
StartItemWindow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a0, %hi(cursorRemembered)
    lw $a0, %lo(cursorRemembered)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94C2)
    addiu $v1, $v1, %lo(D_800F94C2)
    bne $a0, $zero, .L800DF718
     addu $a1, $v0, $v1
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
.L800DF718:
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x3
    sb $v0, 0xD($a1)
    ori $v0, $zero, 0x2
    sb $v1, 0xC($a1)
    sh $v0, 0x4($a1)
    lui $v0, %hi(battleItemRows)
    lbu $v0, %lo(battleItemRows)($v0)
    sb $v1, 0x10($a1)
    sb $zero, 0x11($a1)
    sb $zero, 0xE($a1)
    sb $zero, 0xF($a1)
    sh $zero, 0x8($a1)
    jr $ra
     sh $v0, 0x6($a1)

# @routine battle 800DF754 RunItemWindow
# WHAT IT DOES: Lets the player choose an item to use or to throw.
# HOW: Waits one step after the items have changed. Circle takes the entry unless it is empty or refused: one bit
#      refuses use, another throwing. Then goes on to the choice of a target, and opens the window with HP, MP or
#      status when the item calls for one. Cross goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunItemWindow, "ax", @progbits
.globl RunItemWindow
RunItemWindow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(battleItems)
    addiu $s2, $s2, %lo(battleItems)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94C2)
    addiu $v1, $v1, %lo(D_800F94C2)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800DF994
     nop
    lui $v0, %hi(battleItemsChanged)
    lbu $v0, %lo(battleItemsChanged)($v0)
    nop
    beq $v0, $zero, .L800DF7C8
     ori $v0, $zero, 0x1
    lui $at, %hi(battleItemsChanged)
    sb $zero, %lo(battleItemsChanged)($at)
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
.L800DF7C8:
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF994
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DF994
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DF960
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lbu $v0, 0xA($s0)
    lb $a0, 0xB($s0)
    lh $v1, 0x2($s0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $a0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v1, 1
    addu $v1, $v0, $v1
    lui $a0, %hi(commandMenuKind)
    lbu $a0, %lo(commandMenuKind)($a0)
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L800DF858
     addu $s1, $v1, $zero
    ori $v0, $zero, 0xA
    bne $a0, $v0, .L800DF87C
     nop
.L800DF858:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    lbu $v0, 0x4($v1)
    j .L800DF8A0
     andi $v0, $v0, 0x2
.L800DF87C:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    lbu $v0, 0x4($v1)
    nop
    andi $v0, $v0, 0x8
.L800DF8A0:
    bne $v0, $zero, .L800DF950
     sll $v1, $s1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $s0, $v0, $s2
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800DF950
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lhu $v0, 0x0($s0)
    nop
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lbu $v0, 0x3($s0)
    lui $at, %hi(chosenEntry)
    sh $s1, %lo(chosenEntry)($at)
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    lhu $a1, 0x0($s0)
    ori $v0, $zero, 0x5
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    jal GetActionTargetInfoKind
     ori $a0, $zero, 0x4
    lui $at, %hi(targetInfoKind)
    sh $v0, %lo(targetInfoKind)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800DF994
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x15
    j .L800DF994
     nop
.L800DF950:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DF994
     nop
.L800DF960:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DF994
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x5
.L800DF994:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DF9B0 EndItemWindow
# WHAT IT DOES: Nothing, when the item window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndItemWindow, "ax", @progbits
.globl EndItemWindow
EndItemWindow:
    jr $ra
     nop

# @routine battle 800DF9B8 StartMagicWindow
# WHAT IT DOES: Prepares the magic list of a party member.
# HOW: Sets the cursor for three columns and eighteen rows, three of them in sight. Keeps the place unless the
#      cursor is not remembered. Looks again which spells can be used.
# Entry: nothing. Exit: nothing.
.section .text.StartMagicWindow, "ax", @progbits
.globl StartMagicWindow
StartMagicWindow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a0, %hi(cursorRemembered)
    lw $a0, %lo(cursorRemembered)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94D4)
    addiu $v1, $v1, %lo(D_800F94D4)
    bne $a0, $zero, .L800DF9FC
     addu $v1, $v0, $v1
    sb $zero, 0xA($v1)
    sb $zero, 0xB($v1)
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
.L800DF9FC:
    ori $v0, $zero, 0x3
    sb $v0, 0xC($v1)
    sb $v0, 0xD($v1)
    ori $v0, $zero, 0x3
    sh $v0, 0x4($v1)
    ori $v0, $zero, 0x12
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x2
    sb $v0, 0x10($v1)
    sb $zero, 0x11($v1)
    sb $zero, 0xE($v1)
    sb $zero, 0xF($v1)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $a1, $zero, 0x1
    jal RefreshActorMenu
     sh $zero, 0x8($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFA50 RunMagicWindow
# WHAT IT DOES: Lets the player choose a spell.
# HOW: Looks at the list again and moves the cursor. Circle takes a spell that is there and not refused, goes on
#      to the choice of a target and opens the window with HP, MP or status when the spell calls for one. Cross
#      goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunMagicWindow, "ax", @progbits
.globl RunMagicWindow
RunMagicWindow:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $a1, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshActorMenu
     sw $s0, 0x10($sp)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $v1, %hi(D_8009CFA4)
    addiu $v1, $v1, %lo(D_8009CFA4)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s2, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94D4)
    addiu $v1, $v1, %lo(D_800F94D4)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800DFC28
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DFC28
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DFC28
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DFBF4
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lb $v1, 0xB($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lb $v1, 0xA($s0)
    lh $a0, 0x2($s0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $s1, $v1, $v0
    sll $v0, $s1, 3
    addu $s0, $v0, $s2
    lbu $v0, 0x6($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800DFBE4
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800DFBE4
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lbu $v0, 0x0($s0)
    nop
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lbu $v0, 0x5($s0)
    lui $at, %hi(chosenEntry)
    sh $s1, %lo(chosenEntry)($at)
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    ori $v0, $zero, 0x6
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    lbu $a1, 0x0($s0)
    jal GetActionTargetInfoKind
     addu $a0, $zero, $zero
    lui $at, %hi(targetInfoKind)
    sh $v0, %lo(targetInfoKind)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800DFC28
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x15
    j .L800DFC28
     nop
.L800DFBE4:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DFC28
     nop
.L800DFBF4:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DFC28
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x6
.L800DFC28:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DFC44 EndMagicWindow
# WHAT IT DOES: Nothing, when the magic window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndMagicWindow, "ax", @progbits
.globl EndMagicWindow
EndMagicWindow:
    jr $ra
     nop

# @routine battle 800DFC4C StartChangeWindow
# WHAT IT DOES: Nothing, when the Change window opens.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartChangeWindow, "ax", @progbits
.globl StartChangeWindow
StartChangeWindow:
    jr $ra
     nop

# @routine battle 800DFC54 RunChangeWindow
# WHAT IT DOES: Runs the window of the Change command, which moves a member to the other row.
# HOW: Circle gives the command; in the battle formations 3 to 8 it is refused with the error sound. Cross, or
#      right, goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunChangeWindow, "ax", @progbits
.globl RunChangeWindow
RunChangeWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80163A22)
    lbu $v1, %lo(D_80163A22)($v1)
    ori $a0, $zero, 0x1
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800DFC74
     sw $ra, 0x10($sp)
    slti $a0, $v1, 0x3
.L800DFC74:
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DFD68
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DFD68
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DFD24
     nop
    beq $a0, $zero, .L800DFD14
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal QueuePlayerCommand
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x1
    j .L800DFD60
     ori $a0, $zero, 0x2
.L800DFD14:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DFD68
     nop
.L800DFD24:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2040
    beq $v0, $zero, .L800DFD68
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x2
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800DFD60:
    jal CloseBattleWindow
     nop
.L800DFD68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFD78 EndChangeWindow
# WHAT IT DOES: Nothing, when the Change window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndChangeWindow, "ax", @progbits
.globl EndChangeWindow
EndChangeWindow:
    jr $ra
     nop

# @routine battle 800DFD80 StartDefendWindow
# WHAT IT DOES: Nothing, when the Defend window opens.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartDefendWindow, "ax", @progbits
.globl StartDefendWindow
StartDefendWindow:
    jr $ra
     nop

# @routine battle 800DFD88 RunDefendWindow
# WHAT IT DOES: Runs the window of the Defend command.
# HOW: Circle gives the command and closes the menu. Cross, or left, goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunDefendWindow, "ax", @progbits
.globl RunDefendWindow
RunDefendWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800DFE68
     sw $ra, 0x10($sp)
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DFE68
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DFE24
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $a1, %hi(chosenCommand)
    lbu $a1, %lo(chosenCommand)($a1)
    lui $a2, %hi(chosenAction)
    lh $a2, %lo(chosenAction)($a2)
    lui $a3, %hi(selectableTargets)
    lhu $a3, %lo(selectableTargets)($a3)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal QueuePlayerCommand
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x3
    j .L800DFE60
     ori $a0, $zero, 0x1
.L800DFE24:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8040
    beq $v0, $zero, .L800DFE68
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x3
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800DFE60:
    jal CloseBattleWindow
     nop
.L800DFE68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFE78 EndDefendWindow
# WHAT IT DOES: Nothing, when the Defend window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndDefendWindow, "ax", @progbits
.globl EndDefendWindow
EndDefendWindow:
    jr $ra
     nop

# @routine battle 800DFE80 StartSummonWindow
# WHAT IT DOES: Prepares the summon list of a party member.
# HOW: Sets the cursor for one column of sixteen rows, in the Japanese release for two of eight, three of them in
#      sight. Keeps the place unless the cursor is not remembered. Looks again which summons can be used.
# Entry: nothing. Exit: nothing.
.section .text.StartSummonWindow, "ax", @progbits
.globl StartSummonWindow
StartSummonWindow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a0, %hi(cursorRemembered)
    lw $a0, %lo(cursorRemembered)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94E6)
    addiu $v1, $v1, %lo(D_800F94E6)
    bne $a0, $zero, .L800DFEC4
     addu $a1, $v0, $v1
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
.L800DFEC4:
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x3
    sb $v1, 0xC($a1)
    sb $v0, 0xD($a1)
    sb $v1, 0x10($a1)
    sb $zero, 0x11($a1)
    sb $zero, 0xE($a1)
    sb $zero, 0xF($a1)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $v0, $zero, 0x2
    sh $v0, 0x4($a1)
    ori $v0, $zero, 0x8
    sh $v0, 0x6($a1)
    sh $zero, 0x8($a1)
    jal RefreshActorMenu
     ori $a1, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFF18 RunSummonWindow
# WHAT IT DOES: Lets the player choose a summon.
# HOW: Looks at the list again and moves the cursor. Circle takes a summon that is there and not refused and goes
#      on to the choice of a target. Cross goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunSummonWindow, "ax", @progbits
.globl RunSummonWindow
RunSummonWindow:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_8009D164)
    addiu $v1, $v1, %lo(D_8009D164)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $a1, $zero, 0x2
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s2, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94E6)
    addiu $v1, $v1, %lo(D_800F94E6)
    jal RefreshActorMenu
     addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L800E00A8
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E00A8
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800E00A8
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E0074
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lb $v1, 0xB($s0)
    lb $a0, 0xA($s0)
    lh $v0, 0x2($s0)
    sll $v1, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $v0, 1
    addu $s1, $a0, $v0
    sll $v0, $s1, 3
    addu $s0, $v0, $s2
    lbu $v0, 0x6($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800E0064
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800E0064
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lbu $v0, 0x0($s0)
    lui $at, %hi(chosenEntry)
    sh $s1, %lo(chosenEntry)($at)
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lbu $v0, 0x5($s0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    ori $v0, $zero, 0x7
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    j .L800E00A8
     nop
.L800E0064:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800E00A8
     nop
.L800E0074:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800E00A8
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x7
.L800E00A8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800E00C4 EndSummonWindow
# WHAT IT DOES: Nothing, when the summon window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndSummonWindow, "ax", @progbits
.globl EndSummonWindow
EndSummonWindow:
    jr $ra
     nop

# @routine battle 800E00CC StartEnemySkillWindow
# WHAT IT DOES: Prepares the enemy skill list of a party member.
# HOW: Sets the cursor for two columns and twelve rows, three of them in sight. Keeps the place unless the cursor
#      is not remembered. Looks again which skills can be used.
# Entry: nothing. Exit: nothing.
.section .text.StartEnemySkillWindow, "ax", @progbits
.globl StartEnemySkillWindow
StartEnemySkillWindow:
    lui $v0, %hi(cursorRemembered)
    lw $v0, %lo(cursorRemembered)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800E0168
     sw $ra, 0x10($sp)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9502)
    addiu $at, $at, %lo(D_800F9502)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9503)
    addiu $at, $at, %lo(D_800F9503)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F94F8)
    addiu $at, $at, %lo(D_800F94F8)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F94FA)
    addiu $at, $at, %lo(D_800F94FA)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L800E0168:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9504)
    addiu $at, $at, %lo(D_800F9504)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F9505)
    addiu $at, $at, %lo(D_800F9505)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9508)
    addiu $at, $at, %lo(D_800F9508)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800F94FC)
    addiu $at, $at, %lo(D_800F94FC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0xC
    lui $at, %hi(D_800F94FE)
    addiu $at, $at, %lo(D_800F94FE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9509)
    addiu $at, $at, %lo(D_800F9509)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9506)
    addiu $at, $at, %lo(D_800F9506)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9507)
    addiu $at, $at, %lo(D_800F9507)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    nop
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9500)
    addiu $at, $at, %lo(D_800F9500)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal RefreshActorMenu
     ori $a1, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E02C0 RunEnemySkillWindow
# WHAT IT DOES: Lets the player choose an enemy skill.
# HOW: Looks at the list again and moves the cursor. Circle takes a skill that is there and not refused and goes
#      on to the choice of a target. Cross goes back to the commands, here without a sound.
# Entry: nothing. Exit: nothing.
.section .text.RunEnemySkillWindow, "ax", @progbits
.globl RunEnemySkillWindow
RunEnemySkillWindow:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $a1, $zero, 0x3
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal RefreshActorMenu
     sw $s0, 0x10($sp)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $v1, %hi(D_8009D1E4)
    addiu $v1, $v1, %lo(D_8009D1E4)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s2, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F94F8)
    addiu $v1, $v1, %lo(D_800F94F8)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800E044C
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E044C
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800E044C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E0424
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lb $v1, 0xB($s0)
    lb $a0, 0xA($s0)
    lh $v0, 0x2($s0)
    sll $v1, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $v0, 1
    addu $s1, $a0, $v0
    sll $v0, $s1, 3
    addu $s0, $v0, $s2
    lbu $v0, 0x6($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800E0414
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800E0414
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lbu $v0, 0x0($s0)
    nop
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lbu $v0, 0x5($s0)
    lui $at, %hi(chosenEntry)
    sh $s1, %lo(chosenEntry)($at)
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    ori $v0, $zero, 0x4
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    j .L800E044C
     nop
.L800E0414:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800E044C
     nop
.L800E0424:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800E044C
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x4
.L800E044C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800E0468 EndEnemySkillWindow
# WHAT IT DOES: Nothing, when the enemy skill window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndEnemySkillWindow, "ax", @progbits
.globl EndEnemySkillWindow
EndEnemySkillWindow:
    jr $ra
     nop

# @routine battle 800E0470 StartLimitWindow
# WHAT IT DOES: Prepares the window with the limit breaks of a party member.
# HOW: Takes the number of limit breaks and the window's height that goes with it. The cursor goes round unless
#      there is only one. Keeps the place unless the cursor is not remembered.
# Entry: nothing. Exit: nothing; limitBreakCount is the number of lines.
.section .text.StartLimitWindow, "ax", @progbits
.globl StartLimitWindow
StartLimitWindow:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    lui $a0, %hi(limitMember)
    lbu $a0, %lo(limitMember)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CF4E)
    addiu $at, $at, %lo(D_8009CF4E)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F950A)
    addiu $v1, $v1, %lo(D_800F950A)
    addu $a1, $v0, $v1
    lui $at, %hi(limitBreakCount)
    sh $a2, %lo(limitBreakCount)($at)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800E04E4
     addiu $v1, $a2, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(limitBreakCount)
    sh $v0, %lo(limitBreakCount)($at)
.L800E04E4:
    lui $at, %hi(limitWindowHeights)
    addiu $at, $at, %lo(limitWindowHeights)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F3222)
    sh $v0, %lo(D_800F3222)($at)
    lui $at, %hi(limitWindowHeights)
    addiu $at, $at, %lo(limitWindowHeights)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(cursorRemembered)
    lw $v1, %lo(cursorRemembered)($v1)
    addiu $v0, $v0, -0x3
    lui $at, %hi(D_800F3234)
    sh $v0, %lo(D_800F3234)($at)
    bne $v1, $zero, .L800E053C
     ori $a0, $zero, 0x1
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
.L800E053C:
    sb $a0, 0xC($a1)
    lui $v0, %hi(limitBreakCount)
    lhu $v0, %lo(limitBreakCount)($v0)
    nop
    sb $v0, 0xD($a1)
    lui $v1, %hi(limitBreakCount)
    lhu $v1, %lo(limitBreakCount)($v1)
    ori $v0, $zero, 0x1
    sh $v0, 0x4($a1)
    sb $zero, 0x10($a1)
    sh $v1, 0x6($a1)
    lui $v1, %hi(limitBreakCount)
    lh $v1, %lo(limitBreakCount)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800E0584
     nop
    j .L800E0588
     sb $zero, 0x11($a1)
.L800E0584:
    sb $a0, 0x11($a1)
.L800E0588:
    sb $zero, 0xE($a1)
    sb $zero, 0xF($a1)
    jr $ra
     sh $zero, 0x8($a1)

# @routine battle 800E0598 RunLimitWindow
# WHAT IT DOES: Lets the player choose a limit break.
# HOW: Circle takes the limit break under the cursor with its targeting flags and goes on to the choice of a
#      target. Cross goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunLimitWindow, "ax", @progbits
.globl RunLimitWindow
RunLimitWindow:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(limitMember)
    lbu $a0, %lo(limitMember)($a0)
    lui $v1, %hi(member_limits)
    addiu $v1, $v1, %lo(member_limits)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s1, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F950A)
    addiu $v1, $v1, %lo(D_800F950A)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L800E06E0
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E06E0
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E06B0
     andi $v0, $v1, 0x40
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lb $v0, 0xB($s0)
    nop
    addu $v0, $s1, $v0
    lbu $v0, 0x3($v0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    lb $v0, 0xB($s0)
    nop
    addu $v0, $s1, $v0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lbu $v0, 0xB($s0)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    lui $at, %hi(chosenEntry)
    sh $v0, %lo(chosenEntry)($at)
    jal StartTargetChoice
     nop
    ori $v0, $zero, 0x18
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    j .L800E06E0
     nop
.L800E06B0:
    beq $v0, $zero, .L800E06E0
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x18
.L800E06E0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800E06F8 EndLimitWindow
# WHAT IT DOES: Nothing, when the limit window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndLimitWindow, "ax", @progbits
.globl EndLimitWindow
EndLimitWindow:
    jr $ra
     nop
