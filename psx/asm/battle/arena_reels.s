# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E5978 DrawArenaWindowLow
# WHAT IT DOES: Draws the arena's window for the step it is in, and turns the reels.
# HOW: Step 0 asks whether to go on and shows the points. Step 1 draws one reel for each battle won, four
#      pictures each, moves those that turn, and stops the last one at the button; one that is stopped
#      turns on until a picture stands in its place. Steps 2, 3 and 5 show a text.
# Entry: arenaStep is the step, arenaFightsWon the reels before the last. Exit: nothing.
.section .text.DrawArenaWindowLow, "ax", @progbits
.globl DrawArenaWindowLow
DrawArenaWindowLow:
    lui $v1, %hi(arenaStep)
    lbu $v1, %lo(arenaStep)($v1)
    addiu $sp, $sp, -0x88
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800E5EFC
     sw $s0, 0x60($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_800A1050)
    addiu $at, $at, %lo(D_800A1050)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E59D4:
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x8
    lui $a2, %hi(arenaGoOnText)
    addiu $a2, $a2, %lo(arenaGoOnText)
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009D2FC)
    sb $v0, %lo(D_8009D2FC)($at)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x2E
    ori $a1, $zero, 0x1C
    lui $a2, %hi(arenaAnswersText)
    addiu $a2, $a2, %lo(arenaAnswersText)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xB0
    ori $a1, $zero, 0xC
    lui $a2, %hi(arenaCurrentPointsText)
    addiu $a2, $a2, %lo(arenaCurrentPointsText)
    ori $a3, $zero, 0x5
    lui $v0, %hi(D_8009D2F9)
    lbu $v0, %lo(D_8009D2F9)($v0)
    lui $s0, %hi(D_8009D2F8)
    lbu $s0, %lo(D_8009D2F8)($s0)
    lui $v1, %hi(D_8009D2FA)
    lbu $v1, %lo(D_8009D2FA)($v1)
    sll $v0, $v0, 8
    addu $s0, $s0, $v0
    sll $v1, $v1, 16
    lui $v0, %hi(D_8009D2FB)
    lbu $v0, %lo(D_8009D2FB)($v0)
    addu $s0, $s0, $v1
    sll $v0, $v0, 24
    jal DrawMenuTextLow
     addu $s0, $s0, $v0
    ori $a0, $zero, 0xF0
    ori $a1, $zero, 0x1C
    addu $a2, $s0, $zero
    ori $a3, $zero, 0xA
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    j .L800E5EFC
     nop
.L800E5A90:
    ori $a1, $zero, 0x3
    ori $a3, $zero, 0x32
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    addu $s5, $zero, $zero
    addiu $fp, $v0, 0x1
    sll $v1, $fp, 4
    ori $v0, $zero, 0xA0
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lw $a0, 0x20($sp)
    jal DrawReelShadingLow
     sll $a2, $fp, 5
    beq $fp, $zero, .L800E5C9C
     ori $v0, $zero, 0x100
    lui $s7, %hi(next_packet)
    addiu $s7, $s7, %lo(next_packet)
    sw $zero, 0x50($sp)
    lui $t0, %hi(arenaReelPositions)
    addiu $t0, $t0, %lo(arenaReelPositions)
    sw $t0, 0x58($sp)
.L800E5AE4:
    addu $s4, $zero, $zero
    lw $s6, 0x58($sp)
    lw $t0, 0x50($sp)
    nop
    sw $t0, 0x28($sp)
.L800E5AF8:
    lh $v1, 0x0($s6)
    nop
    bgez $v1, .L800E5B0C
     lui $v0, 0x5555
    addiu $v1, $v1, 0x7
