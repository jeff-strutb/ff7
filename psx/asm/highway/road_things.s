# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AB12C SetUpThingRows
# WHAT IT DOES: sets up the ten rows of things for the start of the chase.
# HOW: the story and the arcade have files of their own. The first one holds the patterns: their number, the number of
#      steps of each, and where each begins. The other ten are the rows' lists.
# Entry: chase_in_arcade = the kind of chase. Exit: thing_patterns, thing_row_lists, thing_pattern_steps; every row takes its first thing next.
.section .text.SetUpThingRows, "ax", @progbits
.globl SetUpThingRows
SetUpThingRows:
    lui $v0, %hi(chase_in_arcade)
    lbu $v0, %lo(chase_in_arcade)($v0)
    nop
    bne $v0, $zero, .L800AB1A0
     addiu $sp, $sp, -0x8
    lui $v0, %hi(thing_files)
    lw $v0, %lo(thing_files)($v0)
    lui $v1, %hi(D_800B4264)
    lw $v1, %lo(D_800B4264)($v1)
    lui $a0, %hi(D_800B4268)
    lw $a0, %lo(D_800B4268)($a0)
    lui $a1, %hi(D_800B426C)
    lw $a1, %lo(D_800B426C)($a1)
    lui $a2, %hi(D_800B4270)
    lw $a2, %lo(D_800B4270)($a2)
    lui $a3, %hi(D_800B4274)
    lw $a3, %lo(D_800B4274)($a3)
    lui $t0, %hi(D_800B4278)
    lw $t0, %lo(D_800B4278)($t0)
    lui $t1, %hi(D_800B427C)
    lw $t1, %lo(D_800B427C)($t1)
    lui $t2, %hi(D_800B4280)
    lw $t2, %lo(D_800B4280)($t2)
    lui $t3, %hi(D_800B4284)
    lw $t3, %lo(D_800B4284)($t3)
    lui $t4, %hi(D_800B4288)
    lw $t4, %lo(D_800B4288)($t4)
    j .L800AB1F8
     nop
.L800AB1A0:
    lui $v0, %hi(D_800B4298)
    lw $v0, %lo(D_800B4298)($v0)
    lui $v1, %hi(D_800B429C)
    lw $v1, %lo(D_800B429C)($v1)
    lui $a0, %hi(D_800B42A0)
    lw $a0, %lo(D_800B42A0)($a0)
    lui $a1, %hi(D_800B42A4)
    lw $a1, %lo(D_800B42A4)($a1)
    lui $a2, %hi(D_800B42A8)
    lw $a2, %lo(D_800B42A8)($a2)
    lui $a3, %hi(D_800B42AC)
    lw $a3, %lo(D_800B42AC)($a3)
    lui $t0, %hi(D_800B42B0)
    lw $t0, %lo(D_800B42B0)($t0)
    lui $t1, %hi(D_800B42B4)
    lw $t1, %lo(D_800B42B4)($t1)
    lui $t2, %hi(D_800B42B8)
    lw $t2, %lo(D_800B42B8)($t2)
    lui $t3, %hi(D_800B42BC)
    lw $t3, %lo(D_800B42BC)($t3)
    lui $t4, %hi(D_800B42C0)
    lw $t4, %lo(D_800B42C0)($t4)
