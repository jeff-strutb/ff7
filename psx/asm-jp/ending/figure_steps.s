# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A2EA0 FigureMove
# WHAT IT DOES: Moves a figure one step toward its target.
# HOW: The place keeps 12 bits of fraction. The last step ends the moving.
# Entry: the figure. Exit: its place and its position.
.section .text.FigureMove, "ax", @progbits
.globl FigureMove
FigureMove:
    addiu $sp, $sp, -0x28
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x24($sp)
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800A2F60
     addiu $a0, $s0, 0x1C
    addiu $a1, $s0, 0x78
    lh $a3, 0x4($s0)
    jal NodeStepOnScreen
     addiu $a2, $sp, 0x10
    beq $v0, $zero, .L800A2EEC
     nop
    lhu $v0, 0x0($s0)
    nop
    xori $v0, $v0, 0x10
    sh $v0, 0x0($s0)
.L800A2EEC:
    lw $v0, 0x68($s0)
    lw $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($s0)
    lw $v0, 0x6C($s0)
    lw $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x6C($s0)
    lw $v0, 0x70($s0)
    lw $v1, 0x18($sp)
    lw $a0, 0x68($s0)
    addu $v0, $v0, $v1
    bgez $a0, .L800A2F30
     sw $v0, 0x70($s0)
    addiu $a0, $a0, 0xFFF
.L800A2F30:
    lw $a1, 0x6C($s0)
    sra $v0, $a0, 12
    bgez $a1, .L800A2F44
     sh $v0, 0x5C($s0)
    addiu $a1, $a1, 0xFFF
.L800A2F44:
    lw $v1, 0x70($s0)
    sra $v0, $a1, 12
    bgez $v1, .L800A2F58
     sh $v0, 0x5E($s0)
    addiu $v1, $v1, 0xFFF
.L800A2F58:
    sra $v0, $v1, 12
    sh $v0, 0x60($s0)
