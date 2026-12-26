# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B33F8 PlaceCirclingCube
# WHAT IT DOES: Puts a cube that flies in a circle on a piece of the course. With the clock there is none.
# HOW: The middle of the circle is 96 pixels above the place. The kind is the angle the cube begins at.
# Entry: the piece, the place. Exit: one more actor.
.section .text.PlaceCirclingCube, "ax", @progbits
.globl PlaceCirclingCube
PlaceCirclingCube:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B3590
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x1
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800E014C)
    sh $v0, %lo(D_800E014C)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0154)
    sw $v0, %lo(D_800E0154)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E0158)
    sw $v0, %lo(D_800E0158)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E015C)
    sw $v0, %lo(D_800E015C)($at)
.L800B34A0:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B34DC
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B34EC
     addu $a2, $v1, $zero
.L800B34DC:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B34A0
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B34EC:
    beq $a2, $zero, .L800B3568
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_circling_cube_template)
    addiu $a3, $a3, %lo(saucer_circling_cube_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B350C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B350C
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
.L800B3568:
    lhu $v0, 0x8($t1)
    lw $v1, 0x28($a2)
    lw $a0, 0x30($a2)
    sh $v0, 0x88($a2)
    lw $v0, 0x2C($a2)
    sw $v1, 0x3C($a2)
    lui $v1, 0xFFFA
    sw $a0, 0x40($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x44($a2)
.L800B3590:
    jr $ra
     nop

# @routine snobo2 800B3598 MoveCirclingCube
# WHAT IT DOES: Lets a cube fly in a circle of 448 pixels. It goes up and down by 64 pixels twice in each round.
# HOW: Its place is the sine and cosine of an angle that grows by 32 a frame, so a round takes 128 frames; the height
#      is the sine of one that grows by 64. Both begin at the angle the cube was given. It also turns by 32 a frame.
#      A hit is looked for first.
# Entry: the actor. Exit: its place and turn.
.section .text.MoveCirclingCube, "ax", @progbits
.globl MoveCirclingCube
MoveCirclingCube:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    jal CheckSlopeCubeHit
     sw $s0, 0x10($sp)
    bne $v0, $zero, .L800B364C
     nop
    lh $s0, 0x86($s1)
    lh $v0, 0x88($s1)
    sll $s0, $s0, 5
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lw $v0, 0x3C($s1)
    sll $v1, $v1, 6
    addu $v1, $v1, $v0
    jal rcos
     sw $v1, 0x28($s1)
    lh $a0, 0x86($s1)
    lh $v1, 0x88($s1)
    lw $a1, 0x40($s1)
    sw $zero, 0x2C($s1)
    sh $zero, 0x24($s1)
    sll $a0, $a0, 6
    addu $a0, $a0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 6
    lhu $v0, 0x20($s1)
    addu $v1, $v1, $a1
    sw $v1, 0x30($s1)
    addiu $v0, $v0, 0x20
    jal rsin
     sh $v0, 0x20($s1)
    sll $v0, $v0, 6
    lhu $v1, 0x86($s1)
    lw $a0, 0x44($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sw $v0, 0x2C($s1)
    sh $v1, 0x86($s1)
.L800B364C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B3664 CheckSlopeCubeHit
# WHAT IT DOES: Looks whether the rider has hit a cube. A hard hit lets it fly up, after a soft one it goes on moving
#      for 61 frames, flickers and goes.
# HOW: A hard hit is one at a speed above 256: the cube takes the rider's movement, cannot be hit again and gets a
#      sound and the routine that lets it fly up. After a soft one a count begins, and while it runs no other hit is
#      looked at.
# Entry: the actor. Exit: 1 when the cube shall not be moved any more.
.section .text.CheckSlopeCubeHit, "ax", @progbits
.globl CheckSlopeCubeHit
CheckSlopeCubeHit:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    sw $ra, 0x18($sp)
    lh $v1, 0x84($a1)
    nop
    beq $v1, $zero, .L800B36C0
     addu $v0, $v1, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($a1)
    slti $v0, $v1, 0x3D
    bne $v0, $zero, .L800B3728
     addu $v0, $zero, $zero
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B3724
     sh $v1, 0x8A($a1)
    sb $zero, 0x0($a1)
    j .L800B3728
     ori $v0, $zero, 0x1
.L800B36C0:
    lbu $v0, 0x1($a1)
    nop
    beq $v0, $zero, .L800B3728
     addu $v0, $zero, $zero
    lbu $v0, 0x1($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B371C
     addu $a2, $zero, $zero
    lui $v1, %hi(RaiseSlopeCube)
    addiu $v1, $v1, %lo(RaiseSlopeCube)
    lw $v0, 0x7C($a1)
    lw $a0, 0x80($a1)
    sh $zero, 0x84($a1)
    sh $zero, 0x14($a1)
    sw $v1, 0x38($a1)
    sw $a0, 0x74($a1)
    ori $a0, $zero, 0x2
    sw $v0, 0x6C($a1)
    jal PlaySnowboardSound
     ori $a1, $zero, 0x10C
    j .L800B3728
     ori $v0, $zero, 0x1
.L800B371C:
    ori $v0, $zero, 0x1
    sh $v0, 0x84($a1)
.L800B3724:
    addu $v0, $zero, $zero
.L800B3728:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B3738 RaiseSlopeCube
# WHAT IT DOES: Lets a cube that was hit fly up, with the rider's movement and turning faster and faster, and go.
# HOW: It rises faster by three quarters of a pixel a frame, and its turn for each frame grows by 4 in the direction
#      it has. After 61 frames it flickers for 31.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.RaiseSlopeCube, "ax", @progbits
.globl RaiseSlopeCube
RaiseSlopeCube:
    addu $a2, $a0, $zero
    lhu $v0, 0x84($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B3780
     sh $v1, 0x84($a2)
    lhu $v0, 0x8A($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B3780
     sh $v1, 0x8A($a2)
    sb $zero, 0x0($a2)
.L800B3780:
    lw $v0, 0x28($a2)
    lw $a0, 0x6C($a2)
    lw $v1, 0x30($a2)
    lw $a1, 0x74($a2)
    sh $zero, 0x24($a2)
    addu $v0, $v0, $a0
    sw $v0, 0x28($a2)
    lw $v0, 0x70($a2)
    addu $v1, $v1, $a1
    sw $v1, 0x30($a2)
    lw $v1, 0x2C($a2)
    addiu $v0, $v0, -0xC00
    sw $v0, 0x70($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($a2)
    lhu $v0, 0x20($a2)
    lhu $v1, 0x48($a2)
    lw $a0, 0x48($a2)
    addu $v0, $v0, $v1
    bgez $a0, .L800B37DC
     sh $v0, 0x20($a2)
    j .L800B37E0
     addiu $v0, $a0, -0x4
.L800B37DC:
    addiu $v0, $a0, 0x4
.L800B37E0:
    jr $ra
     sw $v0, 0x48($a2)

# @routine snobo2 800B37E8 PlaceFloatingCube
# WHAT IT DOES: Puts a cube that floats up and down on a piece of the course. With the clock there is none.
# HOW: The middle of its way is the given height above the place. It is not looked at whether an actor was free.
# Entry: the piece, the place with its height, its turning and the angle it begins at. Exit: one more actor.
.section .text.PlaceFloatingCube, "ax", @progbits
.globl PlaceFloatingCube
PlaceFloatingCube:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B3984
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x1
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800E0194)
    sh $v0, %lo(D_800E0194)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E019C)
    sw $v0, %lo(D_800E019C)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800E01A0)
    sw $v0, %lo(D_800E01A0)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800E01A4)
    sw $v0, %lo(D_800E01A4)($at)
.L800B3890:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B38CC
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B38DC
     addu $a2, $v1, $zero
.L800B38CC:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B3890
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B38DC:
    beq $a2, $zero, .L800B3958
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_floating_cube_template)
    addiu $a3, $a3, %lo(saucer_floating_cube_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B38FC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B38FC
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
.L800B3958:
    lhu $v0, 0xC($t1)
    nop
    sh $v0, 0x88($a2)
    lh $v0, 0xA($t1)
    nop
    sw $v0, 0x48($a2)
    lh $v0, 0x8($t1)
    lw $v1, 0x2C($a2)
    sll $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, 0x44($a2)
.L800B3984:
    jr $ra
     nop

# @routine snobo2 800B398C MoveFloatingCube
# WHAT IT DOES: Lets a cube float up and down by 32 pixels, turning.
# HOW: The height is the sine of an angle that grows by 32 a frame, so up and down takes 128 frames. The turn for
#      each frame is the one the cube was given. A hit is looked for first.
# Entry: the actor. Exit: its place and turn.
.section .text.MoveFloatingCube, "ax", @progbits
.globl MoveFloatingCube
MoveFloatingCube:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $v1, 0x84($s0)
    nop
    beq $v1, $zero, .L800B39EC
     addu $v0, $v1, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($s0)
    slti $v0, $v1, 0x3D
    bne $v0, $zero, .L800B3A54
     addu $v0, $zero, $zero
    lhu $v0, 0x8A($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B3A50
     sh $v1, 0x8A($s0)
    sb $zero, 0x0($s0)
    j .L800B3A54
     ori $v0, $zero, 0x1
.L800B39EC:
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B3A54
     addu $v0, $zero, $zero
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B3A48
     ori $a0, $zero, 0x2
    lui $v1, %hi(RaiseSlopeCube)
    addiu $v1, $v1, %lo(RaiseSlopeCube)
    lw $v0, 0x7C($s0)
    lw $a1, 0x80($s0)
    addu $a2, $zero, $zero
    sh $zero, 0x84($s0)
    sh $zero, 0x14($s0)
    sw $v1, 0x38($s0)
    sw $a1, 0x74($s0)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     sw $v0, 0x6C($s0)
    j .L800B3A54
     ori $v0, $zero, 0x1
.L800B3A48:
    ori $v0, $zero, 0x1
    sh $v0, 0x84($s0)
.L800B3A50:
    addu $v0, $zero, $zero
.L800B3A54:
    bne $v0, $zero, .L800B3AA0
     nop
    lhu $v0, 0x86($s0)
    lh $v1, 0x88($s0)
    sll $a0, $v0, 16
    sra $a0, $a0, 11
    addu $a0, $a0, $v1
    addiu $v0, $v0, 0x1
    jal rsin
     sh $v0, 0x86($s0)
    lw $a0, 0x44($s0)
    lhu $v1, 0x20($s0)
    lhu $a1, 0x48($s0)
    sll $v0, $v0, 5
    sh $zero, 0x24($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x2C($s0)
    sh $v1, 0x20($s0)
.L800B3AA0:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