.L800E5B0C:
    ori $v0, $v0, 0x5556
    sra $v1, $v1, 3
    addiu $v1, $v1, 0x1
    subu $v1, $s4, $v1
    mult $v1, $v0
    sra $v0, $v1, 31
    mfhi $t0
    subu $v0, $t0, $v0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal GetArenaReelRow
     subu $a0, $v1, $a0
    lw $t0, 0x28($sp)
    lui $v1, 0x6666
    addu $v0, $t0, $v0
    sll $v0, $v0, 2
    lui $at, %hi(arenaReels)
    addiu $at, $at, %lo(arenaReels)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $v1, $v1, 0x6667
    sra $s2, $v0, 24
    mult $s2, $v1
    sll $s1, $s4, 5
    lw $a0, 0x0($s7)
    sra $v0, $v0, 31
    mfhi $t0
    sra $v1, $t0, 1
    subu $v1, $v1, $v0
    addu $s0, $v1, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    subu $v1, $s2, $v0
    sll $s3, $v1, 5
    lhu $v0, 0x0($s6)
    sll $s0, $s0, 5
    andi $v0, $v0, 0x7
    sll $v0, $v0, 2
    addiu $v0, $v0, -0x34
    jal SetSprt
     addu $s1, $s1, $v0
    lw $a0, 0x0($s7)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    sll $v0, $s5, 5
    lw $t0, 0x20($sp)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addu $v0, $t0, $v0
    sh $v0, 0x8($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x20
    sh $v1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x12($v0)
    lui $at, %hi(arenaReelPalettes)
    addiu $at, $at, %lo(arenaReelPalettes)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    ori $a0, $zero, 0x120
    jal GetClut
     addiu $a1, $a1, 0x1E0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $s4, $s4, 0x1
    sh $v0, 0xE($v1)
    lw $a1, 0x0($s7)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    jal AddPrim
     sw $v0, 0x0($s7)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L800E5AF8
     nop
    lw $t0, 0x50($sp)
    addiu $s5, $s5, 0x1
    addiu $t0, $t0, 0x3
    sw $t0, 0x50($sp)
    lw $t0, 0x58($sp)
    slt $v0, $s5, $fp
    addiu $t0, $t0, 0x2
    bne $v0, $zero, .L800E5AE4
     sw $t0, 0x58($sp)
    ori $v0, $zero, 0x100
.L800E5C9C:
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    sh $v0, 0x1E($sp)
    lwl $v0, 0x1F($sp)
    lwr $v0, 0x1C($sp)
    nop
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x58
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x1C
    beq $fp, $zero, .L800E5D3C
     addu $s5, $zero, $zero
    lui $a0, %hi(arenaReelPositions)
    addiu $a0, $a0, %lo(arenaReelPositions)
.L800E5CEC:
    lui $at, %hi(arenaReelsStopped)
    addiu $at, $at, %lo(arenaReelsStopped)
    addu $at, $at, $s5
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800E5D14
     nop
    lhu $v0, 0x0($a0)
    j .L800E5D28
     addiu $v0, $v0, 0x1
.L800E5D14:
    lhu $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0x7
    beq $v0, $zero, .L800E5D2C
     addiu $v0, $v1, 0x1
.L800E5D28:
    sh $v0, 0x0($a0)
.L800E5D2C:
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $fp
    bne $v0, $zero, .L800E5CEC
     addiu $a0, $a0, 0x2
.L800E5D3C:
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    beq $v0, $zero, .L800E5D58
     addiu $v0, $v0, -0x1
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
.L800E5D58:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E5EFC
     nop
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    bne $v0, $zero, .L800E5EFC
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800E5EFC
     ori $v0, $zero, 0x1
    lui $v1, %hi(arenaFightsWon)
    lbu $v1, %lo(arenaFightsWon)($v1)
    nop
    lui $at, %hi(arenaReelsStopped)
    addiu $at, $at, %lo(arenaReelsStopped)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1E3
    j .L800E5EFC
     nop
.L800E5DC4:
    lui $s0, %hi(arenaSlotStartText)
    addiu $s0, $s0, %lo(arenaSlotStartText)
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    ori $a0, $zero, 0xA0
    subu $a0, $a0, $v1
    j .L800E5EE4
     ori $a1, $zero, 0x16
.L800E5DF0:
    ori $a0, $zero, 0x89
    ori $a1, $zero, 0x1C
    lui $s0, %hi(arenaHandicapTexts)
    addiu $s0, $s0, %lo(arenaHandicapTexts)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(arenaReelPositions)
    addiu $at, $at, %lo(arenaReelPositions)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800E5E3C
     nop
    addiu $v0, $v0, 0x7
.L800E5E3C:
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sra $v0, $v0, 3
    ori $v1, $zero, 0x1
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v0, $v1, 31
    mfhi $t0
    subu $v0, $t0, $v0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal GetArenaReelRow
     subu $a0, $v1, $a0
    ori $a0, $zero, 0x55
    ori $a1, $zero, 0xC
    lui $a2, %hi(arenaFightsWon)
    lbu $a2, %lo(arenaFightsWon)($a2)
    lui $a3, %hi(battleMenuFrame)
    lw $a3, %lo(battleMenuFrame)($a3)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    andi $a3, $a3, 0x7
    lui $at, %hi(D_800F577B)
    addiu $at, $at, %lo(D_800F577B)
    addu $at, $at, $v1
    lb $a2, 0x0($at)
    addiu $v0, $s0, 0x20
    sll $a2, $a2, 5
    j .L800E5EF4
     addu $a2, $a2, $v0
.L800E5EBC:
    lui $s0, %hi(arenaPraiseText)
    addiu $s0, $s0, %lo(arenaPraiseText)
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    ori $a0, $zero, 0xA0
    subu $a0, $a0, $v1
    ori $a1, $zero, 0xC
.L800E5EE4:
    lui $a3, %hi(battleMenuFrame)
    lw $a3, %lo(battleMenuFrame)($a3)
    addu $a2, $s0, $zero
    andi $a3, $a3, 0x7
.L800E5EF4:
    jal DrawMenuTextLow
     nop
.L800E5EFC:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @table battle 800A1050 D_800A1050
.section .rodata.D_800A1050, "a", @progbits
.globl D_800A1050
D_800A1050:
    .word .L800E59D4
    .word .L800E5A90
    .word .L800E5DC4
    .word .L800E5DF0
    .word .L800E5EFC
    .word .L800E5EBC

# @routine battle 800E5F30 FindArenaCharacter
# WHAT IT DOES: Finds the character that fights in the arena.
# HOW: The last filled place of the party.
# Entry: nothing. Exit: the character; not set when the party is empty.
.section .text.FindArenaCharacter, "ax", @progbits
.globl FindArenaCharacter
FindArenaCharacter:
    addu $v1, $zero, $zero
    ori $a1, $zero, 0xFF
.L800E5F38:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800E5F58
     nop
    addu $a0, $v0, $zero
.L800E5F58:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800E5F38
     nop
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800E5F70 FindArenaMember
# WHAT IT DOES: Finds the party place of the one that fights in the arena.
# HOW: The last filled place.
# Entry: nothing. Exit: the place; not set when the party is empty.
.section .text.FindArenaMember, "ax", @progbits
.globl FindArenaMember
FindArenaMember:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0xFF
    addu $v1, $zero, $zero
.L800E5F7C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800E5F9C
     nop
    addu $a1, $v1, $zero
.L800E5F9C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800E5F7C
     addiu $v1, $v1, 0x1
    jr $ra
     addu $v0, $a1, $zero

# @routine battle 800E5FB4 DoesHandicapBreakMateria
# WHAT IT DOES: Says whether a handicap breaks materia of a kind.
# HOW: Handicaps 0 to 4 each break one kind, 5 breaks all.
# Entry: the handicap, the kind as GetMateriaColour gives it. Exit: 1 when it breaks.
.section .text.DoesHandicapBreakMateria, "ax", @progbits
.globl DoesHandicapBreakMateria
DoesHandicapBreakMateria:
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800E6010
     addu $v1, $zero, $zero
    sll $v0, $a0, 2
    lui $at, %hi(D_800A1068)
    addiu $at, $at, %lo(D_800A1068)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E5FE0:
    j .L800E6004
     ori $v0, $zero, 0x4
.L800E5FE8:
    j .L800E6004
     ori $v0, $zero, 0xA
.L800E5FF0:
    j .L800E6004
     ori $v0, $zero, 0x5
.L800E5FF8:
    j .L800E6004
     ori $v0, $zero, 0x9
.L800E6000:
    ori $v0, $zero, 0x8
.L800E6004:
    bne $a1, $v0, .L800E6010
     nop
.L800E600C:
    ori $v1, $zero, 0x1
.L800E6010:
    jr $ra
     addu $v0, $v1, $zero

# @table battle 800A1068 D_800A1068
.section .rodata.D_800A1068, "a", @progbits
.globl D_800A1068
D_800A1068:
    .word .L800E5FE0
    .word .L800E5FE8
    .word .L800E5FF0
    .word .L800E5FF8
    .word .L800E6000
    .word .L800E600C

# @routine battle 800E6018 BreakArenaMateria
# WHAT IT DOES: Takes away the materia of a character that a handicap breaks.
# HOW: Looks at the eight of the weapon and the eight of the armour side by side.
# Entry: the character, the handicap. Exit: nothing.
.section .text.BreakArenaMateria, "ax", @progbits
.globl BreakArenaMateria
BreakArenaMateria:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_8009C778)
    addiu $a0, $a0, %lo(D_8009C778)
    addiu $v1, $a0, 0x20
    sw $s4, 0x20($sp)
    addu $s4, $v0, $v1
    sw $s0, 0x10($sp)
    addu $s0, $s4, $zero
    sw $s1, 0x14($sp)
    addu $s1, $v0, $a0
    sw $ra, 0x24($sp)
