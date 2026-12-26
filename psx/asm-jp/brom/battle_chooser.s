# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine brom 800A0000 SetUpChooserScreen
# WHAT IT DOES: Sets up the screen for the chooser.
# HOW: Drawing goes to the picture that is shown, so that what stands there stays until it is drawn over.
# Entry: nothing. Exit: nothing.
.section .text.SetUpChooserScreen, "ax", @progbits
.globl SetUpChooserScreen
SetUpChooserScreen:
    addiu $sp, $sp, -0x28
    addu $a0, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal ResetGraph
     sw $s0, 0x18($sp)
    jal SetGraphDebug
     addu $a0, $zero, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $s1, %hi(chooserDisplayEnv)
    addiu $s1, $s1, %lo(chooserDisplayEnv)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE8
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0xF0
    jal SetDefDispEnv
     sw $v0, 0x10($sp)
    lui $s0, %hi(chooserDrawEnv)
    addiu $s0, $s0, %lo(chooserDrawEnv)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0xE0
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800A0739)
    sb $zero, %lo(D_800A0739)($at)
    lui $at, %hi(D_800A06E3)
    sb $v0, %lo(D_800A06E3)($at)
    lui $at, %hi(D_800A06E2)
    sb $zero, %lo(D_800A06E2)($at)
    lui $at, %hi(D_800A06E4)
    sb $zero, %lo(D_800A06E4)($at)
    lui $at, %hi(D_800A06E0)
    sh $zero, %lo(D_800A06E0)($at)
    jal VSync
     addu $a0, $zero, $zero
    jal PutDispEnv
     addu $a0, $s1, $zero
    jal PutDrawEnv
     addu $a0, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine brom 800A00CC RunBattleChooser
# WHAT IT DOES: Runs the chooser and says which program follows.
# HOW: Waits until the blank draws nothing of its own any more. A chosen battle is loaded, unless the chooser
#      was left.
# Entry: nothing. Exit: game_mode is 1 for the battle, 2 when the chooser was left.
.section .text.RunBattleChooser, "ax", @progbits
.globl RunBattleChooser
RunBattleChooser:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L800A00F8
     sw $s0, 0x10($sp)
.L800A00E4:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L800A00E4
     nop
.L800A00F8:
    ori $s0, $zero, 0x1
    lui $at, %hi(screen_buffer)
    sh $s0, %lo(screen_buffer)($at)
    jal SetUpChooserScreen
     nop
    jal ChooseBattleNumber
     nop
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    nop
    beq $v0, $zero, .L800A0138
     ori $v0, $zero, 0x2
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A0148
     nop
.L800A0138:
    lui $at, %hi(game_mode)
    sh $s0, %lo(game_mode)($at)
    jal NextProgramLoad
     nop
.L800A0148:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine brom 800A015C ShowChooserPicture
# WHAT IT DOES: Shows the background picture as soon as it is read.
# HOW: Unpacks it, changes red and blue over and sends it to the middle of the screen.
# Entry: nothing; the packed picture is at PACKED. Exit: nothing.
.section .text.ShowChooserPicture, "ax", @progbits
.globl ShowChooserPicture
ShowChooserPicture:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, 0x801B
    jal UnpackGzip
     lui $a1, 0x801C
    blez $v0, .L800A0190
     nop
    jal ConvertRawPicture
     lui $a0, 0x801C
    lui $a0, 0x801C
    addiu $a1, $zero, -0x1
    jal SendRawPicture
     addiu $a2, $zero, -0x1
