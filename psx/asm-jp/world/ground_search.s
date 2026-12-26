# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A1710 CanModelStandOnGround
# WHAT IT DOES: Says whether a model of a kind may stand on a ground.
# HOW: Each kind has a word with a bit for every kind of ground. On ground 13 and 14 the player's own model may
#      go only to 13, 14 and 29. While the player gets off, the words are those of the place to stand on, and
#      ground with script 7 is refused for most. A model in the air may be anywhere unless it lands.
# Entry: the ground word and the kind of model. Exit: 1 or 0.
.section .text.CanModelStandOnGround, "ax", @progbits
.globl CanModelStandOnGround
CanModelStandOnGround:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    andi $s2, $s0, 0xE0
    xori $v0, $s2, 0xE0
    sltu $s2, $zero, $v0
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x1C($sp)
    sw $ra, 0x20($sp)
    jal GetPlayerTerrain
     addu $s3, $a1, $zero
    ori $v1, $zero, 0xD
    beq $v0, $v1, .L800A1764
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0xE
    bne $v0, $v1, .L800A1780
     andi $v1, $s3, 0xFF
.L800A1764:
    jal GetPlayerEntityModel
     nop
    andi $v1, $s3, 0xFF
    bne $v0, $v1, .L800A1784
     sltiu $v0, $v1, 0x65
    ori $s1, $zero, 0x1
    andi $v1, $s3, 0xFF
.L800A1780:
    sltiu $v0, $v1, 0x65
