# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine dschange 800A0000 DiscChangeRun
# WHAT IT DOES: Asks for a disc until it lies in the drive.
# HOW: Unpacks two pictures: the one that names the disc, and one of nine others by chance. Both come up out of the dark in
#      64 steps, the drive is stopped, and the game waits until the lid has been opened and closed again or a button
#      is pressed. Then the screen gets dark and the disc is read. When it cannot be read, or is another one, all of it
#      begins again. The four shoulder buttons with start and select leave the game.
# Entry: the number of the disc, 1 to 3. Exit: 0 when the disc is there, 1 when the player leaves.
.section .text.DiscChangeRun, "ax", @progbits
.globl DiscChangeRun
DiscChangeRun:
    addiu $sp, $sp, -0x58
    sw $fp, 0x50($sp)
    addu $fp, $a0, $zero
    lui $a2, 0x800B
    addiu $v0, $fp, -0x1
    sw $s0, 0x30($sp)
    lui $s0, %hi(disc_picture_files)
    addiu $s0, $s0, %lo(disc_picture_files)
    sll $v0, $v0, 3
    addu $v1, $v0, $s0
    sw $s1, 0x34($sp)
    addiu $s1, $s0, 0x4
    addu $v0, $v0, $s1
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    lw $a0, 0x0($v1)
    lw $a1, 0x0($v0)
    jal DiscReadPackedWait
     addu $a3, $zero, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    ori $s2, $zero, 0x1E0
    addu $s4, $zero, $zero
    addiu $s3, $zero, -0x1
    lui $a2, 0x800C
    ori $a2, $a2, 0x8000
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x18
    addu $s0, $v0, $s0
    addu $v0, $v0, $s1
    lw $a0, 0x0($s0)
    lw $a1, 0x0($v0)
    jal DiscReadPacked
     addu $a3, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
.L800A00CC:
    jal BreakDraw
     nop
    bne $v0, $s3, .L800A00EC
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800A00CC
     nop
.L800A00EC:
    beq $v0, $zero, .L800A0104
     nop
.L800A00F4:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A00F4
     nop
