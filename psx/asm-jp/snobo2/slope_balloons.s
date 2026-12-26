# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B1D2C PlaceSlopeBalloon
# WHAT IT DOES: Puts a balloon on a piece of the course, 192 pixels above its place. With the clock there is only the one
#      that lets the rider gain speed faster.
# HOW: The kind also gives its colours.
# Entry: the piece, the place with the kind. Exit: one more actor.
.section .text.PlaceSlopeBalloon, "ax", @progbits
.globl PlaceSlopeBalloon
PlaceSlopeBalloon:
    addu $a3, $a1, $zero
    lh $v1, 0x8($a3)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B1D54
     addu $t3, $a0, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B1EE4
     nop
.L800B1D54:
    ori $t4, $zero, 0x1
    ori $t0, $zero, 0x1F
    lui $at, %hi(D_800DFEEC)
    sw $v1, %lo(D_800DFEEC)($at)
    lui $v1, 0x200
    lh $v0, 0x8($a3)
    lui $t2, %hi(saucer_actors)
    addiu $t2, $t2, %lo(saucer_actors)
    addiu $v0, $v0, 0x1F0
    sll $v0, $v0, 6
    andi $v0, $v0, 0xFFFF
    or $v0, $v0, $v1
    lui $at, %hi(D_800DFEC0)
    sw $v0, %lo(D_800DFEC0)($at)
    lhu $v0, 0x0($a3)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DFED0)
    sh $v0, %lo(D_800DFED0)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $a0, $a0, $v0
    lh $v0, 0x2($a3)
    lw $v1, 0x0($a0)
    lui $a1, 0xFFF4
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFED8)
    sw $v0, %lo(D_800DFED8)($at)
    lh $v0, 0x4($a3)
    lw $v1, 0x4($a0)
    lui $a2, %hi(saucer_actor_slot)
    lh $a2, %lo(saucer_actor_slot)($a2)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFEDC)
    sw $v0, %lo(D_800DFEDC)($at)
    lh $v1, 0x6($a3)
    lw $a0, 0x8($a0)
    addu $v0, $v0, $a1
    lui $at, %hi(D_800DFEDC)
    sw $v0, %lo(D_800DFEDC)($at)
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    lui $at, %hi(D_800DFEE0)
    sw $v1, %lo(D_800DFEE0)($at)
.L800B1E1C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1E58
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B1E68
     addu $a2, $v1, $zero
.L800B1E58:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B1E1C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1E68:
    beq $a2, $zero, .L800B1EE4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_balloon_template)
    addiu $a3, $a3, %lo(saucer_balloon_template)
    addiu $t1, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B1E88:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1E88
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
.L800B1EE4:
    jr $ra
     nop

# @routine snobo2 800B1EEC UpdateSlopeBalloon
# WHAT IT DOES: Lets a balloon float, and gives the rider what it is worth when he takes it.
# HOW: Kind 3 starts the race against the clock, kind 4 lets him gain speed faster, the others give points. It takes the
#      next of four models every eighth frame. It flies away when something was hit on its piece or one next to it.
# Entry: the actor. Exit: its place and model, or the actor is free and the balloon counts.
.section .text.UpdateSlopeBalloon, "ax", @progbits
.globl UpdateSlopeBalloon
UpdateSlopeBalloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B1FA8
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF9
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sb $zero, 0x0($s0)
    lw $v1, 0x3C($s0)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B1F3C
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B1F58
     nop
    j .L800B1F74
     nop
.L800B1F3C:
    jal ShowTimeAttackTitle
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_race_against_clock)
    sh $v0, %lo(saucer_is_race_against_clock)($at)
    j .L800B2028
     nop
.L800B1F58:
    jal ShowBoostTitle
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_has_boost)
    sh $v0, %lo(saucer_has_boost)($at)
    j .L800B2028
     nop
