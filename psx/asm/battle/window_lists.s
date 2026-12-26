# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DF24C StartItemWindow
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
    lui $v1, %hi(D_800F90C6)
    addiu $v1, $v1, %lo(D_800F90C6)
    bne $a0, $zero, .L800DF288
     addu $a1, $v0, $v1
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
.L800DF288:
    ori $v0, $zero, 0x1
    sb $v0, 0xC($a1)
    ori $v0, $zero, 0x3
    sb $v0, 0xD($a1)
    ori $v0, $zero, 0x1
    sh $v0, 0x4($a1)
    lui $v1, %hi(battleItemRows)
    lbu $v1, %lo(battleItemRows)($v1)
    ori $v0, $zero, 0x2
    sb $v0, 0x10($a1)
    sb $zero, 0x11($a1)
    sb $zero, 0xE($a1)
    sb $zero, 0xF($a1)
    sh $zero, 0x8($a1)
    sll $v1, $v1, 1
    jr $ra
     sh $v1, 0x6($a1)

# @routine battle 800DF2CC RunItemWindow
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
    lui $v1, %hi(D_800F90C6)
    addiu $v1, $v1, %lo(D_800F90C6)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800DF50C
     nop
    lui $v0, %hi(battleItemsChanged)
    lbu $v0, %lo(battleItemsChanged)($v0)
    nop
    beq $v0, $zero, .L800DF340
     ori $v0, $zero, 0x1
    lui $at, %hi(battleItemsChanged)
    sb $zero, %lo(battleItemsChanged)($at)
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
.L800DF340:
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF50C
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DF50C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DF4D8
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lbu $v0, 0xA($s0)
    lbu $v1, 0xB($s0)
    lhu $a0, 0x2($s0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lui $v1, %hi(commandMenuKind)
    lbu $v1, %lo(commandMenuKind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800DF3D0
     addu $s1, $a0, $zero
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800DF3F4
     nop
.L800DF3D0:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    lbu $v0, 0x4($v1)
    j .L800DF418
     andi $v0, $v0, 0x2
.L800DF3F4:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    lbu $v0, 0x4($v1)
    nop
    andi $v0, $v0, 0x8
.L800DF418:
    bne $v0, $zero, .L800DF4C8
     sll $v1, $s1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $s0, $v0, $s2
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800DF4C8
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
    beq $v0, $v1, .L800DF50C
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x15
    j .L800DF50C
     nop
.L800DF4C8:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DF50C
     nop
.L800DF4D8:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DF50C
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
.L800DF50C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DF528 EndItemWindow
# WHAT IT DOES: Nothing, when the item window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndItemWindow, "ax", @progbits
.globl EndItemWindow
EndItemWindow:
    jr $ra
     nop

# @routine battle 800DF530 StartMagicWindow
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
    lui $v1, %hi(D_800F90D8)
    addiu $v1, $v1, %lo(D_800F90D8)
    bne $a0, $zero, .L800DF574
     addu $v1, $v0, $v1
    sb $zero, 0xA($v1)
    sb $zero, 0xB($v1)
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
.L800DF574:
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

# @routine battle 800DF5C8 RunMagicWindow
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
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s2, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F90D8)
    addiu $v1, $v1, %lo(D_800F90D8)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800DF7A0
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF7A0
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DF7A0
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DF76C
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
    bne $v0, $zero, .L800DF75C
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800DF75C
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
    beq $v0, $v1, .L800DF7A0
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x15
    j .L800DF7A0
     nop
.L800DF75C:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DF7A0
     nop
.L800DF76C:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DF7A0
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
.L800DF7A0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DF7BC EndMagicWindow
# WHAT IT DOES: Nothing, when the magic window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndMagicWindow, "ax", @progbits
.globl EndMagicWindow
EndMagicWindow:
    jr $ra
     nop

# @routine battle 800DF7C4 StartChangeWindow
# WHAT IT DOES: Nothing, when the Change window opens.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartChangeWindow, "ax", @progbits
.globl StartChangeWindow
StartChangeWindow:
    jr $ra
     nop

# @routine battle 800DF7CC RunChangeWindow
# WHAT IT DOES: Runs the window of the Change command, which moves a member to the other row.
# HOW: Circle gives the command; in the battle formations 3 to 8 it is refused with the error sound. Cross, or
#      right, goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunChangeWindow, "ax", @progbits
.globl RunChangeWindow
RunChangeWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80163626)
    lbu $v1, %lo(D_80163626)($v1)
    ori $a0, $zero, 0x1
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800DF7EC
     sw $ra, 0x10($sp)
    slti $a0, $v1, 0x3
