# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A0000 EndingRun
# WHAT IT DOES: Runs the script of the opening or of the ending.
# HOW: Each picture is cleared, then the script goes on and the tasks draw. When the script ends all begins again. In
#      the opening a button ends it: the music fades and the picture gets dark in 64 steps. The ending never
#      comes back. While a movie with 24 bits a point is shown, the area to be cleared is wider.
# Entry: 0 the opening, 1 the ending. Exit: nothing.
.section .text.EndingRun, "ax", @progbits
.globl EndingRun
EndingRun:
    addiu $sp, $sp, -0x138
    sw $s0, 0x120($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x128($sp)
    ori $s2, $zero, 0x1E0
    sw $s1, 0x124($sp)
    lui $s1, %hi(drawing_lists)
    addiu $s1, $s1, %lo(drawing_lists)
    sw $ra, 0x134($sp)
    sw $s4, 0x130($sp)
    sw $s3, 0x12C($sp)
    ori $a0, $zero, 0x140
.L800A0030:
    ori $a1, $zero, 0xF0
    ori $a2, $zero, 0x200
    addu $a3, $zero, $zero
    sw $zero, 0x10($sp)
    jal ScreenSet
     sw $zero, 0x14($sp)
    beq $s0, $zero, .L800A0060
     ori $v0, $zero, 0x3C0
    sh $zero, 0x118($sp)
    sh $zero, 0x11A($sp)
    j .L800A006C
     sh $v0, 0x11C($sp)
.L800A0060:
    sh $zero, 0x118($sp)
    sh $zero, 0x11A($sp)
    sh $s2, 0x11C($sp)
.L800A006C:
    sh $s2, 0x11E($sp)
    addiu $a0, $sp, 0x118
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
.L800A0084:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A0084
     nop
    jal TasksClear
     nop
    lui $v0, 0x801F
    lui $at, %hi(picture_time)
    sw $zero, %lo(picture_time)($at)
    lui $at, %hi(next_figure_packet)
    sw $v0, %lo(next_figure_packet)($at)
    lui $a0, %hi(opening_script)
    addiu $a0, $a0, %lo(opening_script)
    beq $s0, $zero, .L800A00C8
     nop
    lui $a0, %hi(ending_script)
    addiu $a0, $a0, %lo(ending_script)
.L800A00C8:
    jal ScriptSet
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(script_runs)
    sw $v0, %lo(script_runs)($at)
.L800A00DC:
    jal VSync
     ori $a0, $zero, 0x1
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x1
    lui $a0, %hi(picture_time)
    lw $a0, %lo(picture_time)($a0)
    jal ScreenShowNext
     nop
    lui $at, %hi(drawn_picture)
    sw $v0, %lo(drawn_picture)($at)
    beq $v0, $zero, .L800A011C
     lui $v0, 0x801F
    lui $at, %hi(next_figure_packet)
    sw $v0, %lo(next_figure_packet)($at)
.L800A011C:
    lui $a0, %hi(shown_scene_area)
    lw $a0, %lo(shown_scene_area)($a0)
    lui $v1, %hi(shown_display)
    lw $v1, %lo(shown_display)($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x118($sp)
    lhu $v0, 0x2($a0)
    nop
    sh $v0, 0x11A($sp)
    lbu $v0, 0x11($v1)
    nop
    bne $v0, $zero, .L800A0160
     nop
    lhu $v0, 0x4($a0)
    j .L800A0180
     sh $v0, 0x11C($sp)
.L800A0160:
    lh $v0, 0x4($a0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x11C($sp)
.L800A0180:
    addiu $a0, $sp, 0x118
    addu $a1, $zero, $zero
    lui $v0, %hi(shown_scene_area)
    lw $v0, %lo(shown_scene_area)($v0)
    addu $a2, $zero, $zero
    lhu $v0, 0x6($v0)
    addu $a3, $zero, $zero
    jal ClearImage
     sh $v0, 0x11E($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x1
    jal DiscStep
     nop
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L800A01D0
     nop
    jal MoviePlay
     nop
.L800A01D0:
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 2
    jal ClearOTagR
     addu $a0, $a0, $s1
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $at, %hi(drawing_list)
    sw $v0, %lo(drawing_list)($at)
    jal ScriptStep
     nop
    jal TasksRun
     nop
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    nop
    sll $a0, $a0, 2
    jal DrawOTag
     addu $a0, $a0, $s1
    jal VSync
     ori $a0, $zero, 0x1
    bne $s0, $zero, .L800A0254
     nop
    lui $v0, %hi(first_pad_pressed)
    lw $v0, %lo(first_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x9F0
    bne $v0, $zero, .L800A0270
     ori $v0, $zero, 0xC1
.L800A0254:
    lui $v0, %hi(script_runs)
    lw $v0, %lo(script_runs)($v0)
    nop
    bne $v0, $zero, .L800A00DC
     ori $a0, $zero, 0x140
    j .L800A0030
     nop
.L800A0270:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3C
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s0, $zero, $zero
    lui $s3, %hi(drawing_lists)
    addiu $s3, $s3, %lo(drawing_lists)
    lui $s2, %hi(dark_lists)
    addiu $s2, $s2, %lo(dark_lists)
    lui $s1, %hi(dark_tiles)
    addiu $s1, $s1, %lo(dark_tiles)
    lui $s4, %hi(dark_modes)
    addiu $s4, $s4, %lo(dark_modes)
.L800A02B4:
    lui $a0, %hi(picture_time)
    lw $a0, %lo(picture_time)($a0)
    jal ScreenShowNext
     nop
    lui $a3, %hi(shown_scene_area)
    lw $a3, %lo(shown_scene_area)($a3)
    nop
    lhu $v1, 0x0($a3)
    addiu $a0, $sp, 0x118
    sh $v1, 0x118($sp)
    lhu $v1, 0x2($a3)
    addu $a1, $zero, $zero
    sh $v1, 0x11A($sp)
    lhu $v1, 0x4($a3)
    addu $a2, $zero, $zero
    lui $at, %hi(drawn_picture)
    sw $v0, %lo(drawn_picture)($at)
    sh $v1, 0x11C($sp)
    lhu $v1, 0x6($a3)
    addu $a3, $zero, $zero
    jal ClearImage
     sh $v1, 0x11E($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    jal DiscStep
     nop
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L800A0330
     nop
    jal MoviePlay
     nop
.L800A0330:
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 2
    jal ClearOTagR
     addu $a0, $a0, $s3
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lui $at, %hi(drawing_list)
    sw $v0, %lo(drawing_list)($at)
    jal TasksRun
     nop
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    nop
    sll $a0, $a0, 2
    jal DrawOTag
     addu $a0, $a0, $s3
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 2
    jal ClearOTagR
     addu $a0, $a0, $s2
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    nop
    sll $a0, $a0, 4
    jal SetTile
     addu $a0, $a0, $s1
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s1
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sb $s0, 0x4($v0)
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sb $s0, 0x5($v0)
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sb $s0, 0x6($v0)
    lui $a1, %hi(drawn_picture)
    lw $a1, %lo(drawn_picture)($a1)
    ori $v0, $zero, 0x140
    sll $a0, $a1, 2
    addu $a0, $a0, $s2
    sll $a1, $a1, 4
    addu $a1, $a1, $s1
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0xF0
    sh $zero, 0x8($a1)
    sh $zero, 0xA($a1)
    jal AddPrim
     sh $v0, 0xE($a1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v1, %hi(drawn_picture)
    lw $v1, %lo(drawn_picture)($v1)
    andi $a3, $v0, 0xFFFF
    sw $zero, 0x10($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal SetDrawMode
     addu $a0, $a0, $s4
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $s2
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal AddPrim
     addu $a1, $a1, $s4
    lui $a0, %hi(drawn_picture)
    lw $a0, %lo(drawn_picture)($a0)
    nop
    sll $a0, $a0, 2
    jal DrawOTag
     addu $a0, $a0, $s2
    addiu $v0, $s0, 0x4
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xFF
    bne $v0, $zero, .L800A02B4
     nop
    jal VSync
     ori $a0, $zero, 0x4
    jal ResetGraph
     ori $a0, $zero, 0x1
    lw $ra, 0x134($sp)
    lw $s4, 0x130($sp)
    lw $s3, 0x12C($sp)
    lw $s2, 0x128($sp)
    lw $s1, 0x124($sp)
    lw $s0, 0x120($sp)
    addiu $sp, $sp, 0x138
    jr $ra
     nop
