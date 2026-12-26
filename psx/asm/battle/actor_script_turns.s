# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B8EE4 RunPartyActorScripts
# WHAT IT DOES: Runs the animation scripts of the party.
# HOW: Skips empty places and members whose script is halted.
# Entry: nothing. Exit: nothing.
.section .text.RunPartyActorScripts, "ax", @progbits
.globl RunPartyActorScripts
RunPartyActorScripts:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, %hi(loadedModels)
    addiu $s4, $s4, %lo(loadedModels)
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x24($sp)
.L800B8F18:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $s1
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B8F94
     addiu $s1, $s1, 0x10
    sll $a0, $s0, 16
    jal StartActorFades
     sra $a0, $a0, 16
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B8F94
     addu $a0, $s0, $zero
    lui $at, %hi(D_80151232)
    addiu $at, $at, %lo(D_80151232)
    addu $at, $at, $s3
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $a3, 0x0($v0)
    nop
    lw $a1, 0x8($a3)
    addiu $a2, $a3, 0xC
    jal RunActorScript
     addiu $a1, $a1, 0x68
.L800B8F94:
    addiu $s3, $s3, 0x74
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B8F18
     addiu $s2, $s2, 0xB9C
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B8FCC RunEnemyActorScript
# WHAT IT DOES: Runs the animation script of one enemy.
# HOW: Its model is the one its kind was loaded with, or the seventh when its look says so.
# Entry: the unit; two values that are not used. Exit: nothing.
.section .text.RunEnemyActorScript, "ax", @progbits
.globl RunEnemyActorScript
RunEnemyActorScript:
    addiu $sp, $sp, -0x18
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80151232)
    addiu $at, $at, %lo(D_80151232)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800B9020
     addiu $v1, $a0, -0x4
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
.L800B9020:
    nop
    sll $v0, $v0, 2
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $v0
    lw $a3, 0x0($at)
    nop
    lw $a1, 0x8($a3)
    addiu $a2, $a3, 0xC
    jal RunActorScript
     addiu $a1, $a1, 0x68
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B905C RunEnemyActorScripts
# WHAT IT DOES: Runs the animation scripts of the enemies.
# HOW: Once for each enemy that is there, then once more for those that are to begin a new script and whose look has
#      flag 4. The two values handed over are never set.
# Entry: nothing. Exit: nothing.
.section .text.RunEnemyActorScripts, "ax", @progbits
.globl RunEnemyActorScripts
RunEnemyActorScripts:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x4
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B90F4
     sw $s1, 0x14($sp)
    ori $s1, $zero, 0x2E70
    sll $a0, $s0, 16
.L800B9098:
    jal StartActorFades
     sra $a0, $a0, 16
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x40
    bne $v0, $zero, .L800B90D8
     addiu $s1, $s1, 0xB9C
    andi $v0, $v1, 0x2
    bne $v0, $zero, .L800B90D8
     addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal RunEnemyActorScript
     addu $a2, $s4, $zero
.L800B90D8:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9098
     sll $a0, $s0, 16
.L800B90F4:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    ori $s0, $zero, 0x4
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B91A8
     ori $s2, $zero, 0x1D0
    ori $s1, $zero, 0x2E70
.L800B9114:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x40
    bne $v0, $zero, .L800B9188
     andi $v0, $v1, 0x2
    bne $v0, $zero, .L800B9188
     nop
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B9188
     nop
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800B9188
     addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal RunEnemyActorScript
     addu $a2, $s4, $zero
.L800B9188:
    addiu $s2, $s2, 0x74
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9114
     addiu $s1, $s1, 0xB9C
.L800B91A8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
