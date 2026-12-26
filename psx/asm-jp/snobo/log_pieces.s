# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800BCECC PlaceStoryPiece15Log
# WHAT IT DOES: Puts a log on piece 15 of the course.
# HOW: Only when the piece is drawn for the first time: a log with model 237, turned by 2780 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece15Log, "ax", @progbits
.globl PlaceStoryPiece15Log
PlaceStoryPiece15Log:
    beq $a1, $zero, .L800BD000
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_15_log)
    lw $v1, %lo(story_piece_15_log)($v1)
    lui $a0, %hi(D_800DBFE0)
    lw $a0, %lo(D_800DBFE0)($a0)
    lui $a1, %hi(D_800DBFE4)
    lw $a1, %lo(D_800DBFE4)($a1)
    ori $v0, $zero, 0xED
    lui $at, %hi(story_log_template)
    sh $v0, %lo(story_log_template)($at)
    ori $v0, $zero, 0xADC
    lui $at, %hi(D_800DBB44)
    sh $v0, %lo(D_800DBB44)($at)
    lui $at, %hi(D_800DBB4C)
    sw $v1, %lo(D_800DBB4C)($at)
    lui $at, %hi(D_800DBB50)
    sw $a0, %lo(D_800DBB50)($at)
    lui $at, %hi(D_800DBB54)
    sw $a1, %lo(D_800DBB54)($at)
.L800BCF34:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BCF70
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BCF80
     addu $a2, $v1, $zero
.L800BCF70:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BCF34
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BCF80:
    beq $a2, $zero, .L800BD000
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_log_template)
    addiu $a3, $a3, %lo(story_log_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BCFA4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BCFA4
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800BD000:
    jr $ra
     nop

# @routine snobo 800BD144 PlaceStoryPiece61Log
# WHAT IT DOES: Puts a log on piece 61 of the course.
# HOW: Only when the piece is drawn for the first time: a log with model 237, turned by 3870 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece61Log, "ax", @progbits
.globl PlaceStoryPiece61Log
PlaceStoryPiece61Log:
    beq $a1, $zero, .L800BD278
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_61_log)
    lw $v1, %lo(story_piece_61_log)($v1)
    lui $a0, %hi(D_800DC0B8)
    lw $a0, %lo(D_800DC0B8)($a0)
    lui $a1, %hi(D_800DC0BC)
    lw $a1, %lo(D_800DC0BC)($a1)
    ori $v0, $zero, 0xED
    lui $at, %hi(story_log_template)
    sh $v0, %lo(story_log_template)($at)
    ori $v0, $zero, 0xF1E
    lui $at, %hi(D_800DBB44)
    sh $v0, %lo(D_800DBB44)($at)
    lui $at, %hi(D_800DBB4C)
    sw $v1, %lo(D_800DBB4C)($at)
    lui $at, %hi(D_800DBB50)
    sw $a0, %lo(D_800DBB50)($at)
    lui $at, %hi(D_800DBB54)
    sw $a1, %lo(D_800DBB54)($at)
.L800BD1AC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD1E8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD1F8
     addu $a2, $v1, $zero
.L800BD1E8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD1AC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD1F8:
    beq $a2, $zero, .L800BD278
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_log_template)
    addiu $a3, $a3, %lo(story_log_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD21C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD21C
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800BD278:
    jr $ra
     nop

# @routine snobo 800BD288 PlaceStoryPiece63Log
# WHAT IT DOES: Puts a log on piece 63 of the course.
# HOW: Only when the piece is drawn for the first time: a log with model 239, turned by 2960 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece63Log, "ax", @progbits
.globl PlaceStoryPiece63Log
PlaceStoryPiece63Log:
    beq $a1, $zero, .L800BD3BC
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_63_log)
    lw $v1, %lo(story_piece_63_log)($v1)
    lui $a0, %hi(D_800DC0C4)
    lw $a0, %lo(D_800DC0C4)($a0)
    lui $a1, %hi(D_800DC0C8)
    lw $a1, %lo(D_800DC0C8)($a1)
    ori $v0, $zero, 0xEF
    lui $at, %hi(story_log_template)
    sh $v0, %lo(story_log_template)($at)
    ori $v0, $zero, 0xB90
    lui $at, %hi(D_800DBB44)
    sh $v0, %lo(D_800DBB44)($at)
    lui $at, %hi(D_800DBB4C)
    sw $v1, %lo(D_800DBB4C)($at)
    lui $at, %hi(D_800DBB50)
    sw $a0, %lo(D_800DBB50)($at)
    lui $at, %hi(D_800DBB54)
    sw $a1, %lo(D_800DBB54)($at)
.L800BD2F0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD32C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD33C
     addu $a2, $v1, $zero
.L800BD32C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD2F0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD33C:
    beq $a2, $zero, .L800BD3BC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_log_template)
    addiu $a3, $a3, %lo(story_log_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD360:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD360
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800BD3BC:
    jr $ra
     nop
