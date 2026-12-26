# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A1F90 ConsoleStart
# WHAT IT DOES: Starts the console's parts: the pictures, the pads, the geometry, the sound and the disc.
# HOW: Calls the libraries one after the other. Nothing is known to reach it: the kernel has done all this before.
# Entry: nothing. Exit: nothing.
.section .text.ConsoleStart, "ax", @progbits
.globl ConsoleStart
ConsoleStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StopCallback
     nop
    jal ResetCallback
     nop
    jal ResetGraph
     addu $a0, $zero, $zero
    jal func_8003CC74
     addu $a0, $zero, $zero
    jal InitGeom
     nop
    jal SpuInit
     nop
    jal DiscStart
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1FE0 DrawingStop
# WHAT IT DOES: Stops what the graphics processor is drawing and waits until it is still.
# HOW: Tries once a screen time until the library can break the list. Nothing is known to reach it: the next routine
#      has the same code in place.
# Entry: nothing. Exit: nothing.
.section .text.DrawingStop, "ax", @progbits
.globl DrawingStop
DrawingStop:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addiu $s0, $zero, -0x1
    sw $ra, 0x14($sp)
.L800A1FF0:
    jal BreakDraw
     nop
    bne $v0, $s0, .L800A2010
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800A1FF0
     nop
.L800A2010:
    beq $v0, $zero, .L800A2028
     nop
.L800A2018:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A2018
     nop
.L800A2028:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A203C ScreenSet
# WHAT IT DOES: Sets up the screen for a size and switches it off.
# HOW: A picture of 480 lines has one place in video memory; lower ones have two, one above the other. The middle of
#      the screen is the middle of the view. The memory of both is cleared, half as wide again, as pictures with 24
#      bits a point are.
# Entry: the width, the height, the distance of the view, the colour behind everything. Exit: the first picture is
#      next.
.section .text.ScreenSet, "ax", @progbits
.globl ScreenSet
ScreenSet:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a2, $zero
    sw $s7, 0x3C($sp)
    addu $s7, $a3, $zero
    xori $v0, $s2, 0x1E0
    sw $s5, 0x34($sp)
    lbu $s5, 0x58($sp)
    sltu $v0, $zero, $v0
    sw $s6, 0x38($sp)
    lbu $s6, 0x5C($sp)
    subu $v0, $zero, $v0
    sw $s4, 0x30($sp)
    andi $s4, $v0, 0xF0
    sw $s0, 0x20($sp)
    addiu $s0, $zero, -0x1
    sw $ra, 0x40($sp)
.L800A2090:
    jal BreakDraw
     nop
    bne $v0, $s0, .L800A20B0
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800A2090
     nop
.L800A20B0:
    beq $v0, $zero, .L800A20C8
     nop
.L800A20B8:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A20B8
     nop
