# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A6C3C TestWorldProbes
# WHAT IT DOES: Looks for ground at those of the tried places that lie in one mesh.
# HOW: Goes through eight tries of five places. When GetWorldDismountStep gives 2 and IsPlayerOnChocobo agrees, the ground found
#      must also be less than 200 above or below the player. It ends at once when all five of the first try have
#      ground.
# Entry: the mesh, the tries, and the mesh's column and row. Exit: the first place that waits for another mesh, or
#        NULL.
.section .text.TestWorldProbes, "ax", @progbits
.globl TestWorldProbes
TestWorldProbes:
    addiu $sp, $sp, -0x78
    sw $s7, 0x6C($sp)
    addu $s7, $a0, $zero
    sw $s2, 0x58($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x5C($sp)
    addu $s3, $a3, $zero
    sw $s6, 0x68($sp)
    addu $s6, $zero, $zero
    addiu $a0, $sp, 0x20
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    jal GetPlayerEntityPosition
     sw $a1, 0x30($sp)
    jal GetPlayerGroundCache
     addu $s0, $s2, $zero
    jal GetActiveEntityModel
     sw $v0, 0x40($sp)
    jal GetWorldDismountStep
     sw $v0, 0x38($sp)
    addu $s1, $s3, $zero
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A6E34
     addu $s4, $zero, $zero
    jal IsPlayerOnChocobo
     nop
    beq $v0, $zero, .L800A6E34
     sll $v0, $s2, 16
    sra $s5, $v0, 16
    sll $fp, $s3, 16
    lw $s2, 0x30($sp)
    addu $s3, $zero, $zero
.L800A6CCC:
    lw $t0, 0x30($sp)
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800A6DBC
     addu $s1, $t0, $s3
    sra $s4, $fp, 16
    addu $s0, $s1, $zero
.L800A6CE4:
    lh $v1, 0x24($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A6DA8
     nop
    lh $v0, 0x20($s0)
    nop
    bne $v0, $s5, .L800A6D9C
     nop
    lh $v0, 0x22($s0)
    nop
    bne $v0, $s4, .L800A6D9C
     addu $a0, $s7, $zero
    lw $a2, 0x40($sp)
    addiu $a1, $s1, 0x10
    sw $s7, 0x18($s0)
    lhu $v0, 0x24($sp)
    addiu $a3, $s1, 0x28
    sh $v0, 0x28($s0)
    addiu $v0, $s1, 0x1C
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x2A
    sw $v0, 0x14($sp)
    lbu $v0, 0x38($sp)
    jal FindWorldGround
     sw $v0, 0x18($sp)
    beq $v0, $zero, .L800A6D94
     ori $v0, $zero, 0x3
    lh $a0, 0x28($s0)
    lw $v1, 0x24($sp)
    nop
    subu $v0, $a0, $v1
    blez $v0, .L800A6D78
     slti $v0, $v0, 0xC8
    bne $v0, $zero, .L800A6D88
     ori $v0, $zero, 0x2
    j .L800A6D94
     ori $v0, $zero, 0x3
.L800A6D78:
    subu $v0, $v1, $a0
    slti $v0, $v0, 0xC8
    beq $v0, $zero, .L800A6D90
     ori $v0, $zero, 0x2
.L800A6D88:
    j .L800A6DA8
     sh $v0, 0x24($s0)
.L800A6D90:
    ori $v0, $zero, 0x3
.L800A6D94:
    j .L800A6DA8
     sh $v0, 0x24($s0)
.L800A6D9C:
    bne $s6, $zero, .L800A6DA8
     nop
    addu $s6, $s0, $zero
.L800A6DA8:
    addiu $s1, $s1, 0x30
    addiu $v0, $s2, 0xF0
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800A6CE4
     addiu $s0, $s0, 0x30
.L800A6DBC:
    lh $v1, 0x24($s2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A6E0C
     addu $a0, $zero, $zero
    lh $v0, 0x54($s2)
    nop
    bne $v0, $v1, .L800A6E0C
     nop
    lh $v1, 0x84($s2)
    nop
    bne $v1, $v0, .L800A6E0C
     nop
    lh $v0, 0xB4($s2)
    nop
    bne $v0, $v1, .L800A6E0C
     nop
    lh $v0, 0xE4($s2)
    nop
    xori $v0, $v0, 0x2
    sltiu $a0, $v0, 0x1
.L800A6E0C:
    bne $s3, $zero, .L800A6E1C
     nop
    bne $a0, $zero, .L800A6F8C
     addu $v0, $s6, $zero
.L800A6E1C:
    addiu $s3, $s3, 0xF0
    slti $v0, $s3, 0x780
    bne $v0, $zero, .L800A6CCC
     addiu $s2, $s2, 0xF0
    j .L800A6F8C
     addu $v0, $s6, $zero
.L800A6E34:
    sll $v0, $s0, 16
    sra $fp, $v0, 16
    sll $s1, $s1, 16
    sll $v0, $s4, 4
    subu $v0, $v0, $s4
    sll $v0, $v0, 4
    lw $t0, 0x30($sp)
    addu $s3, $v0, $zero
    sw $s1, 0x48($sp)
    addu $s2, $v0, $t0
.L800A6E5C:
    lw $t0, 0x30($sp)
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800A6F18
     addu $s1, $t0, $s3
    lw $t0, 0x48($sp)
    addiu $s4, $s2, 0xF0
    addu $s0, $s1, $zero
    sra $s5, $t0, 16
.L800A6E7C:
    lh $v1, 0x24($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A6F08
     nop
    lh $v0, 0x20($s0)
    nop
    bne $v0, $fp, .L800A6EFC
     nop
    lh $v0, 0x22($s0)
    nop
    bne $v0, $s5, .L800A6EFC
     addu $a0, $s7, $zero
    lw $a2, 0x40($sp)
    addiu $a1, $s1, 0x10
    sw $s7, 0x18($s0)
    lhu $v0, 0x24($sp)
    addiu $a3, $s1, 0x28
    sh $v0, 0x28($s0)
    addiu $v0, $s1, 0x1C
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x2A
    sw $v0, 0x14($sp)
    lbu $v0, 0x38($sp)
    jal FindWorldGround
     sw $v0, 0x18($sp)
    beq $v0, $zero, .L800A6EF0
     ori $v0, $zero, 0x2
    j .L800A6F08
     sh $v0, 0x24($s0)
.L800A6EF0:
    ori $v0, $zero, 0x3
    j .L800A6F08
     sh $v0, 0x24($s0)
.L800A6EFC:
    bne $s6, $zero, .L800A6F08
     nop
    addu $s6, $s0, $zero
.L800A6F08:
    addiu $s1, $s1, 0x30
    sltu $v0, $s1, $s4
    bne $v0, $zero, .L800A6E7C
     addiu $s0, $s0, 0x30
.L800A6F18:
    lh $v1, 0x24($s2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A6F68
     addu $a0, $zero, $zero
    lh $v0, 0x54($s2)
    nop
    bne $v0, $v1, .L800A6F68
     nop
    lh $v1, 0x84($s2)
    nop
    bne $v1, $v0, .L800A6F68
     nop
    lh $v0, 0xB4($s2)
    nop
    bne $v0, $v1, .L800A6F68
     nop
    lh $v0, 0xE4($s2)
    nop
    xori $v0, $v0, 0x2
    sltiu $a0, $v0, 0x1
.L800A6F68:
    bne $s3, $zero, .L800A6F78
     nop
    bne $a0, $zero, .L800A6F8C
     addu $v0, $s6, $zero
.L800A6F78:
    addiu $s3, $s3, 0xF0
    slti $v0, $s3, 0x780
    bne $v0, $zero, .L800A6E5C
     addiu $s2, $s2, 0xF0
    addu $v0, $s6, $zero
.L800A6F8C:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine world 800A6FC0 SetWorldProbe
# WHAT IT DOES: Sets the five places of a try up.
# HOW: Turns the step and adds it to where the player is, which the geometry processor does with the matrix's
#      translation. The other four places lie to the west, east, north and south of that.
# Entry: the five places, the step, the turn, and how far out the four lie. Exit: all five wait for their mesh.
.section .text.SetWorldProbe, "ax", @progbits
.globl SetWorldProbe
SetWorldProbe:
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x44($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x4C($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x48($sp)
    addu $s2, $a3, $zero
    addu $a0, $s3, $zero
    sw $ra, 0x50($sp)
    jal RotMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addu $t4, $s1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $sp, 0x30
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a0, 0x38($sp)
    lw $a1, 0x3C($sp)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    sw $a1, 0xC($s0)
    addu $a0, $s0, $zero
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x20
    jal GetWorldMeshPlace
     addiu $a3, $s0, 0x22
    addiu $a0, $s0, 0x30
    addiu $a1, $s0, 0x40
    ori $s1, $zero, 0x1
    sh $s1, 0x24($s0)
    sh $zero, 0x28($s0)
    sw $zero, 0x1C($s0)
    lhu $v0, 0x2($s3)
    addiu $a2, $s0, 0x50
    sh $v0, 0x26($s0)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a3, 0x38($sp)
    lw $t0, 0x3C($sp)
    sw $v0, 0x30($s0)
    sw $v1, 0x34($s0)
    sw $a3, 0x38($s0)
    sw $t0, 0x3C($s0)
    lw $v0, 0x30($s0)
    addiu $a3, $s0, 0x52
    subu $v0, $v0, $s2
    jal GetWorldMeshPlace
     sw $v0, 0x30($s0)
    addiu $a0, $s0, 0x60
    addiu $a1, $s0, 0x70
    sh $s1, 0x54($s0)
    sh $zero, 0x58($s0)
    sw $zero, 0x4C($s0)
    lhu $v0, 0x2($s3)
    addiu $a2, $s0, 0x80
    sh $v0, 0x56($s0)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a3, 0x38($sp)
    lw $t0, 0x3C($sp)
    sw $v0, 0x60($s0)
    sw $v1, 0x64($s0)
    sw $a3, 0x68($s0)
    sw $t0, 0x6C($s0)
    lw $v0, 0x60($s0)
    addiu $a3, $s0, 0x82
    addu $v0, $s2, $v0
    jal GetWorldMeshPlace
     sw $v0, 0x60($s0)
    addiu $a0, $s0, 0x90
    addiu $a1, $s0, 0xA0
    sh $s1, 0x84($s0)
    sh $zero, 0x88($s0)
    sw $zero, 0x7C($s0)
    lhu $v0, 0x2($s3)
    addiu $a2, $s0, 0xB0
    sh $v0, 0x86($s0)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a3, 0x38($sp)
    lw $t0, 0x3C($sp)
    sw $v0, 0x90($s0)
    sw $v1, 0x94($s0)
    sw $a3, 0x98($s0)
    sw $t0, 0x9C($s0)
    lw $v0, 0x98($s0)
    addiu $a3, $s0, 0xB2
    subu $v0, $v0, $s2
    jal GetWorldMeshPlace
     sw $v0, 0x98($s0)
    addiu $a0, $s0, 0xC0
    addiu $a1, $s0, 0xD0
    sh $s1, 0xB4($s0)
    sh $zero, 0xB8($s0)
    sw $zero, 0xAC($s0)
    lhu $v0, 0x2($s3)
    addiu $a2, $s0, 0xE0
    sh $v0, 0xB6($s0)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a3, 0x38($sp)
    lw $t0, 0x3C($sp)
    sw $v0, 0xC0($s0)
    sw $v1, 0xC4($s0)
    sw $a3, 0xC8($s0)
    sw $t0, 0xCC($s0)
    lw $v0, 0xC8($s0)
    addiu $a3, $s0, 0xE2
    addu $s2, $s2, $v0
    jal GetWorldMeshPlace
     sw $s2, 0xC8($s0)
    sh $s1, 0xE4($s0)
    sh $zero, 0xE8($s0)
    sw $zero, 0xDC($s0)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, 0xE6($s0)
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine world 800A71E8 DrawWorldGround
# WHAT IT DOES: Draws the meshes in view and finds the ground at the place the player goes to.
# HOW: Makes two halves of eight tries. A list of up to 10 places starts with the first: the mesh of each is drawn,
#      the tried places in it are searched, and one that lies in another mesh joins the list. The first try
#      with ground at all five places is the player's new place. The other half counts only after 8 frames
#      without a way, and is the first one from then on. After that the other meshes in view are drawn.
#      Meshes that were drawn come to the front of the ready ones, so that they are kept.
# Entry: where the player is, the place the meshes lie round, where the player wants to go, and the angle of the view.
# Exit: nothing.
.section .text.DrawWorldGround, "ax", @progbits
.globl DrawWorldGround
DrawWorldGround:
    addiu $sp, $sp, -0x1068
    addu $t0, $a0, $zero
    sw $fp, 0x1060($sp)
    addu $fp, $a1, $zero
    sw $s7, 0x105C($sp)
    addu $s7, $zero, $zero
    sw $s5, 0x1054($sp)
    addu $s5, $zero, $zero
    sw $s4, 0x1050($sp)
    addu $s4, $zero, $zero
    lui $v0, 0xFFFD
    sw $ra, 0x1064($sp)
    sw $s6, 0x1058($sp)
    sw $s3, 0x104C($sp)
    sw $s2, 0x1048($sp)
    sw $s1, 0x1044($sp)
    sw $s0, 0x1040($sp)
    sh $zero, 0xF42($sp)
    lw $a0, 0x0($a2)
    lw $v1, 0x0($t0)
    ori $v0, $v0, 0xC000
    lui $at, %hi(world_ground_is_searched)
    sw $zero, %lo(world_ground_is_searched)($at)
    subu $s0, $a0, $v1
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800A725C
     sh $a3, 0x1010($sp)
    j .L800A7270
     lui $v0, 0x4
.L800A725C:
    lui $v0, 0x2
    ori $v0, $v0, 0x3FFF
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800A7278
     lui $v0, 0xFFFB
.L800A7270:
    ori $v0, $v0, 0x8000
    addu $s0, $s0, $v0
.L800A7278:
    lui $v0, 0xFFFE
    sh $s0, 0xF40($sp)
    lw $a0, 0x8($a2)
    lw $v1, 0x8($t0)
    ori $v0, $v0, 0x4000
    subu $s0, $a0, $v1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A72B0
     lui $v0, 0x3
    lui $v0, 0x1
    ori $v0, $v0, 0xBFFF
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800A72B8
     lui $v0, 0xFFFC
.L800A72B0:
    ori $v0, $v0, 0x8000
    addu $s0, $s0, $v0
.L800A72B8:
    addiu $a0, $sp, 0xF78
    addu $a1, $t0, $zero
    jal TransMatrix
     sh $s0, 0xF44($sp)
    addu $a0, $fp, $zero
    addiu $a1, $sp, 0xF58
    addiu $a2, $sp, 0x1000
    addiu $a3, $sp, 0x1002
    sh $zero, 0xF4C($sp)
    jal GetWorldMeshPlace
     sh $zero, 0xF48($sp)
    addu $a0, $fp, $zero
    jal MoveWorldViewCentre
     addu $a1, $zero, $zero
    addiu $s0, $sp, 0xF68
    jal GetWorldViewCentre
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0xF60
    addiu $a2, $sp, 0x1004
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x1006
    lh $v1, 0x1004($sp)
    lh $v0, 0x1000($sp)
    addu $a0, $v1, $zero
    subu $v1, $v1, $v0
    slti $v0, $v1, 0x13
    bne $v0, $zero, .L800A7334
     slti $v0, $v1, -0x12
    j .L800A733C
     addiu $v0, $a0, -0x24
.L800A7334:
    beq $v0, $zero, .L800A7340
     addiu $v0, $a0, 0x24
.L800A733C:
    sh $v0, 0x1004($sp)
.L800A7340:
    lh $v1, 0x1006($sp)
    lh $v0, 0x1002($sp)
    addu $a0, $v1, $zero
    subu $v1, $v1, $v0
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L800A7364
     slti $v0, $v1, -0xE
    j .L800A736C
     addiu $v0, $a0, -0x1C
.L800A7364:
    beq $v0, $zero, .L800A7370
     addiu $v0, $a0, 0x1C
.L800A736C:
    sh $v0, 0x1006($sp)
.L800A7370:
    lh $a0, 0x1004($sp)
    lh $v1, 0x1000($sp)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A7394
     nop
    lhu $v0, 0xF60($sp)
    j .L800A73AC
     addiu $v0, $v0, 0x2000
.L800A7394:
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A73B0
     nop
    lhu $v0, 0xF60($sp)
    nop
    addiu $v0, $v0, -0x2000
.L800A73AC:
    sh $v0, 0xF60($sp)
.L800A73B0:
    lh $a0, 0x1006($sp)
    lh $v1, 0x1002($sp)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A73D4
     nop
    lhu $v0, 0xF64($sp)
    j .L800A73EC
     addiu $v0, $v0, 0x2000
.L800A73D4:
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A73F0
     nop
    lhu $v0, 0xF64($sp)
    nop
    addiu $v0, $v0, -0x2000
.L800A73EC:
    sh $v0, 0xF64($sp)
.L800A73F0:
    sh $zero, 0xF4A($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0xF78
    jal GetPlayerEntityModel
     ori $s0, $zero, 0xC8
    ori $v1, $zero, 0x5
    bne $v0, $v1, .L800A7414
     addu $a0, $zero, $zero
    ori $s0, $zero, 0x15E
.L800A7414:
    lui $v1, %hi(world_place_check)
    lw $v1, %lo(world_place_check)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A743C
     nop
    lui $v0, %hi(world_wide_tries)
    lw $v0, %lo(world_wide_tries)($v0)
    nop
    beq $v0, $zero, .L800A7444
     addiu $s1, $sp, 0x18
.L800A743C:
    ori $a0, $zero, 0x1
    addiu $s1, $sp, 0x18
.L800A7444:
    ori $v0, $zero, 0x500
    sllv $v0, $v0, $a0
    sra $s2, $v0, 3
    addiu $v1, $sp, 0x798
    sltu $v0, $s1, $v1
    beq $v0, $zero, .L800A7490
     addu $a0, $s1, $zero
    addu $s3, $v1, $zero
.L800A7464:
    addiu $a1, $sp, 0xF40
    addiu $a2, $sp, 0xF48
    jal SetWorldProbe
     addu $a3, $s0, $zero
    lhu $v0, 0xF4A($sp)
    addiu $s1, $s1, 0xF0
    addu $v0, $v0, $s2
    sh $v0, 0xF4A($sp)
    sltu $v0, $s1, $s3
    bne $v0, $zero, .L800A7464
     addu $a0, $s1, $zero
.L800A7490:
    addiu $s1, $sp, 0x798
    addiu $v1, $sp, 0xF18
    sltu $v0, $s1, $v1
    beq $v0, $zero, .L800A74D8
     sh $zero, 0xF4A($sp)
    addu $s3, $v1, $zero
    addu $a0, $s1, $zero
.L800A74AC:
    addiu $a1, $sp, 0xF40
    addiu $a2, $sp, 0xF48
    jal SetWorldProbe
     addu $a3, $s0, $zero
    lhu $v0, 0xF4A($sp)
    addiu $s1, $s1, 0xF0
    subu $v0, $v0, $s2
    sh $v0, 0xF4A($sp)
    sltu $v0, $s1, $s3
    bne $v0, $zero, .L800A74AC
     addu $a0, $s1, $zero
.L800A74D8:
    addiu $v0, $sp, 0x18
    sw $v0, 0xF18($sp)
    addiu $s2, $sp, 0xF1C
    addiu $s3, $sp, 0xF18
    sltu $v0, $s3, $s2
    beq $v0, $zero, .L800A788C
     nop
    ori $s6, $zero, 0x1
.L800A74F8:
    lw $v0, 0x0($s3)
    nop
    lhu $v0, 0x20($v0)
    nop
    sh $v0, 0x1004($sp)
    lw $v0, 0x0($s3)
    nop
    lhu $v0, 0x22($v0)
    nop
    sh $v0, 0x1006($sp)
    addiu $v0, $sp, 0xF18
    bne $s3, $v0, .L800A7534
     addu $s1, $zero, $zero
    jal ShowPlayerEntity
     nop
.L800A7534:
    lui $s0, %hi(ready_meshes)
    lw $s0, %lo(ready_meshes)($s0)
    nop
    beq $s0, $zero, .L800A758C
     addiu $s3, $s3, 0x4
    lh $a0, 0x1004($sp)
    lh $v1, 0x1006($sp)
.L800A7550:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $a0, .L800A7570
     nop
    lh $v0, 0x12($s0)
    nop
    beq $v0, $v1, .L800A7584
     nop
.L800A7570:
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A7550
     nop
.L800A7584:
    bne $s0, $zero, .L800A759C
     nop
.L800A758C:
    jal HidePlayerEntity
     nop
    j .L800A7C30
     nop
.L800A759C:
    beq $s1, $zero, .L800A75B0
     nop
    lw $v0, 0x0($s0)
    j .L800A75C0
     sw $v0, 0x0($s1)
.L800A75B0:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(ready_meshes)
    sw $v0, %lo(ready_meshes)($at)
.L800A75C0:
    bne $s5, $zero, .L800A75D0
     sw $zero, 0x0($s0)
    addu $s5, $s0, $zero
    addu $s4, $s5, $zero
.L800A75D0:
    bne $s4, $zero, .L800A75E0
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x11
.L800A75E0:
    sw $s0, 0x0($s4)
    addu $s4, $s0, $zero
    addu $a0, $s4, $zero
    addiu $a3, $sp, 0x1008
    lh $a1, 0x1000($sp)
    lh $a2, 0x1002($sp)
    addiu $v0, $sp, 0x100A
    jal GetWorldMeshOffset
     sw $v0, 0x10($sp)
    addiu $a0, $sp, 0xF50
    lhu $v0, 0x1008($sp)
    lhu $a1, 0xF60($sp)
    lhu $v1, 0xF62($sp)
    sll $v0, $v0, 13
    subu $v0, $v0, $a1
    sh $v0, 0xF50($sp)
    lhu $v0, 0x100A($sp)
    subu $v1, $zero, $v1
    sh $v1, 0xF52($sp)
    lhu $v1, 0xF64($sp)
    sll $v0, $v0, 13
    subu $v0, $v0, $v1
    jal SetWorldPointMatrix
     sh $v0, 0xF54($sp)
    jal GetWorldCurveStart
     nop
    lw $a0, 0x8($s4)
    jal BendWorldBlock
     addu $a1, $v0, $zero
    jal ReadRotMatrix
     addiu $a0, $sp, 0xF78
    addiu $v0, $sp, 0xF1C
    bne $s3, $v0, .L800A767C
     addu $a0, $s4, $zero
    lh $a0, 0x1000($sp)
    lh $a1, 0x1002($sp)
    jal SwingRopeBridge
     nop
    addu $a0, $s4, $zero
.L800A767C:
    lh $a2, 0x1004($sp)
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    lh $a3, 0x1006($sp)
    sll $a1, $v0, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 7
    addiu $v0, $sp, 0x18
    jal TestWorldProbes
     addu $a1, $v0, $a1
    addu $a0, $v0, $zero
    beq $a0, $zero, .L800A7710
     sltu $v0, $s3, $s2
    beq $v0, $zero, .L800A76EC
     addu $v1, $s3, $zero
    lw $a1, 0x20($a0)
.L800A76BC:
    lw $v0, 0x0($v1)
    nop
    lw $v0, 0x20($v0)
    nop
    beq $v0, $a1, .L800A76E4
     sltu $v0, $v1, $s2
    addiu $v1, $v1, 0x4
    sltu $v0, $v1, $s2
    bne $v0, $zero, .L800A76BC
     nop
.L800A76E4:
    bne $v0, $zero, .L800A7710
     nop
.L800A76EC:
    addiu $v0, $sp, 0xF40
    sltu $v0, $s2, $v0
    beq $v0, $zero, .L800A7708
     nop
    sw $a0, 0x0($s2)
    j .L800A7710
     addiu $s2, $s2, 0x4
.L800A7708:
    jal ReportWorldError
     ori $a0, $zero, 0x14
.L800A7710:
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    nop
    bne $v0, $zero, .L800A7728
     addiu $a1, $sp, 0x18
    addiu $a1, $sp, 0x798
.L800A7728:
    lh $a2, 0x1004($sp)
    lh $a3, 0x1006($sp)
    jal TestWorldProbes
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    beq $a0, $zero, .L800A77A4
     sltu $v0, $s3, $s2
    beq $v0, $zero, .L800A7780
     addu $v1, $s3, $zero
    lw $a1, 0x20($a0)
.L800A7750:
    lw $v0, 0x0($v1)
    nop
    lw $v0, 0x20($v0)
    nop
    beq $v0, $a1, .L800A7778
     sltu $v0, $v1, $s2
    addiu $v1, $v1, 0x4
    sltu $v0, $v1, $s2
    bne $v0, $zero, .L800A7750
     nop
.L800A7778:
    bne $v0, $zero, .L800A77A8
     ori $v0, $zero, 0x1
.L800A7780:
    addiu $v0, $sp, 0xF40
    sltu $v0, $s2, $v0
    beq $v0, $zero, .L800A779C
     nop
    sw $a0, 0x0($s2)
    j .L800A77A4
     addiu $s2, $s2, 0x4
.L800A779C:
    jal ReportWorldError
     ori $a0, $zero, 0x15
.L800A77A4:
    ori $v0, $zero, 0x1
.L800A77A8:
    beq $v0, $zero, .L800A7830
     addiu $s1, $sp, 0x18
    addiu $a1, $sp, 0x108
    lhu $v0, 0x1006($sp)
    lh $t1, 0x1004($sp)
    sll $t2, $v0, 16
.L800A77C0:
    sltu $v0, $s1, $a1
    beq $v0, $zero, .L800A781C
     addu $a0, $s1, $zero
    sra $a3, $t2, 16
    ori $t0, $zero, 0x4
    addu $a2, $a1, $zero
    addiu $v1, $s1, 0x24
.L800A77DC:
    lh $v0, -0x4($v1)
    nop
    bne $v0, $t1, .L800A7810
     addiu $a0, $a0, 0x30
    lh $v0, -0x2($v1)
    nop
    bne $v0, $a3, .L800A7814
     sltu $v0, $a0, $a2
    lh $v0, 0x0($v1)
    nop
    bne $v0, $s6, .L800A7814
     sltu $v0, $a0, $a2
    sh $t0, 0x0($v1)
.L800A7810:
    sltu $v0, $a0, $a2
.L800A7814:
    bne $v0, $zero, .L800A77DC
     addiu $v1, $v1, 0x30
.L800A781C:
    addiu $s1, $s1, 0xF0
    addiu $v0, $sp, 0xF18
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800A77C0
     addiu $a1, $a1, 0xF0
.L800A7830:
    jal SetRotMatrix
     addiu $a0, $sp, 0xF78
    jal PlaceEntitiesOnMesh
     addu $a0, $s0, $zero
    jal SetWorldPointMatrix
     addiu $a0, $sp, 0xF50
    jal ProjectWorldBlock
     nop
    lh $a0, 0x14($s0)
    jal AllocWorldPrims
     nop
    addu $a3, $v0, $zero
    lw $a2, 0xC($s0)
    lh $v0, 0x14($s0)
    lw $a0, 0x4($s0)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWorldTriangles
     addu $a1, $a1, $a0
    sltu $v0, $s3, $s2
    bne $v0, $zero, .L800A74F8
     nop
.L800A788C:
    lui $v1, %hi(world_tries_half)
    lw $v1, %lo(world_tries_half)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    addiu $v1, $sp, 0x18
    addu $s1, $v1, $v0
    addiu $v1, $s1, 0x780
    sltu $v0, $s1, $v1
    beq $v0, $zero, .L800A7A00
     ori $a2, $zero, 0x2
    addu $a1, $v1, $zero
    addiu $a0, $s1, 0xE4
.L800A78C4:
    lh $v0, -0xC0($a0)
    nop
    bne $v0, $a2, .L800A7914
     nop
    lh $v1, -0x90($a0)
    nop
    bne $v1, $v0, .L800A7914
     nop
    lh $v0, -0x60($a0)
    nop
    bne $v0, $v1, .L800A7914
     nop
    lh $v1, -0x30($a0)
    nop
    bne $v1, $v0, .L800A7914
     nop
    lh $v0, 0x0($a0)
    nop
    beq $v0, $v1, .L800A7924
     nop
.L800A7914:
    addiu $s1, $s1, 0xF0
    sltu $v0, $s1, $a1
    bne $v0, $zero, .L800A78C4
     addiu $a0, $a0, 0xF0
.L800A7924:
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 7
    addu $v0, $sp, $v1
    addiu $v0, $v0, 0x798
    sltu $v0, $s1, $v0
    beq $v0, $zero, .L800A7A00
     nop
    lui $s0, %hi(world_player_place)
    addiu $s0, $s0, %lo(world_player_place)
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    sw $a1, 0xC($s0)
    lh $v0, 0x28($s1)
    nop
    lui $at, %hi(D_800E5700)
    sw $v0, %lo(D_800E5700)($at)
    lh $a0, 0x2A($s1)
    jal SetPlayerGroundInfo
     addu $s7, $s0, $zero
    jal MovePlayerEntitySmoothly
     addu $a0, $s0, $zero
    lui $v0, %hi(chocobo_path_is_asked)
    lw $v0, %lo(chocobo_path_is_asked)($v0)
    nop
    beq $v0, $zero, .L800A79C8
     nop
    lw $a0, 0x18($s1)
    lw $a1, 0x1C($s1)
    lui $at, %hi(chocobo_path_is_asked)
    sw $zero, %lo(chocobo_path_is_asked)($at)
    jal StartChocoboPath
     nop
.L800A79C8:
    lw $v0, 0x18($s1)
    lh $a0, 0x26($s1)
    lw $v1, 0x1C($s1)
    lw $a1, 0x1C($s1)
    lui $at, %hi(world_player_mesh)
    sw $v0, %lo(world_player_mesh)($at)
    lui $at, %hi(world_mesh_triangle)
    sw $v1, %lo(world_mesh_triangle)($at)
    lui $at, %hi(world_player_triangle)
    sw $a1, %lo(world_player_triangle)($at)
    jal EaseActiveTurnOffset
     nop
    j .L800A7BC4
     ori $a0, $zero, 0x1
.L800A7A00:
    lui $v0, %hi(world_frames_blocked)
    lw $v0, %lo(world_frames_blocked)($v0)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800A7BC4
     ori $a0, $zero, 0x1
    addiu $s1, $sp, 0x18
    lui $a0, %hi(world_tries_half)
    lw $a0, %lo(world_tries_half)($a0)
    nop
    bne $a0, $zero, .L800A7A34
     addu $v0, $s1, $zero
    addiu $s1, $sp, 0x798
.L800A7A34:
    beq $a0, $zero, .L800A7AB4
     addu $v1, $v0, $zero
.L800A7A3C:
    addiu $v0, $v1, 0x780
    sltu $v0, $s1, $v0
    beq $v0, $zero, .L800A7AC4
     nop
.L800A7A4C:
    lh $v1, 0x24($s1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A7A9C
     nop
    lh $v0, 0x54($s1)
    nop
    bne $v0, $v1, .L800A7A9C
     nop
    lh $v1, 0x84($s1)
    nop
    bne $v1, $v0, .L800A7A9C
     nop
    lh $a0, 0xB4($s1)
    nop
    bne $a0, $v1, .L800A7A9C
     nop
    lh $v0, 0xE4($s1)
    nop
    beq $v0, $a0, .L800A7AC4
     nop
.L800A7A9C:
    addiu $s1, $s1, 0xF0
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    nop
    bne $v0, $zero, .L800A7A3C
     addiu $v1, $sp, 0x18
.L800A7AB4:
    addiu $v0, $sp, 0xF18
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800A7A4C
     nop
.L800A7AC4:
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    nop
    bne $v0, $zero, .L800A7AF0
     addiu $v0, $sp, 0x798
    addiu $v0, $sp, 0xF18
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800A7AFC
     nop
    j .L800A7BC4
     ori $a0, $zero, 0x1
.L800A7AF0:
    sltu $v0, $s1, $v0
    beq $v0, $zero, .L800A7BC0
     nop
.L800A7AFC:
    lui $s0, %hi(world_player_place)
    addiu $s0, $s0, %lo(world_player_place)
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    sw $a1, 0xC($s0)
    lh $v0, 0x28($s1)
    nop
    lui $at, %hi(D_800E5700)
    sw $v0, %lo(D_800E5700)($at)
    lh $a0, 0x2A($s1)
    jal SetPlayerGroundInfo
     addu $s7, $s0, $zero
    jal MovePlayerEntitySmoothly
     addu $a0, $s0, $zero
    lui $v0, %hi(chocobo_path_is_asked)
    lw $v0, %lo(chocobo_path_is_asked)($v0)
    nop
    beq $v0, $zero, .L800A7B74
     nop
    lw $a0, 0x18($s1)
    lw $a1, 0x1C($s1)
    lui $at, %hi(chocobo_path_is_asked)
    sw $zero, %lo(chocobo_path_is_asked)($at)
    jal StartChocoboPath
     nop
.L800A7B74:
    lw $v0, 0x18($s1)
    lh $a0, 0x26($s1)
    lw $v1, 0x1C($s1)
    lw $a1, 0x1C($s1)
    lui $at, %hi(world_player_mesh)
    sw $v0, %lo(world_player_mesh)($at)
    lui $at, %hi(world_mesh_triangle)
    sw $v1, %lo(world_mesh_triangle)($at)
    lui $at, %hi(world_player_triangle)
    sw $a1, %lo(world_player_triangle)($at)
    jal EaseActiveTurnOffset
     nop
    lui $v0, %hi(world_tries_half)
    lw $v0, %lo(world_tries_half)($v0)
    lui $at, %hi(world_frames_blocked)
    sw $zero, %lo(world_frames_blocked)($at)
    sltiu $v0, $v0, 0x1
    lui $at, %hi(world_tries_half)
    sw $v0, %lo(world_tries_half)($at)
.L800A7BC0:
    ori $a0, $zero, 0x1
.L800A7BC4:
    lui $at, %hi(world_ground_is_searched)
    sw $a0, %lo(world_ground_is_searched)($at)
    beq $s7, $zero, .L800A7BF8
     ori $v0, $zero, 0x2
    lui $v0, %hi(world_place_check)
    lw $v0, %lo(world_place_check)($v0)
    nop
    beq $v0, $zero, .L800A7C14
     nop
    lui $at, %hi(world_place_check)
    sw $zero, %lo(world_place_check)($at)
    j .L800A7C14
     nop
.L800A7BF8:
    lui $v1, %hi(world_place_check)
    lw $v1, %lo(world_place_check)($v1)
    nop
    bne $v1, $v0, .L800A7C14
     nop
    lui $at, %hi(world_place_check)
    sw $a0, %lo(world_place_check)($at)
.L800A7C14:
    lui $v0, %hi(world_wide_tries)
    lw $v0, %lo(world_wide_tries)($v0)
    nop
    slt $v1, $zero, $v0
    subu $v0, $v0, $v1
    lui $at, %hi(world_wide_tries)
    sw $v0, %lo(world_wide_tries)($at)
.L800A7C30:
    bne $s7, $zero, .L800A7C60
     addu $s1, $zero, $zero
    jal RestorePlayerEntityPosition
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0xE
    bne $v0, $v1, .L800A7C64
     addu $a0, $fp, $zero
    ori $v0, $zero, 0x5
    lui $at, %hi(world_wide_tries)
    sw $v0, %lo(world_wide_tries)($at)
.L800A7C60:
    addu $a0, $fp, $zero
.L800A7C64:
    addiu $a1, $sp, 0xF58
    addiu $a2, $sp, 0x1004
    lui $v0, %hi(world_frames_blocked)
    lw $v0, %lo(world_frames_blocked)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(world_frames_blocked)
    sw $v0, %lo(world_frames_blocked)($at)
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x1006
    addu $a0, $fp, $zero
    lhu $t3, 0x1010($sp)
    addiu $a2, $sp, 0xF98
    sll $a1, $t3, 16
    jal FindVisibleWorldMeshes
     sra $a1, $a1, 16
    lui $s0, %hi(ready_meshes)
    lw $s0, %lo(ready_meshes)($s0)
    nop
    beq $s0, $zero, .L800A7E24
     addu $a0, $s0, $zero
    addiu $s3, $sp, 0xFC0
    addiu $s2, $sp, 0xF50
.L800A7CC0:
    addiu $a3, $sp, 0x1008
    lh $a1, 0x1004($sp)
    lh $a2, 0x1006($sp)
    addiu $v0, $sp, 0x100A
    jal GetWorldMeshOffset
     sw $v0, 0x10($sp)
    beq $v0, $zero, .L800A7E10
     nop
    lh $v0, 0x100A($sp)
    lh $a0, 0x1008($sp)
    addu $a2, $v0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s3, $v1
    sll $v0, $a0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x8($v0)
    nop
    beq $v0, $zero, .L800A7E10
     addu $v1, $a0, $zero
    addu $a0, $s2, $zero
    sll $v0, $v1, 13
    lhu $v1, 0xF62($sp)
    lhu $a1, 0xF60($sp)
    subu $v1, $zero, $v1
    sh $v1, 0xF52($sp)
    lhu $v1, 0xF64($sp)
    subu $v0, $v0, $a1
    sh $v0, 0xF50($sp)
    sll $v0, $a2, 13
    subu $v0, $v0, $v1
    jal SetWorldPointMatrix
     sh $v0, 0xF54($sp)
    jal GetWorldCurveStart
     nop
    lw $a0, 0x8($s0)
    jal BendWorldBlock
     addu $a1, $v0, $zero
    jal PlaceEntitiesOnMesh
     addu $a0, $s0, $zero
    jal SetWorldPointMatrix
     addu $a0, $s2, $zero
    jal ProjectWorldBlock
     nop
    lh $a0, 0x14($s0)
    jal AllocWorldPrims
     nop
    addu $a3, $v0, $zero
    lw $a2, 0xC($s0)
    lh $v0, 0x14($s0)
    lw $a0, 0x4($s0)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWorldTriangles
     addu $a1, $a1, $a0
    beq $s1, $zero, .L800A7DB8
     nop
    lw $v0, 0x0($s0)
    j .L800A7DC8
     sw $v0, 0x0($s1)
.L800A7DB8:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(ready_meshes)
    sw $v0, %lo(ready_meshes)($at)
.L800A7DC8:
    bne $s5, $zero, .L800A7DD8
     sw $zero, 0x0($s0)
    addu $s5, $s0, $zero
    addu $s4, $s5, $zero
.L800A7DD8:
    bne $s4, $zero, .L800A7DE8
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x13
.L800A7DE8:
    sw $s0, 0x0($s4)
    beq $s1, $zero, .L800A7E00
     addu $s4, $s0, $zero
    lw $s0, 0x0($s1)
    j .L800A7E18
     nop
.L800A7E00:
    lui $s0, %hi(ready_meshes)
    lw $s0, %lo(ready_meshes)($s0)
    j .L800A7E18
     nop
.L800A7E10:
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
.L800A7E18:
    nop
    bne $s0, $zero, .L800A7CC0
     addu $a0, $s0, $zero
.L800A7E24:
    beq $s5, $zero, .L800A7E48
     nop
    beq $s4, $zero, .L800A7E48
     nop
    lui $v0, %hi(ready_meshes)
    lw $v0, %lo(ready_meshes)($v0)
    lui $at, %hi(ready_meshes)
    sw $s5, %lo(ready_meshes)($at)
    sw $v0, 0x0($s4)
.L800A7E48:
    lw $ra, 0x1064($sp)
    lw $fp, 0x1060($sp)
    lw $s7, 0x105C($sp)
    lw $s6, 0x1058($sp)
    lw $s5, 0x1054($sp)
    lw $s4, 0x1050($sp)
    lw $s3, 0x104C($sp)
    lw $s2, 0x1048($sp)
    lw $s1, 0x1044($sp)
    lw $s0, 0x1040($sp)
    addiu $sp, $sp, 0x1068
    jr $ra
     nop
