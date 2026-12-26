# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AB4DC AdvanceSaucerClock
# WHAT IT DOES: Lets the race's clock run on.
# HOW: Time and step have a digit in four bits, and the step has no more than three. They are added digit by digit. The
#      tens of the seconds go to 5. Behind the last time that can be shown the clock stands at nines.
# Entry: the time, the step. Exit: the new time.
.section .text.AdvanceSaucerClock, "ax", @progbits
.globl AdvanceSaucerClock
AdvanceSaucerClock:
    addiu $sp, $sp, -0x28
    andi $v1, $a1, 0xF
    andi $v0, $a2, 0xF
    addu $v1, $v1, $v0
    addu $a3, $v1, $zero
    andi $a2, $a2, 0xFFFF
    srl $a2, $a2, 4
    andi $v0, $a3, 0xFFFF
    sltiu $v0, $v0, 0xA
    bne $v0, $zero, .L800AB510
     addu $t0, $a2, $zero
    addiu $a3, $v1, -0xA
    addiu $t0, $a2, 0x1
.L800AB510:
    addiu $v0, $zero, -0x10
    and $a1, $a1, $v0
    andi $v0, $a3, 0xF
    or $a1, $a1, $v0
    srl $v0, $a1, 4
    andi $v0, $v0, 0xF
    andi $v1, $t0, 0xF
    addu $a2, $v0, $v1
    addu $a3, $a2, $zero
    andi $v0, $t0, 0xFFFF
    srl $v1, $v0, 4
    sltiu $v0, $a3, 0xA
    bne $v0, $zero, .L800AB550
     addu $t0, $v1, $zero
    addiu $a3, $a2, -0xA
    addiu $t0, $v1, 0x1
.L800AB550:
    addiu $v0, $zero, -0xF1
    and $a1, $a1, $v0
    andi $v0, $a3, 0xF
    sll $v0, $v0, 4
    or $a1, $a1, $v0
    srl $v0, $a1, 8
    addiu $a2, $zero, -0xF01
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    andi $v1, $t0, 0xFFFF
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    srl $v1, $v0, 8
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB6EC
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    lui $a2, 0xFFFF
    ori $a2, $a2, 0xFFF
    srl $v0, $a1, 12
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 12
    or $a1, $a1, $v0
    srl $v1, $v0, 12
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB6EC
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 12
    or $a1, $a1, $v0
    lui $a2, 0xFFF0
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 16
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 16
    or $a1, $a1, $v0
    srl $v1, $v0, 16
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB6EC
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 16
    or $a1, $a1, $v0
    lui $a2, 0xFF0F
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 20
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 20
    or $a1, $a1, $v0
    srl $v1, $v0, 20
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L800AB6EC
     addiu $v0, $v1, -0x6
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 20
    or $a1, $a1, $v0
    lui $a2, 0xF0FF
    ori $a2, $a2, 0xFFFF
    srl $v0, $a1, 24
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 24
    or $a1, $a1, $v0
    srl $v1, $v0, 24
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB6EC
     addiu $v0, $v1, -0xA
    and $a1, $a1, $a2
    andi $v0, $v0, 0xF
    sll $v0, $v0, 24
    or $a1, $a1, $v0
    lui $v1, 0xFFF
    ori $v1, $v1, 0xFFFF
    srl $v0, $a1, 28
    and $a1, $a1, $v1
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 28
    or $a1, $a1, $v0
    srl $v0, $a1, 28
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L800AB6EC
     nop
    lui $a1, 0x9999
    ori $a1, $a1, 0x9999
.L800AB6EC:
    sw $a1, 0x0($a0)
    addu $v0, $a0, $zero
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800AB700 DrawSaucerRaceClock
# WHAT IT DOES: Draws the race's clock, and under it the best time of the course.
# HOW: A mark stands before each of the two. As long as the course is not known, or has no best time, a text without
#      digits is shown.
# Entry: the time, the place on the screen. Exit: the packets are linked in.
.section .text.DrawSaucerRaceClock, "ax", @progbits
.globl DrawSaucerRaceClock
DrawSaucerRaceClock:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    addu $v1, $a2, $zero
    lui $a0, %hi(D_800A034C)
    addiu $a0, $a0, %lo(D_800A034C)
    sw $s0, 0x10($sp)
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    addu $a1, $s0, $zero
    sll $v0, $v1, 16
    sw $s2, 0x18($sp)
    sra $s2, $v0, 16
    addu $a2, $s2, $zero
    lui $a3, 0x80
    ori $a3, $a3, 0x8080
    sw $s5, 0x24($sp)
    addu $s5, $v1, $zero
    sw $ra, 0x28($sp)
    jal DrawPanelText
     sw $s4, 0x20($sp)
    lui $a0, %hi(D_800A0350)
    addiu $a0, $a0, %lo(D_800A0350)
    addu $a1, $s0, $zero
    addiu $a2, $s2, 0xE
    lui $a3, 0x80
    jal DrawPanelText
     ori $a3, $a3, 0x8080
    addiu $s1, $s1, 0x24
    lui $v0, %hi(saucer_course_number)
    lh $v0, %lo(saucer_course_number)($v0)
    nop
    beq $v0, $zero, .L800AB7B0
     addu $s4, $s1, $zero
    lui $s0, %hi(saucer_race_time_text)
    addiu $s0, $s0, %lo(saucer_race_time_text)
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal WriteTimeDigits
     ori $a2, $zero, 0x10
    j .L800AB7B8
     addu $a0, $s0, $zero
.L800AB7B0:
    lui $a0, %hi(saucer_empty_race_time_text)
    addiu $a0, $a0, %lo(saucer_empty_race_time_text)
.L800AB7B8:
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    addu $a2, $s2, $zero
    lui $a3, 0x80
    jal DrawPanelText
     ori $a3, $a3, 0x8080
    lui $v1, %hi(saucer_course_number)
    lh $v1, %lo(saucer_course_number)($v1)
    nop
    sll $v0, $v1, 2
    lui $at, %hi(saucer_balloon_points_taken)
    addu $at, $at, $v0
    lw $s3, %lo(saucer_balloon_points_taken)($at)
    beq $v1, $zero, .L800AB818
     nop
    beq $s3, $zero, .L800AB818
     addu $a1, $s3, $zero
    lui $s0, %hi(saucer_best_time_text)
    addiu $s0, $s0, %lo(saucer_best_time_text)
    addu $a0, $s0, $zero
    jal WriteTimeDigits
     ori $a2, $zero, 0x30
    j .L800AB820
     addu $a0, $s0, $zero
.L800AB818:
    lui $a0, %hi(saucer_empty_best_time_text)
    addiu $a0, $a0, %lo(saucer_empty_best_time_text)
.L800AB820:
    sll $a1, $s4, 16
    sra $a1, $a1, 16
    sll $a2, $s5, 16
    sra $a2, $a2, 16
    addiu $a2, $a2, 0xE
    lui $a3, 0x80
    jal DrawPanelText
     ori $a3, $a3, 0x8080
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