.L800E6060:
    lw $a0, 0x0($s1)
    nop
    beq $a0, $s2, .L800E6090
     nop
    jal GetMateriaColour
     nop
    addu $a0, $s3, $zero
    jal DoesHandicapBreakMateria
     addu $a1, $v0, $zero
    beq $v0, $zero, .L800E6090
     nop
    sw $s2, 0x0($s1)
.L800E6090:
    lw $a0, 0x0($s0)
    nop
    beq $a0, $s2, .L800E60C0
     nop
    jal GetMateriaColour
     nop
    addu $a0, $s3, $zero
    jal DoesHandicapBreakMateria
     addu $a1, $v0, $zero
    beq $v0, $zero, .L800E60C0
     nop
    sw $s2, 0x0($s0)
.L800E60C0:
    addiu $s0, $s0, 0x4
    addiu $v0, $s4, 0x20
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800E6060
     addiu $s1, $s1, 0x4
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800E60F8 ApplyArenaHandicap
# WHAT IT DOES: Gives the points for the reel that has stopped and does what its handicap says.
# HOW: A picture's word holds the points in its lower 24 bits and the handicap above. Most handicaps change
#      the saved character; level and HP that leave their range become 1. The member's values are then worked
#      out again, and the handicaps that change those are applied again for every reel so far.
# Entry: arenaFightsWon counts the reels. Exit: nothing; arenaHandicaps holds what the next battle has to do.
.section .text.ApplyArenaHandicap, "ax", @progbits
.globl ApplyArenaHandicap
ApplyArenaHandicap:
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    lui $s1, %hi(D_8009D2F8)
    addiu $s1, $s1, %lo(D_8009D2F8)
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    lbu $a0, 0x0($s1)
    lbu $v1, 0x2($s1)
    addiu $s3, $v0, -0x1
    lui $v0, %hi(arenaReelPositions)
    addiu $v0, $v0, %lo(arenaReelPositions)
    sll $s2, $s3, 1
    addu $s5, $s2, $v0
    sll $v1, $v1, 16
    lbu $v0, 0x1($s1)
    lh $a1, 0x0($s5)
    sll $v0, $v0, 8
    addu $a0, $a0, $v0
    lbu $v0, 0x3($s1)
    addu $a0, $a0, $v1
    sll $v0, $v0, 24
    bgez $a1, .L800E6174
     addu $s0, $a0, $v0
    addiu $a1, $a1, 0x7
