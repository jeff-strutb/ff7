# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800BCD30 WaitStoryStalactite
# WHAT IT DOES: The routine of a stalactite that still hangs: it lets go when the rider comes near.
# HOW: It is hidden while the rider is more than two pieces away. Near is a distance that grows with his speed. From
#      then on it can be hit, a big one from further away.
# Entry: the actor. Exit: its next routine makes it fall.
.section .text.WaitStoryStalactite, "ax", @progbits
.globl WaitStoryStalactite
WaitStoryStalactite:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x2($s0)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x3
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    sh $v0, 0x8A($s0)
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lw $v1, 0x28($s0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lw $v1, 0x30($s0)
    mflo $a1
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(D_800DB1E8)
    lh $v1, %lo(D_800DB1E8)($v1)
    nop
    addiu $v1, $v1, 0x400
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800BCDF8
     nop
    lw $v0, 0x3C($s0)
    lui $v1, %hi(DropStoryStalactite)
    addiu $v1, $v1, %lo(DropStoryStalactite)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BCDE4
     sw $v1, 0x38($s0)
    j .L800BCDE8
     ori $v0, $zero, 0x60
.L800BCDE4:
    ori $v0, $zero, 0x40
.L800BCDE8:
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x100
    sh $v0, 0x16($s0)
    sh $v0, 0x18($s0)
.L800BCDF8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF770 PlaceStoryPiece519Stalactites
# WHAT IT DOES: Puts a small stalactite that falls, a small stalactite that never falls and a big stalactite that
#      never falls on piece 519 of the course.
# HOW: Only when the piece is drawn for the first time: three stalactites of kinds 0, 2 and 3, turned by 0, 2560 and
#      1024 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
#      place on the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece519Stalactites, "ax", @progbits
.globl PlaceStoryPiece519Stalactites
PlaceStoryPiece519Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF7D0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_519_stalactites)
    addiu $s1, $s1, %lo(story_piece_519_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xA00
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x400
    ori $a2, $zero, 0x3
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x20
.L800BF7D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF7E8 PlaceStoryPiece520Stalactites
# WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 520 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 2048 and 768
#      (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on
#      the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece520Stalactites, "ax", @progbits
.globl PlaceStoryPiece520Stalactites
PlaceStoryPiece520Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF834
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x800
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_520_stalactites)
    addiu $s1, $s1, %lo(story_piece_520_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x300
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BF834:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF84C PlaceStoryPiece525Stalactites
# WHAT IT DOES: Puts a small stalactite that never falls, a big stalactite that falls and a small stalactite that
#      never falls on piece 525 of the course.
# HOW: Only when the piece is drawn for the first time: three stalactites of kinds 2, 1 and 2, turned by 3072, 0 and
#      1792 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
#      place on the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece525Stalactites, "ax", @progbits
.globl PlaceStoryPiece525Stalactites
PlaceStoryPiece525Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF8AC
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC00
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_525_stalactites)
    addiu $s1, $s1, %lo(story_piece_525_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x700
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x20
.L800BF8AC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF8C4 PlaceStoryPiece526Stalactites
# WHAT IT DOES: Puts two small stalactites that never fall on piece 526 of the course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kind 2, turned by 1536 and 3072 (4096 is a
#      full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground
#      and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece526Stalactites, "ax", @progbits
.globl PlaceStoryPiece526Stalactites
PlaceStoryPiece526Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF910
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_526_stalactites)
    addiu $s1, $s1, %lo(story_piece_526_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC00
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BF910:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF928 PlaceStoryPiece527Stalactites
# WHAT IT DOES: Puts two small stalactites that never fall on piece 527 of the course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kind 2, turned by 1536 and 3072 (4096 is a
#      full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground
#      and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece527Stalactites, "ax", @progbits
.globl PlaceStoryPiece527Stalactites
PlaceStoryPiece527Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF974
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_527_stalactites)
    addiu $s1, $s1, %lo(story_piece_527_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC00
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BF974:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF98C PlaceStoryPiece528Stalactites
# WHAT IT DOES: Puts four small stalactites that fall on piece 528 of the course.
# HOW: The third one takes its place from the middle of the second entry, so x is a height there, and the last entry is
#      never used.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece528Stalactites, "ax", @progbits
.globl PlaceStoryPiece528Stalactites
PlaceStoryPiece528Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFA00
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xE00
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_528_stalactites)
    addiu $s1, $s1, %lo(story_piece_528_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x700
    addu $a2, $zero, $zero
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x100
    addu $a2, $zero, $zero
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x18
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x300
    addu $a2, $zero, $zero
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x20
.L800BFA00:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFA18 PlaceStoryPiece529Stalactites
# WHAT IT DOES: Puts two small stalactites that never fall and a big stalactite that never falls on piece 529 of
#      the course.
# HOW: Only when the piece is drawn for the first time: three stalactites of kinds 2, 2 and 3, turned by 0, 2048 and
#      1024 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
#      place on the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece529Stalactites, "ax", @progbits
.globl PlaceStoryPiece529Stalactites
PlaceStoryPiece529Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFA78
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_529_stalactites)
    addiu $s1, $s1, %lo(story_piece_529_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x800
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x400
    ori $a2, $zero, 0x3
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x20
.L800BFA78:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFA90 PlaceStoryPiece530Stalactites
# WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 530 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 0 and 256 (4096
#      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
#      ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece530Stalactites, "ax", @progbits
.globl PlaceStoryPiece530Stalactites
PlaceStoryPiece530Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFADC
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_530_stalactites)
    addiu $s1, $s1, %lo(story_piece_530_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x100
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFADC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFAF4 PlaceStoryPiece531Stalactites
# WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 531 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 0 and 1280 (4096
#      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
#      ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece531Stalactites, "ax", @progbits
.globl PlaceStoryPiece531Stalactites
PlaceStoryPiece531Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFB40
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_531_stalactites)
    addiu $s1, $s1, %lo(story_piece_531_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x500
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFB40:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFB58 PlaceStoryPiece532Stalactites
# WHAT IT DOES: Puts a small stalactite that falls and a big stalactite that never falls on piece 532 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 3, turned by 0 (4096 is a full
#      turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground and a
#      height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece532Stalactites, "ax", @progbits
.globl PlaceStoryPiece532Stalactites
PlaceStoryPiece532Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFBA4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_532_stalactites)
    addiu $s1, $s1, %lo(story_piece_532_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFBA4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFBBC PlaceStoryPiece533Stalactites
# WHAT IT DOES: Puts a small stalactite that never falls and a small stalactite that falls on piece 533 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 2 and 0, turned by 0 and 3072 (4096
#      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
#      ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece533Stalactites, "ax", @progbits
.globl PlaceStoryPiece533Stalactites
PlaceStoryPiece533Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFC08
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_533_stalactites)
    addiu $s1, $s1, %lo(story_piece_533_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC00
    addu $a2, $zero, $zero
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFC08:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFC20 PlaceStoryPiece534Stalactites
# WHAT IT DOES: Puts a small stalactite that never falls and a big stalactite that never falls on piece 534 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 2 and 3, turned by 768 and 3840
#      (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on
#      the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece534Stalactites, "ax", @progbits
.globl PlaceStoryPiece534Stalactites
PlaceStoryPiece534Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFC6C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x300
    ori $a2, $zero, 0x2
    lui $s1, %hi(story_piece_534_stalactites)
    addiu $s1, $s1, %lo(story_piece_534_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xF00
    ori $a2, $zero, 0x3
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFC6C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFC84 PlaceStoryPiece535Stalactites
# WHAT IT DOES: Puts two small stalactites that fall and two small stalactites that never fall on piece 535 of the
#      course.
# HOW: Only when the piece is drawn for the first time: four stalactites of kinds 0, 0, 2 and 2, turned by 0, 1024,
#      2048 and 3072 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table
#      has a place on the ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece535Stalactites, "ax", @progbits
.globl PlaceStoryPiece535Stalactites
PlaceStoryPiece535Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFCF8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_535_stalactites)
    addiu $s1, $s1, %lo(story_piece_535_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x400
    addu $a2, $zero, $zero
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x800
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x20
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC00
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x30
.L800BFCF8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BFD10 PlaceStoryPiece536Stalactites
# WHAT IT DOES: Puts a big stalactite that falls and a small stalactite that never falls on piece 536 of the
#      course.
# HOW: Only when the piece is drawn for the first time: two stalactites of kinds 1 and 2, turned by 0 and 512 (4096
#      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
#      ground and a height for each.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece536Stalactites, "ax", @progbits
.globl PlaceStoryPiece536Stalactites
PlaceStoryPiece536Stalactites:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BFD5C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $s1, %hi(story_piece_536_stalactites)
    addiu $s1, $s1, %lo(story_piece_536_stalactites)
    jal PlaceStoryStalactite
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x200
    ori $a2, $zero, 0x2
    jal PlaceStoryStalactite
     addiu $a3, $s1, 0x10
.L800BFD5C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
