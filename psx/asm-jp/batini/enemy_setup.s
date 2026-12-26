# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B1E0C SetupEnemyActors
# WHAT IT DOES: Fills the battle records of the enemies from the scene.
# HOW: Clears what their scripts and timers keep. Each filled place gives the number of a kind of enemy, which
#      is looked up among the scene's three. Enemies of one kind are counted, so that names can be told apart
#      by a letter. The list a manipulated enemy shows gets its three attacks.
# Entry: nothing. Exit: nothing.
.section .text.SetupEnemyActors, "ax", @progbits
.globl SetupEnemyActors
SetupEnemyActors:
    addiu $sp, $sp, -0x30
    ori $t3, $zero, 0x2
    lui $v0, %hi(D_800F81D2)
    addiu $v0, $v0, %lo(D_800F81D2)
    sw $fp, 0x28($sp)
    sw $s7, 0x24($sp)
    sw $s6, 0x20($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lui $at, %hi(enemyActorMask)
    sh $zero, %lo(enemyActorMask)($at)
.L801B1E48:
    sb $zero, 0x0($v0)
    addiu $t3, $t3, -0x1
    bgez $t3, .L801B1E48
     addiu $v0, $v0, -0x1
    addu $t3, $zero, $zero
    lui $v1, %hi(D_800F8DEC)
    addiu $v1, $v1, %lo(D_800F8DEC)
.L801B1E64:
    ori $a2, $zero, 0x1F
    addiu $v0, $v1, 0x7C
.L801B1E6C:
    sw $zero, 0x0($v0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L801B1E6C
     addiu $v0, $v0, -0x4
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x6
    bne $v0, $zero, .L801B1E64
     addiu $v1, $v1, 0x80
    addu $t3, $zero, $zero
    ori $t7, $zero, 0xFF
    lui $fp, %hi(D_800F68E8)
    addiu $fp, $fp, %lo(D_800F68E8)
    lui $s6, %hi(enemyCommandLists)
    addiu $s6, $s6, %lo(enemyCommandLists)
    ori $s5, $zero, 0x3
    addu $s0, $zero, $zero
    ori $s4, $zero, 0x4
    lui $s7, %hi(sceneView)
    addiu $s7, $s7, %lo(sceneView)
    addiu $t9, $s7, 0x4C
    addu $t8, $zero, $zero
    ori $s3, $zero, 0x20
    addu $s2, $zero, $zero
    addu $s1, $zero, $zero
.L801B1ECC:
    ori $a2, $zero, 0xF
    lui $v0, %hi(D_800F60C4)
    addiu $v0, $v0, %lo(D_800F60C4)
    addu $t4, $s1, $v0
    addiu $v1, $t4, 0xF
    lui $v0, %hi(D_800F897C)
    addiu $v0, $v0, %lo(D_800F897C)
    addu $a1, $s2, $v0
    lhu $a0, 0x0($t9)
    addiu $v0, $zero, -0x1
    sb $v0, 0x8($a1)
    ori $v0, $zero, 0xFFFF
    sh $v0, 0x24($a1)
    sw $zero, 0x4($a1)
    sw $zero, 0x0($a1)
    sb $t7, 0x4F($a1)
    lui $at, %hi(D_800F6F30)
    addu $at, $at, $s3
    sb $t7, %lo(D_800F6F30)($at)
.L801B1F18:
    sb $zero, 0x10($v1)
    addiu $a2, $a2, -0x1
    bgez $a2, .L801B1F18
     addiu $v1, $v1, -0x1
    ori $a2, $zero, 0x7
    addiu $v0, $t4, 0x7
.L801B1F30:
    sb $zero, 0x20($v0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L801B1F30
     addiu $v0, $v0, -0x1
    sll $v0, $a0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801B2248
     nop
    sh $a0, 0x24($a1)
    addu $a2, $zero, $zero
    addu $a0, $v1, $zero
    addu $v1, $s7, $zero
.L801B1F64:
    lh $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L801B1F84
     nop
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L801B1F64
     addiu $v1, $v1, 0x2
.L801B1F84:
    addu $a0, $a2, $zero
    sll $v1, $a2, 16
    lui $at, %hi(D_800F81D0)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F81D0)($at)
    sra $v1, $v1, 16
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800F81D0)
    addu $at, $at, $a2
    sb $v0, %lo(D_800F81D0)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(D_800F6340)
    addiu $v1, $v1, %lo(D_800F6340)
    addu $a3, $v0, $v1
    sh $a0, 0x0($t9)
    sb $a0, 0x8($a1)
    lw $v0, 0xA4($a3)
    nop
    sw $v0, 0x30($a1)
    sw $v0, 0x2C($a1)
    lhu $v0, 0x9C($a3)
    nop
    sh $v0, 0x2A($a1)
    sh $v0, 0x28($a1)
    lbu $v0, 0x24($a3)
    nop
    sb $v0, 0xD($a1)
    lbu $v0, 0x26($a3)
    nop
    sb $v0, 0xE($a1)
    lbu $v0, 0x25($a3)
    nop
    sll $v0, $v0, 1
    sh $v0, 0x20($a1)
    lbu $v0, 0x27($a3)
    nop
    sll $v0, $v0, 1
    sh $v0, 0x22($a1)
    lbu $v0, 0x23($a3)
    nop
    sb $v0, 0xF($a1)
    lbu $v0, 0x21($a3)
    nop
    sb $v0, 0x14($a1)
    lbu $v0, 0x22($a3)
    nop
    sb $v0, 0x15($a1)
    lbu $v0, 0x20($a3)
    nop
    sb $v0, 0x9($a1)
    lbu $v0, 0xA2($a3)
    nop
    sb $v0, 0x12($a1)
    lw $v0, 0xAC($a3)
    nop
    sw $v0, 0x58($a1)
    lw $v1, 0xA8($a3)
    ori $v0, $zero, 0x1
    sb $v0, 0x11($a1)
    sw $v1, 0x5C($a1)
    sb $v0, 0x4C($a1)
    ori $v0, $zero, 0x2
    sb $v0, 0x56($a1)
    ori $v0, $zero, 0xFFFF
    sb $zero, 0x10($a1)
    sw $zero, 0x0($a1)
    sw $zero, 0x44($a1)
    sh $zero, 0x50($a1)
    sh $v0, 0x52($a1)
    lui $at, %hi(D_80163A60)
    addu $at, $at, $t8
    lw $v0, %lo(D_80163A60)($at)
    addu $a2, $zero, $zero
    andi $v0, $v0, 0x1F
    sw $v0, 0x4($a1)
    lui $at, %hi(D_80163A5C)
    addu $at, $at, $t8
    lhu $v0, %lo(D_80163A5C)($at)
    nop
    sb $v0, 0x4E($a1)
    sw $a3, 0x38($t4)
    sb $t7, 0xD($t4)
    sb $t7, 0xC($t4)
    sb $t7, 0xF($t4)
    lw $v0, 0xB0($a3)
    lui $a0, %hi(enemyActorMask)
    addiu $a0, $a0, %lo(enemyActorMask)
    nor $v0, $zero, $v0
    sw $v0, 0x34($t4)
    ori $v0, $zero, 0x1
    lhu $v1, 0x0($a0)
    sllv $v0, $v0, $s4
    or $v1, $v1, $v0
    sh $v1, 0x0($a0)
    blez $t3, .L801B2154
     sb $zero, 0xC($a1)
    lhu $a0, 0x24($a1)
    ori $v1, $zero, 0x1A0
.L801B211C:
    lui $at, %hi(D_800F8800)
    addu $at, $at, $v1
    lhu $v0, %lo(D_800F8800)($at)
    nop
    bne $v0, $a0, .L801B2144
     nop
    lbu $v0, 0xC($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0xC($a1)
.L801B2144:
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t3
    bne $v0, $zero, .L801B211C
     addiu $v1, $v1, 0x68
.L801B2154:
    ori $t6, $zero, 0x3
    addu $a2, $zero, $zero
    addu $t5, $s0, $zero
    addu $t2, $a3, $zero
    addu $t1, $zero, $zero
.L801B2168:
    addu $v0, $t1, $s6
    addu $t0, $t5, $v0
    lhu $v1, 0x94($t2)
    ori $v0, $zero, 0xFFFF
    sb $t7, 0x0($t0)
    sb $zero, 0x1($t0)
    sb $zero, 0x2($t0)
    andi $v1, $v1, 0xFFFF
    beq $v1, $v0, .L801B21EC
     sb $s5, 0x3($t0)
    addu $a1, $zero, $zero
    addu $a3, $zero, $zero
    addu $a0, $fp, $zero
.L801B219C:
    lhu $v0, 0x0($a0)
    nop
    bne $v0, $v1, .L801B21D8
     nop
    lui $at, %hi(D_800F6574)
    addu $at, $at, $a3
    lbu $v0, %lo(D_800F6574)($at)
    nop
    beq $v0, $zero, .L801B21C8
     nop
    xori $v0, $v0, 0x2
.L801B21C8:
    sb $a1, 0x0($t0)
    sb $v0, 0x2($t0)
    j .L801B21EC
     sb $zero, 0x3($t0)
.L801B21D8:
    addiu $a3, $a3, 0x1C
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x20
    bne $v0, $zero, .L801B219C
     addiu $a0, $a0, 0x2
.L801B21EC:
    addiu $t2, $t2, 0x2
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $t6
    bne $v0, $zero, .L801B2168
     addiu $t1, $t1, 0x6
    addu $a2, $t6, $zero
    slti $v0, $a2, 0x10
    beq $v0, $zero, .L801B2244
     sll $v0, $a2, 1
    addu $a0, $s0, $zero
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    addu $v1, $v0, $s6
.L801B2220:
    addu $v0, $a0, $v1
    addiu $a2, $a2, 0x1
    sb $t7, 0x0($v0)
    sb $zero, 0x1($v0)
    sb $zero, 0x2($v0)
    sb $s5, 0x3($v0)
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L801B2220
     addiu $v1, $v1, 0x6
.L801B2244:
    sb $zero, 0x29($t4)
.L801B2248:
    addiu $s0, $s0, 0x60
    addiu $s4, $s4, 0x1
    addiu $t9, $t9, 0x10
    addiu $t8, $t8, 0x10
    addiu $s3, $s3, 0x8
    addiu $s2, $s2, 0x68
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x6
    bne $v0, $zero, .L801B1ECC
     addiu $s1, $s1, 0x44
    addu $t3, $zero, $zero
    ori $a1, $zero, 0x1A0
    ori $a0, $zero, 0x110
    ori $v1, $zero, 0x40
.L801B2280:
    lui $at, %hi(D_80163A14)
    addu $at, $at, $v1
    lh $v0, %lo(D_80163A14)($at)
    lui $at, %hi(D_800F81D0)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F81D0)($at)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L801B22C0
     nop
    lui $at, %hi(D_800F87E8)
    addu $at, $at, $a1
    lbu $v0, %lo(D_800F87E8)($at)
    lui $at, %hi(D_800F5FC3)
    addu $at, $at, $a0
    sb $v0, %lo(D_800F5FC3)($at)
.L801B22C0:
    addiu $a1, $a1, 0x68
    addiu $a0, $a0, 0x44
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x6
    bne $v0, $zero, .L801B2280
     addiu $v1, $v1, 0x10
    lw $fp, 0x28($sp)
    lw $s7, 0x24($sp)
    lw $s6, 0x20($sp)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine batini 801B2308 RunEnemyStartScripts
# WHAT IT DOES: Runs the start scripts of the enemies and keeps what they have changed.
# HOW: The flags, the standing animation and the statuses go to the places the drawing part reads.
# Entry: nothing. Exit: nothing.
.section .text.RunEnemyStartScripts, "ax", @progbits
.globl RunEnemyStartScripts
RunEnemyStartScripts:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x1C($sp)
.L801B2328:
    lui $at, %hi(D_80163A54)
    addu $at, $at, $s1
    lh $v0, %lo(D_80163A54)($at)
    nop
    beq $v0, $s2, .L801B234C
     addiu $a0, $s0, 0x4
    addu $a1, $zero, $zero
    jal RunActorAiScript
     addu $a2, $zero, $zero
.L801B234C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L801B2328
     addiu $s1, $s1, 0x10
    addu $s0, $zero, $zero
    ori $a0, $zero, 0x40
    ori $v1, $zero, 0x1A0
.L801B2368:
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F87E0)($at)
    lui $at, %hi(D_80163A20)
    addu $at, $at, $a0
    sw $v0, %lo(D_80163A20)($at)
    lui $at, %hi(D_800F87EC)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F87EC)($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_80163AB5)
    addu $at, $at, $a0
    sb $v0, %lo(D_80163AB5)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v0, %lo(actorValues)($at)
    addiu $a0, $a0, 0x10
    lui $at, %hi(D_800F8820)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F8820)($at)
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L801B2368
     addiu $v1, $v1, 0x68
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