.L800E6174:
    lui $s4, 0x5555
    ori $s4, $s4, 0x5556
    sra $v1, $a1, 3
    ori $s6, $zero, 0x1
    subu $v1, $s6, $v1
    mult $v1, $s4
    sra $v0, $v1, 31
    mfhi $a2
    subu $v0, $a2, $v0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal GetArenaReelRow
     subu $a0, $v1, $a0
    lui $v1, 0xFF
    addu $s2, $s2, $s3
    addu $v0, $s2, $v0
    sll $v0, $v0, 2
    lui $at, %hi(arenaReels)
    addiu $at, $at, %lo(arenaReels)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    addu $s0, $s0, $v0
    sra $v0, $s0, 8
    sb $v0, 0x1($s1)
    sra $v0, $s0, 16
    sb $v0, 0x2($s1)
    sra $v0, $s0, 24
    sb $s0, 0x0($s1)
    sb $v0, 0x3($s1)
    lh $v1, 0x0($s5)
    lui $s0, %hi(arenaReels)
    addiu $s0, $s0, %lo(arenaReels)
    bgez $v1, .L800E6208
     nop
    addiu $v1, $v1, 0x7
.L800E6208:
    sra $v1, $v1, 3
    subu $v1, $s6, $v1
    mult $v1, $s4
    sra $v0, $v1, 31
    mfhi $a2
    subu $v0, $a2, $v0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal GetArenaReelRow
     subu $a0, $v1, $a0
    addu $v0, $s2, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lb $s0, 0x3($v0)
    jal FindArenaCharacter
     nop
    jal FindArenaMember
     addu $s1, $v0, $zero
    addu $s3, $v0, $zero
    lui $at, %hi(arenaHandicaps)
    sb $zero, %lo(arenaHandicaps)($at)
    sltiu $v0, $s0, 0x18
    beq $v0, $zero, .L800E6538
     sll $v0, $s0, 2
    lui $at, %hi(D_800A1080)
    addiu $at, $at, %lo(D_800A1080)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E6284:
    addu $a0, $s1, $zero
    jal BreakArenaMateria
     addu $a1, $s0, $zero
    sll $v0, $s3, 3
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $at, %hi(memberListPlaces)
    addiu $at, $at, %lo(memberListPlaces)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800F90BF)
    addiu $at, $at, %lo(D_800F90BF)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E62C4:
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    ori $v1, $zero, 0xFF
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E62EC:
    sll $v1, $s1, 5
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C73E)
    addiu $at, $at, %lo(D_8009C73E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009C73E)
    addiu $at, $at, %lo(D_8009C73E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E6328:
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    lw $a0, 0x0($v0)
    jal GetHours
     nop
    sll $a0, $s1, 5
    addu $a0, $a0, $s1
    sll $a0, $a0, 2
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E6380:
    sll $v1, $s1, 5
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x5
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E63BC:
    sll $v1, $s1, 5
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0xA
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E63F8:
    sll $v1, $s1, 5
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C766)
    addiu $at, $at, %lo(D_8009C766)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009C766)
    addiu $at, $at, %lo(D_8009C766)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E6434:
    sll $v1, $s1, 5
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C76A)
    addiu $at, $at, %lo(D_8009C76A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009C76A)
    addiu $at, $at, %lo(D_8009C76A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E6470:
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C766)
    addiu $at, $at, %lo(D_8009C766)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8009C76A)
    addiu $at, $at, %lo(D_8009C76A)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    srl $v1, $v1, 1
    srl $a0, $a0, 1
    lui $at, %hi(D_8009C766)
    addiu $at, $at, %lo(D_8009C766)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8009C76A)
    addiu $at, $at, %lo(D_8009C76A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E64CC:
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C768)
    addiu $at, $at, %lo(D_8009C768)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L800E653C
     sll $v0, $s1, 5
