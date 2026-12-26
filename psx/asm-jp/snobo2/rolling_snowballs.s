# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B1200 PlaceRollingSnowball
# WHAT IT DOES: Puts a snowball with a moogle on it on a piece of the course. With the clock there is none.
# HOW: The place says how big it is, how fast and far it rolls, and the frame it begins at. Nothing asks whether actors
#      were free.
# Entry: the piece, the place. Exit: two more actors.
.section .text.PlaceRollingSnowball, "ax", @progbits
.globl PlaceRollingSnowball
PlaceRollingSnowball:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800B1538
     addu $t4, $a0, $zero
    lh $v0, 0xE($t1)
    nop
    beq $v0, $zero, .L800B1264
     ori $v0, $zero, 0xE8
    lui $at, %hi(saucer_snowball_template)
    sh $v0, %lo(saucer_snowball_template)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_800DFDE0)
    sh $v0, %lo(D_800DFDE0)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_800DFDE2)
    sh $v0, %lo(D_800DFDE2)($at)
    j .L800B128C
     ori $v0, $zero, 0xE0
.L800B1250:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B135C
     addu $a2, $v1, $zero
.L800B1264:
    ori $v0, $zero, 0xE9
    lui $at, %hi(saucer_snowball_template)
    sh $v0, %lo(saucer_snowball_template)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(D_800DFDE0)
    sh $v0, %lo(D_800DFDE0)($at)
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_800DFDE2)
    sh $v0, %lo(D_800DFDE2)($at)
    ori $v0, $zero, 0xA0
.L800B128C:
    lui $at, %hi(D_800DFDE4)
    sh $v0, %lo(D_800DFDE4)($at)
    ori $t3, $zero, 0x1
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFDEC)
    sh $v0, %lo(D_800DFDEC)($at)
    sll $v0, $t4, 16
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
    lui $at, %hi(D_800DFDF4)
    sw $v0, %lo(D_800DFDF4)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFDF8)
    sw $v0, %lo(D_800DFDF8)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFDFC)
    sw $v0, %lo(D_800DFDFC)($at)
.L800B1324:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B1250
     addiu $v0, $a0, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B1324
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B135C:
    beq $a2, $zero, .L800B13D8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_snowball_template)
    addiu $a3, $a3, %lo(saucer_snowball_template)
    addiu $t2, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B137C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B137C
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
.L800B13D8:
    addu $t2, $a2, $zero
    lh $v0, 0xE($t1)
    lw $v1, 0x2C($t2)
    bne $v0, $zero, .L800B13F0
     lui $v0, 0xFFF8
    lui $v0, 0xFFFC
.L800B13F0:
    addu $v1, $v1, $v0
    sw $v1, 0x2C($t2)
    lh $v0, 0xE($t1)
    nop
    beq $v0, $zero, .L800B1424
     lui $v0, 0xFFF8
    j .L800B142C
     addu $v0, $v1, $v0
.L800B1410:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B1494
     addu $a2, $a0, $zero
.L800B1424:
    lui $v0, 0xFFFC
    addu $v0, $v1, $v0
.L800B142C:
    ori $t5, $zero, 0x1
    ori $a1, $zero, 0x1F
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    lui $at, %hi(D_800DFE40)
    sw $v0, %lo(D_800DFE40)($at)
    lhu $v0, 0x0($t1)
    addiu $a2, $zero, -0x1
    lui $at, %hi(D_800DFE34)
    sh $v0, %lo(D_800DFE34)($at)
.L800B145C:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B1410
     addiu $v0, $v1, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B145C
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1494:
    beq $a2, $zero, .L800B1510
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_snowball_moogle_template)
    addiu $a3, $a3, %lo(saucer_snowball_moogle_template)
    addiu $t3, $a3, 0x40
    sb $t5, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B14B4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t3, .L800B14B4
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
.L800B1510:
    sw $a2, 0x3C($t2)
    lh $v0, 0xA($t1)
    nop
    sw $v0, 0x40($t2)
    lh $v0, 0xC($t1)
    nop
    sw $v0, 0x44($t2)
    lhu $v0, 0x8($t1)
    nop
    sh $v0, 0x86($t2)
.L800B1538:
    jr $ra
     nop

