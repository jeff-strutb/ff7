# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A0518 StillFiguresStep
# WHAT IT DOES: The task for figures that stand still, all at one place.
# HOW: Puts each shown figure at (40, 32), lets its cels and its fade go on and draws it.
# Entry: the task, which is not used. Exit: the packets.
.section .text.StillFiguresStep, "ax", @progbits
.globl StillFiguresStep
StillFiguresStep:
    addiu $sp, $sp, -0x120
    sw $s2, 0x118($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x114($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x11C($sp)
    sw $s0, 0x110($sp)
.L800A0534:
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A05CC
     addiu $s2, $s2, 0x1
    lui $s0, %hi(figures)
    addiu $s0, $s0, %lo(figures)
    addu $s0, $s1, $s0
    ori $v0, $zero, 0x28
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal FigurePlay
     addu $a0, $s0, $zero
    jal FigureFade
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    lui $a0, %hi(drawing_list)
    lw $a0, %lo(drawing_list)($a0)
    lui $a2, %hi(next_figure_packet)
    lw $a2, %lo(next_figure_packet)($a2)
    jal FigureDraw
     addu $a3, $s0, $zero
    lui $at, %hi(next_figure_packet)
    sw $v0, %lo(next_figure_packet)($at)
.L800A05CC:
    slti $v0, $s2, 0x20
    bne $v0, $zero, .L800A0534
     addiu $s1, $s1, 0x88
    lw $ra, 0x11C($sp)
    lw $s2, 0x118($sp)
    lw $s1, 0x114($sp)
    lw $s0, 0x110($sp)
    addiu $sp, $sp, 0x120
    jr $ra
     nop

# @routine ending 800A05F4 ScriptStartStillFigures
# WHAT IT DOES: Script order 11: takes all figures away and starts the task for figures that stand still.
# HOW: Clears the 32 figures one by one.
# Entry: nothing. Exit: 1, the script goes on.
.section .text.ScriptStartStillFigures, "ax", @progbits
.globl ScriptStartStillFigures
ScriptStartStillFigures:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A0604:
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x20
    bne $v0, $zero, .L800A0604
     addiu $v1, $v1, 0x88
    lui $a0, %hi(figures_task)
    addiu $a0, $a0, %lo(figures_task)
    ori $a1, $zero, 0x4
    lui $a3, %hi(StillFiguresStep)
    addiu $a3, $a3, %lo(StillFiguresStep)
    jal TaskAdd
     ori $a2, $zero, 0x80
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A06E4 ScriptShowFigure
# WHAT IT DOES: Script order 13: shows a figure that plays its cels over and over.
# HOW: It begins black, so that a fade can bring it up.
# Entry: in the script the figure and the entry of the file that was read. Exit: 1, the script goes on.
.section .text.ScriptShowFigure, "ax", @progbits
.globl ScriptShowFigure
ScriptShowFigure:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a0, 0x0($v1)
    addiu $v0, $v1, 0x4
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    ori $v0, $zero, 0x7
    lh $a1, 0x2($v1)
    sll $s0, $a0, 4
    addu $s0, $s0, $a0
    sll $s0, $s0, 3
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    jal FileFindEntry
     lui $a0, 0x800D
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A07E8 ScriptFadeFigure
# WHAT IT DOES: Script order 15: lets a figure fade to a brightness.
# HOW: Works out the step of each colour for one picture. The next order of the script runs in the same picture.
# Entry: in the script the figure, the time in pictures and the brightness. Exit: 1, the script goes on.
.section .text.ScriptFadeFigure, "ax", @progbits
.globl ScriptFadeFigure
ScriptFadeFigure:
    lui $a0, %hi(ending_script_next)
    lw $a0, %lo(ending_script_next)($a0)
    nop
    addiu $v0, $a0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a1, 0x0($a0)
    addiu $v0, $a0, 0x4
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v1, 0x2($a0)
    addiu $v0, $a0, 0x6
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a2, 0x4($a0)
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $v0
    lbu $t0, 0x0($at)
    nop
    subu $t0, $a2, $t0
    div $zero, $t0, $v1
    bne $v1, $zero, .L800A0858
     nop
    break 7
.L800A0858:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A0870
     lui $at, 0x8000
    bne $t0, $at, .L800A0870
     nop
    break 6
.L800A0870:
    mflo $t0
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $v0
    lbu $a3, 0x0($at)
    nop
    subu $a3, $a2, $a3
    div $zero, $a3, $v1
    bne $v1, $zero, .L800A089C
     nop
    break 7
.L800A089C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A08B4
     lui $at, 0x8000
    bne $a3, $at, .L800A08B4
     nop
    break 6
.L800A08B4:
    mflo $a3
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    subu $a1, $a2, $a1
    div $zero, $a1, $v1
    bne $v1, $zero, .L800A08E0
     nop
    break 7
.L800A08E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A08F8
     lui $at, 0x8000
    bne $a1, $at, .L800A08F8
     nop
    break 6
.L800A08F8:
    mflo $a1
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_800A57EE)
    addiu $at, $at, %lo(D_800A57EE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800A5804)
    addiu $at, $at, %lo(D_800A5804)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    lui $at, %hi(D_800A5805)
    addiu $at, $at, %lo(D_800A5805)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    lui $at, %hi(D_800A5806)
    addiu $at, $at, %lo(D_800A5806)
    addu $at, $at, $v0
    sb $a2, 0x0($at)
    ori $a0, $a0, 0x8
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_800A5800)
    addiu $at, $at, %lo(D_800A5800)
    addu $at, $at, $v0
    sb $t0, 0x0($at)
    lui $at, %hi(D_800A5801)
    addiu $at, $at, %lo(D_800A5801)
    addu $at, $at, $v0
    sb $a3, 0x0($at)
    lui $at, %hi(D_800A5802)
    addiu $at, $at, %lo(D_800A5802)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(order_goes_on)
    sw $v0, %lo(order_goes_on)($at)
    jr $ra
     nop

