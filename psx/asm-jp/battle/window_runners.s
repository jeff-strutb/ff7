# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800DE860 StartManipulateWindow
# WHAT IT DOES: Prepares the window with the commands of a manipulated enemy.
# HOW: Clears its cursor: one column of three rows that goes round. Clears the kind of command and the double
#      choice.
# Entry: nothing. Exit: nothing.
.section .text.StartManipulateWindow, "ax", @progbits
.globl StartManipulateWindow
StartManipulateWindow:
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F96E2)
    sh $v0, %lo(D_800F96E2)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800F96EB)
    sb $v0, %lo(D_800F96EB)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(doubleChoiceStep)
    sb $zero, %lo(doubleChoiceStep)($at)
    lui $at, %hi(D_800F96E8)
    sb $zero, %lo(D_800F96E8)($at)
    lui $at, %hi(D_800F96E9)
    sb $zero, %lo(D_800F96E9)($at)
    lui $at, %hi(D_800F96DE)
    sh $zero, %lo(D_800F96DE)($at)
    lui $at, %hi(D_800F96E0)
    sh $zero, %lo(D_800F96E0)($at)
    lui $at, %hi(D_800F96EA)
    sb $v1, %lo(D_800F96EA)($at)
    lui $at, %hi(D_800F96E4)
    sh $v0, %lo(D_800F96E4)($at)
    lui $at, %hi(D_800F96EE)
    sb $zero, %lo(D_800F96EE)($at)
    lui $at, %hi(D_800F96EF)
    sb $v1, %lo(D_800F96EF)($at)
    lui $at, %hi(D_800F96EC)
    sb $zero, %lo(D_800F96EC)($at)
    lui $at, %hi(D_800F96ED)
    sb $zero, %lo(D_800F96ED)($at)
    lui $at, %hi(D_800F96E6)
    sh $zero, %lo(D_800F96E6)($at)
    lui $at, %hi(commandMenuKind)
    sb $zero, %lo(commandMenuKind)($at)
    lui $at, %hi(ignoresCover)
    sb $v1, %lo(ignoresCover)($at)
    lui $at, %hi(commandSoundPlayed)
    sb $zero, %lo(commandSoundPlayed)($at)
    jr $ra
     nop

# @routine battle 800DE900 RunManipulateWindow
# WHAT IT DOES: Lets the player choose what a manipulated enemy does.
# HOW: Moves the cursor in the list of the enemy. Circle takes an entry that is not refused, as command 32 with
#      all living enemies as targets, and goes on to the choice of a target. An entry that is refused only gives
#      the error sound.
# Entry: nothing. Exit: nothing.
.section .text.RunManipulateWindow, "ax", @progbits
.globl RunManipulateWindow
RunManipulateWindow:
    lui $v0, %hi(commandSoundPlayed)
    lbu $v0, %lo(commandSoundPlayed)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L800DE92C
     sw $s0, 0x10($sp)
    jal SoundPlayBothSides
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x1
    lui $at, %hi(commandSoundPlayed)
    sb $v0, %lo(commandSoundPlayed)($at)
