# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B2368 PlaceCourse1Tree
# WHAT IT DOES: Puts a tree on a piece of the first course. With the clock there is none.
# HOW: The kind is added to the first of the two models, 174.
# Entry: the piece, the place with the kind, which picks one of two models. Exit: one more actor.
.section .text.PlaceCourse1Tree, "ax", @progbits
.globl PlaceCourse1Tree
PlaceCourse1Tree:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B24E4
     addu $t2, $a0, $zero
    lhu $v0, 0x8($a1)
    ori $t3, $zero, 0x1
    addiu $v0, $v0, 0xAE
    lui $at, %hi(saucer_course_1_tree_template)
    sh $v0, %lo(saucer_course_1_tree_template)($at)
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DFF24)
    sh $v0, %lo(D_800DFF24)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF2C)
    sw $v0, %lo(D_800DFF2C)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF30)
    sw $v0, %lo(D_800DFF30)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF34)
    sw $v0, %lo(D_800DFF34)($at)
.L800B241C:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2458
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2468
     addu $a2, $v1, $zero
.L800B2458:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B241C
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2468:
    beq $a2, $zero, .L800B24E4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_course_1_tree_template)
    addiu $a3, $a3, %lo(saucer_course_1_tree_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2488:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2488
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
.L800B24E4:
    jr $ra
     nop

# @routine snobo2 800B2558 FellCourse1Tree
# WHAT IT DOES: Lets a tree of the first course fall, faster and faster, and then go.
# HOW: It leans over by a quarter of the sine of an angle that grows by a half each frame, until it has gone past
#      0x480, a little more than a quarter of a round. Then the routine that lets things stand, flicker and go takes
#      over.
# Entry: the actor. Exit: its lean, its next routine when it lies.
.section .text.FellCourse1Tree, "ax", @progbits
.globl FellCourse1Tree
FellCourse1Tree:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $a0, 0x86($s0)
    nop
    addiu $v0, $a0, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    jal rsin
     sh $v0, 0x86($s0)
    lhu $v1, 0x1E($s0)
    sra $v0, $v0, 2
    subu $v1, $v1, $v0
    sh $v1, 0x1E($s0)
    lh $v0, 0x1E($s0)
    nop
    slti $v0, $v0, -0x480
    beq $v0, $zero, .L800B25B4
     sh $zero, 0x24($s0)
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800B25B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B25C8 PlaceCourse2Tree
# WHAT IT DOES: Puts a tree on a piece of the second course. With the clock there is none.
# HOW: The kind is added to the first of the two models, 174.
# Entry: the piece, the place with the kind, which picks one of two models. Exit: one more actor.
.section .text.PlaceCourse2Tree, "ax", @progbits
.globl PlaceCourse2Tree
PlaceCourse2Tree:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B2744
     addu $t2, $a0, $zero
    lhu $v0, 0x8($a1)
    ori $t3, $zero, 0x1
    addiu $v0, $v0, 0xAE
    lui $at, %hi(saucer_course_2_tree_template)
    sh $v0, %lo(saucer_course_2_tree_template)($at)
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DFF6C)
    sh $v0, %lo(D_800DFF6C)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF74)
    sw $v0, %lo(D_800DFF74)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF78)
    sw $v0, %lo(D_800DFF78)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFF7C)
    sw $v0, %lo(D_800DFF7C)($at)
.L800B267C:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B26B8
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B26C8
     addu $a2, $v1, $zero
