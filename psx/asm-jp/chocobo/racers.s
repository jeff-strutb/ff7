# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A3BC8 ApplyRacerTrait
# WHAT IT DOES: gives a racer one of thirteen traits that change how it runs a race.
# HOW: 1 and 3 move the place of its spurt, 2, 8 and 11 change its stamina, 4 makes it a sprinter, 5 takes the spurt away,
#      6 makes it as clever as can be, 9 and 10 leave it one weak ground of two, 11 lets it bolt at the start, 12 keeps it
#      at one speed, 13 gives it the worst row of hints. 7 sets a flag this part does not read.
# Entry: the number of the racer and of the trait; the American release only ever asks for 0, which does nothing. In the
#        Japanese release each half of a name brings a trait. Exit: nothing.
.section .text.ApplyRacerTrait, "ax", @progbits
.globl ApplyRacerTrait
ApplyRacerTrait:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(racers)
    addiu $v1, $v1, %lo(racers)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    addiu $a1, $a1, -0x1
    sltiu $v0, $a1, 0xD
    beq $v0, $zero, .L800A3D54
     sw $ra, 0x14($sp)
    sll $v0, $a1, 2
    lui $at, %hi(D_800A0034)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0034)($at)
    nop
    jr $v0
     nop
.L800A3C1C:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v0, 0x4($v0)
    nop
    addiu $v0, $v0, 0x14
    j .L800A3D54
     sh $v0, 0x98($s0)
.L800A3C3C:
    lui $a0, 0x5555
    lw $v1, 0x6C($s0)
    ori $a0, $a0, 0x5556
    sll $v0, $v1, 2
    mult $v0, $a0
    sra $v0, $v0, 31
    mfhi $a2
    subu $v0, $a2, $v0
    addu $v1, $v1, $v0
    sw $v1, 0x6C($s0)
    j .L800A3D54
     sw $v1, 0x68($s0)
.L800A3C6C:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v0, 0x4($v0)
    nop
    addiu $v0, $v0, -0x14
    j .L800A3D54
     sh $v0, 0x98($s0)
.L800A3C8C:
    addiu $v0, $zero, 0x2
    j .L800A3D54
     sh $v0, 0x4C($s0)
.L800A3C98:
    j .L800A3D54
     sh $zero, 0x9A($s0)
.L800A3CA0:
    addiu $v0, $zero, 0x64
    sh $v0, 0x64($s0)
    addiu $v0, $zero, 0x3
    sh $zero, 0x52($s0)
    j .L800A3D54
     sh $v0, 0x6($s0)
.L800A3CB8:
    addiu $v0, $zero, -0x1
    j .L800A3D54
     sh $v0, 0x9C($s0)
.L800A3CC4:
    lw $v0, 0x6C($s0)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x6C($s0)
    j .L800A3D54
     sw $v0, 0x68($s0)
.L800A3CE4:
    lhu $v0, 0x86($s0)
    nop
    andi $v0, $v0, 0x2
    j .L800A3D54
     sh $v0, 0x86($s0)
.L800A3CF8:
    lhu $v0, 0x86($s0)
    nop
    andi $v0, $v0, 0x1
    j .L800A3D54
     sh $v0, 0x86($s0)
.L800A3D0C:
    addiu $v0, $zero, -0x1
    jal func_80042BE0
     sh $v0, 0xA0($s0)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3D54
     nop
    lw $v0, 0x6C($s0)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    j .L800A3D54
     sw $v0, 0x6C($s0)
.L800A3D40:
    addiu $v0, $zero, -0x1
    j .L800A3D54
     sh $v0, 0xA2($s0)
.L800A3D4C:
    addiu $v0, $zero, 0x3
    sh $v0, 0x52($s0)
.L800A3D54:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table chocobo 800A0034 D_800A0034
.section .rodata.D_800A0034, "a", @progbits
.globl D_800A0034
D_800A0034:
    .word .L800A3C1C
    .word .L800A3C3C
    .word .L800A3C6C
    .word .L800A3C8C
    .word .L800A3C98
    .word .L800A3CA0
    .word .L800A3CB8
    .word .L800A3CC4
    .word .L800A3CE4
    .word .L800A3CF8
    .word .L800A3D0C
    .word .L800A3D40
    .word .L800A3D4C

# @routine chocobo 800A3D68 SetUpRacers
# WHAT IT DOES: sets up the six racers at the start of a race.
# HOW: spreads them over the course and mixes their lanes. The player's chocobo takes its values from the entry record, the
#      others roll theirs by the class of the race. How clever a racer is chooses its row of hints. The famous rival, if he
#      runs, is a copy of racer 0 and a little better. Names come from a list that is mixed first. In the
#      Japanese release a name is put together from two halves, and each half brings the racer a trait. Last, the riders of
#      the other racers are tinted by their tactic.
# Entry: the course and the entry record. Exit: nothing.
.section .text.SetUpRacers, "ax", @progbits
.globl SetUpRacers
SetUpRacers:
    addiu $sp, $sp, -0x70
    sw $s2, 0x50($sp)
    addu $s2, $zero, $zero
    lui $a2, %hi(racers)
    addiu $a2, $a2, %lo(racers)
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
.L800A3DA8:
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 5
    sll $v0, $v1, 2
    mult $a0, $a1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $v0, $a2
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sra $a0, $a0, 31
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    mfhi $t4
    subu $a0, $t4, $a0
    addiu $a0, $a0, 0x10
    bne $v0, $zero, .L800A3DA8
     sh $a0, 0x7C($s0)
    addu $s2, $zero, $zero
    lui $s1, 0x2AAA
    ori $s1, $s1, 0xAAAB
    lui $s4, %hi(racers)
    addiu $s4, $s4, %lo(racers)
.L800A3E18:
    jal func_80042BE0
     nop
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $t4
    subu $s0, $t4, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 1
    jal func_80042BE0
     subu $s0, $v0, $v1
    mult $v0, $s1
    sra $v1, $v0, 31
    sll $a0, $s0, 2
    addu $a0, $a0, $s0
    sll $a0, $a0, 3
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lh $a2, 0x7C($a0)
    mfhi $t4
    subu $a1, $t4, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $a1, $v0, $v1
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $a1, 0x7C($v0)
    slti $v1, $v1, 0x28
    sh $a1, 0x7C($a0)
    bne $v1, $zero, .L800A3E18
     sh $a2, 0x7C($v0)
    addu $s2, $zero, $zero
    lui $s4, 0x6666
    ori $s4, $s4, 0x6667
    lui $s1, %hi(D_8009CAE2)
    addiu $s1, $s1, %lo(D_8009CAE2)
    addiu $fp, $s1, 0xD
    lui $s7, %hi(race_classes)
    addiu $s7, $s7, %lo(race_classes)
