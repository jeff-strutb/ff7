# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A3308 ApplyRacerTrait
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
    beq $v0, $zero, .L800A3494
     sw $ra, 0x14($sp)
    sll $v0, $a1, 2
    lui $at, %hi(D_800A0034)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0034)($at)
    nop
    jr $v0
     nop
.L800A335C:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v0, 0x4($v0)
    nop
    addiu $v0, $v0, 0x14
    j .L800A3494
     sh $v0, 0x98($s0)
.L800A337C:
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
    j .L800A3494
     sw $v1, 0x68($s0)
.L800A33AC:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v0, 0x4($v0)
    nop
    addiu $v0, $v0, -0x14
    j .L800A3494
     sh $v0, 0x98($s0)
.L800A33CC:
    addiu $v0, $zero, 0x2
    j .L800A3494
     sh $v0, 0x4C($s0)
.L800A33D8:
    j .L800A3494
     sh $zero, 0x9A($s0)
.L800A33E0:
    addiu $v0, $zero, 0x64
    sh $v0, 0x64($s0)
    addiu $v0, $zero, 0x3
    sh $zero, 0x52($s0)
    j .L800A3494
     sh $v0, 0x6($s0)
.L800A33F8:
    addiu $v0, $zero, -0x1
    j .L800A3494
     sh $v0, 0x9C($s0)
.L800A3404:
    lw $v0, 0x6C($s0)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x6C($s0)
    j .L800A3494
     sw $v0, 0x68($s0)
.L800A3424:
    lhu $v0, 0x86($s0)
    nop
    andi $v0, $v0, 0x2
    j .L800A3494
     sh $v0, 0x86($s0)
.L800A3438:
    lhu $v0, 0x86($s0)
    nop
    andi $v0, $v0, 0x1
    j .L800A3494
     sh $v0, 0x86($s0)
.L800A344C:
    addiu $v0, $zero, -0x1
    jal func_80042DA8
     sh $v0, 0xA0($s0)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3494
     nop
    lw $v0, 0x6C($s0)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    j .L800A3494
     sw $v0, 0x6C($s0)
.L800A3480:
    addiu $v0, $zero, -0x1
    j .L800A3494
     sh $v0, 0xA2($s0)
.L800A348C:
    addiu $v0, $zero, 0x3
    sh $v0, 0x52($s0)
.L800A3494:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table chocobo 800A0034 D_800A0034
.section .rodata.D_800A0034, "a", @progbits
.globl D_800A0034
D_800A0034:
    .word .L800A335C
    .word .L800A337C
    .word .L800A33AC
    .word .L800A33CC
    .word .L800A33D8
    .word .L800A33E0
    .word .L800A33F8
    .word .L800A3404
    .word .L800A3424
    .word .L800A3438
    .word .L800A344C
    .word .L800A3480
    .word .L800A348C

# @routine chocobo 800A34A8 SetUpRacers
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
    addiu $sp, $sp, -0x108
    sw $s2, 0xF0($sp)
    addu $s2, $zero, $zero
    lui $a2, %hi(racers)
    addiu $a2, $a2, %lo(racers)
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    sw $ra, 0x104($sp)
    sw $s6, 0x100($sp)
    sw $s5, 0xFC($sp)
    sw $s4, 0xF8($sp)
    sw $s3, 0xF4($sp)
    sw $s1, 0xEC($sp)
    sw $s0, 0xE8($sp)
.L800A34E0:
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
    mfhi $t2
    subu $a0, $t2, $a0
    addiu $a0, $a0, 0x10
    bne $v0, $zero, .L800A34E0
     sh $a0, 0x7C($s0)
    addu $s2, $zero, $zero
    lui $s1, 0x2AAA
    ori $s1, $s1, 0xAAAB
    lui $s3, %hi(racers)
    addiu $s3, $s3, %lo(racers)
.L800A3550:
    jal func_80042DA8
     nop
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $t2
    subu $s0, $t2, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 1
    jal func_80042DA8
     subu $s0, $v0, $v1
    mult $v0, $s1
    sra $v1, $v0, 31
    sll $a0, $s0, 2
    addu $a0, $a0, $s0
    sll $a0, $a0, 3
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lh $a2, 0x7C($a0)
    mfhi $t2
    subu $a1, $t2, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $a1, $v0, $v1
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $a1, 0x7C($v0)
    slti $v1, $v1, 0x28
    sh $a1, 0x7C($a0)
    bne $v1, $zero, .L800A3550
     sh $a2, 0x7C($v0)
    addu $s2, $zero, $zero
    lui $s3, 0x6666
    ori $s3, $s3, 0x6667
    addiu $s6, $zero, 0x1
    lui $s1, %hi(D_8009D492)
    addiu $s1, $s1, %lo(D_8009D492)
    addiu $s5, $s1, 0xD
    lui $s4, %hi(race_classes)
    addiu $s4, $s4, %lo(race_classes)