.L800B26B8:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B267C
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B26C8:
    beq $a2, $zero, .L800B2744
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_course_2_tree_template)
    addiu $a3, $a3, %lo(saucer_course_2_tree_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B26E8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B26E8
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
.L800B2744:
    jr $ra
     nop

# @routine snobo2 800B27B8 FellCourse2Tree
# WHAT IT DOES: Lets a tree of the second course fall, faster and faster, and then go. It falls to the other side.
# HOW: It leans over by a quarter of the sine of an angle that grows by a half each frame, until it has gone past
#      0x480, a little more than a quarter of a round. Then the routine that lets things stand, flicker and go takes
#      over.
# Entry: the actor. Exit: its lean, its next routine when it lies.
.section .text.FellCourse2Tree, "ax", @progbits
.globl FellCourse2Tree
FellCourse2Tree:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $a0, 0x86($s0)
    nop
    addiu $v0, $a0, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    jal rsin
     sh $v0, 0x86($s0)
    lhu $v1, 0x1E($s0)
    sra $v0, $v0, 2
    addu $v1, $v1, $v0
    sh $v1, 0x1E($s0)
    lh $v0, 0x1E($s0)
    nop
    slti $v0, $v0, 0x481
    bne $v0, $zero, .L800B2814
     sh $zero, 0x24($s0)
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800B2814:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B2828 PlaceSlopeBanner
# WHAT IT DOES: Puts a banner across a piece of the course.
# HOW: Its two models, the cloth and what holds it, come from the place. It stands there in a race against the clock
#      too.
# Entry: the piece, the place with the two models. Exit: one more actor.
.section .text.PlaceSlopeBanner, "ax", @progbits
.globl PlaceSlopeBanner
PlaceSlopeBanner:
    addu $t2, $a0, $zero
    ori $t3, $zero, 0x1
    ori $a2, $zero, 0x1F
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lhu $v0, 0x8($a1)
    sll $v1, $a0, 1
    lui $at, %hi(saucer_banner_template)
    sh $v0, %lo(saucer_banner_template)($at)
    lhu $v0, 0xA($a1)
    addu $v1, $v1, $a0
    lui $at, %hi(D_800DFF9A)
    sh $v0, %lo(D_800DFF9A)($at)
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 2
    lui $at, %hi(D_800DFFB4)
    sh $v0, %lo(D_800DFFB4)($at)
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFFBC)
    sw $v0, %lo(D_800DFFBC)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFFC0)
    sw $v0, %lo(D_800DFFC0)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFFC4)
    sw $v0, %lo(D_800DFFC4)($at)
.L800B28D4:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2910
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2920
     addu $a2, $v1, $zero
.L800B2910:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B28D4
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2920:
    beq $a2, $zero, .L800B299C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_banner_template)
    addiu $a3, $a3, %lo(saucer_banner_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2940:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2940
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
.L800B299C:
    jr $ra
     nop

# @routine snobo2 800B29A4 PlaceRockSpire
# WHAT IT DOES: Puts a pointed rock on a piece of the course. With the clock there is none.
# HOW: All of them look the same; only the place and the way it stands are filled in.
# Entry: the piece, the place. Exit: one more actor.
.section .text.PlaceRockSpire, "ax", @progbits
.globl PlaceRockSpire
PlaceRockSpire:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B2B10
     addu $t2, $a0, $zero
    ori $t3, $zero, 0x1
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DFFFC)
    sh $v0, %lo(D_800DFFFC)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0004)
    sw $v0, %lo(D_800E0004)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0008)
    sw $v0, %lo(D_800E0008)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E000C)
    sw $v0, %lo(D_800E000C)($at)
.L800B2A48:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2A84
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2A94
     addu $a2, $v1, $zero
.L800B2A84:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2A48
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2A94:
    beq $a2, $zero, .L800B2B10
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_rock_spire_template)
    addiu $a3, $a3, %lo(saucer_rock_spire_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2AB4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2AB4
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
.L800B2B10:
    jr $ra
     nop

# @routine snobo2 800B2B18 PlaceIceRock
# WHAT IT DOES: Puts a rock of ice on a piece of the course, a small one or a big one. With the clock there is none.
# HOW: A big one has model 242 and is hit within 256 pixels, a small one model 243 and 192 pixels.
# Entry: the piece, the place; a kind other than 0 is a big one. Exit: one more actor.
.section .text.PlaceIceRock, "ax", @progbits
.globl PlaceIceRock
PlaceIceRock:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B2CBC
     addu $t2, $a0, $zero
    lh $v0, 0x8($a1)
    nop
    beq $v0, $zero, .L800B2B60
     ori $v0, $zero, 0xF2
    lui $at, %hi(saucer_ice_rock_template)
    sh $v0, %lo(saucer_ice_rock_template)($at)
    j .L800B2B70
     ori $v0, $zero, 0x100
.L800B2B4C:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2C40
     addu $a2, $v1, $zero
.L800B2B60:
    ori $v0, $zero, 0xF3
    lui $at, %hi(saucer_ice_rock_template)
    sh $v0, %lo(saucer_ice_rock_template)($at)
    ori $v0, $zero, 0xC0
.L800B2B70:
    lui $at, %hi(D_800E0038)
    sh $v0, %lo(D_800E0038)($at)
    ori $t3, $zero, 0x1
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800E0044)
    sh $v0, %lo(D_800E0044)($at)
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E004C)
    sw $v0, %lo(D_800E004C)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0050)
    sw $v0, %lo(D_800E0050)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0054)
    sw $v0, %lo(D_800E0054)($at)
