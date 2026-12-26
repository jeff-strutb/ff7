# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B3DC0 DrawOdinLanceSky
# WHAT IT DOES: Draws the two halves of the sky, which part in the end, for 35 frames.
# HOW: The halves are meshes. For 20 frames one of them moves sideways and both are a quarter bright. Then they get bright in five frames, turn
#      away from each other round the upright axis and go over to their other shapes, as far as the summon's timetable says. A clear tile over
#      the whole view gives the picture a colour. In its first frame the task also fills four bands of chained quads; nothing here draws them.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceSky, "ax", @progbits
.globl DrawOdinLanceSky
DrawOdinLanceSky:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    bne $v0, $zero, .L801B3EE0
     sw $s0, 0x28($sp)
    lw $t0, 0x10($sp)
    nop
    lh $v0, 0x2($t0)
    nop
    bne $v0, $zero, .L801B3EE4
     addu $v1, $zero, $zero
    lui $fp, 0x3AFF
    ori $fp, $fp, 0xC040
    lui $s5, %hi(D_801F2C38)
    addiu $s5, $s5, %lo(D_801F2C38)
    addiu $s6, $s5, -0x28
    addu $s4, $zero, $zero
.L801B3E44:
    addu $s1, $zero, $zero
    addu $s7, $s4, $zero
    lui $s3, %hi(odin_lance_sky_bands)
    addiu $s3, $s3, %lo(odin_lance_sky_bands)
    addu $s2, $s6, $zero
    addu $s0, $s4, $zero
.L801B3E5C:
    lui $v0, 0x800
    lui $at, %hi(odin_lance_sky_bands)
    addiu $at, $at, %lo(odin_lance_sky_bands)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addu $v0, $s0, $s5
    sw $fp, 0x0($v0)
    addiu $v0, $s5, 0x8
    addu $v0, $s0, $v0
    sw $zero, 0x0($v0)
    addiu $v0, $s5, 0x10
    addu $v0, $s0, $v0
    sw $fp, 0x0($v0)
    addiu $v0, $s5, 0x18
    addu $v0, $s0, $v0
    blez $s1, .L801B3EB4
     sw $zero, 0x0($v0)
    addu $a0, $s2, $zero
    addu $a1, $s7, $s3
    jal CatPrim
     sw $v1, 0x20($sp)
    lw $v1, 0x20($sp)
.L801B3EB4:
    addiu $s3, $s3, 0x24
    addiu $s2, $s2, 0x24
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B3E5C
     addiu $s0, $s0, 0x24
    addiu $s6, $s6, 0x240
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B3E44
     addiu $s4, $s4, 0x240
.L801B3EE0:
    lw $t0, 0x10($sp)
.L801B3EE4:
    nop
    lh $v1, 0x2($t0)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B3F24
     ori $a0, $zero, 0xC00
    lui $v0, %hi(D_801F2928)
    addiu $v0, $v0, %lo(D_801F2928)
    lw $v1, 0x0($v0)
    lui $at, %hi(D_801F28EE)
    sh $a0, %lo(D_801F28EE)($at)
    lui $at, %hi(D_801F28DE)
    sh $a0, %lo(D_801F28DE)($at)
    addiu $v1, $v1, 0x5
    j .L801B4044
     sw $v1, 0x0($v0)
.L801B3F24:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B4034
     sll $a0, $v1, 12
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3F88
     sra $a1, $a0, 31
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $a1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xC00
    lui $at, %hi(D_801F28EE)
    sh $v0, %lo(D_801F28EE)($at)
    lui $at, %hi(D_801F28DE)
    sh $v0, %lo(D_801F28DE)($at)
    j .L801B3F98
     nop
.L801B3F88:
    lui $at, %hi(D_801F28DE)
    sh $zero, %lo(D_801F28DE)($at)
    lui $at, %hi(D_801F28EE)
    sh $zero, %lo(D_801F28EE)($at)
.L801B3F98:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4044
     nop
    lui $a1, %hi(odin_lance_left_sky_matrix)
    addiu $a1, $a1, %lo(odin_lance_left_sky_matrix)
    jal RotMatrixY
     ori $a0, $zero, 0x8
    lui $a1, %hi(odin_lance_right_sky_matrix)
    addiu $a1, $a1, %lo(odin_lance_right_sky_matrix)
    jal RotMatrixY
     addiu $a0, $zero, -0x8
    lui $v0, 0xFF
    ori $v0, $v0, 0x8000
    lui $a0, %hi(odin_lance_left_sky_mesh)
    addiu $a0, $a0, %lo(odin_lance_left_sky_mesh)
    lui $a1, %hi(odin_lance_left_sky_shape)
    addiu $a1, $a1, %lo(odin_lance_left_sky_shape)
    lui $a3, %hi(odin_lance_sky_opening)
    lw $a3, %lo(odin_lance_sky_opening)($a3)
    lui $a2, %hi(odin_lance_left_sky_ways)
    addiu $a2, $a2, %lo(odin_lance_left_sky_ways)
    lui $at, %hi(odin_lance_sky_colour)
    sw $v0, %lo(odin_lance_sky_colour)($at)
    jal MoveOdinLanceSky
     nop
    lui $a0, %hi(odin_lance_right_sky_mesh)
    addiu $a0, $a0, %lo(odin_lance_right_sky_mesh)
    lui $a1, %hi(odin_lance_right_sky_shape)
    addiu $a1, $a1, %lo(odin_lance_right_sky_shape)
    lui $a3, %hi(odin_lance_sky_opening)
    lw $a3, %lo(odin_lance_sky_opening)($a3)
    lui $a2, %hi(odin_lance_right_sky_ways)
    addiu $a2, $a2, %lo(odin_lance_right_sky_ways)
    jal MoveOdinLanceSky
     nop
    j .L801B4048
     addu $a0, $zero, $zero
.L801B4034:
    lw $t0, 0x10($sp)
    addiu $v0, $zero, -0x1
    j .L801B4190
     sh $v0, 0x0($t0)
.L801B4044:
    addu $a0, $zero, $zero
.L801B4048:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(odin_lance_view_matrix)
    addiu $s0, $s0, %lo(odin_lance_view_matrix)
    addu $a0, $s0, $zero
    lui $a1, %hi(odin_lance_left_sky_matrix)
    addiu $a1, $a1, %lo(odin_lance_left_sky_matrix)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $a0, %hi(odin_lance_left_sky_request)
    addiu $a0, $a0, %lo(odin_lance_left_sky_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $a1, %hi(odin_lance_right_sky_matrix)
    addiu $a1, $a1, %lo(odin_lance_right_sky_matrix)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $a0, %hi(odin_lance_right_sky_request)
    addiu $a0, $a0, %lo(odin_lance_right_sky_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(D_801F2957)
    sb $v0, %lo(D_801F2957)($at)
    lui $v0, %hi(odin_lance_sky_side)
    lw $v0, %lo(odin_lance_sky_side)($v0)
    lui $v1, %hi(odin_lance_sky_colour)
    lw $v1, %lo(odin_lance_sky_colour)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F2938)
    addiu $at, $at, %lo(D_801F2938)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $v0, %hi(odin_lance_sky_tiles)
    addiu $v0, $v0, %lo(odin_lance_sky_tiles)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(odin_lance_sky_side)
    lw $a1, %lo(odin_lance_sky_side)($a1)
    addiu $a0, $a0, 0x406C
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(odin_lance_sky_side)
    lw $v0, %lo(odin_lance_sky_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(odin_lance_sky_side)
    sw $v0, %lo(odin_lance_sky_side)($at)
    bne $v1, $zero, .L801B4190
     nop
    lw $t0, 0x10($sp)
    nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B4190:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
