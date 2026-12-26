# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B2FAC PlaceHangingIce
# WHAT IT DOES: Hangs ice over a piece of the course, an icicle or a boulder. With the clock there is none.
# HOW: A piece of ice that never falls has no routine.
# Entry: the piece, the place with the height. Exit: one more actor.
.section .text.PlaceHangingIce, "ax", @progbits
.globl PlaceHangingIce
PlaceHangingIce:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B3188
     addu $t3, $a0, $zero
    lh $v0, 0xC($a1)
    nop
    bne $v0, $zero, .L800B2FD8
     addu $v1, $zero, $zero
    lui $v1, %hi(WaitHangingIce)
    addiu $v1, $v1, %lo(WaitHangingIce)
.L800B2FD8:
    lui $at, %hi(D_800E00EC)
    sw $v1, %lo(D_800E00EC)($at)
    lhu $v0, 0x0($a1)
    lui $at, %hi(D_800E00D4)
    sh $v0, %lo(D_800E00D4)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $a0, $a0, $v0
    lh $v0, 0x2($a1)
    lw $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E00DC)
    sw $v0, %lo(D_800E00DC)($at)
    lh $v0, 0x4($a1)
    lw $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sll $a3, $v0, 12
    lui $at, %hi(D_800E00E0)
    sw $a3, %lo(D_800E00E0)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($a0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E00E4)
    sw $v0, %lo(D_800E00E4)($at)
    lh $v0, 0xA($a1)
    lui $at, %hi(D_800E00F0)
    sw $v0, %lo(D_800E00F0)($at)
    lh $v0, 0xA($a1)
    nop
    beq $v0, $zero, .L800B3080
     ori $v1, $zero, 0xF6
    ori $v1, $zero, 0xF1
.L800B3080:
    ori $t2, $zero, 0x1
    ori $a2, $zero, 0x1F
    lui $t1, %hi(saucer_actors)
    addiu $t1, $t1, %lo(saucer_actors)
    addiu $t0, $zero, -0x1
    lui $at, %hi(saucer_hanging_ice_template)
    sh $v1, %lo(saucer_hanging_ice_template)($at)
    lui $at, %hi(D_800E00E8)
    sw $a3, %lo(D_800E00E8)($at)
    lh $v0, 0x8($a1)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    sll $v0, $v0, 12
    subu $v0, $a3, $v0
    lui $at, %hi(D_800E00E0)
    sw $v0, %lo(D_800E00E0)($at)
.L800B30C0:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $t1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800B30FC
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B310C
     addu $a2, $a0, $zero
.L800B30FC:
    addiu $a2, $a2, -0x1
    bne $a2, $t0, .L800B30C0
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B310C:
    beq $a2, $zero, .L800B3188
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_hanging_ice_template)
    addiu $a3, $a3, %lo(saucer_hanging_ice_template)
    addiu $t1, $a3, 0x40
    sb $t2, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B312C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B312C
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
.L800B3188:
    jr $ra
     nop

# @routine snobo2 800B3190 WaitHangingIce
# WHAT IT DOES: Lets the ice hang until the rider is near, and then fall.
# HOW: It is not drawn while he is more than two pieces away. It falls when he is nearer than his speed and 1024 pixels.
#      From then on he can hit it.
# Entry: the actor. Exit: its next routine, once it falls.
.section .text.WaitHangingIce, "ax", @progbits
.globl WaitHangingIce
WaitHangingIce:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x2($s0)
    lui $v1, %hi(saucer_piece_in_course)
    lh $v1, %lo(saucer_piece_in_course)($v1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x3
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    sh $v0, 0x8A($s0)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lw $v1, 0x28($s0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lw $v1, 0x30($s0)
    mflo $a1
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(D_800DDE38)
    lh $v1, %lo(D_800DDE38)($v1)
    nop
    addiu $v1, $v1, 0x400
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B3254
     nop
    lw $v1, 0x3C($s0)
    lui $v0, %hi(DropHangingIce)
    addiu $v0, $v0, %lo(DropHangingIce)
    beq $v1, $zero, .L800B3240
     sw $v0, 0x38($s0)
    j .L800B3244
     ori $v0, $zero, 0x180
.L800B3240:
    ori $v0, $zero, 0x40
.L800B3244:
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x100
    sh $v0, 0x16($s0)
    sh $v0, 0x18($s0)
.L800B3254:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B3268 DropHangingIce
# WHAT IT DOES: Lets the ice fall to the ground. Its sound comes 32 pixels above it.
# HOW: When it hits the rider hard, it cannot be hit again.
# Entry: the actor. Exit: its place, its next routine on the ground.
.section .text.DropHangingIce, "ax", @progbits
.globl DropHangingIce
DropHangingIce:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $v0, 0x70($s0)
    lw $v1, 0x2C($s0)
    lw $a0, 0x34($s0)
    addiu $v0, $v0, 0x1000
    addu $v1, $v1, $v0
    slt $a0, $a0, $v1
    sw $v0, 0x70($s0)
    beq $a0, $zero, .L800B32B0
     sw $v1, 0x2C($s0)
    lui $v0, %hi(FadeFallenIce)
    addiu $v0, $v0, %lo(FadeFallenIce)
    sw $v0, 0x38($s0)
    ori $v0, $zero, 0x3C
    sh $v0, 0x84($s0)
.L800B32B0:
    lh $v0, 0x86($s0)
    nop
    bne $v0, $zero, .L800B32EC
     lui $v0, 0xFFFE
    lw $v1, 0x34($s0)
    lw $a0, 0x2C($s0)
    addu $v1, $v1, $v0
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800B32EC
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x1AB
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    sh $v0, 0x86($s0)
.L800B32EC:
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B3314
     ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    sh $zero, 0x14($s0)
.L800B3314:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
