# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B19D4 PlaceSignMoogle
# WHAT IT DOES: Puts a moogle with an arrow on a piece of the course. With the clock there is none.
# HOW: The kind is added to the first model with an arrow, 230. The height it begins at is kept as the ground it hops
#      from.
# Entry: the piece, the place; the kind says to which side the arrow points. Exit: one more actor.
.section .text.PlaceSignMoogle, "ax", @progbits
.globl PlaceSignMoogle
PlaceSignMoogle:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B1B58
     addu $t2, $a0, $zero
    lhu $v0, 0x8($a1)
    ori $t3, $zero, 0x1
    addiu $v0, $v0, 0xE6
    lui $at, %hi(saucer_sign_moogle_template)
    sh $v0, %lo(saucer_sign_moogle_template)($at)
    lhu $v0, 0x0($a1)
    ori $a3, $zero, 0x1F
    lui $at, %hi(D_800DFEB8)
    sh $v0, %lo(D_800DFEB8)($at)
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
    lui $at, %hi(D_800DFEC0)
    sw $v0, %lo(D_800DFEC0)($at)
    lh $a0, 0x4($a1)
    lw $v0, 0x4($v1)
    lui $a2, %hi(saucer_actor_slot)
    lh $a2, %lo(saucer_actor_slot)($a2)
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $at, %hi(D_800DFEC4)
    sw $a0, %lo(D_800DFEC4)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    addiu $a1, $zero, -0x1
    lui $at, %hi(D_800DFECC)
    sw $a0, %lo(D_800DFECC)($at)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFEC8)
    sw $v0, %lo(D_800DFEC8)($at)
.L800B1A90:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1ACC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B1ADC
     addu $a2, $v1, $zero
.L800B1ACC:
    addiu $a3, $a3, -0x1
    bne $a3, $a1, .L800B1A90
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1ADC:
    beq $a2, $zero, .L800B1B58
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_sign_moogle_template)
    addiu $a3, $a3, %lo(saucer_sign_moogle_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B1AFC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1AFC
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
.L800B1B58:
    jr $ra
     nop

# @routine snobo2 800B1B60 UpdateSignMoogle
# WHAT IT DOES: Lets the moogle with the arrow stand for 17 frames, and then hop. A hard hit throws it up, a soft one lets
#      it go.
# HOW: The hop begins with 16 pixels a frame upwards. The time it has stood counts on after a soft hit. When a soft
#      hit comes in the frame the hop begins, the hop goes first.
# Entry: the actor. Exit: its next routine, when it hops or was hit.
.section .text.UpdateSignMoogle, "ax", @progbits
.globl UpdateSignMoogle
UpdateSignMoogle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800B1BA8
     nop
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B1B9C
     nop
    jal KnockSignMoogle
     nop
    j .L800B1BDC
     nop
.L800B1B9C:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($a0)
.L800B1BA8:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800B1BDC
     sh $v1, 0x84($a0)
    lui $v0, 0xFFFF
    sw $v0, 0x70($a0)
    lui $v0, %hi(HopSignMoogle)
    addiu $v0, $v0, %lo(HopSignMoogle)
    sw $v0, 0x38($a0)
.L800B1BDC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B1BEC HopSignMoogle
# WHAT IT DOES: Moves the moogle with the arrow through its hop, until it is on the ground again.
# HOW: It falls faster by a pixel a frame. In the air it has another second model. On the ground its height is set
#      right and its time of standing begins anew. A hard hit throws it up here too.
# Entry: the actor. Exit: its place, its next routine on the ground.
.section .text.HopSignMoogle, "ax", @progbits
.globl HopSignMoogle
HopSignMoogle:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B1C1C
     nop
    jal KnockSignMoogle
     nop
    j .L800B1C6C
     nop
.L800B1C1C:
    lw $v0, 0x70($a1)
    lw $a0, 0x2C($a1)
    lw $v1, 0x34($a1)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($a1)
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800B1C64
     sw $v0, 0x2C($a1)
    lw $v1, 0x34($a1)
    ori $v0, $zero, 0xE5
    sh $v0, 0x6($a1)
    lui $v0, %hi(UpdateSignMoogle)
    addiu $v0, $v0, %lo(UpdateSignMoogle)
    sh $zero, 0x84($a1)
    sw $v0, 0x38($a1)
    j .L800B1C6C
     sw $v1, 0x2C($a1)
.L800B1C64:
    ori $v0, $zero, 0xD0
    sh $v0, 0x6($a1)
.L800B1C6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B1C7C KnockSignMoogle
# WHAT IT DOES: Throws the moogle with the arrow up with the rider's movement. It stays when he has passed.
# HOW: Sideways and forwards it takes the movement the rider had at the hit, upwards 32 pixels a frame. It cannot be
#      hit again, and a sound is played.
# Entry: the actor. Exit: its movement and its next routine.
.section .text.KnockSignMoogle, "ax", @progbits
.globl KnockSignMoogle
KnockSignMoogle:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x2
    sw $ra, 0x10($sp)
    sb $v0, 0x0($a0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($a0)
    lui $v0, %hi(ThrowSignMoogle)
    addiu $v0, $v0, %lo(ThrowSignMoogle)
    lw $v1, 0x7C($a0)
    lw $a1, 0x80($a0)
    addu $a2, $zero, $zero
    sh $zero, 0x84($a0)
    sh $zero, 0x14($a0)
    sw $v0, 0x38($a0)
    sw $v1, 0x6C($a0)
    sw $a1, 0x74($a0)
    ori $a0, $zero, 0x3
    jal PlaySnowboardSound
     ori $a1, $zero, 0x135
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B1CD8 ThrowSignMoogle
# WHAT IT DOES: Lets the moogle with the arrow fly off, turning over. After 61 frames it flickers for 31 and goes.
# HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 32 frames.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowSignMoogle, "ax", @progbits
.globl ThrowSignMoogle
ThrowSignMoogle:
    addu $a1, $a0, $zero
    lhu $v0, 0x84($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B1D24
     sh $v1, 0x84($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B1D24
     sh $v1, 0x8A($a1)
    j .L800B1D6C
     sb $zero, 0x0($a1)
.L800B1D24:
    lw $v0, 0x28($a1)
    lw $v1, 0x6C($a1)
    lw $a0, 0x74($a1)
    sh $zero, 0x24($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a1)
    lw $v0, 0x70($a1)
    lw $v1, 0x2C($a1)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($a1)
    lw $v0, 0x30($a1)
    lhu $v1, 0x1E($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x80
    sw $v0, 0x30($a1)
    sh $v1, 0x1E($a1)
.L800B1D6C:
    jr $ra
     nop