.L800E64F0:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    j .L800E6530
     ori $v0, $v0, 0x10
.L800E6500:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    j .L800E6530
     ori $v0, $v0, 0x2
.L800E6510:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    j .L800E6530
     ori $v0, $v0, 0x4
.L800E6520:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    nop
    ori $v0, $v0, 0x8
.L800E6530:
    lui $at, %hi(arenaHandicaps)
    sb $v0, %lo(arenaHandicaps)($at)
.L800E6538:
    sll $v0, $s1, 5
.L800E653C:
    addu $v0, $v0, $s1
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x65
    beq $v0, $zero, .L800E656C
     nop
    bne $v1, $zero, .L800E6584
     sll $v0, $s1, 5
.L800E656C:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $s1, 5
.L800E6584:
    addu $v0, $v0, $s1
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x2710
    beq $v0, $zero, .L800E65B4
     nop
    bne $v1, $zero, .L800E65C8
     nop
.L800E65B4:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C764)
    addiu $at, $at, %lo(D_8009C764)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800E65C8:
    jal ComputeMemberStats
     addu $a0, $s3, $zero
    jal UpdateCharacterStats
     andi $a0, $s3, 0xFF
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    nop
    blez $v0, .L800E676C
     addu $s2, $zero, $zero
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $s1, $v0, 6
    sll $s0, $s2, 1