.L800A0190:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine brom 800A01A0 ChooseBattleNumber
# WHAT IT DOES: Lets the number of a battle be chosen.
# HOW: Up and down change it by 1, left and right by 10. Select starts the battle, start or circle leaves.
#      Triangle works the party out anew and reads the picture again. A button that is held counts again
#      after a while.
# Entry: battleRequest is the number to begin with. Exit: the number there; battleExitFlags is not 0 when the chooser
#        was left.
.section .text.ChooseBattleNumber, "ax", @progbits
.globl ChooseBattleNumber
ChooseBattleNumber:
    addiu $sp, $sp, -0x98
    sw $s3, 0x7C($sp)
    lui $s3, %hi(battleRequest)
    lhu $s3, %lo(battleRequest)($s3)
    sw $s7, 0x8C($sp)
    sw $ra, 0x94($sp)
    sw $fp, 0x90($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lui $at, %hi(battleExitFlags)
    sh $zero, %lo(battleExitFlags)($at)
    jal PadUpdateBattle
     addu $s7, $zero, $zero
    jal PadUpdateBattle
     addu $s0, $zero, $zero
.L800A01EC:
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A01EC
     nop
    jal UpdatePartyWideBonuses
     nop
    bne $s7, $zero, .L800A04D8
     addu $s6, $zero, $zero
    addiu $fp, $sp, 0x10
.L800A0220:
    addu $s5, $zero, $zero
    ori $a0, $zero, 0x4
    lui $a2, %hi(ShowChooserPicture)
    addiu $a2, $a2, %lo(ShowChooserPicture)
    jal BattleFileLoad
     lui $a1, 0x801B
    jal DiscWait
     addu $a0, $zero, $zero
    addu $s4, $zero, $zero
.L800A0244:
    jal PadReadBoth
     sll $s0, $s4, 2
    addu $s2, $v0, $zero
    xor $v0, $s5, $s2
    and $s1, $v0, $s2
    lui $v0, %hi(chooserLists)
    addiu $v0, $v0, %lo(chooserLists)
    addu $s0, $s0, $v0
    addu $a0, $s0, $zero
    jal ClearOTag
     ori $a1, $zero, 0x1
    jal DrawListSet
     addu $a0, $s0, $zero
    sll $v0, $s4, 13
    lui $a0, %hi(chooserPackets)
    addiu $a0, $a0, %lo(chooserPackets)
    jal PacketPlaceSet
     addu $a0, $v0, $a0
    bne $s5, $s2, .L800A02A8
     addu $v0, $s6, $zero
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A02AC
     addiu $s6, $s6, 0x1
    j .L800A02AC
     addu $s1, $s5, $zero
.L800A02A8:
    addu $s6, $zero, $zero
.L800A02AC:
    andi $v0, $s1, 0x100
    beq $v0, $zero, .L800A02C0
     addu $s5, $s2, $zero
    j .L800A04D0
     ori $s7, $zero, 0x1
.L800A02C0:
    andi $v0, $s1, 0x820
    beq $v0, $zero, .L800A02DC
     ori $v0, $zero, 0x8000
    lui $at, %hi(battleExitFlags)
    sh $v0, %lo(battleExitFlags)($at)
    j .L800A04D0
     ori $s7, $zero, 0x1
.L800A02DC:
    andi $v0, $s1, 0x20
    bne $v0, $zero, .L800A03C0
     andi $v0, $s1, 0x10
    beq $v0, $zero, .L800A0378
     andi $v0, $s1, 0x1000
    jal ComputeMemberStats
     addu $a0, $zero, $zero
    jal UpdateCharacterStats
     addu $a0, $zero, $zero
    jal ComputeMemberStats
     ori $a0, $zero, 0x1
    jal UpdateCharacterStats
     ori $a0, $zero, 0x1
    jal ComputeMemberStats
     ori $a0, $zero, 0x2
    jal UpdateCharacterStats
     ori $a0, $zero, 0x2
    jal UpdatePartyWideBonuses
     nop
    jal MenuTestStart
     nop
    jal UpdatePartyLimits
     nop
    jal ComputeMemberStats
     addu $a0, $zero, $zero
    jal UpdateCharacterStats
     addu $a0, $zero, $zero
    jal ComputeMemberStats
     ori $a0, $zero, 0x1
    jal UpdateCharacterStats
     ori $a0, $zero, 0x1
    jal ComputeMemberStats
     ori $a0, $zero, 0x2
    jal UpdateCharacterStats
     ori $a0, $zero, 0x2
    jal UpdatePartyWideBonuses
     nop
    j .L800A04D0
     nop
.L800A0378:
    beq $v0, $zero, .L800A0388
     andi $v0, $s1, 0x4000
    j .L800A03C0
     addiu $s3, $s3, 0x1
.L800A0388:
    beq $v0, $zero, .L800A0398
     andi $v0, $s1, 0x8000
    j .L800A03C0
     addiu $s3, $s3, -0x1
.L800A0398:
    beq $v0, $zero, .L800A03B0
     nop
    bgez $s3, .L800A03C0
     addiu $s3, $s3, 0xA
    j .L800A03C0
     addu $s3, $zero, $zero
.L800A03B0:
    andi $v0, $s1, 0x2000
    beq $v0, $zero, .L800A03C0
     nop
    addiu $s3, $s3, -0xA
.L800A03C0:
    bgez $s3, .L800A03D0
     slti $v0, $s3, 0x400
    j .L800A03DC
     addu $s3, $zero, $zero
.L800A03D0:
    bne $v0, $zero, .L800A03E0
     addu $a2, $s3, $zero
    ori $s3, $zero, 0x3FF
.L800A03DC:
    addu $a2, $s3, $zero
.L800A03E0:
    addu $v1, $zero, $zero
    addu $a0, $fp, $zero
.L800A03E8:
    lui $at, %hi(chooserZeroText)
    addu $at, $at, $v1
    lbu $v0, %lo(chooserZeroText)($at)
    addiu $v1, $v1, 0x1
    sb $v0, 0x0($a0)
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800A03E8
     addiu $a0, $a0, 0x1
    beq $a2, $zero, .L800A0454
     lui $a3, 0x6666
    ori $a3, $a3, 0x6667
    addiu $a1, $fp, 0x4
.L800A0418:
    mult $a2, $a3
    addiu $a1, $a1, -0x1
    sra $v0, $a2, 31
    lbu $v1, 0x0($a1)
    mfhi $t0
    sra $a0, $t0, 2
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    subu $v0, $a2, $v0
    addu $a2, $a0, $zero
    addu $v1, $v1, $v0
    bne $a2, $zero, .L800A0418
     sb $v1, 0x0($a1)
.L800A0454:
    ori $a1, $zero, 0xB2
    lui $a2, %hi(chooserLabelText)
    addiu $a2, $a2, %lo(chooserLabelText)
    lui $s0, %hi(chooserBar)
    addiu $s0, $s0, %lo(chooserBar)
    lh $a0, 0x0($s0)
    jal DrawMenuSignsLow
     addu $a3, $zero, $zero
    ori $a1, $zero, 0xB2
    addiu $a2, $sp, 0x10
    lh $a0, 0x0($s0)
    addu $a3, $zero, $zero
    jal DrawMenuSignsLow
     addiu $a0, $a0, 0x30
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xFF
    ori $a2, $zero, 0xFF
    jal ClearImage
     ori $a3, $zero, 0xFF
    sll $v0, $s4, 2
    lui $a0, %hi(chooserLists)
    addiu $a0, $a0, %lo(chooserLists)
    jal DrawOTag
     addu $a0, $v0, $a0
    xori $s4, $s4, 0x1
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x2
    j .L800A0244
     nop
.L800A04D0:
    beq $s7, $zero, .L800A0220
     addu $s6, $zero, $zero
.L800A04D8:
    lui $at, %hi(battleRequest)
    sh $s3, %lo(battleRequest)($at)
    lw $ra, 0x94($sp)
    lw $fp, 0x90($sp)
    lw $s7, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop
