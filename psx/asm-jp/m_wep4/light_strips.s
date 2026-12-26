# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B0D1C DrawAireTamGreenLight
# WHAT IT DOES: Draws one green strip of light at the attacker.
# HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 500 units above it that fades to nothing. When
#      its own time has come it gets narrower, faster and faster, down to 2 units, and moves along the row. It ends after frame 26. While the battle
#      is paused it is drawn but does not change.
# Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much, stepC how fast it
#        moves. Exit: the packet pointer moves on.
.section .text.DrawAireTamGreenLight, "ax", @progbits
.globl DrawAireTamGreenLight
DrawAireTamGreenLight:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    sh $v1, 0x30($sp)
    sh $v1, 0x20($sp)
    sh $v1, 0x10($sp)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addu $v1, $v1, $v0
    sh $v1, 0x38($sp)
    sh $v1, 0x28($sp)
    sh $v1, 0x18($sp)
    lhu $v0, 0x6($s1)
    sh $zero, 0x2A($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x1A($sp)
    sh $v0, 0x12($sp)
    lhu $v0, 0x6($s1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addiu $v0, $v0, -0x1F4
    sh $v0, 0x3A($sp)
    sh $v0, 0x32($sp)
    lhu $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sh $v0, 0x3C($sp)
    sh $v0, 0x34($sp)
    sh $v0, 0x2C($sp)
    sh $v0, 0x24($sp)
    sh $v0, 0x1C($sp)
    jal SetRotMatrix
     sh $v0, 0x14($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $v1, $sp, 0x20
    lui $t2, %hi(aire_tam_packet_pointer)
    lw $t2, %lo(aire_tam_packet_pointer)($t2)
    addiu $v0, $sp, 0x10
    addiu $t3, $t2, 0x24
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    lwc2 $4, 0x0($v1)
    lwc2 $5, 0x4($v1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $sp, 0x40
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $v0, 0x40($sp)
    nop
    sra $a2, $v0, 2
    blez $a2, .L801B0F78
     addiu $a0, $sp, 0x28
    addiu $v1, $sp, 0x30
    addiu $v0, $sp, 0x38
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x20
    addiu $v1, $t2, 0x2C
    addiu $v0, $t2, 0x34
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lui $v0, 0x70
    ori $v0, $v0, 0xA060
    lui $a0, 0x30
    ori $a0, $a0, 0x5020
    lui $a1, 0xFF
    ori $t1, $zero, 0x8
    ori $a1, $a1, 0xFFFF
    ori $t0, $zero, 0x3A
    sw $v0, 0x4($t2)
    sw $v0, 0xC($t2)
    sw $v0, 0x38($t2)
    sw $v0, 0x40($t2)
    lw $v0, 0x8($t2)
    sll $a2, $a2, 2
    sw $a0, 0x14($t2)
    sw $a0, 0x1C($t2)
    lw $a0, 0x10($t2)
    lui $a3, 0xFF00
    sb $t1, 0x3($t2)
    sw $zero, 0x28($t2)
    sw $zero, 0x30($t2)
    sb $t0, 0x7($t2)
    sw $v0, 0x3C($t2)
    sw $a0, 0x44($t2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    addu $a0, $a2, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v0, 0x70($a0)
    and $v1, $t2, $a1
    and $v0, $v0, $a3
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    sb $t1, 0x27($t2)
    sb $t0, 0x2B($t2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x24($t2)
    addu $a2, $a2, $v0
    lw $v0, 0x70($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $t3, $a1
    sw $v1, 0x24($t2)
    lw $v0, 0x70($a2)
    addiu $t3, $t2, 0x48
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x70($a2)
.L801B0F78:
    lh $v0, 0x2($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $t3, %lo(aire_tam_packet_pointer)($at)
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0F94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F94:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B102C
     nop
    lh $v0, 0x2($s1)
    lh $v1, 0x18($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B101C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x1A($s1)
    lhu $a0, 0x1A($s1)
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 21
    lh $v1, 0x14($s1)
    addu $a0, $a0, $v0
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0FF8
     sh $a0, 0x1A($s1)
    ori $v0, $zero, 0x2
    sh $v0, 0x14($s1)
.L801B0FF8:
    lhu $v0, 0x4($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 21
    addu $v1, $v1, $v0
    sh $v1, 0x16($s1)
.L801B101C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B102C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_wep4 801B1044 DrawAireTamBlueLight
# WHAT IT DOES: Draws one blue strip of light at the attacker.
# HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 500 units above it that fades to nothing. When
#      its own time has come it gets narrower, faster and faster, down to 2 units. It ends after frame 26. While the battle is paused it is drawn but
#      does not change.
# Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much. Exit: the packet
#        pointer moves on.
.section .text.DrawAireTamBlueLight, "ax", @progbits
.globl DrawAireTamBlueLight
DrawAireTamBlueLight:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    sh $v1, 0x30($sp)
    sh $v1, 0x20($sp)
    sh $v1, 0x10($sp)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addu $v1, $v1, $v0
    sh $v1, 0x38($sp)
    sh $v1, 0x28($sp)
    sh $v1, 0x18($sp)
    lhu $v0, 0x6($s1)
    sh $zero, 0x2A($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x1A($sp)
    sh $v0, 0x12($sp)
    lhu $v0, 0x6($s1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addiu $v0, $v0, -0x1F4
    sh $v0, 0x3A($sp)
    sh $v0, 0x32($sp)
    lhu $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sh $v0, 0x3C($sp)
    sh $v0, 0x34($sp)
    sh $v0, 0x2C($sp)
    sh $v0, 0x24($sp)
    sh $v0, 0x1C($sp)
    jal SetRotMatrix
     sh $v0, 0x14($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $v1, $sp, 0x20
    lui $t2, %hi(aire_tam_packet_pointer)
    lw $t2, %lo(aire_tam_packet_pointer)($t2)
    addiu $v0, $sp, 0x10
    addiu $t3, $t2, 0x24
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    lwc2 $4, 0x0($v1)
    lwc2 $5, 0x4($v1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $sp, 0x40
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $v0, 0x40($sp)
    nop
    sra $a2, $v0, 2
    blez $a2, .L801B12A0
     addiu $a0, $sp, 0x28
    addiu $v1, $sp, 0x30
    addiu $v0, $sp, 0x38
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x20
    addiu $v1, $t2, 0x2C
    addiu $v0, $t2, 0x34
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lui $v0, 0xB0
    ori $v0, $v0, 0x7070
    lui $a0, 0x60
    ori $a0, $a0, 0x3030
    lui $a1, 0xFF
    ori $t1, $zero, 0x8
    ori $a1, $a1, 0xFFFF
    ori $t0, $zero, 0x3A
    sw $v0, 0x4($t2)
    sw $v0, 0xC($t2)
    sw $v0, 0x38($t2)
    sw $v0, 0x40($t2)
    lw $v0, 0x8($t2)
    sll $a2, $a2, 2
    sw $a0, 0x14($t2)
    sw $a0, 0x1C($t2)
    lw $a0, 0x10($t2)
    lui $a3, 0xFF00
    sb $t1, 0x3($t2)
    sw $zero, 0x28($t2)
    sw $zero, 0x30($t2)
    sb $t0, 0x7($t2)
    sw $v0, 0x3C($t2)
    sw $a0, 0x44($t2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    addu $a0, $a2, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v0, 0x70($a0)
    and $v1, $t2, $a1
    and $v0, $v0, $a3
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    sb $t1, 0x27($t2)
    sb $t0, 0x2B($t2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x24($t2)
    addu $a2, $a2, $v0
    lw $v0, 0x70($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $t3, $a1
    sw $v1, 0x24($t2)
    lw $v0, 0x70($a2)
    addiu $t3, $t2, 0x48
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x70($a2)
.L801B12A0:
    lh $v0, 0x2($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $t3, %lo(aire_tam_packet_pointer)($at)
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B12BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B12BC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1330
     nop
    lh $v0, 0x2($s1)
    lh $v1, 0x18($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1320
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x1A($s1)
    lhu $a0, 0x1A($s1)
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 21
    lh $v1, 0x14($s1)
    addu $a0, $a0, $v0
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1320
     sh $a0, 0x1A($s1)
    ori $v0, $zero, 0x2
    sh $v0, 0x14($s1)
.L801B1320:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1330:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_wep4 801B1348 DrawAireTamWhiteLight
# WHAT IT DOES: Draws one white strip of light at the attacker.
# HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 400 units above it that fades to nothing. When
#      its own time has come it gets narrower, faster and faster, down to 2 units. It ends after frame 30. While the battle is paused it is drawn but
#      does not change.
# Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much. Exit: the packet
#        pointer moves on.
.section .text.DrawAireTamWhiteLight, "ax", @progbits
.globl DrawAireTamWhiteLight
DrawAireTamWhiteLight:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    sh $v1, 0x30($sp)
    sh $v1, 0x20($sp)
    sh $v1, 0x10($sp)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addu $v1, $v1, $v0
    sh $v1, 0x38($sp)
    sh $v1, 0x28($sp)
    sh $v1, 0x18($sp)
    lhu $v0, 0x6($s1)
    sh $zero, 0x2A($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x1A($sp)
    sh $v0, 0x12($sp)
    lhu $v0, 0x6($s1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addiu $v0, $v0, -0x190
    sh $v0, 0x3A($sp)
    sh $v0, 0x32($sp)
    lhu $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sh $v0, 0x3C($sp)
    sh $v0, 0x34($sp)
    sh $v0, 0x2C($sp)
    sh $v0, 0x24($sp)
    sh $v0, 0x1C($sp)
    jal SetRotMatrix
     sh $v0, 0x14($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $v1, $sp, 0x20
    lui $t2, %hi(aire_tam_packet_pointer)
    lw $t2, %lo(aire_tam_packet_pointer)($t2)
    addiu $v0, $sp, 0x10
    addiu $t3, $t2, 0x24
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    lwc2 $4, 0x0($v1)
    lwc2 $5, 0x4($v1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $sp, 0x40
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $v0, 0x40($sp)
    nop
    sra $a2, $v0, 2
    blez $a2, .L801B15A4
     addiu $a0, $sp, 0x28
    addiu $v1, $sp, 0x30
    addiu $v0, $sp, 0x38
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $t2, 0x20
    addiu $v1, $t2, 0x2C
    addiu $v0, $t2, 0x34
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lui $v0, 0xB0
    ori $v0, $v0, 0xB0B0
    lui $a0, 0x70
    ori $a0, $a0, 0x7070
    lui $a1, 0xFF
    ori $t1, $zero, 0x8
    ori $a1, $a1, 0xFFFF
    ori $t0, $zero, 0x3A
    sw $v0, 0x4($t2)
    sw $v0, 0xC($t2)
    sw $v0, 0x38($t2)
    sw $v0, 0x40($t2)
    lw $v0, 0x8($t2)
    sll $a2, $a2, 2
    sw $a0, 0x14($t2)
    sw $a0, 0x1C($t2)
    lw $a0, 0x10($t2)
    lui $a3, 0xFF00
    sb $t1, 0x3($t2)
    sw $zero, 0x28($t2)
    sw $zero, 0x30($t2)
    sb $t0, 0x7($t2)
    sw $v0, 0x3C($t2)
    sw $a0, 0x44($t2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    addu $a0, $a2, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v0, 0x70($a0)
    and $v1, $t2, $a1
    and $v0, $v0, $a3
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    sb $t1, 0x27($t2)
    sb $t0, 0x2B($t2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x24($t2)
    addu $a2, $a2, $v0
    lw $v0, 0x70($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $t3, $a1
    sw $v1, 0x24($t2)
    lw $v0, 0x70($a2)
    addiu $t3, $t2, 0x48
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x70($a2)
.L801B15A4:
    lh $v0, 0x2($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $t3, %lo(aire_tam_packet_pointer)($at)
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B15C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B15C0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1634
     nop
    lh $v0, 0x2($s1)
    lh $v1, 0x18($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1624
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x1A($s1)
    lhu $a0, 0x1A($s1)
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    lh $v1, 0x14($s1)
    addu $a0, $a0, $v0
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1624
     sh $a0, 0x1A($s1)
    ori $v0, $zero, 0x2
    sh $v0, 0x14($s1)
.L801B1624:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1634:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