.L800A1784:
    beq $v0, $zero, .L800A19D8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0028)
    addiu $at, $at, %lo(D_800A0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A17A8:
    beq $s1, $zero, .L800A17BC
     andi $v1, $s0, 0x1F
    lui $v0, 0x2000
    j .L800A19BC
     ori $v0, $v0, 0x6000
.L800A17BC:
    lui $v0, 0x721B
    j .L800A19BC
     ori $v0, $v0, 0x6F83
.L800A17C8:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A182C
     addu $a0, $zero, $zero
    beq $s1, $zero, .L800A1804
     andi $v1, $s0, 0x1F
.L800A17E4:
    lui $v0, 0x2000
    ori $v0, $v0, 0x6000
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A181C
     addu $v0, $a0, $zero
    j .L800A19DC
     nop
.L800A1804:
    lui $v0, 0x321B
.L800A1808:
    ori $v0, $v0, 0x6F83
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A19DC
     addu $v0, $a0, $zero
.L800A181C:
    beq $s2, $zero, .L800A19DC
     addu $v0, $a0, $zero
    j .L800A19A0
     ori $a0, $zero, 0x1
.L800A182C:
    beq $s1, $zero, .L800A1840
     andi $v1, $s0, 0x1F
    lui $v0, 0x2000
    j .L800A19BC
     ori $v0, $v0, 0x6000
.L800A1840:
    lui $v0, 0x321B
    j .L800A19BC
     ori $v0, $v0, 0x6F83
.L800A184C:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A1870
     addu $a0, $zero, $zero
    bne $s1, $zero, .L800A17E4
     andi $v1, $s0, 0x1F
    j .L800A1808
     lui $v0, 0x321B
.L800A1870:
    bne $s1, $zero, .L800A189C
     andi $s0, $s0, 0x1F
    jal GetWorldChocoboColour
     nop
    sll $v0, $v0, 2
    lui $at, %hi(chocobo_ground_bits)
    addiu $at, $at, %lo(chocobo_ground_bits)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L800A18A8
     srav $v0, $v0, $s0
.L800A189C:
    lui $v0, 0x2000
    ori $v0, $v0, 0x6000
    srav $v0, $v0, $s0
.L800A18A8:
    j .L800A19DC
     andi $v0, $v0, 0x1
.L800A18B0:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800A1984
     lui $v0, 0x21B
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    bgez $v0, .L800A19D8
     andi $v0, $s0, 0x1F
    j .L800A19DC
     sltiu $v0, $v0, 0x1
.L800A18E0:
    jal HasPlayerEntityFreeHeight
     nop
    beq $v0, $zero, .L800A1928
     nop
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A190C
     andi $v1, $s0, 0x1F
    j .L800A19BC
     ori $v0, $zero, 0x70
.L800A190C:
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    bgez $v0, .L800A19D8
     ori $v0, $zero, 0x70
    j .L800A19BC
     nop
.L800A1928:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A1948
     andi $v1, $s0, 0x1F
    lui $v0, 0x2
    j .L800A19BC
     ori $v0, $v0, 0x800
.L800A1948:
    j .L800A19BC
     ori $v0, $zero, 0x70
.L800A1950:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800A1980
     lui $v0, 0x331B
    j .L800A19B8
     ori $v0, $v0, 0x6F13
.L800A196C:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A19A8
     lui $v0, 0x404
.L800A1980:
    lui $v0, 0x21B
.L800A1984:
    ori $v0, $v0, 0x6F83
    andi $v1, $s0, 0x1F
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A19A0
     addu $a0, $zero, $zero
    sltu $a0, $zero, $s2
.L800A19A0:
    j .L800A19DC
     addu $v0, $a0, $zero
.L800A19A8:
    j .L800A19B8
     ori $v0, $v0, 0x8008
.L800A19B0:
    lui $v0, 0x404
    ori $v0, $v0, 0x8
.L800A19B8:
    andi $v1, $s0, 0x1F
.L800A19BC:
    srav $v0, $v0, $v1
    j .L800A19DC
     andi $v0, $v0, 0x1
.L800A19C8:
    andi $v0, $s0, 0x1F
    xori $v0, $v0, 0x7
    j .L800A19DC
     sltiu $v0, $v0, 0x1
.L800A19D8:
    ori $v0, $zero, 0x1
.L800A19DC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table world 800A0028 D_800A0028
.section .rodata.D_800A0028, "a", @progbits
.globl D_800A0028
D_800A0028:
    .word .L800A17A8
    .word .L800A17A8
    .word .L800A17A8
    .word .L800A18B0
    .word .L800A17C8
    .word .L800A18E0
    .word .L800A1950
    .word .L800A19D8
    .word .L800A19B0
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A196C
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A184C
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19D8
    .word .L800A19C8

# @routine world 800A19FC FindWorldGround
# WHAT IT DOES: Finds the triangle below a place in a mesh that a model may stand on.
# HOW: Tries the triangles the model stood on last, then all of the mesh. Of several, one above the other, the
#      one nearest to the height given is taken; for kinds 3 and 5 and under water the one with the lowest
#      number for its height. A triangle found new goes to the front of the ones the model keeps. If the model may not stand
#      there, none is found.
# Entry: the mesh, the place in it, the triangles kept or NULL, the height, where the triangle and the ground
#      word go or NULL, and the kind of the model.
# Exit: 1 when there is such ground; then the height is that of the ground.
.section .text.FindWorldGround, "ax", @progbits
.globl FindWorldGround
FindWorldGround:
    addiu $sp, $sp, -0x60
    sw $s3, 0x44($sp)
    addu $s3, $a0, $zero
    sw $s7, 0x54($sp)
    lui $s7, 0x1F80
    lbu $t1, 0x78($sp)
    ori $s7, $s7, 0x3F8
    sw $s2, 0x40($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x4C($sp)
    sw $s1, 0x3C($sp)
    addu $s1, $a2, $zero
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s6, 0x50($sp)
    sw $s4, 0x48($sp)
    sw $s0, 0x38($sp)
    sb $t1, 0x20($sp)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($s7)
    swr $v0, 0x0($s7)
    swl $v1, 0x7($s7)
    swr $v1, 0x4($s7)
    lui $t1, 0x7FFF
    ori $t1, $t1, 0xFFFF
    sw $t1, 0x28($sp)
    sw $a3, 0x18($sp)
    lh $fp, 0x0($a3)
    beq $s1, $zero, .L800A1B18
     addu $s5, $zero, $zero
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800A1B18
     addu $s0, $s1, $zero
.L800A1A8C:
    bgtz $s2, .L800A1C8C
     nop
    lw $a0, 0x0($s0)
    nop
    beq $a0, $zero, .L800A1B04
     nop
    lw $v1, 0x4($s0)
    lw $v0, 0x10($s3)
    nop
    bne $v1, $v0, .L800A1B04
     addu $a1, $s7, $zero
    jal GetTriangleHeight
     addiu $a2, $sp, 0x10
    beq $v0, $zero, .L800A1B04
     nop
    lbu $a1, 0x20($sp)
    lw $v0, 0x0($s0)
    lw $t0, 0x10($sp)
    addiu $s2, $zero, -0x1
    sw $t0, 0x30($sp)
    lbu $v1, 0xB($v0)
    lbu $v0, 0x3($v0)
    sll $v1, $v1, 8
    or $s6, $v0, $v1
    jal CanModelStandOnGround
     addu $a0, $s6, $zero
    beq $v0, $zero, .L800A1B04
     nop
    lw $s5, 0x0($s0)
    ori $s2, $zero, 0x1
.L800A1B04:
    addiu $s0, $s0, 0x8
    addiu $v0, $s1, 0x30
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A1A8C
     nop
.L800A1B18:
    bne $s2, $zero, .L800A1C8C
     nop
    lh $v1, 0x14($s3)
    lw $s0, 0x4($s3)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sltu $v0, $s0, $v0
    beq $v0, $zero, .L800A1C08
     addu $a0, $s0, $zero
    lbu $s4, 0x20($sp)
.L800A1B48:
    addu $a1, $s7, $zero
    jal GetTriangleHeight
     addiu $a2, $sp, 0x10
    beq $v0, $zero, .L800A1BE0
     nop
    lbu $v0, 0xB($s0)
    lbu $v1, 0x3($s0)
    sll $v0, $v0, 8
    or $a0, $v1, $v0
    ori $v0, $zero, 0x3
    beq $s4, $v0, .L800A1BB0
     ori $v0, $zero, 0x5
    beq $s4, $v0, .L800A1BB0
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    nop
    beq $v1, $v0, .L800A1BB0
     nop
    lw $v0, 0x10($sp)
    nop
    subu $v1, $v0, $fp
    bgtz $v1, .L800A1BB4
     nop
    j .L800A1BB4
     subu $v1, $fp, $v0
.L800A1BB0:
    lw $v1, 0x10($sp)
.L800A1BB4:
    lw $t1, 0x28($sp)
    nop
    slt $v0, $v1, $t1
    beq $v0, $zero, .L800A1BE0
     nop
    addiu $s2, $s2, 0x1
    addu $s5, $s0, $zero
    lw $t0, 0x10($sp)
    addu $s6, $a0, $zero
    sw $v1, 0x28($sp)
    sw $t0, 0x30($sp)
.L800A1BE0:
    lh $v0, 0x14($s3)
    addiu $s0, $s0, 0xC
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, 0x4($s3)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sltu $v1, $s0, $v1
    bne $v1, $zero, .L800A1B48
     addu $a0, $s0, $zero
.L800A1C08:
    beq $s2, $zero, .L800A1C8C
     nop
    beq $s1, $zero, .L800A1C6C
     nop
    beq $s5, $zero, .L800A1C6C
     nop
    addiu $s0, $s1, 0x20
    sltu $v0, $s0, $s1
    bne $v0, $zero, .L800A1C50
     nop
.L800A1C30:
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    sw $v0, 0x8($s0)
    sw $v1, 0xC($s0)
    addiu $s0, $s0, -0x8
    sltu $v0, $s0, $s1
    beq $v0, $zero, .L800A1C30
     nop
.L800A1C50:
    sw $s5, 0x0($s1)
    lhu $v0, 0x10($s3)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x12($s3)
    nop
    sh $v0, 0x6($s1)
.L800A1C6C:
    lbu $t1, 0x20($sp)
    addu $a0, $s6, $zero
    jal CanModelStandOnGround
     addu $a1, $t1, $zero
    bne $v0, $zero, .L800A1C8C
     nop
    addu $s5, $zero, $zero
    addu $s2, $zero, $zero
.L800A1C8C:
    lw $t0, 0x74($sp)
    nop
    beq $t0, $zero, .L800A1CA0
     nop
    sh $s6, 0x0($t0)
.L800A1CA0:
    lw $t1, 0x18($sp)
    nop
    beq $t1, $zero, .L800A1CBC
     nop
    lhu $t0, 0x30($sp)
    nop
    sh $t0, 0x0($t1)
.L800A1CBC:
    lw $t1, 0x70($sp)
    nop
    beq $t1, $zero, .L800A1CD0
     slt $v0, $zero, $s2
    sw $s5, 0x0($t1)
.L800A1CD0:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