.L800A20C8:
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal SetDispMask
     addu $a0, $zero, $zero
    jal SetGraphDebug
     addu $a0, $zero, $zero
    srl $a0, $s3, 31
    addu $a0, $s3, $a0
    sra $a0, $a0, 1
    srl $a1, $s2, 31
    addu $a1, $s2, $a1
    jal SetGeomOffset
     sra $a1, $a1, 1
    jal SetGeomScreen
     addu $a0, $s1, $zero
    lui $s1, %hi(draw_areas)
    addiu $s1, $s1, %lo(draw_areas)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    jal SetDefDrawEnv
     sw $s2, 0x10($sp)
    lui $s0, %hi(display_areas)
    addiu $s0, $s0, %lo(display_areas)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $s4, $zero
    addu $a3, $s3, $zero
    jal SetDefDispEnv
     sw $s2, 0x10($sp)
    addiu $a0, $s1, 0x5C
    addu $a1, $zero, $zero
    addu $a2, $s4, $zero
    addu $a3, $s3, $zero
    jal SetDefDrawEnv
     sw $s2, 0x10($sp)
    addiu $a0, $s0, 0x14
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s3, $zero
    jal SetDefDispEnv
     sw $s2, 0x10($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(drawn_picture)
    sw $v0, %lo(drawn_picture)($at)
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1E0
    lui $at, %hi(D_800AE67D)
    sb $zero, %lo(D_800AE67D)($at)
    lui $at, %hi(D_800AE669)
    sb $zero, %lo(D_800AE669)($at)
    lui $at, %hi(D_800AE614)
    sb $zero, %lo(D_800AE614)($at)
    lui $at, %hi(D_800AE5B8)
    sb $zero, %lo(D_800AE5B8)($at)
    lui $at, %hi(D_800AE613)
    sb $zero, %lo(D_800AE613)($at)
    lui $at, %hi(D_800AE5B7)
    sb $zero, %lo(D_800AE5B7)($at)
    lui $at, %hi(D_800AE612)
    sb $zero, %lo(D_800AE612)($at)
    lui $at, %hi(D_800AE5B6)
    sb $zero, %lo(D_800AE5B6)($at)
    lui $at, %hi(D_800AE610)
    sh $zero, %lo(D_800AE610)($at)
    lui $at, %hi(D_800AE5B4)
    sh $zero, %lo(D_800AE5B4)($at)
    lui $at, %hi(D_800AE5B9)
    sb $s7, %lo(D_800AE5B9)($at)
    lui $at, %hi(D_800AE5BA)
    sb $s5, %lo(D_800AE5BA)($at)
    lui $at, %hi(D_800AE5BB)
    sb $s6, %lo(D_800AE5BB)($at)
    lui $at, %hi(D_800AE615)
    sb $s7, %lo(D_800AE615)($at)
    lui $at, %hi(D_800AE616)
    sb $s5, %lo(D_800AE616)($at)
    lui $at, %hi(D_800AE617)
    sb $s6, %lo(D_800AE617)($at)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ClearImage
     sh $v0, 0x1E($sp)
    jal ScreenShowNext
     addu $a0, $zero, $zero
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine ending 800A2274 ScreenShowNext
# WHAT IT DOES: Waits for the next picture, changes over to it and reads both pads.
# HOW: A button counts as pressed when it was up in the last picture.
# Entry: the library's wait. Exit: the number of the picture that is drawn now, 0 or 1; the buttons.
.section .text.ScreenShowNext, "ax", @progbits
.globl ScreenShowNext
ScreenShowNext:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    xori $v0, $v0, 0x1
    lui $at, %hi(drawn_picture)
    sw $v0, %lo(drawn_picture)($at)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $s0, $zero
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    lui $s1, %hi(display_areas)
    addiu $s1, $s1, %lo(display_areas)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDispEnv
     addu $a0, $a0, $s1
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    lui $s0, %hi(draw_areas)
    addiu $s0, $s0, %lo(draw_areas)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v1, %hi(drawn_picture)
    lw $v1, %lo(drawn_picture)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $at, %hi(shown_display)
    sw $v0, %lo(shown_display)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lui $at, %hi(shown_scene_area)
    sw $v0, %lo(shown_scene_area)($at)
    jal PadReadBoth
     nop
    addu $a2, $v0, $zero
    srl $a3, $a2, 16
    lui $v0, %hi(drawn_picture)
    lw $v0, %lo(drawn_picture)($v0)
    lui $a1, %hi(first_pad_up)
    lw $a1, %lo(first_pad_up)($a1)
    lui $a0, %hi(second_pad_up)
    lw $a0, %lo(second_pad_up)($a0)
    nor $v1, $zero, $a2
    lui $at, %hi(first_pad_up)
    sw $v1, %lo(first_pad_up)($at)
    nor $v1, $zero, $a3
    lui $at, %hi(first_pad_held)
    sw $a2, %lo(first_pad_held)($at)
    lui $at, %hi(second_pad_held)
    sw $a3, %lo(second_pad_held)($at)
    lui $at, %hi(second_pad_up)
    sw $v1, %lo(second_pad_up)($at)
    and $a1, $a1, $a2
    and $a0, $a0, $a3
    lui $at, %hi(first_pad_pressed)
    sw $a1, %lo(first_pad_pressed)($at)
    lui $at, %hi(second_pad_pressed)
    sw $a0, %lo(second_pad_pressed)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A23C0 ScreenPictureLoad
# WHAT IT DOES: Puts a picture file and its colours into video memory.
# HOW: The library finds the parts of the file, which say where they go.
# Entry: the file, two places for the results. Exit: the picture's page and its colour table, when it has them.
.section .text.ScreenPictureLoad, "ax", @progbits
.globl ScreenPictureLoad
ScreenPictureLoad:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x2C($sp)
    sw $ra, 0x30($sp)
    jal OpenTIM
     addu $s1, $a2, $zero
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $a1, 0x20($sp)
    nop
    beq $a1, $zero, .L800A241C
     nop
    lw $a0, 0x1C($sp)
    jal LoadImage
     nop
    lw $v0, 0x1C($sp)
    lw $a0, 0x10($sp)
    lh $a2, 0x0($v0)
    lh $a3, 0x2($v0)
    jal GetTPage
     addu $a1, $zero, $zero
    sh $v0, 0x0($s0)
.L800A241C:
    lw $a1, 0x18($sp)
    nop
    beq $a1, $zero, .L800A2454
     nop
    lw $a0, 0x14($sp)
    jal LoadImage
     nop
    lw $v0, 0x14($sp)
    nop
    lh $a0, 0x0($v0)
    lh $a1, 0x2($v0)
    jal GetClut
     nop
    sh $v0, 0x0($s1)
.L800A2454:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
