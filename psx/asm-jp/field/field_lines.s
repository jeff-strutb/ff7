# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A903C FindNearestPointOnFieldLine
# WHAT IT DOES: Gives the point of a line that is nearest to a point.
# HOW: Drops the point on the line, in 256ths of its length. Beyond the line's ends there is none.
# Entry: the line, by its two ends; the point; where the nearest point goes.
# Exit: the square of the distance, or -1.
.section .text.FindNearestPointOnFieldLine, "ax", @progbits
.globl FindNearestPointOnFieldLine
FindNearestPointOnFieldLine:
    addu $t2, $a0, $zero
    addu $t4, $a1, $zero
    lh $t0, 0x0($t2)
    lw $v0, 0x0($t4)
    lh $a3, 0x6($t2)
    subu $v0, $t0, $v0
    subu $a3, $a3, $t0
    mult $v0, $a3
    lh $a0, 0x2($t2)
    lh $a1, 0x8($t2)
    lw $v0, 0x4($t4)
    mflo $v1
    subu $a1, $a1, $a0
    subu $v0, $a0, $v0
    mult $v0, $a1
    addu $t3, $a2, $zero
    lh $a2, 0x4($t2)
    lh $a0, 0xA($t2)
    lw $v0, 0x8($t4)
    mflo $t1
    subu $a0, $a0, $a2
    subu $v0, $a2, $v0
    mult $v0, $a0
    mflo $a2
    mult $a3, $a3
    mflo $v0
    mult $a1, $a1
    mflo $a1
    mult $a0, $a0
    addu $v1, $v1, $t1
    addu $v1, $v1, $a2
    sll $v1, $v1, 8
    subu $v1, $zero, $v1
    mflo $a0
    addu $v0, $v0, $a1
    addu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A90DC
     nop
    break 7
.L800A90DC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A90F4
     lui $at, 0x8000
    bne $v1, $at, .L800A90F4
     nop
    break 6
.L800A90F4:
    mflo $a0
    nop
    mult $a0, $a3
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $t0
    sw $v0, 0x0($t3)
    lh $v0, 0x8($t2)
    lh $v1, 0x2($t2)
    nop
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x4($t3)
    lh $v0, 0xA($t2)
    lh $v1, 0x4($t2)
    nop
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sw $v0, 0x8($t3)
    lh $v0, 0x0($t2)
    lw $v1, 0x0($t3)
    nop
    subu $a0, $v0, $v1
    bltz $a0, .L800A918C
     nop
    lh $v0, 0x6($t2)
    nop
    subu $v0, $v0, $v1
    blez $v0, .L800A91A0
     nop
    bgtz $a0, .L800A9238
     addiu $a0, $zero, -0x1
.L800A918C:
    lh $v0, 0x6($t2)
    nop
    subu $v0, $v0, $v1
    bltz $v0, .L800A9238
     addiu $a0, $zero, -0x1
.L800A91A0:
    lh $v0, 0x2($t2)
    lw $v1, 0x4($t3)
    nop
    subu $a0, $v0, $v1
    bltz $a0, .L800A91D4
     nop
    lh $v0, 0x8($t2)
    nop
    subu $v0, $v0, $v1
    blez $v0, .L800A91E8
     nop
    bgtz $a0, .L800A9238
     addiu $a0, $zero, -0x1
.L800A91D4:
    lh $v0, 0x8($t2)
    nop
    subu $v0, $v0, $v1
    bltz $v0, .L800A9234
     nop
.L800A91E8:
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t4)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v0, 0x4($t3)
    lw $v1, 0x4($t4)
    mflo $a0
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x8($t4)
    lw $v0, 0x8($t3)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    addu $a0, $a0, $a1
    mflo $v0
    j .L800A9238
     addu $a0, $a0, $v0
.L800A9234:
    addiu $a0, $zero, -0x1
.L800A9238:
    jr $ra
     addu $v0, $a0, $zero

