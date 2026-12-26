# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B61C8 HitStoryCeiling
# WHAT IT DOES: Lets the rider hit the ceiling of the crystal cave.
# HOW: He gets step 11, and his movement goes downwards, with at least 64 pixels per frame.
# Entry: nothing. Exit: the rider's step and movement.
.section .text.HitStoryCeiling, "ax", @progbits
.globl HitStoryCeiling
HitStoryCeiling:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_800DB20C)
    lw $v1, %lo(D_800DB20C)($v1)
    ori $v0, $zero, 0xB
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800DB1E0)
    sh $v0, %lo(D_800DB1E0)($at)
    bgez $v1, .L800B61F0
     lui $v0, 0x3
    subu $v1, $zero, $v1
.L800B61F0:
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B6204
     ori $a0, $zero, 0x2
    lui $v1, 0x4
.L800B6204:
    lui $at, %hi(D_800DB20C)
    sw $v1, %lo(D_800DB20C)($at)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B6228 PlaceStoryPiece415CrystalGroup
# WHAT IT DOES: Puts a group of white crystals on piece 415 of the course, and keeps the rider under the ceiling
#      there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece415CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece415CrystalGroup
PlaceStoryPiece415CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B6378
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_415_crystal_group)
    lw $a0, %lo(story_piece_415_crystal_group)($a0)
    lui $a1, %hi(D_800DC780)
    lw $a1, %lo(D_800DC780)($a1)
    lui $v1, %hi(D_800DC77C)
    lw $v1, %lo(D_800DC77C)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B62AC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B62E8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B62F8
     addu $a2, $v1, $zero
.L800B62E8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B62AC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B62F8:
    beq $a2, $zero, .L800B6378
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B631C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B631C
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
.L800B6378:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B63D0
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B63D0
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B63D0
     nop
    jal HitStoryCeiling
     nop
.L800B63D0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B63E0 PlaceStoryPiece416CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 416 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece416CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece416CrystalGroups
PlaceStoryPiece416CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B6670
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_416_crystal_groups)
    lw $a0, %lo(story_piece_416_crystal_groups)($a0)
    lui $a1, %hi(D_800DC78C)
    lw $a1, %lo(D_800DC78C)($a1)
    lui $v1, %hi(D_800DC788)
    lw $v1, %lo(D_800DC788)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B6464:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B64A0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B64B0
     addu $a2, $v1, $zero
.L800B64A0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B6464
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B64B0:
    beq $a2, $zero, .L800B6530
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B64D4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B64D4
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
.L800B6530:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC790)
    lw $a0, %lo(D_800DC790)($a0)
    lui $a1, %hi(D_800DC798)
    lw $a1, %lo(D_800DC798)($a1)
    lui $v1, %hi(D_800DC794)
    lw $v1, %lo(D_800DC794)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B65A4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B65E0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B65F0
     addu $a2, $v1, $zero
.L800B65E0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B65A4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B65F0:
    beq $a2, $zero, .L800B6670
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B6614:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6614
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
.L800B6670:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B66C8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B66C8
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B66C8
     nop
    jal HitStoryCeiling
     nop
.L800B66C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B66D8 PlaceStoryPiece417CrystalGroup
# WHAT IT DOES: Puts a group of white crystals, a single white crystal and a single yellow crystal on piece 417 of
#      the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece417CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece417CrystalGroup
PlaceStoryPiece417CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B6AA8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_417_crystal_group)
    lw $a0, %lo(story_piece_417_crystal_group)($a0)
    lui $a1, %hi(D_800DC7A4)
    lw $a1, %lo(D_800DC7A4)($a1)
    lui $v1, %hi(D_800DC7A0)
    lw $v1, %lo(D_800DC7A0)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B675C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6798
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B67A8
     addu $a2, $v1, $zero