.L800A0104:
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $a0, %hi(disc_draw_areas)
    addiu $a0, $a0, %lo(disc_draw_areas)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x280
    jal SetDefDrawEnv
     sw $s2, 0x10($sp)
    lui $a0, %hi(disc_display_areas)
    addiu $a0, $a0, %lo(disc_display_areas)
    addu $a1, $zero, $zero
    addu $a2, $s4, $zero
    ori $a3, $zero, 0x280
    jal SetDefDispEnv
     sw $s2, 0x10($sp)
    lui $a0, %hi(D_800A1640)
    addiu $a0, $a0, %lo(D_800A1640)
    addu $a1, $zero, $zero
    addu $a2, $s4, $zero
    ori $a3, $zero, 0x280
    jal SetDefDrawEnv
     sw $s2, 0x10($sp)
    lui $a0, %hi(D_800A16B0)
    addiu $a0, $a0, %lo(D_800A16B0)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x280
    jal SetDefDispEnv
     sw $s2, 0x10($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lui $s0, %hi(D_800A16AC)
    addiu $s0, $s0, %lo(D_800A16AC)
    lui $at, %hi(D_800A16C1)
    sb $zero, %lo(D_800A16C1)($at)
    lui $at, %hi(D_800A16AD)
    sb $zero, %lo(D_800A16AD)($at)
    lui $at, %hi(D_800A16C0)
    sb $v0, %lo(D_800A16C0)($at)
    sb $v0, 0x0($s0)
    ori $v0, $zero, 0x280
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1E0
    lui $at, %hi(D_800A1658)
    sb $zero, %lo(D_800A1658)($at)
    lui $at, %hi(D_800A15FC)
    sb $zero, %lo(D_800A15FC)($at)
    lui $at, %hi(D_800A1657)
    sb $zero, %lo(D_800A1657)($at)
    lui $at, %hi(D_800A15FB)
    sb $zero, %lo(D_800A15FB)($at)
    lui $at, %hi(D_800A1656)
    sb $zero, %lo(D_800A1656)($at)
    lui $at, %hi(D_800A15FA)
    sb $zero, %lo(D_800A15FA)($at)
    lui $at, %hi(D_800A1654)
    sh $zero, %lo(D_800A1654)($at)
    lui $at, %hi(D_800A15F8)
    sh $zero, %lo(D_800A15F8)($at)
    lui $at, %hi(D_800A15FD)
    sb $zero, %lo(D_800A15FD)($at)
    lui $at, %hi(D_800A15FE)
    sb $zero, %lo(D_800A15FE)($at)
    lui $at, %hi(D_800A15FF)
    sb $zero, %lo(D_800A15FF)($at)
    lui $at, %hi(D_800A1659)
    sb $zero, %lo(D_800A1659)($at)
    lui $at, %hi(D_800A165A)
    sb $zero, %lo(D_800A165A)($at)
    lui $at, %hi(D_800A165B)
    sb $zero, %lo(D_800A165B)($at)
    lui $at, %hi(disc_drawn_picture)
    sw $zero, %lo(disc_drawn_picture)($at)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ClearImage
     sh $v0, 0x1E($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    addiu $s0, $s0, -0x10
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s0
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    lui $s1, %hi(disc_draw_areas)
    addiu $s1, $s1, %lo(disc_draw_areas)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s1
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     nop
    srl $a2, $v0, 16
    lui $a1, %hi(disc_first_pad_up)
    lw $a1, %lo(disc_first_pad_up)($a1)
    lui $a0, %hi(disc_second_pad_up)
    lw $a0, %lo(disc_second_pad_up)($a0)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $a2
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $a2, %lo(disc_second_pad_held)($at)
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    and $a1, $a1, $v0
    and $a0, $a0, $a2
    lui $at, %hi(disc_first_pad_pressed)
    sw $a1, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a0, %lo(disc_second_pad_pressed)($at)
.L800A0350:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A0350
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v1, %hi(disc_display_areas)
    addiu $v1, $v1, %lo(disc_display_areas)
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    addu $s5, $v1, $zero
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s5
    lui $v1, %hi(disc_draw_areas)
    addiu $v1, $v1, %lo(disc_draw_areas)
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    addu $s4, $v1, $zero
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s4
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     ori $s7, $zero, 0x78
    srl $a3, $v0, 16
    lui $a2, %hi(disc_first_pad_up)
    lw $a2, %lo(disc_first_pad_up)($a2)
    lui $a1, %hi(disc_second_pad_up)
    lw $a1, %lo(disc_second_pad_up)($a1)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $a3
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $a3, %lo(disc_second_pad_held)($at)
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    and $a2, $a2, $v0
    and $a1, $a1, $a3
    lui $at, %hi(disc_first_pad_pressed)
    sw $a2, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a1, %lo(disc_second_pad_pressed)($at)
    jal SetDispMask
     ori $a0, $zero, 0x1
.L800A047C:
    ori $s3, $zero, 0xFF
.L800A0480:
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s5
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s4
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     nop
    srl $a2, $v0, 16
    lui $s2, %hi(disc_drawn_picture)
    lw $s2, %lo(disc_drawn_picture)($s2)
    lui $a1, %hi(disc_first_pad_up)
    lw $a1, %lo(disc_first_pad_up)($a1)
    lui $a0, %hi(disc_second_pad_up)
    lw $a0, %lo(disc_second_pad_up)($a0)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $a2
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $a2, %lo(disc_second_pad_held)($at)
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    and $a1, $a1, $v0
    and $a0, $a0, $a2
    lui $at, %hi(disc_first_pad_pressed)
    sw $a1, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a0, %lo(disc_second_pad_pressed)($at)
    jal GetODE
     nop
    xori $s1, $v0, 0x1
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v0, $v0, 5
    lui $v1, 0x800B
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x154
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x190
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x1E($sp)
    addiu $v0, $s1, 0x154
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1CC
    beq $v0, $zero, .L800A0618
     sh $s7, 0x18($sp)
.L800A05E8:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1CC
    bne $v0, $zero, .L800A05E8
     addiu $s0, $s0, 0x640
.L800A0618:
    lui $v1, 0x800C
    ori $v1, $v1, 0x8000
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x20
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x190
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x1E($sp)
    addiu $v0, $s1, 0x20
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14C
    beq $v0, $zero, .L800A069C
     sh $s7, 0x18($sp)
.L800A066C:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14C
    bne $v0, $zero, .L800A066C
     addiu $s0, $s0, 0x640
.L800A069C:
    sll $s1, $s2, 2
    lui $v0, %hi(disc_dark_lists)
    addiu $v0, $v0, %lo(disc_dark_lists)
    addu $s1, $s1, $v0
    addu $a0, $s1, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    sll $s0, $s2, 4
    lui $v0, %hi(disc_dark_tiles)
    addiu $v0, $v0, %lo(disc_dark_tiles)
    addu $s0, $s0, $v0
    jal SetTile
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x20
    sh $v0, 0xA($a1)
    ori $v0, $zero, 0x190
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0x1C0
    sb $s3, 0x4($a1)
    sb $s3, 0x5($a1)
    sb $s3, 0x6($a1)
    sh $s7, 0x8($a1)
    jal AddPrim
     sh $v0, 0xE($a1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v1, %hi(disc_dark_modes)
    addiu $v1, $v1, %lo(disc_dark_modes)
    addu $s0, $s0, $v1
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    jal DrawOTag
     addu $a0, $s1, $zero
    addiu $v0, $s3, -0x4
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800A0480
     nop
    jal DiscStopForChange
     addu $s6, $zero, $zero
.L800A0784:
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s5
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s4
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     nop
    srl $a1, $v0, 16
    lui $a2, %hi(disc_first_pad_up)
    lw $a2, %lo(disc_first_pad_up)($a2)
    lui $a0, %hi(disc_second_pad_up)
    lw $a0, %lo(disc_second_pad_up)($a0)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $a1
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    ori $v1, $zero, 0x90F
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $a1, %lo(disc_second_pad_held)($at)
    and $a2, $a2, $v0
    and $a0, $a0, $a1
    lui $at, %hi(disc_first_pad_pressed)
    sw $a2, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a0, %lo(disc_second_pad_pressed)($at)
    beq $v0, $v1, .L800A0C1C
     andi $v0, $a2, 0xF0
    bne $v0, $zero, .L800A09FC
     nop
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x20
    lbu $v0, 0x20($sp)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800A0784
     nop
.L800A08C0:
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s5
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s4
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     nop
    srl $a1, $v0, 16
    lui $a2, %hi(disc_first_pad_up)
    lw $a2, %lo(disc_first_pad_up)($a2)
    lui $a0, %hi(disc_second_pad_up)
    lw $a0, %lo(disc_second_pad_up)($a0)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $a1
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    ori $v1, $zero, 0x90F
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $a1, %lo(disc_second_pad_held)($at)
    and $a2, $a2, $v0
    and $a0, $a0, $a1
    lui $at, %hi(disc_first_pad_pressed)
    sw $a2, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a0, %lo(disc_second_pad_pressed)($at)
    beq $v0, $v1, .L800A0C1C
     andi $v0, $a2, 0xF0
    bne $v0, $zero, .L800A09FC
     nop
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x20
    lbu $v0, 0x20($sp)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A08C0
     nop
.L800A09FC:
    ori $s3, $zero, 0x40
.L800A0A00:
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s5
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s4
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(shown_draw_area)
    sw $v0, %lo(shown_draw_area)($at)
    jal PadReadBoth
     nop
    ori $a1, $zero, 0x1
    srl $t0, $v0, 16
    lui $s2, %hi(disc_drawn_picture)
    lw $s2, %lo(disc_drawn_picture)($s2)
    lui $a3, %hi(disc_first_pad_up)
    lw $a3, %lo(disc_first_pad_up)($a3)
    lui $a2, %hi(disc_second_pad_up)
    lw $a2, %lo(disc_second_pad_up)($a2)
    nor $v1, $zero, $v0
    lui $at, %hi(disc_first_pad_up)
    sw $v1, %lo(disc_first_pad_up)($at)
    nor $v1, $zero, $t0
    lui $at, %hi(disc_second_pad_up)
    sw $v1, %lo(disc_second_pad_up)($at)
    lui $v1, %hi(disc_dark_lists)
    addiu $v1, $v1, %lo(disc_dark_lists)
    lui $at, %hi(disc_first_pad_held)
    sw $v0, %lo(disc_first_pad_held)($at)
    lui $at, %hi(disc_second_pad_held)
    sw $t0, %lo(disc_second_pad_held)($at)
    sll $s1, $s2, 2
    addu $s1, $s1, $v1
    and $a3, $a3, $v0
    and $a2, $a2, $t0
    lui $at, %hi(disc_first_pad_pressed)
    sw $a3, %lo(disc_first_pad_pressed)($at)
    lui $at, %hi(disc_second_pad_pressed)
    sw $a2, %lo(disc_second_pad_pressed)($at)
    jal ClearOTagR
     addu $a0, $s1, $zero
    sll $s0, $s2, 4
    lui $v0, %hi(disc_dark_tiles)
    addiu $v0, $v0, %lo(disc_dark_tiles)
    addu $s0, $s0, $v0
    jal SetTile
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x8
    sb $v0, 0x4($a1)
    sb $v0, 0x5($a1)
    sb $v0, 0x6($a1)
    ori $v0, $zero, 0x280
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0x1E0
    sh $zero, 0x8($a1)
    sh $zero, 0xA($a1)
    jal AddPrim
     sh $v0, 0xE($a1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v1, %hi(disc_dark_modes)
    addiu $v1, $v1, %lo(disc_dark_modes)
    addu $s0, $s0, $v1
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    jal DrawOTag
     addu $a0, $s1, $zero
    addiu $v0, $s3, -0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A0A00
     nop
    jal DiscCheckNew
     nop
    bne $v0, $zero, .L800A047C
     ori $v0, $zero, 0x1
    beq $s6, $v0, .L800A0C24
     nop
    jal GetDiscNumber
     nop
    bne $v0, $fp, .L800A0480
     ori $s3, $zero, 0xFF
    j .L800A0C24
     addu $v0, $zero, $zero
.L800A0C1C:
    j .L800A09FC
     ori $s6, $zero, 0x1
.L800A0C24:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