# @routine snobo2 800B1540 GetRunningMoogleModel
# WHAT IT DOES: Gives the model of a moogle's body while it runs, one of six.
# HOW: A table has the six models; the step is taken modulo 6.
# Entry: the step. Exit: the model.
.section .text.GetRunningMoogleModel, "ax", @progbits
.globl GetRunningMoogleModel
GetRunningMoogleModel:
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $at, %hi(saucer_running_moogle_models)
    addu $at, $at, $a0
    lh $v0, %lo(saucer_running_moogle_models)($at)
    jr $ra
     nop

# @routine snobo2 800B1580 RollSlopeSnowball
# WHAT IT DOES: Lets a snowball roll to and fro, with a moogle running on it.
# HOW: Its movement is a cosine along the way it looks. A hard hit throws both up, to the two sides of the rider's way,
#      and lets the balloons near them go. After a soft hit both stay for 61 frames, flicker and go.
# Entry: the actor, the fast RAM. Exit: the places of both, and their next routines after a hard hit.
.section .text.RollSlopeSnowball, "ax", @progbits
.globl RollSlopeSnowball
RollSlopeSnowball:
    addiu $sp, $sp, -0x38
    sw $s6, 0x28($sp)
    addu $s6, $a0, $zero
    sw $s5, 0x24($sp)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lh $v0, 0x84($s6)
    lw $s7, 0x3C($s6)
    beq $v0, $zero, .L800B161C
     addu $s5, $a1, $zero
    lhu $v0, 0x86($s6)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B1784
     sh $v1, 0x86($s6)
    lhu $v0, 0x8A($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($s6)
    lhu $v0, 0x8A($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($s7)
    lh $v0, 0x8A($s6)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B1784
     nop
    sb $zero, 0x0($s6)
    j .L800B18B4
     sb $zero, 0x0($s7)
.L800B161C:
    lbu $v0, 0x1($s6)
    nop
    beq $v0, $zero, .L800B1784
     nop
    lhu $v0, 0x2($s6)
    lui $at, %hi(saucer_hit_piece)
    sh $v0, %lo(saucer_hit_piece)($at)
    lbu $v0, 0x1($s6)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B177C
     addiu $s1, $s5, 0x44
    addu $a0, $s1, $zero
    addiu $s2, $s5, 0x3A4
    addu $a1, $s2, $zero
    addiu $s3, $s5, 0x58
    addu $a2, $s3, $zero
    lw $v0, 0x7C($s6)
    lui $s4, 0xFFFD
    sh $zero, 0x14($s6)
    sra $v0, $v0, 12
    sh $v0, 0x3A4($s5)
    lw $v0, 0x80($s6)
    ori $s4, $s4, 0x8000
    sra $v0, $v0, 12
    sh $v0, 0x3A8($s5)
    lui $v0, %hi(D_8004BEE8)
    lhu $v0, %lo(D_8004BEE8)($v0)
    lui $v1, %hi(D_8004BEEA)
    lhu $v1, %lo(D_8004BEEA)($v1)
    ori $s0, $zero, 0x1000
    sh $zero, 0x46($s5)
    sh $zero, 0x4A($s5)
    sh $s0, 0x4C($s5)
    sh $zero, 0x4E($s5)
    sh $zero, 0x52($s5)
    sh $v0, 0x48($s5)
    subu $v0, $zero, $v0
    sh $v0, 0x50($s5)
    sh $v1, 0x44($s5)
    jal ApplyMatrix
     sh $v1, 0x54($s5)
    addu $a0, $s1, $zero
    lw $v0, 0x58($s5)
    addu $a1, $s2, $zero
    sw $s4, 0x70($s6)
    sll $v0, $v0, 12
    sw $v0, 0x6C($s6)
    lw $v0, 0x60($s5)
    lui $s1, %hi(ThrowSlopeSnowball)
    addiu $s1, $s1, %lo(ThrowSlopeSnowball)
    sw $s1, 0x38($s6)
    sll $v0, $v0, 12
    sw $v0, 0x74($s6)
    lui $v0, %hi(D_8004F6E8)
    lhu $v0, %lo(D_8004F6E8)($v0)
    lui $v1, %hi(D_8004F6EA)
    lhu $v1, %lo(D_8004F6EA)($v1)
    addu $a2, $s3, $zero
    sh $zero, 0x46($s5)
    sh $zero, 0x4A($s5)
    sh $s0, 0x4C($s5)
    sh $zero, 0x4E($s5)
    sh $zero, 0x52($s5)
    sh $v0, 0x48($s5)
    subu $v0, $zero, $v0
    sh $v0, 0x50($s5)
    sh $v1, 0x44($s5)
    jal ApplyMatrix
     sh $v1, 0x54($s5)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x135
    lw $v0, 0x58($s5)
    addu $a2, $zero, $zero
    sw $s4, 0x70($s7)
    sll $v0, $v0, 12
    sw $v0, 0x6C($s7)
    lw $v1, 0x60($s5)
    ori $v0, $zero, 0xCA
    sh $v0, 0x4($s7)
    ori $v0, $zero, 0xD0
    sw $s1, 0x38($s7)
    sh $v0, 0x6($s7)
    sll $v1, $v1, 12
    jal PlaySnowboardSound
     sw $v1, 0x74($s7)
    j .L800B1788
     sh $zero, 0x3A4($s5)
.L800B177C:
    ori $v0, $zero, 0x1
    sh $v0, 0x84($s6)
.L800B1784:
    sh $zero, 0x3A4($s5)
.L800B1788:
    sh $zero, 0x3A6($s5)
    lhu $v0, 0x86($s6)
    lw $s0, 0x40($s6)
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    sllv $a0, $a0, $s0
    addiu $v0, $v0, 0x1
    jal rcos
     sh $v0, 0x86($s6)
    sh $v0, 0x3A8($s5)
    lh $a0, 0x86($s6)
    jal rsin
     sllv $a0, $a0, $s0
    addiu $a0, $s5, 0x44
    addiu $a1, $s5, 0x3A4
    sh $v0, 0x22($s6)
    lui $v0, %hi(sin_cos_rows)
    addiu $v0, $v0, %lo(sin_cos_rows)
    lhu $v1, 0x20($s6)
    addu $a2, $a1, $zero
    sh $zero, 0x24($s6)
    addiu $v1, $v1, 0x400
    andi $v1, $v1, 0xFFF
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $a3, 0x0($v1)
    lhu $v1, 0x2($v1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x46($s5)
    sh $zero, 0x4A($s5)
    sh $v0, 0x4C($s5)
    sh $zero, 0x4E($s5)
    sh $zero, 0x52($s5)
    sh $a3, 0x48($s5)
    subu $a3, $zero, $a3
    sh $v1, 0x44($s5)
    sh $a3, 0x50($s5)
    jal ApplyMatrixSV
     sh $v1, 0x54($s5)
    lui $a2, 0x2AAA
    lw $s0, 0x44($s6)
    lh $v0, 0x3A4($s5)
    lw $v1, 0x28($s6)
    sllv $v0, $v0, $s0
    addu $v0, $v0, $v1
    sw $v0, 0x28($s6)
    sw $v0, 0x28($s7)
    lh $v1, 0x3A8($s5)
    lw $v0, 0x30($s6)
    sllv $v1, $v1, $s0
    addu $v1, $v1, $v0
    sw $v1, 0x30($s6)
    lhu $a0, 0x86($s7)
    ori $a2, $a2, 0xAAAB
    sll $v0, $a0, 16
    sra $v0, $v0, 18
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $a2
    sw $v1, 0x30($s7)
    addiu $a0, $a0, 0x1
    sra $v0, $v0, 31
    sh $a0, 0x86($s7)
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lui $at, %hi(saucer_running_moogle_models)
    addu $at, $at, $a1
    lhu $v0, %lo(saucer_running_moogle_models)($at)
    nop
    sh $v0, 0x6($s7)
.L800B18B4:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800B18E4 ThrowSlopeSnowball
# WHAT IT DOES: Lets the snowball or its moogle fly off, turning over. After 61 frames it flickers for 31 and goes.
# HOW: It keeps the movement it got and falls faster by a pixel a frame, with one turn over in 32 frames. Its piece
#      is set to the rider's in each frame, so it is not taken out when he has passed it.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowSlopeSnowball, "ax", @progbits
.globl ThrowSlopeSnowball
ThrowSlopeSnowball:
    addu $a1, $a0, $zero
    lhu $v0, 0x84($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B1930
     sh $v1, 0x84($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B1930
     sh $v1, 0x8A($a1)
    j .L800B1984
     sb $zero, 0x0($a1)
.L800B1930:
    lw $v0, 0x28($a1)
    lw $v1, 0x6C($a1)
    lui $a0, %hi(saucer_piece_in_course)
    lhu $a0, %lo(saucer_piece_in_course)($a0)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a1)
    lw $v0, 0x70($a1)
    lw $v1, 0x2C($a1)
    sh $zero, 0x24($a1)
    sh $a0, 0x2($a1)
    lw $a0, 0x74($a1)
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
.L800B1984:
    jr $ra
     nop
