# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E4B88 StartCaitSlots
# WHAT IT DOES: Sets Cait Sith's three reels turning.
# HOW: Clears the marks of stopped reels, ignores the button for ten steps and sets the speed to eight steps for
#      a picture.
# Entry: nothing. Exit: nothing.
.section .text.StartCaitSlots, "ax", @progbits
.globl StartCaitSlots
StartCaitSlots:
    ori $v1, $zero, 0x2
    lui $v0, %hi(D_800F33A2)
    addiu $v0, $v0, %lo(D_800F33A2)
.L800E4B94:
    sb $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800E4B94
     addiu $v0, $v0, -0x1
    ori $v0, $zero, 0xA
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(stoppedReelCount)
    sb $zero, %lo(stoppedReelCount)($at)
    lui $at, %hi(reelSpeedShift)
    sb $v0, %lo(reelSpeedShift)($at)
    jr $ra
     nop

# @routine battle 800E4BCC GetCaitSlotState
# WHAT IT DOES: Tells how far Cait Sith's slots are.
# HOW: Looks at the first reel and at the count of stopped ones.
# Entry: nothing. Exit: 0 all reels turn, 1 some stand, 2 all three stand.
.section .text.GetCaitSlotState, "ax", @progbits
.globl GetCaitSlotState
GetCaitSlotState:
    lui $v0, %hi(reelsStopped)
    lbu $v0, %lo(reelsStopped)($v0)
    nop
    bne $v0, $zero, .L800E4BE8
     ori $v1, $zero, 0x3
    j .L800E4C00
     addu $v0, $zero, $zero
.L800E4BE8:
    lui $a0, %hi(stoppedReelCount)
    lbu $a0, %lo(stoppedReelCount)($a0)
    nop
    beq $a0, $v1, .L800E4C00
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x1
.L800E4C00:
    jr $ra
     nop

# @routine battle 800E4C08 DrawCaitSlotsLow
# WHAT IT DOES: Turns, stops and draws Cait Sith's three reels.
# HOW: A stopped reel turns on until a picture stands in its place. When the first is stopped, its picture and
#      the clock decide whether three of a kind can come. If so, the second and the third reel slip up to four
#      pictures further to match the first; if not, the third slips on when it would make the three equal.
# Entry: nothing. Exit: reelsStopped and stoppedReelCount, the stopped reels; caitMiddlePictures, the pictures in the middle.
.section .text.DrawCaitSlotsLow, "ax", @progbits
.globl DrawCaitSlotsLow
DrawCaitSlotsLow:
    addiu $sp, $sp, -0x78
    ori $a0, $zero, 0x6C
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x60
    ori $a3, $zero, 0x32
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    jal DrawReelShadingLow
     sw $s0, 0x50($sp)
    addu $s3, $zero, $zero
    lui $a3, %hi(caitMiddlePictures)
    addiu $a3, $a3, %lo(caitMiddlePictures)
    lui $t1, %hi(caitReelSlips)
    addiu $t1, $t1, %lo(caitReelSlips)
    addiu $t2, $t1, 0x1
    lui $a2, %hi(reelPositions)
    addiu $a2, $a2, %lo(reelPositions)
    addu $a1, $a2, $zero
    lui $t3, %hi(reelSpeedShift)
    lbu $t3, %lo(reelSpeedShift)($t3)
    lui $t0, %hi(caitTripleAllowed)
    lbu $t0, %lo(caitTripleAllowed)($t0)
.L800E4C7C:
    lui $at, %hi(reelsStopped)
    addiu $at, $at, %lo(reelsStopped)
    addu $at, $at, $s3
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800E4CAC
     nop
    lhu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x1
    j .L800E4DB4
     sh $v0, 0x0($a1)
.L800E4CAC:
    lh $v1, 0x0($a1)
    lui $at, %hi(reelStepsPerPicture)
    addiu $at, $at, %lo(reelStepsPerPicture)
    addu $at, $at, $t3
    lbu $v0, 0x0($at)
    addu $a0, $v1, $zero
    addiu $v0, $v0, -0x1
    and $v1, $v1, $v0
    beq $v1, $zero, .L800E4CDC
     addiu $v0, $a0, 0x1
    j .L800E4DB4
     sh $v0, 0x0($a1)
