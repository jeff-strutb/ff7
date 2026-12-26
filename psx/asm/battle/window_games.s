# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E0294 RunTifaReelWindow
# WHAT IT DOES: Runs the window of Tifa's reels: gives the limit command when all have stopped.
# HOW: The reels are stopped where they are drawn. When all stand, circle gives the command, keeps the results
#      and closes the windows. Cross goes back to the commands as long as no reel is stopped.
# Entry: nothing. Exit: nothing.
.section .text.RunTifaReelWindow, "ax", @progbits
.globl RunTifaReelWindow
RunTifaReelWindow:
    lui $v1, %hi(limitMember)
    lbu $v1, %lo(limitMember)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(member_limits)
    addiu $v1, $v1, %lo(member_limits)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x1B
    bne $v1, $v0, .L800E03B4
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E03B4
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E0370
     andi $v0, $v1, 0x40
    jal GetTifaReelState
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E03B4
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lbu $v0, 0x3($s0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    lbu $v0, 0x0($s0)
    lui $at, %hi(chosenEntry)
    sh $zero, %lo(chosenEntry)($at)
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    jal StartTargetChoice
     nop
    jal GiveBattleCommand
     nop
    jal StoreTifaReelResults
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x1B
    j .L800E03AC
     ori $a0, $zero, 0x1
.L800E0370:
    beq $v0, $zero, .L800E03B4
     nop
    jal GetTifaReelState
     nop
    bne $v0, $zero, .L800E03B4
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x1B
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800E03AC:
    jal CloseBattleWindow
     nop
.L800E03B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E03C8 EndTifaReelWindow
# WHAT IT DOES: Nothing, when the window of Tifa's reels closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndTifaReelWindow, "ax", @progbits
.globl EndTifaReelWindow
EndTifaReelWindow:
    jr $ra
     nop

# @routine battle 800E03F0 RunCaitSlotWindow
# WHAT IT DOES: Runs the window of Cait Sith's slots: gives the limit command when all reels have stopped.
# HOW: The reels are stopped where they are drawn. When all stand, circle gives the command, keeps the results
#      and closes the windows. Cross goes back to the commands as long as no reel is stopped.
# Entry: nothing. Exit: nothing.
.section .text.RunCaitSlotWindow, "ax", @progbits
.globl RunCaitSlotWindow
RunCaitSlotWindow:
    lui $v1, %hi(limitMember)
    lbu $v1, %lo(limitMember)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(member_limits)
    addiu $v1, $v1, %lo(member_limits)
    addu $s0, $v0, $v1
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L800E0514
     nop
    lui $v0, %hi(battleButtonUsed)
    lw $v0, %lo(battleButtonUsed)($v0)
    nop
    bne $v0, $zero, .L800E0514
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800E04CC
     ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    jal GetCaitSlotState
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800E0514
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lbu $v0, 0x3($s0)
    nop
    lui $at, %hi(chosenTargetFlags)
    sh $v0, %lo(chosenTargetFlags)($at)
    lbu $v0, 0x0($s0)
    lui $at, %hi(chosenEntry)
    sh $zero, %lo(chosenEntry)($at)
    lui $at, %hi(chosenAction)
    sh $v0, %lo(chosenAction)($at)
    jal StartTargetChoice
     nop
    jal GiveBattleCommand
     nop
    jal StoreCaitSlotResults
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x1A
    j .L800E050C
     ori $a0, $zero, 0x1
.L800E04CC:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800E0514
     nop
    jal GetCaitSlotState
     nop
    bne $v0, $zero, .L800E0514
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x1A
    ori $v0, $zero, 0x1
    lui $at, %hi(battleButtonUsed)
    sw $v0, %lo(battleButtonUsed)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(battleInputWindow)
    sh $v0, %lo(battleInputWindow)($at)
.L800E050C:
    jal CloseBattleWindow
     nop
.L800E0514:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E0528 EndCaitSlotWindow
# WHAT IT DOES: Nothing, when the window of Cait Sith's slots closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndCaitSlotWindow, "ax", @progbits
.globl EndCaitSlotWindow
EndCaitSlotWindow:
    jr $ra
     nop

# @routine battle 800E0530 StartArenaWindow
# WHAT IT DOES: Prepares the window of the Battle Square that comes up between two fights.
# HOW: Sets a cursor for two answers side by side, closes the windows 1 to 27, starts with the step that praises
#      the player, and takes the data of the next reel.
# Entry: nothing. Exit: nothing.
.section .text.StartArenaWindow, "ax", @progbits
.globl StartArenaWindow
StartArenaWindow:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(D_800F9132)
    addiu $a0, $a0, %lo(D_800F9132)
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x2
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    sw $ra, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $s0, $zero, 0x1
.L800E0588:
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800E05B0
     nop
    sll $a0, $s0, 16
    jal CloseBattleWindow
     sra $a0, $a0, 16
.L800E05B0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1C
    bne $v0, $zero, .L800E0588
     ori $v0, $zero, 0x5
    lui $at, %hi(arenaStep)
    sb $v0, %lo(arenaStep)($at)
    jal LoadArenaReel
     nop
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800E05E4 RunArenaWindow
# WHAT IT DOES: Runs the window of the Battle Square between two fights: go on or stop, and the reel with the
#      handicap.
# HOW: Works in steps, each left with circle: the praise, the question whether to go on, the word to start the
#      slot, the turning reel, what it brought, the end. Answering no to the question ends the challenge. After
#      the handicap is shown the prompt is answered with yes, and the count of won fights goes up and is kept
#      for the saved game.
# Entry: nothing. Exit: nothing.
.section .text.RunArenaWindow, "ax", @progbits
.globl RunArenaWindow
RunArenaWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L800E077C
     sw $ra, 0x10($sp)
    lui $v1, %hi(arenaStep)
    lbu $v1, %lo(arenaStep)($v1)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800E077C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A100C)
    addiu $at, $at, %lo(D_800A100C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E0630:
    lui $a0, %hi(D_800F9132)
    addiu $a0, $a0, %lo(D_800F9132)
    jal MenuCursorMove
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E077C
     nop
    lui $v0, %hi(D_800F913C)
    lb $v0, %lo(D_800F913C)($v0)
    nop
    bne $v0, $zero, .L800E0688
     nop
    jal StartArenaReel
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(arenaStep)
    sb $v0, %lo(arenaStep)($at)
    j .L800E077C
     nop
.L800E0688:
    jal AnswerBattlePrompt
     addu $a0, $zero, $zero
    j .L800E077C
     nop
.L800E0698:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E077C
     nop
    jal IsArenaReelStopped
     nop
    beq $v0, $zero, .L800E077C
     ori $v0, $zero, 0x3
    lui $at, %hi(arenaStep)
    sb $v0, %lo(arenaStep)($at)
    j .L800E077C
     nop
.L800E06D0:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E077C
     nop
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1D3
    ori $v0, $zero, 0x1
    lui $at, %hi(arenaStep)
    sb $v0, %lo(arenaStep)($at)
    j .L800E077C
     nop
.L800E0704:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E077C
     nop
    jal AnswerBattlePrompt
     ori $a0, $zero, 0x1
    jal CloseBattleWindow
     ori $a0, $zero, 0x1C
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    ori $v1, $zero, 0x4
    lui $at, %hi(arenaStep)
    sb $v1, %lo(arenaStep)($at)
    addiu $v1, $v0, 0x1
    lui $at, %hi(D_8009D2FC)
    sb $v0, %lo(D_8009D2FC)($at)
    lui $at, %hi(arenaFightsWon)
    sb $v1, %lo(arenaFightsWon)($at)
    j .L800E077C
     nop
.L800E075C:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E077C
     nop
    lui $at, %hi(arenaStep)
    sb $zero, %lo(arenaStep)($at)
.L800E077C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A100C D_800A100C
.section .rodata.D_800A100C, "a", @progbits
.globl D_800A100C
D_800A100C:
    .word .L800E0630
    .word .L800E0698
    .word .L800E06D0
    .word .L800E0704
    .word .L800E077C
    .word .L800E075C

# @routine battle 800E078C EndArenaWindow
# WHAT IT DOES: Nothing, when the window of the Battle Square closes.
# HOW: Empty. It stands in the table of routines for closed windows.
# Entry: nothing. Exit: nothing.
.section .text.EndArenaWindow, "ax", @progbits
.globl EndArenaWindow
EndArenaWindow:
    jr $ra
     nop

# @routine battle 800E0794 StartWorryWindow
# WHAT IT DOES: Prepares the window that asks whether the player is worried about the other members.
# HOW: Sets a cursor for two answers side by side and closes all windows but this one and the party's.
# Entry: nothing. Exit: nothing.
.section .text.StartWorryWindow, "ax", @progbits
.globl StartWorryWindow
StartWorryWindow:
    addiu $sp, $sp, -0x48
    lui $a0, %hi(D_800F9144)
    addiu $a0, $a0, %lo(D_800F9144)
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x2
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    sw $ra, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $s0, $zero, 0x1
    ori $s1, $zero, 0x9
.L800E07F4:
    beq $s0, $s1, .L800E0824
     nop
    lui $at, %hi(battleWindowStates)
    addiu $at, $at, %lo(battleWindowStates)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800E0824
     nop
    sll $a0, $s0, 16
    jal CloseBattleWindow
     sra $a0, $a0, 16
.L800E0824:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L800E07F4
     nop
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800E084C RunWorryWindow
# WHAT IT DOES: Lets the player answer whether he is worried about the other members.
# HOW: Circle takes the answer: 1 for the left one, 0 for the right one. Then closes the window.
# Entry: nothing. Exit: nothing.
.section .text.RunWorryWindow, "ax", @progbits
.globl RunWorryWindow
RunWorryWindow:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleInputWindow)
    lh $v1, %lo(battleInputWindow)($v1)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L800E08B4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800F9144)
    addiu $a0, $a0, %lo(D_800F9144)
    jal MenuCursorMove
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E08B4
     nop
    lui $v0, %hi(D_800F914E)
    lb $v0, %lo(D_800F914E)($v0)
    nop
    bne $v0, $zero, .L800E08A4
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x1
.L800E08A4:
    jal AnswerBattlePrompt
     nop
    jal CloseBattleWindow
     ori $a0, $zero, 0x9
.L800E08B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