.L800A3EDC:
    lui $a0, %hi(racers)
    addiu $a0, $a0, %lo(racers)
    sll $v0, $s2, 16
    sra $a1, $v0, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $v1, %hi(player_takes_part)
    lw $v1, %lo(player_takes_part)($v1)
    nop
    beq $v1, $zero, .L800A4024
     addu $s0, $v0, $a0
    bne $a1, $zero, .L800A4024
     nop
    lbu $v0, 0x1($s1)
    lbu $v1, 0x0($s1)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x58($s0)
    lbu $v0, 0x3($s1)
    lbu $v1, 0x2($s1)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    sh $v1, 0x56($s0)
    lbu $v0, 0x4($s1)
    nop
    sh $v0, 0x5E($s0)
    lbu $v0, 0x5($s1)
    jal func_80042BE0
     sh $v0, 0x62($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L800A3F70
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L800A3F70:
    sll $v0, $v0, 2
    lhu $a0, 0x64($s0)
    subu $v0, $v1, $v0
    sh $v0, 0x6($s0)
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $s4
    lbu $v1, 0x10($s1)
    lbu $v0, 0x11($s1)
    addiu $t4, $zero, 0x1
    sh $t4, 0x60($s0)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    sw $v1, 0x6C($s0)
    sw $v1, 0x68($s0)
    lbu $v0, 0x8($s1)
    sra $a0, $a0, 31
    sh $v0, 0x4C($s0)
    mfhi $t4
    sra $v0, $t4, 2
    subu $v0, $v0, $a0
    sh $v0, 0x5C($s0)
    lbu $v1, 0x7($s1)
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A400C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A3FF0
     addiu $t4, $zero, 0x1
    beq $v1, $t4, .L800A4004
     addiu $t4, $zero, 0x1
    j .L800A4010
     addiu $v0, $zero, 0x3
.L800A3FF0:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L800A4010
     addiu $v0, $zero, 0x3
    j .L800A4014
     sh $zero, 0x86($s0)
.L800A4004:
    j .L800A4014
     sh $t4, 0x86($s0)
.L800A400C:
    addiu $v0, $zero, 0x2
.L800A4010:
    sh $v0, 0x86($s0)
.L800A4014:
    lui $v0, %hi(D_8009CAE8)
    lbu $v0, %lo(D_8009CAE8)($v0)
    j .L800A41D0
     sh $v0, 0x64($s0)
.L800A4024:
    jal func_80042BE0
     nop
    lbu $a0, 0x0($fp)
    nop
    sll $a0, $a0, 3
    addu $a0, $a0, $s7
    lh $v1, 0x2($a0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A4054
     nop
    break 7
.L800A4054:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A406C
     lui $at, 0x8000
    bne $v0, $at, .L800A406C
     nop
    break 6
.L800A406C:
    mfhi $v1
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x58($s0)
    lbu $a0, 0x0($fp)
    nop
    sll $a0, $a0, 3
    addu $a0, $a0, $s7
    lh $v1, 0x6($a0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A40AC
     nop
    break 7
.L800A40AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A40C4
     lui $at, 0x8000
    bne $v0, $at, .L800A40C4
     nop
    break 6
.L800A40C4:
    mfhi $a1
    lhu $v1, 0x4($a0)
    addiu $v0, $zero, 0x32
    sh $v0, 0x5E($s0)
    addiu $v0, $zero, 0x64
    sh $v0, 0x62($s0)
    addu $v1, $v1, $a1
    jal func_80042BE0
     sh $v1, 0x56($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L800A40FC
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L800A40FC:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x6($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lbu $v1, 0x0($fp)
    nop
    sll $v1, $v1, 3
    addu $v1, $v1, $s7
    lh $a2, 0x0($v1)
    addiu $v1, $zero, 0x1
    sh $v1, 0x60($s0)
    sra $v1, $v0, 31
    mfhi $t4
    sra $a1, $t4, 5
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    sw $a2, 0x6C($s0)
    jal func_80042BE0
     sw $a2, 0x68($s0)
    lhu $a0, 0x64($s0)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    mult $v1, $s4
    andi $v0, $v0, 0x7
    sltiu $v0, $v0, 0x1
    sll $v0, $v0, 1
    sh $v0, 0x4C($s0)
    addiu $v0, $zero, 0x3
    sh $v0, 0x86($s0)
    sra $a0, $a0, 31
    mfhi $t4
    sra $v0, $t4, 2
    subu $v0, $v0, $a0
    jal func_80042BE0
     sh $v0, 0x5C($s0)
    andi $v0, $v0, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addiu $v1, $v1, 0x32
    sh $v1, 0x64($s0)
.L800A41D0:
    lh $v1, 0x64($s0)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L800A420C
     nop
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x28
    subu $v1, $v1, $v0
    mult $v1, $s4
    addiu $v0, $zero, 0x3
    sra $v1, $v1, 31
    sh $v0, 0x52($s0)
    mfhi $t4
    j .L800A4280
     sra $v0, $t4, 2
.L800A420C:
    slti $v0, $v1, 0x3C
    beq $v0, $zero, .L800A4238
     slti $v0, $v1, 0x50
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x3C
    subu $v1, $v1, $v0
    mult $v1, $s4
    addiu $v0, $zero, 0x2
    sra $v1, $v1, 31
    j .L800A4278
     sh $v0, 0x52($s0)
.L800A4238:
    beq $v0, $zero, .L800A4260
     addiu $v1, $zero, 0x50
    lh $v0, 0x64($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s4
    addiu $v0, $zero, 0x1
    sra $v1, $v1, 31
    j .L800A4278
     sh $v0, 0x52($s0)
.L800A4260:
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x6E
    subu $v1, $v1, $v0
    mult $v1, $s4
    sh $zero, 0x52($s0)
    sra $v1, $v1, 31
.L800A4278:
    mfhi $t4
    sra $v0, $t4, 1
.L800A4280:
    subu $v0, $v0, $v1
    sh $v0, 0x66($s0)
    lh $v0, 0x64($s0)
    nop
    bgez $v0, .L800A429C
     nop
    addiu $v0, $v0, 0x7
.L800A429C:
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    sra $v0, $v0, 3
    sh $v0, 0x5C($s0)
    lhu $v0, 0x56($s0)
    lh $a1, 0x7C($s0)
    lui $a2, %hi(course_segments)
    lw $a2, %lo(course_segments)($a2)
    sll $v0, $v0, 16
    lw $a0, 0x4($v1)
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lhu $v0, 0x56($s0)
    sra $v1, $v1, 1
    sh $s2, 0x82($s0)
    sh $v1, 0x4($s0)
    sh $zero, 0x84($s0)
    sh $zero, 0xA0($s0)
    sh $zero, 0x9E($s0)
    sh $zero, 0x9C($s0)
    sh $zero, 0xA2($s0)
    sh $a1, 0x96($s0)
    sh $v0, 0x4E($s0)
    addiu $v0, $zero, 0xA
    sh $v0, 0x0($s0)
    lh $v1, 0x0($s0)
    addiu $v0, $zero, 0xB
    sh $v0, 0x2($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x9A($s0)
    sh $a0, 0x98($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a0, 0x0($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    lh $v0, 0x8($v0)
    mflo $a0
    addiu $v1, $zero, 0x100
    subu $a3, $v1, $a1
    mult $v0, $a3
    mflo $v1
    addu $v0, $a0, $v1
    bgez $v0, .L800A4364
     nop
    addiu $v0, $v0, 0xFF
.L800A4364:
    lh $v1, 0x0($s0)
    sra $v0, $v0, 8
    sh $v0, 0x10($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A43B4
     nop
    addiu $v0, $v0, 0xFF
.L800A43B4:
    lh $v1, 0x0($s0)
    sra $v0, $v0, 8
    sh $v0, 0x12($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A4404
     nop
    addiu $v0, $v0, 0xFF
.L800A4404:
    sra $v0, $v0, 8
    sh $v0, 0x14($s0)
    lhu $v0, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    lh $v1, 0x2($s0)
    sh $v0, 0x40($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    sh $a0, 0x42($s0)
    sh $a1, 0x44($s0)
    lh $a0, 0x0($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0x8($v0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A446C
     nop
    addiu $v0, $v0, 0xFF
.L800A446C:
    lh $v1, 0x2($s0)
    sra $v0, $v0, 8
    sh $v0, 0x28($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A44BC
     nop
    addiu $v0, $v0, 0xFF
.L800A44BC:
    lh $v1, 0x2($s0)
    sra $v0, $v0, 8
    sh $v0, 0x2A($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a3
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A450C
     addiu $a0, $a2, 0xF0
    addiu $v0, $v0, 0xFF
.L800A450C:
    addiu $a1, $a2, 0x108
    sra $v0, $v0, 8
    sh $v0, 0x2C($s0)
    sh $zero, 0x30($s0)
    sh $zero, 0x32($s0)
    sh $zero, 0x34($s0)
    sh $zero, 0x38($s0)
    sh $zero, 0x3A($s0)
    jal GetRacePointsAngle
     sh $zero, 0x3C($s0)
    lh $a0, 0x4($s0)
    lui $v1, %hi(animation_divisor)
    lw $v1, %lo(animation_divisor)($v1)
    nop
    div $zero, $a0, $v1
    bne $v1, $zero, .L800A4554
     nop
    break 7
.L800A4554:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A456C
     lui $at, 0x8000
    bne $a0, $at, .L800A456C
     nop
    break 6
.L800A456C:
    mflo $a0
    lh $a1, 0x10($s0)
    lh $v1, 0x28($s0)
    sh $v0, 0x32($s0)
    sh $zero, 0x70($s0)
    sh $zero, 0x72($s0)
    sh $zero, 0x7E($s0)
    sh $zero, 0x80($s0)
    subu $v1, $v1, $a1
    sh $a0, 0x76($s0)
    sw $v1, 0x10($sp)
    lh $v0, 0x2A($s0)
    lh $v1, 0x12($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x2C($s0)
    lh $v1, 0x14($s0)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    lh $a0, 0x10($sp)
    lh $a1, 0x18($sp)
    jal GetRaceDirectionAngle
     nop
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x6
    sh $v0, 0x3A($s0)
    bne $v1, $zero, .L800A3EDC
     sh $v0, 0x32($s0)
    lui $v0, %hi(D_8009CAEE)
    lbu $v0, %lo(D_8009CAEE)($v0)
    nop
    beq $v0, $zero, .L800A4814
     nop
    lui $v0, %hi(D_800B7FDC)
    addiu $v0, $v0, %lo(D_800B7FDC)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x23($sp)
    swr $v1, 0x20($sp)
    swl $a0, 0x27($sp)
    swr $a0, 0x24($sp)
    lui $a2, %hi(D_800B7FF4)
    addiu $a2, $a2, %lo(D_800B7FF4)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x2B($sp)
    swr $v1, 0x28($sp)
    swl $a0, 0x2F($sp)
    swr $a0, 0x2C($sp)
    addiu $a3, $v0, -0x10
    addiu $a2, $v0, -0xB4
    addiu $t0, $v0, -0x14
.L800A4664:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A4664
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
    lui $a1, %hi(D_800B7FDC)
    addiu $a1, $a1, %lo(D_800B7FDC)
    lwl $v0, 0x23($sp)
    lwr $v0, 0x20($sp)
    lwl $v1, 0x27($sp)
    lwr $v1, 0x24($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a1, %hi(D_800B800C)
    addiu $a1, $a1, %lo(D_800B800C)
    lwl $v0, 0x23($sp)
    lwr $v0, 0x20($sp)
    lwl $v1, 0x27($sp)
    lwr $v1, 0x24($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a1, %hi(D_800B7FF4)
    addiu $a1, $a1, %lo(D_800B7FF4)
    lwl $v0, 0x2B($sp)
    lwr $v0, 0x28($sp)
    lwl $v1, 0x2F($sp)
    lwr $v1, 0x2C($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $v1, %hi(D_800B8038)
    lw $v1, %lo(D_800B8038)($v1)
    nop
    bgez $v1, .L800A472C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A472C:
    sra $v0, $v0, 2
    lui $a0, %hi(D_800B8034)
    lw $a0, %lo(D_800B8034)($a0)
    addu $v0, $v1, $v0
    lui $at, %hi(D_800B8038)
    sw $v0, %lo(D_800B8038)($at)
    bgez $a0, .L800A4750
     addu $v1, $a0, $zero
    addiu $v1, $a0, 0x3
.L800A4750:
    lui $t0, 0x6666
    lui $a3, %hi(D_800B8022)
    lhu $a3, %lo(D_800B8022)($a3)
    ori $t0, $t0, 0x6667
    sll $a2, $a3, 16
    sra $v0, $a2, 16
    mult $v0, $t0
    sra $v1, $v1, 2
    lui $a1, %hi(D_800B8024)
    lhu $a1, %lo(D_800B8024)($a1)
    addu $v1, $a0, $v1
    lui $at, %hi(D_800B8034)
    sw $v1, %lo(D_800B8034)($at)
    addiu $v1, $zero, 0x3
    lui $at, %hi(D_800B7FD2)
    sh $v1, %lo(D_800B7FD2)($at)
    addiu $v0, $zero, 0x64
    lui $at, %hi(D_800B802A)
    sh $v0, %lo(D_800B802A)($at)
    lui $at, %hi(D_800B8030)
    sh $v0, %lo(D_800B8030)($at)
    addiu $v0, $zero, 0x2
    sll $a0, $a1, 16
    mfhi $t1
    lui $at, %hi(D_800B805C)
    sh $v0, %lo(D_800B805C)($at)
    sra $v0, $a0, 16
    mult $v0, $t0
    lui $at, %hi(D_800B8052)
    sh $zero, %lo(D_800B8052)($at)
    sra $a2, $a2, 31
    sra $a0, $a0, 31
    addiu $v0, $zero, 0x9
    lui $at, %hi(D_800B805C)
    sh $v0, %lo(D_800B805C)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_800B805E)
    sh $v0, %lo(D_800B805E)($at)
    sra $v0, $t1, 2
    subu $v0, $v0, $a2
    addu $a3, $a3, $v0
    lui $at, %hi(D_800B8022)
    sh $a3, %lo(D_800B8022)($at)
    mfhi $t0
    sra $v0, $t0, 2
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    lui $at, %hi(D_800B8024)
    sh $a1, %lo(D_800B8024)($at)
.L800A4814:
    addu $s2, $zero, $zero
    lui $s4, %hi(racers)
    addiu $s4, $s4, %lo(racers)
.L800A4820:
    lui $v0, %hi(D_8009CAEE)
    lbu $v0, %lo(D_8009CAEE)($v0)
    nop
    beq $v0, $zero, .L800A48A8
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, 0x1
    bne $v0, $v1, .L800A48A8
     addu $t0, $zero, $zero
    addiu $t1, $s4, 0xA4
    lui $a3, %hi(rival_name)
    addiu $a3, $a3, %lo(rival_name)
.L800A4850:
    addu $a2, $t1, $t0
    addiu $v1, $t0, 0x1
    addiu $a0, $t0, 0x2
    addiu $a1, $t0, 0x3
    addiu $t0, $t0, 0x4
    lbu $v0, 0x0($a3)
    addu $v1, $t1, $v1
    sb $v0, 0x88($a2)
    lbu $v0, 0x1($a3)
    addu $a0, $t1, $a0
    sb $v0, 0x88($v1)
    lbu $v0, 0x2($a3)
    addu $a1, $t1, $a1
    sb $v0, 0x88($a0)
    lbu $v0, 0x3($a3)
    nop
    sb $v0, 0x88($a1)
    slti $v0, $t0, 0x8
    bne $v0, $zero, .L800A4850
     addiu $a3, $a3, 0x4
    j .L800A4BF4
     addiu $v0, $s2, 0x1
.L800A48A8:
    jal func_80042BE0
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $t4
    subu $a0, $t4, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v1, $v0, $v1
    addiu $v0, $zero, 0x1
    beq $v1, $v0, .L800A4920
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A48F8
     nop
    beq $v1, $zero, .L800A490C
     nop
    j .L800A4944
     nop
.L800A48F8:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A4934
     nop
    j .L800A4944
     nop
.L800A490C:
    addiu $s3, $zero, 0x3
    lui $s6, %hi(racer_names_three_three)
    addiu $s6, $s6, %lo(racer_names_three_three)
    j .L800A4944
     addiu $s5, $zero, 0x3
.L800A4920:
    addiu $s3, $zero, 0x2
    lui $s6, %hi(racer_names_two_four)
    addiu $s6, $s6, %lo(racer_names_two_four)
    j .L800A4944
     addiu $s5, $zero, 0x4
.L800A4934:
    addiu $s3, $zero, 0x4
    addiu $s5, $zero, 0x2
    lui $s6, %hi(racer_names_four_two)
    addiu $s6, $s6, %lo(racer_names_four_two)
.L800A4944:
    jal func_80042BE0
     nop
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    addu $t0, $zero, $zero
    sra $v1, $v0, 31
    mfhi $t4
    sra $a0, $t4, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $s0, $v0, 3
    blez $s3, .L800A4A54
     addu $a3, $s6, $s0
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    andi $v1, $s3, 0x3
    beq $v1, $zero, .L800A4A08
     addu $t1, $v0, $s4
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A49EC
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A49D8
     nop
    lbu $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $t0, $zero, 0x1
    sb $v0, 0x88($t1)
.L800A49D8:
    lbu $v1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addu $v0, $t1, $t0
    addiu $t0, $t0, 0x1
    sb $v1, 0x88($v0)
.L800A49EC:
    lbu $v1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addu $v0, $t1, $t0
    addiu $t0, $t0, 0x1
    slt $t2, $t0, $s3
    beq $t2, $zero, .L800A4A54
     sb $v1, 0x88($v0)
.L800A4A08:
    addu $a2, $t1, $t0
    addiu $v1, $t0, 0x1
    addiu $a0, $t0, 0x2
    addiu $a1, $t0, 0x3
    addiu $t0, $t0, 0x4
    slt $t2, $t0, $s3
    lbu $v0, 0x0($a3)
    addu $v1, $t1, $v1
    sb $v0, 0x88($a2)
    lbu $v0, 0x1($a3)
    addu $a0, $t1, $a0
    sb $v0, 0x88($v1)
    lbu $v0, 0x2($a3)
    addu $a1, $t1, $a1
    sb $v0, 0x88($a0)
    lbu $v0, 0x3($a3)
    addiu $a3, $a3, 0x4
    bne $t2, $zero, .L800A4A08
     sb $v0, 0x88($a1)
.L800A4A54:
    jal func_80042BE0
     nop
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    addu $t0, $zero, $zero
    sra $v1, $v0, 31
    mfhi $t4
    sra $a0, $t4, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $t3, $v0, 3
    addu $v0, $s6, $t3
    blez $s5, .L800A4B80
     addu $a3, $v0, $s3
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    andi $v1, $s5, 0x3
    beq $v1, $zero, .L800A4B24
     addu $t1, $v0, $s4
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A4B04
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A4AEC
     addu $v0, $t1, $s3
    lbu $v1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $t0, $zero, 0x1
    sb $v1, 0x88($v0)
.L800A4AEC:
    lbu $v1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addu $v0, $t0, $s3
    addiu $t0, $t0, 0x1
    addu $v0, $t1, $v0
    sb $v1, 0x88($v0)
.L800A4B04:
    lbu $v1, 0x0($a3)
    addiu $a3, $a3, 0x1
    addu $v0, $t0, $s3
    addiu $t0, $t0, 0x1
    slt $t2, $t0, $s5
    addu $v0, $t1, $v0
    beq $t2, $zero, .L800A4B80
     sb $v1, 0x88($v0)
.L800A4B24:
    addu $a1, $t0, $s3
    addiu $v0, $t0, 0x1
    addiu $a0, $t0, 0x2
    addiu $a2, $t0, 0x3
    addiu $t0, $t0, 0x4
    slt $t2, $t0, $s5
    addu $a1, $t1, $a1
    addu $v0, $v0, $s3
    addu $v0, $t1, $v0
    addu $a0, $a0, $s3
    lbu $v1, 0x0($a3)
    addu $a0, $t1, $a0
    sb $v1, 0x88($a1)
    lbu $v1, 0x1($a3)
    addu $a2, $a2, $s3
    sb $v1, 0x88($v0)
    lbu $v0, 0x2($a3)
    addu $a2, $t1, $a2
    sb $v0, 0x88($a0)
    lbu $v0, 0x3($a3)
    addiu $a3, $a3, 0x4
    bne $t2, $zero, .L800A4B24
     sb $v0, 0x88($a2)
.L800A4B80:
    sll $v0, $s2, 16
    sra $s1, $v0, 16
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    addu $v1, $t0, $s3
    addu $v0, $v0, $v1
    addiu $v1, $zero, 0xFF
    sb $v1, 0x88($v0)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4BF0
     nop
    beq $s1, $zero, .L800A4BF4
     addiu $v0, $s2, 0x1
    addu $v0, $s0, $s6
    lbu $a1, 0x6($v0)
    addu $v0, $t3, $s6
    lbu $s0, 0x7($v0)
    jal ApplyRacerTrait
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal ApplyRacerTrait
     addu $a1, $s0, $zero
.L800A4BF0:
    addiu $v0, $s2, 0x1
.L800A4BF4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A4820
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4C48
     addiu $v1, $zero, 0xFF
    lui $v0, %hi(race_entry)
    lw $v0, %lo(race_entry)($v0)
    lui $a0, %hi(D_8009CADC)
    lhu $a0, %lo(D_8009CADC)($a0)
    lui $at, %hi(D_800B7FB6)
    sb $v1, %lo(D_800B7FB6)($at)
    lui $at, %hi(D_800B7FB0)
    sw $v0, %lo(D_800B7FB0)($at)
    lui $at, %hi(D_800B7FB4)
    sh $a0, %lo(D_800B7FB4)($at)
.L800A4C48:
    addu $s2, $zero, $zero
    lui $s6, %hi(racers)
    addiu $s6, $s6, %lo(racers)
    addiu $s3, $zero, 0x1
    lui $s1, %hi(model_tint)
    addiu $s1, $s1, %lo(model_tint)
    addiu $s5, $zero, 0x40
    sll $v0, $s2, 16
.L800A4C68:
    sra $a1, $v0, 16
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $s0, $v0, $s6
    lh $v0, 0x90($s0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    lui $v0, %hi(race_models)
    lw $v0, %lo(race_models)($v0)
    lui $a0, %hi(D_8009CAEE)
    lbu $a0, %lo(D_8009CAEE)($a0)
    lw $v0, 0x4($v0)
    sll $v1, $v1, 2
    beq $a0, $zero, .L800A4CBC
     addu $s4, $v0, $v1
    beq $a1, $s3, .L800A4E50
     addiu $v0, $s2, 0x1
.L800A4CBC:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4CD8
     nop
    beq $a1, $zero, .L800A4E50
     addiu $v0, $s2, 0x1
.L800A4CD8:
    lh $v1, 0x6($s0)
    nop
    beq $v1, $s3, .L800A4D58
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A4D00
     nop
    beq $v1, $zero, .L800A4D1C
     addu $a0, $s4, $zero
    j .L800A4E28
     nop
.L800A4D00:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A4D94
     addiu $v0, $zero, 0x3
    beq $v1, $v0, .L800A4DD0
     addu $a0, $s4, $zero
    j .L800A4E28
     nop
.L800A4D1C:
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x0($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x1($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x2($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x3($v0)
    lw $v0, 0x0($s1)
    j .L800A4E0C
     sb $zero, 0x4($v0)
.L800A4D58:
    lw $v0, 0x0($s1)
    nop
    sb $s5, 0x0($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x1($v0)
    lw $v0, 0x0($s1)
    nop
    sb $s5, 0x2($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x3($v0)
    lw $v0, 0x0($s1)
    j .L800A4E0C
     sb $zero, 0x4($v0)
.L800A4D94:
    lw $v0, 0x0($s1)
    nop
    sb $s5, 0x0($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x1($v0)
    lw $v1, 0x0($s1)
    addiu $v0, $zero, 0x10
    sb $v0, 0x2($v1)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x3($v0)
    lw $v0, 0x0($s1)
    j .L800A4E0C
     sb $zero, 0x4($v0)
.L800A4DD0:
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x0($v0)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x1($v0)
    lw $v1, 0x0($s1)
    addiu $v0, $zero, 0x10
    sb $v0, 0x2($v1)
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x3($v0)
    lw $v0, 0x0($s1)
    nop
    sb $s5, 0x4($v0)
.L800A4E0C:
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x5($v0)
    lw $v0, 0x0($s1)
    nop
    sb $s3, 0x6($v0)
    addu $a0, $s4, $zero
.L800A4E28:
    lw $a1, 0x0($s1)
    lui $s0, %hi(picture_number)
    addiu $s0, $s0, %lo(picture_number)
    jal ModelTint
     sb $zero, 0x0($s0)
    lw $a1, 0x0($s1)
    addu $a0, $s4, $zero
    jal ModelTint
     sb $s3, 0x0($s0)
    addiu $v0, $s2, 0x1
.L800A4E50:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A4C68
     sll $v0, $s2, 16
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine chocobo 800A4E9C MoveRacers
# WHAT IT DOES: moves all racers on by one frame, and the camera's racer after them.
# HOW: sorts the racers by how far along the course they are and gives each its rank first. The one in the last place is
#      kept too: it runs a little faster.
# Entry: nothing. Exit: nothing.
.section .text.MoveRacers, "ax", @progbits
.globl MoveRacers
MoveRacers:
    addiu $sp, $sp, -0x70
    sw $ra, 0x68($sp)
    addu $t1, $zero, $zero
    addiu $a2, $sp, 0x10
    addu $a3, $a2, $zero
    lui $a1, %hi(racers)
    addiu $a1, $a1, %lo(racers)
.L800A4EB8:
    addiu $v1, $t1, 0x1
    lh $v0, 0x0($a1)
    addiu $a0, $t1, 0x2
    sw $v0, 0x0($a3)
    sw $t1, 0x18($a2)
    lh $v0, 0xA4($a1)
    addiu $t1, $t1, 0x3
    sw $v0, 0x4($a3)
    sw $v1, 0x1C($a2)
    lh $v0, 0x148($a1)
    addiu $a1, $a1, 0x1EC
    sw $v0, 0x8($a3)
    addiu $a3, $a3, 0xC
    sw $a0, 0x20($a2)
    slti $v0, $t1, 0x6
    bne $v0, $zero, .L800A4EB8
     addiu $a2, $a2, 0xC
    addu $t1, $zero, $zero
    addiu $t4, $sp, 0x10
    addu $t3, $t4, $zero
    slti $v0, $t1, 0x6
.L800A4F0C:
    beq $v0, $zero, .L800A50D4
     addu $t2, $t1, $zero
    sll $v0, $t1, 2
    addu $a0, $v0, $t4
    addiu $v0, $zero, 0x6
    subu $v0, $v0, $t1
    andi $v1, $v0, 0x3
    beq $v1, $zero, .L800A4FF4
     addu $a2, $t3, $zero
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A4FB4
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A4F7C
     nop
    lw $a1, 0x0($t3)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A4F74
     nop
    sw $v1, 0x0($t3)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($t3)
    sw $v0, 0x18($t3)
    sw $v1, 0x18($a0)
.L800A4F74:
    addiu $a0, $a0, 0x4
    addiu $t2, $t1, 0x1
.L800A4F7C:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A4FAC
     nop
    sw $v1, 0x0($a2)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
.L800A4FAC:
    addiu $a0, $a0, 0x4
    addiu $t2, $t2, 0x1
.L800A4FB4:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A4FE4
     nop
    sw $v1, 0x0($a2)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
.L800A4FE4:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x6
    beq $v0, $zero, .L800A50D4
     addiu $a0, $a0, 0x4
.L800A4FF4:
    addu $t0, $a0, $zero
    addu $a3, $a0, $zero
.L800A4FFC:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A5030
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x0($t0)
    lw $v0, 0x18($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
    lw $a1, 0x0($a2)
.L800A5030:
    lw $v1, 0x4($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A505C
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x4($t0)
    lw $v0, 0x1C($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x1C($a0)
.L800A505C:
    lw $a1, 0x0($a2)
    lw $v1, 0x8($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A5090
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x8($t0)
    lw $v0, 0x20($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x20($a0)
    lw $a1, 0x0($a2)
.L800A5090:
    lw $v1, 0xC($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A50BC
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0xC($t0)
    lw $v0, 0x24($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x24($a0)
.L800A50BC:
    addiu $t0, $t0, 0x10
    addiu $a3, $a3, 0x10
    addiu $t2, $t2, 0x4
    slti $v0, $t2, 0x6
    bne $v0, $zero, .L800A4FFC
     addiu $a0, $a0, 0x10
.L800A50D4:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x6
    bne $v0, $zero, .L800A4F0C
     addiu $t3, $t3, 0x4
    lw $v1, 0x28($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $zero, %lo(D_800B7FAA)($at)
    lw $v1, 0x2C($sp)
    addiu $t1, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B7FAA)($at)
    lw $v1, 0x30($sp)
    addiu $t1, $zero, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B7FAA)($at)
    lw $v1, 0x34($sp)
    addiu $t1, $zero, 0x3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B7FAA)($at)
    lw $v1, 0x38($sp)
    addiu $t1, $zero, 0x4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B7FAA)($at)
    lw $v1, 0x3C($sp)
    addiu $t1, $zero, 0x5
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7FAA)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B7FAA)($at)
    lw $v0, 0x3C($sp)
    lui $at, %hi(last_racer)
    sw $v0, %lo(last_racer)($at)
    jal MoveRacer
     addu $a0, $zero, $zero
    jal MoveRacer
     addiu $a0, $zero, 0x1
    jal MoveRacer
     addiu $a0, $zero, 0x2
    jal MoveRacer
     addiu $a0, $zero, 0x3
    jal MoveRacer
     addiu $a0, $zero, 0x4
    jal MoveRacer
     addiu $a0, $zero, 0x5
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A5228
     addu $a0, $zero, $zero
    addiu $a0, $zero, 0x1
.L800A5228:
    jal MoveCameraRacer
     nop
    lw $ra, 0x68($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine chocobo 800A5240 MoveRacer
# WHAT IT DOES: moves one racer on by one frame, lets it bump into others and places its two models.
# HOW: before the start it runs on the spot; when it has come to a stand it shows how it feels about its place. Two racers
#      nearer than 150 push each other apart, each by the other's speed, and the one that ran into the other loses an
#      eighth of its own. The player hears it, at most once in thirty frames. A racer that is off the screen is marked so and
#      its models stay where they were.
# Entry: the number of the racer. Exit: nothing; whether it is seen and how far away it is go into two tables.
.section .text.MoveRacer, "ax", @progbits
.globl MoveRacer
MoveRacer:
    addiu $sp, $sp, -0x80
    lui $a1, %hi(racers)
    addiu $a1, $a1, %lo(racers)
    sh $a0, 0x30($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lui $v1, %hi(race_has_started)
    lw $v1, %lo(race_has_started)($v1)
    sll $v0, $v0, 2
    sw $s0, 0x58($sp)
    addu $s0, $v0, $a1
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    bne $v1, $zero, .L800A52C0
     sw $s1, 0x5C($sp)
    addiu $v0, $zero, 0x3
    sh $v0, 0x80($s0)
    addiu $v0, $zero, 0x100
    sh $v0, 0x76($s0)
    addiu $v0, $zero, 0xA
    j .L800A53A4
     sh $v0, 0x4($s0)
.L800A52C0:
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A531C
     nop
    jal RunRacer
     nop
    lh $v0, 0x4($s0)
    lui $v1, %hi(animation_divisor)
    lw $v1, %lo(animation_divisor)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A52F8
     nop
    break 7
.L800A52F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5310
     lui $at, 0x8000
    bne $v0, $at, .L800A5310
     nop
    break 6
.L800A5310:
    mflo $v0
    j .L800A53A4
     sh $v0, 0x76($s0)
.L800A531C:
    lui $v0, %hi(standing_racer_frames)
    addiu $v0, $v0, %lo(standing_racer_frames)
    lw $v1, 0x0($v0)
    lui $a0, %hi(D_8009CAEE)
    lbu $a0, %lo(D_8009CAEE)($a0)
    addiu $v1, $v1, 0x1
    beq $a0, $zero, .L800A5374
     sw $v1, 0x0($v0)
    lh $a0, 0x92($s0)
    addiu $v0, $zero, 0x1
    bne $a0, $v0, .L800A5374
     nop
    lh $v1, 0x70($s0)
    nop
    beq $v1, $a0, .L800A536C
     addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A5398
     addiu $v0, $zero, 0x3
    j .L800A5398
     addiu $v0, $zero, 0x4
.L800A536C:
    j .L800A5398
     addiu $v0, $zero, 0x2
.L800A5374:
    lh $v1, 0x70($s0)
    addiu $v0, $zero, 0x1
    beq $v1, $v0, .L800A5394
     addiu $v0, $zero, 0x6
    beq $v1, $v0, .L800A5398
     addiu $v0, $zero, 0x4
    j .L800A5398
     addiu $v0, $zero, 0x3
.L800A5394:
    addiu $v0, $zero, 0x2
.L800A5398:
    sh $v0, 0x80($s0)
    addiu $v0, $zero, 0x100
    sh $v0, 0x76($s0)
.L800A53A4:
    lhu $v0, 0x72($s0)
    lhu $v1, 0x76($s0)
    lh $a0, 0x92($s0)
    lh $a1, 0x80($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x72($s0)
    lhu $v0, 0x74($s0)
    lhu $v1, 0x76($s0)
    lhu $a2, 0x72($s0)
    addu $v0, $v0, $v1
    sll $v1, $a0, 3
    sh $v0, 0x74($s0)
    lui $v0, %hi(race_models)
    lw $v0, %lo(race_models)($v0)
    addu $v1, $v1, $a0
    lw $v0, 0x4($v0)
    sll $v1, $v1, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x1A($v0)
    lw $a0, 0x1C($v0)
    sll $v0, $a1, 4
    addu $a0, $a0, $v1
    sll $v1, $a2, 16
    sra $v1, $v1, 24
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A543C
     addu $a0, $a1, $zero
    lh $v0, 0x78($s0)
    nop
    beq $v0, $a1, .L800A5438
     andi $v0, $a2, 0xFF
    sh $a0, 0x78($s0)
    j .L800A543C
     sh $zero, 0x72($s0)
.L800A5438:
    sh $v0, 0x72($s0)
.L800A543C:
    addu $s6, $zero, $zero
    lui $s7, %hi(sound_command)
    addiu $s7, $s7, %lo(sound_command)
    lhu $t1, 0x30($sp)
    addu $fp, $zero, $zero
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    sll $t1, $v0, 2
    sw $v0, 0x40($sp)
    sw $t1, 0x48($sp)
.L800A5464:
    lw $t1, 0x40($sp)
    nop
    beq $s6, $t1, .L800A57B8
     nop
    lui $v0, %hi(racers)
    addiu $v0, $v0, %lo(racers)
    addu $s1, $fp, $v0
    lh $v1, 0x10($s0)
    lh $v0, 0x10($s1)
    nop
    subu $s5, $v1, $v0
    mult $s5, $s5
    lh $v0, 0x14($s0)
    lh $v1, 0x14($s1)
    mflo $a0
    subu $v0, $v0, $v1
    nop
    mult $v0, $v0
    mflo $v1
    jal SquareRoot0
     addu $a0, $a0, $v1
    addu $s5, $v0, $zero
    slti $v0, $s5, 0x96
    beq $v0, $zero, .L800A5798
     nop
    lh $v0, 0x7E($s1)
    nop
    beq $v0, $zero, .L800A54EC
     nop
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x4($s1)
    addiu $v0, $zero, 0xA
    sh $v0, 0x4($s0)
.L800A54EC:
    lh $v0, 0x4($s1)
    nop
    beq $v0, $zero, .L800A57B8
     nop
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A57B8
     lui $t1, 0x8
    lh $v0, 0x10($s0)
    lh $v1, 0x10($s1)
    sw $zero, 0x1C($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x14($s0)
    lh $v1, 0x14($s1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x4($s1)
    nop
    div $zero, $t1, $v0
    bne $v0, $zero, .L800A554C
     nop
    break 7
.L800A554C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A5564
     lui $at, 0x8000
    bne $t1, $at, .L800A5564
     nop
    break 6
.L800A5564:
    mflo $s2
    addiu $a0, $sp, 0x18
    jal func_80039EC4
     addu $a1, $a0, $zero
    lui $t1, 0x8
    lh $a0, 0x18($sp)
    lh $v0, 0x4($s0)
    lh $a1, 0x20($sp)
    div $zero, $t1, $v0
    bne $v0, $zero, .L800A5594
     nop
    break 7
.L800A5594:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A55AC
     lui $at, 0x8000
    bne $t1, $at, .L800A55AC
     nop
    break 6
.L800A55AC:
    mflo $s3
    jal GetRaceDirectionAngle
     nop
    sll $v0, $v0, 16
    lh $v1, 0x92($s0)
    nop
    bne $v1, $zero, .L800A5648
     sra $s4, $v0, 16
    lh $v0, 0x94($s0)
    nop
    bgez $v0, .L800A5648
     addiu $v0, $zero, 0x1E
    sh $v0, 0x94($s0)
    lw $t1, 0x48($sp)
    lui $at, %hi(racer_depths)
    addu $at, $at, $t1
    lw $v1, %lo(racer_depths)($at)
    addiu $v0, $zero, 0xA3
    sh $v0, 0x0($s7)
    addiu $v0, $zero, 0x7F
    sra $v1, $v1, 5
    subu $v0, $v0, $v1
    jal RunSoundCommand
     sw $v0, 0x4($s7)
    addiu $v0, $zero, 0x2B
    sh $v0, 0x0($s7)
    lhu $v0, 0x7C($s0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal func_80042BE0
     sw $v1, 0x4($s7)
    andi $v0, $v0, 0x1
    addiu $v0, $v0, 0x114
    jal RunSoundCommand
     sw $v0, 0x8($s7)
.L800A5648:
    beq $s2, $zero, .L800A5708
     nop
    jal rsin
     addu $a0, $s4, $zero
    div $zero, $v0, $s2
    bne $s2, $zero, .L800A5668
     nop
    break 7
.L800A5668:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L800A5680
     lui $at, 0x8000
    bne $v0, $at, .L800A5680
     nop
    break 6
.L800A5680:
    mflo $v0
    lhu $v1, 0x10($s0)
    addu $a0, $s4, $zero
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x10($s0)
    subu $v0, $zero, $v0
    div $zero, $v0, $s2
    bne $s2, $zero, .L800A56AC
     nop
    break 7
.L800A56AC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L800A56C4
     lui $at, 0x8000
    bne $v0, $at, .L800A56C4
     nop
    break 6
.L800A56C4:
    mflo $v0
    lhu $v1, 0x14($s0)
    lh $a0, 0x4($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x14($s0)
    bgez $a0, .L800A56E4
     addu $v1, $a0, $zero
    addiu $a0, $a0, 0x7
.L800A56E4:
    sra $v0, $a0, 3
    subu $v0, $v1, $v0
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L800A5708
     addiu $v0, $zero, 0x64
    sh $v0, 0x4($s0)
.L800A5708:
    beq $s3, $zero, .L800A5798
     nop
    jal rsin
     addu $a0, $s4, $zero
    div $zero, $v0, $s3
    bne $s3, $zero, .L800A5728
     nop
    break 7
.L800A5728:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L800A5740
     lui $at, 0x8000
    bne $v0, $at, .L800A5740
     nop
    break 6
.L800A5740:
    mflo $v0
    lhu $v1, 0x10($s1)
    addu $a0, $s4, $zero
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x10($s1)
    subu $v0, $zero, $v0
    div $zero, $v0, $s3
    bne $s3, $zero, .L800A576C
     nop
    break 7
.L800A576C:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L800A5784
     lui $at, 0x8000
    bne $v0, $at, .L800A5784
     nop
    break 6
.L800A5784:
    mflo $v0
    lhu $v1, 0x14($s1)
    nop
    subu $v1, $v1, $v0
    sh $v1, 0x14($s1)
.L800A5798:
    lh $v1, 0x4C($s0)
    addiu $v0, $zero, 0x2
    bne $v1, $v0, .L800A57B8
     slti $v0, $s5, 0xAA
    beq $v0, $zero, .L800A57B8
     nop
    jal func_80042BE0
     nop
.L800A57B8:
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x6
    bne $v0, $zero, .L800A5464
     addiu $fp, $fp, 0xA4
    addiu $v0, $s0, 0x10
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $t1, 0x30($sp)
    lui $v1, %hi(racers_seen)
    addiu $v1, $v1, %lo(racers_seen)
    sll $v0, $t1, 16
    sra $t0, $v0, 14
    addu $a3, $t0, $v1
    addiu $v0, $sp, 0x28
    sw $zero, 0x0($a3)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x28($sp)
    nop
    bltz $v0, .L800A5990
     addiu $v0, $sp, 0x10
    swc2 $14, 0x0($v0)
    addiu $v0, $sp, 0x2C
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $v0, 0x2C($sp)
    nop
    slti $v0, $v0, 0x898
    beq $v0, $zero, .L800A5990
     nop
    lhu $v0, 0x10($sp)
    nop
    addiu $v0, $v0, 0x13
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x171
    beq $v0, $zero, .L800A5990
     nop
    lhu $v0, 0x12($sp)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x12B
    beq $v0, $zero, .L800A5990
     nop
    lui $a2, %hi(race_models)
    addiu $a2, $a2, %lo(race_models)
    lhu $v1, 0x32($s0)
    lh $a0, 0x92($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 20
    subu $v1, $zero, $v1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    lw $a0, 0x0($a2)
    sll $v0, $v0, 2
    lw $a1, 0x4($a0)
    lh $a0, 0x90($s0)
    addu $v0, $v0, $a1
    sb $v1, 0x6($v0)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sb $v1, 0x6($v0)
    lh $v1, 0x92($s0)
    lw $a2, 0x0($a2)
    lh $a1, 0x10($s0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $a0, 0x4($a2)
    lh $v1, 0x90($s0)
    addu $v0, $v0, $a0
    sw $a1, 0x8($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $a1, 0x8($v0)
    lh $v1, 0x92($s0)
    lw $a0, 0x4($a2)
    lh $a1, 0x12($s0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lh $v1, 0x90($s0)
    addu $v0, $v0, $a0
    sw $a1, 0xC($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $a1, 0xC($v0)
    lh $v1, 0x92($s0)
    lw $a0, 0x4($a2)
    lh $a1, 0x14($s0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lh $v1, 0x90($s0)
    addu $v0, $v0, $a0
    sw $a1, 0x10($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $a1, 0x10($v0)
    lw $v1, 0x2C($sp)
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($a3)
    lui $at, %hi(racer_depths)
    addu $at, $at, $t0
    sw $v1, %lo(racer_depths)($at)
.L800A5990:
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine chocobo 800A59C4 RunRacer
# WHAT IT DOES: runs one racer for one frame: what speed and lane it wants, where that takes it and whether it is in.
# HOW: the step of the course it is on is the first whose line it has not crossed. When it comes to a new one it thinks:
#      its tactic changes the speed it wants and when it sprints, both of which cost stamina, and a row of the course's hints
#      gives its lane. The player does the same with the buttons: faster, slower, sprint, left and right. Bad ground, a lack
#      of stamina and a leading rank slow it down. When it has not crossed a line for 16 frames it is put back on the course.
#      Ten steps before the end it takes the next free place. Last it turns towards its aim, moves, and takes on the height of
#      the ground.
# Entry: the number of the racer. Exit: nothing; the winner, the second place and the spurt have globals of their own.
.section .text.RunRacer, "ax", @progbits
.globl RunRacer
RunRacer:
    addiu $sp, $sp, -0xE0
    lui $a1, %hi(racers)
    addiu $a1, $a1, %lo(racers)
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $s1, 0xBC($sp)
    addu $s1, $v0, $a1
    sw $ra, 0xD8($sp)
    sw $s7, 0xD4($sp)
    sw $s6, 0xD0($sp)
    sw $s5, 0xCC($sp)
    sw $s4, 0xC8($sp)
    sw $s3, 0xC4($sp)
    sw $s2, 0xC0($sp)
    sw $s0, 0xB8($sp)
    lh $v0, 0x7E($s1)
    nop
    beq $v0, $zero, .L800A5A9C
     addu $s6, $a0, $zero
    lh $v1, 0x70($s1)
    lh $a0, 0x4($s1)
    addiu $v1, $v1, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a1, $v0, 4
    bgez $a0, .L800A5A48
     addu $v1, $a0, $zero
    addiu $a0, $a0, 0x3F
.L800A5A48:
    sra $v0, $a0, 6
    addu $v0, $a1, $v0
    subu $v0, $v1, $v0
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L800A5A74
     addiu $v0, $zero, 0x2
    j .L800A5A9C
     sh $zero, 0x4($s1)
.L800A5A74:
    lh $v1, 0x4C($s1)
    sh $zero, 0x80($s1)
    bne $v1, $v0, .L800A5A9C
     sh $zero, 0x48($s1)
    lhu $v0, 0x4($s1)
    addiu $v1, $zero, 0x1
    sh $zero, 0x72($s1)
    sh $v1, 0x80($s1)
    addiu $v0, $v0, -0x32
    sh $v0, 0x4($s1)
.L800A5A9C:
    lui $s0, %hi(course_segments)
    addiu $s0, $s0, %lo(course_segments)
    lh $v1, 0x2($s1)
    lh $s7, 0x4($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $a2, $v1, $v0
    lh $v0, 0x8($a2)
    lh $v1, 0x0($a2)
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0xC($a2)
    lh $v1, 0x4($a2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x10($s1)
    lh $v1, 0x0($a2)
    addiu $a1, $sp, 0x20
    sw $zero, 0x24($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x14($s1)
    lh $v1, 0x4($a2)
    addu $a2, $a0, $zero
    subu $v0, $v0, $v1
    jal OuterProduct12
     sw $v0, 0x28($sp)
    lw $v0, 0x14($sp)
    nop
    bltz $v0, .L800A6ADC
     addiu $v1, $zero, 0x100
    lh $v0, 0x0($s1)
    nop
    addiu $s3, $v0, 0x14
    addiu $s0, $v0, -0x5
    slt $v0, $s0, $s3
    beq $v0, $zero, .L800A5C10
     sh $zero, 0x84($s1)
.L800A5B44:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s0, $v1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A5B64
     nop
    break 7
.L800A5B64:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5B7C
     lui $at, 0x8000
    bne $v0, $at, .L800A5B7C
     nop
    break 6
.L800A5B7C:
    mfhi $s2
    lui $v1, %hi(course_segments)
    lw $v1, %lo(course_segments)($v1)
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    addu $a2, $v1, $v0
    lh $v0, 0x8($a2)
    lh $v1, 0x0($a2)
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0xC($a2)
    lh $v1, 0x4($a2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x10($s1)
    lh $v1, 0x0($a2)
    addiu $a1, $sp, 0x20
    sw $zero, 0x24($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x14($s1)
    lh $v1, 0x4($a2)
    addu $a2, $a0, $zero
    subu $v0, $v0, $v1
    jal OuterProduct12
     sw $v0, 0x28($sp)
    lw $v0, 0x14($sp)
    nop
    bltz $v0, .L800A5C10
     nop
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L800A5B44
     nop
.L800A5C10:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s2, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A5C38
     nop
    break 7
.L800A5C38:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5C50
     lui $at, 0x8000
    bne $v0, $at, .L800A5C50
     nop
    break 6
.L800A5C50:
    mfhi $v1
    lhu $v0, 0x2($s1)
    nop
    sh $v0, 0x0($s1)
    sll $v0, $s6, 16
    bne $v0, $zero, .L800A5C90
     sh $v1, 0x2($s1)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A5C90
     nop
    lh $v0, 0x60($s1)
    nop
    beq $v0, $zero, .L800A5FB0
     nop
.L800A5C90:
    jal func_80042BE0
     nop
    slti $v0, $v0, 0x1388
    beq $v0, $zero, .L800A5F8C
     addiu $v0, $zero, 0x1
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A5DD0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A5CCC
     nop
    beq $v1, $zero, .L800A5D24
     addu $s0, $zero, $zero
    j .L800A5F10
     nop
.L800A5CCC:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A5E70
     addiu $v0, $zero, 0x3
    bne $v1, $v0, .L800A5F10
     nop
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5D24
     addu $s0, $zero, $zero
    lh $v0, 0x7C($s1)
    lh $a0, 0x96($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A5D18
     nop
    addiu $v0, $v0, 0x7
.L800A5D18:
    sra $v0, $v0, 3
    sh $v0, 0x7C($s1)
    addu $s0, $zero, $zero
.L800A5D24:
    lui $a0, %hi(racers)
    addiu $a0, $a0, %lo(racers)
    addu $v1, $a0, $zero
.L800A5D30:
    lh $v0, 0x82($v1)
    nop
    beq $v0, $zero, .L800A5D54
     sll $v0, $s6, 16
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800A5D30
     addiu $v1, $v1, 0xA4
    sll $v0, $s6, 16
.L800A5D54:
    sra $v0, $v0, 16
    beq $s0, $v0, .L800A5F10
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lh $v0, 0x82($v0)
    lh $v1, 0x82($s1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x1F
    beq $v0, $zero, .L800A5F0C
     addiu $v0, $zero, 0xA
    lh $v1, 0x56($s1)
    lh $a0, 0x4E($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bgez $v0, .L800A5DAC
     nop
    addiu $v0, $v0, 0x3
.L800A5DAC:
    sra $v0, $v0, 2
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A5F0C
     addiu $v0, $zero, -0x5
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A5E68
     addiu $v0, $zero, 0x3
    j .L800A5F10
     sh $v0, 0x5A($s1)
.L800A5DD0:
    sll $v0, $s6, 16
    lui $v1, %hi(last_racer)
    lw $v1, %lo(last_racer)($v1)
    sra $v0, $v0, 16
    bne $v1, $v0, .L800A5E0C
     nop
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A5F10
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x28
    j .L800A5F10
     sh $v0, 0x48($s1)
.L800A5E0C:
    lh $a0, 0x56($s1)
    lh $a1, 0x4E($s1)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    bgez $v0, .L800A5E28
     nop
    addiu $v0, $v0, 0x3
.L800A5E28:
    sra $v0, $v0, 2
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800A5F0C
     addiu $v0, $zero, -0x5
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $t1
    sra $v0, $t1, 2
    subu $v0, $v0, $v1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800A5F0C
     addiu $v0, $zero, 0x3
.L800A5E68:
    j .L800A5F10
     sh $zero, 0x5A($s1)
.L800A5E70:
    lui $v1, 0x5555
    lw $v0, 0x6C($s1)
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v0, $v0, 31
    lw $v1, 0x68($s1)
    mfhi $t1
    subu $v0, $t1, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5ECC
     addiu $a0, $zero, 0x14
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A5F10
     sh $a0, 0x5A($s1)
    lh $v0, 0x9A($s1)
    nop
    beq $v0, $zero, .L800A5F10
     addiu $v0, $zero, 0xA
    j .L800A5F10
     sh $v0, 0x48($s1)
.L800A5ECC:
    lui $a0, 0x38E3
    lh $v1, 0x56($s1)
    ori $a0, $a0, 0x8E39
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    mult $v0, $a0
    sra $v0, $v0, 31
    lh $a0, 0x4E($s1)
    mfhi $t1
    sra $v1, $t1, 1
    subu $v1, $v1, $v0
    slt $v1, $v1, $a0
    bne $v1, $zero, .L800A5F0C
     addiu $v0, $zero, -0xA
    addiu $v0, $zero, 0x2
.L800A5F0C:
    sh $v0, 0x5A($s1)
.L800A5F10:
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5F8C
     addiu $v0, $zero, 0x2
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A5F8C
     nop
    lh $v0, 0x9A($s1)
    nop
    beq $v0, $zero, .L800A5F4C
     addiu $v0, $zero, 0x32
    sh $v0, 0x48($s1)
.L800A5F4C:
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A5F64
     addiu $v0, $zero, -0x1
    lui $at, %hi(spurt_has_begun)
    sw $v0, %lo(spurt_has_begun)($at)
.L800A5F64:
    lh $v0, 0x7C($s1)
    lh $a0, 0x96($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A5F84
     nop
    addiu $v0, $v0, 0x7
.L800A5F84:
    sra $v0, $v0, 3
    sh $v0, 0x7C($s1)
.L800A5F8C:
    lh $v0, 0x4A($s1)
    lh $v1, 0x7C($s1)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    j .L800A6060
     sh $v0, 0x4A($s1)
.L800A5FB0:
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5FE0
     nop
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A5FE0
     addiu $v0, $zero, -0x1
    lui $at, %hi(spurt_has_begun)
    sw $v0, %lo(spurt_has_begun)($at)
.L800A5FE0:
    lw $v0, 0x68($s1)
    nop
    blez $v0, .L800A6060
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A6060
     nop
    lui $v1, %hi(race_buttons)
    addiu $v1, $v1, %lo(race_buttons)
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A6020
     addiu $v0, $zero, 0x2
    sh $v0, 0x5A($s1)
.L800A6020:
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A6038
     addiu $v0, $zero, -0x2
    sh $v0, 0x5A($s1)
.L800A6038:
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A6060
     nop
    lw $v0, 0x68($s1)
    nop
    blez $v0, .L800A6060
     addiu $v0, $zero, 0x2
    sh $v0, 0x48($s1)
.L800A6060:
    jal func_80042BE0
     nop
    lh $v1, 0x62($s1)
    andi $v0, $v0, 0x3F
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A616C
     nop
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A617C
     lui $v0, 0x51EB
    lh $a1, 0x4E($s1)
    lh $v1, 0x5A($s1)
    nop
    mult $a1, $v1
    mflo $v1
    ori $v0, $v0, 0x851F
    nop
    mult $v1, $v0
    lh $a0, 0x56($s1)
    nop
    sll $v0, $a0, 2
    addu $a0, $v0, $a0
    sra $v1, $v1, 31
    mfhi $t1
    sra $v0, $t1, 5
    subu $v0, $v0, $v1
    addu $v0, $a1, $v0
    bgez $a0, .L800A60DC
     sh $v0, 0x4E($s1)
    addiu $a0, $a0, 0x3
.L800A60DC:
    sra $s0, $a0, 2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800A60F8
     nop
    sh $s0, 0x4E($s1)
.L800A60F8:
    lw $v0, 0x68($s1)
    nop
    bgez $v0, .L800A6114
     nop
    lhu $v0, 0x56($s1)
    nop
    sh $v0, 0x4E($s1)
.L800A6114:
    lh $a0, 0x4E($s1)
    lh $v1, 0x56($s1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A6148
     subu $v1, $a0, $v1
    bgez $v1, .L800A6138
     nop
    addiu $v1, $v1, 0x7F
.L800A6138:
    lw $v0, 0x68($s1)
    sra $v1, $v1, 7
    subu $v0, $v0, $v1
    sw $v0, 0x68($s1)
.L800A6148:
    lh $v1, 0x5A($s1)
    nop
    blez $v1, .L800A6160
     addu $v0, $v1, $zero
    j .L800A6168
     addiu $v0, $v0, -0x1
.L800A6160:
    bgez $v1, .L800A616C
     addiu $v0, $v0, 0x1
.L800A6168:
    sh $v0, 0x5A($s1)
.L800A616C:
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A6228
     nop
.L800A617C:
    lhu $v0, 0x48($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x48($s1)
    sll $v0, $v0, 16
    bgez $v0, .L800A619C
     lui $v0, 0x1B4E
    sh $zero, 0x48($s1)
.L800A619C:
    lw $a0, 0x6C($s1)
    ori $v0, $v0, 0x81B5
    mult $a0, $v0
    sra $a0, $a0, 31
    lw $v0, 0x68($s1)
    mfhi $t1
    sra $v1, $t1, 5
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bgtz $v0, .L800A61D0
     sw $v0, 0x68($s1)
    sh $zero, 0x48($s1)
    sw $zero, 0x68($s1)
.L800A61D0:
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A61E8
     addiu $v0, $zero, 0x1
    j .L800A61EC
     sh $zero, 0x80($s1)
.L800A61E8:
    sh $v0, 0x80($s1)
.L800A61EC:
    lh $v0, 0xA0($s1)
    nop
    beq $v0, $zero, .L800A621C
     nop
    lui $v0, %hi(frames_since_start)
    lw $v0, %lo(frames_since_start)($v0)
    nop
    slti $v0, $v0, 0x96
    beq $v0, $zero, .L800A621C
     addiu $v0, $zero, 0x157C
    j .L800A6280
     sh $v0, 0x54($s1)
.L800A621C:
    lhu $v0, 0x58($s1)
    j .L800A6280
     sh $v0, 0x54($s1)
.L800A6228:
    lh $v0, 0xA2($s1)
    nop
    beq $v0, $zero, .L800A6244
     nop
    lhu $v0, 0x56($s1)
    j .L800A6280
     sh $v0, 0x54($s1)
.L800A6244:
    lh $v1, 0x4E($s1)
    lh $a0, 0x54($s1)
    lh $v0, 0x5E($s1)
    subu $v1, $v1, $a0
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $t1
    sra $v0, $t1, 5
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x54($s1)
.L800A6280:
    lh $v0, 0x82($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800A62CC
     addiu $v0, $zero, 0x1
    lh $v1, 0x4C($s1)
    nop
    bne $v1, $v0, .L800A62CC
     lui $a0, 0x6666
    lh $v1, 0x54($s1)
    ori $a0, $a0, 0x6667
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    mult $v0, $a0
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 2
    subu $v1, $v1, $v0
    sh $v1, 0x54($s1)
.L800A62CC:
    lh $v0, 0x60($s1)
    nop
    bne $v0, $zero, .L800A6480
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A6480
     nop
    jal func_80042BE0
     nop
    lh $v1, 0x62($s1)
    andi $v0, $v0, 0x3F
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A638C
     nop
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A6348
     addu $v0, $v1, $zero
    bgez $v0, .L800A6330
     nop
    addiu $v0, $v0, 0x1F
.L800A6330:
    sra $v0, $v0, 5
    lhu $v1, 0x66($s1)
    lhu $a0, 0x7C($s1)
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x7C($s1)
.L800A6348:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A638C
     nop
    lh $v0, 0x62($s1)
    nop
    bgez $v0, .L800A6374
     nop
    addiu $v0, $v0, 0x1F
.L800A6374:
    sra $v0, $v0, 5
    lhu $v1, 0x66($s1)
    lhu $a0, 0x7C($s1)
    addu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sh $a0, 0x7C($s1)
.L800A638C:
    lui $v0, %hi(race_buttons)
    lhu $v0, %lo(race_buttons)($v0)
    nop
    beq $v0, $zero, .L800A65C4
     nop
    lh $s0, 0x62($s1)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x1F
    slt $s0, $s0, $v0
    beq $s0, $zero, .L800A65C4
     nop
    lhu $v0, 0x62($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v0, $zero, 0x19
    jal func_80042BE0
     subu $s0, $v0, $v1
    andi $v0, $v0, 0x3
    addiu $v0, $v0, -0x1
    mult $v0, $s0
    lhu $v0, 0x7C($s1)
    lw $v1, 0x68($s1)
    mflo $t1
    addu $v0, $v0, $t1
    blez $v1, .L800A65C4
     sh $v0, 0x7C($s1)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L800A65C4
     lui $v0, 0x1062
    lw $a0, 0x6C($s1)
    ori $v0, $v0, 0x4DD3
    mult $a0, $v0
    sra $a0, $a0, 31
    lw $v0, 0x68($s1)
    mfhi $t1
    sra $v1, $t1, 5
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    lh $v1, 0x4C($s1)
    sw $v0, 0x68($s1)
    addiu $v0, $zero, 0x2
    bne $v1, $v0, .L800A645C
     addiu $v0, $zero, 0xA
    j .L800A65C4
     sh $v0, 0x48($s1)
.L800A645C:
    lh $v0, 0x4($s1)
    nop
    bgez $v0, .L800A6470
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0x3
.L800A6470:
    sra $v0, $v0, 2
    subu $v0, $v1, $v0
    j .L800A65C4
     sh $v0, 0x4($s1)
.L800A6480:
    lh $v0, 0x0($s1)
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    lh $a0, 0x52($s1)
    lw $v1, 0x34($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lbu $s0, 0x0($v0)
    lh $v0, 0x7C($s1)
    nop
    subu $s0, $s0, $v0
    bgez $s0, .L800A64D8
     subu $v0, $zero, $s0
    lh $v1, 0x66($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A64F8
     addu $s3, $zero, $zero
    lh $v0, 0x50($s1)
    j .L800A64F8
     subu $s0, $v0, $v1
.L800A64D8:
    lh $v1, 0x66($s1)
    nop
    slt $v0, $v1, $s0
    beq $v0, $zero, .L800A64F8
     addu $s3, $zero, $zero
    lh $v0, 0x50($s1)
    nop
    addu $s0, $v1, $v0
.L800A64F8:
    sll $v0, $s6, 16
    sra $s5, $v0, 16
    addu $s4, $zero, $zero
.L800A6504:
    beq $s3, $s5, .L800A65A4
     nop
    lui $v0, %hi(racers)
    addiu $v0, $v0, %lo(racers)
    addu $a0, $s4, $v0
    lh $v1, 0x0($s1)
    lh $v0, 0x0($a0)
    nop
    subu $s2, $v1, $v0
    bgez $s2, .L800A6534
     addu $v0, $s2, $zero
    subu $v0, $zero, $s2
.L800A6534:
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800A65A4
     nop
    lh $v1, 0x7C($s1)
    lh $v0, 0x7C($a0)
    nop
    subu $s2, $v1, $v0
    bgez $s2, .L800A655C
     addu $v0, $s2, $zero
    subu $v0, $zero, $s2
.L800A655C:
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A657C
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x1F
    beq $v0, $zero, .L800A658C
     nop
.L800A657C:
    lh $v0, 0x7E($s1)
    nop
    beq $v0, $zero, .L800A65A4
     nop
.L800A658C:
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x7
    addiu $v0, $v0, -0x3
    sll $v0, $v0, 4
    addu $s0, $s0, $v0
.L800A65A4:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L800A6504
     addiu $s4, $s4, 0xA4
    lhu $v0, 0x7C($s1)
    nop
    addu $v0, $v0, $s0
    sh $v0, 0x7C($s1)
.L800A65C4:
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A668C
     nop
    lh $v0, 0x0($s1)
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    lh $a0, 0x52($s1)
    lw $v1, 0x34($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lb $v0, 0x4($v0)
    lh $v1, 0x54($s1)
    nop
    mult $v0, $v1
    mflo $v0
    bgez $v0, .L800A6614
     addu $a0, $v1, $zero
    addiu $v0, $v0, 0x3FF
.L800A6614:
    sra $v1, $v0, 10
    lw $v0, 0x68($s1)
    addu $a0, $a0, $v1
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800A6658
     sh $a0, 0x4($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A6640
     nop
    addiu $v0, $v0, 0x3
.L800A6640:
    sra $v0, $v0, 2
    subu $v0, $a0, $v0
    sh $v0, 0x4($s1)
    addiu $v0, $zero, 0x5
    j .L800A668C
     sh $v0, 0x80($s1)
.L800A6658:
    sll $v0, $s6, 16
    lui $v1, %hi(last_racer)
    lw $v1, %lo(last_racer)($v1)
    sra $v0, $v0, 16
    bne $v1, $v0, .L800A668C
     sll $v0, $a0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A6680
     nop
    addiu $v0, $v0, 0x7
.L800A6680:
    sra $v0, $v0, 3
    addu $v0, $a0, $v0
    sh $v0, 0x4($s1)
.L800A668C:
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A676C
     nop
    lh $a0, 0x82($s1)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800A676C
     addiu $v0, $zero, 0x2
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A6714
     nop
    lh $v0, 0x0($s1)
    lh $v1, 0x98($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A676C
     addiu $v0, $a0, 0x7
    lh $v1, 0x4($s1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A66F0
     nop
    break 7
.L800A66F0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A6708
     lui $at, 0x8000
    bne $v1, $at, .L800A6708
     nop
    break 6
.L800A6708:
    mflo $v0
    j .L800A6768
     subu $v1, $v1, $v0
.L800A6714:
    lh $v0, 0x0($s1)
    lh $v1, 0x98($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A676C
     addiu $v0, $a0, 0x8
    lh $v1, 0x4($s1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A6744
     nop
    break 7
.L800A6744:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A675C
     lui $at, 0x8000
    bne $v1, $at, .L800A675C
     nop
    break 6
.L800A675C:
    mflo $v0
    nop
    subu $v1, $v1, $v0
.L800A6768:
    sh $v1, 0x4($s1)
.L800A676C:
    lh $v1, 0x0($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(course_segments)
    lw $v1, %lo(course_segments)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v1, 0x86($s1)
    lb $v0, 0x13($v0)
    nop
    and $s0, $v1, $v0
    beq $s0, $zero, .L800A67CC
     nop
    lh $v0, 0x4($s1)
    nop
    mult $v0, $s0
    mflo $v1
    bgez $v1, .L800A67C0
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L800A67C0:
    sra $v0, $v1, 2
    subu $v0, $a0, $v0
    sh $v0, 0x4($s1)
.L800A67CC:
    lh $v1, 0x7C($s1)
    nop
    slti $v0, $v1, 0xD9
    bne $v0, $zero, .L800A67E8
     slti $v0, $v1, 0x30
    j .L800A67F0
     addiu $v0, $zero, 0xD8
.L800A67E8:
    beq $v0, $zero, .L800A67F4
     addiu $v0, $zero, 0x30
.L800A67F0:
    sh $v0, 0x7C($s1)
.L800A67F4:
    lh $v1, 0x2($s1)
    lui $t0, %hi(course_segments)
    lw $t0, %lo(course_segments)($t0)
    lh $a0, 0x7C($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a1, $v0, $t0
    lh $v0, 0x0($a1)
    nop
    mult $v0, $a0
    lh $v1, 0x8($a1)
    mflo $a2
    addiu $v0, $zero, 0x100
    subu $a3, $v0, $a0
    mult $v1, $a3
    mflo $v1
    addu $v0, $a2, $v1
    bgez $v0, .L800A6848
     nop
    addiu $v0, $v0, 0xFF
.L800A6848:
    sra $v0, $v0, 8
    sh $v0, 0x28($s1)
    lh $v1, 0x2($a1)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xA($a1)
    nop
    mult $v0, $a3
    mflo $t2
    addu $v0, $v1, $t2
    bgez $v0, .L800A6884
     nop
    addiu $v0, $v0, 0xFF
.L800A6884:
    sra $v0, $v0, 8
    sh $v0, 0x2A($s1)
    lh $v1, 0x4($a1)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xC($a1)
    nop
    mult $v0, $a3
    mflo $t2
    addu $a0, $v1, $t2
    bgez $a0, .L800A68C0
     nop
    addiu $a0, $a0, 0xFF
.L800A68C0:
    lh $v0, 0x2($s1)
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    addiu $v0, $v0, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A68E0
     nop
    break 7
.L800A68E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A68F8
     lui $at, 0x8000
    bne $v0, $at, .L800A68F8
     nop
    break 6
.L800A68F8:
    mfhi $v1
    sra $v0, $a0, 8
    sh $v0, 0x2C($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $v0, $t0
    lh $v1, 0x0($a0)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0x8($a0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A694C
     sra $a1, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $a1, $v0, 8
.L800A694C:
    sw $a1, 0x50($sp)
    lh $v1, 0x2($a0)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xA($a0)
    nop
    mult $v0, $a3
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A6984
     nop
    addiu $v0, $v0, 0xFF
.L800A6984:
    sra $v0, $v0, 8
    sw $v0, 0x54($sp)
    lh $v1, 0x4($a0)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xC($a0)
    nop
    mult $v0, $a3
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A69C4
     sra $v1, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $v1, $v0, 8
.L800A69C4:
    sw $v1, 0x58($sp)
    lh $v0, 0x10($s1)
    addiu $a0, $sp, 0x40
    sw $zero, 0x44($sp)
    subu $v0, $a1, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x14($s1)
    addu $a1, $a0, $zero
    subu $v1, $v1, $v0
    jal func_80039EC4
     sw $v1, 0x48($sp)
    lh $a0, 0x40($sp)
    lh $a1, 0x48($sp)
    jal GetRaceDirectionAngle
     nop
    lh $v1, 0x0($s1)
    lui $s0, %hi(course_segments)
    addiu $s0, $s0, %lo(course_segments)
    sh $v0, 0x3A($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lb $a0, 0x10($v0)
    nop
    beq $a0, $zero, .L800A6AA0
     nop
    sll $a1, $s6, 16
    jal StartRaceCamera
     sra $a1, $a1, 16
    lh $v1, 0x0($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sb $zero, -0x8($v0)
    lh $v1, 0x0($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sb $zero, 0x10($v0)
    lh $v1, 0x0($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sb $zero, 0x28($v0)
.L800A6AA0:
    lh $v0, 0x0($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, 0x0($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lh $a0, 0xE($v1)
    nop
    beq $a0, $zero, .L800A6D7C
     nop
    jal StartCourseModel
     nop
    j .L800A6D7C
     nop
.L800A6ADC:
    lhu $v0, 0x84($s1)
    lh $a0, 0x7C($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800A6D7C
     subu $a2, $v1, $a0
    lui $v0, %hi(race_has_started)
    lw $v0, %lo(race_has_started)($v0)
    nop
    beq $v0, $zero, .L800A6D7C
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A6D7C
     nop
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, 0x2
    sh $v0, 0x2($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $a1, 0x0($s0)
    lh $v1, 0x7C($s1)
    addu $v0, $v0, $a1
    lh $a0, 0x0($v0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0x8($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6B8C
     nop
    addiu $v0, $v0, 0xFF
.L800A6B8C:
    lh $v1, 0x0($s1)
    sra $v0, $v0, 8
    sh $v0, 0x10($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s1)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6BDC
     nop
    addiu $v0, $v0, 0xFF
.L800A6BDC:
    lh $v1, 0x0($s1)
    sra $v0, $v0, 8
    sh $v0, 0x12($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s1)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6C2C
     nop
    addiu $v0, $v0, 0xFF
.L800A6C2C:
    lh $v1, 0x2($s1)
    sra $v0, $v0, 8
    sh $v0, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x0($v0)
    lh $v1, 0x7C($s1)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0x8($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6C7C
     nop
    addiu $v0, $v0, 0xFF
.L800A6C7C:
    lh $v1, 0x2($s1)
    sra $v0, $v0, 8
    sh $v0, 0x28($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s1)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6CCC
     nop
    addiu $v0, $v0, 0xFF
.L800A6CCC:
    lh $v1, 0x2($s1)
    sra $v0, $v0, 8
    sh $v0, 0x2A($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s1)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A6D1C
     addiu $a0, $sp, 0x40
    addiu $v0, $v0, 0xFF
.L800A6D1C:
    lhu $v1, 0x56($s1)
    lh $a1, 0x28($s1)
    lh $a2, 0x10($s1)
    sra $v0, $v0, 8
    sh $v0, 0x2C($s1)
    sh $zero, 0x84($s1)
    subu $a1, $a1, $a2
    sh $v1, 0x4E($s1)
    sh $v1, 0x54($s1)
    sh $v1, 0x4($s1)
    sw $a1, 0x40($sp)
    sw $zero, 0x44($sp)
    lh $v0, 0x2C($s1)
    lh $v1, 0x14($s1)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x48($sp)
    lh $a0, 0x40($sp)
    lh $a1, 0x48($sp)
    jal GetRaceDirectionAngle
     nop
    sh $v0, 0x3A($s1)
    sh $v0, 0x32($s1)
.L800A6D7C:
    lui $v0, %hi(course_length)
    lw $v0, %lo(course_length)($v0)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, -0xA
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A6F2C
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A6F2C
     addiu $v0, $zero, -0x1
    lhu $v1, 0x40($s1)
    lhu $a0, 0x42($s1)
    lhu $a1, 0x44($s1)
    sh $v0, 0x7E($s1)
    sh $v1, 0x28($s1)
    sh $a0, 0x2A($s1)
    sh $a1, 0x2C($s1)
    lui $v0, %hi(D_800B7F98)
    lh $v0, %lo(D_800B7F98)($v0)
    nop
    blez $v0, .L800A6DDC
     addiu $s0, $zero, 0x1
    addiu $s0, $v0, 0x1
.L800A6DDC:
    lui $v1, %hi(D_800B803C)
    lh $v1, %lo(D_800B803C)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6DF8
     nop
    addiu $s0, $v1, 0x1
.L800A6DF8:
    lui $v1, %hi(D_800B80E0)
    lh $v1, %lo(D_800B80E0)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6E14
     nop
    addiu $s0, $v1, 0x1
.L800A6E14:
    lui $v1, %hi(D_800B8184)
    lh $v1, %lo(D_800B8184)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6E30
     nop
    addiu $s0, $v1, 0x1
.L800A6E30:
    lui $v1, %hi(D_800B8228)
    lh $v1, %lo(D_800B8228)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6E4C
     nop
    addiu $s0, $v1, 0x1
.L800A6E4C:
    lui $v1, %hi(D_800B82CC)
    lh $v1, %lo(D_800B82CC)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6E68
     addiu $v0, $zero, 0x1
    addiu $s0, $v1, 0x1
.L800A6E68:
    bne $s0, $v0, .L800A6EB4
     sh $s0, 0x70($s1)
    sll $v0, $s6, 16
    lui $v1, %hi(player_takes_part)
    lw $v1, %lo(player_takes_part)($v1)
    sra $v0, $v0, 16
    lui $at, %hi(winning_racer)
    sw $v0, %lo(winning_racer)($at)
    bne $v1, $zero, .L800A6EB8
     addiu $v0, $zero, 0x2
    addiu $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $v0, %hi(race_won_song)
    addiu $v0, $v0, %lo(race_won_song)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A6EB4:
    addiu $v0, $zero, 0x2
.L800A6EB8:
    bne $s0, $v0, .L800A6EC8
     addiu $v0, $zero, -0x1
    lui $at, %hi(second_place_taken)
    sw $v0, %lo(second_place_taken)($at)
.L800A6EC8:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A6F2C
     sll $v0, $s6, 16
    bne $v0, $zero, .L800A6F2C
     addiu $v0, $zero, 0x1
    lui $v1, %hi(D_800B7F98)
    lh $v1, %lo(D_800B7F98)($v1)
    nop
    bne $v1, $v0, .L800A6F08
     nop
    lui $v0, %hi(race_won_song)
    addiu $v0, $v0, %lo(race_won_song)
    j .L800A6F10
     nop
.L800A6F08:
    lui $v0, %hi(race_lost_song)
    addiu $v0, $v0, %lo(race_lost_song)
.L800A6F10:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    addiu $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800A6F2C:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, 0xBB9
    bne $v0, $zero, .L800A6F4C
     addiu $v0, $a0, -0x1000
    sh $v0, 0x32($s1)
.L800A6F4C:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, -0xBB8
    beq $v0, $zero, .L800A6F6C
     addiu $v0, $a0, 0x1000
    sh $v0, 0x32($s1)
.L800A6F6C:
    lh $v0, 0x32($s1)
    lh $a0, 0x3A($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    bgez $v1, .L800A6F8C
     nop
    addiu $v1, $v1, 0x3
.L800A6F8C:
    sra $v1, $v1, 2
    beq $s7, $zero, .L800A7050
     sh $v1, 0x32($s1)
    sll $a0, $v1, 16
    jal rsin
     sra $a0, $a0, 16
    mult $v0, $s7
    mflo $v1
    bgez $v1, .L800A6FB8
     nop
    addiu $v1, $v1, 0x3F
.L800A6FB8:
    sra $v1, $v1, 6
    lw $v0, 0x18($s1)
    lh $a0, 0x32($s1)
    addu $v0, $v0, $v1
    jal rcos
     sw $v0, 0x18($s1)
    subu $v0, $zero, $v0
    mult $v0, $s7
    mflo $v1
    bgez $v1, .L800A6FE8
     nop
    addiu $v1, $v1, 0x3F
.L800A6FE8:
    sra $v1, $v1, 6
    lw $v0, 0x20($s1)
    lw $a0, 0x18($s1)
    addu $v0, $v0, $v1
    bgez $a0, .L800A7004
     sw $v0, 0x20($s1)
    addiu $a0, $a0, 0xFFF
.L800A7004:
    sra $v1, $a0, 12
    lhu $v0, 0x10($s1)
    lw $a1, 0x20($s1)
    addu $v0, $v0, $v1
    bgez $a1, .L800A7020
     sh $v0, 0x10($s1)
    addiu $a1, $a1, 0xFFF
.L800A7020:
    lui $a0, 0x8000
    ori $a0, $a0, 0xFFF
    lhu $v0, 0x14($s1)
    sra $v1, $a1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    lw $v0, 0x18($s1)
    lw $v1, 0x20($s1)
    and $v0, $v0, $a0
    and $v1, $v1, $a0
    sw $v0, 0x18($s1)
    sw $v1, 0x20($s1)
.L800A7050:
    lui $s0, %hi(course_segments)
    addiu $s0, $s0, %lo(course_segments)
    lh $v1, 0x2($s1)
    lw $a3, 0x0($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x8($v0)
    lh $v0, 0x0($v0)
    nop
    subu $v1, $v1, $v0
    sw $v1, 0x10($sp)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0xA($v0)
    lh $v0, 0x2($v0)
    nop
    subu $v1, $v1, $v0
    sw $v1, 0x14($sp)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0xC($v0)
    lh $v0, 0x4($v0)
    nop
    subu $v1, $v1, $v0
    sw $v1, 0x18($sp)
    lh $v0, 0x2($s1)
    lh $a0, 0x0($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x0($v1)
    lh $v0, 0x0($v0)
    addiu $a1, $sp, 0x10
    subu $v1, $v1, $v0
    sw $v1, 0x20($sp)
    lh $v0, 0x2($s1)
    lh $a0, 0x0($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x2($v1)
    lh $v0, 0x2($v0)
    addiu $a0, $sp, 0x20
    subu $v1, $v1, $v0
    sw $v1, 0x24($sp)
    lh $v0, 0x2($s1)
    lh $a2, 0x0($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x4($v1)
    lh $v0, 0x4($v0)
    addiu $a2, $sp, 0x30
    subu $v1, $v1, $v0
    jal OuterProduct12
     sw $v1, 0x28($sp)
    lw $a2, 0x34($sp)
    nop
    beq $a2, $zero, .L800A7238
     nop
    lh $v1, 0x0($s1)
    lh $a0, 0x10($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v1, 0x0($v0)
    lw $a1, 0x30($sp)
    subu $v1, $v1, $a0
    mult $v1, $a1
    lh $v1, 0x4($v0)
    lh $a0, 0x14($s1)
    mflo $a3
    lw $a1, 0x38($sp)
    subu $v1, $v1, $a0
    mult $v1, $a1
    mflo $v1
    lh $v0, 0x2($v0)
    nop
    mult $a2, $v0
    mflo $t0
    addu $v0, $a3, $v1
    addu $v0, $v0, $t0
    div $zero, $v0, $a2
    bne $a2, $zero, .L800A7214
     nop
    break 7
.L800A7214:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A722C
     lui $at, 0x8000
    bne $v0, $at, .L800A722C
     nop
    break 6
.L800A722C:
    mflo $s0
    j .L800A723C
     nop
.L800A7238:
    lh $s0, 0x12($s1)
.L800A723C:
    lh $v0, 0xA($s1)
    nop
    addu $v0, $v0, $s0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x12($s1)
    sh $v0, 0xA($s1)
    lw $ra, 0xD8($sp)
    lw $s7, 0xD4($sp)
    lw $s6, 0xD0($sp)
    lw $s5, 0xCC($sp)
    lw $s4, 0xC8($sp)
    lw $s3, 0xC4($sp)
    lw $s2, 0xC0($sp)
    lw $s1, 0xBC($sp)
    lw $s0, 0xB8($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop

# @routine chocobo 800A728C FollowRacerWithCamera
# WHAT IT DOES: sets the camera's racer beside another racer, in the middle of the course.
# HOW: copies the whole record, then works out place, aim and angle anew for the middle lane. Nothing happens when the
#      camera's racer is that racer's copy already.
# Entry: the number of the racer. Exit: nothing.
.section .text.FollowRacerWithCamera, "ax", @progbits
.globl FollowRacerWithCamera
FollowRacerWithCamera:
    addiu $sp, $sp, -0x28
    lui $v1, %hi(copied_racer)
    addiu $v1, $v1, %lo(copied_racer)
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L800A7540
     sll $v0, $a0, 2
    sw $a0, 0x0($v1)
    lui $s0, %hi(D_800B8300)
    addiu $s0, $s0, %lo(D_800B8300)
    addu $a3, $s0, $zero
    addiu $v1, $s0, -0x3D8
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a2, $v0, $v1
    addiu $t0, $a2, 0xA0
.L800A72DC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A72DC
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
    lh $v1, 0x0($s0)
    lui $a1, %hi(course_segments)
    lw $a1, %lo(course_segments)($a1)
    addiu $v0, $zero, 0x7F
    sh $v0, 0x7C($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x0($v0)
    addiu $v1, $zero, 0x7F
    mult $a0, $v1
    mflo $v1
    lh $v0, 0x8($v0)
    addiu $a2, $zero, 0x81
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A7368
     nop
    addiu $v0, $v0, 0xFF
.L800A7368:
    lh $v1, 0x0($s0)
    sra $v0, $v0, 8
    sh $v0, 0x10($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A73B8
     nop
    addiu $v0, $v0, 0xFF
.L800A73B8:
    lh $v1, 0x0($s0)
    sra $v0, $v0, 8
    sh $v0, 0x12($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A7408
     nop
    addiu $v0, $v0, 0xFF
.L800A7408:
    lh $v1, 0x2($s0)
    sra $v0, $v0, 8
    sh $v0, 0x14($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x0($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0x8($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A7458
     nop
    addiu $v0, $v0, 0xFF
.L800A7458:
    lh $v1, 0x2($s0)
    sra $v0, $v0, 8
    sh $v0, 0x28($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x2($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xA($v0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A74A8
     nop
    addiu $v0, $v0, 0xFF
.L800A74A8:
    lh $v1, 0x2($s0)
    sra $v0, $v0, 8
    sh $v0, 0x2A($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a0, 0x4($v0)
    lh $v1, 0x7C($s0)
    nop
    mult $a0, $v1
    mflo $v1
    lh $v0, 0xC($v0)
    nop
    mult $v0, $a2
    mflo $a2
    addu $v0, $v1, $a2
    bgez $v0, .L800A74F8
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xFF
.L800A74F8:
    addu $a1, $a0, $zero
    sra $v0, $v0, 8
    sh $v0, 0x2C($s0)
    sw $zero, 0x14($sp)
    lh $v0, 0x28($s0)
    lh $a2, 0x10($s0)
    lh $v1, 0x2C($s0)
    lh $a3, 0x14($s0)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x10($sp)
    jal func_80039EC4
     sw $v1, 0x18($sp)
    lh $a0, 0x10($sp)
    lh $a1, 0x18($sp)
    jal GetRaceDirectionAngle
     nop
    sh $v0, 0x3A($s0)
.L800A7540:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine chocobo 800A7554 PlaceCameraRacer
# WHAT IT DOES: sets the camera's racer on a given step of the course, with a given speed.
# HOW: copies a racer's record for all else, and works out place, aim and angle for the middle lane.
# Entry: the number of the racer that is copied, the speed and the step of the course. Exit: nothing.
.section .text.PlaceCameraRacer, "ax", @progbits
.globl PlaceCameraRacer
PlaceCameraRacer:
    addiu $sp, $sp, -0x28
    addu $t2, $a1, $zero
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_800B8300)
    addiu $s0, $s0, %lo(D_800B8300)
    addu $t0, $s0, $zero
    addiu $v1, $s0, -0x3D8
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    addiu $t1, $a3, 0xA0
    sw $ra, 0x24($sp)
    lui $at, %hi(copied_racer)
    sw $a0, %lo(copied_racer)($at)
.L800A7598:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800A7598
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    nop
    sw $v0, 0x0($t0)
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addiu $v0, $v1, 0x1
    addu $v0, $a2, $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A75F4
     nop
    break 7
.L800A75F4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A760C
     lui $at, 0x8000
    bne $v0, $at, .L800A760C
     nop
    break 6
.L800A760C:
    mfhi $a1
    lui $a3, %hi(course_segments)
    lw $a3, %lo(course_segments)($a3)
    addiu $v0, $zero, 0x7F
    sh $v0, 0x7C($s0)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $a0, $v0, $a3
    lh $v0, 0x7C($s0)
    sh $a2, 0x0($s0)
    sh $t2, 0x4($s0)
    sh $a1, 0x2($s0)
    lh $v1, 0x0($a0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0x8($a0)
    addiu $a2, $zero, 0x81
    mult $v0, $a2
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A7670
     nop
    addiu $v0, $v0, 0xFF
.L800A7670:
    sra $v0, $v0, 8
    sh $v0, 0x10($s0)
    lh $v1, 0x2($a0)
    lh $v0, 0x7C($s0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xA($a0)
    nop
    mult $v0, $a2
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A76AC
     nop
    addiu $v0, $v0, 0xFF
.L800A76AC:
    sra $v0, $v0, 8
    sh $v0, 0x12($s0)
    lh $v1, 0x4($a0)
    lh $v0, 0x7C($s0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xC($a0)
    nop
    mult $v0, $a2
    mflo $t0
    addu $v0, $v1, $t0
    bgez $v0, .L800A76E8
     nop
    addiu $v0, $v0, 0xFF
.L800A76E8:
    sra $v0, $v0, 8
    sh $v0, 0x14($s0)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $a0, $v0, $a3
    lh $v1, 0x0($a0)
    lh $v0, 0x7C($s0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0x8($a0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A7734
     nop
    addiu $v0, $v0, 0xFF
.L800A7734:
    sra $v0, $v0, 8
    sh $v0, 0x28($s0)
    lh $v1, 0x2($a0)
    lh $v0, 0x7C($s0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xA($a0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A7770
     nop
    addiu $v0, $v0, 0xFF
.L800A7770:
    sra $v0, $v0, 8
    sh $v0, 0x2A($s0)
    lh $v1, 0x4($a0)
    lh $v0, 0x7C($s0)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xC($a0)
    nop
    mult $v0, $a2
    mflo $a3
    addu $v0, $v1, $a3
    bgez $v0, .L800A77AC
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xFF
.L800A77AC:
    addu $a1, $a0, $zero
    sra $v0, $v0, 8
    sh $v0, 0x2C($s0)
    sw $zero, 0x14($sp)
    lh $v0, 0x28($s0)
    lh $a2, 0x10($s0)
    lh $v1, 0x2C($s0)
    lh $a3, 0x14($s0)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x10($sp)
    jal func_80039EC4
     sw $v1, 0x18($sp)
    lh $a0, 0x10($sp)
    lh $a1, 0x18($sp)
    jal GetRaceDirectionAngle
     nop
    sh $v0, 0x3A($s0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