.L800E4CDC:
    ori $v0, $zero, 0x1
    beq $s3, $v0, .L800E4CF8
     ori $v0, $zero, 0x2
    beq $s3, $v0, .L800E4D38
     nop
    j .L800E4DB8
     addiu $s3, $s3, 0x1
.L800E4CF8:
    beq $t0, $zero, .L800E4DB4
     nop
    lbu $v1, 0x0($a3)
    lbu $v0, 0x1($a3)
    nop
    beq $v1, $v0, .L800E4DB4
     nop
    lbu $v0, 0x0($t1)
    nop
    beq $v0, $zero, .L800E4DB4
     addiu $v0, $v0, -0x1
    lhu $v1, 0x2($a2)
    sb $v0, 0x0($t1)
    addiu $v1, $v1, 0x1
    j .L800E4DB4
     sh $v1, 0x2($a2)
.L800E4D38:
    beq $t0, $zero, .L800E4D80
     nop
    lui $v1, %hi(D_800F576D)
    lbu $v1, %lo(D_800F576D)($v1)
    lui $v0, %hi(D_800F576E)
    lbu $v0, %lo(D_800F576E)($v0)
    nop
    beq $v1, $v0, .L800E4DB4
     nop
    lbu $v0, 0x0($t2)
    nop
    beq $v0, $zero, .L800E4DB4
     addiu $v0, $v0, -0x1
    lhu $v1, 0x4($a2)
    sb $v0, 0x0($t2)
    addiu $v1, $v1, 0x1
    j .L800E4DB4
     sh $v1, 0x4($a2)
