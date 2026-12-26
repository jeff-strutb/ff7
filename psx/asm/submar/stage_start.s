# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A4B50 LoadEnemyRoutes
# WHAT IT DOES: Makes the points of the enemies' routes ready.
# HOW: The places are given in cells. The number of the point that follows becomes its address; one above 128 stands
#      for the first point.
# Entry: the points. Exit: the points.
.section .text.LoadEnemyRoutes, "ax", @progbits
.globl LoadEnemyRoutes
LoadEnemyRoutes:
    lui $a3, %hi(enemy_route_points)
    addiu $a3, $a3, %lo(enemy_route_points)
    addiu $t0, $a3, 0x1000
    addiu $a1, $a0, 0x18
.L800A4B60:
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 18
    sw $v0, 0x0($a0)
    lw $a2, 0x0($a1)
    lw $v0, -0x14($a1)
    lw $v1, -0x10($a1)
    sll $v0, $v0, 18
    sll $v1, $v1, 18
    sw $v0, -0x14($a1)
    sltiu $v0, $a2, 0x81
    bne $v0, $zero, .L800A4B98
     sw $v1, -0x10($a1)
    addu $a2, $zero, $zero
.L800A4B98:
    sll $v0, $a2, 5
    addu $v0, $v0, $a3
    sw $v0, 0x0($a1)
    addiu $a0, $a0, 0x20
    sltu $v0, $a0, $t0
    bne $v0, $zero, .L800A4B60
     addiu $a1, $a1, 0x20
    jr $ra
     nop

# @routine submar 800A4BBC PlaceEnemySubs
# WHAT IT DOES: Puts the enemies at their first places.
# HOW: Their places are given in cells, their models and points of the route by number. Those that move are counted
#      and their hulls added up, for the end of the stage and the score.
# Entry: the enemies' starts. Exit: enemy_subs and the counts.
.section .text.PlaceEnemySubs, "ax", @progbits
.globl PlaceEnemySubs
PlaceEnemySubs:
    lui $t0, %hi(enemy_subs)
    addiu $t0, $t0, %lo(enemy_subs)
    lui $t4, %hi(enemy_route_points)
    addiu $t4, $t4, %lo(enemy_route_points)
    lui $t3, %hi(sub_models)
    addiu $t3, $t3, %lo(sub_models)
    lui $v0, %hi(enemy_sub_total)
    addiu $v0, $v0, %lo(enemy_sub_total)
    addu $t2, $v0, $zero
    lui $v0, %hi(enemy_hull_total)
    addiu $v0, $v0, %lo(enemy_hull_total)
    addu $t1, $v0, $zero
    addiu $a3, $t0, 0x54
    addiu $a2, $a0, 0x10
    sw $zero, 0x0($t2)
    lui $at, %hi(enemy_subs_sunk)
    sw $zero, %lo(enemy_subs_sunk)($at)
    lui $at, %hi(enemy_subs_sinking)
    sw $zero, %lo(enemy_subs_sinking)($at)
    sw $zero, 0x0($t1)
.L800A4C0C:
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 18
    sw $v0, 0x0($t0)
    lw $v0, -0xC($a2)
    nop
    sll $v0, $v0, 18
    sw $v0, -0x50($a3)
    lw $v0, -0x8($a2)
    nop
    sll $v0, $v0, 18
    sw $v0, -0x4C($a3)
    lw $v1, 0x0($t0)
    sra $a1, $v0, 12
    sra $v1, $v1, 12
    addiu $v0, $v1, 0x800
    bgez $v0, .L800A4C58
     nop
    addiu $v0, $v1, 0x83F
.L800A4C58:
    sra $v1, $v0, 6
    bgez $v1, .L800A4C6C
     slti $v0, $v1, 0x40
    addu $v1, $zero, $zero
    slti $v0, $v1, 0x40
.L800A4C6C:
    bne $v0, $zero, .L800A4C78
     ori $v0, $zero, 0x800
    ori $v1, $zero, 0x3F
.L800A4C78:
    subu $v0, $v0, $a1
    bgez $v0, .L800A4C8C
     sra $a1, $v0, 6
    addiu $v0, $v0, 0x3F
    sra $a1, $v0, 6
.L800A4C8C:
    bgez $a1, .L800A4C9C
     slti $v0, $a1, 0x40
    addu $a1, $zero, $zero
    slti $v0, $a1, 0x40
.L800A4C9C:
    bne $v0, $zero, .L800A4CAC
     sll $v0, $a1, 6
    ori $a1, $zero, 0x3F
    sll $v0, $a1, 6
.L800A4CAC:
    addu $v0, $v0, $v1
    sw $v0, 0x1C($a3)
    lw $v0, 0x0($a2)
    nop
    sw $v0, -0x44($a3)
    lhu $v0, 0x4($a2)
    nop
    sh $v0, -0x38($a3)
    lhu $v0, 0x6($a2)
    nop
    sh $v0, -0x36($a3)
    lhu $v0, 0x8($a2)
    nop
    sh $v0, -0x34($a3)
    lw $v0, 0xC($a2)
    nop
    sw $v0, -0x28($a3)
    lw $v0, 0x10($a2)
    nop
    sw $v0, -0x24($a3)
    lw $v0, 0x14($a2)
    nop
    sw $v0, -0x20($a3)
    lw $v0, 0x14($a2)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A4D68
     nop
    lw $v0, 0x1C($a2)
    nop
    sll $v0, $v0, 5
    addu $v0, $v0, $t4
    sw $v0, 0x4($a3)
    lw $v0, 0x18($a2)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $t3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($t2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($t2)
    lw $v0, 0x0($t1)
    lw $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($t1)
.L800A4D68:
    addiu $a2, $a2, 0x30
    addiu $a0, $a0, 0x30
    addiu $t0, $t0, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $t0, $v0
    bne $v0, $zero, .L800A4C0C
     addiu $a3, $a3, 0x74
    jr $ra
     nop