.L800E65FC:
    lui $at, %hi(arenaReelPositions)
    addiu $at, $at, %lo(arenaReelPositions)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L800E661C
     nop
    addiu $v0, $v0, 0x7
.L800E661C:
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sra $v0, $v0, 3
    ori $v1, $zero, 0x1
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v0, $v1, 31
    mfhi $a2
    subu $v0, $a2, $v0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal GetArenaReelRow
     subu $a0, $v1, $a0
    addu $v1, $s0, $s2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F577B)
    addiu $at, $at, %lo(D_800F577B)
    addu $at, $at, $v1
    lb $s0, 0x0($at)
    ori $v0, $zero, 0x8
    beq $s0, $v0, .L800E66CC
     slti $v0, $s0, 0x9
    beq $v0, $zero, .L800E6690
     ori $v0, $zero, 0x7
    beq $s0, $v0, .L800E66AC
     nop
    j .L800E6754
     nop
.L800E6690:
    ori $v0, $zero, 0x9
    beq $s0, $v0, .L800E66FC
     ori $v0, $zero, 0xB
    beq $s0, $v0, .L800E672C
     nop
    j .L800E6754
     nop
.L800E66AC:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    nop
    ori $v0, $v0, 0x20
    lui $at, %hi(arenaHandicaps)
    sb $v0, %lo(arenaHandicaps)($at)
    j .L800E6754
     nop
.L800E66CC:
    lui $at, %hi(D_8009D856)
    addiu $at, $at, %lo(D_8009D856)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009D856)
    addiu $at, $at, %lo(D_8009D856)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L800E6754
     nop
.L800E66FC:
    lui $at, %hi(D_8009D854)
    addiu $at, $at, %lo(D_8009D854)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009D854)
    addiu $at, $at, %lo(D_8009D854)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L800E6754
     nop
.L800E672C:
    lui $at, %hi(D_8009DC5C)
    addiu $at, $at, %lo(D_8009DC5C)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    lui $at, %hi(D_8009DC5C)
    addiu $at, $at, %lo(D_8009DC5C)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
.L800E6754:
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800E65FC
     sll $s0, $s2, 1
.L800E676C:
    sll $v1, $s3, 4
    addu $v1, $v1, $s3
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    sll $a0, $s3, 2
    sll $v0, $v0, 8
    lui $at, %hi(displayedHp)
    addiu $at, $at, %lo(displayedHp)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 8
    lui $at, %hi(displayedMp)
    addiu $at, $at, %lo(displayedMp)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    sll $v0, $s3, 3
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $at, %hi(memberListPlaces)
    addiu $at, $at, %lo(memberListPlaces)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800F90BF)
    addiu $at, $at, %lo(D_800F90BF)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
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

# @table battle 800A1080 D_800A1080
.section .rodata.D_800A1080, "a", @progbits
.globl D_800A1080
D_800A1080:
    .word .L800E6284
    .word .L800E6284
    .word .L800E6284
    .word .L800E6284
    .word .L800E6284
    .word .L800E6284
    .word .L800E62C4
    .word .L800E6538
    .word .L800E6538
    .word .L800E6538
    .word .L800E62EC
    .word .L800E6538
    .word .L800E6500
    .word .L800E6510
    .word .L800E6520
    .word .L800E6328
    .word .L800E6380
    .word .L800E63BC
    .word .L800E63F8
    .word .L800E6434
    .word .L800E6470
    .word .L800E64CC
    .word .L800E6538
    .word .L800E64F0

# @routine battle 800E6848 DrawWorryWindowLow
# WHAT IT DOES: Draws the window that asks whether to look after the other party.
# HOW: The question and its two answers side by side.
# Entry: nothing. Exit: nothing.
.section .text.DrawWorryWindowLow, "ax", @progbits
.globl DrawWorryWindowLow
DrawWorryWindowLow:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x8
    sw $s0, 0x10($sp)
    lui $s0, %hi(worryTexts)
    addiu $s0, $s0, %lo(worryTexts)
    addu $a2, $s0, $zero
    sw $ra, 0x14($sp)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x2C
    ori $a1, $zero, 0x1C
    addiu $a2, $s0, 0x22
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetWorryAnswerWidthLow
     nop
    addiu $a0, $v0, 0x4C
    ori $a1, $zero, 0x1C
    addiu $a2, $s0, 0x44
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