.L800E4D80:
    lbu $v1, 0x0($a3)
    lbu $v0, 0x1($a3)
    nop
    bne $v1, $v0, .L800E4DB4
     nop
    lbu $v0, 0x2($a3)
    nop
    bne $v1, $v0, .L800E4DB4
     nop
    lhu $v0, 0x4($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($a2)
.L800E4DB4:
    addiu $s3, $s3, 0x1
.L800E4DB8:
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800E4C7C
     addiu $a1, $a1, 0x2
    lui $v1, %hi(limitMember)
    lbu $v1, %lo(limitMember)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800E4E10
     ori $a0, $zero, 0x2
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800E4DF4
     nop
    beq $v1, $zero, .L800E4E04
     ori $t4, $zero, 0x140
    j .L800E4E24
     addu $s3, $zero, $zero
.L800E4DF4:
    beq $v1, $a0, .L800E4E14
     ori $t4, $zero, 0x180
    j .L800E4E24
     addu $s3, $zero, $zero
.L800E4E04:
    sw $t4, 0x10($sp)
    j .L800E4E20
     sw $zero, 0x18($sp)
.L800E4E10:
    ori $t4, $zero, 0x140
.L800E4E14:
    sw $t4, 0x10($sp)
    ori $t4, $zero, 0x100
    sw $t4, 0x18($sp)
.L800E4E20:
    addu $s3, $zero, $zero
.L800E4E24:
    lui $s7, %hi(next_packet)
    addiu $s7, $s7, %lo(next_packet)
    ori $t4, $zero, 0x8C
    sw $t4, 0x40($sp)
    lui $t4, %hi(caitReelPictures)
    addiu $t4, $t4, %lo(caitReelPictures)
    sw $t4, 0x48($sp)
.L800E4E40:
    lui $v1, %hi(reelSpeedShift)
    lbu $v1, %lo(reelSpeedShift)($v1)
    nop
    lui $at, %hi(reelStepsPerPicture)
    addiu $at, $at, %lo(reelStepsPerPicture)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $a1, $zero, 0x30
    div $zero, $a1, $a0
    bne $a0, $zero, .L800E4E70
     nop
    break 7
.L800E4E70:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800E4E88
     lui $at, 0x8000
    bne $a1, $at, .L800E4E88
     nop
    break 6
.L800E4E88:
    mflo $a1
    sll $t4, $s3, 4
    addiu $v1, $v1, 0x1
    sw $t4, 0x30($sp)
    lw $t4, 0x48($sp)
    sll $v0, $s3, 5
    addiu $v0, $v0, 0x6C
    sw $v0, 0x20($sp)
    sll $v0, $s3, 1
    sw $t4, 0x38($sp)
    lui $at, %hi(reelPositions)
    addiu $at, $at, %lo(reelPositions)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, -0x1
    srav $v1, $v0, $v1
    and $v0, $v0, $a0
    mult $a1, $v0
    addu $s5, $zero, $zero
    lw $fp, 0x40($sp)
    andi $s6, $v1, 0xF
    mflo $s4
    subu $s1, $s5, $s6
.L800E4EE4:
    andi $s1, $s1, 0xF
    lw $t4, 0x38($sp)
    lw $a0, 0x0($s7)
    addu $s1, $t4, $s1
    lbu $v0, 0x0($s1)
    lw $t4, 0x30($sp)
    sll $v0, $v0, 1
    addu $v0, $v0, $t4
    lui $at, %hi(caitPicturePlaces)
    addiu $at, $at, %lo(caitPicturePlaces)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    lui $at, %hi(D_800F335D)
    addiu $at, $at, %lo(D_800F335D)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    jal SetPolyFT4
     nop
    lw $a0, 0x0($s7)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lhu $t4, 0x20($sp)
    nop
    sh $t4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $v1, $s4, -0x2C
    sh $v1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $fp, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lhu $t4, 0x20($sp)
    nop
    sh $t4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $v1, $s4, 0x4
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $fp, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $v1, $s2, 0x20
    sb $v1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $s0, $s0, 0x30
    sb $s0, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x24($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x25($v0)
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L800E5054
     ori $a1, $zero, 0x1E2
    ori $a1, $zero, 0x1E1
.L800E5054:
    jal GetClut
     ori $a0, $zero, 0x10
    addu $a0, $zero, $zero
    lw $a2, 0x10($sp)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lw $a3, 0x18($sp)
    ori $a1, $zero, 0x2
    jal GetTPage
     sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0x16($v1)
    lw $a1, 0x0($s7)
    jal AddPrim
     addiu $s4, $s4, 0x30
    lw $v0, 0x0($s7)
    addiu $s5, $s5, 0x1
    addiu $v0, $v0, 0x28
    sw $v0, 0x0($s7)
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L800E4EE4
     subu $s1, $s5, $s6
    lw $t4, 0x40($sp)
    addiu $s3, $s3, 0x1
    addiu $t4, $t4, 0x20
    sw $t4, 0x40($sp)
    lw $t4, 0x48($sp)
    slti $v0, $s3, 0x3
    addiu $t4, $t4, 0x10
    bne $v0, $zero, .L800E4E40
     sw $t4, 0x48($sp)
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    beq $v0, $zero, .L800E50F8
     addiu $v0, $v0, -0x1
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
.L800E50F8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E5294
     nop
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    bne $v0, $zero, .L800E5294
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800E5294
     ori $v0, $zero, 0x1
    lui $v1, %hi(stoppedReelCount)
    lbu $v1, %lo(stoppedReelCount)($v1)
    nop
    beq $v1, $v0, .L800E515C
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800E5180
     nop
    j .L800E519C
     nop
.L800E515C:
    lui $v0, %hi(caitTripleAllowed)
    lbu $v0, %lo(caitTripleAllowed)($v0)
    nop
    beq $v0, $zero, .L800E519C
     ori $v0, $zero, 0x4
    lui $at, %hi(caitReelSlips)
    sb $v0, %lo(caitReelSlips)($at)
    j .L800E519C
     nop
.L800E5180:
    lui $v0, %hi(caitTripleAllowed)
    lbu $v0, %lo(caitTripleAllowed)($v0)
    nop
    beq $v0, $zero, .L800E519C
     ori $v0, $zero, 0x4
    lui $at, %hi(D_800F5771)
    sb $v0, %lo(D_800F5771)($at)
.L800E519C:
    lui $v0, %hi(stoppedReelCount)
    lbu $v0, %lo(stoppedReelCount)($v0)
    nop
    bne $v0, $zero, .L800E5244
     ori $v1, $zero, 0x1
    lui $v1, %hi(caitMiddlePictures)
    lbu $v1, %lo(caitMiddlePictures)($v1)
    lui $at, %hi(caitTripleAllowed)
    sb $zero, %lo(caitTripleAllowed)($at)
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800E5238
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1038)
    addiu $at, $at, %lo(D_800A1038)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E51E8:
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    lw $v0, 0x0($v0)
    j .L800E5224
     andi $v0, $v0, 0x3F
.L800E51FC:
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    lw $v0, 0x0($v0)
    j .L800E5224
     andi $v0, $v0, 0x1
.L800E5210:
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    lw $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x3
.L800E5224:
    bne $v0, $zero, .L800E5238
     nop
.L800E522C:
    ori $v0, $zero, 0x1
    lui $at, %hi(caitTripleAllowed)
    sb $v0, %lo(caitTripleAllowed)($at)
.L800E5238:
    lui $v0, %hi(stoppedReelCount)
    lbu $v0, %lo(stoppedReelCount)($v0)
    ori $v1, $zero, 0x1
.L800E5244:
    lui $at, %hi(reelsStopped)
    addiu $at, $at, %lo(reelsStopped)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(stoppedReelCount)
    lbu $v1, %lo(stoppedReelCount)($v1)
    nop
    sltiu $v0, $v1, 0x4
    beq $v0, $zero, .L800E5294
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800E527C
     nop
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1E3
.L800E527C:
    lui $v0, %hi(stoppedReelCount)
    lbu $v0, %lo(stoppedReelCount)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(stoppedReelCount)
    sb $v0, %lo(stoppedReelCount)($at)
.L800E5294:
    addu $s3, $zero, $zero
    ori $a3, $zero, 0x1
    lui $a2, %hi(caitReelPictures)
    addiu $a2, $a2, %lo(caitReelPictures)
    lui $a1, %hi(reelPositions)
    addiu $a1, $a1, %lo(reelPositions)
.L800E52AC:
    lui $a0, %hi(reelSpeedShift)
    lbu $a0, %lo(reelSpeedShift)($a0)
    lh $v1, 0x0($a1)
    addiu $a1, $a1, 0x2
    lui $at, %hi(reelStepsPerPicture)
    addiu $at, $at, %lo(reelStepsPerPicture)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    addiu $v0, $v0, -0x1
    and $s6, $v1, $v0
    srav $v1, $v1, $a0
    andi $v1, $v1, 0xF
    sltu $v0, $zero, $s6
    addu $s6, $v1, $v0
    subu $v0, $a3, $s6
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(caitMiddlePictures)
    addiu $at, $at, %lo(caitMiddlePictures)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800E52AC
     addiu $a2, $a2, 0x10
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x1A
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @table battle 800A1038 D_800A1038
.section .rodata.D_800A1038, "a", @progbits
.globl D_800A1038
D_800A1038:
    .word .L800E51E8
    .word .L800E51FC
    .word .L800E522C
    .word .L800E5210
    .word .L800E522C
    .word .L800E51FC

# @routine battle 800E5358 StoreCaitSlotResults
# WHAT IT DOES: Keeps the pictures on which Cait Sith's reels have stopped, for the limit break.
# HOW: Reads the picture in the middle row of each reel.
# Entry: nothing. Exit: slotResults.
.section .text.StoreCaitSlotResults, "ax", @progbits
.globl StoreCaitSlotResults
StoreCaitSlotResults:
    addu $a0, $zero, $zero
    ori $a3, $zero, 0x1
    lui $a2, %hi(caitReelPictures)
    addiu $a2, $a2, %lo(caitReelPictures)
    lui $a1, %hi(reelPositions)
    addiu $a1, $a1, %lo(reelPositions)
.L800E5370:
    lh $v0, 0x0($a1)
    lui $v1, %hi(reelSpeedShift)
    lbu $v1, %lo(reelSpeedShift)($v1)
    addiu $a1, $a1, 0x2
    addiu $v1, $v1, 0x1
    srav $v0, $v0, $v1
    andi $v0, $v0, 0xF
    subu $v0, $a3, $v0
    andi $v0, $v0, 0xF
    addu $v0, $a2, $v0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(slotResults)
    addiu $at, $at, %lo(slotResults)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800E5370
     addiu $a2, $a2, 0x10
    jr $ra
     nop

# @routine battle 800E53C8 StartTifaReels
# WHAT IT DOES: Sets Tifa's reels turning, one for each limit break she has learned.
# HOW: The limit level sets how many of the bits of the learned limits count: 3, 6, 9 or 10. Each bit that is
#      set gives a reel. Clears the marks of stopped reels and ignores the button for ten steps.
# Entry: nothing. Exit: tifaReelCount, how many reels; tifaReelLimits, their limits.
.section .text.StartTifaReels, "ax", @progbits
.globl StartTifaReels
StartTifaReels:
    addiu $sp, $sp, -0x8
    ori $v1, $zero, 0x6
    lui $v0, %hi(D_800F33A6)
    addiu $v0, $v0, %lo(D_800F33A6)
.L800E53D8:
    sb $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800E53D8
     addiu $v0, $v0, -0x1
    lui $v1, %hi(D_8009C84E)
    lbu $v1, %lo(D_8009C84E)($v1)
    ori $v0, $zero, 0xA
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(reelSpeedShift)
    sb $v0, %lo(reelSpeedShift)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(stoppedReelCount)
    sb $zero, %lo(stoppedReelCount)($at)
    beq $v1, $v0, .L800E5458
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800E5434
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800E5450
     nop
    j .L800E546C
     nop
.L800E5434:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E5460
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800E5468
     nop
    j .L800E546C
     nop
.L800E5450:
    j .L800E546C
     ori $a0, $zero, 0x3
.L800E5458:
    j .L800E546C
     ori $a0, $zero, 0x6
.L800E5460:
    j .L800E546C
     ori $a0, $zero, 0x9
.L800E5468:
    ori $a0, $zero, 0xA
.L800E546C:
    lui $at, %hi(tifaReelCount)
    sb $zero, %lo(tifaReelCount)($at)
    blez $a0, .L800E54E0
     addu $v1, $zero, $zero
    lui $a1, %hi(D_8009C862)
    addiu $a1, $a1, %lo(D_8009C862)
.L800E5484:
    lhu $v0, 0x0($a1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800E54D0
     nop
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    nop
    lui $at, %hi(tifaReelLimits)
    addiu $at, $at, %lo(tifaReelLimits)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(tifaReelCount)
    sb $v0, %lo(tifaReelCount)($at)
.L800E54D0:
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a0
    bne $v0, $zero, .L800E5484
     nop
.L800E54E0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800E54EC GetTifaReelState
# WHAT IT DOES: Tells how far Tifa's reels are.
# HOW: Looks at the first reel and at the count of stopped ones.
# Entry: nothing. Exit: 0 all reels turn, 1 some stand, 2 all stand.
.section .text.GetTifaReelState, "ax", @progbits
.globl GetTifaReelState
GetTifaReelState:
    lui $v0, %hi(reelsStopped)
    lbu $v0, %lo(reelsStopped)($v0)
    nop
    bne $v0, $zero, .L800E5508
     nop
    j .L800E5528
     addu $v0, $zero, $zero
.L800E5508:
    lui $a0, %hi(stoppedReelCount)
    lbu $a0, %lo(stoppedReelCount)($a0)
    lui $v1, %hi(tifaReelCount)
    lbu $v1, %lo(tifaReelCount)($v1)
    nop
    beq $a0, $v1, .L800E5528
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x1
.L800E5528:
    jr $ra
     nop

# @routine battle 800E5530 DrawTifaReelsLow
# WHAT IT DOES: Turns, stops and draws Tifa's reels.
# HOW: The reels stand in the middle of the screen, five pictures of each; four steps turn one by a picture. The
#      button stops the first that turns; it goes on until a picture stands in its place.
# Entry: nothing. Exit: reelsStopped and stoppedReelCount, the stopped reels.
.section .text.DrawTifaReelsLow, "ax", @progbits
.globl DrawTifaReelsLow
DrawTifaReelsLow:
    addiu $sp, $sp, -0x50
    ori $a1, $zero, 0x3
    ori $a3, $zero, 0x32
    lui $a2, %hi(tifaReelCount)
    lbu $a2, %lo(tifaReelCount)($a2)
    ori $v0, $zero, 0xA0
    sw $ra, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v1, $a2, 4
    subu $s0, $v0, $v1
    addu $a0, $s0, $zero
    jal DrawReelShadingLow
     sll $a2, $a2, 5
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    nop
    blez $v0, .L800E56A8
     addu $s1, $zero, $zero
    addu $s5, $s0, $zero
    lui $s4, %hi(reelPositions)
    addiu $s4, $s4, %lo(reelPositions)
.L800E559C:
    addu $s0, $zero, $zero
    addu $s3, $s4, $zero
    sll $s6, $s5, 16
.L800E55A8:
    lui $v1, %hi(tifaReelPictures)
    addiu $v1, $v1, %lo(tifaReelPictures)
    lui $at, %hi(tifaReelLimits)
    addiu $at, $at, %lo(tifaReelLimits)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    lh $a0, 0x0($s3)
    sll $v0, $v0, 4
    bgez $a0, .L800E55D4
     addu $v1, $v0, $v1
    addiu $a0, $a0, 0x3
.L800E55D4:
    sra $v0, $a0, 2
    subu $v0, $s0, $v0
    andi $v0, $v0, 0xF
    addu $v0, $v1, $v0
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800E5620
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800E560C
     nop
    beq $v1, $zero, .L800E5628
     sra $a0, $s6, 16
    j .L800E5630
     nop
.L800E560C:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800E5630
     sra $a0, $s6, 16
    j .L800E5630
     ori $s2, $zero, 0xA0
.L800E5620:
    j .L800E562C
     ori $s2, $zero, 0xC0
.L800E5628:
    ori $s2, $zero, 0xE0
.L800E562C:
    sra $a0, $s6, 16
.L800E5630:
    sll $a2, $s2, 16
    sra $a2, $a2, 16
    ori $a3, $zero, 0x40
    sll $a1, $s0, 4
    addiu $s0, $s0, 0x1
    lhu $v1, 0x0($s3)
    ori $v0, $zero, 0x20
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0xB
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    andi $v1, $v1, 0x3
    sll $v1, $v1, 2
    addiu $v1, $v1, -0xC
    addu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L800E55A8
     nop
    addiu $s5, $s5, 0x20
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800E559C
     addiu $s4, $s4, 0x2
.L800E56A8:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal LimitDrawingToBattleWindow
     ori $a0, $zero, 0x1B
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    nop
    blez $v0, .L800E5734
     addu $s1, $zero, $zero
    addu $a1, $v0, $zero
    lui $a0, %hi(reelPositions)
    addiu $a0, $a0, %lo(reelPositions)
.L800E56E4:
    lui $at, %hi(reelsStopped)
    addiu $at, $at, %lo(reelsStopped)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800E570C
     nop
    lhu $v0, 0x0($a0)
    j .L800E5720
     addiu $v0, $v0, 0x1
.L800E570C:
    lhu $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0x3
    beq $v0, $zero, .L800E5724
     addiu $v0, $v1, 0x1
.L800E5720:
    sh $v0, 0x0($a0)
.L800E5724:
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $a1
    bne $v0, $zero, .L800E56E4
     addiu $a0, $a0, 0x2
.L800E5734:
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    beq $v0, $zero, .L800E5750
     addiu $v0, $v0, -0x1
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
.L800E5750:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800E57E8
     nop
    lui $v0, %hi(reelButtonDelay)
    lbu $v0, %lo(reelButtonDelay)($v0)
    nop
    bne $v0, $zero, .L800E57E8
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800E57E8
     ori $v1, $zero, 0x1
    lui $v0, %hi(stoppedReelCount)
    lbu $v0, %lo(stoppedReelCount)($v0)
    nop
    lui $at, %hi(reelsStopped)
    addiu $at, $at, %lo(reelsStopped)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(stoppedReelCount)
    lbu $v1, %lo(stoppedReelCount)($v1)
    lui $a0, %hi(tifaReelCount)
    lbu $a0, %lo(tifaReelCount)($a0)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800E57E8
     addiu $v0, $v1, 0x1
    lui $at, %hi(stoppedReelCount)
    sb $v0, %lo(stoppedReelCount)($at)
    andi $v0, $v0, 0xFF
    bne $v0, $a0, .L800E57E8
     nop
    jal PlayBattleSoundVoice4
     ori $a0, $zero, 0x1E3
.L800E57E8:
    lw $ra, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine battle 800E5814 StoreTifaReelResults
# WHAT IT DOES: Keeps the pictures on which Tifa's reels have stopped, for the limit break.
# HOW: Reads the picture in the middle row of each reel.
# Entry: nothing. Exit: tifaReelResults.
.section .text.StoreTifaReelResults, "ax", @progbits
.globl StoreTifaReelResults
StoreTifaReelResults:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    nop
    blez $v0, .L800E58A4
     addu $a0, $zero, $zero
    lui $t0, %hi(tifaReelPictures)
    addiu $t0, $t0, %lo(tifaReelPictures)
    ori $a3, $zero, 0x2
    lui $a2, %hi(reelPositions)
    addiu $a2, $a2, %lo(reelPositions)
.L800E5840:
    lui $at, %hi(tifaReelLimits)
    addiu $at, $at, %lo(tifaReelLimits)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    lh $v1, 0x0($a2)
    sll $v0, $v0, 4
    bgez $v1, .L800E5864
     addu $a1, $v0, $t0
    addiu $v1, $v1, 0x3
.L800E5864:
    sra $v0, $v1, 2
    subu $v0, $a3, $v0
    andi $v0, $v0, 0xF
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(tifaReelResults)
    addiu $at, $at, %lo(tifaReelResults)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v0, %hi(tifaReelCount)
    lbu $v0, %lo(tifaReelCount)($v0)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800E5840
     addiu $a2, $a2, 0x2
.L800E58A4:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800E58B0 StartArenaReel
# WHAT IT DOES: Lets the newest reel of the Battle Square turn.
# HOW: Clears a value that nothing reads and ignores the button for ten steps.
# Entry: nothing. Exit: nothing.
.section .text.StartArenaReel, "ax", @progbits
.globl StartArenaReel
StartArenaReel:
    ori $v0, $zero, 0xA
    lui $at, %hi(arenaReelCleared)
    sb $zero, %lo(arenaReelCleared)($at)
    lui $at, %hi(reelButtonDelay)
    sb $v0, %lo(reelButtonDelay)($at)
    jr $ra
     nop

# @routine battle 800E58CC LoadArenaReel
# WHAT IT DOES: Takes the three handicaps for the next reel of the Battle Square.
# HOW: The loaded data has a row of 21 entries for each start value; the entries of a reel stand seven apart
#      in it.
# Entry: arenaReelRow is the row, arenaFightsWon the reel. Exit: three entries of arenaReels.
.section .text.LoadArenaReel, "ax", @progbits
.globl LoadArenaReel
LoadArenaReel:
    lui $t1, 0x801B
    addu $a0, $zero, $zero
    lui $t0, %hi(arenaReels)
    addiu $t0, $t0, %lo(arenaReels)
    lui $a2, %hi(arenaFightsWon)
    lbu $a2, %lo(arenaFightsWon)($a2)
    lui $v1, %hi(arenaReelRow)
    lbu $v1, %lo(arenaReelRow)($v1)
    sll $v0, $a2, 1
    addu $a3, $v0, $a2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
.L800E5904:
    addu $v0, $a1, $a2
    addu $v1, $a3, $a0
    addiu $a0, $a0, 0x1
    sll $v1, $v1, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lw $v0, 0x0($v0)
    addu $v1, $v1, $t0
    sw $v0, 0x0($v1)
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800E5904
     addiu $a1, $a1, 0x7
    jr $ra
     nop

# @routine battle 800E593C IsArenaReelStopped
# WHAT IT DOES: Tells whether the newest reel of the Battle Square is stopped.
# HOW: Reads its mark.
# Entry: nothing. Exit: 1 when it is stopped.
.section .text.IsArenaReelStopped, "ax", @progbits
.globl IsArenaReelStopped
IsArenaReelStopped:
    lui $v0, %hi(arenaFightsWon)
    lbu $v0, %lo(arenaFightsWon)($v0)
    nop
    lui $at, %hi(arenaReelsStopped)
    addiu $at, $at, %lo(arenaReelsStopped)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    jr $ra
     nop