.L800DF7EC:
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800DF8E0
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF8E0
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DF89C
     nop
    beq $a0, $zero, .L800DF88C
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
    j .L800DF8D8
     ori $a0, $zero, 0x2
.L800DF88C:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DF8E0
     nop
.L800DF89C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2040
    beq $v0, $zero, .L800DF8E0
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
.L800DF8D8:
    jal CloseBattleWindow
     nop
.L800DF8E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DF8F0 EndChangeWindow
# WHAT IT DOES: Nothing, when the Change window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndChangeWindow, "ax", @progbits
.globl EndChangeWindow
EndChangeWindow:
    jr $ra
     nop

# @routine battle 800DF8F8 StartDefendWindow
# WHAT IT DOES: Nothing, when the Defend window opens.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartDefendWindow, "ax", @progbits
.globl StartDefendWindow
StartDefendWindow:
    jr $ra
     nop

# @routine battle 800DF900 RunDefendWindow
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
    bne $v1, $v0, .L800DF9E0
     sw $ra, 0x10($sp)
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF9E0
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DF99C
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
    j .L800DF9D8
     ori $a0, $zero, 0x1
.L800DF99C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8040
    beq $v0, $zero, .L800DF9E0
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
.L800DF9D8:
    jal CloseBattleWindow
     nop
.L800DF9E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DF9F0 EndDefendWindow
# WHAT IT DOES: Nothing, when the Defend window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndDefendWindow, "ax", @progbits
.globl EndDefendWindow
EndDefendWindow:
    jr $ra
     nop

# @routine battle 800DF9F8 StartSummonWindow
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
    lui $v1, %hi(D_800F90EA)
    addiu $v1, $v1, %lo(D_800F90EA)
    bne $a0, $zero, .L800DFA3C
     addu $v1, $v0, $v1
    sb $zero, 0xA($v1)
    sb $zero, 0xB($v1)
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
.L800DFA3C:
    ori $v0, $zero, 0x1
    sb $v0, 0xC($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0xD($v1)
    ori $v0, $zero, 0x1
    sh $v0, 0x4($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x2
    sb $v0, 0x10($v1)
    sb $zero, 0x11($v1)
    sb $zero, 0xE($v1)
    sb $zero, 0xF($v1)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $a1, $zero, 0x2
    jal RefreshActorMenu
     sh $zero, 0x8($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFA94 RunSummonWindow
# WHAT IT DOES: Lets the player choose a summon.
# HOW: Looks at the list again and moves the cursor. Circle takes a summon that is there and not refused and goes
#      on to the choice of a target. Cross goes back to the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunSummonWindow, "ax", @progbits
.globl RunSummonWindow
RunSummonWindow:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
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
    lui $v1, %hi(D_800F90EA)
    addiu $v1, $v1, %lo(D_800F90EA)
    jal RefreshActorMenu
     addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L800DFC1C
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DFC1C
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DFC1C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DFBE8
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lb $v0, 0xA($s0)
    lb $v1, 0xB($s0)
    lh $a0, 0x2($s0)
    addu $v0, $v0, $v1
    addu $s1, $v0, $a0
    sll $v0, $s1, 3
    addu $s0, $v0, $s2
    lbu $v0, 0x6($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800DFBD8
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800DFBD8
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
    j .L800DFC1C
     nop
.L800DFBD8:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DFC1C
     nop
.L800DFBE8:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DFC1C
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
.L800DFC1C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DFC38 EndSummonWindow
# WHAT IT DOES: Nothing, when the summon window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndSummonWindow, "ax", @progbits
.globl EndSummonWindow
EndSummonWindow:
    jr $ra
     nop

# @routine battle 800DFC40 StartEnemySkillWindow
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
    bne $v0, $zero, .L800DFCDC
     sw $ra, 0x10($sp)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9106)
    addiu $at, $at, %lo(D_800F9106)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9107)
    addiu $at, $at, %lo(D_800F9107)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F90FC)
    addiu $at, $at, %lo(D_800F90FC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F90FE)
    addiu $at, $at, %lo(D_800F90FE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L800DFCDC:
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9108)
    addiu $at, $at, %lo(D_800F9108)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F9109)
    addiu $at, $at, %lo(D_800F9109)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F910C)
    addiu $at, $at, %lo(D_800F910C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800F9100)
    addiu $at, $at, %lo(D_800F9100)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0xC
    lui $at, %hi(D_800F9102)
    addiu $at, $at, %lo(D_800F9102)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_800F910D)
    addiu $at, $at, %lo(D_800F910D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F910A)
    addiu $at, $at, %lo(D_800F910A)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_800F910B)
    addiu $at, $at, %lo(D_800F910B)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    nop
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_800F9104)
    addiu $at, $at, %lo(D_800F9104)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal RefreshActorMenu
     ori $a1, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DFE34 RunEnemySkillWindow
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
    lui $v1, %hi(D_8009DB94)
    addiu $v1, $v1, %lo(D_8009DB94)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s2, $v0, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F90FC)
    addiu $v1, $v1, %lo(D_800F90FC)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800DFFC0
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DFFC0
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lh $v0, 0x8($s0)
    nop
    bne $v0, $zero, .L800DFFC0
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DFF98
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
    bne $v0, $zero, .L800DFF88
     ori $v0, $zero, 0xFF
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L800DFF88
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
    j .L800DFFC0
     nop
