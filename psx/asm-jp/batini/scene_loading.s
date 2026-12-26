# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B23E0 LoadBattleScene
# WHAT IT DOES: Reads the enemies and the place of a battle.
# HOW: A block of the file holds several packed scenes behind a table of where each begins. The scene is
#      unpacked on the stack and its parts are copied to their places. In the arena the place, the camera and
#      the running are set, and the enemies get twice their HP and a quarter more attack.
# Entry: the number of the battle, what to run while the disc is read. Exit: nothing.
.section .text.LoadBattleScene, "ax", @progbits
.globl LoadBattleScene
LoadBattleScene:
    addiu $sp, $sp, -0x1FB0
    sw $s4, 0x1FA0($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x1F98($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x1F90($sp)
    addu $s0, $s4, $zero
    sw $s5, 0x1FA4($sp)
    lui $s5, 0x801C
    sw $ra, 0x1FA8($sp)
    sw $s3, 0x1F9C($sp)
    bgez $s4, .L801B2418
     sw $s1, 0x1F94($sp)
    addiu $s0, $s4, 0x3
.L801B2418:
    sra $s0, $s0, 2
    jal FindSceneBlock
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x7
    jal BattleFileSector
     addu $s1, $v0, $zero
    sll $a0, $s1, 2
    addu $a0, $v0, $a0
    ori $a1, $zero, 0x2000
    lui $a2, 0x801C
    jal DiscRead
     addu $a3, $zero, $zero
    lui $at, %hi(sceneBlockStarts)
    addu $at, $at, $s1
    lbu $v0, %lo(sceneBlockStarts)($at)
    addu $a0, $s2, $zero
    jal DiscWait
     subu $s3, $s0, $v0
    sll $v0, $s3, 2
    addu $v0, $v0, $s5
    addiu $s2, $sp, 0x110
    lw $s3, 0x0($v0)
    addu $a1, $s2, $zero
    sll $a0, $s3, 2
    jal UnpackGzip
     addu $a0, $a0, $s5
    sll $s0, $s0, 2
    subu $s3, $s4, $s0
    lui $s1, %hi(sceneView)
    addiu $s1, $s1, %lo(sceneView)
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal CopyWords
     ori $a2, $zero, 0x8
    addiu $a0, $s1, 0x8
    sll $a1, $s3, 2
    addu $a1, $a1, $s3
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x8
    addu $a1, $s2, $a1
    jal CopyWords
     ori $a2, $zero, 0x14
    addiu $a0, $s1, 0x1C
    sll $s0, $s3, 1
    addu $s0, $s0, $s3
    sll $a1, $s0, 4
    addiu $a1, $a1, 0x58
    addu $a1, $s2, $a1
    jal CopyWords
     ori $a2, $zero, 0x30
    addiu $a0, $s1, 0x4C
    sll $s0, $s0, 5
    addiu $s0, $s0, 0x118
    addu $a1, $s2, $s0
    jal CopyWords
     ori $a2, $zero, 0x60
    lui $s0, %hi(D_800F6340)
    addiu $s0, $s0, %lo(D_800F6340)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x3A8
    jal CopyWords
     ori $a2, $zero, 0x228
    addiu $a0, $s0, 0x228
    addiu $a1, $sp, 0x5D0
    jal CopyWords
     ori $a2, $zero, 0x380
    addiu $a0, $s0, 0x5A8
    addiu $a1, $sp, 0x950
    jal CopyWords
     ori $a2, $zero, 0x40
    addiu $a0, $s0, 0x5E8
    addiu $a1, $sp, 0x990
    jal CopyWords
     ori $a2, $zero, 0x400
    addiu $a0, $s0, 0xC60
    addiu $a1, $sp, 0xD90
    jal CopyWords
     ori $a2, $zero, 0x200
    addiu $a0, $s0, 0xE60
    addiu $a1, $sp, 0xF90
    jal CopyWords
     ori $a2, $zero, 0x1000
    lui $v0, %hi(D_80163B66)
    lhu $v0, %lo(D_80163B66)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B25B0
     nop
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L801B25B0
     nop
    lui $v0, %hi(D_80163A22)
    lbu $v0, %lo(D_80163A22)($v0)
    nop
    bne $v0, $zero, .L801B25B8
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80163A22)
    sb $v0, %lo(D_80163A22)($at)
.L801B25B0:
    lui $v0, %hi(D_80163A22)
    lbu $v0, %lo(D_80163A22)($v0)
.L801B25B8:
    lui $v1, %hi(D_80163B66)
    lhu $v1, %lo(D_80163B66)($v1)
    lui $at, %hi(battleAttackTypes)
    addu $at, $at, $v0
    lbu $v0, %lo(battleAttackTypes)($at)
    lui $s0, %hi(D_800F81C4)
    addiu $s0, $s0, %lo(D_800F81C4)
    sh $v0, 0x0($s0)
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B2674
     addu $s3, $zero, $zero
    addiu $s2, $s0, -0x1E5E
    addiu $s1, $s0, -0x1E60
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    ori $v1, $zero, 0x25
    lui $at, %hi(battleSetup)
    sh $v1, %lo(battleSetup)($at)
    ori $v0, $v0, 0x4
    lui $at, %hi(D_80163A20)
    sh $v0, %lo(D_80163A20)($at)
    jal BattleRandomByte
     addiu $s0, $s0, -0x1DE0
    andi $v0, $v0, 0x3
    addiu $v0, $v0, 0x60
    lui $at, %hi(D_80163A23)
    sb $v0, %lo(D_80163A23)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80163A14)
    sh $v0, %lo(D_80163A14)($at)
