# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B392C ResetWorldEffects
# WHAT IT DOES: Sets the pictures on the world map up: there is none.
# HOW: Chains all 32 records to the list of free ones and turns both timers off.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldEffects, "ax", @progbits
.globl ResetWorldEffects
ResetWorldEffects:
    lui $v1, %hi(D_8010D930)
    addiu $v1, $v1, %lo(D_8010D930)
    ori $v0, $zero, 0xD98
.L800B3938:
    lui $at, %hi(world_effects)
    addiu $at, $at, %lo(world_effects)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $v0, -0x74
    bgez $v0, .L800B3938
     addiu $v1, $v1, -0x74
    ori $v1, $zero, 0x4
    lui $v0, %hi(world_effects)
    addiu $v0, $v0, %lo(world_effects)
    lui $at, %hi(D_8010D930)
    sw $zero, %lo(D_8010D930)($at)
    lui $at, %hi(world_effects_free)
    sw $v0, %lo(world_effects_free)($at)
    lui $at, %hi(world_effects_ended_last)
    sw $zero, %lo(world_effects_ended_last)($at)
    lui $at, %hi(world_effects_ended)
    sw $zero, %lo(world_effects_ended)($at)
    lui $at, %hi(world_effects_active)
    sw $zero, %lo(world_effects_active)($at)
    lui $at, %hi(world_effects_time)
    sw $zero, %lo(world_effects_time)($at)
.L800B3990:
    lui $at, %hi(D_8010D9BA)
    addiu $at, $at, %lo(D_8010D9BA)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $v1, $v1, -0x4
    bgez $v1, .L800B3990
     nop
    jr $ra
     nop