.L800A2F60:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine ending 800A2F74 FigureFade
# WHAT IT DOES: Lets a figure's fade go on by one step.
# HOW: When the time is over the figure gets the exact colour the fade ends with.
# Entry: the figure. Exit: its colour.
.section .text.FigureFade, "ax", @progbits
.globl FigureFade
FigureFade:
    addu $a2, $a0, $zero
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A2FF4
     nop
    lbu $v0, 0x10($a2)
    lbu $a0, 0x14($a2)
    lbu $v1, 0x11($a2)
    lbu $a1, 0x15($a2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v1, 0x11($a2)
    lbu $v1, 0x12($a2)
    lbu $a0, 0x16($a2)
    sb $v0, 0x10($a2)
    lhu $v0, 0x2($a2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($a2)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A2FF4
     sb $v1, 0x12($a2)
    lhu $v0, 0x0($a2)
    lbu $v1, 0x18($a2)
    lbu $a0, 0x19($a2)
    lbu $a1, 0x1A($a2)
    xori $v0, $v0, 0x8
    sh $v0, 0x0($a2)
    sb $v1, 0x10($a2)
    sb $a0, 0x11($a2)
    sb $a1, 0x12($a2)
.L800A2FF4:
    jr $ra
     nop

# @routine ending 800A2FFC FigurePlay
# WHAT IT DOES: Changes a figure's cel when the time of the one before is over.
# HOW: After the last cel it begins again or stays there.
# Entry: the figure. Exit: its cel and the time that is left.
.section .text.FigurePlay, "ax", @progbits
.globl FigurePlay
FigurePlay:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A30B0
     nop
    lw $v0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a0, 0x0($v0)
    bne $v1, $zero, .L800A30A0
     nop
    lhu $v0, 0x8($s0)
    nop
    addiu $v1, $v0, 0x1
    sh $v1, 0x8($s0)
    lhu $v0, 0x8($s0)
    nop
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L800A3078
     nop
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A3074
     addiu $v0, $v1, -0x1
    j .L800A3078
     sh $zero, 0x8($s0)
.L800A3074:
    sh $v0, 0x8($s0)
.L800A3078:
    lw $a0, 0xC($s0)
    lhu $a1, 0x8($s0)
    jal CelFind
     nop
    lui $v0, %hi(found_cel)
    lw $v0, %lo(found_cel)($v0)
    nop
    lbu $v0, 0x1($v0)
    nop
    sh $v0, 0x6($s0)
.L800A30A0:
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x6($s0)
.L800A30B0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A30C4 FigureDraw
# WHAT IT DOES: Draws a figure's cel.
# HOW: One quarter for each part of the cel, in the figure's colour. When the figure blends, its kind of blending goes
#      into the page.
# Entry: the drawing list, a value that is not used, the place for the packets, the figure. Exit: the place behind the
#      packets.
.section .text.FigureDraw, "ax", @progbits
.globl FigureDraw
FigureDraw:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a3, $zero
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $a0, 0x10($sp)
    lw $a0, 0xC($s2)
    lhu $a1, 0x8($s2)
    jal CelFind
     addu $s5, $zero, $zero
    addu $s7, $v0, $zero
    lui $s4, %hi(found_cel_parts)
    lw $s4, %lo(found_cel_parts)($s4)
    lui $s6, %hi(found_cel)
    lw $s6, %lo(found_cel)($s6)
    beq $s7, $zero, .L800A32A0
     addu $v0, $s3, $zero
    ori $fp, $zero, 0xFFFF
    addiu $s1, $s4, 0xA
    addiu $s0, $s3, 0x16
.L800A3134:
    lbu $v0, 0x10($s2)
    lbu $a0, 0x0($s4)
    lhu $a3, 0x6($s6)
    lhu $t0, 0x5C($s2)
    lbu $v1, -0x9($s1)
    lhu $t1, 0x4($s6)
    lhu $t2, 0x5E($s2)
    lhu $a1, -0x6($s1)
    lhu $a2, -0x4($s1)
    subu $a0, $a0, $a3
    addu $a0, $a0, $t0
    addu $a3, $a0, $zero
    subu $v1, $v1, $t1
    addu $v1, $v1, $t2
    addu $a1, $a1, $fp
    addu $a0, $a0, $a1
    sb $v0, -0x12($s0)
    lbu $v0, 0x11($s2)
    addu $a2, $a2, $fp
    sb $v0, -0x11($s0)
    addu $v0, $v1, $zero
    lbu $t0, 0x12($s2)
    addu $v1, $v1, $a2
    sh $a3, -0xE($s0)
    sh $v0, -0xC($s0)
    sh $a0, -0x6($s0)
    sh $v0, -0x4($s0)
    sh $a3, 0x2($s0)
    sh $v1, 0x4($s0)
    sh $a0, 0xA($s0)
    sh $v1, 0xC($s0)
    sb $t0, -0x10($s0)
    lbu $v0, -0x8($s1)
    nop
    sb $v0, -0xA($s0)
    lbu $v0, -0x7($s1)
    nop
    sb $v0, -0x9($s0)
    lbu $v0, -0x8($s1)
    nop
    addu $v0, $v0, $a1
    sb $v0, -0x2($s0)
    lbu $v0, -0x7($s1)
    nop
    sb $v0, -0x1($s0)
    lbu $v0, -0x8($s1)
    nop
    sb $v0, 0x6($s0)
    lbu $v0, -0x7($s1)
    nop
    addu $v0, $v0, $a2
    sb $v0, 0x7($s0)
    lbu $v0, -0x8($s1)
    nop
    addu $v0, $v0, $a1
    sb $v0, 0xE($s0)
    lbu $v0, -0x7($s1)
    nop
    addu $v0, $v0, $a2
    sb $v0, 0xF($s0)
    lhu $v0, -0x2($s1)
    nop
    sh $v0, 0x0($s0)
    lhu $v0, 0x0($s1)
    addu $a0, $s3, $zero
    jal SetPolyFT4
     sh $v0, -0x8($s0)
    lhu $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A3278
     addiu $s1, $s1, 0xC
    addu $a0, $s3, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s0)
    andi $v0, $v0, 0x6000
    srl $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($s0)
.L800A3278:
    lw $a0, 0x10($sp)
    jal AddPrim
     addu $a1, $s3, $zero
    addiu $s0, $s0, 0x28
    addiu $s3, $s3, 0x28
    addiu $s5, $s5, 0x1
    sltu $v0, $s5, $s7
    bne $v0, $zero, .L800A3134
     addiu $s4, $s4, 0xC
    addu $v0, $s3, $zero
.L800A32A0:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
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

# @routine ending 800A32D4 NodeStepOnScreen
# WHAT IT DOES: Works out a node's next step toward a place on the screen.
# HOW: As NodeStepToward, but straight across or straight up and down needs no root.
# Entry: the node, the place, the place for the step, the speed, 4096 for one point. Exit: the step with 12 bits of
#      fraction; 1 when it is the last one.
.section .text.NodeStepOnScreen, "ax", @progbits
.globl NodeStepOnScreen
NodeStepOnScreen:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lh $v1, 0x40($a0)
    lw $v0, 0x0($a1)
    addu $s1, $a3, $zero
    subu $a3, $v0, $v1
    sw $a3, 0x10($sp)
    lh $v1, 0x42($a0)
    lw $v0, 0x4($a1)
    addu $s0, $a2, $zero
    subu $a2, $v0, $v1
    sw $a2, 0x14($sp)
    lh $v1, 0x44($a0)
    lw $v0, 0x8($a1)
    nop
    subu $v0, $v0, $v1
    bne $a3, $zero, .L800A3340
     sw $v0, 0x18($sp)
    bgez $a2, .L800A3330
     ori $v0, $zero, 0x1000
    addiu $v0, $zero, -0x1000
.L800A3330:
    sw $zero, 0x0($s0)
    sw $v0, 0x4($s0)
    j .L800A336C
     sw $zero, 0x8($s0)
.L800A3340:
    bne $a2, $zero, .L800A3364
     addiu $a0, $sp, 0x10
    bgez $a3, .L800A3354
     ori $v0, $zero, 0x1000
    addiu $v0, $zero, -0x1000
.L800A3354:
    sw $v0, 0x0($s0)
    sw $zero, 0x4($s0)
    j .L800A336C
     sw $zero, 0x8($s0)
.L800A3364:
    jal func_80039EC4
     addu $a1, $s0, $zero
.L800A336C:
    lw $v1, 0x10($sp)
    nop
    addiu $v0, $v1, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A33E0
     ori $v0, $zero, 0x1000
    lw $v0, 0x14($sp)
    nop
    addiu $v0, $v0, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A33E0
     ori $v0, $zero, 0x1000
    lw $v0, 0x18($sp)
    nop
    addiu $v0, $v0, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A33DC
     sll $v0, $v1, 12
    sw $v0, 0x0($s0)
    lw $v0, 0x14($sp)
    nop
    sll $v0, $v0, 12
    sw $v0, 0x4($s0)
    lw $v1, 0x18($sp)
    ori $v0, $zero, 0x1
    sll $v1, $v1, 12
    j .L800A3454
     sw $v1, 0x8($s0)
.L800A33DC:
    ori $v0, $zero, 0x1000
.L800A33E0:
    beq $s1, $v0, .L800A3454
     addu $v0, $zero, $zero
    lw $v0, 0x0($s0)
    nop
    mult $s1, $v0
    mflo $v1
    bgez $v1, .L800A3404
     nop
    addiu $v1, $v1, 0xFFF
.L800A3404:
    lw $v0, 0x4($s0)
    nop
    mult $s1, $v0
    sra $v0, $v1, 12
    mflo $v1
    bgez $v1, .L800A3424
     sw $v0, 0x0($s0)
    addiu $v1, $v1, 0xFFF
.L800A3424:
    lw $v0, 0x8($s0)
    nop
    mult $s1, $v0
    sra $v0, $v1, 12
    sw $v0, 0x4($s0)
    mflo $v0
    bgez $v0, .L800A3448
     nop
    addiu $v0, $v0, 0xFFF
.L800A3448:
    sra $v0, $v0, 12
    sw $v0, 0x8($s0)
    addu $v0, $zero, $zero
.L800A3454:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