.L800B6798:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B675C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B67A8:
    beq $a2, $zero, .L800B6828
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B67CC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B67CC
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
.L800B6828:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_417_crystals)
    lw $a0, %lo(story_piece_417_crystals)($a0)
    lui $v1, %hi(D_800DC7AC)
    lw $v1, %lo(D_800DC7AC)($v1)
    lui $a1, %hi(D_800DC7B0)
    lw $a1, %lo(D_800DC7B0)($a1)
    ori $v0, $zero, 0xF9
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B689C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B68D8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B68E8
     addu $a2, $v1, $zero
.L800B68D8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B689C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B68E8:
    beq $a2, $zero, .L800B6968
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B690C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B690C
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
.L800B6968:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC7B4)
    lw $a0, %lo(D_800DC7B4)($a0)
    lui $v1, %hi(D_800DC7B8)
    lw $v1, %lo(D_800DC7B8)($v1)
    lui $a1, %hi(D_800DC7BC)
    lw $a1, %lo(D_800DC7BC)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x151C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B69DC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6A18
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B6A28
     addu $a2, $v1, $zero
.L800B6A18:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B69DC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B6A28:
    beq $a2, $zero, .L800B6AA8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B6A4C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6A4C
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
.L800B6AA8:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B6B00
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B6B00
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B6B00
     nop
    jal HitStoryCeiling
     nop
.L800B6B00:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B6B10 PlaceStoryPiece424CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 424 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece424CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece424CrystalGroups
PlaceStoryPiece424CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B6DA0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_424_crystal_groups)
    lw $a0, %lo(story_piece_424_crystal_groups)($a0)
    lui $a1, %hi(D_800DC7C8)
    lw $a1, %lo(D_800DC7C8)($a1)
    lui $v1, %hi(D_800DC7C4)
    lw $v1, %lo(D_800DC7C4)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B6B94:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6BD0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B6BE0
     addu $a2, $v1, $zero
.L800B6BD0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B6B94
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B6BE0:
    beq $a2, $zero, .L800B6C60
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B6C04:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6C04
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
.L800B6C60:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC7CC)
    lw $a0, %lo(D_800DC7CC)($a0)
    lui $a1, %hi(D_800DC7D4)
    lw $a1, %lo(D_800DC7D4)($a1)
    lui $v1, %hi(D_800DC7D0)
    lw $v1, %lo(D_800DC7D0)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B6CD4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6D10
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B6D20
     addu $a2, $v1, $zero
.L800B6D10:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B6CD4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B6D20:
    beq $a2, $zero, .L800B6DA0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B6D44:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6D44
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
.L800B6DA0:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B6DF8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B6DF8
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B6DF8
     nop
    jal HitStoryCeiling
     nop
.L800B6DF8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B6E08 PlaceStoryPiece425CrystalGroup
# WHAT IT DOES: Puts a group of white crystals on piece 425 of the course, and keeps the rider under the ceiling
#      there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece425CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece425CrystalGroup
PlaceStoryPiece425CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B6F58
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_425_crystal_group)
    lw $a0, %lo(story_piece_425_crystal_group)($a0)
    lui $a1, %hi(D_800DC7E0)
    lw $a1, %lo(D_800DC7E0)($a1)
    lui $v1, %hi(D_800DC7DC)
    lw $v1, %lo(D_800DC7DC)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B6E8C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6EC8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B6ED8
     addu $a2, $v1, $zero
.L800B6EC8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B6E8C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B6ED8:
    beq $a2, $zero, .L800B6F58
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B6EFC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6EFC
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
.L800B6F58:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B6FB0
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B6FB0
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B6FB0
     nop
    jal HitStoryCeiling
     nop
.L800B6FB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B6FC0 PlaceStoryPiece426CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 426 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece426CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece426CrystalGroups
PlaceStoryPiece426CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B7250
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_426_crystal_groups)
    lw $a0, %lo(story_piece_426_crystal_groups)($a0)
    lui $a1, %hi(D_800DC7EC)
    lw $a1, %lo(D_800DC7EC)($a1)
    lui $v1, %hi(D_800DC7E8)
    lw $v1, %lo(D_800DC7E8)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7044:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7080
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7090
     addu $a2, $v1, $zero
.L800B7080:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7044
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7090:
    beq $a2, $zero, .L800B7110
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B70B4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B70B4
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
.L800B7110:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC7F0)
    lw $a0, %lo(D_800DC7F0)($a0)
    lui $a1, %hi(D_800DC7F8)
    lw $a1, %lo(D_800DC7F8)($a1)
    lui $v1, %hi(D_800DC7F4)
    lw $v1, %lo(D_800DC7F4)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7184:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B71C0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B71D0
     addu $a2, $v1, $zero
.L800B71C0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7184
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B71D0:
    beq $a2, $zero, .L800B7250
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B71F4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B71F4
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
.L800B7250:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B72A8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B72A8
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B72A8
     nop
    jal HitStoryCeiling
     nop
.L800B72A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B72B8 PlaceStoryPiece427CrystalGroup
# WHAT IT DOES: Puts a group of white crystals, a single purple crystal and a single white crystal on piece 427 of
#      the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece427CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece427CrystalGroup
PlaceStoryPiece427CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B7688
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_427_crystal_group)
    lw $a0, %lo(story_piece_427_crystal_group)($a0)
    lui $a1, %hi(D_800DC804)
    lw $a1, %lo(D_800DC804)($a1)
    lui $v1, %hi(D_800DC800)
    lw $v1, %lo(D_800DC800)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B733C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7378
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7388
     addu $a2, $v1, $zero
.L800B7378:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B733C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7388:
    beq $a2, $zero, .L800B7408
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B73AC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B73AC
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
.L800B7408:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_427_crystals)
    lw $a0, %lo(story_piece_427_crystals)($a0)
    lui $v1, %hi(D_800DC80C)
    lw $v1, %lo(D_800DC80C)($v1)
    lui $a1, %hi(D_800DC810)
    lw $a1, %lo(D_800DC810)($a1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B747C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B74B8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B74C8
     addu $a2, $v1, $zero
.L800B74B8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B747C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B74C8:
    beq $a2, $zero, .L800B7548
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B74EC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B74EC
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
.L800B7548:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC814)
    lw $a0, %lo(D_800DC814)($a0)
    lui $v1, %hi(D_800DC818)
    lw $v1, %lo(D_800DC818)($v1)
    lui $a1, %hi(D_800DC81C)
    lw $a1, %lo(D_800DC81C)($a1)
    ori $v0, $zero, 0xF9
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B75BC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B75F8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7608
     addu $a2, $v1, $zero
.L800B75F8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B75BC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7608:
    beq $a2, $zero, .L800B7688
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B762C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B762C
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
.L800B7688:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B76E0
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B76E0
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B76E0
     nop
    jal HitStoryCeiling
     nop
.L800B76E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B76F0 PlaceStoryPiece428CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 428 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece428CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece428CrystalGroups
PlaceStoryPiece428CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B7980
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_428_crystal_groups)
    lw $a0, %lo(story_piece_428_crystal_groups)($a0)
    lui $a1, %hi(D_800DC828)
    lw $a1, %lo(D_800DC828)($a1)
    lui $v1, %hi(D_800DC824)
    lw $v1, %lo(D_800DC824)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7774:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B77B0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B77C0
     addu $a2, $v1, $zero
.L800B77B0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7774
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B77C0:
    beq $a2, $zero, .L800B7840
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B77E4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B77E4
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
.L800B7840:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC82C)
    lw $a0, %lo(D_800DC82C)($a0)
    lui $a1, %hi(D_800DC834)
    lw $a1, %lo(D_800DC834)($a1)
    lui $v1, %hi(D_800DC830)
    lw $v1, %lo(D_800DC830)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B78B4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B78F0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7900
     addu $a2, $v1, $zero
.L800B78F0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B78B4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7900:
    beq $a2, $zero, .L800B7980
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B7924:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B7924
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
.L800B7980:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B79D8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B79D8
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B79D8
     nop
    jal HitStoryCeiling
     nop
.L800B79D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B79E8 PlaceStoryPiece429CrystalGroup
# WHAT IT DOES: Puts a group of white crystals, a single yellow crystal and a single purple crystal on piece 429 of
#      the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece429CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece429CrystalGroup
PlaceStoryPiece429CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B7DB8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_429_crystal_group)
    lw $a0, %lo(story_piece_429_crystal_group)($a0)
    lui $a1, %hi(D_800DC840)
    lw $a1, %lo(D_800DC840)($a1)
    lui $v1, %hi(D_800DC83C)
    lw $v1, %lo(D_800DC83C)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7A6C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7AA8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7AB8
     addu $a2, $v1, $zero
.L800B7AA8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7A6C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7AB8:
    beq $a2, $zero, .L800B7B38
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B7ADC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B7ADC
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
.L800B7B38:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_429_crystals)
    lw $a0, %lo(story_piece_429_crystals)($a0)
    lui $v1, %hi(D_800DC848)
    lw $v1, %lo(D_800DC848)($v1)
    lui $a1, %hi(D_800DC84C)
    lw $a1, %lo(D_800DC84C)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B7BAC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7BE8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7BF8
     addu $a2, $v1, $zero
.L800B7BE8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7BAC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7BF8:
    beq $a2, $zero, .L800B7C78
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B7C1C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B7C1C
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
.L800B7C78:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC850)
    lw $a0, %lo(D_800DC850)($a0)
    lui $v1, %hi(D_800DC854)
    lw $v1, %lo(D_800DC854)($v1)
    lui $a1, %hi(D_800DC858)
    lw $a1, %lo(D_800DC858)($a1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B7CEC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7D28
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7D38
     addu $a2, $v1, $zero
.L800B7D28:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7CEC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7D38:
    beq $a2, $zero, .L800B7DB8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B7D5C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B7D5C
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
.L800B7DB8:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B7E10
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B7E10
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B7E10
     nop
    jal HitStoryCeiling
     nop
.L800B7E10:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B7E20 PlaceStoryPiece430CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 430 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece430CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece430CrystalGroups
PlaceStoryPiece430CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B80B0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_430_crystal_groups)
    lw $a0, %lo(story_piece_430_crystal_groups)($a0)
    lui $a1, %hi(D_800DC864)
    lw $a1, %lo(D_800DC864)($a1)
    lui $v1, %hi(D_800DC860)
    lw $v1, %lo(D_800DC860)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7EA4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B7EE0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B7EF0
     addu $a2, $v1, $zero
.L800B7EE0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7EA4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B7EF0:
    beq $a2, $zero, .L800B7F70
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B7F14:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B7F14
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
.L800B7F70:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC868)
    lw $a0, %lo(D_800DC868)($a0)
    lui $a1, %hi(D_800DC870)
    lw $a1, %lo(D_800DC870)($a1)
    lui $v1, %hi(D_800DC86C)
    lw $v1, %lo(D_800DC86C)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B7FE4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8020
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8030
     addu $a2, $v1, $zero
.L800B8020:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B7FE4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8030:
    beq $a2, $zero, .L800B80B0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8054:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8054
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
.L800B80B0:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B8108
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B8108
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B8108
     nop
    jal HitStoryCeiling
     nop
.L800B8108:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B8118 PlaceStoryPiece431CrystalGroup
# WHAT IT DOES: Puts a group of white crystals, a single yellow crystal and a single purple crystal on piece 431 of
#      the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece431CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece431CrystalGroup
PlaceStoryPiece431CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B84E8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_431_crystal_group)
    lw $a0, %lo(story_piece_431_crystal_group)($a0)
    lui $a1, %hi(D_800DC87C)
    lw $a1, %lo(D_800DC87C)($a1)
    lui $v1, %hi(D_800DC878)
    lw $v1, %lo(D_800DC878)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B819C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B81D8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B81E8
     addu $a2, $v1, $zero
