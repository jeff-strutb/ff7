# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D7D6C DebugWindowsInit
# WHAT IT DOES: Makes the windows of the makers ready: none is shown, and everything they are drawn with is prepared.
# HOW: Letters are sprites of 8 points without shading, the ground of a window is a half transparent tile, the frame
#      is made of lines. The eight colours of the letters are palettes one above the other.
# Entry: nothing. Exit: nothing.
.section .text.DebugWindowsInit, "ax", @progbits
.globl DebugWindowsInit
DebugWindowsInit:
    addiu $sp, $sp, -0x50
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x762
    sw $ra, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
.L800D7D8C:
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    addiu $v0, $v0, -0x17A
    bgez $v0, .L800D7D8C
     addu $s0, $zero, $zero
    ori $a2, $zero, 0x3
    ori $a1, $zero, 0x74
    lui $v0, %hi(debug_letters)
    addiu $v0, $v0, %lo(debug_letters)
    addiu $a0, $v0, 0x1580
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    lui $at, %hi(debug_set)
    sh $zero, %lo(debug_set)($at)
    lui $at, %hi(debug_window_in_front)
    sb $zero, %lo(debug_window_in_front)($at)
    lui $at, %hi(debug_ground_mode)
    sh $zero, %lo(debug_ground_mode)($at)