.L800DE92C:
    lui $v1, %hi(manipulatedEnemy)
    lbu $v1, %lo(manipulatedEnemy)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(enemyCommandLists)
    addiu $v1, $v1, %lo(enemyCommandLists)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x13
    bne $v1, $v0, .L800DEA58
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DEA58
     nop
    lui $a0, %hi(D_800F96DE)
    addiu $a0, $a0, %lo(D_800F96DE)
    jal MenuCursorMove
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DEA58
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_800F96E9)
    lb $v1, %lo(D_800F96E9)($v1)
    lui $a0, %hi(D_800F96E0)
    lh $a0, %lo(D_800F96E0)($a0)
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    addu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $s0, $v0, $s0
    lbu $v0, 0x3($s0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800DEA50
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x20
    lui $at, %hi(chosenCommand)
    sb $v0, %lo(chosenCommand)($at)
    lbu $v0, 0x0($s0)
    lui $v1, %hi(D_80163B5A)
    lhu $v1, %lo(D_80163B5A)($v1)
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    lui $at, %hi(selectableTargets)
    sh $v1, %lo(selectableTargets)($at)
    lbu $v0, 0x1($s0)
    nop
    bne $v0, $zero, .L800DEA58
     ori $v0, $zero, 0x13
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    j .L800DEA58
     nop
.L800DEA50:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
.L800DEA58:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DEA6C EndManipulateWindow
# WHAT IT DOES: Nothing, when the window of a manipulated enemy closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndManipulateWindow, "ax", @progbits
.globl EndManipulateWindow
EndManipulateWindow:
    jr $ra
     nop

# @routine battle 800DEA74 StartPlainWindow
# WHAT IT DOES: Nothing, when a window opens that needs no preparation.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartPlainWindow, "ax", @progbits
.globl StartPlainWindow
StartPlainWindow:
    jr $ra
     nop

# @routine battle 800DEA7C EndPlainWindow
# WHAT IT DOES: Nothing, when a window without input closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndPlainWindow, "ax", @progbits
.globl EndPlainWindow
EndPlainWindow:
    jr $ra
     nop

# @routine battle 800DEA84 RunPlainWindow
# WHAT IT DOES: Nothing, on each step of a window that takes no input.
# HOW: Empty. It stands in the table of routines for open windows.
# Entry: nothing. Exit: nothing.
.section .text.RunPlainWindow, "ax", @progbits
.globl RunPlainWindow
RunPlainWindow:
    jr $ra
     nop

# @routine battle 800DEA8C StartTargetInfoWindow
# WHAT IT DOES: Nothing, when the window opens that shows HP, MP or status while a target is chosen.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartTargetInfoWindow, "ax", @progbits
.globl StartTargetInfoWindow
StartTargetInfoWindow:
    jr $ra
     nop

# @routine battle 800DEA94 RunTargetInfoWindow
# WHAT IT DOES: Nothing, on each step of the window that shows HP, MP or status while a target is chosen.
# HOW: Empty. It stands in the table of routines for open windows.
# Entry: nothing. Exit: nothing.
.section .text.RunTargetInfoWindow, "ax", @progbits
.globl RunTargetInfoWindow
RunTargetInfoWindow:
    jr $ra
     nop

# @routine battle 800DEA9C EndTargetInfoWindow
# WHAT IT DOES: Nothing, when the window closes that shows HP, MP or status while a target is chosen.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndTargetInfoWindow, "ax", @progbits
.globl EndTargetInfoWindow
EndTargetInfoWindow:
    jr $ra
     nop

# @routine battle 800DEAA4 StartStatusWindow
# WHAT IT DOES: Nothing, when the window with the party's HP, MP and gauges opens.
# HOW: Empty. It stands in the table of routines for windows that open.
# Entry: nothing. Exit: nothing.
.section .text.StartStatusWindow, "ax", @progbits
.globl StartStatusWindow
StartStatusWindow:
    jr $ra
     nop

# @routine battle 800DEAAC RunStatusWindow
# WHAT IT DOES: Runs the window that is always there: it opens the command window for the next unit in line and
#      closes the windows of a unit that lost its turn.
# HOW: Plays a sound when a limit break becomes ready. R2 switches the marks over the enemies, Select the help
#      window. Moves the shown HP and MP on. Unless the arena's window is up, asks for the first unit in line: a
#      number from 4 on is a manipulated enemy and opens its window, any other the command window. When the first
#      unit is another one than the open window belongs to, all windows are closed; the reels of Tifa and Cait
#      Sith also stop their sound.
# Entry: nothing. Exit: nothing; commandMember is the member that has the command window.
.section .text.RunStatusWindow, "ax", @progbits
.globl RunStatusWindow
RunStatusWindow:
    lui $v0, %hi(limitReadyBefore)
    lbu $v0, %lo(limitReadyBefore)($v0)
    lui $v1, %hi(D_80163B5E)
    lhu $v1, %lo(D_80163B5E)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $v0, .L800DEB40
     sw $s0, 0x10($sp)
    xor $v0, $v1, $v0
    and $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    beq $s1, $zero, .L800DEAF4
     addu $s0, $zero, $zero
    jal SoundPlayBothSides
     ori $a0, $zero, 0x2
    addu $s0, $zero, $zero
.L800DEAF4:
    sll $v0, $s0, 16
.L800DEAF8:
    sra $v1, $v0, 16
    srav $v0, $s1, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800DEB28
     addiu $v0, $s0, 0x1
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    jal AnnounceLimitReady
     nop
    addiu $v0, $s0, 0x1
.L800DEB28:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800DEAF8
     sll $v0, $s0, 16
.L800DEB40:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    lui $v1, %hi(D_80163B5E)
    lhu $v1, %lo(D_80163B5E)($v1)
    andi $v0, $v0, 0x100
    lui $at, %hi(limitReadyBefore)
    sb $v1, %lo(limitReadyBefore)($at)
    beq $v0, $zero, .L800DEB7C
     nop
    lui $v1, %hi(menu_settings)
    addiu $v1, $v1, %lo(menu_settings)
    lhu $v0, 0x0($v1)
    nop
    xori $v0, $v0, 0x4000
    sh $v0, 0x0($v1)
.L800DEB7C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800DEBAC
     nop
    lui $v1, %hi(partyFieldFlags)
    addiu $v1, $v1, %lo(partyFieldFlags)
    lbu $v0, 0x0($v1)
    nop
    xori $v0, $v0, 0x40
    sb $v0, 0x0($v1)
.L800DEBAC:
    jal StepShownHpAndMp
     nop
    lui $v0, %hi(arenaWindowState)
    lbu $v0, %lo(arenaWindowState)($v0)
    nop
    bne $v0, $zero, .L800DED8C
     nop
    jal GetFirstReadyActor
     nop
    addu $s1, $v0, $zero
    andi $v1, $v0, 0xFF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DEC54
     nop
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    nop
    bne $v0, $zero, .L800DEC68
     nop
    lui $v0, %hi(manipulateWindowState)
    lbu $v0, %lo(manipulateWindowState)($v0)
    nop
    bne $v0, $zero, .L800DEC54
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800DEC30
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x13
    addiu $v0, $s1, -0x4
    lui $at, %hi(manipulatedEnemy)
    sb $v0, %lo(manipulatedEnemy)($at)
    j .L800DEC44
     ori $v0, $zero, 0x13
.L800DEC30:
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(commandMember)
    sb $s1, %lo(commandMember)($at)
.L800DEC44:
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal OpenBattleWindow
     nop
.L800DEC54:
    lui $v0, %hi(commandWindowState)
    lbu $v0, %lo(commandWindowState)($v0)
    nop
    beq $v0, $zero, .L800DECFC
     nop
.L800DEC68:
    andi $v1, $s1, 0xFF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DEC8C
     ori $s0, $zero, 0x1
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    nop
    beq $v1, $v0, .L800DECFC
     nop
.L800DEC8C:
    sll $v0, $s0, 16
.L800DEC90:
    sra $a0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800DECD8
     addiu $v0, $s0, 0x1
    jal CloseBattleWindow
     nop
    addiu $v0, $s0, -0x1A
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800DECD8
     addiu $v0, $s0, 0x1
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1E3
    addiu $v0, $s0, 0x1
.L800DECD8:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800DEC90
     sll $v0, $s0, 16
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800DECFC:
    lui $v0, %hi(manipulateWindowState)
    lbu $v0, %lo(manipulateWindowState)($v0)
    nop
    beq $v0, $zero, .L800DED8C
     andi $v1, $s1, 0xFF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800DED34
     nop
    lui $v0, %hi(manipulatedEnemy)
    lbu $v0, %lo(manipulatedEnemy)($v0)
    nop
    addiu $v0, $v0, 0x4
    beq $v1, $v0, .L800DED8C
     nop
.L800DED34:
    ori $s0, $zero, 0x1
    sll $v0, $s0, 16
.L800DED3C:
    sra $a0, $v0, 16
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800DED68
     addiu $v0, $s0, 0x1
    jal CloseBattleWindow
     nop
    addiu $v0, $s0, 0x1
.L800DED68:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L800DED3C
     sll $v0, $s0, 16
    addiu $v0, $zero, -0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800DED8C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800DEDA4 EndStatusWindow
# WHAT IT DOES: Nothing, when the party's window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndStatusWindow, "ax", @progbits
.globl EndStatusWindow
EndStatusWindow:
    jr $ra
     nop

# @routine battle 800DEDAC StartCoinWindow
# WHAT IT DOES: Prepares the window in which the player chooses how much gil to throw.
# HOW: Starts with all the party's gil, but at most 600,000.
# Entry: nothing. Exit: nothing; gilToThrow is the amount.
.section .text.StartCoinWindow, "ax", @progbits
.globl StartCoinWindow
StartCoinWindow:
    lui $v1, 0x9
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    ori $v1, $v1, 0x27C0
    lui $at, %hi(gilToThrow)
    sw $v0, %lo(gilToThrow)($at)
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800DEDD8
     nop
    lui $at, %hi(gilToThrow)
    sw $v1, %lo(gilToThrow)($at)
.L800DEDD8:
    jr $ra
     nop

# @routine battle 800DEDE0 RunCoinWindow
# WHAT IT DOES: Lets the player set the amount of gil to throw.
# HOW: Right and left change it by 1,000, up and down by 10,000. It stays between 0 and 600,000 and within the
#      party's gil. Circle takes it, in tens of gil, and goes on to the choice of a target. Cross goes back to
#      the commands.
# Entry: nothing. Exit: nothing.
.section .text.RunCoinWindow, "ax", @progbits
.globl RunCoinWindow
RunCoinWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L800DEF94
     sw $ra, 0x10($sp)
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DEF94
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800DEE84
     andi $v0, $v1, 0x40
    lui $v1, %hi(gilToThrow)
    lw $v1, %lo(gilToThrow)($v1)
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $v1, $v0
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x14
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    ori $v0, $zero, 0x17
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    mfhi $a1
    srl $v0, $a1, 3
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    jal StartTargetChoice
     nop
    j .L800DEF94
     nop
.L800DEE84:
    beq $v0, $zero, .L800DEEB8
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    jal CloseBattleWindow
     ori $a0, $zero, 0x14
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    j .L800DEF94
     nop
.L800DEEB8:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800DEED4
     nop
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    j .L800DEF28
     addiu $v0, $v0, 0x3E8
.L800DEED4:
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800DEEF0
     nop
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    j .L800DEF28
     addiu $v0, $v0, -0x3E8
.L800DEEF0:
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L800DEF0C
     nop
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    j .L800DEF28
     addiu $v0, $v0, 0x2710
.L800DEF0C:
    andi $v0, $v1, 0x4000
    beq $v0, $zero, .L800DEF30
     nop
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    nop
    addiu $v0, $v0, -0x2710
.L800DEF28:
    lui $at, %hi(gilToThrow)
    sw $v0, %lo(gilToThrow)($at)
.L800DEF30:
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    nop
    bgez $v0, .L800DEF54
     lui $v1, 0x9
    lui $at, %hi(gilToThrow)
    sw $zero, %lo(gilToThrow)($at)
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
.L800DEF54:
    ori $v1, $v1, 0x27C0
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800DEF6C
     nop
    lui $at, %hi(gilToThrow)
    sw $v1, %lo(gilToThrow)($at)
.L800DEF6C:
    lui $v0, %hi(gilToThrow)
    lw $v0, %lo(gilToThrow)($v0)
    lui $v1, %hi(party_gil)
    lw $v1, %lo(party_gil)($v1)
    nop
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800DEF94
     nop
    lui $at, %hi(gilToThrow)
    sw $v1, %lo(gilToThrow)($at)
.L800DEF94:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DEFA4 EndCoinWindow
# WHAT IT DOES: Nothing, when the coin window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndCoinWindow, "ax", @progbits
.globl EndCoinWindow
EndCoinWindow:
    jr $ra
     nop

# @routine battle 800DEFAC StartCommandWindow
# WHAT IT DOES: Prepares the command window of a party member.
# HOW: Makes the member's commands again and the window as wide as their columns need, four commands to a column.
#      Puts the cursor back on the first command unless the option to remember it is set.
# Entry: nothing. Exit: nothing.
.section .text.StartCommandWindow, "ax", @progbits
.globl StartCommandWindow
StartCommandWindow:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    sw $ra, 0x10($sp)
    lui $at, %hi(commandSoundPlayed)
    sb $zero, %lo(commandSoundPlayed)($at)
    jal RefreshActorMenu
     addu $a1, $zero, $zero
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEBD)
    addiu $at, $at, %lo(D_8009CEBD)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    addu $v1, $a1, $zero
    lui $at, %hi(D_800F36EB)
    addiu $at, $at, %lo(D_800F36EB)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F2478)
    sh $v0, %lo(D_800F2478)($at)
    lui $at, %hi(D_800F36EB)
    addiu $at, $at, %lo(D_800F36EB)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(battleMenuCursors)
    addiu $v1, $v1, %lo(battleMenuCursors)
    lui $at, %hi(D_800F248A)
    sh $v0, %lo(D_800F248A)($at)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $a0, %hi(cursorRemembered)
    lw $a0, %lo(cursorRemembered)($a0)
    nop
    bne $a0, $zero, .L800DF068
     addu $v1, $v0, $v1
    sb $zero, 0xA($v1)
    sb $zero, 0xB($v1)
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
.L800DF068:
    ori $v0, $zero, 0x4
    sb $v0, 0xD($v1)
    ori $v0, $zero, 0x4
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x1
    sb $a1, 0xC($v1)
    sh $a1, 0x4($v1)
    sb $zero, 0x10($v1)
    sb $v0, 0x11($v1)
    sb $zero, 0xE($v1)
    sb $zero, 0xF($v1)
    lw $ra, 0x10($sp)
    sh $zero, 0x8($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800DF0A4 RunCommandWindow
# WHAT IT DOES: Lets the player choose the command of a party member.
# HOW: Moves the cursor and steps on over empty places, at most twenty times. Left at the first column opens
#      Change, right at the last one Defend. Circle takes a command that is not refused; the kind of its line
#      decides which window follows. Coin and Throw in one place take turns every 64 steps. A limit opens the
#      reels for Tifa and for Cait Sith's second level, else the list.
# Entry: nothing. Exit: nothing.
.section .text.RunCommandWindow, "ax", @progbits
.globl RunCommandWindow
RunCommandWindow:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    addu $a1, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal RefreshActorMenu
     sw $s0, 0x18($sp)
    lui $v0, %hi(commandSoundPlayed)
    lbu $v0, %lo(commandSoundPlayed)($v0)
    nop
    bne $v0, $zero, .L800DF0F4
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x1
    lui $at, %hi(commandSoundPlayed)
    sb $v0, %lo(commandSoundPlayed)($at)
.L800DF0F4:
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    lui $v1, %hi(battleMenuCursors)
    addiu $v1, $v1, %lo(battleMenuCursors)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $s1, $v0, $v1
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009CEE8)
    addiu $v1, $v1, %lo(D_8009CEE8)
    addu $s2, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800DF6B4
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800DF6B4
     addu $a0, $s1, $zero
    lbu $v0, 0xA($s1)
    lbu $s0, 0xB($s1)
    sll $v0, $v0, 24
    sra $s3, $v0, 24
    sll $s0, $s0, 24
    jal MenuCursorMove
     sra $s0, $s0, 24
    addu $a1, $zero, $zero
    ori $t0, $zero, 0xFF
    lbu $v1, 0xA($s1)
    lbu $v0, 0xB($s1)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a3, $v0, $s0
    subu $a2, $v1, $s3
