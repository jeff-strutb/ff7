# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B3B14 ClearSlopePieces
# WHAT IT DOES: Forgets which pieces of the course were drawn, for a new race.
# HOW: Clears a byte for each piece, a word at a time.
# Entry: nothing. Exit: saucer_pieces_reached and saucer_hit_piece are cleared.
.section .text.ClearSlopePieces, "ax", @progbits
.globl ClearSlopePieces
ClearSlopePieces:
    lui $v1, %hi(saucer_pieces_reached)
    addiu $v1, $v1, %lo(saucer_pieces_reached)
    ori $v0, $zero, 0x9F
    addiu $a0, $zero, -0x1
.L800B3B24:
    sw $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bne $v0, $a0, .L800B3B24
     addiu $v1, $v1, 0x4
    lui $at, %hi(saucer_hit_piece)
    sh $zero, %lo(saucer_hit_piece)($at)
    jr $ra
     nop

# @routine snobo2 800B3BB4 ClearSlopeActors
# WHAT IT DOES: Takes all actors off the slope, for a new race.
# HOW: Marks each of them as free; the rest of their records stays. The search for a free one begins at the first
#      again.
# Entry: nothing. Exit: the 32 actors are free.
.section .text.ClearSlopeActors, "ax", @progbits
.globl ClearSlopeActors
ClearSlopeActors:
    lui $v1, %hi(saucer_actors)
    addiu $v1, $v1, %lo(saucer_actors)
    ori $v0, $zero, 0x1F
    addiu $a0, $zero, -0x1
.L800B3BC4:
    sb $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bne $v0, $a0, .L800B3BC4
     addiu $v1, $v1, 0x8C
    lui $at, %hi(saucer_actor_slot)
    sh $zero, %lo(saucer_actor_slot)($at)
    lui $at, %hi(cleared_with_saucer_actors)
    sh $zero, %lo(cleared_with_saucer_actors)($at)
    jr $ra
     nop