# @routine field 800A9240 TouchFieldLines
# WHAT IT DOES: Tells the lines that scripts watch what the player's step does to them.
# HOW: Within the model's radius a line is entered; when the step's start and end lie on different sides it is
#      crossed; when the player faces it, 64 steps to either side, it is walked against.
# Entry: the player's model, the first of 32 lines, where the step ends. Exit: 1 when a line lets the player slide.
.section .text.TouchFieldLines, "ax", @progbits
.globl TouchFieldLines
TouchFieldLines:
    addiu $sp, $sp, -0x40
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s7, 0x34($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x10
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0xC($s4)
    lui $s5, %hi(D_1F800004)
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s5)
    lw $v0, 0x10($s4)
    ori $s3, $s3, 0x20
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x14($s4)
    addu $fp, $zero, $zero
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lw $v0, 0x0($a2)
    addu $s6, $zero, $zero
    sra $v0, $v0, 12
    sw $v0, 0x0($s7)
    lw $v0, 0x4($a2)
    ori $s1, $zero, 0x1
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lw $v0, 0x14($s4)
    addiu $s0, $s2, 0xE
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
.L800A92F0:
    lbu $v0, -0x2($s0)
    nop
    bne $v0, $s1, .L800A9488
     addu $a0, $s2, $zero
    addu $a1, $s5, $zero
    addu $a2, $s3, $zero
    jal FindNearestPointOnFieldLine
     sb $zero, 0x7($s0)
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A9470
     sw $v1, 0x10($sp)
    lhu $v0, 0x6C($s4)
    nop
    mult $v0, $v0
    mflo $v0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A9470
     nop
    lbu $v0, 0x8($s0)
    nop
    bne $v0, $s1, .L800A9350
     nop
    ori $fp, $zero, 0x1
.L800A9350:
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A9364
     nop
    sb $s1, 0x4($s0)
.L800A9364:
    lh $a0, -0x8($s0)
    sb $s1, 0x0($s0)
    lh $a2, 0x0($s2)
    lh $a1, -0xC($s0)
    lw $v0, %lo(D_1F800004)($s5)
    subu $a0, $a0, $a2
    subu $v0, $v0, $a1
    mult $a0, $v0
    lh $v1, -0x6($s0)
    lw $v0, %lo(D_1F800000)($s5)
    mflo $t0
    subu $v1, $v1, $a1
    subu $v0, $v0, $a2
    mult $v0, $v1
    lw $v0, 0x4($s7)
    mflo $a3
    subu $v0, $v0, $a1
    mult $a0, $v0
    lw $v0, 0x0($s7)
    mflo $a0
    subu $v0, $v0, $a2
    mult $v0, $v1
    subu $t0, $t0, $a3
    mflo $v0
    bltz $t0, .L800A93D4
     subu $a0, $a0, $v0
    bltz $a0, .L800A9404
     nop
.L800A93D4:
    bltz $a0, .L800A93E4
     nop
    bltz $t0, .L800A9404
     nop
.L800A93E4:
    blez $t0, .L800A93F4
     nop
    blez $a0, .L800A9404
     nop
.L800A93F4:
    blez $a0, .L800A9408
     nop
    bgtz $t0, .L800A9408
     nop
.L800A9404:
    sb $s1, 0x1($s0)
.L800A9408:
    lw $v1, %lo(D_1F800000)($s5)
    lw $v0, 0x0($s3)
    nop
    bne $v1, $v0, .L800A9430
     addu $a0, $s5, $zero
    lw $v1, %lo(D_1F800004)($s5)
    lw $v0, 0x4($s3)
    nop
    beq $v1, $v0, .L800A9464
     nop
.L800A9430:
    addu $a1, $s3, $zero
    jal GetFieldDirection
     addiu $a2, $sp, 0x10
    sb $v0, 0x6($s0)
    lbu $v0, 0x6($s0)
    lbu $v1, 0x36($s4)
    nop
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    andi $v0, $v0, 0xFF
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A9488
     nop
.L800A9464:
    sb $s1, 0x2($s0)
    j .L800A9488
     sb $s1, 0x7($s0)
.L800A9470:
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $s1, .L800A9484
     nop
    sb $s1, 0x5($s0)
.L800A9484:
    sb $zero, 0x0($s0)