# @routine ending 800A09A4 RollingNamesStep
# WHAT IT DOES: The task for the names that roll up the screen.
# HOW: Covers the top and the bottom with a black bar each. Every shown figure goes up by one point; 16 points above the
#      screen it is taken away. In the Japanese release that is 200 points above it, and the figure is still drawn once.
# Entry: the task, which is not used. Exit: the packets.
.section .text.RollingNamesStep, "ax", @progbits
.globl RollingNamesStep
RollingNamesStep:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(figures)
    addiu $s1, $s1, %lo(figures)
    sw $s2, 0x18($sp)
    addiu $s2, $s1, 0x5E
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    lui $a1, %hi(drawn_picture)
    lw $a1, %lo(drawn_picture)($a1)
    lui $a0, %hi(drawing_list)
    lw $a0, %lo(drawing_list)($a0)
    lui $v0, %hi(top_bars)
    addiu $v0, $v0, %lo(top_bars)
    sw $ra, 0x24($sp)
    sw $s0, 0x10($sp)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(bottom_bars)
    addiu $v0, $v0, %lo(bottom_bars)
    lui $a1, %hi(drawn_picture)
    lw $a1, %lo(drawn_picture)($a1)
    lui $a0, %hi(drawing_list)
    lw $a0, %lo(drawing_list)($a0)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
.L800A0A1C:
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A0A90
     addiu $s4, $s4, 0x1
    lui $s0, %hi(figures)
    addiu $s0, $s0, %lo(figures)
    addu $s0, $s3, $s0
    lhu $v0, 0x0($s2)
    addu $a0, $s0, $zero
    addiu $v0, $v0, -0x1
    jal FigurePlay
     sh $v0, 0x5E($s0)
    jal FigureFade
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    lui $a0, %hi(drawing_list)
    lw $a0, %lo(drawing_list)($a0)
    lui $a2, %hi(next_figure_packet)
    lw $a2, %lo(next_figure_packet)($a2)
    jal FigureDraw
     addu $a3, $s0, $zero
    lh $v1, 0x0($s2)
    lui $at, %hi(next_figure_packet)
    sw $v0, %lo(next_figure_packet)($at)
    addiu $v0, $zero, -0xC8
    bne $v1, $v0, .L800A0A90
     nop
    sh $zero, 0x0($s1)