.L800D7DE4:
    sb $a2, 0x3($v1)
    sb $a1, 0x7($v1)
    sb $a2, 0x3($a0)
    sb $a1, 0x7($a0)
    lbu $v0, 0x7($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x1
    sb $v0, 0x7($v1)
    lbu $v0, 0x7($a0)
    addiu $v1, $v1, 0x10
    ori $v0, $v0, 0x1
    sb $v0, 0x7($a0)
    slti $v0, $s0, 0x158
    bne $v0, $zero, .L800D7DE4
     addiu $a0, $a0, 0x10
    addu $s0, $zero, $zero
    ori $a0, $zero, 0x1E7
    lui $v1, %hi(debug_letter_palettes)
    addiu $v1, $v1, %lo(debug_letter_palettes)
.L800D7E30:
    subu $v0, $a0, $s0
    sll $v0, $v0, 6
    ori $v0, $v0, 0x10
    sh $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L800D7E30
     addiu $v1, $v1, 0x2
    addu $s0, $zero, $zero
    ori $a2, $zero, 0x3
    ori $a1, $zero, 0x60
    lui $v0, %hi(debug_grounds)
    addiu $v0, $v0, %lo(debug_grounds)
    addiu $a0, $v0, 0xC0
    addu $v1, $v0, $zero
.L800D7E6C:
    sb $a2, 0x3($v1)
    sb $a1, 0x7($v1)
    sb $a2, 0x3($a0)
    sb $a1, 0x7($a0)
    lbu $v0, 0x7($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x7($v1)
    lbu $v0, 0x7($a0)
    addiu $v1, $v1, 0x10
    ori $v0, $v0, 0x2
    sb $v0, 0x7($a0)
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L800D7E6C
     addiu $a0, $a0, 0x10
    addu $s0, $zero, $zero
    ori $a3, $zero, 0x5
    ori $a2, $zero, 0x48
    lui $a1, 0x5555
    ori $a1, $a1, 0x5555
    lui $v0, %hi(debug_lines)
    addiu $v0, $v0, %lo(debug_lines)
    addiu $a0, $v0, 0x240
    addu $v1, $v0, $zero
.L800D7ECC:
    sb $a3, 0x3($v1)
    sb $a2, 0x7($v1)
    sw $a1, 0x14($v1)
    sb $a3, 0x3($a0)
    sb $a2, 0x7($a0)
    sw $a1, 0x14($a0)
    addiu $a0, $a0, 0x18
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x18
    bne $v0, $zero, .L800D7ECC
     addiu $v1, $v1, 0x18
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800D7F20
     addu $s0, $zero, $zero
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800D7F24
     ori $a3, $zero, 0x1F
.L800D7F20:
    ori $a3, $zero, 0x2F
.L800D7F24:
    andi $s3, $a3, 0xFFFF
    lui $v0, %hi(debug_modes)
    addiu $v0, $v0, %lo(debug_modes)
    addiu $s2, $v0, 0x48
    addu $s1, $v0, $zero
.L800D7F38:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addiu $s2, $s2, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800D7F38
     addiu $s1, $s1, 0xC
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine field 800D7F9C DebugWindowsLayout
# WHAT IT DOES: Lays out the windows of the monitor and switches it off.
# HOW: Window 5 is a menu with the author and the name of the field's script, window 4 shows the entity that runs,
#      window 3 its opcode. Window 1 is a tall one with the title for an entity.
#      Each is hidden with its text until it is opened again.
# Entry: nothing. Exit: nothing.
.section .text.DebugWindowsLayout, "ax", @progbits
.globl DebugWindowsLayout
DebugWindowsLayout:
    addiu $sp, $sp, -0x28
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x6C
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x6C
    sw $s1, 0x1C($sp)
    ori $s1, $zero, 0x52
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    jal DebugWindowOpen
     sw $s1, 0x10($sp)
    lui $s0, %hi(script_trace_line)
    addiu $s0, $s0, %lo(script_trace_line)
    lui $a1, %hi(D_800A12A8)
    addiu $a1, $a1, %lo(D_800A12A8)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    addu $a0, $s0, $zero
    jal TextAppend
     addiu $a1, $a1, 0x10
    ori $a0, $zero, 0x5
    jal DebugWindowPrint
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A12B0)
    addiu $a1, $a1, %lo(D_800A12B0)
    jal TextCopyLine
     addu $a0, $s0, $zero
    lui $a1, %hi(fieldScript)
    lw $a1, %lo(fieldScript)($a1)
    addu $a0, $s0, $zero
    jal TextAppend
     addiu $a1, $a1, 0x18
    ori $a0, $zero, 0x5
    jal DebugWindowPrint
     addu $a1, $s0, $zero
    lui $a1, %hi(D_800A12B8)
    addiu $a1, $a1, %lo(D_800A12B8)
    jal DebugWindowPrint
     ori $a0, $zero, 0x5
    lui $a1, %hi(D_800A12C0)
    addiu $a1, $a1, %lo(D_800A12C0)
    jal DebugWindowPrint
     ori $a0, $zero, 0x5
    lui $a1, %hi(D_800A12C8)
    addiu $a1, $a1, %lo(D_800A12C8)
    jal DebugWindowPrint
     ori $a0, $zero, 0x5
    ori $a0, $zero, 0x5
    lui $a2, %hi(D_800A12D0)
    addiu $a2, $a2, %lo(D_800A12D0)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x5
    ori $a0, $zero, 0x5
    lui $a2, %hi(D_800A12DC)
    addiu $a2, $a2, %lo(D_800A12DC)
    jal DebugWindowSetLine
     ori $a1, $zero, 0x6
    jal DebugWindowHide
     ori $a0, $zero, 0x5
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x6C
    ori $a2, $zero, 0x52
    ori $a3, $zero, 0x6C
    jal DebugWindowOpen
     sw $s1, 0x10($sp)
    ori $a0, $zero, 0x4
    lui $s0, %hi(actor_title)
    addiu $s0, $s0, %lo(actor_title)
    jal DebugWindowPrint
     addu $a1, $s0, $zero
    jal DebugWindowHide
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6C
    ori $a2, $zero, 0xA4
    ori $a3, $zero, 0x6C
    ori $v0, $zero, 0x5C
    jal DebugWindowOpen
     sw $v0, 0x10($sp)
    lui $a1, %hi(word_title)
    addiu $a1, $a1, %lo(word_title)
    jal DebugWindowPrint
     ori $a0, $zero, 0x3
    jal DebugWindowHide
     ori $a0, $zero, 0x3
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x6C
    ori $v0, $zero, 0xCA
    jal DebugWindowOpen
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x1
    jal DebugWindowPrint
     addu $a1, $s0, $zero
    jal DebugWindowHide
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x5
    ori $v0, $zero, 0x3
    lui $at, %hi(script_run_mode)
    sb $v0, %lo(script_run_mode)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(debug_windows_set_to_4)
    sb $v0, %lo(debug_windows_set_to_4)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(debug_windows_set_to_8)
    sb $v0, %lo(debug_windows_set_to_8)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(script_trace_choice)
    sb $zero, %lo(script_trace_choice)($at)
    lui $at, %hi(script_trace)
    sb $zero, %lo(script_trace)($at)
    lui $at, %hi(script_step_wanted)
    sb $zero, %lo(script_step_wanted)($at)
    lui $at, %hi(debug_window_in_front)
    sb $v0, %lo(debug_window_in_front)($at)
    jal DebugWindowChooseLine
     ori $a1, $zero, 0x4
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800D8194 DebugWindowOpenFree
# WHAT IT DOES: Opens the first window that is not shown, or number 0 when all are. Nothing is known to call it.
# HOW: Sets its place and size and empties it.
# Entry: its corner, its width and height. Exit: the window.
.section .text.DebugWindowOpenFree, "ax", @progbits
.globl DebugWindowOpenFree
DebugWindowOpenFree:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t1, $a1, $zero
    addu $t2, $a2, $zero
    addu $a1, $a3, $zero
    addu $a0, $zero, $zero
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $a0, 16
.L800D81C0:
    sra $s0, $v0, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800D8228
     addiu $v0, $a0, 0x1
    sw $a3, 0x10($sp)
    addu $a0, $s0, $zero
    sll $a1, $t0, 16
    sra $a1, $a1, 16
    sll $a2, $t1, 16
    sra $a2, $a2, 16
    sll $a3, $t2, 16
    jal DebugWindowPlace
     sra $a3, $a3, 16
    jal DebugWindowClear
     addu $a0, $s0, $zero
    j .L800D8278
     addu $v0, $s0, $zero
.L800D8228:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800D81C0
     sll $v0, $a0, 16
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    addu $a0, $zero, $zero
    sll $a1, $t0, 16
    sra $a1, $a1, 16
    sll $a2, $t1, 16
    sra $a2, $a2, 16
    sll $a3, $t2, 16
    jal DebugWindowPlace
     sra $a3, $a3, 16
    jal DebugWindowClear
     addu $a0, $zero, $zero
    addu $v0, $zero, $zero
.L800D8278:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D828C DebugWindowOpen
# WHAT IT DOES: Opens a window at a place.
# HOW: One that was hidden with its text is shown with it, any other is emptied.
# Entry: the window, its corner, its width and height. Exit: nothing.
.section .text.DebugWindowOpen, "ax", @progbits
.globl DebugWindowOpen
DebugWindowOpen:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 16
    sw $s0, 0x18($sp)
    sra $s0, $a0, 16
    addu $a0, $s0, $zero
    sll $a1, $a1, 16
    sll $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a1, $a1, 16
    sra $a2, $a2, 16
    lh $v0, 0x30($sp)
    sra $a3, $a3, 16
    sw $ra, 0x1C($sp)
    jal DebugWindowPlace
     sw $v0, 0x10($sp)
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $a0, $v0, 1
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D8308
     ori $v0, $zero, 0x1
    jal DebugWindowClear
     addu $a0, $s0, $zero
    j .L800D8320
     nop
.L800D8308:
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
.L800D8320:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D8334 DebugWindowPlace
# WHAT IT DOES: Sets the place and size of a window.
# HOW: Stores them and has the windows drawn again.
# Entry: the window, its corner, its width and height. Exit: nothing.
.section .text.DebugWindowPlace, "ax", @progbits
.globl DebugWindowPlace
DebugWindowPlace:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $v1
    sh $a1, 0x0($at)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    lhu $a0, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine field 800D83A8 DebugWindowMove
# WHAT IT DOES: Moves a window by a distance. Nothing is known to call it.
# HOW: Adds it to the corner and has the windows drawn again.
# Entry: the window, the way across, the way down. Exit: nothing.
.section .text.DebugWindowMove, "ax", @progbits
.globl DebugWindowMove
DebugWindowMove:
    ori $v0, $zero, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a2
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine field 800D8420 DebugWindowResize
# WHAT IT DOES: Makes a window larger or smaller. Nothing is known to call it.
# HOW: Adds to its size and has the windows drawn again.
# Entry: the window, what is added to the width, to the height. Exit: nothing.
.section .text.DebugWindowResize, "ax", @progbits
.globl DebugWindowResize
DebugWindowResize:
    ori $v0, $zero, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a2
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    jr $ra
     nop

# @routine field 800D8498 DebugWindowIsShown
# WHAT IT DOES: Says whether a window is shown. Nothing is known to call it.
# HOW: Its state is 0 then.
# Entry: the window. Exit: 1 or 0.
.section .text.DebugWindowIsShown, "ax", @progbits
.globl DebugWindowIsShown
DebugWindowIsShown:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine field 800D84CC DebugWindowClear
# WHAT IT DOES: Empties a window and shows it.
# HOW: Every line becomes an empty text in the first colour. The ground is dark blue, no line is chosen, and the next
#      text goes to the first line.
# Entry: the window. Exit: nothing.
.section .text.DebugWindowClear, "ax", @progbits
.globl DebugWindowClear
DebugWindowClear:
    addu $a2, $a0, $zero
    addu $a1, $zero, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $v0, %hi(D_800E08A8)
    addiu $v0, $v0, %lo(D_800E08A8)
    addu $a0, $v1, $v0
.L800D84FC:
    lui $at, %hi(D_800E0758)
    addiu $at, $at, %lo(D_800E0758)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    sb $zero, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x18
    bne $v0, $zero, .L800D84FC
     addiu $v1, $v1, 0xE
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    ori $v1, $zero, 0x7
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v1, $zero, 0xF
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v1, $zero, 0x1F
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    jr $ra
     nop

# @routine field 800D85C0 DebugWindowsSwap
# WHAT IT DOES: Changes to the other set of what the windows are drawn with.
# HOW: Nothing of that set is used yet, so the four counts are cleared.
# Entry: nothing. Exit: nothing.
.section .text.DebugWindowsSwap, "ax", @progbits
.globl DebugWindowsSwap
DebugWindowsSwap:
    lui $v0, %hi(debug_set)
    lhu $v0, %lo(debug_set)($v0)
    lui $at, %hi(debug_letter_count)
    sh $zero, %lo(debug_letter_count)($at)
    lui $at, %hi(debug_ground_count)
    sh $zero, %lo(debug_ground_count)($at)
    lui $at, %hi(debug_line_count)
    sh $zero, %lo(debug_line_count)($at)
    lui $at, %hi(debug_mode_count)
    sh $zero, %lo(debug_mode_count)($at)
    xori $v0, $v0, 0x1
    lui $at, %hi(debug_set)
    sh $v0, %lo(debug_set)($at)
    jr $ra
     nop

# @routine field 800D85FC DebugWindowsDraw
# WHAT IT DOES: Draws the windows of the makers. Nothing is known to call it.
# HOW: They are built again only when something has changed. Each window has a place in a small ordering table of its
#      own, a later one over an earlier one, and the whole table goes into the caller's.
# Entry: the place in an ordering table. Exit: nothing.
.section .text.DebugWindowsDraw, "ax", @progbits
.globl DebugWindowsDraw
DebugWindowsDraw:
    lui $v0, %hi(debug_windows_changed)
    lbu $v0, %lo(debug_windows_changed)($v0)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L800D8694
     sw $s0, 0x10($sp)
    jal DebugWindowsSwap
     addu $s0, $zero, $zero
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    addu $s1, $zero, $zero
    ori $a1, $zero, 0x7
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(debug_tables)
    addiu $v0, $v0, %lo(debug_tables)
    jal ClearOTag
     addu $a0, $a0, $v0
.L800D8654:
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D867C
     addiu $s1, $s1, 0x17A
    sll $a0, $s0, 16
    jal DebugWindowBuild
     sra $a0, $a0, 16
.L800D867C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800D8654
     nop
    lui $at, %hi(debug_windows_changed)
    sb $zero, %lo(debug_windows_changed)($at)
.L800D8694:
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $a1, %hi(D_800E41E0)
    addiu $a1, $a1, %lo(D_800E41E0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $t0, 0xFF00
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a2, $a0, $a1
    addiu $a1, $a1, -0x18
    addu $a0, $a0, $a1
    lw $v1, 0x0($a2)
    lw $v0, 0x0($s2)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($s2)
    and $a0, $a0, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x0($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D8710 DebugWindowBuild
# WHAT IT DOES: Builds everything one window is drawn with.
# HOW: First the letters of all lines that fit, 10 points apart. Then the bar of the chosen line, a lit edge and a
#      tile; without one, a dark line below the line that was written last. Then the frame, two lines dark and two
#      light, and the ground. The window debug_window_in_front has a stronger frame and a brighter ground. The ground has a mode:
#      1 half transparent, 2 full, others none. A new drawing mode for the letters comes last, so it is drawn first.
# Entry: the window. Exit: nothing.
.section .text.DebugWindowBuild, "ax", @progbits
.globl DebugWindowBuild
DebugWindowBuild:
    lui $v0, %hi(debug_line_count)
    lh $v0, %lo(debug_line_count)($v0)
    addiu $sp, $sp, -0x88
    sw $s5, 0x7C($sp)
    addu $s5, $a0, $zero
    sw $ra, 0x80($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    slti $v0, $v0, 0x18
    beq $v0, $zero, .L800D9BDC
     sw $s0, 0x68($sp)
    sll $a1, $a0, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 6
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    addu $s1, $zero, $zero
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $s0, $a0, $zero
    addiu $v0, $v1, 0x2
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $a2, $v0, 16
    lui $v0, %hi(D_800E0758)
    addiu $v0, $v0, %lo(D_800E0758)
    addu $s3, $s0, $v0
    sll $v1, $v1, 16
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x8
    slt $v1, $a2, $v1
    beq $v1, $zero, .L800D8840
     addu $s4, $a1, $zero
    sll $a1, $s1, 16
.L800D87C4:
    addiu $s1, $s1, 0x1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    sra $a1, $a1, 16
    sw $a2, 0x10($sp)
    sll $a2, $a1, 3
    subu $a2, $a2, $a1
    sll $a2, $a2, 1
    addu $a0, $s4, $zero
    addu $a2, $s3, $a2
    jal DebugWindowLetters
     addiu $a3, $a3, 0x2
    addiu $v1, $s2, 0xA
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    sra $a2, $v1, 16
    addu $v0, $v0, $a0
    addiu $v0, $v0, -0x8
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800D87C4
     sll $a1, $s1, 16
.L800D8840:
    sll $v0, $s5, 16
    sra $t5, $v0, 16
    sll $v1, $t5, 1
    addu $v1, $v1, $t5
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $t7, $v0, 1
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800D8F2C
     lui $t3, 0xFF
    lui $t2, %hi(debug_lines)
    addiu $t2, $t2, %lo(debug_lines)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $v1, %hi(debug_line_count)
    lh $v1, %lo(debug_line_count)($v1)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    addu $a0, $a0, $t2
    addiu $v0, $v0, 0x2
    sh $v0, 0x8($a0)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    ori $t3, $t3, 0xFFFF
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, 0xA($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    lui $t6, %hi(debug_tables)
    addiu $t6, $t6, %lo(debug_tables)
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, 0xE($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    sll $t5, $t5, 2
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    lui $t4, 0xFF00
    ori $v0, $v0, 0x3F
    sb $v0, 0x4($a0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t2
    srl $v0, $v0, 1
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t2
    sb $v0, 0x6($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $t0, %hi(debug_line_count)
    lh $t0, %lo(debug_line_count)($t0)
    sll $a1, $v0, 3
    addu $a2, $a1, $v0
    sll $a2, $a2, 6
    sll $a0, $t0, 1
    addu $a0, $a0, $t0
    sll $a0, $a0, 3
    addu $a3, $a2, $a0
    addu $a3, $a3, $t2
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $t5
    addu $a1, $a1, $t6
    addu $a0, $a0, $t2
    addu $a0, $a2, $a0
    and $a0, $a0, $t3
    addiu $t0, $t0, 0x1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($a1)
    and $v1, $v1, $t4
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sll $v1, $t0, 16
    lw $v0, 0x0($a1)
    sra $v1, $v1, 16
    and $v0, $v0, $t4
    or $v0, $v0, $a0
    sw $v0, 0x0($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a2, $a2, $v0
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    addu $a2, $a2, $t2
    addiu $v0, $v0, 0x2
    sh $v0, 0x8($a2)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, 0xA($a2)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0xC($a2)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    sh $v0, 0xE($a2)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    addu $v1, $v1, $v0
    sh $v1, 0x10($a2)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v1, 0x0($at)
    lui $at, %hi(debug_line_count)
    sh $t0, %lo(debug_line_count)($at)
    addiu $v1, $v1, -0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v1, 0x0($at)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    sh $v1, 0x12($a2)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    ori $v0, $v0, 0x7F
    sb $v0, 0x4($a2)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t2
    ori $v0, $v0, 0x3F
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t2
    sll $v0, $v0, 1
    ori $v0, $v0, 0x3F
    sb $v0, 0x6($v1)
    lui $t0, %hi(debug_set)
    lh $t0, %lo(debug_set)($t0)
    lui $t1, %hi(debug_line_count)
    lh $t1, %lo(debug_line_count)($t1)
    sll $a0, $t0, 3
    addu $a2, $a0, $t0
    sll $a2, $a2, 6
    sll $a1, $t1, 1
    addu $a1, $a1, $t1
    sll $a1, $a1, 3
    addu $a3, $a2, $a1
    addu $a3, $a3, $t2
    subu $a0, $a0, $t0
    sll $a0, $a0, 2
    addu $a0, $a0, $t5
    addu $a0, $a0, $t6
    addu $a1, $a1, $t2
    addu $a2, $a2, $a1
    and $a2, $a2, $t3
    lw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    lui $t2, %hi(debug_grounds)
    addiu $t2, $t2, %lo(debug_grounds)
    and $v0, $v0, $t4
    or $v0, $v0, $a2
    sw $v0, 0x0($a0)
    sll $a0, $t0, 1
    addu $a0, $a0, $t0
    lui $v0, %hi(debug_ground_count)
    lh $v0, %lo(debug_ground_count)($v0)
    sll $a0, $a0, 6
    sll $v0, $v0, 4
    addu $a0, $a0, $v0
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    addu $a0, $a0, $t2
    addiu $v0, $v0, 0x2
    sh $v0, 0x8($a0)
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $t7
    lh $v1, 0x0($at)
    addiu $t1, $t1, 0x1
    lui $at, %hi(debug_line_count)
    sh $t1, %lo(debug_line_count)($at)
    addiu $v1, $v1, -0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $t7
    lhu $v1, 0x0($at)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    sh $v1, 0xA($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $t7
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0xA
    sh $v1, 0xE($a0)
    addiu $v0, $v0, -0x4
    sh $v0, 0xC($a0)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $t7
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    ori $v0, $v0, 0x7F
    sb $v0, 0x4($a0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $t7
    lbu $v1, 0x0($at)
    addu $v0, $v0, $t2
    srl $v1, $v1, 1
    sb $v1, 0x5($v0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $t7
    lbu $v1, 0x0($at)
    addu $v0, $v0, $t2
    ori $v1, $v1, 0x3F
    sb $v1, 0x6($v0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $t0, %hi(debug_ground_count)
    lh $t0, %lo(debug_ground_count)($t0)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 6
    sll $a3, $t0, 4
    addu $a2, $a1, $a3
    addu $a2, $a2, $t2
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $t5
    addu $a0, $a0, $t6
    addiu $t0, $t0, 0x1
    addu $a3, $a3, $t2
    addu $a1, $a1, $a3
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $a1, $a1, $t3
    lui $at, %hi(debug_ground_count)
    sh $t0, %lo(debug_ground_count)($at)
    and $v0, $v0, $t4
    or $v0, $v0, $a1
    j .L800D91F0
     sw $v0, 0x0($a0)
.L800D8F2C:
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $t7
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800D8F50
     addu $v1, $v0, $zero
    j .L800D8F84
     addiu $s1, $v1, -0x1
.L800D8F50:
    lui $v0, 0x6666
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $t7
    lh $v1, 0x0($at)
    ori $v0, $v0, 0x6667
    addiu $v1, $v1, 0x2
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $s1, $v0, -0x1
.L800D8F84:
    lui $t3, %hi(debug_lines)
    addiu $t3, $t3, %lo(debug_lines)
    sll $t0, $s5, 16
    sra $t0, $t0, 16
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $v1, %hi(debug_line_count)
    lh $v1, %lo(debug_line_count)($v1)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $a2, $v0, 6
    subu $a2, $a2, $v0
    sll $a2, $a2, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $a0, $a0, $t3
    addiu $v0, $v0, 0x2
    sh $v0, 0x8($a0)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    sll $a1, $a1, 1
    addu $v0, $v0, $a1
    addiu $v0, $v0, 0xA
    sh $v0, 0xA($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $t2, 0xFF
    addu $v0, $v0, $a1
    addiu $v0, $v0, 0xA
    sh $v0, 0xE($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $v0, $v0, -0x2
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    ori $t2, $t2, 0xFFFF
    addu $v0, $v0, $a1
    sh $v0, 0x12($a0)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    lui $a3, %hi(debug_tables)
    addiu $a3, $a3, %lo(debug_tables)
    srl $v0, $v0, 1
    ori $v0, $v0, 0x3F
    sb $v0, 0x4($a0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t3
    sll $v0, $v0, 2
    ori $v0, $v0, 0x7F
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t3
    ori $v0, $v0, 0x3F
    sb $v0, 0x6($v1)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    lui $t1, %hi(debug_line_count)
    lh $t1, %lo(debug_line_count)($t1)
    sll $v0, $v1, 3
    addu $a1, $v0, $v1
    sll $a1, $a1, 6
    sll $a0, $t1, 1
    addu $a0, $a0, $t1
    sll $a0, $a0, 3
    addu $a2, $a1, $a0
    addu $a2, $a2, $t3
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    sll $t0, $t0, 2
    addu $t0, $t0, $a3
    lui $a3, 0xFF00
    addiu $t1, $t1, 0x1
    addu $a0, $a0, $t3
    addu $a1, $a1, $a0
    lw $v1, 0x0($a2)
    lw $v0, 0x0($t0)
    and $v1, $v1, $a3
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($t0)
    and $a1, $a1, $t2
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x0($t0)
    lui $at, %hi(debug_line_count)
    sh $t1, %lo(debug_line_count)($at)
.L800D91F0:
    lui $a3, %hi(debug_lines)
    addiu $a3, $a3, %lo(debug_lines)
    sll $a1, $s5, 16
    sra $a1, $a1, 16
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $v1, %hi(debug_line_count)
    lh $v1, %lo(debug_line_count)($v1)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $a2, $v0, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $a0, $a0, $a3
    sh $v0, 0x8($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xE($a0)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $v1, %hi(debug_window_in_front)
    lbu $v1, %lo(debug_window_in_front)($v1)
    nop
    bne $a1, $v1, .L800D93D8
     sh $v0, 0x12($a0)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    srl $v0, $v0, 1
    sb $v0, 0x4($a0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    srl $v0, $v0, 1
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    j .L800D9474
     srl $v0, $v0, 1
.L800D93D8:
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x4($a0)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
.L800D9474:
    sb $v0, 0x6($v1)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, %hi(debug_lines)
    addiu $t4, $t4, %lo(debug_lines)
    sll $t1, $s5, 16
    sra $t1, $t1, 16
    lui $v1, %hi(debug_tables)
    addiu $v1, $v1, %lo(debug_tables)
    lui $t0, 0xFF00
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $t3, %hi(debug_line_count)
    lh $t3, %lo(debug_line_count)($t3)
    sll $a1, $v0, 3
    addu $a3, $a1, $v0
    sll $a3, $a3, 6
    sll $a0, $t3, 1
    addu $a0, $a0, $t3
    sll $a0, $a0, 3
    addu $a2, $a3, $a0
    addu $a2, $a2, $t4
    subu $a1, $a1, $v0
    addu $a1, $t1, $a1
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    addu $a0, $a0, $t4
    addu $a0, $a3, $a0
    and $a0, $a0, $t2
    addiu $t3, $t3, 0x1
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    sll $v1, $t3, 16
    lw $v0, 0x0($a1)
    sra $v1, $v1, 16
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x0($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a3, $a3, $v0
    sll $v1, $t1, 1
    addu $v1, $v1, $t1
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $a1, $v0, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addu $a3, $a3, $t4
    sh $v0, 0x8($a3)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a3)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($a3)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($a3)
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a3)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $v1, %hi(debug_window_in_front)
    lbu $v1, %lo(debug_window_in_front)($v1)
    lui $at, %hi(debug_line_count)
    sh $t3, %lo(debug_line_count)($at)
    bne $t1, $v1, .L800D96C0
     sh $v0, 0x12($a3)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    ori $v0, $v0, 0x7F
    sb $v0, 0x4($a3)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t4
    sll $v0, $v0, 2
    ori $v0, $v0, 0x7F
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t4
    sll $v0, $v0, 2
    j .L800D9774
     ori $v0, $v0, 0x7F
.L800D96C0:
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    ori $v0, $v0, 0x3F
    sb $v0, 0x4($a3)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t4
    sll $v0, $v0, 1
    ori $v0, $v0, 0x3F
    sb $v0, 0x5($v1)
    lui $v0, %hi(debug_set)
    lh $v0, %lo(debug_set)($v0)
    lui $a0, %hi(debug_line_count)
    lh $a0, %lo(debug_line_count)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t4
    sll $v0, $v0, 1
    ori $v0, $v0, 0x3F
.L800D9774:
    sb $v0, 0x6($v1)
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t5, %hi(debug_lines)
    addiu $t5, $t5, %lo(debug_lines)
    sll $t2, $s5, 16
    sra $t2, $t2, 16
    lui $v0, %hi(debug_tables)
    addiu $v0, $v0, %lo(debug_tables)
    lui $t0, 0xFF00
    lui $t1, %hi(debug_set)
    lh $t1, %lo(debug_set)($t1)
    lui $t4, %hi(debug_line_count)
    lh $t4, %lo(debug_line_count)($t4)
    sll $a0, $t1, 3
    addu $a2, $a0, $t1
    sll $a2, $a2, 6
    sll $a1, $t4, 1
    addu $a1, $a1, $t4
    sll $a1, $a1, 3
    addu $a3, $a2, $a1
    addu $a3, $a3, $t5
    subu $a0, $a0, $t1
    addu $a0, $t2, $a0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    addu $a1, $a1, $t5
    addu $a2, $a2, $a1
    and $a2, $a2, $t3
    lw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sll $v1, $t2, 1
    lw $v0, 0x0($a0)
    addu $v1, $v1, $t2
    and $v0, $v0, $t0
    or $v0, $v0, $a2
    lui $a2, %hi(debug_grounds)
    addiu $a2, $a2, %lo(debug_grounds)
    sw $v0, 0x0($a0)
    sll $a0, $t1, 1
    addu $a0, $a0, $t1
    lui $v0, %hi(debug_ground_count)
    lh $v0, %lo(debug_ground_count)($v0)
    sll $a0, $a0, 6
    sll $v0, $v0, 4
    addu $a0, $a0, $v0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $a1, $v0, 1
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $v1, %hi(debug_window_in_front)
    lbu $v1, %lo(debug_window_in_front)($v1)
    addu $a0, $a0, $a2
    sh $v0, 0x8($a0)
    lui $at, %hi(D_800E074A)
    addiu $at, $at, %lo(D_800E074A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($a0)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($a0)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addiu $t4, $t4, 0x1
    lui $at, %hi(debug_line_count)
    sh $t4, %lo(debug_line_count)($at)
    bne $t2, $v1, .L800D9960
     sh $v0, 0xE($a0)
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    sb $v0, 0x4($a0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sll $v1, $v1, 1
    sb $v1, 0x5($v0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    j .L800D99F4
     sll $v1, $v1, 1
.L800D9960:
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x4($a0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x5($v0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
.L800D99F4:
    sb $v1, 0x6($v0)
    lui $v1, %hi(debug_ground_mode)
    lh $v1, %lo(debug_ground_mode)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D9A64
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800D9B38
     ori $v0, $zero, 0x1
    bne $v1, $v0, .L800D9B3C
     lui $t2, 0xFF
    lui $t3, %hi(debug_grounds)
    addiu $t3, $t3, %lo(debug_grounds)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    ori $t2, $t2, 0xFFFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    addu $v0, $v0, $t3
    lbu $v1, 0x7($v0)
    lui $t1, %hi(debug_tables)
    addiu $t1, $t1, %lo(debug_tables)
    j .L800D9AAC
     ori $v1, $v1, 0x2
.L800D9A64:
    lui $t3, %hi(debug_grounds)
    addiu $t3, $t3, %lo(debug_grounds)
    lui $t2, 0xFF
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    ori $t2, $t2, 0xFFFF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(debug_ground_count)
    lh $v1, %lo(debug_ground_count)($v1)
    sll $v0, $v0, 6
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    addu $v0, $v0, $t3
    lbu $v1, 0x7($v0)
    lui $t1, %hi(debug_tables)
    addiu $t1, $t1, %lo(debug_tables)
    andi $v1, $v1, 0xFD
.L800D9AAC:
    sb $v1, 0x7($v0)
    sll $v0, $s5, 16
    sra $v0, $v0, 14
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    lui $t0, %hi(debug_ground_count)
    lh $t0, %lo(debug_ground_count)($t0)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 6
    sll $a3, $t0, 4
    addu $a2, $a1, $a3
    addu $a2, $a2, $t3
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    addu $a0, $a0, $t1
    lui $t1, 0xFF00
    addiu $t0, $t0, 0x1
    addu $a3, $a3, $t3
    addu $a1, $a1, $a3
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t1
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $a1, $a1, $t2
    lui $at, %hi(debug_ground_count)
    sh $t0, %lo(debug_ground_count)($at)
    and $v0, $v0, $t1
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
.L800D9B38:
    lui $t2, 0xFF
.L800D9B3C:
    ori $t2, $t2, 0xFFFF
    lui $t3, %hi(debug_modes)
    addiu $t3, $t3, %lo(debug_modes)
    sll $v0, $s5, 16
    lui $t1, %hi(debug_tables)
    addiu $t1, $t1, %lo(debug_tables)
    sra $v0, $v0, 14
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    lui $t0, %hi(debug_mode_count)
    lh $t0, %lo(debug_mode_count)($t0)
    sll $a0, $v1, 3
    addu $a2, $a0, $v1
    sll $a2, $a2, 3
    sll $a1, $t0, 1
    addu $a1, $a1, $t0
    sll $a1, $a1, 2
    addu $a3, $a2, $a1
    addu $a3, $a3, $t3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    addu $a0, $a0, $t1
    lui $t1, 0xFF00
    addiu $t0, $t0, 0x1
    addu $a1, $a1, $t3
    addu $a2, $a2, $a1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t1
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $a2, $a2, $t2
    lui $at, %hi(debug_mode_count)
    sh $t0, %lo(debug_mode_count)($at)
    and $v0, $v0, $t1
    or $v0, $v0, $a2
    sw $v0, 0x0($a0)
.L800D9BDC:
    lw $ra, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine field 800D9C04 DebugWindowLetters
# WHAT IT DOES: Builds the letters of one line of a window.
# HOW: Stops at the right edge or when all sprites are used. The picture has 16 letters of 8 points in a row; the
#      signs lie at places of their own. Small letters are drawn as capitals.
# Entry: the window, the line, its text, the place of the first letter. Exit: nothing.
.section .text.DebugWindowLetters, "ax", @progbits
.globl DebugWindowLetters
DebugWindowLetters:
    addiu $sp, $sp, -0x8
    addu $t2, $a2, $zero
    lbu $v0, 0x0($t2)
    lw $t9, 0x18($sp)
    beq $v0, $zero, .L800D9EF4
     addu $t3, $a3, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $t5, $v0, 1
    lui $t6, %hi(debug_letters)
    addiu $t6, $t6, %lo(debug_letters)
    sll $v0, $a1, 16
    sra $t8, $v0, 16
    sll $t7, $a0, 2
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
.L800D9C54:
    lui $at, %hi(debug_windows)
    addiu $at, $at, %lo(debug_windows)
    addu $at, $at, $t5
    lh $v0, 0x0($at)
    lui $at, %hi(D_800E074C)
    addiu $at, $at, %lo(D_800E074C)
    addu $at, $at, $t5
    lh $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0x8
    slt $v0, $v0, $t3
    bne $v0, $zero, .L800D9EF4
     nop
    lui $v0, %hi(debug_letter_count)
    lh $v0, %lo(debug_letter_count)($v0)
    nop
    slti $v0, $v0, 0x158
    beq $v0, $zero, .L800D9EF4
     nop
    lbu $v0, 0x0($t2)
    nop
    addiu $v1, $v0, -0x20
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800D9D38
     sll $v0, $v1, 2
    lui $at, %hi(D_800A12E8)
    addiu $at, $at, %lo(D_800A12E8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D9CD8:
    j .L800D9D78
     ori $a0, $zero, 0x3F
.L800D9CE0:
    j .L800D9D78
     ori $a0, $zero, 0xD5
.L800D9CE8:
    j .L800D9D78
     ori $a0, $zero, 0xB2
.L800D9CF0:
    j .L800D9D78
     ori $a0, $zero, 0xB3
.L800D9CF8:
    j .L800D9D78
     ori $a0, $zero, 0xD4
.L800D9D00:
    j .L800D9D78
     ori $a0, $zero, 0xD0
.L800D9D08:
    j .L800D9D78
     ori $a0, $zero, 0xCF
.L800D9D10:
    j .L800D9D78
     ori $a0, $zero, 0xAE
.L800D9D18:
    j .L800D9D78
     ori $a0, $zero, 0xAF
.L800D9D20:
    j .L800D9D78
     ori $a0, $zero, 0xDA
.L800D9D28:
    j .L800D9D78
     ori $a0, $zero, 0xD6
.L800D9D30:
    j .L800D9D78
     ori $a0, $zero, 0xD9
.L800D9D38:
    lbu $v1, 0x0($t2)
    nop
    sltiu $v0, $v1, 0x3A
    beq $v0, $zero, .L800D9D58
     sltiu $v0, $v1, 0x61
    lbu $v0, 0x0($t2)
    j .L800D9D78
     addiu $a0, $v0, 0x3
.L800D9D58:
    bne $v0, $zero, .L800D9D6C
     nop
    lbu $v0, 0x0($t2)
    j .L800D9D78
     addiu $a0, $v0, 0x53
.L800D9D6C:
    lbu $v0, 0x0($t2)
    nop
    addiu $a0, $v0, 0x73
.L800D9D78:
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    addiu $t2, $t2, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(debug_letter_count)
    lh $v1, %lo(debug_letter_count)($v1)
    sll $v0, $v0, 7
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    addu $v0, $v0, $t6
    andi $v1, $a0, 0xF
    sll $v1, $v1, 3
    addiu $v1, $v1, -0x80
    sb $v1, 0xC($v0)
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    lui $a3, 0xFF00
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(debug_letter_count)
    lh $v1, %lo(debug_letter_count)($v1)
    sll $v0, $v0, 7
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    addu $v0, $v0, $t6
    srl $v1, $a0, 1
    andi $v1, $v1, 0x78
    addiu $v1, $v1, -0x80
    sb $v1, 0xD($v0)
    lui $v0, %hi(D_800E08A8)
    addiu $v0, $v0, %lo(D_800E08A8)
    addu $v0, $t5, $v0
    addu $v0, $v0, $t8
    lui $v1, %hi(debug_set)
    lh $v1, %lo(debug_set)($v1)
    lui $t1, %hi(debug_letter_count)
    lh $t1, %lo(debug_letter_count)($t1)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $a1, $a1, 7
    sll $t0, $t1, 4
    addu $a0, $a1, $t0
    addu $a2, $a0, $t6
    addiu $t1, $t1, 0x1
    sh $t3, 0x8($a2)
    sh $t9, 0xA($a2)
    lbu $v0, 0x0($v0)
    addu $t0, $t0, $t6
    sll $v0, $v0, 1
    lui $at, %hi(debug_letter_palettes)
    addiu $at, $at, %lo(debug_letter_palettes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $a1, $t0
    lui $at, %hi(D_800E1036)
    addiu $at, $at, %lo(D_800E1036)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $v0, %hi(debug_tables)
    addiu $v0, $v0, %lo(debug_tables)
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $t7
    addu $a0, $a0, $v0
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $a1, $a1, $t4
    lui $at, %hi(debug_letter_count)
    sh $t1, %lo(debug_letter_count)($at)
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($t2)
    nop
    bne $v0, $zero, .L800D9C54
     addiu $t3, $t3, 0x8
.L800D9EF4:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table field 800A12E8 D_800A12E8
.section .rodata.D_800A12E8, "a", @progbits
.globl D_800A12E8
D_800A12E8:
    .word .L800D9CD8
    .word .L800D9D10
    .word .L800D9D38
    .word .L800D9D28
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D08
    .word .L800D9CF0
    .word .L800D9D38
    .word .L800D9D00
    .word .L800D9CE8
    .word .L800D9CF8
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9CE0
    .word .L800D9D38
    .word .L800D9D38
    .word .L800D9D20
    .word .L800D9D30
    .word .L800D9D18

# @routine field 800D9F00 DebugWindowPrint
# WHAT IT DOES: Writes a text in the next line of a window.
# HOW: After the last line that fits it begins at the first one again.
# Entry: the window, the text. Exit: 1.
.section .text.DebugWindowPrint, "ax", @progbits
.globl DebugWindowPrint
DebugWindowPrint:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sw $s1, 0x14($sp)
    sll $s1, $v0, 1
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800E0758)
    addiu $s0, $s0, %lo(D_800E0758)
    sw $ra, 0x18($sp)
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    addu $v1, $s1, $s0
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    jal TextCopyLine
     addu $a0, $v1, $a0
    lui $a0, 0x6666
    addiu $s0, $s0, -0x10
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addu $s0, $s1, $s0
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s0)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    ori $a0, $a0, 0x6667
    addiu $v1, $v1, -0x8
    mult $v1, $a0
    sra $v1, $v1, 31
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800D9FD8
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
.L800D9FD8:
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    ori $v0, $zero, 0x1
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800D9FFC DebugWindowPrintColored
# WHAT IT DOES: Writes a coloured text in the next line of a window. Nothing is known to call it.
# HOW: As DebugWindowPrint.
# Entry: the window, the text, the colour from 0 to 7. Exit: 1.
.section .text.DebugWindowPrintColored, "ax", @progbits
.globl DebugWindowPrintColored
DebugWindowPrintColored:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sw $s2, 0x18($sp)
    sll $s2, $v0, 1
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800E0758)
    addiu $s0, $s0, %lo(D_800E0758)
    sw $ra, 0x1C($sp)
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    addu $v1, $s2, $s0
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    jal TextCopyLine
     addu $a0, $v1, $a0
    addiu $v0, $s0, 0x150
    addu $v0, $s2, $v0
    lui $a0, 0x6666
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s2
    lh $v1, 0x0($at)
    addiu $s0, $s0, -0x10
    addu $v0, $v0, $v1
    sb $s1, 0x0($v0)
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    addu $s0, $s2, $s0
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s0)
    lui $at, %hi(D_800E074E)
    addiu $at, $at, %lo(D_800E074E)
    addu $at, $at, $s2
    lh $v1, 0x0($at)
    ori $a0, $a0, 0x6667
    addiu $v1, $v1, -0x8
    mult $v1, $a0
    sra $v1, $v1, 31
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s2
    lh $a0, 0x0($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800DA0FC
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800E0754)
    addiu $at, $at, %lo(D_800E0754)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
.L800DA0FC:
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    ori $v0, $zero, 0x1
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800DA124 DebugWindowSetLine
# WHAT IT DOES: Writes a text in a chosen line of a window.
# HOW: Copies it and has the windows drawn again.
# Entry: the window, the line, the text. Exit: 1.
.section .text.DebugWindowSetLine, "ax", @progbits
.globl DebugWindowSetLine
DebugWindowSetLine:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $v0, %hi(D_800E0758)
    addiu $v0, $v0, %lo(D_800E0758)
    addu $v1, $v1, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a0, $a1, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 1
    addu $a0, $v1, $a0
    sw $ra, 0x10($sp)
    jal TextCopyLine
     addu $a1, $a2, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800DA194 DebugWindowLineColor
# WHAT IT DOES: Sets the colour of a line of a window.
# HOW: Stores it.
# Entry: the window, the line, the colour from 0 to 7. Exit: 1.
.section .text.DebugWindowLineColor, "ax", @progbits
.globl DebugWindowLineColor
DebugWindowLineColor:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lui $v1, %hi(D_800E08A8)
    addiu $v1, $v1, %lo(D_800E08A8)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sb $a2, 0x0($v0)
    jr $ra
     ori $v0, $zero, 0x1

# @routine field 800DA1D4 DebugWindowChooseLine
# WHAT IT DOES: Chooses the line of a window that has the bar.
# HOW: Stores it and has the windows drawn again.
# Entry: the window, the line, counted from 1; 0 for none. Exit: nothing.
.section .text.DebugWindowChooseLine, "ax", @progbits
.globl DebugWindowChooseLine
DebugWindowChooseLine:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800E0756)
    addiu $at, $at, %lo(D_800E0756)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    jr $ra
     nop

# @routine field 800DA214 DebugWindowColor
# WHAT IT DOES: Sets the colour of a window that is shown.
# HOW: Stores it and has the windows drawn again.
# Entry: the window, its red, green and blue. Exit: nothing.
.section .text.DebugWindowColor, "ax", @progbits
.globl DebugWindowColor
DebugWindowColor:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800DA284
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800E0750)
    addiu $at, $at, %lo(D_800E0750)
    addu $at, $at, $v1
    sb $a1, 0x0($at)
    lui $at, %hi(D_800E0751)
    addiu $at, $at, %lo(D_800E0751)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
    lui $at, %hi(D_800E0752)
    addiu $at, $at, %lo(D_800E0752)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
.L800DA284:
    jr $ra
     nop

# @routine field 800DA28C DebugWindowClose
# WHAT IT DOES: Closes a window. Nothing is known to call it.
# HOW: Its state becomes 1.
# Entry: the window. Exit: nothing.
.section .text.DebugWindowClose, "ax", @progbits
.globl DebugWindowClose
DebugWindowClose:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    jr $ra
     nop

# @routine field 800DA2CC DebugWindowHide
# WHAT IT DOES: Hides a window and keeps its text for the next time it is opened.
# HOW: Its state becomes 2.
# Entry: the window. Exit: nothing.
.section .text.DebugWindowHide, "ax", @progbits
.globl DebugWindowHide
DebugWindowHide:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800E08C0)
    addiu $at, $at, %lo(D_800E08C0)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(debug_windows_changed)
    sb $v0, %lo(debug_windows_changed)($at)
    jr $ra
     nop

# @routine field 800DA310 DebugWindowsGroundMode
# WHAT IT DOES: Changes how the ground of the windows is drawn. Nothing is known to call it.
# HOW: Goes through the four modes.
# Entry: nothing. Exit: nothing.
.section .text.DebugWindowsGroundMode, "ax", @progbits
.globl DebugWindowsGroundMode
DebugWindowsGroundMode:
    lui $v0, %hi(debug_ground_mode)
    lhu $v0, %lo(debug_ground_mode)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    lui $at, %hi(debug_ground_mode)
    sh $v0, %lo(debug_ground_mode)($at)
    jr $ra
     nop