# @routine world 800B39B4 AddWorldEffect
# WHAT IT DOES: Puts a picture on the map.
# HOW: Takes a free record, or does nothing without one. The callers leave a place, a step, an offset and a turn in the
#      fast RAM. The offset and the step are turned by the two angles. Pictures that come up slowly start dark.
# Entry: the angle for the offset, the angle for the step, the kind of picture, how fast it falls. Exit: nothing.
.section .text.AddWorldEffect, "ax", @progbits
.globl AddWorldEffect
AddWorldEffect:
    addiu $sp, $sp, -0x68
    sw $s2, 0x50($sp)
    lui $s2, %hi(world_effects_free)
    lw $s2, %lo(world_effects_free)($s2)
    sw $s5, 0x5C($sp)
    addu $s5, $a2, $zero
    sw $s3, 0x54($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x4C($sp)
    addu $s1, $a1, $zero
    sw $s4, 0x58($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x60($sp)
    beq $s2, $zero, .L800B3C18
     sw $s0, 0x48($sp)
    lw $v0, 0x0($s2)
    lui $v1, %hi(world_effects_active)
    lw $v1, %lo(world_effects_active)($v1)
    addiu $a0, $sp, 0x10
    lui $at, %hi(world_effects_active)
    sw $s2, %lo(world_effects_active)($at)
    lui $at, %hi(world_effects_free)
    sw $v0, %lo(world_effects_free)($at)
    sw $v1, 0x0($s2)
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetTransMatrix
     sw $zero, 0x24($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    jal RotMatrix
     sh $s1, 0x32($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    lui $t0, 0x1F80
    ori $t0, $t0, 0x10
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $s1, $sp, 0x38
    addu $t4, $s1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x38($sp)
    addu $a0, $s0, $zero
    sh $v0, 0x14($s2)
    lhu $v0, 0x3C($sp)
    addiu $a1, $sp, 0x10
    sh $v0, 0x16($s2)
    lhu $v0, 0x40($sp)
    lui $s0, %hi(D_1F800000)
    sh $v0, 0x18($s2)
    lw $v0, %lo(D_1F800000)($s0)
    lw $v1, %lo(D_1F800004)($s0)
    lw $a2, %lo(D_1F800008)($s0)
    lw $a3, %lo(D_1F80000C)($s0)
    sw $v0, 0x4($s2)
    sw $v1, 0x8($s2)
    sw $a2, 0xC($s2)
    sw $a3, 0x10($s2)
    jal RotMatrix
     sh $s3, 0x32($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    lui $t0, 0x1F80
    ori $t0, $t0, 0x18
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, %lo(D_1F800000)($s0)
    lw $v1, 0x38($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    lui $v0, %hi(D_1F800004)
    lw $v0, %lo(D_1F800004)($v0)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x8($s2)
    lui $v1, %hi(D_1F800008)
    lw $v1, %lo(D_1F800008)($v1)
    lui $v0, %hi(D_1F800020)
    lhu $v0, %lo(D_1F800020)($v0)
    lw $a0, 0x40($sp)
    sb $s4, 0x1F($s2)
    xori $v0, $v0, 0x800
    addu $v1, $v1, $a0
    sh $v0, 0x1A($s2)
    sll $v0, $s5, 16
    sra $v0, $v0, 14
    sw $v1, 0xC($s2)
    lui $at, %hi(world_effect_kinds)
    addiu $at, $at, %lo(world_effect_kinds)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $s3, $zero, $zero
    sb $v1, 0x1C($s2)
    lui $at, %hi(D_800C6925)
    addiu $at, $at, %lo(D_800C6925)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lbu $v1, 0x1C($s2)
    addu $s0, $s2, $zero
    sb $v0, 0x1E($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(world_effect_frames)
    addiu $at, $at, %lo(world_effect_frames)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $s1, $zero, 0x24
    sw $zero, 0x10($s2)
    andi $v0, $v0, 0x7F
    sb $v0, 0x1D($s2)
.L800B3BBC:
    jal SetPolyFT4
     addu $a0, $s2, $s1
    lbu $v1, 0x1C($s2)
    addiu $s1, $s1, 0x28
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800C6A11)
    addiu $at, $at, %lo(D_800C6A11)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s3, $s3, 0x1
    andi $v0, $v0, 0x1C
    xori $v0, $v0, 0x8
    sltu $v0, $zero, $v0
    sll $v0, $v0, 7
    sh $v0, 0x20($s2)
    sb $v0, 0x2A($s0)
    sb $v0, 0x29($s0)
    sb $v0, 0x28($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L800B3BBC
     addiu $s0, $s0, 0x28
.L800B3C18:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine world 800B3C40 DrawWorldEffectPicture
# WHAT IT DOES: Draws one picture on the map.
# HOW: Turns the four corners with the rotation the caller has set, then brings them to the screen from the picture's
#      place. It is laid at the depth of its nearest corner, and is mixed half through.
# Entry: the polygon, the picture's frame, the place from the middle of the view, whether it lies flat. Exit: nothing.
.section .text.DrawWorldEffectPicture, "ax", @progbits
.globl DrawWorldEffectPicture
DrawWorldEffectPicture:
    addiu $sp, $sp, -0xA0
    sw $s2, 0x90($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x94($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x98($sp)
    addu $s4, $a2, $zero
    sw $s0, 0x88($sp)
    addu $s0, $a3, $zero
    sw $s1, 0x8C($sp)
    addiu $s1, $sp, 0x58
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x38
    sw $ra, 0x9C($sp)
    sw $zero, 0x40($sp)
    sw $zero, 0x3C($sp)
    jal TransMatrix
     sw $zero, 0x38($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $s1, $s0, $zero
    lbu $v0, 0x2($s3)
    sll $s0, $s0, 16
    subu $v0, $zero, $v0
    sll $v0, $v0, 3
    beq $s0, $zero, .L800B3CC8
     sh $v0, 0x10($sp)
    sh $zero, 0x12($sp)
    lbu $v0, 0x3($s3)
    nop
    subu $v0, $zero, $v0
    sll $v0, $v0, 3
    j .L800B3CDC
     sh $v0, 0x14($sp)
.L800B3CC8:
    lbu $v0, 0x3($s3)
    sh $zero, 0x14($sp)
    subu $v0, $zero, $v0
    sll $v0, $v0, 3
    sh $v0, 0x12($sp)
.L800B3CDC:
    addiu $a2, $sp, 0x10
    addu $t4, $a2, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $a1, $sp, 0x48
    addu $t4, $a1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x48($sp)
    lhu $v1, 0x4C($sp)
    lhu $a0, 0x50($sp)
    sh $v0, 0x18($sp)
    sh $v1, 0x1A($sp)
    sh $a0, 0x1C($sp)
    lbu $v0, 0x2($s3)
    lhu $v1, 0x10($sp)
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    addu $t4, $a2, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x48($sp)
    lhu $v1, 0x4C($sp)
    lhu $a0, 0x50($sp)
    sh $v0, 0x20($sp)
    sll $v0, $s1, 16
    sh $v1, 0x22($sp)
    beq $v0, $zero, .L800B3D98
     sh $a0, 0x24($sp)
    lbu $v0, 0x3($s3)
    lhu $v1, 0x14($sp)
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    j .L800B3DB0
     sh $v1, 0x14($sp)
.L800B3D98:
    lbu $v0, 0x3($s3)
    lhu $v1, 0x12($sp)
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    addiu $a2, $sp, 0x10
.L800B3DB0:
    addu $t4, $a2, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $a1, $sp, 0x48
    addu $t4, $a1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x48($sp)
    lhu $v1, 0x4C($sp)
    lhu $a0, 0x50($sp)
    sh $v0, 0x30($sp)
    sh $v1, 0x32($sp)
    sh $a0, 0x34($sp)
    lbu $v0, 0x2($s3)
    lhu $v1, 0x10($sp)
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    addu $t4, $a2, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x48($sp)
    lhu $v1, 0x4C($sp)
    lhu $a0, 0x50($sp)
    sh $v0, 0x28($sp)
    sh $v1, 0x2A($sp)
    sh $a0, 0x2C($sp)
    lbu $v0, 0x4($s3)
    nop
    sb $v0, 0x1C($s2)
    sb $v0, 0xC($s2)
    lbu $v0, 0x6($s3)
    nop
    sb $v0, 0x24($s2)
    sb $v0, 0x14($s2)
    lbu $v0, 0x5($s3)
    nop
    sb $v0, 0x15($s2)
    sb $v0, 0xD($s2)
    lbu $v0, 0x7($s3)
    nop
    sb $v0, 0x25($s2)
    sb $v0, 0x1D($s2)
    lhu $v0, 0x8($s3)
    jal GetGraphType
     sh $v0, 0xE($s2)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B3EB4
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B3ECC
     nop
.L800B3EB4:
    lbu $v0, 0x1($s3)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 7
    j .L800B3EE0
     ori $v1, $v0, 0x2A
.L800B3ECC:
    lbu $v0, 0x1($s3)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 5
    ori $v1, $v0, 0x1A
.L800B3EE0:
    lbu $v0, 0x7($s2)
    sh $v1, 0x16($s2)
    ori $v0, $v0, 0x2
    jal SetWorldViewMatrix
     sb $v0, 0x7($s2)
    addu $t4, $s4, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $a1, $sp, 0x48
    addu $t4, $a1, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addiu $s0, $sp, 0x58
    jal TransMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    addiu $v0, $sp, 0x20
    addu $t5, $v0, $zero
    addiu $v0, $sp, 0x28
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s2, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s2, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s2, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $v0, $sp, 0x78
    addu $t4, $v0, $zero
    addiu $a1, $sp, 0x7C
    addu $t5, $a1, $zero
    addiu $v0, $sp, 0x80
    addu $t6, $v0, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x0($t5)
    swc2 $19, 0x0($t6)
    lw $v1, 0x78($sp)
    lw $a0, 0x7C($sp)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800B3FD4
     nop
    addu $v1, $a0, $zero
.L800B3FD4:
    lw $a0, 0x80($sp)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800B3FEC
     addiu $v0, $sp, 0x30
    addu $v1, $a0, $zero
.L800B3FEC:
    sw $v1, 0x78($sp)
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s2, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    addu $t4, $a1, $zero
    swc2 $19, 0x0($t4)
    lw $a0, 0x78($sp)
    lw $v1, 0x7C($sp)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800B403C
     sra $a0, $a0, 4
    addu $a0, $v1, $zero
    sra $a0, $a0, 4
.L800B403C:
    sltiu $v0, $a0, 0x1000
    beq $v0, $zero, .L800B4090
     sw $a0, 0x78($sp)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sll $a0, $a0, 2
    lui $a2, 0xFF00
    lui $v0, %hi(world_ordering_table)
    lw $v0, %lo(world_ordering_table)($v0)
    lw $v1, 0x0($s2)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v0, 0x0($a0)
    and $a1, $s2, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
.L800B4090:
    lw $ra, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine world 800B40B4 DrawWorldEffects
# WHAT IT DOES: Draws all pictures on the map that are not farther than 30000 from the middle of the view.
# HOW: Each sinks with the round map. One that lies flat is turned its own way; the others get the turn and the tilt of
#      the view, so that they look at the viewer.
# Entry: nothing. Exit: nothing.
.section .text.DrawWorldEffects, "ax", @progbits
.globl DrawWorldEffects
DrawWorldEffects:
    addiu $sp, $sp, -0xA8
    sw $ra, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    jal GetWorldViewAngle
     sh $zero, 0x28($sp)
    addiu $s0, $sp, 0x28
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x70
    subu $v0, $zero, $v0
    sh $v0, 0x2A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x2C($sp)
    jal GetWorldViewPitch
     nop
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x50
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x28($sp)
    jal GetWorldViewCentre
     addiu $a0, $sp, 0x10
    lui $s1, %hi(world_effects_active)
    lw $s1, %lo(world_effects_active)($s1)
    nop
    beq $s1, $zero, .L800B4220
     ori $s4, $zero, 0xEA5E
    addiu $s3, $sp, 0x30
.L800B4130:
    lw $v1, 0x4($s1)
    lw $v0, 0x10($sp)
    lw $a1, 0x8($s1)
    lw $a0, 0xC($s1)
    subu $a2, $v1, $v0
    lui $v1, %hi(worldViewHeight)
    lw $v1, %lo(worldViewHeight)($v1)
    lw $v0, 0x18($sp)
    nop
    subu $s0, $a0, $v0
    addiu $v0, $a2, 0x752F
    sltu $v0, $s4, $v0
    bne $v0, $zero, .L800B4210
     subu $s2, $a1, $v1
    addiu $v0, $s0, 0x752F
    sltu $v0, $s4, $v0
    bne $v0, $zero, .L800B4210
     addu $a0, $a2, $zero
    addu $a1, $s0, $zero
    jal GetHorizonDrop
     sh $a0, 0x20($sp)
    subu $v0, $s2, $v0
    sh $v0, 0x22($sp)
    sh $s0, 0x24($sp)
    lbu $v0, 0x1E($s1)
    nop
    beq $v0, $zero, .L800B41C0
     addiu $a0, $sp, 0x28
    sh $zero, 0x2C($sp)
    sh $zero, 0x28($sp)
    lhu $v0, 0x1A($s1)
    addu $a1, $s3, $zero
    jal RotMatrix
     sh $v0, 0x2A($sp)
    j .L800B41C4
     addu $a0, $s3, $zero
.L800B41C0:
    addiu $a0, $sp, 0x50
.L800B41C4:
    jal SetRotMatrix
     nop
    jal GetWorldBufferIndex
     nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x24
    addu $a0, $s1, $a0
    addiu $a2, $sp, 0x20
    lbu $v0, 0x1C($s1)
    lbu $a3, 0x1E($s1)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(world_effect_frames)
    addiu $v0, $v0, %lo(world_effect_frames)
    jal DrawWorldEffectPicture
     addu $a1, $a1, $v0
.L800B4210:
    lw $s1, 0x0($s1)
    nop
    bne $s1, $zero, .L800B4130
     nop
.L800B4220:
    lw $ra, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine world 800B4244 MoveWorldEffects
# WHAT IT DOES: Moves all pictures on the map on by one frame.
# HOW: Each goes its step and falls. The look of its frame says how it changes: it fades by 1, by 8, by 12 while it
#      grows, or by 16; it comes up and then goes away; it falls for a moment and is thrown up again; or its size goes
#      to and fro. Size changes are written to the table of frames, so all pictures with that frame share them. After
#      the last frame a picture starts again, when its look is 6, or its record waits to be given back.
# Entry: nothing. Exit: world_effects_time counts the frames.
.section .text.MoveWorldEffects, "ax", @progbits
.globl MoveWorldEffects
MoveWorldEffects:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(world_effects_active)
    lw $s0, %lo(world_effects_active)($s0)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    beq $s0, $zero, .L800B45AC
     sw $ra, 0x18($sp)
.L800B4264:
    jal GetWorldBufferIndex
     nop
    lh $v1, 0x14($s0)
    lw $a1, 0x4($s0)
    lh $a0, 0x16($s0)
    lw $a2, 0x8($s0)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a2
    sw $a0, 0x8($s0)
    lh $a0, 0x18($s0)
    lw $a1, 0xC($s0)
    lbu $a2, 0x1F($s0)
    sw $v1, 0x4($s0)
    lhu $v1, 0x16($s0)
    addu $a0, $a0, $a1
    subu $v1, $v1, $a2
    sh $v1, 0x16($s0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addiu $v1, $v1, 0x24
    addu $a1, $s0, $v1
    sw $a0, 0xC($s0)
    lbu $a0, 0x1C($s0)
    lui $v1, %hi(world_effect_frames)
    addiu $v1, $v1, %lo(world_effect_frames)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x1($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B4300
     nop
    lhu $v0, 0x20($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L800B4414
     sh $v0, 0x20($s0)
.L800B4300:
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x1C
    addiu $v1, $v0, -0x4
    sltiu $v0, $v1, 0x15
    beq $v0, $zero, .L800B445C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0770)
    addiu $at, $at, %lo(D_800A0770)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B4338:
    lhu $v0, 0x20($s0)
    nop
    addiu $v0, $v0, -0xC
    sh $v0, 0x20($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800B4358
     nop
    sh $zero, 0x20($s0)
.L800B4358:
    lbu $v0, 0x20($s0)
    nop
    sb $v0, 0x6($a1)
    sb $v0, 0x5($a1)
    sb $v0, 0x4($a1)
    lbu $v0, 0x3($a0)
    j .L800B4454
     addiu $v0, $v0, 0x10
.L800B4378:
    lw $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800B43F0
     nop
    lhu $v0, 0x20($s0)
    nop
    addiu $v0, $v0, 0x8
    sh $v0, 0x20($s0)
    sb $v0, 0x6($a1)
    sb $v0, 0x5($a1)
    sb $v0, 0x4($a1)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800B445C
     ori $v0, $zero, 0x1
    j .L800B445C
     sw $v0, 0x10($s0)
.L800B43BC:
    lw $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800B445C
     ori $v0, $zero, 0x1
    sw $v0, 0x10($s0)
    ori $v0, $zero, 0xC8
    sh $v0, 0x16($s0)
    ori $v0, $zero, 0x1E
    j .L800B445C
     sb $v0, 0x1F($s0)
.L800B43E4:
    lhu $v0, 0x20($s0)
    j .L800B43FC
     addiu $v0, $v0, -0x10
.L800B43F0:
    lhu $v0, 0x20($s0)
    nop
    addiu $v0, $v0, -0x8
.L800B43FC:
    sh $v0, 0x20($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800B4410
     nop
    sh $zero, 0x20($s0)
.L800B4410:
    lbu $v0, 0x20($s0)
.L800B4414:
    nop
    sb $v0, 0x6($a1)
    sb $v0, 0x5($a1)
    j .L800B445C
     sb $v0, 0x4($a1)
.L800B4428:
    lbu $v0, 0x2($a0)
    lbu $v1, 0x3($a0)
    sltiu $v0, $v0, 0x20
    beq $v0, $zero, .L800B4454
     addu $v0, $v1, $zero
    lbu $v0, 0x2($a0)
    nop
    andi $v0, $v0, 0xF
    bne $v0, $zero, .L800B4454
     addiu $v0, $v1, 0x3
    addiu $v0, $v1, -0x5
.L800B4454:
    sb $v0, 0x3($a0)
    sb $v0, 0x2($a0)
.L800B445C:
    lbu $v0, 0x1D($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x1D($s0)
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L800B4598
     nop
    lbu $v0, 0x1C($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x1C($s0)
    andi $v0, $v0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(world_effect_frames)
    addiu $at, $at, %lo(world_effect_frames)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1D($s0)
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800B4598
     ori $v1, $zero, 0x18
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x1C
    bne $v0, $v1, .L800B4528
     nop
.L800B44D0:
    lbu $v0, 0x1C($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x1C($s0)
    andi $v0, $v0, 0xFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(world_effect_frames)
    addiu $at, $at, %lo(world_effect_frames)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1D($s0)
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800B44D0
     nop
    lbu $v0, 0x1D($s0)
    nop
    andi $v0, $v0, 0x7F
    j .L800B4598
     sb $v0, 0x1D($s0)
.L800B4528:
    beq $s1, $zero, .L800B453C
     nop
    lw $v0, 0x0($s0)
    j .L800B454C
     sw $v0, 0x0($s1)
.L800B453C:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(world_effects_active)
    sw $v0, %lo(world_effects_active)($at)
.L800B454C:
    lui $v0, %hi(world_effects_ended)
    lw $v0, %lo(world_effects_ended)($v0)
    lui $v1, %hi(world_effects_ended_last)
    lw $v1, %lo(world_effects_ended_last)($v1)
    lui $at, %hi(world_effects_ended)
    sw $s0, %lo(world_effects_ended)($at)
    bne $v1, $zero, .L800B4574
     sw $v0, 0x0($s0)
    lui $at, %hi(world_effects_ended_last)
    sw $s0, %lo(world_effects_ended_last)($at)
.L800B4574:
    beq $s1, $zero, .L800B4588
     nop
    lw $s0, 0x0($s1)
    j .L800B45A0
     nop
.L800B4588:
    lui $s0, %hi(world_effects_active)
    lw $s0, %lo(world_effects_active)($s0)
    j .L800B45A0
     nop
.L800B4598:
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
.L800B45A0:
    nop
    bne $s0, $zero, .L800B4264
     nop
.L800B45AC:
    lui $v0, %hi(world_effects_time)
    lw $v0, %lo(world_effects_time)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(world_effects_time)
    sw $v0, %lo(world_effects_time)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table world 800A0770 D_800A0770
.section .rodata.D_800A0770, "a", @progbits
.globl D_800A0770
D_800A0770:
    .word .L800B4338
    .word .L800B445C
    .word .L800B445C
    .word .L800B445C
    .word .L800B4378
    .word .L800B445C
    .word .L800B445C
    .word .L800B445C
    .word .L800B43BC
    .word .L800B445C
    .word .L800B445C
    .word .L800B445C
    .word .L800B43E4
    .word .L800B445C
    .word .L800B445C
    .word .L800B445C
    .word .L800B43F0
    .word .L800B445C
    .word .L800B445C
    .word .L800B445C
    .word .L800B4428

# @routine world 800B45DC AddWorldEntityEffects
# WHAT IT DOES: Adds the pictures a model leaves behind in this frame: dust, wakes, footprints, exhaust.
# HOW: Goes by the model's kind, the ground below it and, for steps, the frame of its movement. The airship, kind 3,
#      has the exhaust of its engines, which lie lower with the roll of the view, and stirs the water when it is low.
#      Most others need the model to move.
# Entry: the model, and whether it moves. Exit: nothing.
.section .text.AddWorldEntityEffects, "ax", @progbits
.globl AddWorldEntityEffects
AddWorldEntityEffects:
    addiu $sp, $sp, -0x70
    sw $s2, 0x50($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x48($sp)
    addu $s0, $a1, $zero
    sw $s3, 0x54($sp)
    lui $s3, 0x1F80
    sw $ra, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s1, 0x4C($sp)
    lh $v1, 0x3C($s2)
    lh $v0, 0x3E($s2)
    ori $s3, $s3, 0x10
    addu $s6, $v1, $v0
    lhu $v0, 0x4A($s2)
    lui $s1, %hi(D_1F800000)
    lui $at, %hi(D_1F800020)
    sh $s6, %lo(D_1F800020)($at)
    lw $v1, 0x1C($s2)
    lw $a0, 0x20($s2)
    lw $a1, 0x24($s2)
    lw $a2, 0x28($s2)
    sw $v1, %lo(D_1F800000)($s1)
    sw $a0, %lo(D_1F800004)($s1)
    sw $a1, %lo(D_1F800008)($s1)
    sw $a2, %lo(D_1F80000C)($s1)
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F800012)
    sh $zero, %lo(D_1F800012)($at)
    sh $zero, 0x0($s3)
    lui $at, %hi(D_1F80001C)
    sh $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F800018)
    sh $zero, %lo(D_1F800018)($at)
    lbu $a0, 0x50($s2)
    andi $s7, $v0, 0x1F
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L800B4A0C
     nop
    beq $s0, $zero, .L800B48DC
     addiu $v0, $s7, -0x3
    jal IsHighwindUpgraded
     nop
    beq $v0, $zero, .L800B48DC
     addiu $v0, $s7, -0x3
    jal GetWorldLiftDirection
     nop
    bltz $v0, .L800B48DC
     addiu $v0, $s7, -0x3
    lw $a0, 0xC($s2)
    lw $v0, 0x1C($s2)
    nop
    subu $v1, $a0, $v0
    bgtz $v1, .L800B46D4
     nop
    subu $v1, $v0, $a0
.L800B46D4:
    lw $a1, 0x14($s2)
    lw $v0, 0x24($s2)
    nop
    subu $a0, $a1, $v0
    blez $a0, .L800B4704
     subu $v0, $v0, $a1
    addu $v0, $v1, $a0
    slti $v0, $v0, 0x65
    beq $v0, $zero, .L800B4718
     lui $v0, 0xAAAA
    j .L800B48DC
     addiu $v0, $s7, -0x3
.L800B4704:
    addu $v0, $v1, $v0
    slti $v0, $v0, 0x65
    bne $v0, $zero, .L800B48DC
     addiu $v0, $s7, -0x3
    lui $v0, 0xAAAA
.L800B4718:
    lui $v1, %hi(world_effects_time)
    lw $v1, %lo(world_effects_time)($v1)
    ori $v0, $v0, 0xAAAB
    multu $v1, $v0
    mfhi $a0
    srl $s3, $a0, 1
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    subu $s3, $v1, $v0
    srl $s0, $a0, 2
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 1
    jal GetWorldViewRoll
     subu $s0, $v1, $v0
    lui $a2, %hi(D_1F80000C)
    lw $v1, 0xC($s2)
    lw $a0, 0x10($s2)
    lw $a1, 0x14($s2)
    sw $v1, %lo(D_1F800000)($a2)
    sw $a0, %lo(D_1F800004)($a2)
    sw $a1, %lo(D_1F800008)($a2)
    lw $v1, 0x18($s2)
    nop
    sw $v1, %lo(D_1F80000C)($a2)
    addu $s4, $v0, $zero
    addu $v1, $s4, $zero
    ori $v0, $zero, 0x12C
    sll $a1, $s4, 2
    lui $at, %hi(D_1F800018)
    sh $v0, %lo(D_1F800018)($at)
    bgez $s4, .L800B47A0
     addu $s1, $s6, $a1
    addu $v1, $zero, $zero
.L800B47A0:
    ori $v0, $zero, 0x190
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    addiu $v0, $zero, -0x5A
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    sll $v0, $s1, 16
    sra $a0, $v0, 16
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L800B47D4
     addiu $a2, $s3, 0x24
    addiu $a2, $s3, 0x27
.L800B47D4:
    addu $a1, $zero, $zero
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    jal AddWorldEffect
     addu $a3, $zero, $zero
    sll $v0, $s1, 16
    sra $s5, $v0, 16
    addu $a0, $s5, $zero
    addu $a1, $zero, $zero
    addiu $a2, $s0, 0x32
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addiu $v0, $zero, -0x12C
    lui $at, %hi(D_1F800018)
    sh $v0, %lo(D_1F800018)($at)
    blez $s4, .L800B4824
     addu $v0, $s4, $zero
    addu $v0, $zero, $zero
.L800B4824:
    addiu $v0, $v0, 0x190
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    sll $v0, $s4, 2
    slti $v0, $v0, -0xC7
    bne $v0, $zero, .L800B4848
     addu $a0, $s5, $zero
    j .L800B484C
     addiu $a2, $s3, 0x27
.L800B4848:
    addiu $a2, $s3, 0x24
.L800B484C:
    addu $a1, $zero, $zero
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    jal AddWorldEffect
     addu $a3, $zero, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addiu $s0, $s0, 0x32
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a2, $s0, $zero
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addiu $a2, $s3, 0x2A
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    addiu $v0, $zero, -0x12C
    lui $at, %hi(D_1F800018)
    sh $zero, %lo(D_1F800018)($at)
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $s0, $zero
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addiu $v0, $s7, -0x3
.L800B48DC:
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800B5244
     nop
    lh $v0, 0x42($s2)
    lw $v1, 0x10($s2)
    addiu $v0, $v0, 0x3E8
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800B5244
     lui $v0, 0xAAAA
    lbu $a0, 0x53($s2)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L800B5244
     ori $v0, $zero, 0x32
    lui $at, %hi(D_1F80001C)
    sh $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F800018)
    sh $zero, %lo(D_1F800018)($at)
    lw $v1, 0xC($s2)
    lw $a0, 0x1C($s2)
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    subu $v1, $v1, $a0
    sra $v1, $v1, 1
    lui $at, %hi(D_1F800010)
    sh $v1, %lo(D_1F800010)($at)
    sll $v1, $v1, 16
    sra $t1, $v1, 16
    lw $v0, 0x14($s2)
    lw $a0, 0x24($s2)
    bgez $t1, .L800B4980
     addu $v1, $t1, $zero
    subu $v1, $zero, $v1
.L800B4980:
    subu $v0, $v0, $a0
    sra $v0, $v0, 1
    lui $at, %hi(D_1F800014)
    sh $v0, %lo(D_1F800014)($at)
    sll $v0, $v0, 16
    sra $t2, $v0, 16
    bgez $t2, .L800B49A4
     addu $v0, $t2, $zero
    subu $v0, $zero, $v0
.L800B49A4:
    addu $v1, $v1, $v0
    slti $v1, $v1, 0x1A
    bne $v1, $zero, .L800B5244
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x700
    addu $a2, $zero, $zero
    lui $t0, %hi(D_1F800000)
    lw $v0, %lo(D_1F800000)($t0)
    sll $v1, $t1, 2
    subu $v0, $v0, $v1
    sll $v1, $t2, 2
    sw $v0, %lo(D_1F800000)($t0)
    lui $v0, %hi(D_1F800008)
    lw $v0, %lo(D_1F800008)($v0)
    lh $t0, 0x42($s2)
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800004)
    sw $t0, %lo(D_1F800004)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x900
    j .L800B5238
     ori $a2, $zero, 0x1
.L800B4A0C:
    beq $s0, $zero, .L800B4AEC
     ori $v0, $zero, 0xA
    jal IsChocoboModel
     nop
    beq $v0, $zero, .L800B4AE8
     ori $v0, $zero, 0x2
    lbu $v1, 0x53($s2)
    nop
    beq $v1, $v0, .L800B4A3C
     ori $v0, $zero, 0xE
    bne $v1, $v0, .L800B4AEC
     ori $v0, $zero, 0xA
.L800B4A3C:
    lui $v0, 0x111
    ori $v0, $v0, 0x701
    srav $v0, $v0, $s7
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B4AE8
     ori $v0, $zero, 0x64
    lhu $v1, 0xC($s2)
    lhu $a0, 0x1C($s2)
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    subu $v1, $v1, $a0
    sh $v1, 0x0($s3)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $a0, 0x14($s2)
    lhu $a2, 0x24($s2)
    lw $v0, %lo(D_1F800000)($s1)
    lui $a1, %hi(D_1F800004)
    lw $a1, %lo(D_1F800004)($a1)
    subu $v0, $v0, $v1
    addiu $a1, $a1, 0x64
    subu $a0, $a0, $a2
    sw $v0, %lo(D_1F800000)($s1)
    lui $at, %hi(D_1F800014)
    sh $a0, %lo(D_1F800014)($at)
    sll $a0, $a0, 16
    lui $v0, %hi(D_1F800008)
    lw $v0, %lo(D_1F800008)($v0)
    sra $a0, $a0, 16
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    subu $v0, $v0, $a0
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0xA
    bne $s7, $v0, .L800B4AD4
     ori $a3, $zero, 0x6
    ori $a3, $zero, 0x5
.L800B4AD4:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x800
    addu $a2, $a3, $zero
    j .L800B523C
     ori $a3, $zero, 0x32
.L800B4AE8:
    ori $v0, $zero, 0xA
.L800B4AEC:
    bne $s7, $v0, .L800B4BEC
     nop
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800B4BEC
     nop
    beq $s0, $zero, .L800B4BEC
     nop
    lbu $a1, 0x50($s2)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x7
    beq $v0, $zero, .L800B4B88
     ori $v0, $zero, 0x1
    lbu $v1, 0x53($s2)
    nop
    beq $v1, $v0, .L800B4B3C
     ori $v0, $zero, 0x8
    bne $v1, $v0, .L800B4B88
     nop
.L800B4B3C:
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    lbu $v0, 0x53($s2)
    nop
    srl $v0, $v0, 3
    bne $v0, $zero, .L800B4B60
     addiu $v1, $s6, 0x400
    addiu $v1, $s6, 0xC00
.L800B4B60:
    ori $a2, $zero, 0x3
    sll $v1, $v1, 16
    lbu $v0, 0x53($s2)
    nop
    srl $v0, $v0, 3
    beq $v0, $zero, .L800B4B80
     sra $a0, $v1, 16
    ori $a2, $zero, 0x2
.L800B4B80:
    j .L800B5238
     addu $a1, $zero, $zero
.L800B4B88:
    lbu $a0, 0x50($s2)
    jal IsChocoboModel
     nop
    beq $v0, $zero, .L800B5244
     ori $v0, $zero, 0x1
    lbu $v1, 0x53($s2)
    nop
    beq $v1, $v0, .L800B4BB4
     ori $v0, $zero, 0xD
    bne $v1, $v0, .L800B5244
     nop
.L800B4BB4:
    ori $v0, $zero, 0x78
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    lbu $v0, 0x53($s2)
    nop
    srl $v0, $v0, 3
    bne $v0, $zero, .L800B4BD8
     addiu $a0, $s6, 0xC00
    addiu $a0, $s6, 0x400
.L800B4BD8:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    j .L800B5238
     ori $a2, $zero, 0x4
.L800B4BEC:
    lbu $a1, 0x50($s2)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x7
    beq $v0, $zero, .L800B4C58
     andi $v0, $s7, 0xF
    ori $a0, $zero, 0x8
    beq $v0, $a0, .L800B4C14
     ori $v0, $zero, 0x1C
    bne $s7, $v0, .L800B4C58
     nop
.L800B4C14:
    lbu $v1, 0x53($s2)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B4C2C
     addu $a1, $zero, $zero
    bne $v1, $a0, .L800B4C58
     nop
.L800B4C2C:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x8
    ori $v0, $zero, 0x14
    lui $at, %hi(D_1F800010)
    sh $zero, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B4C58:
    lbu $a1, 0x50($s2)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x20
    beq $v0, $zero, .L800B4CF4
     nop
    jal HasPlayerEntityFreeHeight
     nop
    bne $v0, $zero, .L800B4CF4
     nop
    beq $s0, $zero, .L800B5244
     lui $v0, 0xAAAA
    lbu $a0, 0x53($s2)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L800B5244
     lui $s1, 0x1F80
    ori $s1, $s1, 0x18
    sll $s0, $s6, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x9
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x190
    jal AddWorldEffect
     sh $v0, 0x0($s1)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x9
    addu $a3, $zero, $zero
    addiu $v0, $zero, -0x1F4
    j .L800B523C
     sh $v0, 0x0($s1)
.L800B4CF4:
    beq $s0, $zero, .L800B4D90
     nop
    lbu $a1, 0x50($s2)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x7
    bne $v0, $zero, .L800B4D24
     ori $v0, $zero, 0x1
    lbu $a0, 0x50($s2)
    jal IsChocoboModel
     nop
    beq $v0, $zero, .L800B4D90
     ori $v0, $zero, 0x1
.L800B4D24:
    beq $s7, $v0, .L800B4D34
     ori $v0, $zero, 0x19
    bne $s7, $v0, .L800B4D90
     nop
.L800B4D34:
    lui $v0, 0xAAAA
    lbu $a0, 0x53($s2)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L800B4D90
     sll $a0, $s6, 16
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xA
    lui $v0, %hi(D_1F800004)
    lw $v0, %lo(D_1F800004)($v0)
    nop
    addiu $v0, $v0, 0x12C
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B4D90:
    lbu $a1, 0x50($s2)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x7
    beq $v0, $zero, .L800B4E0C
     ori $v0, $zero, 0x7
    bne $s7, $v0, .L800B4E0C
     nop
    beq $s0, $zero, .L800B5244
     ori $v0, $zero, 0x1
    lbu $v1, 0x53($s2)
    nop
    beq $v1, $v0, .L800B4DD0
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800B5244
     nop
.L800B4DD0:
    ori $a1, $zero, 0x800
    lhu $v0, 0xC($s2)
    lhu $v1, 0x1C($s2)
    ori $a2, $zero, 0xC
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800010)
    sh $v0, %lo(D_1F800010)($at)
    lhu $v0, 0x14($s2)
    lhu $v1, 0x24($s2)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800014)
    sh $v0, %lo(D_1F800014)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B4E0C:
    beq $s0, $zero, .L800B5244
     nop
    lbu $a0, 0x50($s2)
    jal IsChocoboModel
     nop
    beq $v0, $zero, .L800B4E6C
     addiu $v0, $s7, -0x3
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800B4E6C
     ori $v0, $zero, 0x1
    lbu $v1, 0x53($s2)
    nop
    beq $v1, $v0, .L800B4E50
     sll $a0, $s6, 16
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L800B4E6C
     nop
.L800B4E50:
    addiu $v0, $zero, -0x64
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    j .L800B5238
     ori $a2, $zero, 0xD
.L800B4E6C:
    beq $s0, $zero, .L800B5244
     ori $v0, $zero, 0x6
    lbu $v1, 0x50($s2)
    nop
    bne $v1, $v0, .L800B50C0
     ori $v0, $zero, 0xD
    ori $v0, $zero, 0x1
    beq $s7, $v0, .L800B4E98
     ori $v0, $zero, 0x19
    bne $s7, $v0, .L800B4EF4
     lui $v0, 0xAAAA
.L800B4E98:
    lui $v0, 0xAAAA
    lbu $a0, 0x53($s2)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L800B4EF4
     lui $v0, 0xAAAA
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE
    lui $v0, %hi(D_1F800004)
    lw $v0, %lo(D_1F800004)($v0)
    nop
    addiu $v0, $v0, 0x12C
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B4EF4:
    lbu $a0, 0x53($s2)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L800B5244
     ori $v0, $zero, 0x4
    bne $s7, $v0, .L800B4F2C
     ori $s2, $zero, 0x10
    ori $s2, $zero, 0xF
.L800B4F2C:
    lui $s1, 0x1F80
    ori $s1, $s1, 0x18
    addiu $s0, $sp, 0x28
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x14
    ori $s5, $zero, 0x64
    addiu $s4, $zero, -0x12C
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    ori $v0, $zero, 0x96
    lui $at, %hi(D_1F80001A)
    sh $s5, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s4, %lo(D_1F80001C)($at)
    sh $v0, 0x0($s1)
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetTransMatrix
     sw $zero, 0x3C($sp)
    addiu $a0, $sp, 0x20
    ori $v0, $zero, 0x1000
    sh $v0, 0x38($sp)
    sh $v0, 0x30($sp)
    sh $v0, 0x28($sp)
    sh $zero, 0x36($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x32($sp)
    sh $zero, 0x2E($sp)
    sh $zero, 0x2C($sp)
    jal GetBuggyTilt
     sh $zero, 0x2A($sp)
    addu $a0, $s6, $zero
    jal RotMatrixY
     addu $a1, $s0, $zero
    lh $a0, 0x20($sp)
    jal RotMatrixX
     addu $a1, $s0, $zero
    lh $a0, 0x24($sp)
    jal RotMatrixZ
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    lui $t3, 0x1F80
    ori $t3, $t3, 0x18
    addu $t4, $t3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $s3, $sp, 0x10
    addu $t4, $s3, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $s2, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x14($sp)
    lhu $t0, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(D_1F80001A)
    sh $v1, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $t0, %lo(D_1F80001C)($at)
    jal AddWorldEffect
     ori $a3, $zero, 0xA
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addiu $v0, $zero, -0x96
    lui $t3, 0x1F80
    ori $t3, $t3, 0x18
    sh $v0, 0x0($s1)
    lui $at, %hi(D_1F80001A)
    sh $s5, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s4, %lo(D_1F80001C)($at)
    addu $t4, $t3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s3, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $s2, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x14($sp)
    lhu $t0, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(D_1F80001A)
    sh $v1, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $t0, %lo(D_1F80001C)($at)
    j .L800B523C
     ori $a3, $zero, 0xA
.L800B50C0:
    bne $v1, $v0, .L800B5170
     lui $v1, 0xF00
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B5128
     nop
    lbu $v0, 0x53($s2)
    nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L800B5128
     sll $a0, $s6, 16
    sra $a0, $a0, 16
    addu $a1, $a0, $zero
    ori $a2, $zero, 0x11
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    addiu $v0, $zero, -0x190
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    ori $v0, $zero, 0x32
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B5128:
    jal GetWorldMapKind
     nop
    bne $v0, $zero, .L800B5244
     sll $a0, $s6, 16
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    addu $a3, $zero, $zero
    lui $a2, %hi(world_effects_time)
    lhu $a2, %lo(world_effects_time)($a2)
    ori $v0, $zero, 0xF0
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    addiu $v0, $zero, -0x1F4
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    andi $a2, $a2, 0x3
    j .L800B523C
     addiu $a2, $a2, 0x2D
.L800B5170:
    lw $a0, 0x50($s2)
    ori $v1, $v1, 0xFF
    ori $v0, $zero, 0x1E
    and $v1, $a0, $v1
    bne $v1, $v0, .L800B520C
     lui $v0, 0x300
    lui $s4, 0x1F80
    ori $s4, $s4, 0x18
    sll $s0, $s6, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x11
    ori $v0, $zero, 0x258
    ori $s3, $zero, 0x3E8
    addiu $s2, $zero, -0x190
    ori $s1, $zero, 0x32
    sh $v0, 0x0($s4)
    lui $at, %hi(D_1F80001A)
    sh $s3, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s2, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800012)
    sh $s1, %lo(D_1F800012)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $a0, $zero
    ori $a2, $zero, 0x11
    addiu $v0, $zero, -0x258
    sh $v0, 0x0($s4)
    lui $at, %hi(D_1F80001A)
    sh $s3, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F80001C)
    sh $s2, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800012)
    sh $s1, %lo(D_1F800012)($at)
    j .L800B523C
     addu $a3, $zero, $zero
.L800B520C:
    ori $v0, $v0, 0xFF
    and $v0, $a0, $v0
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L800B5244
     addiu $v0, $zero, -0x2BC
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    sll $a0, $s6, 16
    sra $a0, $a0, 16
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x12
.L800B5238:
    addu $a3, $zero, $zero
.L800B523C:
    jal AddWorldEffect
     nop
.L800B5244:
    lw $ra, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine world 800B5274 StartHighwindBoardEffect
# WHAT IT DOES: Starts the picture that is shown when the player goes aboard the airship.
# HOW: Picture 7 goes up from the player's place. Its size in the table is set back, for it grows in the table.
# Entry: nothing. Exit: nothing.
.section .text.StartHighwindBoardEffect, "ax", @progbits
.globl StartHighwindBoardEffect
StartHighwindBoardEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x32
    sw $ra, 0x10($sp)
    lui $at, %hi(D_1F800010)
    sh $zero, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F800020)
    sh $zero, %lo(D_1F800020)($at)
    jal GetPlayerEntityPosition
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x7
    lui $at, %hi(D_1F80001C)
    sh $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F800018)
    sh $zero, %lo(D_1F800018)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    lui $v1, %hi(D_800C6940)
    lbu $v1, %lo(D_800C6940)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(world_effect_frames)
    addiu $v1, $v1, %lo(world_effect_frames)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x10
    sb $v1, 0x3($v0)
    sb $v1, 0x2($v0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B5314 StartWorldEntityEffect
# WHAT IT DOES: Starts an effect at a model.
# HOW: 1 sends eight pictures out in all directions. 2 drops one before the model at a random place. 3 to 6 are single
#      pictures. 20 to 23 are the picture of the same number, higher up when the map is looked at in way 0.
# Entry: the model, the effect. Exit: nothing.
.section .text.StartWorldEntityEffect, "ax", @progbits
.globl StartWorldEntityEffect
StartWorldEntityEffect:
    addiu $sp, $sp, -0x38
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x3C($s0)
    addu $s1, $a1, $zero
    lui $at, %hi(D_1F800020)
    sh $v0, %lo(D_1F800020)($at)
    lui $a1, %hi(D_1F80000C)
    lw $v0, 0x1C($s0)
    lw $v1, 0x20($s0)
    lw $a0, 0x24($s0)
    sw $v0, %lo(D_1F800000)($a1)
    sw $v1, %lo(D_1F800004)($a1)
    sw $a0, %lo(D_1F800008)($a1)
    lw $v0, 0x28($s0)
    nop
    sw $v0, %lo(D_1F80000C)($a1)
    addiu $v1, $s1, -0x1
    sltiu $v0, $v1, 0x17
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F800012)
    sh $zero, %lo(D_1F800012)($at)
    lui $at, %hi(D_1F800010)
    sh $zero, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F80001C)
    sh $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F80001A)
    sh $zero, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F800018)
    sh $zero, %lo(D_1F800018)($at)
    beq $v0, $zero, .L800B5768
     sll $v0, $v1, 2
    lui $at, %hi(D_800A07C8)
    addiu $at, $at, %lo(D_800A07C8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B53D8:
    jal GetWorldViewMode
     nop
    bne $v0, $zero, .L800B53EC
     ori $v1, $zero, 0x12C
    ori $v1, $zero, 0x258
.L800B53EC:
    addu $a1, $zero, $zero
    sll $a2, $s1, 16
    sra $a2, $a2, 16
    lui $at, %hi(D_1F80001A)
    sh $v1, %lo(D_1F80001A)($at)
    j .L800B56F4
     addiu $v0, $zero, -0xC8
.L800B5408:
    jal GetWorldViewMode
     nop
    bne $v0, $zero, .L800B541C
     ori $v1, $zero, 0x12C
    ori $v1, $zero, 0x258
.L800B541C:
    addu $a1, $zero, $zero
    sll $a2, $s1, 16
    addiu $v0, $zero, -0xC8
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    ori $v0, $zero, 0x32
    lui $at, %hi(D_1F80001A)
    sh $v1, %lo(D_1F80001A)($at)
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    j .L800B56FC
     sra $a2, $a2, 16
.L800B544C:
    lui $s5, 0x1F80
    ori $s5, $s5, 0x18
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1C
    ori $t0, $zero, 0x1F4
    ori $fp, $zero, 0x1E
    lui $at, %hi(D_1F800020)
    sh $zero, %lo(D_1F800020)($at)
    lui $at, %hi(D_1F80001C)
    sh $t0, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800014)
    sh $fp, %lo(D_1F800014)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x20
    addiu $s7, $zero, -0x1F4
    addiu $s6, $zero, -0x1E
    lui $at, %hi(D_1F80001C)
    sh $s7, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800014)
    sh $s6, %lo(D_1F800014)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x23
    addu $a3, $zero, $zero
    ori $s3, $zero, 0x161
    ori $s2, $zero, 0x15
    lui $at, %hi(D_1F80001C)
    sh $s3, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800014)
    sh $s2, %lo(D_1F800014)($at)
    sh $s3, 0x0($s5)
    jal AddWorldEffect
     sh $s2, 0x0($s4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1D
    addu $a3, $zero, $zero
    addiu $s1, $zero, -0x161
    addiu $s0, $zero, -0x15
    sh $s1, 0x0($s5)
    jal AddWorldEffect
     sh $s0, 0x0($s4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_1F80001C)
    sh $s1, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800014)
    sh $s0, %lo(D_1F800014)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x21
    addu $a3, $zero, $zero
    sh $s3, 0x0($s5)
    jal AddWorldEffect
     sh $s2, 0x0($s4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x22
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x1F4
    lui $at, %hi(D_1F80001C)
    sh $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800014)
    sh $zero, %lo(D_1F800014)($at)
    sh $t0, 0x0($s5)
    jal AddWorldEffect
     sh $fp, 0x0($s4)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1E
    addu $a3, $zero, $zero
    sh $s7, 0x0($s5)
    jal AddWorldEffect
     sh $s6, 0x0($s4)
    j .L800B5768
     nop
.L800B55A8:
    jal GetWorldRandom
     nop
    addu $s0, $v0, $zero
    jal rcos
     sll $a0, $s0, 4
    sll $s0, $s0, 20
    sra $a0, $s0, 16
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x31
    sra $v0, $v0, 6
    lui $at, %hi(D_1F800010)
    sh $v0, %lo(D_1F800010)($at)
    ori $v0, $zero, 0x78
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    ori $v0, $zero, 0x1F4
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    jal AddWorldEffect
     ori $a3, $zero, 0x14
    j .L800B5768
     nop
.L800B5600:
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    addiu $v0, $zero, -0x3E8
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    ori $v0, $zero, 0x14
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    addiu $v0, $zero, -0xA
    lui $at, %hi(D_1F800014)
    sh $v0, %lo(D_1F800014)($at)
    jal GetWorldRandom
     nop
    ori $a2, $zero, 0x38
    ori $a3, $zero, 0x1
    addiu $v0, $v0, -0x80
    lhu $a1, 0x3C($s0)
    sll $v0, $v0, 3
    sll $a0, $a1, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $v0
    sll $a1, $a1, 16
    jal AddWorldEffect
     sra $a1, $a1, 16
    j .L800B5768
     nop
.L800B566C:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x39
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_1F800018)
    sh $v0, %lo(D_1F800018)($at)
    ori $v0, $zero, 0x190
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    ori $v0, $zero, 0x1F4
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
    lh $a0, 0x3C($s0)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    lui $v1, %hi(D_800C6A08)
    lbu $v1, %lo(D_800C6A08)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(world_effect_frames)
    addiu $v1, $v1, %lo(world_effect_frames)
    addu $v1, $v0, $v1
    j .L800B5760
     ori $v0, $zero, 0xB
.L800B56D0:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3A
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_1F800018)
    sh $v0, %lo(D_1F800018)($at)
    ori $v0, $zero, 0x190
    lui $at, %hi(D_1F80001A)
    sh $v0, %lo(D_1F80001A)($at)
    ori $v0, $zero, 0x1F4
.L800B56F4:
    lui $at, %hi(D_1F80001C)
    sh $v0, %lo(D_1F80001C)($at)
.L800B56FC:
    lh $a0, 0x3C($s0)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    j .L800B5768
     nop
.L800B5710:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x7
    ori $v0, $zero, 0x32
    lui $at, %hi(D_1F800012)
    sh $v0, %lo(D_1F800012)($at)
    lui $at, %hi(D_1F800020)
    sh $zero, %lo(D_1F800020)($at)
    jal AddWorldEffect
     addu $a3, $zero, $zero
    lui $v1, %hi(D_800C6940)
    lbu $v1, %lo(D_800C6940)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(world_effect_frames)
    addiu $v1, $v1, %lo(world_effect_frames)
    addu $v1, $v0, $v1
    ori $v0, $zero, 0x10
.L800B5760:
    sb $v0, 0x3($v1)
    sb $v0, 0x2($v1)
.L800B5768:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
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

# @table world 800A07C8 D_800A07C8
.section .rodata.D_800A07C8, "a", @progbits
.globl D_800A07C8
D_800A07C8:
    .word .L800B544C
    .word .L800B55A8
    .word .L800B5600
    .word .L800B566C
    .word .L800B56D0
    .word .L800B5710
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B5768
    .word .L800B53D8
    .word .L800B53D8
    .word .L800B53D8
    .word .L800B5408

# @routine world 800B579C SetWorldEffectTimer
# WHAT IT DOES: Starts an effect timer.
# HOW: Fills its record; the effect starts for the first time in the next frame.
# Entry: the timer, the kind of the model, the effect, the frames between two starts. Exit: nothing.
.section .text.SetWorldEffectTimer, "ax", @progbits
.globl SetWorldEffectTimer
SetWorldEffectTimer:
    sll $a0, $a0, 2
    lui $v0, %hi(world_effect_timers)
    addiu $v0, $v0, %lo(world_effect_timers)
    addu $a0, $a0, $v0
    sb $a1, 0x0($a0)
    sb $a2, 0x1($a0)
    sb $a3, 0x2($a0)
    jr $ra
     sb $zero, 0x3($a0)

# @routine world 800B57C0 StopWorldEffectTimer
# WHAT IT DOES: Stops an effect timer.
# HOW: Sets its period to 0.
# Entry: the timer. Exit: nothing.
.section .text.StopWorldEffectTimer, "ax", @progbits
.globl StopWorldEffectTimer
StopWorldEffectTimer:
    sll $a0, $a0, 2
    lui $at, %hi(D_8010D9BA)
    addiu $at, $at, %lo(D_8010D9BA)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    jr $ra
     nop

# @routine world 800B57DC UpdateWorldEffects
# WHAT IT DOES: One frame of the pictures on the world map.
# HOW: Gives the records that ended in the last frame back, now that they are no longer being drawn, draws all
#      pictures, moves them on, and starts the effects whose timers have run out. A timer stops when no model of its
#      kind is on the map.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldEffects, "ax", @progbits
.globl UpdateWorldEffects
UpdateWorldEffects:
    lui $v1, %hi(world_effects_ended)
    lw $v1, %lo(world_effects_ended)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $zero, .L800B5830
     sw $s0, 0x10($sp)
    lui $a0, %hi(world_effects_ended_last)
    lw $a0, %lo(world_effects_ended_last)($a0)
    nop
    beq $a0, $zero, .L800B5830
     nop
    lui $v0, %hi(world_effects_free)
    lw $v0, %lo(world_effects_free)($v0)
    lui $at, %hi(world_effects_free)
    sw $v1, %lo(world_effects_free)($at)
    lui $at, %hi(world_effects_ended_last)
    sw $zero, %lo(world_effects_ended_last)($at)
    lui $at, %hi(world_effects_ended)
    sw $zero, %lo(world_effects_ended)($at)
    sw $v0, 0x0($a0)
.L800B5830:
    jal DrawWorldEffects
     nop
    jal MoveWorldEffects
     nop
    lui $s1, %hi(world_effect_timers)
    addiu $s1, $s1, %lo(world_effect_timers)
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800B58E0
     addiu $s0, $s1, 0x2
.L800B5854:
    lb $v0, 0x0($s0)
    nop
    blez $v0, .L800B58C8
     nop
    lbu $v0, 0x1($s0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B58C8
     sb $v1, 0x1($s0)
    lb $a0, 0x0($s1)
    jal SelectEntityByModel
     nop
    beq $v0, $zero, .L800B58C4
     nop
    lbu $v0, 0x0($s0)
    nop
    sb $v0, 0x1($s0)
    lb $a0, 0x0($s1)
    jal GetActiveWorldEntity
     nop
    lb $a1, -0x1($s0)
    jal StartWorldEntityEffect
     addu $a0, $v0, $zero
    j .L800B58CC
     addiu $s1, $s1, 0x4
.L800B58C4:
    sb $zero, 0x0($s0)
.L800B58C8:
    addiu $s1, $s1, 0x4
.L800B58CC:
    lui $v0, %hi(world_music_data)
    addiu $v0, $v0, %lo(world_music_data)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800B5854
     addiu $s0, $s0, 0x4
.L800B58E0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