.L800A0A90:
    addiu $s1, $s1, 0x88
    addiu $s2, $s2, 0x88
    slti $v0, $s4, 0x20
    bne $v0, $zero, .L800A0A1C
     addiu $s3, $s3, 0x88
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine ending 800A0AC8 ScriptStartRollingNames
# WHAT IT DOES: Script order 17: takes all figures away and starts the task for rolling names.
# HOW: Also sets up the two black bars, for each of the two pictures.
# Entry: nothing. Exit: 1, the script goes on.
.section .text.ScriptStartRollingNames, "ax", @progbits
.globl ScriptStartRollingNames
ScriptStartRollingNames:
    addiu $sp, $sp, -0x20
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800A0AE4:
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x20
    bne $v0, $zero, .L800A0AE4
     addiu $v1, $v1, 0x88
    lui $a0, %hi(figures_task)
    addiu $a0, $a0, %lo(figures_task)
    ori $a1, $zero, 0x4
    lui $a3, %hi(RollingNamesStep)
    addiu $a3, $a3, %lo(RollingNamesStep)
    jal TaskAdd
     ori $a2, $zero, 0x80
    ori $s2, $zero, 0x140
    ori $s1, $zero, 0x28
    addu $s0, $zero, $zero
.L800A0BBC:
    lui $a0, %hi(top_bars)
    addiu $a0, $a0, %lo(top_bars)
    jal SetTile
     addu $a0, $s0, $a0
    lui $a0, %hi(bottom_bars)
    addiu $a0, $a0, %lo(bottom_bars)
    jal SetTile
     addu $a0, $s0, $a0
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_800A6904)
    addiu $at, $at, %lo(D_800A6904)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A6906)
    addiu $at, $at, %lo(D_800A6906)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A6908)
    addiu $at, $at, %lo(D_800A6908)
    addu $at, $at, $s0
    sh $s2, 0x0($at)
    lui $at, %hi(D_800A690A)
    addiu $at, $at, %lo(D_800A690A)
    addu $at, $at, $s0
    sh $s1, 0x0($at)
    lui $at, %hi(D_800A6924)
    addiu $at, $at, %lo(D_800A6924)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A6926)
    addiu $at, $at, %lo(D_800A6926)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800A6928)
    addiu $at, $at, %lo(D_800A6928)
    addu $at, $at, $s0
    sh $s2, 0x0($at)
    lui $at, %hi(D_800A692A)
    addiu $at, $at, %lo(D_800A692A)
    addu $at, $at, $s0
    sh $s1, 0x0($at)
    lui $at, %hi(D_800A6900)
    addiu $at, $at, %lo(D_800A6900)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A6901)
    addiu $at, $at, %lo(D_800A6901)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A6902)
    addiu $at, $at, %lo(D_800A6902)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A6920)
    addiu $at, $at, %lo(D_800A6920)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A6921)
    addiu $at, $at, %lo(D_800A6921)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A6922)
    addiu $at, $at, %lo(D_800A6922)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    addiu $s0, $s0, 0x10
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L800A0BBC
     ori $v0, $zero, 0x1
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A0CEC ScriptAddRollingName
# WHAT IT DOES: Script order 18: lets one more name roll in from below.
# HOW: Takes the first free figure. The name is one cel of a file and does not change.
# Entry: in the script the entry of the file that was read and the cel. Exit: 1, or 0 when no figure is free: then the
#      order is tried again in the next picture.
.section .text.ScriptAddRollingName, "ax", @progbits
.globl ScriptAddRollingName
ScriptAddRollingName:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x80
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    lui $a0, %hi(figures)
    addiu $a0, $a0, %lo(figures)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x18($sp)
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a1, 0x0($v0)
    addiu $v1, $v0, 0x4
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $v1, 0x2($v0)
.L800A0D38:
    lhu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A0DFC
     addiu $a2, $a2, 0x1
    ori $v0, $zero, 0x1
    sh $v0, 0x0($a0)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    jal FileFindEntry
     lui $a0, 0x800D
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    ori $v1, $zero, 0x20
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0xC8
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $s0
    sb $s1, 0x0($at)
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $s0
    sb $s1, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $s0
    sb $s1, 0x0($at)
    j .L800A0E10
     ori $v0, $zero, 0x1