.L800AB1F8:
    lui $at, %hi(thing_patterns)
    sw $v0, %lo(thing_patterns)($at)
    lui $at, %hi(thing_row_lists)
    sw $v1, %lo(thing_row_lists)($at)
    lui $at, %hi(D_8010FD54)
    sw $a0, %lo(D_8010FD54)($at)
    lui $at, %hi(D_8010FD58)
    sw $a1, %lo(D_8010FD58)($at)
    lui $at, %hi(D_8010FD5C)
    sw $a2, %lo(D_8010FD5C)($at)
    lui $at, %hi(D_8010FD60)
    sw $a3, %lo(D_8010FD60)($at)
    lui $at, %hi(D_8010FD64)
    sw $t0, %lo(D_8010FD64)($at)
    lui $at, %hi(D_8010FD68)
    sw $t1, %lo(D_8010FD68)($at)
    lui $at, %hi(D_8010FD6C)
    sw $t2, %lo(D_8010FD6C)($at)
    lui $at, %hi(D_8010FD70)
    sw $t3, %lo(D_8010FD70)($at)
    lui $at, %hi(D_8010FD74)
    sw $t4, %lo(D_8010FD74)($at)
    lui $a0, %hi(thing_patterns)
    lw $a0, %lo(thing_patterns)($a0)
    nop
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(thing_pattern_count)
    sb $v0, %lo(thing_pattern_count)($at)
    lui $v0, %hi(thing_pattern_count)
    lbu $v0, %lo(thing_pattern_count)($v0)
    addu $a1, $zero, $zero
    beq $v0, $zero, .L800AB30C
     addiu $v1, $v0, 0x1
    lui $t0, %hi(chase_in_arcade)
    lbu $t0, %lo(chase_in_arcade)($t0)
    ori $t3, $zero, 0x1
    lui $t1, %hi(thing_files)
    addiu $t1, $t1, %lo(thing_files)
    addiu $t2, $t1, 0x38
    lui $a3, %hi(thing_pattern_steps)
    addiu $a3, $a3, %lo(thing_pattern_steps)
    addu $a2, $v1, $a0
.L800AB2A4:
    bne $t0, $zero, .L800AB2C8
     nop
    lbu $v0, 0x0($a2)
    lw $a0, 0x0($t1)
    lbu $v1, 0x1($a2)
    addu $v0, $v0, $a0
    sll $v1, $v1, 8
    addu $v0, $v0, $v1
    sw $v0, 0x0($a3)
.L800AB2C8:
    bne $t0, $t3, .L800AB2EC
     addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a2)
    lw $a0, 0x0($t2)
    lbu $v1, 0x1($a2)
    addu $v0, $v0, $a0
    sll $v1, $v1, 8
    addu $v0, $v0, $v1
    sw $v0, 0x0($a3)
.L800AB2EC:
    addiu $a2, $a2, 0x2
    lui $v0, %hi(thing_pattern_count)
    lbu $v0, %lo(thing_pattern_count)($v0)
    nop
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800AB2A4
     addiu $a3, $a3, 0x4
    addu $a1, $zero, $zero
.L800AB30C:
    ori $a0, $zero, 0x1
    lui $v1, %hi(thing_row_next_lines)
    addiu $v1, $v1, %lo(thing_row_next_lines)