.L800B81D8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B819C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B81E8:
    beq $a2, $zero, .L800B8268
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B820C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B820C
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
.L800B8268:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_431_crystals)
    lw $a0, %lo(story_piece_431_crystals)($a0)
    lui $v1, %hi(D_800DC884)
    lw $v1, %lo(D_800DC884)($v1)
    lui $a1, %hi(D_800DC888)
    lw $a1, %lo(D_800DC888)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B82DC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8318
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8328
     addu $a2, $v1, $zero
.L800B8318:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B82DC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8328:
    beq $a2, $zero, .L800B83A8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B834C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B834C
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
.L800B83A8:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC88C)
    lw $a0, %lo(D_800DC88C)($a0)
    lui $v1, %hi(D_800DC890)
    lw $v1, %lo(D_800DC890)($v1)
    lui $a1, %hi(D_800DC894)
    lw $a1, %lo(D_800DC894)($a1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B841C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8458
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8468
     addu $a2, $v1, $zero
.L800B8458:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B841C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8468:
    beq $a2, $zero, .L800B84E8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B848C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B848C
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
.L800B84E8:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B8540
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B8540
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B8540
     nop
    jal HitStoryCeiling
     nop
.L800B8540:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B8550 PlaceStoryPiece432CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals, a group of purple crystals, a single white crystal and a single
#      yellow crystal on piece 432 of the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece432CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece432CrystalGroups
PlaceStoryPiece432CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B8A60
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_432_crystal_groups)
    lw $a0, %lo(story_piece_432_crystal_groups)($a0)
    lui $a1, %hi(D_800DC8A0)
    lw $a1, %lo(D_800DC8A0)($a1)
    lui $v1, %hi(D_800DC89C)
    lw $v1, %lo(D_800DC89C)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B85D4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8610
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8620
     addu $a2, $v1, $zero
.L800B8610:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B85D4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8620:
    beq $a2, $zero, .L800B86A0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8644:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8644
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
.L800B86A0:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC8A4)
    lw $a0, %lo(D_800DC8A4)($a0)
    lui $a1, %hi(D_800DC8AC)
    lw $a1, %lo(D_800DC8AC)($a1)
    lui $v1, %hi(D_800DC8A8)
    lw $v1, %lo(D_800DC8A8)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B8714:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8750
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8760
     addu $a2, $v1, $zero
.L800B8750:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8714
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8760:
    beq $a2, $zero, .L800B87E0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8784:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8784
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
.L800B87E0:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_432_crystals)
    lw $a0, %lo(story_piece_432_crystals)($a0)
    lui $v1, %hi(D_800DC8B4)
    lw $v1, %lo(D_800DC8B4)($v1)
    lui $a1, %hi(D_800DC8B8)
    lw $a1, %lo(D_800DC8B8)($a1)
    ori $v0, $zero, 0xF9
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x51C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B8854:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8890
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B88A0
     addu $a2, $v1, $zero
.L800B8890:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8854
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B88A0:
    beq $a2, $zero, .L800B8920
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B88C4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B88C4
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
.L800B8920:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC8BC)
    lw $a0, %lo(D_800DC8BC)($a0)
    lui $v1, %hi(D_800DC8C0)
    lw $v1, %lo(D_800DC8C0)($v1)
    lui $a1, %hi(D_800DC8C4)
    lw $a1, %lo(D_800DC8C4)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B8994:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B89D0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B89E0
     addu $a2, $v1, $zero
.L800B89D0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8994
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B89E0:
    beq $a2, $zero, .L800B8A60
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8A04:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8A04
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
.L800B8A60:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B8AB8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B8AB8
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B8AB8
     nop
    jal HitStoryCeiling
     nop
.L800B8AB8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B8AC8 PlaceStoryPiece439CrystalGroup
# WHAT IT DOES: Puts a group of white crystals on piece 439 of the course, and keeps the rider under the ceiling
#      there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece439CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece439CrystalGroup
PlaceStoryPiece439CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B8C18
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_439_crystal_group)
    lw $a0, %lo(story_piece_439_crystal_group)($a0)
    lui $a1, %hi(D_800DC8D0)
    lw $a1, %lo(D_800DC8D0)($a1)
    lui $v1, %hi(D_800DC8CC)
    lw $v1, %lo(D_800DC8CC)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B8B4C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8B88
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8B98
     addu $a2, $v1, $zero