.L800A0DFC:
    addiu $a0, $a0, 0x88
    slti $v0, $a2, 0x20
    bne $v0, $zero, .L800A0D38
     addiu $s0, $s0, 0x88
    addu $v0, $zero, $zero
.L800A0E10:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A0E28 MovingFiguresStep
# WHAT IT DOES: The task for figures that move.
# HOW: Moves each shown figure, lets its cels and its fade go on and draws it.
# Entry: the task, which is not used. Exit: the packets.
.section .text.MovingFiguresStep, "ax", @progbits
.globl MovingFiguresStep
MovingFiguresStep:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
.L800A0E44:
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A0EAC
     addiu $s2, $s2, 0x1
    lui $s0, %hi(figures)
    addiu $s0, $s0, %lo(figures)
    addu $s0, $s1, $s0
    jal FigureMove
     addu $a0, $s0, $zero
    jal FigurePlay
     addu $a0, $s0, $zero
    jal FigureFade
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    lui $a0, %hi(drawing_list)
    lw $a0, %lo(drawing_list)($a0)
    lui $a2, %hi(next_figure_packet)
    lw $a2, %lo(next_figure_packet)($a2)
    jal FigureDraw
     addu $a3, $s0, $zero
    lui $at, %hi(next_figure_packet)
    sw $v0, %lo(next_figure_packet)($at)