# @routine snobo2 800B3BEC MoveSlopeActors
# WHAT IT DOES: Moves the actors on the slope, lists them to be drawn, and finds out whether the rider hits one.
# HOW: An actor behind the rider's piece is taken out, unless it is to stay. Its routine runs while the race goes on. The
#      matrix of its turns is kept until its routine asks for a new one. With an odd number of fade frames it is neither
#      drawn nor hit. Only what stands on the rider's own piece can be hit, or what stays, by a circle and a height. A
#      rider in step 10, 12 or 14 has eight frames before he is hit again. He is put back to where he was. How fast he
#      was and whether he came from above choose the step he gets. 128 stands for step 8 or, when he was slow or in steps
#      11 to 15, step 12. 129 is step 12 with a quarter of his movement. Step 8 becomes 9 on the other half of the slope
#      and takes half of his movement. Without a step he just stops.
# Entry: the values of the slope's drawing. Exit: saucer_slope_things is longer, and the rider may have a new step.
.section .text.MoveSlopeActors, "ax", @progbits
.globl MoveSlopeActors
MoveSlopeActors:
    addiu $sp, $sp, -0x40
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $fp, 0x38($sp)
    addiu $fp, $s2, 0x29C
    sw $s7, 0x34($sp)
    addu $s7, $zero, $zero
    sw $s4, 0x28($sp)
    lui $s4, %hi(saucer_actors)
    addiu $s4, $s4, %lo(saucer_actors)
    lui $v0, %hi(saucer_piece_in_course)
    lhu $v0, %lo(saucer_piece_in_course)($v0)
    lui $v1, %hi(saucer_is_race_moving)
    lbu $v1, %lo(saucer_is_race_moving)($v1)
    addiu $a3, $s2, 0x84
    sw $ra, 0x3C($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sw $a3, 0x10($sp)
    sb $v1, 0x2($s2)
    lui $v1, %hi(kept_rider_place)
    addiu $v1, $v1, %lo(kept_rider_place)
    sh $v0, 0x24($s2)
    lw $v0, 0x0($v1)
    addiu $s6, $s2, 0x44
    sra $v0, $v0, 12
    sw $v0, 0x29C($s2)
    lui $v0, %hi(D_800DDE8C)
    lw $v0, %lo(D_800DDE8C)($v0)
    addiu $s1, $s4, 0x80
    sra $v0, $v0, 12
    sw $v0, 0x2A0($s2)
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    addiu $s5, $v1, -0x10
    sra $v0, $v0, 12
    sw $v0, 0x2A4($s2)
.L800B3C8C:
    lbu $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800B4380
     nop
    lbu $v0, 0x0($s4)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B3CDC
     nop
    lh $v0, -0x7E($s1)
    lh $v1, 0x24($s2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B3CDC
     nop
    sb $zero, 0x0($s4)
    lui $at, %hi(saucer_actor_slot)
    sh $s7, %lo(saucer_actor_slot)($at)
    j .L800B4384
     addiu $s7, $s7, 0x1
.L800B3CDC:
    lbu $v0, 0x2($s2)
    nop
    beq $v0, $zero, .L800B3D14
     nop
    lw $v0, -0x48($s1)
    nop
    beq $v0, $zero, .L800B3D14
     addu $a0, $s4, $zero
    jalr $v0
     addu $a1, $s2, $zero
    lbu $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800B4380
     nop
.L800B3D14:
    lhu $v0, 0xA($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800B4380
     nop
    lh $v0, -0x5C($s1)
    nop
    bne $v0, $zero, .L800B3DBC
     addiu $a0, $s4, 0x1E
    jal RotMatrix
     addu $a1, $s6, $zero
    lh $v1, -0x78($s1)
    nop
    beq $v1, $zero, .L800B3D70
     addu $a0, $s6, $zero
    ori $a2, $zero, 0x8
    addiu $a1, $zero, -0x1
.L800B3D58:
    lh $v0, 0x0($a0)
    addiu $a2, $a2, -0x1
    sllv $v0, $v0, $v1
    sh $v0, 0x0($a0)
    bne $a2, $a1, .L800B3D58
     addiu $a0, $a0, 0x2
.L800B3D70:
    lw $v0, 0x44($s2)
    lw $v1, 0x48($s2)
    lw $a0, 0x4C($s2)
    lw $a1, 0x50($s2)
    sw $v0, -0x34($s1)
    sw $v1, -0x30($s1)
    sw $a0, -0x2C($s1)
    sw $a1, -0x28($s1)
    lw $v0, 0x54($s2)
    lw $v1, 0x58($s2)
    lw $a0, 0x5C($s2)
    lw $a1, 0x60($s2)
    sw $v0, -0x24($s1)
    sw $v1, -0x20($s1)
    sw $a0, -0x1C($s1)
    sw $a1, -0x18($s1)
    ori $v0, $zero, 0x1
    j .L800B3DFC
     sh $v0, -0x5C($s1)
.L800B3DBC:
    lw $v0, -0x34($s1)
    lw $v1, -0x30($s1)
    lw $a0, -0x2C($s1)
    lw $a1, -0x28($s1)
    sw $v0, 0x44($s2)
    sw $v1, 0x48($s2)
    sw $a0, 0x4C($s2)
    sw $a1, 0x50($s2)
    lw $v0, -0x24($s1)
    lw $v1, -0x20($s1)
    lw $a0, -0x1C($s1)
    lw $a1, -0x18($s1)
    sw $v0, 0x54($s2)
    sw $v1, 0x58($s2)
    sw $a0, 0x5C($s2)
    sw $a1, 0x60($s2)
.L800B3DFC:
    lw $v0, -0x58($s1)
    lw $v1, 0x18($s2)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x58($s2)
    lw $v0, -0x54($s1)
    lw $v1, 0x1C($s2)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x5C($s2)
    lw $v0, -0x50($s1)
    lw $v1, 0x20($s2)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x60($s2)
    lw $a3, 0x10($sp)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s6, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s6, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x46
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x48
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s2, 0x58
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lh $v0, -0x7C($s1)
    nop
    beq $v0, $zero, .L800B40BC
     nop
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    lui $a3, %hi(saucer_slope_things)
    addiu $a3, $a3, %lo(saucer_slope_things)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v1, 0x44($s2)
    lw $a0, 0x48($s2)
    lw $a1, 0x4C($s2)
    lw $a2, 0x50($s2)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, 0x54($s2)
    lw $a0, 0x58($s2)
    lw $a1, 0x5C($s2)
    lw $a2, 0x60($s2)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    sh $zero, 0x20($v0)
    lhu $v1, -0x7C($s1)
    nop
    sh $v1, 0x22($v0)
    lw $v1, -0x74($s1)
    nop
    sw $v1, 0x24($v0)
    lw $v1, -0x70($s1)
    nop
    sw $v1, 0x28($v0)
    lh $v0, -0x7A($s1)
    nop
    beq $v0, $zero, .L800B40BC
     nop
    lui $a0, %hi(saucer_slope_thing_count)
    lhu $a0, %lo(saucer_slope_thing_count)($a0)
    nop
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    ori $v1, $zero, 0x2
    sh $v1, 0x20($v0)
    lhu $v1, -0x7A($s1)
    nop
    sh $v1, 0x22($v0)
    lw $v1, -0x74($s1)
    nop
    sw $v1, 0x24($v0)
    lw $v1, -0x70($s1)
    addiu $a0, $a0, 0x1
    lui $at, %hi(saucer_slope_thing_count)
    sh $a0, %lo(saucer_slope_thing_count)($at)
    sw $v1, 0x28($v0)
.L800B40BC:
    lh $v0, -0x6C($s1)
    nop
    beq $v0, $zero, .L800B4380
     nop
    lbu $v0, 0x0($s4)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B40F4
     nop
    lh $v1, -0x7E($s1)
    lh $v0, 0x24($s2)
    nop
    bne $v1, $v0, .L800B4380
     nop
.L800B40F4:
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    ori $v0, $zero, 0xC
    beq $v1, $v0, .L800B412C
     slti $v0, $v1, 0xD
    beq $v0, $zero, .L800B4120
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L800B412C
     nop
    j .L800B4144
     nop
.L800B4120:
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L800B4144
     nop
.L800B412C:
    lui $v0, %hi(D_800DDE72)
    lh $v0, %lo(D_800DDE72)($v0)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800B4380
     nop
.L800B4144:
    lw $v0, -0x54($s1)
    nop
    sra $v1, $v0, 12
    lh $v0, -0x6A($s1)
    lw $a0, 0x4($fp)
    subu $a2, $v1, $v0
    slt $v0, $a0, $a2
    bne $v0, $zero, .L800B4380
     addiu $a2, $v1, 0x100
    slt $v0, $a2, $a0
    bne $v0, $zero, .L800B4380
     nop
    lh $v0, -0x68($s1)
    lh $s0, -0x6C($s1)
    subu $a2, $v1, $v0
    slt $s3, $a0, $a2
    lw $v0, -0x58($s1)
    lw $v1, 0x0($fp)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    bgez $v1, .L800B41A0
     addu $a2, $v1, $zero
    subu $a2, $zero, $a2
.L800B41A0:
    slt $v0, $s0, $a2
    bne $v0, $zero, .L800B4380
     nop
    lw $v0, -0x50($s1)
    lw $v1, 0x8($fp)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    bgez $v1, .L800B41C8
     nop
    subu $v1, $zero, $v1
.L800B41C8:
    slt $v0, $s0, $v1
    bne $v0, $zero, .L800B4380
     mult $a2, $a2
    mflo $a0
    nop
    nop
    mult $v1, $v1
    mflo $v0
    jal SquareRoot0
     addu $a0, $a0, $v0
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B4380
     nop
    lbu $v0, -0x7F($s1)
    lbu $v1, -0x66($s1)
    ori $v0, $v0, 0x1
    sb $v0, -0x7F($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800B4380
     nop
    jal RestoreRiderPlace
     nop
    lh $v0, 0x0($s5)
    nop
    slti $v0, $v0, 0x101
    bne $v0, $zero, .L800B4260
     addu $v0, $s4, $s3
    lbu $v0, -0x7F($s1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, -0x7F($s1)
    lw $v0, 0x20($s5)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0x28($s5)
    addiu $s3, $s3, 0x2
    sw $v0, 0x0($s1)
    addu $v0, $s4, $s3
.L800B4260:
    lbu $v0, 0x1A($v0)
    nop
    beq $v0, $zero, .L800B4378
     addu $a2, $v0, $zero
    ori $v0, $zero, 0x80
    bne $a2, $v0, .L800B42B8
     ori $v0, $zero, 0x81
    lbu $v0, -0x8($s5)
    nop
    addiu $v0, $v0, -0xB
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800B429C
     nop
    j .L800B42DC
     ori $a2, $zero, 0xC
.L800B429C:
    lh $v0, 0x0($s5)
    nop
    slti $v0, $v0, 0x281
    bne $v0, $zero, .L800B42DC
     ori $a2, $zero, 0xC
    j .L800B42DC
     ori $a2, $zero, 0x8
.L800B42B8:
    bne $a2, $v0, .L800B42E0
     ori $v0, $zero, 0x8
    ori $a2, $zero, 0xC
    lw $v0, 0x20($s5)
    lw $v1, 0x28($s5)
    sra $v0, $v0, 2
    sra $v1, $v1, 2
    sw $v0, 0x20($s5)
    sw $v1, 0x28($s5)
.L800B42DC:
    ori $v0, $zero, 0x8
.L800B42E0:
    bne $a2, $v0, .L800B4368
     lui $v1, 0x2AAA
    lui $v0, %hi(saucer_face_number)
    lhu $v0, %lo(saucer_face_number)($v0)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x6
    bne $a0, $zero, .L800B4338
     nop
    ori $a2, $zero, 0x9
.L800B4338:
    lui $a1, %hi(D_800DDE98)
    addiu $a1, $a1, %lo(D_800DDE98)
    lw $v0, 0x0($a1)
    lui $v1, %hi(D_800DDEA0)
    lw $v1, %lo(D_800DDEA0)($v1)
    sra $a0, $v0, 1
    subu $v0, $v0, $a0
    sw $v0, 0x0($a1)
    sra $v0, $v1, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_800DDEA0)
    sw $v1, %lo(D_800DDEA0)($at)
.L800B4368:
    lui $at, %hi(D_800DDE70)
    sh $a2, %lo(D_800DDE70)($at)
    j .L800B4384
     addiu $s7, $s7, 0x1
.L800B4378:
    sw $zero, 0x28($s5)
    sw $zero, 0x20($s5)
.L800B4380:
    addiu $s7, $s7, 0x1
.L800B4384:
    addiu $s1, $s1, 0x8C
    slti $v0, $s7, 0x20
    bne $v0, $zero, .L800B3C8C
     addiu $s4, $s4, 0x8C
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