.L800B8B88:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8B4C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8B98:
    beq $a2, $zero, .L800B8C18
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8BBC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8BBC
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
.L800B8C18:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B8C70
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B8C70
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B8C70
     nop
    jal HitStoryCeiling
     nop
.L800B8C70:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B8C80 PlaceStoryPiece440CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 440 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece440CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece440CrystalGroups
PlaceStoryPiece440CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B8F10
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_440_crystal_groups)
    lw $a0, %lo(story_piece_440_crystal_groups)($a0)
    lui $a1, %hi(D_800DC8DC)
    lw $a1, %lo(D_800DC8DC)($a1)
    lui $v1, %hi(D_800DC8D8)
    lw $v1, %lo(D_800DC8D8)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B8D04:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8D40
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8D50
     addu $a2, $v1, $zero
.L800B8D40:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8D04
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8D50:
    beq $a2, $zero, .L800B8DD0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8D74:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8D74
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
.L800B8DD0:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC8E0)
    lw $a0, %lo(D_800DC8E0)($a0)
    lui $a1, %hi(D_800DC8E8)
    lw $a1, %lo(D_800DC8E8)($a1)
    lui $v1, %hi(D_800DC8E4)
    lw $v1, %lo(D_800DC8E4)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B8E44:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B8E80
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B8E90
     addu $a2, $v1, $zero
.L800B8E80:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8E44
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B8E90:
    beq $a2, $zero, .L800B8F10
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B8EB4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B8EB4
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
.L800B8F10:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B8F68
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B8F68
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B8F68
     nop
    jal HitStoryCeiling
     nop
.L800B8F68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B8F78 PlaceStoryPiece441CrystalGroup
# WHAT IT DOES: Puts a group of white crystals, a single purple crystal, two single yellow crystals and a single
#      purple crystal on piece 441 of the course, and keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece441CrystalGroup, "ax", @progbits
.globl PlaceStoryPiece441CrystalGroup
PlaceStoryPiece441CrystalGroup:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B95C8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_441_crystal_group)
    lw $a0, %lo(story_piece_441_crystal_group)($a0)
    lui $a1, %hi(D_800DC8F4)
    lw $a1, %lo(D_800DC8F4)($a1)
    lui $v1, %hi(D_800DC8F0)
    lw $v1, %lo(D_800DC8F0)($v1)
    ori $v0, $zero, 0xF8
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B8FFC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9038
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9048
     addu $a2, $v1, $zero
.L800B9038:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B8FFC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9048:
    beq $a2, $zero, .L800B90C8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B906C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B906C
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
.L800B90C8:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_441_crystals)
    lw $a0, %lo(story_piece_441_crystals)($a0)
    lui $v1, %hi(D_800DC8FC)
    lw $v1, %lo(D_800DC8FC)($v1)
    lui $a1, %hi(D_800DC900)
    lw $a1, %lo(D_800DC900)($a1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x151C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B913C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9178
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9188
     addu $a2, $v1, $zero
.L800B9178:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B913C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9188:
    beq $a2, $zero, .L800B9208
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B91AC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B91AC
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
.L800B9208:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC904)
    lw $a0, %lo(D_800DC904)($a0)
    lui $v1, %hi(D_800DC908)
    lw $v1, %lo(D_800DC908)($v1)
    lui $a1, %hi(D_800DC90C)
    lw $a1, %lo(D_800DC90C)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0x151C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B927C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B92B8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B92C8
     addu $a2, $v1, $zero