.L801B2630:
    lw $v0, 0x0($s0)
    addiu $s3, $s3, 0x1
    sll $v0, $v0, 1
    sw $v0, 0x0($s0)
    lbu $a0, 0x0($s1)
    jal RaiseArenaEnemyStat
     addiu $s0, $s0, 0xB8
    sb $v0, 0x0($s1)
    lbu $a0, 0x0($s2)
    jal RaiseArenaEnemyStat
     addiu $s1, $s1, 0xB8
    sb $v0, 0x0($s2)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B2630
     addiu $s2, $s2, 0xB8
    j .L801B2698
     nop
.L801B2674:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801B2698
     nop
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    nop
    andi $v0, $v0, 0xFFFB
    lui $at, %hi(D_80163A20)
    sh $v0, %lo(D_80163A20)($at)
.L801B2698:
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L801B26C8
     nop
    lui $v0, %hi(D_80163B66)
    lhu $v0, %lo(D_80163B66)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(D_80163B66)
    sh $v0, %lo(D_80163B66)($at)
.L801B26C8:
    lui $v0, %hi(D_80163A14)
    lhu $v0, %lo(D_80163A14)($v0)
    lui $a0, %hi(D_800F81AE)
    addiu $a0, $a0, %lo(D_800F81AE)
    sh $v0, 0x0($a0)
    lui $v1, %hi(D_800F81C4)
    lhu $v1, %lo(D_800F81C4)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B26F8
     ori $v0, $zero, 0x3
    bne $v1, $v0, .L801B2700
     nop
.L801B26F8:
    ori $v0, $zero, 0x1
    sh $v0, 0x0($a0)
.L801B2700:
    lui $v0, %hi(D_800F81AE)
    lhu $v0, %lo(D_800F81AE)($v0)
    lui $at, %hi(D_800F81B2)
    sh $v0, %lo(D_800F81B2)($at)
    lw $ra, 0x1FA8($sp)
    lw $s5, 0x1FA4($sp)
    lw $s4, 0x1FA0($sp)
    lw $s3, 0x1F9C($sp)
    lw $s2, 0x1F98($sp)
    lw $s1, 0x1F94($sp)
    lw $s0, 0x1F90($sp)
    addiu $sp, $sp, 0x1FB0
    jr $ra
     nop

# @routine batini 801B2738 FindSceneBlock
# WHAT IT DOES: Finds the block of the scene file in which a scene stands.
# HOW: A table holds the first scene of each of the 64 blocks.
# Entry: the scene. Exit: the block.
.section .text.FindSceneBlock, "ax", @progbits
.globl FindSceneBlock
FindSceneBlock:
    ori $v1, $zero, 0x1
.L801B273C:
    lui $at, %hi(sceneBlockStarts)
    addu $at, $at, $v1
    lbu $v0, %lo(sceneBlockStarts)($at)
    nop
    slt $v0, $a0, $v0
    bne $v0, $zero, .L801B2768
     nop
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x40
    bne $v0, $zero, .L801B273C
     nop
.L801B2768:
    jr $ra
     addiu $v0, $v1, -0x1

# @routine batini 801B2770 RaiseArenaEnemyStat
# WHAT IT DOES: Raises an attack value of an enemy in the arena by a quarter.
# HOW: Not above 255.
# Entry: the value. Exit: the new one.
.section .text.RaiseArenaEnemyStat, "ax", @progbits
.globl RaiseArenaEnemyStat
RaiseArenaEnemyStat:
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a1
    sra $v1, $a1, 5
    subu $a0, $v1, $v0
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L801B27AC
     nop
    ori $a0, $zero, 0xFF
.L801B27AC:
    jr $ra
     addu $v0, $a0, $zero