.L800AB318:
    sh $zero, 0x0($v1)
    lui $at, %hi(thing_row_line_due)
    addiu $at, $at, %lo(thing_row_line_due)
    addu $at, $at, $a1
    sb $a0, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800AB318
     addiu $v1, $v1, 0x2
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine highway 800AB348 StepThingRow
# WHAT IT DOES: gives out what a row of things puts beside the next piece of road.
# HOW: a line of the row's list names a pattern and how often it is repeated. The pattern gives a kind for each piece
#      of road. When it has been repeated often enough the row takes its next line.
# Entry: row = the row, 0 to 9. Exit: the kind of thing, its side, how far down it stands, its flags and its turn.
.section .text.StepThingRow, "ax", @progbits
.globl StepThingRow
StepThingRow:
    addiu $sp, $sp, -0x48
    sw $s6, 0x38($sp)
    lw $s6, 0x58($sp)
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a2, $zero
    sw $s5, 0x34($sp)
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x20($sp)
    andi $s0, $s2, 0xFF
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s1, 0x24($sp)
    lui $at, %hi(thing_row_line_due)
    addiu $at, $at, %lo(thing_row_line_due)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lw $s7, 0x5C($sp)
    beq $v0, $zero, .L800AB4C0
     addu $s5, $a3, $zero
    sll $a2, $s0, 2
    lui $v1, %hi(thing_row_next_lines)
    addiu $v1, $v1, %lo(thing_row_next_lines)
    sll $a0, $s0, 1
    addu $v1, $a0, $v1
    lh $a1, 0x0($v1)
    lhu $v0, 0x0($v1)
    lui $at, %hi(thing_row_lists)
    addiu $at, $at, %lo(thing_row_lists)
    addu $at, $at, $a2
    lw $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lhu $v1, 0x0($v0)
    nop
    lui $at, %hi(thing_row_patterns)
    addiu $at, $at, %lo(thing_row_patterns)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0x2($v0)
    nop
    lui $at, %hi(thing_row_repeats)
    addiu $at, $at, %lo(thing_row_repeats)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0x4($v0)
    nop
    lui $at, %hi(thing_row_sides)
    addiu $at, $at, %lo(thing_row_sides)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0x6($v0)
    nop
    lui $at, %hi(thing_row_drops)
    addiu $at, $at, %lo(thing_row_drops)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0x8($v0)
    nop
    lui $at, %hi(thing_row_flags)
    addiu $at, $at, %lo(thing_row_flags)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0xA($v0)
    nop
    lui $at, %hi(thing_row_turns)
    addiu $at, $at, %lo(thing_row_turns)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lh $v1, 0x0($v0)
    lui $a0, %hi(thing_patterns)
    lw $a0, %lo(thing_patterns)($a0)
    lui $at, %hi(last_thing_line)
    sw $v0, %lo(last_thing_line)($at)
    addu $v1, $v1, $a0
    lbu $v0, 0x1($v1)
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(thing_row_line_due)
    addiu $at, $at, %lo(thing_row_line_due)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(thing_row_lengths)
    addiu $at, $at, %lo(thing_row_lengths)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800AB4C0:
    sll $s1, $s0, 1
    addiu $v0, $sp, 0x1A
    addiu $a2, $sp, 0x18
    lui $at, %hi(thing_row_patterns)
    addiu $at, $at, %lo(thing_row_patterns)
    addu $at, $at, $s1
    lbu $a0, 0x0($at)
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    addiu $a3, $sp, 0x19
    jal ReadThingStep
     sw $v0, 0x10($sp)
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(thing_row_lengths)
    addiu $at, $at, %lo(thing_row_lengths)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800AB598
     andi $v1, $s2, 0xFF
    lui $v1, %hi(thing_row_repeats)
    addiu $v1, $v1, %lo(thing_row_repeats)
    addu $v1, $s1, $v1
    lui $at, %hi(thing_row_steps)
    addiu $at, $at, %lo(thing_row_steps)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800AB598
     andi $v1, $s2, 0xFF
    ori $v0, $zero, 0x1
    lui $at, %hi(thing_row_line_due)
    addiu $at, $at, %lo(thing_row_line_due)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800AB598:
    lbu $v0, 0x18($sp)
    sll $v1, $v1, 1
    sb $v0, 0x0($s3)
    lui $at, %hi(thing_row_sides)
    addiu $at, $at, %lo(thing_row_sides)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($s4)
    lui $at, %hi(thing_row_drops)
    addiu $at, $at, %lo(thing_row_drops)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($s5)
    lui $at, %hi(thing_row_flags)
    addiu $at, $at, %lo(thing_row_flags)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($s6)
    lui $at, %hi(thing_row_turns)
    addiu $at, $at, %lo(thing_row_turns)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($s7)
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

# @routine highway 800AB634 ReadThingStep
# WHAT IT DOES: reads a step of a pattern of things.
# HOW: a step has three bytes; the last is not read, though the caller gives a place for it.
# Entry: pattern and step. Exit: the kind of thing and the second byte.
.section .text.ReadThingStep, "ax", @progbits
.globl ReadThingStep
ReadThingStep:
    andi $a0, $a0, 0xFF
    sll $a0, $a0, 2
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 1
    lui $at, %hi(thing_pattern_steps)
    addiu $at, $at, %lo(thing_pattern_steps)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    addu $v0, $v0, $a1
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    nop
    sb $v1, 0x0($a2)
    lbu $v0, 0x1($v0)
    jr $ra
     sb $v0, 0x0($a3)