.L800B2C08:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B2B4C
     addiu $v0, $a0, 0x1
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2C08
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2C40:
    beq $a2, $zero, .L800B2CBC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_ice_rock_template)
    addiu $a3, $a3, %lo(saucer_ice_rock_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2C60:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2C60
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
.L800B2CBC:
    jr $ra
     nop

# @routine snobo2 800B2D28 PlaceSlopeCactus
# WHAT IT DOES: Puts a cactus on a piece of the course. With the clock there is none.
# HOW: All of them look the same; only the place and the way it stands are filled in.
# Entry: the piece, the place. Exit: one more actor.
.section .text.PlaceSlopeCactus, "ax", @progbits
.globl PlaceSlopeCactus
PlaceSlopeCactus:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B2E94
     addu $t2, $a0, $zero
    ori $t3, $zero, 0x1
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800E008C)
    sh $v0, %lo(D_800E008C)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0094)
    sw $v0, %lo(D_800E0094)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0098)
    sw $v0, %lo(D_800E0098)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E009C)
    sw $v0, %lo(D_800E009C)($at)
.L800B2DCC:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2E08
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2E18
     addu $a2, $v1, $zero
.L800B2E08:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2DCC
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2E18:
    beq $a2, $zero, .L800B2E94
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_cactus_template)
    addiu $a3, $a3, %lo(saucer_cactus_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2E38:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2E38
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
.L800B2E94:
    jr $ra
     nop

# @routine snobo2 800B2E9C UpdateSlopeCactus
# WHAT IT DOES: Waits until the rider hits the cactus. A hard hit fells it, a soft one lets it go.
# HOW: The way the course goes there picks the side it falls to.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateSlopeCactus, "ax", @progbits
.globl UpdateSlopeCactus
UpdateSlopeCactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B2F18
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B2F0C
     ori $a0, $zero, 0x2
    ori $a1, $zero, 0x10C
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v0, %hi(saucer_path_angle)
    lhu $v0, %lo(saucer_path_angle)($v0)
    lui $v1, %hi(FellCactusOn)
    addiu $v1, $v1, %lo(FellCactusOn)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800B2F04
     nop
    lui $v1, %hi(FellCactusBack)
    addiu $v1, $v1, %lo(FellCactusBack)
.L800B2F04:
    j .L800B2F18
     sw $v1, 0x38($s0)
.L800B2F0C:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800B2F18:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B2F2C FellCactusBack
# WHAT IT DOES: Lets a cactus fall to the one side, faster and faster, and then go.
# HOW: What it leans over by grows by 8 with each frame, until it has gone past 0x500, more than a quarter of a
#      round. The count is set back for what follows. Then the routine that lets things stand, flicker and go takes
#      over.
# Entry: the actor. Exit: its lean, its next routine when it lies.
.section .text.FellCactusBack, "ax", @progbits
.globl FellCactusBack
FellCactusBack:
    lhu $v0, 0x84($a0)
    lhu $v1, 0x1E($a0)
    addiu $v0, $v0, 0x8
    subu $v1, $v1, $v0
    sh $v1, 0x1E($a0)
    lh $v1, 0x1E($a0)
    sh $zero, 0x24($a0)
    slti $v1, $v1, -0x500
    beq $v1, $zero, .L800B2F64
     sh $v0, 0x84($a0)
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sh $zero, 0x84($a0)
    sw $v0, 0x38($a0)
.L800B2F64:
    jr $ra
     nop

# @routine snobo2 800B2F6C FellCactusOn
# WHAT IT DOES: Lets a cactus fall to the other side, faster and faster, and then go.
# HOW: What it leans over by grows by 8 with each frame, until it has gone past 0x500, more than a quarter of a
#      round. The count is set back for what follows. Then the routine that lets things stand, flicker and go takes
#      over.
# Entry: the actor. Exit: its lean, its next routine when it lies.
.section .text.FellCactusOn, "ax", @progbits
.globl FellCactusOn
FellCactusOn:
    lhu $v0, 0x84($a0)
    lhu $v1, 0x1E($a0)
    addiu $v0, $v0, 0x8
    addu $v1, $v0, $v1
    sh $v1, 0x1E($a0)
    lh $v1, 0x1E($a0)
    sh $zero, 0x24($a0)
    slti $v1, $v1, 0x501
    bne $v1, $zero, .L800B2FA4
     sh $v0, 0x84($a0)
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sh $zero, 0x84($a0)
    sw $v0, 0x38($a0)
.L800B2FA4:
    jr $ra
     nop