.L800DFF88:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
    j .L800DFFC0
     nop
.L800DFF98:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800DFFC0
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x4
.L800DFFC0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DFFDC EndEnemySkillWindow
# WHAT IT DOES: Nothing, when the enemy skill window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndEnemySkillWindow, "ax", @progbits
.globl EndEnemySkillWindow
EndEnemySkillWindow:
    jr $ra
     nop

# @routine battle 800DFFE4 StartLimitWindow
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
    lui $at, %hi(D_8009D8FE)
    addiu $at, $at, %lo(D_8009D8FE)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_800F910E)
    addiu $v1, $v1, %lo(D_800F910E)
    addu $a1, $v0, $v1
    lui $at, %hi(limitBreakCount)
    sh $a2, %lo(limitBreakCount)($at)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800E0058
     addiu $v1, $a2, -0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(limitBreakCount)
    sh $v0, %lo(limitBreakCount)($at)
.L800E0058:
    lui $at, %hi(limitWindowHeights)
    addiu $at, $at, %lo(limitWindowHeights)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F2C9A)
    sh $v0, %lo(D_800F2C9A)($at)
    lui $at, %hi(limitWindowHeights)
    addiu $at, $at, %lo(limitWindowHeights)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(cursorRemembered)
    lw $v1, %lo(cursorRemembered)($v1)
    addiu $v0, $v0, -0x3
    lui $at, %hi(D_800F2CAC)
    sh $v0, %lo(D_800F2CAC)($at)
    bne $v1, $zero, .L800E00B0
     ori $a0, $zero, 0x1
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
.L800E00B0:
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
    bne $v1, $v0, .L800E00F8
     nop
    j .L800E00FC
     sb $zero, 0x11($a1)
.L800E00F8:
    sb $a0, 0x11($a1)
.L800E00FC:
    sb $zero, 0xE($a1)
    sb $zero, 0xF($a1)
    jr $ra
     sh $zero, 0x8($a1)

# @routine battle 800E010C RunLimitWindow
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
    lui $v1, %hi(D_800F910E)
    addiu $v1, $v1, %lo(D_800F910E)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L800E0254
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E0254
     nop
    jal MenuCursorMove
     addu $a0, $s0, $zero
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E0224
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
    j .L800E0254
     nop
.L800E0224:
    beq $v0, $zero, .L800E0254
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
.L800E0254:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800E026C EndLimitWindow
# WHAT IT DOES: Nothing, when the limit window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndLimitWindow, "ax", @progbits
.globl EndLimitWindow
EndLimitWindow:
    jr $ra
     nop