.L800DF198:
    lb $v1, 0xA($s1)
    lb $a0, 0xB($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $t0, .L800DF254
     addu $v0, $a0, $a3
    sb $v0, 0xB($s1)
    lbu $v0, 0xA($s1)
    lbu $v1, 0xB($s1)
    addu $v0, $v0, $a2
    andi $v1, $v1, 0x3
    sb $v0, 0xA($s1)
    sb $v1, 0xB($s1)
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lb $v1, 0xA($s1)
    lui $at, %hi(D_8009CEBD)
    addiu $at, $at, %lo(D_8009CEBD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800DF224
     nop
    break 7
.L800DF224:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800DF23C
     lui $at, 0x8000
    bne $v1, $at, .L800DF23C
     nop
    break 6
.L800DF23C:
    mfhi $v0
    addiu $a1, $a1, 0x1
    sb $v0, 0xA($s1)
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L800DF198
     nop
.L800DF254:
    lb $v1, 0xA($s1)
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    bne $v1, $v0, .L800DF2B8
     sll $v0, $s3, 16
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800DF2B8
     sll $v0, $s3, 16
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x2
    lui $a0, %hi(D_800F2474)
    lhu $a0, %lo(D_800F2474)($a0)
    ori $v0, $zero, 0x12
    lui $at, %hi(chosenCommand)
    sb $v0, %lo(chosenCommand)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    lb $v0, 0xB($s1)
    j .L800DF318
     addiu $a0, $a0, -0x30
.L800DF2B8:
    sra $v0, $v0, 16
    bne $v1, $v0, .L800DF348
     nop
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800DF348
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0x3
    lui $a0, %hi(D_800F2474)
    lhu $a0, %lo(D_800F2474)($a0)
    lui $v1, %hi(D_800F2478)
    lhu $v1, %lo(D_800F2478)($v1)
    ori $v0, $zero, 0x13
    lui $at, %hi(chosenCommand)
    sb $v0, %lo(chosenCommand)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    lb $v0, 0xB($s1)
    addu $a0, $a0, $v1
.L800DF318:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal OpenBattleWindow
     ori $a1, $a1, 0x3
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    j .L800DF6B4
     nop
.L800DF348:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800DF6B4
     ori $v0, $zero, 0x1
    lui $at, %hi(ignoresCover)
    sb $v0, %lo(ignoresCover)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    lb $v1, 0xA($s1)
    lb $v0, 0xB($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lbu $v0, 0x3($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800DF6AC
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lb $v1, 0xA($s1)
    lb $v0, 0xB($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lbu $a0, 0x1($v0)
    nop
    lui $at, %hi(commandMenuKind)
    sb $a0, %lo(commandMenuKind)($at)
    lb $v1, 0xA($s1)
    lb $v0, 0xB($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lui $v1, %hi(D_80163B5A)
    lhu $v1, %lo(D_80163B5A)($v1)
    lbu $v0, 0x0($v0)
    andi $a0, $a0, 0xFF
    lui $at, %hi(doubleChoiceStep)
    sb $zero, %lo(doubleChoiceStep)($at)
    lui $at, %hi(chosenCommand)
    sb $v0, %lo(chosenCommand)($at)
    sltiu $v0, $a0, 0xC
    lui $at, %hi(selectableTargets)
    sh $v1, %lo(selectableTargets)($at)
    beq $v0, $zero, .L800DF6B4
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0FDC)
    addiu $at, $at, %lo(D_800A0FDC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800DF450:
    ori $v0, $zero, 0x1
    lui $at, %hi(ignoresCover)
    sb $v0, %lo(ignoresCover)($at)
    j .L800DF470
     ori $v0, $zero, 0x1
.L800DF464:
    ori $v0, $zero, 0x1
    lui $at, %hi(ignoresCover)
    sb $zero, %lo(ignoresCover)($at)
.L800DF470:
    lui $at, %hi(targetReturnWindow)
    sh $v0, %lo(targetReturnWindow)($at)
    lui $at, %hi(battleInputWindow)
    sh $zero, %lo(battleInputWindow)($at)
    lb $v1, 0xA($s1)
    lb $v0, 0xB($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lbu $v0, 0x2($v0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    jal StartTargetChoice
     nop
    j .L800DF6B4
     nop
.L800DF4C0:
    ori $v0, $zero, 0x1
    lui $at, %hi(doubleChoiceStep)
    sb $v0, %lo(doubleChoiceStep)($at)
.L800DF4CC:
    ori $v0, $zero, 0x6
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x6
    j .L800DF6B4
     nop
.L800DF4F0:
    ori $v0, $zero, 0x1
    lui $at, %hi(doubleChoiceStep)
    sb $v0, %lo(doubleChoiceStep)($at)
    j .L800DF5C8
     ori $v0, $zero, 0x5
.L800DF504:
    ori $v0, $zero, 0x1
    lui $at, %hi(doubleChoiceStep)
    sb $v0, %lo(doubleChoiceStep)($at)
.L800DF510:
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x7
    j .L800DF55C
     ori $v0, $zero, 0x7
.L800DF524:
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x4
    j .L800DF55C
     ori $v0, $zero, 0x4
.L800DF538:
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800DF580
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x14
    ori $v0, $zero, 0x14
.L800DF55C:
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    jal OpenBattleWindow
     nop
    j .L800DF6B4
     nop
.L800DF580:
    addiu $a1, $zero, -0x1
    ori $v0, $zero, 0x5
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(commandMenuKind)
    sb $v0, %lo(commandMenuKind)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(chosenCommand)
    sb $v0, %lo(chosenCommand)($at)
    jal OpenBattleWindow
     ori $a2, $zero, 0x5
    j .L800DF6B4
     nop
.L800DF5C4:
    ori $v0, $zero, 0x5
.L800DF5C8:
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x5
    j .L800DF6B4
     nop
.L800DF5E8:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v1, %lo(battleButtonUsed)($at)
    lui $at, %hi(limitMember)
    sb $v0, %lo(limitMember)($at)
    andi $v0, $v0, 0xFF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $a0, $zero, 0x2
    bne $v1, $a0, .L800DF640
     ori $v0, $zero, 0x6
    ori $v0, $zero, 0x1B
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    j .L800DF674
     ori $a2, $zero, 0x1B
.L800DF640:
    bne $v1, $v0, .L800DF68C
     ori $v0, $zero, 0x18
    lui $v0, %hi(D_8009C0AE)
    lbu $v0, %lo(D_8009C0AE)($v0)
    nop
    bne $v0, $a0, .L800DF68C
     ori $v0, $zero, 0x18
    ori $v0, $zero, 0x1A
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x1A
.L800DF674:
    jal OpenBattleWindow
     nop
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1D3
    j .L800DF6B4
     nop
.L800DF68C:
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     ori $a2, $zero, 0x18
    j .L800DF6B4
     nop
.L800DF6AC:
    jal SoundPlayBothSides
     ori $a0, $zero, 0x3
.L800DF6B4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table battle 800A0FDC D_800A0FDC
.section .rodata.D_800A0FDC, "a", @progbits
.globl D_800A0FDC
D_800A0FDC:
    .word .L800DF450
    .word .L800DF4CC
    .word .L800DF510
    .word .L800DF5C4
    .word .L800DF524
    .word .L800DF5C4
    .word .L800DF5E8
    .word .L800DF464
    .word .L800DF4C0
    .word .L800DF504
    .word .L800DF4F0
    .word .L800DF538

# @routine battle 800DF6D4 EndCommandWindow
# WHAT IT DOES: Nothing, when the command window closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndCommandWindow, "ax", @progbits
.globl EndCommandWindow
EndCommandWindow:
    jr $ra
     nop