.L800A9488:
    addiu $s6, $s6, 0x1
    addiu $s0, $s0, 0x18
    slti $v0, $s6, 0x20
    bne $v0, $zero, .L800A92F0
     addiu $s2, $s2, 0x18
    addu $v0, $fp, $zero
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine field 800A94D4 UpdateFieldLines
# WHAT IT DOES: Tells the lines that scripts watch whether the player stands in them and presses the button there.
# HOW: The nearest point of each line counts. The button must be newly pressed, and the player must face the line
#      by 32 steps to either side. Nothing is done while a script moves the model.
# Entry: the player's model, the first of 32 lines. Exit: nothing.
.section .text.UpdateFieldLines, "ax", @progbits
.globl UpdateFieldLines
UpdateFieldLines:
    addiu $sp, $sp, -0x38
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s7, 0x2C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x10
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $ra, 0x30($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0xC($s1)
    lui $s6, %hi(D_1F800000)
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s6)
    lw $v0, 0x10($s1)
    lui $s5, %hi(D_8009A2BC)
    addiu $s5, $s5, %lo(D_8009A2BC)
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x14($s1)
    addiu $s0, $s2, 0x11
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
.L800A9550:
    lbu $v0, -0x5($s0)
    nop
    bne $v0, $s3, .L800A963C
     nop
    lbu $v0, 0x5D($s1)
    nop
    bne $v0, $zero, .L800A963C
     addu $a0, $s2, $zero
    addu $a1, $s6, $zero
    jal FindNearestPointOnFieldLine
     addu $a2, $s7, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A95C4
     nop
    lhu $v0, 0x6C($s1)
    nop
    mult $v0, $v0
    mflo $v0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A95C4
     nop
    lbu $v0, -0x3($s0)
    nop
    bne $v0, $zero, .L800A95BC
     nop
    sb $s3, 0x1($s0)
.L800A95BC:
    j .L800A95DC
     sb $s3, -0x3($s0)
.L800A95C4:
    lbu $v0, -0x3($s0)
    nop
    bne $v0, $s3, .L800A95D8
     nop
    sb $s3, 0x2($s0)
.L800A95D8:
    sb $zero, -0x3($s0)
.L800A95DC:
    lbu $v0, 0x4($s0)
    nop
    bne $v0, $s3, .L800A963C
     nop
    lbu $v0, 0x3($s0)
    lbu $v1, 0x36($s1)
    nop
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    andi $v0, $v0, 0xFF
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800A963C
     nop
    lw $v0, 0x0($s5)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A963C
     nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800A963C
     nop
    sb $s3, 0x0($s0)
.L800A963C:
    addiu $s4, $s4, 0x1
    addiu $s0, $s0, 0x18
    slti $v0, $s4, 0x20
    bne $v0, $zero, .L800A9550
     addiu $s2, $s2, 0x18
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800A9680 ClearFieldLineFacing
# WHAT IT DOES: Forgets for every line that the player is walking against it.
# HOW: Clears one flag in each of the 32.
# Entry: the first line. Exit: nothing.
.section .text.ClearFieldLineFacing, "ax", @progbits
.globl ClearFieldLineFacing
ClearFieldLineFacing:
    ori $v0, $zero, 0x1F
.L800A9684:
    sb $zero, 0x15($a0)
    addiu $v0, $v0, -0x1
    bgez $v0, .L800A9684
     addiu $a0, $a0, 0x18
    jr $ra
     nop

# @routine field 800A969C TouchFieldExits
# WHAT IT DOES: Starts the change of field when the player's step crosses a gateway.
# HOW: The gateway must be within the model's radius, and the step's start and end on different sides of it.
# Entry: the player's model, the first of 12 gateways, where the step ends. Exit: nothing.
.section .text.TouchFieldExits, "ax", @progbits
.globl TouchFieldExits
TouchFieldExits:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0xC($s3)
    lui $s4, %hi(D_1F800000)
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s4)
    lw $v0, 0x10($s3)
    ori $s5, $s5, 0x10
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x14($s3)
    lui $s6, 0x1F80
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lw $v0, 0x0($a2)
    ori $s6, $s6, 0x20
    sra $v0, $v0, 12
    sw $v0, 0x0($s5)
    lw $v0, 0x4($a2)
    addu $s2, $zero, $zero
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lw $v0, 0x14($s3)
    addiu $s0, $s1, 0x8
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
.L800A973C:
    lhu $v1, 0xA($s0)
    ori $v0, $zero, 0x7FFF
    beq $v1, $v0, .L800A9828
     addu $a1, $s4, $zero
    addu $a0, $s1, $zero
    jal FindNearestPointOnFieldLine
     addu $a2, $s6, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A9828
     nop
    lhu $v0, 0x6C($s3)
    nop
    mult $v0, $v0
    mflo $v0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A9828
     nop
    lh $a0, -0x2($s0)
    lh $a2, 0x0($s1)
    lh $a1, -0x6($s0)
    lw $v0, %lo(D_1F800004)($s4)
    subu $a0, $a0, $a2
    subu $v0, $v0, $a1
    mult $a0, $v0
    lh $v1, 0x0($s0)
    lw $v0, %lo(D_1F800000)($s4)
    mflo $t0
    subu $v1, $v1, $a1
    subu $v0, $v0, $a2
    mult $v0, $v1
    lw $v0, 0x4($s5)
    mflo $a3
    subu $v0, $v0, $a1
    mult $a0, $v0
    lw $v0, 0x0($s5)
    mflo $a0
    subu $v0, $v0, $a2
    mult $v0, $v1
    subu $t0, $t0, $a3
    mflo $v0
    bltz $t0, .L800A97F0
     subu $a0, $a0, $v0
    bltz $a0, .L800A9820
     nop
