# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine dschange 800A0C58 GameOverRun
# WHAT IT DOES: Shows that the game is over and waits for a button.
# HOW: Starts the music, unpacks the picture and brings it up out of the dark in 64 steps. A button ends that too. Then
#      the music fades and the screen gets dark over 64 pictures.
# Entry: nothing. Exit: nothing.
.section .text.GameOverRun, "ax", @progbits
.globl GameOverRun
GameOverRun:
    addiu $sp, $sp, -0x48
    addu $a0, $zero, $zero
    sw $ra, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal SetDispMask
     sw $s0, 0x28($sp)
    ori $s1, $zero, 0x1E0
    addu $s2, $zero, $zero
    addiu $s0, $zero, -0x1
.L800A0C90:
    jal BreakDraw
     nop
    bne $v0, $s0, .L800A0CB0
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800A0C90
     nop
.L800A0CB0:
    beq $v0, $zero, .L800A0CC8
     nop
.L800A0CB8:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A0CB8
     nop
.L800A0CC8:
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $a0, %hi(disc_draw_areas)
    addiu $a0, $a0, %lo(disc_draw_areas)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x280
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    lui $a0, %hi(disc_display_areas)
    addiu $a0, $a0, %lo(disc_display_areas)
    addu $a1, $zero, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x280
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    lui $a0, %hi(D_800A1640)
    addiu $a0, $a0, %lo(D_800A1640)
    addu $a1, $zero, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x280
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    lui $a0, %hi(D_800A16B0)
    addiu $a0, $a0, %lo(D_800A16B0)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x280
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    lui $a0, 0x1
    ori $a0, $a0, 0xF480
    ori $a1, $zero, 0x800
    lui $a2, 0x800B
    ori $v0, $zero, 0x1
    lui $s1, %hi(D_800A16AC)
    addiu $s1, $s1, %lo(D_800A16AC)
    lui $at, %hi(D_800A16C1)
    sb $zero, %lo(D_800A16C1)($at)
    lui $at, %hi(D_800A16AD)
    sb $zero, %lo(D_800A16AD)($at)
    lui $at, %hi(D_800A16C0)
    sb $v0, %lo(D_800A16C0)($at)
    sb $v0, 0x0($s1)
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
    jal DiscReadWait
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $v0, 0x800B
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     addiu $s1, $s1, -0x10
    lui $a0, 0x1
    ori $a0, $a0, 0xF400
    lui $a1, 0x4
    lui $a2, 0x800B
    jal DiscReadPackedWait
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x280
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1E0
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
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(disc_drawn_picture)
    sw $v0, %lo(disc_drawn_picture)($at)
    jal PutDispEnv
     addu $a0, $a0, $s1
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    lui $s0, %hi(disc_draw_areas)
    addiu $s0, $s0, %lo(disc_draw_areas)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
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
.L800A0F64:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A0F64
     nop
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $s3, $zero, 0xFF
    lui $s6, %hi(disc_display_areas)
    addiu $s6, $s6, %lo(disc_display_areas)
    lui $s5, %hi(disc_draw_areas)
    addiu $s5, $s5, %lo(disc_draw_areas)
    ori $s4, $zero, 0x20
.L800A0F94:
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
     addu $a0, $a0, $s6
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s5
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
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
    xori $v0, $v0, 0x1
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    lui $a0, 0x800B
    addu $s0, $v1, $a0
    ori $v1, $zero, 0x240
    sh $v1, 0x1C($sp)
    ori $v1, $zero, 0x1
    addiu $v0, $v0, 0x20
    sh $s4, 0x1A($sp)
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1C0
    sh $s4, 0x18($sp)
    beq $v0, $zero, .L800A1120
     sh $v1, 0x1E($sp)
.L800A10F0:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1C0
    bne $v0, $zero, .L800A10F0
     addiu $s0, $s0, 0x900
.L800A1120:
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
    ori $v0, $zero, 0x240
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0x1A0
    sb $s3, 0x4($a1)
    sb $s3, 0x5($a1)
    sb $s3, 0x6($a1)
    sh $s4, 0x8($a1)
    sh $s4, 0xA($a1)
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
    lui $v0, %hi(disc_first_pad_pressed)
    lw $v0, %lo(disc_first_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x9F0
    bne $v0, $zero, .L800A1330
     addiu $v0, $s3, -0x4
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800A0F94
     nop
    lui $s1, %hi(disc_display_areas)
    addiu $s1, $s1, %lo(disc_display_areas)
    lui $s0, %hi(disc_draw_areas)
    addiu $s0, $s0, %lo(disc_draw_areas)
.L800A1220:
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
     addu $a0, $a0, $s1
    lui $v0, %hi(disc_drawn_picture)
    lw $v0, %lo(disc_drawn_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v1, %hi(disc_drawn_picture)
    lw $v1, %lo(disc_drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $at, %hi(shown_display_area)
    sw $v0, %lo(shown_display_area)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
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
    andi $a1, $a1, 0x9F0
    lui $at, %hi(disc_second_pad_pressed)
    sw $a0, %lo(disc_second_pad_pressed)($at)
    beq $a1, $zero, .L800A1220
     nop
.L800A1330:
    ori $v0, $zero, 0xC1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3C
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     ori $s3, $zero, 0x40
    lui $s5, %hi(disc_display_areas)
    addiu $s5, $s5, %lo(disc_display_areas)
    lui $s4, %hi(disc_draw_areas)
    addiu $s4, $s4, %lo(disc_draw_areas)
.L800A1368:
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
    bne $v0, $zero, .L800A1368
     nop
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