.L800A3618:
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
    beq $v1, $zero, .L800A375C
     addu $s0, $v0, $a0
    bne $a1, $zero, .L800A375C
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
    jal func_80042DA8
     sh $v0, 0x62($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L800A36AC
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L800A36AC:
    sll $v0, $v0, 2
    lhu $a0, 0x64($s0)
    subu $v0, $v1, $v0
    sh $v0, 0x6($s0)
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $s3
    lbu $v1, 0x10($s1)
    lbu $v0, 0x11($s1)
    sh $s6, 0x60($s0)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    sw $v1, 0x6C($s0)
    sw $v1, 0x68($s0)
    lbu $v0, 0x8($s1)
    sra $a0, $a0, 31
    sh $v0, 0x4C($s0)
    mfhi $t2
    sra $v0, $t2, 2
    subu $v0, $v0, $a0
    sh $v0, 0x5C($s0)
    lbu $v1, 0x7($s1)
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A3744
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A3728
     nop
    beq $v1, $s6, .L800A373C
     addiu $v0, $zero, 0x3
    j .L800A3748
     nop
.L800A3728:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L800A3748
     addiu $v0, $zero, 0x3
    j .L800A374C
     sh $zero, 0x86($s0)
.L800A373C:
    j .L800A374C
     sh $s6, 0x86($s0)
.L800A3744:
    addiu $v0, $zero, 0x2
.L800A3748:
    sh $v0, 0x86($s0)
.L800A374C:
    lui $v0, %hi(D_8009D498)
    lbu $v0, %lo(D_8009D498)($v0)
    j .L800A3908
     sh $v0, 0x64($s0)
.L800A375C:
    jal func_80042DA8
     nop
    lbu $a0, 0x0($s5)
    nop
    sll $a0, $a0, 3
    addu $a0, $a0, $s4
    lh $v1, 0x2($a0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A378C
     nop
    break 7
.L800A378C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A37A4
     lui $at, 0x8000
    bne $v0, $at, .L800A37A4
     nop
    break 6
.L800A37A4:
    mfhi $v1
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x58($s0)
    lbu $a0, 0x0($s5)
    nop
    sll $a0, $a0, 3
    addu $a0, $a0, $s4
    lh $v1, 0x6($a0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A37E4
     nop
    break 7
.L800A37E4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A37FC
     lui $at, 0x8000
    bne $v0, $at, .L800A37FC
     nop
    break 6
.L800A37FC:
    mfhi $a1
    lhu $v1, 0x4($a0)
    addiu $v0, $zero, 0x32
    sh $v0, 0x5E($s0)
    addiu $v0, $zero, 0x64
    sh $v0, 0x62($s0)
    addu $v1, $v1, $a1
    jal func_80042DA8
     sh $v1, 0x56($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L800A3834
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L800A3834:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lbu $v1, 0x0($s5)
    nop
    sll $v1, $v1, 3
    addu $v1, $v1, $s4
    lh $a2, 0x0($v1)
    addiu $v1, $zero, 0x1
    sh $v1, 0x60($s0)
    sra $v1, $v0, 31
    mfhi $t2
    sra $a1, $t2, 5
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    sw $a2, 0x6C($s0)
    jal func_80042DA8
     sw $a2, 0x68($s0)
    lhu $a0, 0x64($s0)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    mult $v1, $s3
    andi $v0, $v0, 0x7
    sltiu $v0, $v0, 0x1
    sll $v0, $v0, 1
    sh $v0, 0x4C($s0)
    addiu $v0, $zero, 0x3
    sh $v0, 0x86($s0)
    sra $a0, $a0, 31
    mfhi $t2
    sra $v0, $t2, 2
    subu $v0, $v0, $a0
    jal func_80042DA8
     sh $v0, 0x5C($s0)
    andi $v0, $v0, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addiu $v1, $v1, 0x32
    sh $v1, 0x64($s0)
.L800A3908:
    lh $v1, 0x64($s0)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L800A3944
     nop
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x28
    subu $v1, $v1, $v0
    mult $v1, $s3
    addiu $v0, $zero, 0x3
    sra $v1, $v1, 31
    sh $v0, 0x52($s0)
    mfhi $t2
    j .L800A39B8
     sra $v0, $t2, 2
.L800A3944:
    slti $v0, $v1, 0x3C
    beq $v0, $zero, .L800A3970
     slti $v0, $v1, 0x50
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x3C
    subu $v1, $v1, $v0
    mult $v1, $s3
    addiu $v0, $zero, 0x2
    sra $v1, $v1, 31
    j .L800A39B0
     sh $v0, 0x52($s0)
.L800A3970:
    beq $v0, $zero, .L800A3998
     addiu $v1, $zero, 0x50
    lh $v0, 0x64($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    addiu $v0, $zero, 0x1
    sra $v1, $v1, 31
    j .L800A39B0
     sh $v0, 0x52($s0)
.L800A3998:
    lh $v0, 0x64($s0)
    addiu $v1, $zero, 0x6E
    subu $v1, $v1, $v0
    mult $v1, $s3
    sh $zero, 0x52($s0)
    sra $v1, $v1, 31
.L800A39B0:
    mfhi $t2
    sra $v0, $t2, 1
.L800A39B8:
    subu $v0, $v0, $v1
    sh $v0, 0x66($s0)
    lh $v0, 0x64($s0)
    nop
    bgez $v0, .L800A39D4
     nop
    addiu $v0, $v0, 0x7
.L800A39D4:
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
    bgez $v0, .L800A3A9C
     nop
    addiu $v0, $v0, 0xFF
.L800A3A9C:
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
    bgez $v0, .L800A3AEC
     nop
    addiu $v0, $v0, 0xFF
.L800A3AEC:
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
    bgez $v0, .L800A3B3C
     nop
    addiu $v0, $v0, 0xFF
.L800A3B3C:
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
    bgez $v0, .L800A3BA4
     nop
    addiu $v0, $v0, 0xFF
.L800A3BA4:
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
    bgez $v0, .L800A3BF4
     nop
    addiu $v0, $v0, 0xFF
.L800A3BF4:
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
    bgez $v0, .L800A3C44
     addiu $a0, $a2, 0xF0
    addiu $v0, $v0, 0xFF
.L800A3C44:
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
    bne $v1, $zero, .L800A3C8C
     nop
    break 7
.L800A3C8C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A3CA4
     lui $at, 0x8000
    bne $a0, $at, .L800A3CA4
     nop
    break 6
.L800A3CA4:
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
    jal func_8003A08C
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
    bne $v1, $zero, .L800A3618
     sh $v0, 0x32($s0)
    lui $v0, %hi(D_8009D49E)
    lbu $v0, %lo(D_8009D49E)($v0)
    nop
    beq $v0, $zero, .L800A3F4C
     nop
    lui $v0, %hi(D_800B7680)
    addiu $v0, $v0, %lo(D_800B7680)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD3($sp)
    swr $v1, 0xD0($sp)
    swl $a0, 0xD7($sp)
    swr $a0, 0xD4($sp)
    lui $a2, %hi(D_800B7698)
    addiu $a2, $a2, %lo(D_800B7698)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0xDB($sp)
    swr $v1, 0xD8($sp)
    swl $a0, 0xDF($sp)
    swr $a0, 0xDC($sp)
    addiu $a3, $v0, -0x10
    addiu $a2, $v0, -0xB4
    addiu $t0, $v0, -0x14
.L800A3D9C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A3D9C
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
    lui $a1, %hi(D_800B7680)
    addiu $a1, $a1, %lo(D_800B7680)
    lwl $v0, 0xD3($sp)
    lwr $v0, 0xD0($sp)
    lwl $v1, 0xD7($sp)
    lwr $v1, 0xD4($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a1, %hi(D_800B76B0)
    addiu $a1, $a1, %lo(D_800B76B0)
    lwl $v0, 0xD3($sp)
    lwr $v0, 0xD0($sp)
    lwl $v1, 0xD7($sp)
    lwr $v1, 0xD4($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a1, %hi(D_800B7698)
    addiu $a1, $a1, %lo(D_800B7698)
    lwl $v0, 0xDB($sp)
    lwr $v0, 0xD8($sp)
    lwl $v1, 0xDF($sp)
    lwr $v1, 0xDC($sp)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $v1, %hi(D_800B76DC)
    lw $v1, %lo(D_800B76DC)($v1)
    nop
    bgez $v1, .L800A3E64
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A3E64:
    sra $v0, $v0, 2
    lui $a0, %hi(D_800B76D8)
    lw $a0, %lo(D_800B76D8)($a0)
    addu $v0, $v1, $v0
    lui $at, %hi(D_800B76DC)
    sw $v0, %lo(D_800B76DC)($at)
    bgez $a0, .L800A3E88
     addu $v1, $a0, $zero
    addiu $v1, $a0, 0x3
.L800A3E88:
    lui $t0, 0x6666
    lui $a3, %hi(D_800B76C6)
    lhu $a3, %lo(D_800B76C6)($a3)
    ori $t0, $t0, 0x6667
    sll $a2, $a3, 16
    sra $v0, $a2, 16
    mult $v0, $t0
    sra $v1, $v1, 2
    lui $a1, %hi(D_800B76C8)
    lhu $a1, %lo(D_800B76C8)($a1)
    addu $v1, $a0, $v1
    lui $at, %hi(D_800B76D8)
    sw $v1, %lo(D_800B76D8)($at)
    addiu $v1, $zero, 0x3
    lui $at, %hi(D_800B7676)
    sh $v1, %lo(D_800B7676)($at)
    addiu $v0, $zero, 0x64
    lui $at, %hi(D_800B76CE)
    sh $v0, %lo(D_800B76CE)($at)
    lui $at, %hi(D_800B76D4)
    sh $v0, %lo(D_800B76D4)($at)
    addiu $v0, $zero, 0x2
    sll $a0, $a1, 16
    mfhi $t1
    lui $at, %hi(D_800B7700)
    sh $v0, %lo(D_800B7700)($at)
    sra $v0, $a0, 16
    mult $v0, $t0
    lui $at, %hi(D_800B76F6)
    sh $zero, %lo(D_800B76F6)($at)
    sra $a2, $a2, 31
    sra $a0, $a0, 31
    addiu $v0, $zero, 0x9
    lui $at, %hi(D_800B7700)
    sh $v0, %lo(D_800B7700)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(D_800B7702)
    sh $v0, %lo(D_800B7702)($at)
    sra $v0, $t1, 2
    subu $v0, $v0, $a2
    addu $a3, $a3, $v0
    lui $at, %hi(D_800B76C6)
    sh $a3, %lo(D_800B76C6)($at)
    mfhi $t0
    sra $v0, $t0, 2
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    lui $at, %hi(D_800B76C8)
    sh $a1, %lo(D_800B76C8)($at)
.L800A3F4C:
    addiu $s1, $zero, 0x2A
    sw $s1, 0xC8($sp)
    addiu $s1, $zero, 0x29
    sw $s1, 0xC4($sp)
    addiu $s1, $zero, 0x28
    addiu $v1, $sp, 0xAC
    sw $s1, 0xC0($sp)
    addiu $s1, $zero, 0x27
.L800A3F6C:
    addiu $v0, $s1, -0x1
    sw $v0, 0xC($v1)
    addiu $v0, $s1, -0x2
    sw $v0, 0x8($v1)
    addiu $v0, $s1, -0x3
    sw $s1, 0x10($v1)
    sw $v0, 0x4($v1)
    addiu $s1, $s1, -0x4
    bgez $s1, .L800A3F6C
     addiu $v1, $v1, -0x10
    addu $s1, $zero, $zero
    lui $s3, 0x2FA0
    ori $s3, $s3, 0xBE83
    addiu $s2, $sp, 0x10
.L800A3FA4:
    jal func_80042DA8
     addiu $s1, $s1, 0x2
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $t2
    sra $a0, $t2, 3
    subu $s0, $a0, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    subu $v1, $v1, $s0
    jal func_80042DA8
     subu $s0, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $t2
    sra $a0, $t2, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    subu $a0, $v0, $v1
    sll $v1, $s0, 2
    addu $v1, $v1, $s2
    sll $v0, $a0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x10($v0)
    lw $a1, 0x10($v1)
    sw $a0, 0x10($v1)
    jal func_80042DA8
     sw $a1, 0x10($v0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $t2
    sra $a0, $t2, 3
    subu $s0, $a0, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    subu $v1, $v1, $s0
    jal func_80042DA8
     subu $s0, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $t2
    sra $a0, $t2, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    subu $a0, $v0, $v1
    sll $v1, $s0, 2
    addu $v1, $v1, $s2
    sll $v0, $a0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x10($v1)
    lw $a0, 0x10($v0)
    nop
    sw $a0, 0x10($v1)
    sw $a1, 0x10($v0)
    slti $v0, $s1, 0xC8
    bne $v0, $zero, .L800A3FA4
     nop
    addu $s2, $zero, $zero
    lui $s1, %hi(racers)
    addiu $s1, $s1, %lo(racers)
.L800A40D4:
    lui $v0, %hi(D_8009D49E)
    lbu $v0, %lo(D_8009D49E)($v0)
    nop
    beq $v0, $zero, .L800A4184
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, 0x1
    bne $v0, $v1, .L800A4184
     sll $v0, $s2, 16
    addiu $t1, $s1, 0xA4
    lui $v0, %hi(rival_name)
    addiu $v0, $v0, %lo(rival_name)
    lbu $v1, 0x0($v0)
    addiu $v0, $v0, 0x1
    addiu $t0, $zero, 0x3
    sb $v1, 0x12C($s1)
    lbu $v1, 0x0($v0)
    addiu $v0, $v0, 0x1
    sb $v1, 0x12D($s1)
    lbu $v1, 0x0($v0)
    addiu $a3, $v0, 0x1
    sb $v1, 0x12E($s1)
.L800A412C:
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
    slti $v0, $t0, 0x7
    bne $v0, $zero, .L800A412C
     addiu $a3, $a3, 0x4
    j .L800A4244
     addiu $v0, $s2, 0x1
.L800A4184:
    sra $s0, $v0, 16
    sll $v1, $s0, 2
    addu $v0, $sp, $v1
    lw $a0, 0x20($v0)
    lui $v0, %hi(racer_names)
    addiu $v0, $v0, %lo(racer_names)
    addu $v1, $v1, $s0
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    addu $a1, $a0, $zero
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x88($v1)
    lbu $v0, 0x1($a0)
    nop
    sb $v0, 0x89($v1)
    lbu $v0, 0x2($a1)
    nop
    sb $v0, 0x8A($v1)
    lbu $v0, 0x3($a1)
    nop
    sb $v0, 0x8B($v1)
    lbu $v0, 0x4($a1)
    nop
    sb $v0, 0x8C($v1)
    lbu $v0, 0x5($a1)
    nop
    sb $v0, 0x8D($v1)
    addiu $v0, $zero, 0xFF
    sb $v0, 0x8E($v1)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4240
     nop
    beq $s0, $zero, .L800A4244
     addiu $v0, $s2, 0x1
    addu $a0, $s0, $zero
    jal ApplyRacerTrait
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    jal ApplyRacerTrait
     addu $a1, $zero, $zero
.L800A4240:
    addiu $v0, $s2, 0x1
.L800A4244:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A40D4
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4298
     addiu $v1, $zero, 0xFF
    lui $v0, %hi(race_entry)
    lw $v0, %lo(race_entry)($v0)
    lui $a0, %hi(D_8009D48C)
    lhu $a0, %lo(D_8009D48C)($a0)
    lui $at, %hi(D_800B765A)
    sb $v1, %lo(D_800B765A)($at)
    lui $at, %hi(D_800B7654)
    sw $v0, %lo(D_800B7654)($at)
    lui $at, %hi(D_800B7658)
    sh $a0, %lo(D_800B7658)($at)
.L800A4298:
    addu $s2, $zero, $zero
    lui $s6, %hi(racers)
    addiu $s6, $s6, %lo(racers)
    addiu $s3, $zero, 0x1
    lui $s1, %hi(model_tint)
    addiu $s1, $s1, %lo(model_tint)
    addiu $s5, $zero, 0x40
    sll $v0, $s2, 16
.L800A42B8:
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
    lui $a0, %hi(D_8009D49E)
    lbu $a0, %lo(D_8009D49E)($a0)
    lw $v0, 0x4($v0)
    sll $v1, $v1, 2
    beq $a0, $zero, .L800A430C
     addu $s4, $v0, $v1
    beq $a1, $s3, .L800A44A0
     addiu $v0, $s2, 0x1
.L800A430C:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A4328
     nop
    beq $a1, $zero, .L800A44A0
     addiu $v0, $s2, 0x1
.L800A4328:
    lh $v1, 0x6($s0)
    nop
    beq $v1, $s3, .L800A43A8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A4350
     nop
    beq $v1, $zero, .L800A436C
     addu $a0, $s4, $zero
    j .L800A4478
     nop
.L800A4350:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A43E4
     addiu $v0, $zero, 0x3
    beq $v1, $v0, .L800A4420
     addu $a0, $s4, $zero
    j .L800A4478
     nop
.L800A436C:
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
    j .L800A445C
     sb $zero, 0x4($v0)
.L800A43A8:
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
    j .L800A445C
     sb $zero, 0x4($v0)
.L800A43E4:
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
    j .L800A445C
     sb $zero, 0x4($v0)
.L800A4420:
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
.L800A445C:
    lw $v0, 0x0($s1)
    nop
    sb $zero, 0x5($v0)
    lw $v0, 0x0($s1)
    nop
    sb $s3, 0x6($v0)
    addu $a0, $s4, $zero
.L800A4478:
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
.L800A44A0:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A42B8
     sll $v0, $s2, 16
    lw $ra, 0x104($sp)
    lw $s6, 0x100($sp)
    lw $s5, 0xFC($sp)
    lw $s4, 0xF8($sp)
    lw $s3, 0xF4($sp)
    lw $s2, 0xF0($sp)
    lw $s1, 0xEC($sp)
    lw $s0, 0xE8($sp)
    addiu $sp, $sp, 0x108
    jr $ra
     nop

# @routine chocobo 800A44E4 MoveRacers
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
.L800A4500:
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
    bne $v0, $zero, .L800A4500
     addiu $a2, $a2, 0xC
    addu $t1, $zero, $zero
    addiu $t4, $sp, 0x10
    addu $t3, $t4, $zero
    slti $v0, $t1, 0x6
.L800A4554:
    beq $v0, $zero, .L800A471C
     addu $t2, $t1, $zero
    sll $v0, $t1, 2
    addu $a0, $v0, $t4
    addiu $v0, $zero, 0x6
    subu $v0, $v0, $t1
    andi $v1, $v0, 0x3
    beq $v1, $zero, .L800A463C
     addu $a2, $t3, $zero
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A45FC
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A45C4
     nop
    lw $a1, 0x0($t3)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A45BC
     nop
    sw $v1, 0x0($t3)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($t3)
    sw $v0, 0x18($t3)
    sw $v1, 0x18($a0)
.L800A45BC:
    addiu $a0, $a0, 0x4
    addiu $t2, $t1, 0x1
.L800A45C4:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A45F4
     nop
    sw $v1, 0x0($a2)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
.L800A45F4:
    addiu $a0, $a0, 0x4
    addiu $t2, $t2, 0x1
.L800A45FC:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A462C
     nop
    sw $v1, 0x0($a2)
    lw $v0, 0x18($a0)
    sw $a1, 0x0($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
.L800A462C:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x6
    beq $v0, $zero, .L800A471C
     addiu $a0, $a0, 0x4
.L800A463C:
    addu $t0, $a0, $zero
    addu $a3, $a0, $zero
.L800A4644:
    lw $a1, 0x0($a2)
    lw $v1, 0x0($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A4678
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x0($t0)
    lw $v0, 0x18($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x18($a0)
    lw $a1, 0x0($a2)
.L800A4678:
    lw $v1, 0x4($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A46A4
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x4($t0)
    lw $v0, 0x1C($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x1C($a0)
.L800A46A4:
    lw $a1, 0x0($a2)
    lw $v1, 0x8($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A46D8
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0x8($t0)
    lw $v0, 0x20($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x20($a0)
    lw $a1, 0x0($a2)
.L800A46D8:
    lw $v1, 0xC($a3)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A4704
     nop
    sw $v1, 0x0($a2)
    sw $a1, 0xC($t0)
    lw $v0, 0x24($a0)
    lw $v1, 0x18($a2)
    sw $v0, 0x18($a2)
    sw $v1, 0x24($a0)
.L800A4704:
    addiu $t0, $t0, 0x10
    addiu $a3, $a3, 0x10
    addiu $t2, $t2, 0x4
    slti $v0, $t2, 0x6
    bne $v0, $zero, .L800A4644
     addiu $a0, $a0, 0x10
.L800A471C:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x6
    bne $v0, $zero, .L800A4554
     addiu $t3, $t3, 0x4
    lw $v1, 0x28($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $zero, %lo(D_800B764E)($at)
    lw $v1, 0x2C($sp)
    addiu $t1, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B764E)($at)
    lw $v1, 0x30($sp)
    addiu $t1, $zero, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B764E)($at)
    lw $v1, 0x34($sp)
    addiu $t1, $zero, 0x3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B764E)($at)
    lw $v1, 0x38($sp)
    addiu $t1, $zero, 0x4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B764E)($at)
    lw $v1, 0x3C($sp)
    addiu $t1, $zero, 0x5
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B764E)
    addu $at, $at, $v0
    sh $t1, %lo(D_800B764E)($at)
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
    beq $v0, $zero, .L800A4870
     addu $a0, $zero, $zero
    addiu $a0, $zero, 0x1
.L800A4870:
    jal MoveCameraRacer
     nop
    lw $ra, 0x68($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine chocobo 800A4888 MoveRacer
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
    bne $v1, $zero, .L800A4908
     sw $s1, 0x5C($sp)
    addiu $v0, $zero, 0x3
    sh $v0, 0x80($s0)
    addiu $v0, $zero, 0x100
    sh $v0, 0x76($s0)
    addiu $v0, $zero, 0xA
    j .L800A49EC
     sh $v0, 0x4($s0)
.L800A4908:
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A4964
     nop
    jal RunRacer
     nop
    lh $v0, 0x4($s0)
    lui $v1, %hi(animation_divisor)
    lw $v1, %lo(animation_divisor)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A4940
     nop
    break 7
.L800A4940:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A4958
     lui $at, 0x8000
    bne $v0, $at, .L800A4958
     nop
    break 6
.L800A4958:
    mflo $v0
    j .L800A49EC
     sh $v0, 0x76($s0)
.L800A4964:
    lui $v0, %hi(standing_racer_frames)
    addiu $v0, $v0, %lo(standing_racer_frames)
    lw $v1, 0x0($v0)
    lui $a0, %hi(D_8009D49E)
    lbu $a0, %lo(D_8009D49E)($a0)
    addiu $v1, $v1, 0x1
    beq $a0, $zero, .L800A49BC
     sw $v1, 0x0($v0)
    lh $a0, 0x92($s0)
    addiu $v0, $zero, 0x1
    bne $a0, $v0, .L800A49BC
     nop
    lh $v1, 0x70($s0)
    nop
    beq $v1, $a0, .L800A49B4
     addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A49E0
     addiu $v0, $zero, 0x3
    j .L800A49E0
     addiu $v0, $zero, 0x4
.L800A49B4:
    j .L800A49E0
     addiu $v0, $zero, 0x2
.L800A49BC:
    lh $v1, 0x70($s0)
    addiu $v0, $zero, 0x1
    beq $v1, $v0, .L800A49DC
     addiu $v0, $zero, 0x6
    beq $v1, $v0, .L800A49E0
     addiu $v0, $zero, 0x4
    j .L800A49E0
     addiu $v0, $zero, 0x3
.L800A49DC:
    addiu $v0, $zero, 0x2
.L800A49E0:
    sh $v0, 0x80($s0)
    addiu $v0, $zero, 0x100
    sh $v0, 0x76($s0)
.L800A49EC:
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
    bne $v1, $zero, .L800A4A84
     addu $a0, $a1, $zero
    lh $v0, 0x78($s0)
    nop
    beq $v0, $a1, .L800A4A80
     andi $v0, $a2, 0xFF
    sh $a0, 0x78($s0)
    j .L800A4A84
     sh $zero, 0x72($s0)
.L800A4A80:
    sh $v0, 0x72($s0)
.L800A4A84:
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
.L800A4AAC:
    lw $t1, 0x40($sp)
    nop
    beq $s6, $t1, .L800A4E00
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
    beq $v0, $zero, .L800A4DE0
     nop
    lh $v0, 0x7E($s1)
    nop
    beq $v0, $zero, .L800A4B34
     nop
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x4($s1)
    addiu $v0, $zero, 0xA
    sh $v0, 0x4($s0)
.L800A4B34:
    lh $v0, 0x4($s1)
    nop
    beq $v0, $zero, .L800A4E00
     nop
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A4E00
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
    bne $v0, $zero, .L800A4B94
     nop
    break 7
.L800A4B94:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4BAC
     lui $at, 0x8000
    bne $t1, $at, .L800A4BAC
     nop
    break 6
.L800A4BAC:
    mflo $s2
    addiu $a0, $sp, 0x18
    jal func_8003A08C
     addu $a1, $a0, $zero
    lui $t1, 0x8
    lh $a0, 0x18($sp)
    lh $v0, 0x4($s0)
    lh $a1, 0x20($sp)
    div $zero, $t1, $v0
    bne $v0, $zero, .L800A4BDC
     nop
    break 7
.L800A4BDC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4BF4
     lui $at, 0x8000
    bne $t1, $at, .L800A4BF4
     nop
    break 6
.L800A4BF4:
    mflo $s3
    jal GetRaceDirectionAngle
     nop
    sll $v0, $v0, 16
    lh $v1, 0x92($s0)
    nop
    bne $v1, $zero, .L800A4C90
     sra $s4, $v0, 16
    lh $v0, 0x94($s0)
    nop
    bgez $v0, .L800A4C90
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
    jal func_80042DA8
     sw $v1, 0x4($s7)
    andi $v0, $v0, 0x1
    addiu $v0, $v0, 0x114
    jal RunSoundCommand
     sw $v0, 0x8($s7)
.L800A4C90:
    beq $s2, $zero, .L800A4D50
     nop
    jal rsin
     addu $a0, $s4, $zero
    div $zero, $v0, $s2
    bne $s2, $zero, .L800A4CB0
     nop
    break 7
.L800A4CB0:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L800A4CC8
     lui $at, 0x8000
    bne $v0, $at, .L800A4CC8
     nop
    break 6
.L800A4CC8:
    mflo $v0
    lhu $v1, 0x10($s0)
    addu $a0, $s4, $zero
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x10($s0)
    subu $v0, $zero, $v0
    div $zero, $v0, $s2
    bne $s2, $zero, .L800A4CF4
     nop
    break 7
.L800A4CF4:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L800A4D0C
     lui $at, 0x8000
    bne $v0, $at, .L800A4D0C
     nop
    break 6
.L800A4D0C:
    mflo $v0
    lhu $v1, 0x14($s0)
    lh $a0, 0x4($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x14($s0)
    bgez $a0, .L800A4D2C
     addu $v1, $a0, $zero
    addiu $a0, $a0, 0x7
.L800A4D2C:
    sra $v0, $a0, 3
    subu $v0, $v1, $v0
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L800A4D50
     addiu $v0, $zero, 0x64
    sh $v0, 0x4($s0)
.L800A4D50:
    beq $s3, $zero, .L800A4DE0
     nop
    jal rsin
     addu $a0, $s4, $zero
    div $zero, $v0, $s3
    bne $s3, $zero, .L800A4D70
     nop
    break 7
.L800A4D70:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L800A4D88
     lui $at, 0x8000
    bne $v0, $at, .L800A4D88
     nop
    break 6
.L800A4D88:
    mflo $v0
    lhu $v1, 0x10($s1)
    addu $a0, $s4, $zero
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x10($s1)
    subu $v0, $zero, $v0
    div $zero, $v0, $s3
    bne $s3, $zero, .L800A4DB4
     nop
    break 7
.L800A4DB4:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L800A4DCC
     lui $at, 0x8000
    bne $v0, $at, .L800A4DCC
     nop
    break 6
.L800A4DCC:
    mflo $v0
    lhu $v1, 0x14($s1)
    nop
    subu $v1, $v1, $v0
    sh $v1, 0x14($s1)
.L800A4DE0:
    lh $v1, 0x4C($s0)
    addiu $v0, $zero, 0x2
    bne $v1, $v0, .L800A4E00
     slti $v0, $s5, 0xAA
    beq $v0, $zero, .L800A4E00
     nop
    jal func_80042DA8
     nop
.L800A4E00:
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x6
    bne $v0, $zero, .L800A4AAC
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
    bltz $v0, .L800A4FD8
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
    beq $v0, $zero, .L800A4FD8
     nop
    lhu $v0, 0x10($sp)
    nop
    addiu $v0, $v0, 0x13
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x171
    beq $v0, $zero, .L800A4FD8
     nop
    lhu $v0, 0x12($sp)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x12B
    beq $v0, $zero, .L800A4FD8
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
.L800A4FD8:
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

# @routine chocobo 800A500C RunRacer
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
    beq $v0, $zero, .L800A50E4
     addu $s6, $a0, $zero
    lh $v1, 0x70($s1)
    lh $a0, 0x4($s1)
    addiu $v1, $v1, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a1, $v0, 4
    bgez $a0, .L800A5090
     addu $v1, $a0, $zero
    addiu $a0, $a0, 0x3F
.L800A5090:
    sra $v0, $a0, 6
    addu $v0, $a1, $v0
    subu $v0, $v1, $v0
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L800A50BC
     addiu $v0, $zero, 0x2
    j .L800A50E4
     sh $zero, 0x4($s1)
.L800A50BC:
    lh $v1, 0x4C($s1)
    sh $zero, 0x80($s1)
    bne $v1, $v0, .L800A50E4
     sh $zero, 0x48($s1)
    lhu $v0, 0x4($s1)
    addiu $v1, $zero, 0x1
    sh $zero, 0x72($s1)
    sh $v1, 0x80($s1)
    addiu $v0, $v0, -0x32
    sh $v0, 0x4($s1)
.L800A50E4:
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
    bltz $v0, .L800A6124
     addiu $v1, $zero, 0x100
    lh $v0, 0x0($s1)
    nop
    addiu $s3, $v0, 0x14
    addiu $s0, $v0, -0x5
    slt $v0, $s0, $s3
    beq $v0, $zero, .L800A5258
     sh $zero, 0x84($s1)
.L800A518C:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s0, $v1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A51AC
     nop
    break 7
.L800A51AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A51C4
     lui $at, 0x8000
    bne $v0, $at, .L800A51C4
     nop
    break 6
.L800A51C4:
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
    bltz $v0, .L800A5258
     nop
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L800A518C
     nop
.L800A5258:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s2, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A5280
     nop
    break 7
.L800A5280:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5298
     lui $at, 0x8000
    bne $v0, $at, .L800A5298
     nop
    break 6
.L800A5298:
    mfhi $v1
    lhu $v0, 0x2($s1)
    nop
    sh $v0, 0x0($s1)
    sll $v0, $s6, 16
    bne $v0, $zero, .L800A52D8
     sh $v1, 0x2($s1)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A52D8
     nop
    lh $v0, 0x60($s1)
    nop
    beq $v0, $zero, .L800A55F8
     nop
.L800A52D8:
    jal func_80042DA8
     nop
    slti $v0, $v0, 0x1388
    beq $v0, $zero, .L800A55D4
     addiu $v0, $zero, 0x1
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A5418
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A5314
     nop
    beq $v1, $zero, .L800A536C
     addu $s0, $zero, $zero
    j .L800A5558
     nop
.L800A5314:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800A54B8
     addiu $v0, $zero, 0x3
    bne $v1, $v0, .L800A5558
     nop
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A536C
     addu $s0, $zero, $zero
    lh $v0, 0x7C($s1)
    lh $a0, 0x96($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A5360
     nop
    addiu $v0, $v0, 0x7
.L800A5360:
    sra $v0, $v0, 3
    sh $v0, 0x7C($s1)
    addu $s0, $zero, $zero
.L800A536C:
    lui $a0, %hi(racers)
    addiu $a0, $a0, %lo(racers)
    addu $v1, $a0, $zero
.L800A5378:
    lh $v0, 0x82($v1)
    nop
    beq $v0, $zero, .L800A539C
     sll $v0, $s6, 16
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800A5378
     addiu $v1, $v1, 0xA4
    sll $v0, $s6, 16
.L800A539C:
    sra $v0, $v0, 16
    beq $s0, $v0, .L800A5558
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
    beq $v0, $zero, .L800A5554
     addiu $v0, $zero, 0xA
    lh $v1, 0x56($s1)
    lh $a0, 0x4E($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bgez $v0, .L800A53F4
     nop
    addiu $v0, $v0, 0x3
.L800A53F4:
    sra $v0, $v0, 2
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A5554
     addiu $v0, $zero, -0x5
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A54B0
     addiu $v0, $zero, 0x3
    j .L800A5558
     sh $v0, 0x5A($s1)
.L800A5418:
    sll $v0, $s6, 16
    lui $v1, %hi(last_racer)
    lw $v1, %lo(last_racer)($v1)
    sra $v0, $v0, 16
    bne $v1, $v0, .L800A5454
     nop
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A5558
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x28
    j .L800A5558
     sh $v0, 0x48($s1)
.L800A5454:
    lh $a0, 0x56($s1)
    lh $a1, 0x4E($s1)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    bgez $v0, .L800A5470
     nop
    addiu $v0, $v0, 0x3
.L800A5470:
    sra $v0, $v0, 2
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800A5554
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
    bne $v0, $zero, .L800A5554
     addiu $v0, $zero, 0x3
.L800A54B0:
    j .L800A5558
     sh $zero, 0x5A($s1)
.L800A54B8:
    lui $v1, 0x5555
    lw $v0, 0x6C($s1)
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v0, $v0, 31
    lw $v1, 0x68($s1)
    mfhi $t1
    subu $v0, $t1, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5514
     addiu $a0, $zero, 0x14
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A5558
     sh $a0, 0x5A($s1)
    lh $v0, 0x9A($s1)
    nop
    beq $v0, $zero, .L800A5558
     addiu $v0, $zero, 0xA
    j .L800A5558
     sh $v0, 0x48($s1)
.L800A5514:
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
    bne $v1, $zero, .L800A5554
     addiu $v0, $zero, -0xA
    addiu $v0, $zero, 0x2
.L800A5554:
    sh $v0, 0x5A($s1)
.L800A5558:
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A55D4
     addiu $v0, $zero, 0x2
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A55D4
     nop
    lh $v0, 0x9A($s1)
    nop
    beq $v0, $zero, .L800A5594
     addiu $v0, $zero, 0x32
    sh $v0, 0x48($s1)
.L800A5594:
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A55AC
     addiu $v0, $zero, -0x1
    lui $at, %hi(spurt_has_begun)
    sw $v0, %lo(spurt_has_begun)($at)
.L800A55AC:
    lh $v0, 0x7C($s1)
    lh $a0, 0x96($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A55CC
     nop
    addiu $v0, $v0, 0x7
.L800A55CC:
    sra $v0, $v0, 3
    sh $v0, 0x7C($s1)
.L800A55D4:
    lh $v0, 0x4A($s1)
    lh $v1, 0x7C($s1)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    j .L800A56A8
     sh $v0, 0x4A($s1)
.L800A55F8:
    lh $v0, 0x98($s1)
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5628
     nop
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A5628
     addiu $v0, $zero, -0x1
    lui $at, %hi(spurt_has_begun)
    sw $v0, %lo(spurt_has_begun)($at)
.L800A5628:
    lw $v0, 0x68($s1)
    nop
    blez $v0, .L800A56A8
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A56A8
     nop
    lui $v1, %hi(race_buttons)
    addiu $v1, $v1, %lo(race_buttons)
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A5668
     addiu $v0, $zero, 0x2
    sh $v0, 0x5A($s1)
.L800A5668:
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A5680
     addiu $v0, $zero, -0x2
    sh $v0, 0x5A($s1)
.L800A5680:
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A56A8
     nop
    lw $v0, 0x68($s1)
    nop
    blez $v0, .L800A56A8
     addiu $v0, $zero, 0x2
    sh $v0, 0x48($s1)
.L800A56A8:
    jal func_80042DA8
     nop
    lh $v1, 0x62($s1)
    andi $v0, $v0, 0x3F
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A57B4
     nop
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A57C4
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
    bgez $a0, .L800A5724
     sh $v0, 0x4E($s1)
    addiu $a0, $a0, 0x3
.L800A5724:
    sra $s0, $a0, 2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800A5740
     nop
    sh $s0, 0x4E($s1)
.L800A5740:
    lw $v0, 0x68($s1)
    nop
    bgez $v0, .L800A575C
     nop
    lhu $v0, 0x56($s1)
    nop
    sh $v0, 0x4E($s1)
.L800A575C:
    lh $a0, 0x4E($s1)
    lh $v1, 0x56($s1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A5790
     subu $v1, $a0, $v1
    bgez $v1, .L800A5780
     nop
    addiu $v1, $v1, 0x7F
.L800A5780:
    lw $v0, 0x68($s1)
    sra $v1, $v1, 7
    subu $v0, $v0, $v1
    sw $v0, 0x68($s1)
.L800A5790:
    lh $v1, 0x5A($s1)
    nop
    blez $v1, .L800A57A8
     addu $v0, $v1, $zero
    j .L800A57B0
     addiu $v0, $v0, -0x1
.L800A57A8:
    bgez $v1, .L800A57B4
     addiu $v0, $v0, 0x1
.L800A57B0:
    sh $v0, 0x5A($s1)
.L800A57B4:
    lh $v0, 0x48($s1)
    nop
    beq $v0, $zero, .L800A5870
     nop
.L800A57C4:
    lhu $v0, 0x48($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x48($s1)
    sll $v0, $v0, 16
    bgez $v0, .L800A57E4
     lui $v0, 0x1B4E
    sh $zero, 0x48($s1)
.L800A57E4:
    lw $a0, 0x6C($s1)
    ori $v0, $v0, 0x81B5
    mult $a0, $v0
    sra $a0, $a0, 31
    lw $v0, 0x68($s1)
    mfhi $t1
    sra $v1, $t1, 5
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bgtz $v0, .L800A5818
     sw $v0, 0x68($s1)
    sh $zero, 0x48($s1)
    sw $zero, 0x68($s1)
.L800A5818:
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A5830
     addiu $v0, $zero, 0x1
    j .L800A5834
     sh $zero, 0x80($s1)
.L800A5830:
    sh $v0, 0x80($s1)
.L800A5834:
    lh $v0, 0xA0($s1)
    nop
    beq $v0, $zero, .L800A5864
     nop
    lui $v0, %hi(frames_since_start)
    lw $v0, %lo(frames_since_start)($v0)
    nop
    slti $v0, $v0, 0x96
    beq $v0, $zero, .L800A5864
     addiu $v0, $zero, 0x157C
    j .L800A58C8
     sh $v0, 0x54($s1)
.L800A5864:
    lhu $v0, 0x58($s1)
    j .L800A58C8
     sh $v0, 0x54($s1)
.L800A5870:
    lh $v0, 0xA2($s1)
    nop
    beq $v0, $zero, .L800A588C
     nop
    lhu $v0, 0x56($s1)
    j .L800A58C8
     sh $v0, 0x54($s1)
.L800A588C:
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
.L800A58C8:
    lh $v0, 0x82($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800A5914
     addiu $v0, $zero, 0x1
    lh $v1, 0x4C($s1)
    nop
    bne $v1, $v0, .L800A5914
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
.L800A5914:
    lh $v0, 0x60($s1)
    nop
    bne $v0, $zero, .L800A5AC8
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A5AC8
     nop
    jal func_80042DA8
     nop
    lh $v1, 0x62($s1)
    andi $v0, $v0, 0x3F
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A59D4
     nop
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A5990
     addu $v0, $v1, $zero
    bgez $v0, .L800A5978
     nop
    addiu $v0, $v0, 0x1F
.L800A5978:
    sra $v0, $v0, 5
    lhu $v1, 0x66($s1)
    lhu $a0, 0x7C($s1)
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x7C($s1)
.L800A5990:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A59D4
     nop
    lh $v0, 0x62($s1)
    nop
    bgez $v0, .L800A59BC
     nop
    addiu $v0, $v0, 0x1F
.L800A59BC:
    sra $v0, $v0, 5
    lhu $v1, 0x66($s1)
    lhu $a0, 0x7C($s1)
    addu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sh $a0, 0x7C($s1)
.L800A59D4:
    lui $v0, %hi(race_buttons)
    lhu $v0, %lo(race_buttons)($v0)
    nop
    beq $v0, $zero, .L800A5C0C
     nop
    lh $s0, 0x62($s1)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x1F
    slt $s0, $s0, $v0
    beq $s0, $zero, .L800A5C0C
     nop
    lhu $v0, 0x62($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v0, $zero, 0x19
    jal func_80042DA8
     subu $s0, $v0, $v1
    andi $v0, $v0, 0x3
    addiu $v0, $v0, -0x1
    mult $v0, $s0
    lhu $v0, 0x7C($s1)
    lw $v1, 0x68($s1)
    mflo $t1
    addu $v0, $v0, $t1
    blez $v1, .L800A5C0C
     sh $v0, 0x7C($s1)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L800A5C0C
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
    bne $v1, $v0, .L800A5AA4
     addiu $v0, $zero, 0xA
    j .L800A5C0C
     sh $v0, 0x48($s1)
.L800A5AA4:
    lh $v0, 0x4($s1)
    nop
    bgez $v0, .L800A5AB8
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0x3
.L800A5AB8:
    sra $v0, $v0, 2
    subu $v0, $v1, $v0
    j .L800A5C0C
     sh $v0, 0x4($s1)
.L800A5AC8:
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
    bgez $s0, .L800A5B20
     subu $v0, $zero, $s0
    lh $v1, 0x66($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A5B40
     addu $s3, $zero, $zero
    lh $v0, 0x50($s1)
    j .L800A5B40
     subu $s0, $v0, $v1
.L800A5B20:
    lh $v1, 0x66($s1)
    nop
    slt $v0, $v1, $s0
    beq $v0, $zero, .L800A5B40
     addu $s3, $zero, $zero
    lh $v0, 0x50($s1)
    nop
    addu $s0, $v1, $v0
.L800A5B40:
    sll $v0, $s6, 16
    sra $s5, $v0, 16
    addu $s4, $zero, $zero
.L800A5B4C:
    beq $s3, $s5, .L800A5BEC
     nop
    lui $v0, %hi(racers)
    addiu $v0, $v0, %lo(racers)
    addu $a0, $s4, $v0
    lh $v1, 0x0($s1)
    lh $v0, 0x0($a0)
    nop
    subu $s2, $v1, $v0
    bgez $s2, .L800A5B7C
     addu $v0, $s2, $zero
    subu $v0, $zero, $s2
.L800A5B7C:
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800A5BEC
     nop
    lh $v1, 0x7C($s1)
    lh $v0, 0x7C($a0)
    nop
    subu $s2, $v1, $v0
    bgez $s2, .L800A5BA4
     addu $v0, $s2, $zero
    subu $v0, $zero, $s2
.L800A5BA4:
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A5BC4
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x1F
    beq $v0, $zero, .L800A5BD4
     nop
.L800A5BC4:
    lh $v0, 0x7E($s1)
    nop
    beq $v0, $zero, .L800A5BEC
     nop
.L800A5BD4:
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x7
    addiu $v0, $v0, -0x3
    sll $v0, $v0, 4
    addu $s0, $s0, $v0
.L800A5BEC:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L800A5B4C
     addiu $s4, $s4, 0xA4
    lhu $v0, 0x7C($s1)
    nop
    addu $v0, $v0, $s0
    sh $v0, 0x7C($s1)
.L800A5C0C:
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A5CD4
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
    bgez $v0, .L800A5C5C
     addu $a0, $v1, $zero
    addiu $v0, $v0, 0x3FF
.L800A5C5C:
    sra $v1, $v0, 10
    lw $v0, 0x68($s1)
    addu $a0, $a0, $v1
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800A5CA0
     sh $a0, 0x4($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A5C88
     nop
    addiu $v0, $v0, 0x3
.L800A5C88:
    sra $v0, $v0, 2
    subu $v0, $a0, $v0
    sh $v0, 0x4($s1)
    addiu $v0, $zero, 0x5
    j .L800A5CD4
     sh $v0, 0x80($s1)
.L800A5CA0:
    sll $v0, $s6, 16
    lui $v1, %hi(last_racer)
    lw $v1, %lo(last_racer)($v1)
    sra $v0, $v0, 16
    bne $v1, $v0, .L800A5CD4
     sll $v0, $a0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A5CC8
     nop
    addiu $v0, $v0, 0x7
.L800A5CC8:
    sra $v0, $v0, 3
    addu $v0, $a0, $v0
    sh $v0, 0x4($s1)
.L800A5CD4:
    lh $v0, 0x48($s1)
    nop
    bne $v0, $zero, .L800A5DB4
     nop
    lh $a0, 0x82($s1)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800A5DB4
     addiu $v0, $zero, 0x2
    lh $v1, 0x6($s1)
    nop
    beq $v1, $v0, .L800A5D5C
     nop
    lh $v0, 0x0($s1)
    lh $v1, 0x98($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5DB4
     addiu $v0, $a0, 0x7
    lh $v1, 0x4($s1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A5D38
     nop
    break 7
.L800A5D38:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A5D50
     lui $at, 0x8000
    bne $v1, $at, .L800A5D50
     nop
    break 6
.L800A5D50:
    mflo $v0
    j .L800A5DB0
     subu $v1, $v1, $v0
.L800A5D5C:
    lh $v0, 0x0($s1)
    lh $v1, 0x98($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5DB4
     addiu $v0, $a0, 0x8
    lh $v1, 0x4($s1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A5D8C
     nop
    break 7
.L800A5D8C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A5DA4
     lui $at, 0x8000
    bne $v1, $at, .L800A5DA4
     nop
    break 6
.L800A5DA4:
    mflo $v0
    nop
    subu $v1, $v1, $v0
.L800A5DB0:
    sh $v1, 0x4($s1)
.L800A5DB4:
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
    beq $s0, $zero, .L800A5E14
     nop
    lh $v0, 0x4($s1)
    nop
    mult $v0, $s0
    mflo $v1
    bgez $v1, .L800A5E08
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L800A5E08:
    sra $v0, $v1, 2
    subu $v0, $a0, $v0
    sh $v0, 0x4($s1)
.L800A5E14:
    lh $v1, 0x7C($s1)
    nop
    slti $v0, $v1, 0xD9
    bne $v0, $zero, .L800A5E30
     slti $v0, $v1, 0x30
    j .L800A5E38
     addiu $v0, $zero, 0xD8
.L800A5E30:
    beq $v0, $zero, .L800A5E3C
     addiu $v0, $zero, 0x30
.L800A5E38:
    sh $v0, 0x7C($s1)
.L800A5E3C:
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
    bgez $v0, .L800A5E90
     nop
    addiu $v0, $v0, 0xFF
.L800A5E90:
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
    bgez $v0, .L800A5ECC
     nop
    addiu $v0, $v0, 0xFF
.L800A5ECC:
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
    bgez $a0, .L800A5F08
     nop
    addiu $a0, $a0, 0xFF
.L800A5F08:
    lh $v0, 0x2($s1)
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    addiu $v0, $v0, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A5F28
     nop
    break 7
.L800A5F28:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A5F40
     lui $at, 0x8000
    bne $v0, $at, .L800A5F40
     nop
    break 6
.L800A5F40:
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
    bgez $v0, .L800A5F94
     sra $a1, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $a1, $v0, 8
.L800A5F94:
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
    bgez $v0, .L800A5FCC
     nop
    addiu $v0, $v0, 0xFF
.L800A5FCC:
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
    bgez $v0, .L800A600C
     sra $v1, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $v1, $v0, 8
.L800A600C:
    sw $v1, 0x58($sp)
    lh $v0, 0x10($s1)
    addiu $a0, $sp, 0x40
    sw $zero, 0x44($sp)
    subu $v0, $a1, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x14($s1)
    addu $a1, $a0, $zero
    subu $v1, $v1, $v0
    jal func_8003A08C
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
    beq $a0, $zero, .L800A60E8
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
.L800A60E8:
    lh $v0, 0x0($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, 0x0($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lh $a0, 0xE($v1)
    nop
    beq $a0, $zero, .L800A63C4
     nop
    jal StartCourseModel
     nop
    j .L800A63C4
     nop
.L800A6124:
    lhu $v0, 0x84($s1)
    lh $a0, 0x7C($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800A63C4
     subu $a2, $v1, $a0
    lui $v0, %hi(race_has_started)
    lw $v0, %lo(race_has_started)($v0)
    nop
    beq $v0, $zero, .L800A63C4
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A63C4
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
    bgez $v0, .L800A61D4
     nop
    addiu $v0, $v0, 0xFF
.L800A61D4:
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
    bgez $v0, .L800A6224
     nop
    addiu $v0, $v0, 0xFF
.L800A6224:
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
    bgez $v0, .L800A6274
     nop
    addiu $v0, $v0, 0xFF
.L800A6274:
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
    bgez $v0, .L800A62C4
     nop
    addiu $v0, $v0, 0xFF
.L800A62C4:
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
    bgez $v0, .L800A6314
     nop
    addiu $v0, $v0, 0xFF
.L800A6314:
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
    bgez $v0, .L800A6364
     addiu $a0, $sp, 0x40
    addiu $v0, $v0, 0xFF
.L800A6364:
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
    jal func_8003A08C
     sw $v0, 0x48($sp)
    lh $a0, 0x40($sp)
    lh $a1, 0x48($sp)
    jal GetRaceDirectionAngle
     nop
    sh $v0, 0x3A($s1)
    sh $v0, 0x32($s1)
.L800A63C4:
    lui $v0, %hi(course_length)
    lw $v0, %lo(course_length)($v0)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, -0xA
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A6574
     nop
    lh $v0, 0x7E($s1)
    nop
    bne $v0, $zero, .L800A6574
     addiu $v0, $zero, -0x1
    lhu $v1, 0x40($s1)
    lhu $a0, 0x42($s1)
    lhu $a1, 0x44($s1)
    sh $v0, 0x7E($s1)
    sh $v1, 0x28($s1)
    sh $a0, 0x2A($s1)
    sh $a1, 0x2C($s1)
    lui $v0, %hi(D_800B763C)
    lh $v0, %lo(D_800B763C)($v0)
    nop
    blez $v0, .L800A6424
     addiu $s0, $zero, 0x1
    addiu $s0, $v0, 0x1
.L800A6424:
    lui $v1, %hi(D_800B76E0)
    lh $v1, %lo(D_800B76E0)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6440
     nop
    addiu $s0, $v1, 0x1
.L800A6440:
    lui $v1, %hi(D_800B7784)
    lh $v1, %lo(D_800B7784)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A645C
     nop
    addiu $s0, $v1, 0x1
.L800A645C:
    lui $v1, %hi(D_800B7828)
    lh $v1, %lo(D_800B7828)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6478
     nop
    addiu $s0, $v1, 0x1
.L800A6478:
    lui $v1, %hi(D_800B78CC)
    lh $v1, %lo(D_800B78CC)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A6494
     nop
    addiu $s0, $v1, 0x1
.L800A6494:
    lui $v1, %hi(D_800B7970)
    lh $v1, %lo(D_800B7970)($v1)
    nop
    slt $v0, $v1, $s0
    bne $v0, $zero, .L800A64B0
     addiu $v0, $zero, 0x1
    addiu $s0, $v1, 0x1
.L800A64B0:
    bne $s0, $v0, .L800A64FC
     sh $s0, 0x70($s1)
    sll $v0, $s6, 16
    lui $v1, %hi(player_takes_part)
    lw $v1, %lo(player_takes_part)($v1)
    sra $v0, $v0, 16
    lui $at, %hi(winning_racer)
    sw $v0, %lo(winning_racer)($at)
    bne $v1, $zero, .L800A6500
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
.L800A64FC:
    addiu $v0, $zero, 0x2
.L800A6500:
    bne $s0, $v0, .L800A6510
     addiu $v0, $zero, -0x1
    lui $at, %hi(second_place_taken)
    sw $v0, %lo(second_place_taken)($at)
.L800A6510:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A6574
     sll $v0, $s6, 16
    bne $v0, $zero, .L800A6574
     addiu $v0, $zero, 0x1
    lui $v1, %hi(D_800B763C)
    lh $v1, %lo(D_800B763C)($v1)
    nop
    bne $v1, $v0, .L800A6550
     nop
    lui $v0, %hi(race_won_song)
    addiu $v0, $v0, %lo(race_won_song)
    j .L800A6558
     nop
.L800A6550:
    lui $v0, %hi(race_lost_song)
    addiu $v0, $v0, %lo(race_lost_song)
.L800A6558:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    addiu $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800A6574:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, 0xBB9
    bne $v0, $zero, .L800A6594
     addiu $v0, $a0, -0x1000
    sh $v0, 0x32($s1)
.L800A6594:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, -0xBB8
    beq $v0, $zero, .L800A65B4
     addiu $v0, $a0, 0x1000
    sh $v0, 0x32($s1)
.L800A65B4:
    lh $v0, 0x32($s1)
    lh $a0, 0x3A($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    bgez $v1, .L800A65D4
     nop
    addiu $v1, $v1, 0x3
.L800A65D4:
    sra $v1, $v1, 2
    beq $s7, $zero, .L800A6698
     sh $v1, 0x32($s1)
    sll $a0, $v1, 16
    jal rsin
     sra $a0, $a0, 16
    mult $v0, $s7
    mflo $v1
    bgez $v1, .L800A6600
     nop
    addiu $v1, $v1, 0x3F
.L800A6600:
    sra $v1, $v1, 6
    lw $v0, 0x18($s1)
    lh $a0, 0x32($s1)
    addu $v0, $v0, $v1
    jal rcos
     sw $v0, 0x18($s1)
    subu $v0, $zero, $v0
    mult $v0, $s7
    mflo $v1
    bgez $v1, .L800A6630
     nop
    addiu $v1, $v1, 0x3F
.L800A6630:
    sra $v1, $v1, 6
    lw $v0, 0x20($s1)
    lw $a0, 0x18($s1)
    addu $v0, $v0, $v1
    bgez $a0, .L800A664C
     sw $v0, 0x20($s1)
    addiu $a0, $a0, 0xFFF
.L800A664C:
    sra $v1, $a0, 12
    lhu $v0, 0x10($s1)
    lw $a1, 0x20($s1)
    addu $v0, $v0, $v1
    bgez $a1, .L800A6668
     sh $v0, 0x10($s1)
    addiu $a1, $a1, 0xFFF
.L800A6668:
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
.L800A6698:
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
    beq $a2, $zero, .L800A6880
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
    bne $a2, $zero, .L800A685C
     nop
    break 7
.L800A685C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A6874
     lui $at, 0x8000
    bne $v0, $at, .L800A6874
     nop
    break 6
.L800A6874:
    mflo $s0
    j .L800A6884
     nop
.L800A6880:
    lh $s0, 0x12($s1)
.L800A6884:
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

# @routine chocobo 800A68D4 FollowRacerWithCamera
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
    beq $v0, $a0, .L800A6B88
     sll $v0, $a0, 2
    sw $a0, 0x0($v1)
    lui $s0, %hi(D_800B79A4)
    addiu $s0, $s0, %lo(D_800B79A4)
    addu $a3, $s0, $zero
    addiu $v1, $s0, -0x3D8
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a2, $v0, $v1
    addiu $t0, $a2, 0xA0
.L800A6924:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A6924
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
    bgez $v0, .L800A69B0
     nop
    addiu $v0, $v0, 0xFF
.L800A69B0:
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
    bgez $v0, .L800A6A00
     nop
    addiu $v0, $v0, 0xFF
.L800A6A00:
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
    bgez $v0, .L800A6A50
     nop
    addiu $v0, $v0, 0xFF
.L800A6A50:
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
    bgez $v0, .L800A6AA0
     nop
    addiu $v0, $v0, 0xFF
.L800A6AA0:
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
    bgez $v0, .L800A6AF0
     nop
    addiu $v0, $v0, 0xFF
.L800A6AF0:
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
    bgez $v0, .L800A6B40
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xFF
.L800A6B40:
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
    jal func_8003A08C
     sw $v1, 0x18($sp)
    lh $a0, 0x10($sp)
    lh $a1, 0x18($sp)
    jal GetRaceDirectionAngle
     nop
    sh $v0, 0x3A($s0)
.L800A6B88:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine chocobo 800A6B9C PlaceCameraRacer
# WHAT IT DOES: sets the camera's racer on a given step of the course, with a given speed.
# HOW: copies a racer's record for all else, and works out place, aim and angle for the middle lane.
# Entry: the number of the racer that is copied, the speed and the step of the course. Exit: nothing.
.section .text.PlaceCameraRacer, "ax", @progbits
.globl PlaceCameraRacer
PlaceCameraRacer:
    addiu $sp, $sp, -0x28
    addu $t2, $a1, $zero
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_800B79A4)
    addiu $s0, $s0, %lo(D_800B79A4)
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
.L800A6BE0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800A6BE0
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
    bne $v1, $zero, .L800A6C3C
     nop
    break 7
.L800A6C3C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A6C54
     lui $at, 0x8000
    bne $v0, $at, .L800A6C54
     nop
    break 6
.L800A6C54:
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
    bgez $v0, .L800A6CB8
     nop
    addiu $v0, $v0, 0xFF
.L800A6CB8:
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
    bgez $v0, .L800A6CF4
     nop
    addiu $v0, $v0, 0xFF
.L800A6CF4:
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
    bgez $v0, .L800A6D30
     nop
    addiu $v0, $v0, 0xFF
.L800A6D30:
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
    bgez $v0, .L800A6D7C
     nop
    addiu $v0, $v0, 0xFF
.L800A6D7C:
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
    bgez $v0, .L800A6DB8
     nop
    addiu $v0, $v0, 0xFF
.L800A6DB8:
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
    bgez $v0, .L800A6DF4
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xFF
.L800A6DF4:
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
    jal func_8003A08C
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