.L800B92B8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B927C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B92C8:
    beq $a2, $zero, .L800B9348
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B92EC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B92EC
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
.L800B9348:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC910)
    lw $a0, %lo(D_800DC910)($a0)
    lui $v1, %hi(D_800DC914)
    lw $v1, %lo(D_800DC914)($v1)
    lui $a1, %hi(D_800DC918)
    lw $a1, %lo(D_800DC918)($a1)
    ori $v0, $zero, 0xFC
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B93BC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B93F8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9408
     addu $a2, $v1, $zero
.L800B93F8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B93BC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9408:
    beq $a2, $zero, .L800B9488
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B942C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B942C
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
.L800B9488:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC91C)
    lw $a0, %lo(D_800DC91C)($a0)
    lui $v1, %hi(D_800DC920)
    lw $v1, %lo(D_800DC920)($v1)
    lui $a1, %hi(D_800DC924)
    lw $a1, %lo(D_800DC924)($a1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(story_crystal_template)
    sh $v0, %lo(story_crystal_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBC1C)
    sh $v0, %lo(D_800DBC1C)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBC28)
    sw $v1, %lo(D_800DBC28)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBC24)
    sw $a0, %lo(D_800DBC24)($at)
    lui $at, %hi(D_800DBC2C)
    sw $a1, %lo(D_800DBC2C)($at)
    lui $at, %hi(D_800DBC30)
    sw $v1, %lo(D_800DBC30)($at)
.L800B94FC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9538
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9548
     addu $a2, $v1, $zero
.L800B9538:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B94FC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9548:
    beq $a2, $zero, .L800B95C8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_template)
    addiu $a3, $a3, %lo(story_crystal_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B956C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B956C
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
.L800B95C8:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B9620
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B9620
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B9620
     nop
    jal HitStoryCeiling
     nop
.L800B9620:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B9630 PlaceStoryPiece442CrystalGroups
# WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 442 of the course, and
#      keeps the rider under the ceiling there.
# HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece442CrystalGroups, "ax", @progbits
.globl PlaceStoryPiece442CrystalGroups
PlaceStoryPiece442CrystalGroups:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B98C0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_442_crystal_groups)
    lw $a0, %lo(story_piece_442_crystal_groups)($a0)
    lui $a1, %hi(D_800DC930)
    lw $a1, %lo(D_800DC930)($a1)
    lui $v1, %hi(D_800DC92C)
    lw $v1, %lo(D_800DC92C)($v1)
    ori $v0, $zero, 0xFB
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B96B4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B96F0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9700
     addu $a2, $v1, $zero
.L800B96F0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B96B4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9700:
    beq $a2, $zero, .L800B9780
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B9724:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9724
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
.L800B9780:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC934)
    lw $a0, %lo(D_800DC934)($a0)
    lui $a1, %hi(D_800DC93C)
    lw $a1, %lo(D_800DC93C)($a1)
    lui $v1, %hi(D_800DC938)
    lw $v1, %lo(D_800DC938)($v1)
    ori $v0, $zero, 0xFE
    lui $at, %hi(story_crystal_group_template)
    sh $v0, %lo(story_crystal_group_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBBD4)
    sh $v0, %lo(D_800DBBD4)($at)
    lui $v0, 0x40
    lui $at, %hi(D_800DBBE0)
    sw $v1, %lo(D_800DBBE0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBBDC)
    sw $a0, %lo(D_800DBBDC)($at)
    lui $at, %hi(D_800DBBE4)
    sw $a1, %lo(D_800DBBE4)($at)
    lui $at, %hi(D_800DBBE8)
    sw $v1, %lo(D_800DBBE8)($at)
.L800B97F4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9830
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9840
     addu $a2, $v1, $zero
.L800B9830:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B97F4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9840:
    beq $a2, $zero, .L800B98C0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_crystal_group_template)
    addiu $a3, $a3, %lo(story_crystal_group_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B9864:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9864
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
.L800B98C0:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $v0, $t2, .L800B9918
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB1E0)
    lbu $v1, %lo(D_800DB1E0)($v1)
    nop
    beq $v1, $v0, .L800B9918
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B9918
     nop
    jal HitStoryCeiling
     nop