.L800A0EAC:
    slti $v0, $s2, 0x20
    bne $v0, $zero, .L800A0E44
     addiu $s1, $s1, 0x88
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A0ED4 ScriptStartMovingFigures
# WHAT IT DOES: Script order 20: takes all figures away and starts the task for figures that move.
# HOW: Clears the 32 figures one by one, with their exact places.
# Entry: nothing. Exit: 1, the script goes on.
.section .text.ScriptStartMovingFigures, "ax", @progbits
.globl ScriptStartMovingFigures
ScriptStartMovingFigures:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A0EE4:
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A5854)
    addiu $at, $at, %lo(D_800A5854)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A5858)
    addiu $at, $at, %lo(D_800A5858)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A585C)
    addiu $at, $at, %lo(D_800A585C)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x20
    bne $v0, $zero, .L800A0EE4
     addiu $v1, $v1, 0x88
    lui $a0, %hi(figures_task)
    addiu $a0, $a0, %lo(figures_task)
    ori $a1, $zero, 0x4
    lui $a3, %hi(MovingFiguresStep)
    addiu $a3, $a3, %lo(MovingFiguresStep)
    jal TaskAdd
     ori $a2, $zero, 0x80
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A0FF4 ScriptPlaceFigure
# WHAT IT DOES: Script order 21: puts a figure on the screen.
# HOW: The place is kept twice, in points and with 12 bits of fraction.
# Entry: in the script the figure, its flags, the entry of the file that was read, the cel, the place and the colour.
# Exit: 1, the script goes on.
.section .text.ScriptPlaceFigure, "ax", @progbits
.globl ScriptPlaceFigure
ScriptPlaceFigure:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a0, 0x0($v1)
    addiu $v0, $v1, 0x4
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lhu $a1, 0x2($v1)
    addiu $v0, $v1, 0x6
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    sll $s0, $a0, 4
    addu $s0, $s0, $a0
    sll $s0, $s0, 3
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $s0
    sh $a1, 0x0($at)
    lh $a1, 0x4($v1)
    addiu $v0, $v1, 0x8
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v0, 0x6($v1)
    lui $at, %hi(D_800A57F2)
    addiu $at, $at, %lo(D_800A57F2)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800A57F4)
    addiu $at, $at, %lo(D_800A57F4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal FileFindEntry
     lui $a0, 0x800D
    lui $a0, %hi(figures)
    addiu $a0, $a0, %lo(figures)
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addu $a0, $s0, $a0
    lui $at, %hi(D_800A57F8)
    addiu $at, $at, %lo(D_800A57F8)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a1, 0x0($v1)
    addiu $v0, $v1, 0x4
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    sw $a1, 0x68($a0)
    lui $at, %hi(D_800A5848)
    addiu $at, $at, %lo(D_800A5848)
    addu $at, $at, $s0
    sh $a1, 0x0($at)
    lh $a1, 0x2($v1)
    addiu $v0, $v1, 0x6
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    sw $a1, 0x6C($a0)
    lui $at, %hi(D_800A584A)
    addiu $at, $at, %lo(D_800A584A)
    addu $at, $at, $s0
    sh $a1, 0x0($at)
    lh $a1, 0x4($v1)
    addiu $v0, $v1, 0x8
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    sw $a1, 0x70($a0)
    lui $at, %hi(D_800A584C)
    addiu $at, $at, %lo(D_800A584C)
    addu $at, $at, $s0
    sh $a1, 0x0($at)
    lbu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_800A57FC)
    addiu $at, $at, %lo(D_800A57FC)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    nop
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_800A57FD)
    addiu $at, $at, %lo(D_800A57FD)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $a0, %hi(ending_script_next)
    lw $a0, %lo(ending_script_next)($a0)
    ori $v0, $zero, 0x1
    addiu $v1, $a0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lui $at, %hi(D_800A5854)
    addiu $at, $at, %lo(D_800A5854)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lbu $a1, 0x0($a0)
    lui $at, %hi(D_800A585C)
    addiu $at, $at, %lo(D_800A585C)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    sll $v1, $v1, 12
    lui $at, %hi(D_800A5854)
    addiu $at, $at, %lo(D_800A5854)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lui $at, %hi(D_800A5858)
    addiu $at, $at, %lo(D_800A5858)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    sll $a0, $a0, 12
    lui $at, %hi(D_800A585C)
    addiu $at, $at, %lo(D_800A585C)
    addu $at, $at, $s0
    sw $a0, 0x0($at)
    lui $at, %hi(D_800A57FE)
    addiu $at, $at, %lo(D_800A57FE)
    addu $at, $at, $s0
    sb $a1, 0x0($at)
    sll $v1, $v1, 12
    lui $at, %hi(D_800A5858)
    addiu $at, $at, %lo(D_800A5858)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A121C ScriptMoveFigure
# WHAT IT DOES: Script order 23: lets a figure move to a place.
# HOW: Only notes the target and the speed.
# Entry: in the script the figure, the place and the speed, 4096 for one point a picture. Exit: 1, the script goes on.
.section .text.ScriptMoveFigure, "ax", @progbits
.globl ScriptMoveFigure
ScriptMoveFigure:
    lui $a1, %hi(ending_script_next)
    lw $a1, %lo(ending_script_next)($a1)
    nop
    addiu $v0, $a1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v0, 0x0($a1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addiu $v1, $a1, 0x4
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    ori $v0, $v0, 0x10
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $v1, 0x2($a1)
    addiu $v0, $a1, 0x6
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $at, %hi(D_800A5864)
    addiu $at, $at, %lo(D_800A5864)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lh $v1, 0x4($a1)
    addiu $v0, $a1, 0x8
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $at, %hi(D_800A5868)
    addiu $at, $at, %lo(D_800A5868)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lh $v1, 0x6($a1)
    addiu $v0, $a1, 0xA
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $at, %hi(D_800A586C)
    addiu $at, $at, %lo(D_800A586C)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lhu $v0, 0x8($a1)
    nop
    lui $at, %hi(D_800A57F0)
    addiu $at, $at, %lo(D_800A57F0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    jr $ra
     ori $v0, $zero, 0x1