.L800B1F74:
    lw $v0, 0x3C($s0)
    lui $v1, %hi(saucer_balloon_points_taken)
    lhu $v1, %lo(saucer_balloon_points_taken)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(saucer_balloon_points)
    addu $at, $at, $v0
    lhu $v0, %lo(saucer_balloon_points)($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(saucer_balloon_points_taken)
    sh $v1, %lo(saucer_balloon_points_taken)($at)
    j .L800B2028
     nop
.L800B1FA8:
    lhu $v1, 0x84($s0)
    nop
    sll $v0, $v1, 16
    sra $a0, $v0, 11
    addiu $v1, $v1, 0x1
    sra $v0, $v0, 19
    andi $v0, $v0, 0x3
    addiu $v0, $v0, 0xB8
    sh $v1, 0x84($s0)
    jal rsin
     sh $v0, 0x4($s0)
    sll $v0, $v0, 1
    lw $v1, 0x2C($s0)
    lui $a0, %hi(saucer_hit_piece)
    lh $a0, %lo(saucer_hit_piece)($a0)
    addu $v0, $v0, $v1
    beq $a0, $zero, .L800B2028
     sw $v0, 0x2C($s0)
    lh $v0, 0x2($s0)
    nop
    subu $v0, $a0, $v0
    bgez $v0, .L800B2008
     nop
    subu $v0, $zero, $v0
.L800B2008:
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B2028
     nop
    lui $v0, %hi(ReleaseSlopeBalloon)
    addiu $v0, $v0, %lo(ReleaseSlopeBalloon)
    sw $v0, 0x38($s0)
    lui $at, %hi(saucer_hit_piece)
    sh $zero, %lo(saucer_hit_piece)($at)
.L800B2028:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B203C ReleaseSlopeBalloon
# WHAT IT DOES: Lets a balloon fly away, faster and faster. After 61 frames it flickers for 31 and goes.
# HOW: It rises faster by half a pixel a frame. Its four models take turns, eight frames each.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ReleaseSlopeBalloon, "ax", @progbits
.globl ReleaseSlopeBalloon
ReleaseSlopeBalloon:
    addu $a1, $a0, $zero
    lhu $v0, 0x88($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B2088
     sh $v1, 0x88($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B2088
     sh $v1, 0x8A($a1)
    j .L800B20C0
     sb $zero, 0x0($a1)
.L800B2088:
    lhu $v0, 0x84($a1)
    lw $a0, 0x70($a1)
    addiu $v1, $v0, 0x1
    srl $v0, $v0, 3
    andi $v0, $v0, 0x3
    addiu $v0, $v0, 0xB8
    sh $v0, 0x4($a1)
    lw $v0, 0x2C($a1)
    sh $v1, 0x84($a1)
    lw $v1, 0x70($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x800
    sw $v0, 0x2C($a1)
    sw $v1, 0x70($a1)
.L800B20C0:
    jr $ra
     nop

# @routine snobo2 800B20C8 ShowTimeAttackTitle
# WHAT IT DOES: Brings up the title of the race against the clock, as an actor that has no model.
# HOW: Both titles share one record of what they begin with; it gets the routine that draws this one.
# Entry: the piece, which its caller does not give; it does not matter, because the actor stays when the rider passes.
# Exit: one more actor.
.section .text.ShowTimeAttackTitle, "ax", @progbits
.globl ShowTimeAttackTitle
ShowTimeAttackTitle:
    ori $t2, $zero, 0x2
    ori $a2, $zero, 0x1F
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addiu $a3, $zero, -0x1
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    lui $v0, %hi(UpdateTimeAttackTitle)
    addiu $v0, $v0, %lo(UpdateTimeAttackTitle)
    lui $at, %hi(D_800DFA54)
    sw $v0, %lo(D_800DFA54)($at)
.L800B20F4:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $t0
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800B2130
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2140
     addu $a2, $a1, $zero
.L800B2130:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B20F4
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2140:
    beq $a2, $zero, .L800B21BC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_title_template)
    addiu $a3, $a3, %lo(saucer_title_template)
    addiu $t1, $a3, 0x40
    sb $t2, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800B2160:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2160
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
.L800B21BC:
    jr $ra
     nop

# @routine snobo2 800B21C4 UpdateTimeAttackTitle
# WHAT IT DOES: Draws the title of the race against the clock for 62 frames.
# HOW: Hands its count of frames to the routine that draws the title, which flashes by it.
# Entry: the actor. Exit: the packets are linked in; the actor is free at the end.
.section .text.UpdateTimeAttackTitle, "ax", @progbits
.globl UpdateTimeAttackTitle
UpdateTimeAttackTitle:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $a0, 0x84($s0)
    jal DrawTimeAttackTitle
     nop
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B2204
     sh $v1, 0x84($s0)
    sb $zero, 0x0($s0)
.L800B2204:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B2218 ShowBoostTitle
# WHAT IT DOES: Brings up the title of the balloon that lets the rider gain speed faster, as an actor without a model.
# HOW: Both titles share one record of what they begin with; it gets the routine that draws this one. The actor stays
#      when the rider passes, so the piece does not matter.
# Entry: the piece, which its caller does not give. Exit: one more actor.
.section .text.ShowBoostTitle, "ax", @progbits
.globl ShowBoostTitle
ShowBoostTitle:
    ori $t2, $zero, 0x2
    ori $a2, $zero, 0x1F
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addiu $a3, $zero, -0x1
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    lui $v0, %hi(UpdateBoostTitle)
    addiu $v0, $v0, %lo(UpdateBoostTitle)
    lui $at, %hi(D_800DFA54)
    sw $v0, %lo(D_800DFA54)($at)
.L800B2244:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $t0
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800B2280
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B2290
     addu $a2, $a1, $zero
.L800B2280:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2244
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2290:
    beq $a2, $zero, .L800B230C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_title_template)
    addiu $a3, $a3, %lo(saucer_title_template)
    addiu $t1, $a3, 0x40
    sb $t2, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800B22B0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B22B0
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
.L800B230C:
    jr $ra
     nop

# @routine snobo2 800B2314 UpdateBoostTitle
# WHAT IT DOES: Draws the title of the balloon that lets the rider gain speed faster for 62 frames.
# HOW: Hands its count of frames to the routine that draws the title, which flashes by it.
# Entry: the actor. Exit: the packets are linked in; the actor is free at the end.
.section .text.UpdateBoostTitle, "ax", @progbits
.globl UpdateBoostTitle
UpdateBoostTitle:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $a0, 0x84($s0)
    jal DrawBoostTitle
     nop
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B2354
     sh $v1, 0x84($s0)
    sb $zero, 0x0($s0)
.L800B2354:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