.L800A97F0:
    bltz $a0, .L800A9800
     nop
    bltz $t0, .L800A9820
     nop
.L800A9800:
    blez $t0, .L800A9810
     nop
    blez $a0, .L800A9820
     nop
.L800A9810:
    blez $a0, .L800A9828
     nop
    bgtz $t0, .L800A9828
     nop
.L800A9820:
    jal TakeFieldExit
     addu $a0, $s1, $zero
.L800A9828:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x18
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L800A973C
     addiu $s1, $s1, 0x18
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800A9868 SwitchBackgroundTrigger
# WHAT IT DOES: Shows or hides a state of a background layer.
# HOW: Each state is one bit. The even ways set it, the odd ones clear it.
# Entry: the line that names layer and state, the way. Exit: 1 when that changed something, else 0.
.section .text.SwitchBackgroundTrigger, "ax", @progbits
.globl SwitchBackgroundTrigger
SwitchBackgroundTrigger:
    andi $a1, $a1, 0xFF
    sltiu $v0, $a1, 0x6
    beq $v0, $zero, .L800A9930
     addu $a3, $zero, $zero
    sll $v0, $a1, 2
    lui $at, %hi(D_800A00A4)
    addiu $at, $at, %lo(D_800A00A4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A9898:
    ori $v1, $zero, 0x1
    lbu $a1, 0xC($a0)
    lbu $v0, 0xD($a0)
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    sllv $v1, $v1, $v0
    and $v0, $a0, $v1
    bne $v0, $zero, .L800A98C8
     or $v0, $v1, $a0
    ori $a3, $zero, 0x1
.L800A98C8:
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    j .L800A9930
     nop
.L800A98E0:
    ori $v0, $zero, 0x1
    lbu $v1, 0xD($a0)
    lbu $a0, 0xC($a0)
    sllv $v0, $v0, $v1
    nor $a1, $zero, $v0
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $a0
    lbu $a2, 0x0($at)
    ori $v1, $zero, 0xFF
    or $v0, $a2, $a1
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L800A991C
     nop
    ori $a3, $zero, 0x1
.L800A991C:
    and $v0, $a1, $a2
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800A9930:
    jr $ra
     addu $v0, $a3, $zero

# @table field 800A00A4 D_800A00A4
.section .rodata.D_800A00A4, "a", @progbits
.globl D_800A00A4
D_800A00A4:
    .word .L800A9898
    .word .L800A98E0
    .word .L800A9898
    .word .L800A98E0
    .word .L800A9898
    .word .L800A98E0

# @routine field 800A9938 TouchBackgroundTriggers
# WHAT IT DOES: Switches the background's layers at the lines the player walks into, with a sound.
# HOW: Near a line that the player faces, its layer is switched its own way. Away from it, ways 2 to 5 switch it
#      back; ways 4 and 5 only on the one side of the line.
# Entry: the player's model, the first of 12 lines, where the step ends (not used). Exit: nothing.
.section .text.TouchBackgroundTriggers, "ax", @progbits
.globl TouchBackgroundTriggers
TouchBackgroundTriggers:
    addiu $sp, $sp, -0x48
    sw $s4, 0x30($sp)
    addu $s4, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x2C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x20
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_800A00BC)
    addiu $a1, $a1, %lo(D_800A00BC)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    addu $s6, $zero, $zero
    ori $s7, $zero, 0x1
    lw $v0, 0xC($s4)
    lui $s5, %hi(D_1F800000)
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s5)
    lw $v0, 0x10($s4)
    addiu $s2, $sp, 0x10
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x14($s4)
    addiu $s0, $s1, 0xF
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
.L800A99D8:
    lbu $v1, -0x3($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A9B80
     addu $a0, $s1, $zero
    addu $a1, $s5, $zero
    jal FindNearestPointOnFieldLine
     addu $a2, $s3, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A9A8C
     sw $v1, 0x18($sp)
    lhu $v0, 0x6C($s4)
    nop
    mult $v0, $v0
    mflo $v0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A9A8C
     nop
    lw $v1, %lo(D_1F800000)($s5)
    lw $v0, 0x0($s3)
    nop
    bne $v1, $v0, .L800A9A54
     addu $a0, $s5, $zero
    lw $v1, %lo(D_1F800004)($s5)
    lw $v0, 0x4($s3)
    nop
    bne $v1, $v0, .L800A9A58
     addu $a1, $s3, $zero
    lbu $a1, -0x1($s0)
    j .L800A9B4C
     addu $a0, $s1, $zero
.L800A9A54:
    addu $a1, $s3, $zero
.L800A9A58:
    jal GetFieldDirection
     addiu $a2, $sp, 0x18
    lbu $v1, 0x36($s4)
    andi $v0, $v0, 0xFF
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    andi $v0, $v0, 0xFF
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A9B80
     addu $a0, $s1, $zero
    lbu $a1, -0x1($s0)
    j .L800A9B4C
     nop
.L800A9A8C:
    lbu $a3, -0x1($s0)
    nop
    sltiu $v0, $a3, 0x4
    bne $v0, $zero, .L800A9AE4
     ori $v0, $zero, 0x2
    lh $v1, -0x9($s0)
    lh $a2, 0x0($s1)
    lh $a1, -0xD($s0)
    lw $v0, %lo(D_1F800004)($s5)
    subu $v1, $v1, $a2
    subu $v0, $v0, $a1
    mult $v1, $v0
    lh $v1, -0x7($s0)
    lw $v0, %lo(D_1F800000)($s5)
    mflo $a0
    subu $v1, $v1, $a1
    subu $v0, $v0, $a2
    mult $v1, $v0
    mflo $v0
    subu $a0, $a0, $v0
    bgtz $a0, .L800A9B80
     ori $v0, $zero, 0x2
.L800A9AE4:
    beq $a3, $v0, .L800A9AF8
     addu $a0, $s1, $zero
    ori $v0, $zero, 0x4
    bne $a3, $v0, .L800A9B2C
     nop
.L800A9AF8:
    jal SwitchBackgroundTrigger
     ori $a1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s7, .L800A9B2C
     nop
    lbu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lhu $a0, 0x0($v0)
    jal SoundPlayMenu
     nop
.L800A9B2C:
    lbu $v1, -0x1($s0)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A9B48
     addu $a0, $s1, $zero
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A9B80
     nop
.L800A9B48:
    addu $a1, $zero, $zero
.L800A9B4C:
    jal SwitchBackgroundTrigger
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s7, .L800A9B80
     nop
    lbu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s2
    lhu $a0, 0x0($v0)
    jal SoundPlayMenu
     nop
.L800A9B80:
    addiu $s6, $s6, 0x1
    addiu $s0, $s0, 0x10
    slti $v0, $s6, 0xC
    bne $v0, $zero, .L800A99D8
     addiu $s1, $s1, 0x10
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

# @routine field 800A9BC4 ResetBackgroundTriggers
# WHAT IT DOES: Puts the layers that lines switch in their first state, when a field begins.
# HOW: Does the opposite of each line's own way.
# Entry: the first of 12 lines. Exit: nothing.
.section .text.ResetBackgroundTriggers, "ax", @progbits
.globl ResetBackgroundTriggers
ResetBackgroundTriggers:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    ori $s4, $zero, 0xFF
    sw $s3, 0x1C($sp)
    lui $s3, %hi(D_800A00C4)
    addiu $s3, $s3, %lo(D_800A00C4)
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0xE
    sw $ra, 0x24($sp)
.L800A9BF8:
    lbu $v0, -0x2($s0)
    nop
    beq $v0, $s4, .L800A9C4C
     nop
    lbu $v1, 0x0($s0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800A9C4C
     sll $v0, $v1, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
.L800A9C30:
    addu $a0, $s1, $zero
    j .L800A9C44
     ori $a1, $zero, 0x1
.L800A9C3C:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
.L800A9C44:
    jal SwitchBackgroundTrigger
     nop
.L800A9C4C:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x10
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L800A9BF8
     addiu $s1, $s1, 0x10
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table field 800A00C4 D_800A00C4
.section .rodata.D_800A00C4, "a", @progbits
.globl D_800A00C4
D_800A00C4:
    .word .L800A9C30
    .word .L800A9C3C
    .word .L800A9C30
    .word .L800A9C3C
    .word .L800A9C30
    .word .L800A9C3C