.L800B9918:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF59C CheckStoryPiece491Ceiling
# WHAT IT DOES: Keeps the rider under the vaulted ceiling of the piece on which the cave begins.
# HOW: A table gives the height of the ceiling for each pair of triangles. Triangles before number 60 belong
#      to the part in front of it and are left out.
# Entry: the piece's number. Exit: nothing.
.section .text.CheckStoryPiece491Ceiling, "ax", @progbits
.globl CheckStoryPiece491Ceiling
CheckStoryPiece491Ceiling:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    addiu $sp, $sp, -0x18
    bne $a0, $v0, .L800BF660
     sw $ra, 0x10($sp)
    lui $v0, %hi(face_number)
    lh $v0, %lo(face_number)($v0)
    nop
    addiu $v0, $v0, -0x3C
    sra $a0, $v0, 1
    bltz $a0, .L800BF660
     ori $v0, $zero, 0xB
    lui $a1, %hi(D_800DB1E0)
    addiu $a1, $a1, %lo(D_800DB1E0)
    lbu $v1, 0x0($a1)
    nop
    beq $v1, $v0, .L800BF660
     nop
    lui $v1, %hi(D_800DB1EC)
    lw $v1, %lo(D_800DB1EC)($v1)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    nop
    subu $v1, $v1, $v0
    sll $v0, $a0, 1
    lui $at, %hi(story_ceiling_heights)
    addu $at, $at, $v0
    lh $v0, %lo(story_ceiling_heights)($at)
    sra $v1, $v1, 12
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800BF660
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB20C)
    lw $v1, %lo(D_800DB20C)($v1)
    nop
    bgez $v1, .L800BF634
     sh $v0, 0x0($a1)
    subu $v1, $zero, $v1
.L800BF634:
    lui $v0, 0x3
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BF64C
     ori $a0, $zero, 0x2
    lui $v1, 0x4
.L800BF64C:
    lui $at, %hi(D_800DB20C)
    sw $v1, %lo(D_800DB20C)($at)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800BF660:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF670 CheckStoryPiece492Ceiling
# WHAT IT DOES: Keeps the rider under the vaulted ceiling of a piece of the cave.
# HOW: A table gives the height of the ceiling for each pair of triangles. Triangles before number 48 belong
#      to the open part and are left out.
# Entry: the piece's number. Exit: nothing.
.section .text.CheckStoryPiece492Ceiling, "ax", @progbits
.globl CheckStoryPiece492Ceiling
CheckStoryPiece492Ceiling:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    addiu $sp, $sp, -0x18
    bne $a0, $v0, .L800BF734
     sw $ra, 0x10($sp)
    lui $v0, %hi(face_number)
    lh $v0, %lo(face_number)($v0)
    nop
    addiu $v0, $v0, -0x30
    sra $a0, $v0, 1
    bltz $a0, .L800BF734
     ori $v0, $zero, 0xB
    lui $a1, %hi(D_800DB1E0)
    addiu $a1, $a1, %lo(D_800DB1E0)
    lbu $v1, 0x0($a1)
    nop
    beq $v1, $v0, .L800BF734
     nop
    lui $v1, %hi(D_800DB1EC)
    lw $v1, %lo(D_800DB1EC)($v1)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    nop
    subu $v1, $v1, $v0
    sll $v0, $a0, 1
    lui $at, %hi(story_ceiling_heights)
    addu $at, $at, $v0
    lh $v0, %lo(story_ceiling_heights)($at)
    sra $v1, $v1, 12
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800BF734
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DB20C)
    lw $v1, %lo(D_800DB20C)($v1)
    nop
    bgez $v1, .L800BF708
     sh $v0, 0x0($a1)
    subu $v1, $zero, $v1
.L800BF708:
    lui $v0, 0x3
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BF720
     ori $a0, $zero, 0x2
    lui $v1, 0x4
.L800BF720:
    lui $at, %hi(D_800DB20C)
    sw $v1, %lo(D_800DB20C)($at)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800BF734:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
