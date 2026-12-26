# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_aeroga 801B008C DrawSpiralBandPiece
# WHAT IT DOES: Draws one streak of wind and makes it older.
# HOW: A strip as high as 100 between the streak's two points. Its two ends take neighbouring colours of a table of
#      seven, so the colours run along the streak; all of them are dimmed together. It goes after 8 frames.
# Entry: the streak. Exit: the packet pointer moves on; a streak that is over gives its place back.
.section .text.DrawSpiralBandPiece, "ax", @progbits
.globl DrawSpiralBandPiece
DrawSpiralBandPiece:
    addiu $sp, $sp, -0x70
    sw $s1, 0x64($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x60($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x6C($sp)
    jal SetRotMatrix
     sw $s2, 0x68($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x28($sp)
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x32
    sh $v0, 0x2A($sp)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x2C($sp)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0x30($sp)
    lhu $v0, 0xE($s1)
    nop
    addiu $v0, $v0, -0x32
    sh $v0, 0x32($sp)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x34($sp)
    lhu $v0, 0x4($s1)
    addiu $a0, $sp, 0x28
    sh $v0, 0x38($sp)
    lhu $v0, 0x6($s1)
    addiu $a1, $sp, 0x30
    addiu $v0, $v0, 0x32
    sh $v0, 0x3A($sp)
    lhu $v0, 0x8($s1)
    lui $s2, 0x3A00
    sh $v0, 0x3C($sp)
    lhu $v0, 0xC($s1)
    addiu $a2, $sp, 0x38
    sh $v0, 0x40($sp)
    lhu $v0, 0xE($s1)
    lui $s0, %hi(wind_packet_pointer)
    lw $s0, %lo(wind_packet_pointer)($s0)
    addiu $v0, $v0, 0x32
    sh $v0, 0x42($sp)
    lhu $v0, 0x10($s1)
    addiu $a3, $sp, 0x40
    sh $v0, 0x44($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x58
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x5C
    jal RotAverage4
     sw $v0, 0x24($sp)
    addu $a3, $v0, $zero
    blez $a3, .L801B0490
     lui $a2, 0x9249
    lhu $v1, 0x2($s1)
    ori $a2, $a2, 0x2493
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a2
    lui $a1, %hi(wind_brightness)
    lh $a1, %lo(wind_brightness)($a1)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(wind_colours)
    addiu $at, $at, %lo(wind_colours)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x48($sp)
    lhu $v1, 0x2($s1)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a2
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0A6A)
    addiu $at, $at, %lo(D_801B0A6A)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x49($sp)
    lhu $v1, 0x2($s1)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a2
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0A6C)
    addiu $at, $at, %lo(D_801B0A6C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x4A($sp)
    lh $a0, 0x2($s1)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a2
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(wind_colours)
    addiu $at, $at, %lo(wind_colours)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x50($sp)
    lh $a0, 0x2($s1)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a2
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0A6A)
    addiu $at, $at, %lo(D_801B0A6A)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x51($sp)
    lh $a0, 0x2($s1)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a2
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0A6C)
    addiu $at, $at, %lo(D_801B0A6C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v0, $a1
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 1
    sb $v0, 0x52($sp)
    lui $v0, 0x800
    sw $v0, 0x0($s0)
    lbu $v0, 0x48($sp)
    lbu $a0, 0x49($sp)
    lbu $v1, 0x4A($sp)
    or $v0, $v0, $s2
    sll $a0, $a0, 8
    or $v0, $v0, $a0
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    sw $v0, 0x14($s0)
    sw $v0, 0x4($s0)
    lbu $v0, 0x50($sp)
    lbu $a0, 0x51($sp)
    lbu $v1, 0x52($sp)
    or $v0, $v0, $s2
    sll $a0, $a0, 8
    or $v0, $v0, $a0
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    sra $a0, $a3, 2
    sll $a0, $a0, 2
    sw $v0, 0x1C($s0)
    sw $v0, 0xC($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(wind_packet_pointer)
    sw $v0, %lo(wind_packet_pointer)($at)
.L801B0490:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04CC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B04CC
     nop
    sh $zero, 0x0($s1)
.L801B04CC:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_aeroga 801B04E8 DrawSpiralBandPieces
# WHAT IT DOES: Draws all streaks of wind there are.
# HOW: Goes through the table and passes over the free places.
# Entry: nothing. Exit: nothing.
.section .text.DrawSpiralBandPieces, "ax", @progbits
.globl DrawSpiralBandPieces
DrawSpiralBandPieces:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(wind_streaks)
    addiu $s1, $s1, %lo(wind_streaks)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x1C($sp)
.L801B050C:
    lui $at, %hi(wind_streaks)
    addiu $at, $at, %lo(wind_streaks)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0530
     addiu $s0, $s0, 0x14
    jal DrawSpiralBandPiece
     addu $a0, $s1, $zero
.L801B0530:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xC8
    bne $v0, $zero, .L801B050C
     addiu $s1, $s1, 0x14
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_aeroga 801B055C NewSpiralBandPiece
# WHAT IT DOES: Finds a place for a new streak.
# HOW: Takes the first free one of the table and marks it.
# Entry: nothing. Exit: the streak, or 0 when all are in use.
.section .text.NewSpiralBandPiece, "ax", @progbits
.globl NewSpiralBandPiece
NewSpiralBandPiece:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a0, %hi(wind_streaks)
    addiu $a0, $a0, %lo(wind_streaks)
    addu $v1, $a0, $zero
.L801B0570:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B0588
     addu $v0, $a0, $zero
    j .L801B05A0
     sh $a2, 0x0($v1)
.L801B0588:
    addiu $a0, $a0, 0x14
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801B0570
     addiu $v1, $v1, 0x14
    addu $v0, $zero, $zero
.L801B05A0:
    jr $ra
     nop

# @routine m_aeroga 801B05A8 WindSpiralBand
# WHAT IT DOES: Goes round the target and leaves two streaks behind it in every frame.
# HOW: Each step turns by a sixteenth of the circle and widens it. The older of the two streaks starts one step further on in
#      its colours. It ends when the effect says that no more streaks are wanted.
# Entry: nothing; the running task holds its circle. Exit: nothing.
.section .text.WindSpiralBand, "ax", @progbits
.globl WindSpiralBand
WindSpiralBand:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B073C
     addu $s0, $v0, $v1
    addu $s1, $zero, $zero
.L801B05E0:
    lh $a0, 0x14($s0)
    jal rcos
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($sp)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x1C($sp)
    lhu $v0, 0x14($s0)
    lhu $v1, 0x18($s0)
    addiu $v0, $v0, 0x100
    sh $v0, 0x14($s0)
    lhu $v0, 0x16($s0)
    lh $a0, 0x14($s0)
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x16($s0)
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal NewSpiralBandPiece
     sh $v0, 0x14($sp)
    addu $a1, $v0, $zero
    beq $a1, $zero, .L801B070C
     addiu $v0, $s1, 0x1
    lhu $v0, 0x10($sp)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x14($sp)
    lhu $v1, 0x8($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a1)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xE($a1)
    ori $v0, $zero, 0x1
    lhu $v1, 0x1C($sp)
    lhu $a0, 0x8($s0)
    subu $v0, $v0, $s1
    sh $v0, 0x2($a1)
    addu $v1, $v1, $a0
    sh $v1, 0x10($a1)
    addiu $v0, $s1, 0x1
.L801B070C:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B05E0
     nop
    lui $v0, %hi(wind_over)
    lh $v0, %lo(wind_over)($v0)
    nop
    beq $v0, $zero, .L801B073C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B073C:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_aeroga 801B0754 RunSpiralBands
# WHAT IT DOES: Runs the wind at one target.
# HOW: Draws the streaks. In the first 16 frames it starts a circling task in every second frame, each at another height
#      and widest in the middle. The target is hit in frame 50; from frame 45 on the colours dim, and
#      frame 60 ends everything.
# Entry: nothing; the running task holds the place and the target. Exit: nothing.
.section .text.RunSpiralBands, "ax", @progbits
.globl RunSpiralBands
RunSpiralBands:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal DrawSpiralBandPieces
     addu $s1, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0940
     nop
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B08C8
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B08C8
     nop
    lui $a0, %hi(WindSpiralBand)
    addiu $a0, $a0, %lo(WindSpiralBand)
    jal StartEffectTask
     nop
    lhu $v1, 0x2($s1)
    sll $v0, $v0, 5
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    sll $v1, $v1, 1
    lui $at, %hi(wind_heights)
    addiu $at, $at, %lo(wind_heights)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lhu $v1, 0xC($s1)
    addu $s2, $v0, $s2
    jal func_80042DA8
     sh $v1, 0x4($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sll $a1, $s0, 7
    sll $s0, $s0, 23
    lhu $v1, 0xE($s1)
    sra $s0, $s0, 15
    addu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    addiu $v0, $v0, -0x232
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s1)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xC8
    jal rsin
     sh $v0, 0x16($s2)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x5
    jal func_80042DA8
     sh $v1, 0x18($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08BC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B08BC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
.L801B08C8:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B08E4
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B08E4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B0910
     ori $v1, $zero, 0x3C
    lui $v0, %hi(wind_brightness)
    lhu $v0, %lo(wind_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(wind_brightness)
    sh $v0, %lo(wind_brightness)($at)
.L801B0910:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0940
     ori $v0, $zero, 0x1
    lui $at, %hi(wind_over)
    sh $v0, %lo(wind_over)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0940:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_aeroga 801B095C StartSpiralBandsOnTarget
# WHAT IT DOES: Starts the wind at one target.
# HOW: The task takes the place of the target's middle bone; the spell's sound plays on the target's side.
# Entry: the target. Exit: nothing.
.section .text.StartSpiralBandsOnTarget, "ax", @progbits
.globl StartSpiralBandsOnTarget
StartSpiralBandsOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(RunSpiralBands)
    addiu $a0, $a0, %lo(RunSpiralBands)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0xA3
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x40
    jal PlayBattleSoundAtActor
     sh $a1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_aeroga 801B09F0 AerogaStart
# WHAT IT DOES: Starts Aeroga.
# HOW: Starts the task for the drawing memory, starts the wind at each target four frames apart, and empties the
#      table of streaks.
# Entry: the targets as bits, the action's number for the battle. Exit: nothing.
.section .text.AerogaStart, "ax", @progbits
.globl AerogaStart
AerogaStart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AeroPacketBufferTask)
    addiu $a0, $a0, %lo(AeroPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSpiralBandsOnTarget)
    addiu $a3, $a3, %lo(StartSpiralBandsOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $v0, $zero, 0xF8C
.L801B0A30:
    lui $at, %hi(wind_streaks)
    addiu $at, $at, %lo(wind_streaks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x14
    bgez $v0, .L801B0A30
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
