# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A6E50 MoveCameraRacer
# WHAT IT DOES: moves the camera's racer on by one frame.
# HOW: the same steps as for a real racer, but it keeps to the middle lane. Where it comes to a new step of the course it
#      starts the standing model and the sound that belong there. It takes the speed of the racer it follows, faster the
#      farther it is behind, and stands when it is ahead. It keeps the height of the ground under both of them.
# Entry: not 0 when it is to follow the racer; else it keeps its speed. Exit: nothing.
.section .text.MoveCameraRacer, "ax", @progbits
.globl MoveCameraRacer
MoveCameraRacer:
    lui $v1, %hi(D_800B79A6)
    lh $v1, %lo(D_800B79A6)($v1)
    addiu $sp, $sp, -0x88
    sw $ra, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(course_segments)
    lw $v1, %lo(course_segments)($v1)
    sll $v0, $v0, 3
    addu $a2, $v1, $v0
    lh $v0, 0x8($a2)
    lh $v1, 0x0($a2)
    addu $s4, $a0, $zero
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0xC($a2)
    lh $v1, 0x4($a2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lui $v0, %hi(D_800B79B4)
    lh $v0, %lo(D_800B79B4)($v0)
    lh $v1, 0x0($a2)
    addiu $a1, $sp, 0x20
    sw $zero, 0x24($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lui $v0, %hi(D_800B79B8)
    lh $v0, %lo(D_800B79B8)($v0)
    lh $v1, 0x4($a2)
    addu $a2, $a0, $zero
    subu $v0, $v0, $v1
    jal OuterProduct12
     sw $v0, 0x28($sp)
    lw $v0, 0x14($sp)
    lui $s1, %hi(D_800B79A4)
    addiu $s1, $s1, %lo(D_800B79A4)
    bltz $v0, .L800A7388
     nop
    lh $v0, 0x0($s1)
    lui $at, %hi(D_800B7A28)
    sh $zero, %lo(D_800B7A28)($at)
    addu $s0, $v0, $zero
    addiu $s3, $v0, 0x3C
    slt $v0, $s0, $s3
    beq $v0, $zero, .L800A6FF0
     nop
.L800A6F24:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s0, $v1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A6F44
     nop
    break 7
.L800A6F44:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A6F5C
     lui $at, 0x8000
    bne $v0, $at, .L800A6F5C
     nop
    break 6
.L800A6F5C:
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
    bltz $v0, .L800A6FF0
     nop
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L800A6F24
     nop
.L800A6FF0:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addu $v0, $s2, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A7018
     nop
    break 7
.L800A7018:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A7030
     lui $at, 0x8000
    bne $v0, $at, .L800A7030
     nop
    break 6
.L800A7030:
    mfhi $v1
    lui $t0, %hi(course_segments)
    lw $t0, %lo(course_segments)($t0)
    lhu $v0, 0x2($s1)
    nop
    sh $v0, 0x0($s1)
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lh $a0, 0x7C($s1)
    addu $a1, $v0, $t0
    sh $v1, 0x2($s1)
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
    bgez $v0, .L800A709C
     nop
    addiu $v0, $v0, 0xFF
.L800A709C:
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
    mflo $t1
    addu $v0, $v1, $t1
    bgez $v0, .L800A70D8
     nop
    addiu $v0, $v0, 0xFF
.L800A70D8:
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
    mflo $t1
    addu $a1, $v1, $t1
    bgez $a1, .L800A7114
     nop
    addiu $a1, $a1, 0xFF
.L800A7114:
    lh $v0, 0x2($s1)
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    addiu $v0, $v0, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A7134
     nop
    break 7
.L800A7134:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A714C
     lui $at, 0x8000
    bne $v0, $at, .L800A714C
     nop
    break 6
.L800A714C:
    mfhi $a0
    sra $v0, $a1, 8
    sh $v0, 0x2C($s1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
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
    bgez $v0, .L800A71A0
     sra $t0, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $t0, $v0, 8
.L800A71A0:
    sw $t0, 0x50($sp)
    lh $v1, 0x2($a0)
    lh $v0, 0x7C($s1)
    nop
    mult $v1, $v0
    mflo $v1
    lh $v0, 0xA($a0)
    nop
    mult $v0, $a3
    mflo $t1
    addu $v0, $v1, $t1
    bgez $v0, .L800A71D8
     nop
    addiu $v0, $v0, 0xFF
.L800A71D8:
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
    bgez $v0, .L800A7214
     addiu $a0, $sp, 0x40
    addiu $v0, $v0, 0xFF
.L800A7214:
    addu $a1, $a0, $zero
    sra $v1, $v0, 8
    sw $v1, 0x58($sp)
    sw $zero, 0x44($sp)
    lh $v0, 0x10($s1)
    lh $a2, 0x14($s1)
    subu $v0, $t0, $v0
    subu $v1, $v1, $a2
    sw $v0, 0x40($sp)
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
    lh $v1, 0xE($v0)
    nop
    beq $v1, $zero, .L800A728C
     nop
    jal StartCourseModel
     addu $a0, $v1, $zero
.L800A728C:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A7388
     nop
    lh $v0, 0x0($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, 0x0($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lh $v1, 0x6($v1)
    nop
    beq $v1, $zero, .L800A7388
     addiu $v1, $v1, -0x1
    lui $a0, %hi(race_course)
    lw $a0, %lo(race_course)($a0)
    nop
    lw $v0, 0x44($a0)
    sll $v1, $v1, 4
    addu $v0, $v1, $v0
    lhu $v0, 0x0($v0)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v0, $v1, $v0
    lhu $v0, 0x2($v0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v0, $v1, $v0
    lhu $v0, 0x4($v0)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v0, $v1, $v0
    lhu $v0, 0x6($v0)
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v0, $v1, $v0
    lhu $v0, 0x8($v0)
    lui $at, %hi(sound_fourth_value)
    sw $v0, %lo(sound_fourth_value)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v0, $v1, $v0
    lhu $v0, 0xA($v0)
    lui $at, %hi(sound_fifth_value)
    sw $v0, %lo(sound_fifth_value)($at)
    lw $v0, 0x44($a0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0xC($v1)
    lui $at, %hi(D_8009A018)
    sw $v0, %lo(D_8009A018)($at)
    jal RunSoundCommand
     nop
.L800A7388:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, 0xBB9
    bne $v0, $zero, .L800A73A8
     addiu $v0, $a0, -0x1000
    sh $v0, 0x32($s1)
.L800A73A8:
    lh $v0, 0x32($s1)
    lh $v1, 0x3A($s1)
    addu $a0, $v0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, -0xBB8
    beq $v0, $zero, .L800A73C8
     addiu $v0, $a0, 0x1000
    sh $v0, 0x32($s1)
.L800A73C8:
    lh $v0, 0x32($s1)
    lh $a0, 0x3A($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A73E8
     nop
    addiu $v0, $v0, 0x7
.L800A73E8:
    sra $v0, $v0, 3
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    jal rsin
     sh $v0, 0x32($s1)
    lh $v1, 0x4($s1)
    nop
    mult $v0, $v1
    mflo $v1
    bgez $v1, .L800A7418
     nop
    addiu $v1, $v1, 0x3F
.L800A7418:
    sra $v1, $v1, 6
    lw $v0, 0x18($s1)
    lh $a0, 0x32($s1)
    addu $v0, $v0, $v1
    jal rcos
     sw $v0, 0x18($s1)
    lh $v1, 0x4($s1)
    subu $v0, $zero, $v0
    mult $v0, $v1
    mflo $v1
    bgez $v1, .L800A744C
     nop
    addiu $v1, $v1, 0x3F
.L800A744C:
    sra $v1, $v1, 6
    lw $v0, 0x20($s1)
    lw $a0, 0x18($s1)
    addu $v0, $v0, $v1
    bgez $a0, .L800A7468
     sw $v0, 0x20($s1)
    addiu $a0, $a0, 0xFFF
.L800A7468:
    sra $v1, $a0, 12
    lhu $v0, 0x10($s1)
    lw $a3, 0x20($s1)
    addu $v0, $v0, $v1
    bgez $a3, .L800A7484
     sh $v0, 0x10($s1)
    addiu $a3, $a3, 0xFFF
.L800A7484:
    lui $a2, 0x8000
    ori $a2, $a2, 0xFFF
    addiu $a0, $sp, 0x20
    addiu $a1, $sp, 0x10
    lhu $v0, 0x14($s1)
    sra $v1, $a3, 12
    addu $v0, $v0, $v1
    lw $v1, 0x20($s1)
    lui $s0, %hi(course_segments)
    addiu $s0, $s0, %lo(course_segments)
    sh $v0, 0x14($s1)
    lw $v0, 0x18($s1)
    and $v1, $v1, $a2
    sw $v1, 0x20($s1)
    lh $v1, 0x2($s1)
    and $v0, $v0, $a2
    sw $v0, 0x18($s1)
    lw $a3, 0x0($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x8($v0)
    lh $v0, 0x0($v0)
    lh $a2, 0x2($s1)
    subu $v1, $v1, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    sw $v1, 0x10($sp)
    lh $v1, 0xA($v0)
    lh $v0, 0x2($v0)
    lh $a2, 0x2($s1)
    subu $v1, $v1, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    sw $v1, 0x14($sp)
    lh $v1, 0xC($v0)
    lh $v0, 0x4($v0)
    lh $a2, 0x2($s1)
    subu $v1, $v1, $v0
    sw $v1, 0x18($sp)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lh $a2, 0x0($s1)
    lh $v1, 0x0($v1)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v0, 0x0($v0)
    lh $a2, 0x2($s1)
    subu $v1, $v1, $v0
    sw $v1, 0x20($sp)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lh $a2, 0x0($s1)
    lh $v1, 0x2($v1)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v0, 0x2($v0)
    lh $a2, 0x2($s1)
    subu $v1, $v1, $v0
    sw $v1, 0x24($sp)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lh $a2, 0x0($s1)
    lh $v1, 0x4($v1)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v0, 0x4($v0)
    addiu $a2, $sp, 0x30
    subu $v1, $v1, $v0
    jal OuterProduct12
     sw $v1, 0x28($sp)
    lw $a1, 0x34($sp)
    nop
    beq $a1, $zero, .L800A7764
     nop
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    lw $a3, 0x0($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(racers)
    addu $at, $at, $v0
    lh $v1, %lo(racers)($at)
    lh $a0, 0x10($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lh $v1, 0x0($v0)
    lw $t1, 0x30($sp)
    subu $v1, $v1, $a0
    mult $v1, $t1
    lh $v1, 0x4($v0)
    lh $a0, 0x14($s1)
    mflo $a2
    lw $t0, 0x38($sp)
    subu $v1, $v1, $a0
    mult $v1, $t0
    mflo $v1
    lh $v0, 0x2($v0)
    nop
    mult $a1, $v0
    mflo $t3
    addu $v0, $a2, $v1
    addu $v0, $v0, $t3
    div $zero, $v0, $a1
    bne $a1, $zero, .L800A7688
     nop
    break 7
.L800A7688:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A76A0
     lui $at, 0x8000
    bne $v0, $at, .L800A76A0
     nop
    break 6
.L800A76A0:
    mflo $s0
    lui $v1, %hi(D_800B75A8)
    lw $v1, %lo(D_800B75A8)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $s0
    bgez $v0, .L800A76C8
     nop
    addiu $v0, $v0, 0x7
.L800A76C8:
    lh $a0, 0x0($s1)
    sra $v0, $v0, 3
    lui $at, %hi(D_800B75A8)
    sw $v0, %lo(D_800B75A8)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    lh $v0, 0x0($v1)
    lh $a0, 0x10($s1)
    nop
    subu $v0, $v0, $a0
    mult $v0, $t1
    lh $v0, 0x4($v1)
    lh $a0, 0x14($s1)
    mflo $a2
    subu $v0, $v0, $a0
    nop
    mult $v0, $t0
    mflo $a0
    lh $v0, 0x2($v1)
    nop
    mult $a1, $v0
    mflo $v1
    addu $v0, $a2, $a0
    addu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L800A7740
     nop
    break 7
.L800A7740:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A7758
     lui $at, 0x8000
    bne $v0, $at, .L800A7758
     nop
    break 6
.L800A7758:
    mflo $s0
    j .L800A7768
     nop
.L800A7764:
    lh $s0, 0x12($s1)
.L800A7768:
    lh $v0, 0xA($s1)
    nop
    addu $v0, $v0, $s0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x12($s1)
    beq $s4, $zero, .L800A781C
     sh $v0, 0xA($s1)
    lui $v0, %hi(race_has_started)
    lw $v0, %lo(race_has_started)($v0)
    nop
    beq $v0, $zero, .L800A781C
     nop
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(racers)
    addiu $v1, $v1, %lo(racers)
    addu $v0, $v0, $v1
    lhu $a1, 0x4($v0)
    lh $a0, 0x0($v0)
    lh $v1, 0x0($s1)
    sh $a1, 0x4($s1)
    lh $v0, 0x7E($v0)
    nop
    bne $v0, $zero, .L800A781C
     subu $s2, $a0, $v1
    bgtz $s2, .L800A77FC
     slti $v0, $s2, 0x3
    j .L800A781C
     sh $zero, 0x4($s1)
.L800A77FC:
    bne $v0, $zero, .L800A781C
     sll $v1, $s2, 2
    addu $v1, $v1, $s2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $a1, $v0
    sh $v0, 0x4($s1)
.L800A781C:
    lw $ra, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine chocobo 800A7840 StartRaceCamera
# WHAT IT DOES: switches to another camera of the course.
# HOW: a racer that comes to a step of the course with a camera calls this. In a race with the player the chasing camera
#      stays, and only the numbers are kept.
# Entry: the number of the camera, from 1 on, and of the racer. Exit: nothing.
.section .text.StartRaceCamera, "ax", @progbits
.globl StartRaceCamera
StartRaceCamera:
    addu $a3, $a0, $zero
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    addiu $v1, $zero, -0x1
    bne $v0, $v1, .L800A787C
     addu $a2, $a1, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(race_camera)
    sb $v0, %lo(race_camera)($at)
    lui $at, %hi(kept_followed_racer)
    sh $a2, %lo(kept_followed_racer)($at)
    lui $at, %hi(kept_race_camera)
    sh $a3, %lo(kept_race_camera)($at)
    j .L800A791C
     nop
.L800A787C:
    lui $at, %hi(camera_racer_is_unset)
    sw $v1, %lo(camera_racer_is_unset)($at)
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    beq $a0, $v1, .L800A791C
     sll $v0, $a1, 16
    sra $v0, $v0, 16
    lui $at, %hi(followed_racer)
    sw $v0, %lo(followed_racer)($at)
    lui $at, %hi(course_camera_racer)
    sw $v0, %lo(course_camera_racer)($at)
    sll $v0, $a0, 2
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    addu $v0, $v0, $a0
    lw $v1, 0x38($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $a2, %hi(race_camera)
    addiu $a2, $a2, %lo(race_camera)
    lwl $v1, -0x11($v0)
    lwr $v1, -0x14($v0)
    lwl $a0, -0xD($v0)
    lwr $a0, -0x10($v0)
    lwl $a1, -0x9($v0)
    lwr $a1, -0xC($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    swl $a1, 0xB($a2)
    swr $a1, 0x8($a2)
    lwl $v1, -0x5($v0)
    lwr $v1, -0x8($v0)
    lwl $a0, -0x1($v0)
    lwr $a0, -0x4($v0)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    swl $a0, 0x13($a2)
    swr $a0, 0x10($a2)
.L800A791C:
    jr $ra
     nop

# @routine chocobo 800A7924 BuildRaceLookMatrix
# WHAT IT DOES: makes the matrix of a view from one point to another.
# HOW: the direction, an axis at right angles to it and to the vertical, and one at right angles to both are its rows. The
#      eye's place is turned by it and taken away.
# Entry: where the matrix goes, the eye and the point it looks at. Exit: nothing.
.section .text.BuildRaceLookMatrix, "ax", @progbits
.globl BuildRaceLookMatrix
BuildRaceLookMatrix:
    addiu $sp, $sp, -0x68
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x60($sp)
    addu $s4, $a1, $zero
    sw $ra, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    lui $a1, %hi(D_800A0068)
    addiu $a1, $a1, %lo(D_800A0068)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x40($sp)
    sw $v1, 0x44($sp)
    sw $a0, 0x48($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4C($sp)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($s4)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($s4)
    addiu $s2, $sp, 0x30
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($s4)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    addu $a0, $s2, $zero
    addiu $s3, $sp, 0x40
    addu $a1, $s3, $zero
    jal OuterProduct12
     addiu $a2, $sp, 0x10
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x20
    jal func_8003A08C
     addu $a1, $s0, $zero
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    jal OuterProduct12
     addiu $a2, $sp, 0x10
    addiu $a0, $sp, 0x10
    jal func_8003A08C
     addu $a1, $s3, $zero
    lw $v0, 0x20($sp)
    nop
    sh $v0, 0x0($s1)
    lw $v0, 0x24($sp)
    nop
    sh $v0, 0x2($s1)
    lw $v0, 0x28($sp)
    nop
    sh $v0, 0x4($s1)
    lw $v0, 0x40($sp)
    nop
    sh $v0, 0x6($s1)
    lw $v0, 0x44($sp)
    nop
    sh $v0, 0x8($s1)
    lw $v0, 0x48($sp)
    nop
    sh $v0, 0xA($s1)
    lw $v0, 0x30($sp)
    addu $a0, $s1, $zero
    sh $v0, 0xC($s1)
    lw $v0, 0x34($sp)
    addu $a1, $s4, $zero
    sh $v0, 0xE($s1)
    lw $v0, 0x38($sp)
    addiu $a2, $sp, 0x10
    jal ApplyMatrix
     sh $v0, 0x10($s1)
    lw $v0, 0x10($sp)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x14($s1)
    lw $v0, 0x14($sp)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x18($s1)
    lw $v0, 0x18($sp)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x1C($s1)
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine chocobo 800A7AB8 ChooseRaceCamera
# WHAT IT DOES: gets the camera's racer ready for the camera in use, and goes over to the winner at the end.
# HOW: a camera of kind 2 sets it on its own step of the course, with none, half, all or twice the speed of the racer it
#      follows. Any other kind sets it beside that racer. When a racer stands, or the player is in, camera 10 circles the
#      winner.
# Entry: nothing. Exit: nothing.
.section .text.ChooseRaceCamera, "ax", @progbits
.globl ChooseRaceCamera
ChooseRaceCamera:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(race_camera)
    lb $v1, %lo(race_camera)($v1)
    addiu $v0, $zero, 0x2
    sw $ra, 0x14($sp)
    bne $v1, $v0, .L800A7C08
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800F5055)
    lb $a0, %lo(D_800F5055)($a0)
    addiu $v0, $zero, 0x1
    beq $a0, $v0, .L800A7B20
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L800A7B00
     nop
    beq $a0, $zero, .L800A7B18
     nop
    j .L800A7BD0
     nop
.L800A7B00:
    beq $a0, $v1, .L800A7B68
     addiu $v0, $zero, 0x3
    beq $a0, $v0, .L800A7B9C
     nop
    j .L800A7BD0
     nop
.L800A7B18:
    j .L800A7BD0
     addu $a1, $zero, $zero
.L800A7B20:
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B75D0)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800B75D0)($at)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    j .L800A7BD0
     sra $a1, $v1, 1
.L800A7B68:
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B75D0)
    addu $at, $at, $v0
    lh $a1, %lo(D_800B75D0)($at)
    j .L800A7BD0
     nop
.L800A7B9C:
    lui $v0, %hi(followed_racer)
    lw $v0, %lo(followed_racer)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800B75D0)
    addu $at, $at, $v1
    lh $v0, %lo(D_800B75D0)($at)
    nop
    sll $a1, $v0, 1
.L800A7BD0:
    lui $s0, %hi(camera_racer_is_unset)
    addiu $s0, $s0, %lo(camera_racer_is_unset)
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A7C18
     nop
    lui $a0, %hi(followed_racer)
    lw $a0, %lo(followed_racer)($a0)
    lui $a2, %hi(D_800F505E)
    lh $a2, %lo(D_800F505E)($a2)
    jal PlaceCameraRacer
     nop
    j .L800A7C18
     sw $zero, 0x0($s0)
.L800A7C08:
    lui $a0, %hi(followed_racer)
    lw $a0, %lo(followed_racer)($a0)
    jal FollowRacerWithCamera
     nop
.L800A7C18:
    lui $v0, %hi(standing_racer_frames)
    lw $v0, %lo(standing_racer_frames)($v0)
    nop
    beq $v0, $zero, .L800A7C40
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A7C68
     nop
.L800A7C40:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A7C90
     nop
    lui $v0, %hi(D_800B764A)
    lh $v0, %lo(D_800B764A)($v0)
    nop
    beq $v0, $zero, .L800A7C90
     nop
.L800A7C68:
    lui $v1, %hi(winning_racer)
    lw $v1, %lo(winning_racer)($v1)
    addiu $v0, $zero, 0xA
    lui $at, %hi(race_camera)
    sb $v0, %lo(race_camera)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(camera_view_begins_anew)
    sw $v0, %lo(camera_view_begins_anew)($at)
    lui $at, %hi(followed_racer)
    sw $v1, %lo(followed_racer)($at)
.L800A7C90:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine chocobo 800A7CA4 UpdateRaceCamera
# WHAT IT DOES: works out the view of this frame and which part of the course is in it.
# HOW: each kind of camera has its own way. 1 stands at a fixed place and looks at the racer or at another place. 2 rides on
#      the camera's racer. 3 swings around the racer, 10 circles the winner. All others chase the racer from one of three
#      seats and get there bit by bit.
# Entry: nothing. Exit: nothing; the eye, the point it looks at and the first and last step in view are globals, and the
#      view is in the geometry processor.
.section .text.UpdateRaceCamera, "ax", @progbits
.globl UpdateRaceCamera
UpdateRaceCamera:
    addiu $sp, $sp, -0x50
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal ChooseRaceCamera
     sw $s0, 0x38($sp)
    lui $v0, %hi(race_camera)
    lbu $v0, %lo(race_camera)($v0)
    nop
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 24
    sra $v1, $v0, 24
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L800A7D00
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0078)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0078)($at)
    nop
    jr $v0
     nop
.L800A7D00:
    lui $s1, %hi(D_800B79A4)
    addiu $s1, $s1, %lo(D_800B79A4)
    lui $a1, %hi(course_length)
    lw $a1, %lo(course_length)($a1)
    lh $a0, 0x0($s1)
    addiu $v0, $a1, -0xA
    addu $v0, $a0, $v0
    div $zero, $v0, $a1
    bne $a1, $zero, .L800A7D2C
     nop
    break 7
.L800A7D2C:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A7D44
     lui $at, 0x8000
    bne $v0, $at, .L800A7D44
     nop
    break 6
.L800A7D44:
    mfhi $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    lui $a0, %hi(course_segments)
    lw $a0, %lo(course_segments)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lui $at, %hi(view_first_segment)
    sw $v1, %lo(view_first_segment)($at)
    lbu $v0, 0x12($v0)
    nop
    addu $v1, $v1, $v0
    div $zero, $v1, $a1
    bne $a1, $zero, .L800A7D84
     nop
    break 7
.L800A7D84:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A7D9C
     lui $at, 0x8000
    bne $v1, $at, .L800A7D9C
     nop
    break 6
.L800A7D9C:
    mfhi $a1
    lui $s0, %hi(camera_seat_number)
    addiu $s0, $s0, %lo(camera_seat_number)
    lw $v1, 0x0($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $v1, %hi(D_800B75A8)
    lw $v1, %lo(D_800B75A8)($v1)
    lui $at, %hi(camera_seats)
    addu $at, $at, $v0
    lhu $v0, %lo(camera_seats)($at)
    lui $a0, %hi(D_800B79D6)
    lh $a0, %lo(D_800B79D6)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B134A)
    sh $v0, %lo(D_800B134A)($at)
    lui $at, %hi(view_last_segment)
    sw $a1, %lo(view_last_segment)($at)
    jal rsin
     addiu $s1, $s1, -0x3D8
    lui $a3, %hi(camera_eye_goal)
    addiu $a3, $a3, %lo(camera_eye_goal)
    lui $a0, %hi(D_800B79D6)
    lh $a0, %lo(D_800B79D6)($a0)
    lw $v1, 0x0($s0)
    lui $a2, %hi(D_800B79B4)
    lh $a2, %lo(D_800B79B4)($a2)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 1
    lh $v1, 0x0($a3)
    lui $at, %hi(D_800B1360)
    addu $at, $at, $a1
    lh $a1, %lo(D_800B1360)($at)
    addu $v1, $v1, $a2
    srav $v0, $v0, $a1
    subu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal rcos
     sh $v1, 0x0($a3)
    lui $a1, %hi(camera_seats)
    addiu $a1, $a1, %lo(camera_seats)
    subu $v0, $zero, $v0
    lui $v1, %hi(D_800B134C)
    lh $v1, %lo(D_800B134C)($v1)
    lw $a2, 0x0($s0)
    lui $a3, %hi(D_800B79B8)
    lh $a3, %lo(D_800B79B8)($a3)
    sll $a0, $a2, 1
    addu $a0, $a0, $a2
    sll $a0, $a0, 1
    addu $a0, $a0, $a1
    lh $a1, 0x4($a0)
    addu $v1, $v1, $a3
    srav $v0, $v0, $a1
    subu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    lui $v0, %hi(D_800B1352)
    lh $v0, %lo(D_800B1352)($v0)
    sra $v1, $v1, 1
    lui $at, %hi(D_800B134C)
    sh $v1, %lo(D_800B134C)($at)
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a2, $v0, $s1
    lh $v0, 0x12($a2)
    lh $v1, 0x2($a0)
    addu $a1, $a1, $v0
    addu $v0, $a1, $v1
    bgez $v0, .L800A7EEC
     nop
    addiu $v0, $v0, 0x3
.L800A7EEC:
    sra $v0, $v0, 2
    lui $at, %hi(D_800B1352)
    sh $v0, %lo(D_800B1352)($at)
    lh $v1, 0x10($a2)
    lui $a0, %hi(D_800B79B4)
    lh $a0, %lo(D_800B79B4)($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    bgez $v0, .L800A7F1C
     nop
    addiu $v0, $v0, 0x7
.L800A7F1C:
    sra $v0, $v0, 3
    lui $at, %hi(camera_target_goal)
    sh $v0, %lo(camera_target_goal)($at)
    lh $v1, 0x14($a2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $a3
    bgez $v0, .L800A7F48
     nop
    addiu $v0, $v0, 0x7
.L800A7F48:
    j .L800A8668
     sra $v0, $v0, 3
.L800A7F50:
    lui $v0, %hi(D_800F5055)
    lb $v0, %lo(D_800F5055)($v0)
    lui $a2, %hi(D_800F5058)
    addiu $a2, $a2, %lo(D_800F5058)
    lui $a1, %hi(camera_eye_goal)
    addiu $a1, $a1, %lo(camera_eye_goal)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($a1)
    swr $v1, 0x0($a1)
    swl $a0, 0x7($a1)
    swr $a0, 0x4($a1)
    beq $v0, $zero, .L800A8070
     nop
    lui $v0, %hi(followed_racer)
    lw $v0, %lo(followed_racer)($v0)
    lui $a0, %hi(course_length)
    lw $a0, %lo(course_length)($a0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(racers)
    addu $at, $at, $v1
    lh $v0, %lo(racers)($at)
    addiu $a1, $a0, -0x3C
    addu $v0, $v0, $a1
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A7FD8
     nop
    break 7
.L800A7FD8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A7FF0
     lui $at, 0x8000
    bne $v0, $at, .L800A7FF0
     nop
    break 6
.L800A7FF0:
    mfhi $a1
    nop
    addiu $v0, $a1, 0x78
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A800C
     nop
    break 7
.L800A800C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A8024
     lui $at, 0x8000
    bne $v0, $at, .L800A8024
     nop
    break 6
.L800A8024:
    mfhi $a0
    lui $v0, %hi(D_800B75DC)
    addiu $v0, $v0, %lo(D_800B75DC)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    lui $at, %hi(camera_target_goal)
    sh $v0, %lo(camera_target_goal)($at)
    lhu $v0, 0x2($v1)
    lui $at, %hi(D_800B1352)
    sh $v0, %lo(D_800B1352)($at)
    lhu $v0, 0x4($v1)
    lui $at, %hi(view_first_segment)
    sw $a1, %lo(view_first_segment)($at)
    lui $at, %hi(D_800B1354)
    sh $v0, %lo(D_800B1354)($at)
    lui $at, %hi(view_last_segment)
    sw $a0, %lo(view_last_segment)($at)
    j .L800A8670
     nop
.L800A8070:
    lui $v0, %hi(D_800F505E)
    lh $v0, %lo(D_800F505E)($v0)
    lui $v1, %hi(D_800F5066)
    lh $v1, %lo(D_800F5066)($v1)
    lui $a3, %hi(D_800F5060)
    addiu $a3, $a3, %lo(D_800F5060)
    lui $a2, %hi(camera_target_goal)
    addiu $a2, $a2, %lo(camera_target_goal)
    lwl $a0, 0x3($a3)
    lwr $a0, 0x0($a3)
    lwl $a1, 0x7($a3)
    lwr $a1, 0x4($a3)
    swl $a0, 0x3($a2)
    swr $a0, 0x0($a2)
    swl $a1, 0x7($a2)
    swr $a1, 0x4($a2)
    lui $at, %hi(view_first_segment)
    sw $v0, %lo(view_first_segment)($at)
    lui $at, %hi(view_last_segment)
    sw $v1, %lo(view_last_segment)($at)
    j .L800A8670
     nop
.L800A80C8:
    lui $a0, %hi(D_800B79A4)
    addiu $a0, $a0, %lo(D_800B79A4)
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    lh $a1, 0x0($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $a0, -0x3D8
    addu $a2, $v0, $v1
    lh $a0, 0x0($a2)
    nop
    slt $v0, $a0, $a1
    beq $v0, $zero, .L800A8168
     nop
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    nop
    addiu $v0, $v1, -0x64
    addu $v0, $a0, $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A8130
     nop
    break 7
.L800A8130:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A8148
     lui $at, 0x8000
    bne $v0, $at, .L800A8148
     nop
    break 6
.L800A8148:
    mfhi $v1
    addiu $v0, $a1, 0xA
    lui $at, %hi(view_last_segment)
    sw $v0, %lo(view_last_segment)($at)
    lui $at, %hi(view_first_segment)
    sw $v1, %lo(view_first_segment)($at)
    j .L800A81BC
     nop
.L800A8168:
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    lh $v0, 0x0($a2)
    addiu $a0, $v1, 0x64
    addu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A818C
     nop
    break 7
.L800A818C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A81A4
     lui $at, 0x8000
    bne $v0, $at, .L800A81A4
     nop
    break 6
.L800A81A4:
    mfhi $v1
    addiu $v0, $a1, -0xF
    lui $at, %hi(view_first_segment)
    sw $v0, %lo(view_first_segment)($at)
    lui $at, %hi(view_last_segment)
    sw $v1, %lo(view_last_segment)($at)
.L800A81BC:
    lui $s1, %hi(D_800B79B6)
    addiu $s1, $s1, %lo(D_800B79B6)
    lhu $v0, 0x0($s1)
    lui $v1, %hi(D_800F5056)
    lhu $v1, %lo(D_800F5056)($v1)
    lui $a0, %hi(D_800B79D6)
    lh $a0, %lo(D_800B79D6)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B134A)
    sh $v0, %lo(D_800B134A)($at)
    jal rsin
     nop
    lui $s0, %hi(camera_seat_number)
    addiu $s0, $s0, %lo(camera_seat_number)
    lw $a1, 0x0($s0)
    lui $a0, %hi(D_800B79D6)
    lh $a0, %lo(D_800B79D6)($a0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    lui $at, %hi(D_800B1360)
    addu $at, $at, $v1
    lh $a1, %lo(D_800B1360)($at)
    lui $v1, %hi(D_800B79B4)
    lhu $v1, %lo(D_800B79B4)($v1)
    srav $v0, $v0, $a1
    subu $v1, $v1, $v0
    lui $at, %hi(camera_eye_goal)
    sh $v1, %lo(camera_eye_goal)($at)
    jal rcos
     nop
    lw $a0, 0x0($s0)
    subu $v0, $zero, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_800B1360)
    addu $at, $at, $v1
    lh $v1, %lo(D_800B1360)($at)
    lui $a1, %hi(D_800B79B8)
    lhu $a1, %lo(D_800B79B8)($a1)
    srav $v0, $v0, $v1
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    subu $v0, $a1, $v0
    lui $at, %hi(D_800B134C)
    sh $v0, %lo(D_800B134C)($at)
    addiu $v0, $s1, -0x3EA
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lh $v0, 0x10($a0)
    lui $v1, %hi(D_800B79B4)
    lh $v1, %lo(D_800B79B4)($v1)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(camera_target_goal)
    sh $v0, %lo(camera_target_goal)($at)
    lh $v0, 0x12($a0)
    lh $v1, 0x0($s1)
    sll $a1, $a1, 16
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addiu $v0, $v0, 0xC8
    lui $at, %hi(D_800B1352)
    sh $v0, %lo(D_800B1352)($at)
    lh $v0, 0x14($a0)
    sra $a1, $a1, 16
    addu $v0, $v0, $a1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    j .L800A8668
     sra $v0, $v0, 1
.L800A8300:
    lui $s3, %hi(followed_racer)
    addiu $s3, $s3, %lo(followed_racer)
    lw $v0, 0x0($s3)
    lui $a0, %hi(course_length)
    lw $a0, %lo(course_length)($a0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(racers)
    addu $at, $at, $v1
    lh $v0, %lo(racers)($at)
    addiu $a1, $a0, -0x3C
    addu $v0, $v0, $a1
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A834C
     nop
    break 7
.L800A834C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A8364
     lui $at, 0x8000
    bne $v0, $at, .L800A8364
     nop
    break 6
.L800A8364:
    mfhi $a1
    nop
    addiu $v0, $a1, 0x78
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A8380
     nop
    break 7
.L800A8380:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A8398
     lui $at, 0x8000
    bne $v0, $at, .L800A8398
     nop
    break 6
.L800A8398:
    mfhi $a2
    lui $s2, %hi(D_800B75DC)
    addiu $s2, $s2, %lo(D_800B75DC)
    addu $v1, $v1, $s2
    lhu $v0, 0x0($v1)
    lui $s1, %hi(camera_eye_goal)
    addiu $s1, $s1, %lo(camera_eye_goal)
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($v1)
    lui $s0, %hi(race_frames)
    addiu $s0, $s0, %lo(race_frames)
    lui $at, %hi(D_800B134A)
    sh $v0, %lo(D_800B134A)($at)
    lw $a0, 0x0($s0)
    lhu $v0, 0x4($v1)
    lui $at, %hi(view_first_segment)
    sw $a1, %lo(view_first_segment)($at)
    lui $at, %hi(D_800B134C)
    sh $v0, %lo(D_800B134C)($at)
    lui $at, %hi(view_last_segment)
    sw $a2, %lo(view_last_segment)($at)
    jal rcos
     sll $a0, $a0, 4
    lui $v1, %hi(D_800F5058)
    lh $v1, %lo(D_800F5058)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A8410
     nop
    break 7
.L800A8410:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A8428
     lui $at, 0x8000
    bne $v0, $at, .L800A8428
     nop
    break 6
.L800A8428:
    mflo $v0
    lw $a0, 0x0($s0)
    lui $a1, %hi(D_800B134A)
    lhu $a1, %lo(D_800B134A)($a1)
    lui $v1, %hi(D_800F505A)
    lhu $v1, %lo(D_800F505A)($v1)
    nop
    addu $v1, $v1, $v0
    addu $a1, $a1, $v1
    lui $at, %hi(D_800B134A)
    sh $a1, %lo(D_800B134A)($at)
    jal rcos
     sll $a0, $a0, 4
    lui $v1, %hi(D_800F505C)
    lh $v1, %lo(D_800F505C)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A8478
     nop
    break 7
.L800A8478:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A8490
     lui $at, 0x8000
    bne $v0, $at, .L800A8490
     nop
    break 6
.L800A8490:
    mflo $v0
    lw $a0, 0x0($s0)
    lhu $v1, 0x0($s1)
    sll $a0, $a0, 4
    subu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($s1)
    lui $v1, %hi(D_800F505E)
    lh $v1, %lo(D_800F505E)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A84C8
     nop
    break 7
.L800A84C8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A84E0
     lui $at, 0x8000
    bne $v0, $at, .L800A84E0
     nop
    break 6
.L800A84E0:
    mflo $v0
    lui $v1, %hi(D_800B134C)
    lhu $v1, %lo(D_800B134C)($v1)
    lw $a0, 0x0($s3)
    subu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lui $at, %hi(D_800B134C)
    sh $v1, %lo(D_800B134C)($at)
    lhu $v1, 0x0($v0)
    lui $at, %hi(camera_target_goal)
    sh $v1, %lo(camera_target_goal)($at)
    lhu $v1, 0x2($v0)
    lui $at, %hi(D_800B1352)
    sh $v1, %lo(D_800B1352)($at)
    lhu $v0, 0x4($v0)
    j .L800A8668
     nop
.L800A8538:
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
    lui $s1, %hi(race_frames)
    addiu $s1, $s1, %lo(race_frames)
    addiu $v0, $zero, 0x46
    lui $s2, %hi(followed_racer)
    addiu $s2, $s2, %lo(followed_racer)
    lw $a0, 0x0($s1)
    lui $s4, %hi(D_800B75DC)
    addiu $s4, $s4, %lo(D_800B75DC)
    lui $at, %hi(view_last_segment)
    sw $v0, %lo(view_last_segment)($at)
    lw $v1, 0x0($s2)
    lui $s0, %hi(camera_eye_goal)
    addiu $s0, $s0, %lo(camera_eye_goal)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lhu $v1, 0x0($v0)
    nop
    sh $v1, 0x0($s0)
    lui $v1, %hi(course_length)
    lw $v1, %lo(course_length)($v1)
    lhu $a1, 0x2($v0)
    addiu $v1, $v1, -0x14
    lui $at, %hi(D_800B134A)
    sh $a1, %lo(D_800B134A)($at)
    lhu $v0, 0x4($v0)
    addiu $a1, $a1, 0x320
    lui $at, %hi(view_first_segment)
    sw $v1, %lo(view_first_segment)($at)
    lui $at, %hi(D_800B134A)
    sh $a1, %lo(D_800B134A)($at)
    lui $at, %hi(D_800B134C)
    sh $v0, %lo(D_800B134C)($at)
    jal rcos
     sll $a0, $a0, 4
    mult $v0, $s3
    sra $v0, $v0, 31
    lw $a0, 0x0($s1)
    lhu $v1, 0x0($s0)
    sll $a0, $a0, 4
    mfhi $t0
    subu $v0, $t0, $v0
    subu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($s0)
    mult $v0, $s3
    sra $v0, $v0, 31
    lui $v1, %hi(D_800B134C)
    lhu $v1, %lo(D_800B134C)($v1)
    lw $a0, 0x0($s2)
    mfhi $t0
    subu $v0, $t0, $v0
    subu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $at, %hi(D_800B134C)
    sh $v1, %lo(D_800B134C)($at)
    lhu $v1, 0x0($v0)
    lui $at, %hi(camera_target_goal)
    sh $v1, %lo(camera_target_goal)($at)
    lhu $v1, 0x2($v0)
    lui $at, %hi(D_800B1352)
    sh $v1, %lo(D_800B1352)($at)
    lhu $v0, 0x4($v0)
    addiu $v1, $v1, 0xC8
    lui $at, %hi(D_800B1352)
    sh $v1, %lo(D_800B1352)($at)
.L800A8668:
    lui $at, %hi(D_800B1354)
    sh $v0, %lo(D_800B1354)($at)
.L800A8670:
    jal ApplyRaceCamera
     nop
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @table chocobo 800A0078 D_800A0078
.section .rodata.D_800A0078, "a", @progbits
.globl D_800A0078
D_800A0078:
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A7F50
    .word .L800A80C8
    .word .L800A8300
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A7D00
    .word .L800A8538

# @routine chocobo 800A869C ApplyRaceCamera
# WHAT IT DOES: brings the camera nearer to where it is to be and sets the view for the frame.
# HOW: sideways it goes a quarter of the way, up and down an eighth. When the camera begins anew it jumps there.
# Entry: nothing. Exit: nothing; the matrix of the view is a global and in the geometry processor.
.section .text.ApplyRaceCamera, "ax", @progbits
.globl ApplyRaceCamera
ApplyRaceCamera:
    addiu $sp, $sp, -0x60
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lui $a1, %hi(D_800A00A8)
    addiu $a1, $a1, %lo(D_800A00A8)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x1C($sp)
    lui $a1, %hi(D_800A00B8)
    addiu $a1, $a1, %lo(D_800A00B8)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x43($sp)
    swr $v0, 0x40($sp)
    swl $v1, 0x47($sp)
    swr $v1, 0x44($sp)
    addiu $s2, $sp, 0x10
    lui $a2, %hi(camera_view_begins_anew)
    addiu $a2, $a2, %lo(camera_view_begins_anew)
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800A8784
     addiu $s0, $sp, 0x40
    lui $a1, %hi(camera_eye_goal)
    addiu $a1, $a1, %lo(camera_eye_goal)
    lui $a0, %hi(race_camera_eye)
    addiu $a0, $a0, %lo(race_camera_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    lui $a1, %hi(camera_target_goal)
    addiu $a1, $a1, %lo(camera_target_goal)
    lui $a0, %hi(race_camera_target)
    addiu $a0, $a0, %lo(race_camera_target)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    sw $zero, 0x0($a2)
.L800A8784:
    lui $a2, %hi(race_camera_target)
    addiu $a2, $a2, %lo(race_camera_target)
    lh $v0, 0x0($a2)
    lui $a0, %hi(camera_target_goal)
    lh $a0, %lo(camera_target_goal)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800A87B0
     nop
    addiu $v0, $v0, 0x3
.L800A87B0:
    lui $a0, %hi(D_800B734A)
    lh $a0, %lo(D_800B734A)($a0)
    sra $v0, $v0, 2
    sh $v0, 0x0($a2)
    lui $v1, %hi(D_800B1352)
    lh $v1, %lo(D_800B1352)($v1)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    bgez $v0, .L800A87E0
     nop
    addiu $v0, $v0, 0x7
.L800A87E0:
    lui $a0, %hi(D_800B734C)
    lh $a0, %lo(D_800B734C)($a0)
    lui $v1, %hi(D_800B1354)
    lh $v1, %lo(D_800B1354)($v1)
    sra $v0, $v0, 3
    lui $at, %hi(D_800B734A)
    sh $v0, %lo(D_800B734A)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    bgez $v0, .L800A8814
     nop
    addiu $v0, $v0, 0x3
.L800A8814:
    lui $a1, %hi(race_camera_eye)
    addiu $a1, $a1, %lo(race_camera_eye)
    lh $a0, 0x0($a1)
    lui $v1, %hi(camera_eye_goal)
    lh $v1, %lo(camera_eye_goal)($v1)
    sra $v0, $v0, 2
    lui $at, %hi(D_800B734C)
    sh $v0, %lo(D_800B734C)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    bgez $v0, .L800A884C
     nop
    addiu $v0, $v0, 0x3
.L800A884C:
    lui $a0, %hi(D_800B7342)
    lh $a0, %lo(D_800B7342)($a0)
    sra $v0, $v0, 2
    sh $v0, 0x0($a1)
    lui $v1, %hi(D_800B134A)
    lh $v1, %lo(D_800B134A)($v1)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    bgez $v0, .L800A887C
     nop
    addiu $v0, $v0, 0x7
.L800A887C:
    lui $a0, %hi(D_800B7344)
    lh $a0, %lo(D_800B7344)($a0)
    lui $v1, %hi(D_800B134C)
    lh $v1, %lo(D_800B134C)($v1)
    sra $v0, $v0, 3
    lui $at, %hi(D_800B7342)
    sh $v0, %lo(D_800B7342)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    bgez $v0, .L800A88B0
     nop
    addiu $v0, $v0, 0x3
.L800A88B0:
    sra $v0, $v0, 2
    lui $at, %hi(D_800B7344)
    sh $v0, %lo(D_800B7344)($at)
    addiu $s1, $sp, 0x20
    jal BuildRaceLookMatrix
     addu $a0, $s1, $zero
    addu $a0, $s0, $zero
    lui $s0, %hi(race_view)
    addiu $s0, $s0, %lo(race_view)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal TransMatrix
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x14
    jal RotTrans
     addiu $a2, $sp, 0x48
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine chocobo 800A8940 StartCourseModel
# WHAT IT DOES: lets a model that stands beside the course start to move.
# HOW: numbers over 128 are played backwards.
# Entry: the number of the model. Exit: nothing.
.section .text.StartCourseModel, "ax", @progbits
.globl StartCourseModel
StartCourseModel:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $v0, $a0, 0x81
    bne $v0, $zero, .L800A8978
     nop
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x40($v0)
    sll $v0, $a0, 4
    addu $v0, $v0, $v1
    addiu $v1, $zero, -0x1
    j .L800A8998
     sh $v1, -0x7F8($v0)
.L800A8978:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    nop
    lw $v1, 0x40($v0)
    sll $v0, $a0, 4
    addu $v0, $v0, $v1
    addiu $v1, $zero, 0x1
    sh $v1, 0x8($v0)
.L800A8998:
    jr $ra
     nop

# @routine chocobo 800A89A0 GetRaceDirectionAngle
# WHAT IT DOES: gives the angle of a direction on the ground.
# HOW: a table has the arc cosine for each value of x; the sign of z says which half of the circle it is.
# Entry: x and z of a direction whose length is 4096. Exit: the angle, 4096 for the full circle.
.section .text.GetRaceDirectionAngle, "ax", @progbits
.globl GetRaceDirectionAngle
GetRaceDirectionAngle:
    sll $v0, $a0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x1000
    bne $v0, $zero, .L800A89BC
     slti $v0, $v1, -0xFFF
    j .L800A8A10
     addiu $v0, $zero, 0x400
.L800A89BC:
    bne $v0, $zero, .L800A8A10
     addiu $v0, $zero, 0xC00
    addiu $v0, $a0, 0x1000
    andi $v1, $v0, 0x1FFF
    sll $v0, $a1, 16
    bgtz $v0, .L800A89F4
     addiu $v0, $zero, 0x2000
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(arc_sine_table)
    addu $at, $at, $v0
    lhu $v0, %lo(arc_sine_table)($at)
    j .L800A8A0C
     addiu $v0, $v0, 0xC00
.L800A89F4:
    sll $v0, $v1, 1
    lui $at, %hi(arc_sine_table)
    addu $at, $at, $v0
    lhu $v0, %lo(arc_sine_table)($at)
    nop
    addiu $v0, $v0, 0x400
.L800A8A0C:
    andi $v0, $v0, 0xFFF
.L800A8A10:
    jr $ra
     nop

# @routine chocobo 800A8A18 GetRacePointsAngle
# WHAT IT DOES: gives the angle of the way from one point to another.
# HOW: brings the way to the length of 4096 and takes the angle of that.
# Entry: the two points. Exit: the angle, 4096 for the full circle.
.section .text.GetRacePointsAngle, "ax", @progbits
.globl GetRacePointsAngle
GetRacePointsAngle:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v1, 0x4($a0)
    addiu $a0, $sp, 0x10
    lh $v0, 0x4($a1)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lh $a0, 0x10($sp)
    lw $a1, 0x18($sp)
    lw $v1, 0x10($sp)
    slti $v0, $a0, 0x1000
    bne $v0, $zero, .L800A8A84
     slti $v0, $a0, -0xFFF
    j .L800A8AD8
     addiu $v0, $zero, 0x400
.L800A8A84:
    bne $v0, $zero, .L800A8AD8
     addiu $v0, $zero, 0xC00
    addiu $v0, $v1, 0x1000
    andi $v1, $v0, 0x1FFF
    sll $v0, $a1, 16
    blez $v0, .L800A8AB4
     sll $v0, $v1, 1
    lui $at, %hi(arc_sine_table)
    addu $at, $at, $v0
    lhu $v0, %lo(arc_sine_table)($at)
    j .L800A8AD4
     addiu $v0, $v0, 0x400
.L800A8AB4:
    addiu $v0, $zero, 0x2000
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(arc_sine_table)
    addu $at, $at, $v0
    lhu $v0, %lo(arc_sine_table)($at)
    nop
    addiu $v0, $v0, 0xC00
.L800A8AD4:
    andi $v0, $v0, 0xFFF
.L800A8AD8:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
