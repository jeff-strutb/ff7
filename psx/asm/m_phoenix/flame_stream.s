# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B28D0 RunPhoenixFlameStream
# WHAT IT DOES: Draws the stream of flames for 65 frames.
# HOW: One model is drawn four times, one piece behind the other, and another one closes the end. All of it turns about its length and runs
#      towards the end; after the length of a piece it goes back, so that it never stops. It goes to black in the last 15 frames.
# Entry: nothing; the running task has the place of the first piece, and that of the end in step. Exit: the packet pointer moves on.
.section .text.RunPhoenixFlameStream, "ax", @progbits
.globl RunPhoenixFlameStream
RunPhoenixFlameStream:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x20
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x40
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x60
    sw $s6, 0x28($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B2958
     lui $s2, %hi(D_1F80001C)
    lui $at, %hi(D_801EC75A)
    sh $zero, %lo(D_801EC75A)($at)
    lui $at, %hi(D_801EC74A)
    sh $zero, %lo(D_801EC74A)($at)
    j .L801B29A4
     nop
.L801B2958:
    addiu $v1, $v1, -0x32
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B2974
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B2BD8
     sh $v0, 0x0($s1)
.L801B2974:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC75A)
    sh $v0, %lo(D_801EC75A)($at)
    lui $at, %hi(D_801EC74A)
    sh $v0, %lo(D_801EC74A)($at)
.L801B29A4:
    lui $a0, %hi(phoenix_stream_tilt)
    addiu $a0, $a0, %lo(phoenix_stream_tilt)
    jal RotMatrixYXZ
     addu $a1, $s5, $zero
    lui $a0, %hi(phoenix_view_matrix)
    addiu $a0, $a0, %lo(phoenix_view_matrix)
    addu $a1, $s5, $zero
    addu $a2, $s5, $zero
    sw $zero, 0x14($s5)
    sw $zero, 0x18($s5)
    jal CompMatrix
     sw $zero, 0x1C($s5)
    addu $a0, $s6, $zero
    ori $v0, $zero, 0x800
    sh $zero, 0x0($s6)
    sh $v0, 0x2($s6)
    lh $v0, 0x2($s1)
    addu $a1, $s2, $zero
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x4($s6)
    lh $v0, 0x4($s1)
    ori $s3, $zero, 0x1
    sw $v0, %lo(D_1F800014)($s2)
    lh $v0, 0x6($s1)
    addu $a0, $s2, $zero
    sw $v0, %lo(D_1F800018)($s2)
    lh $v0, 0x8($s1)
    lui $a1, %hi(phoenix_stream_scale)
    addiu $a1, $a1, %lo(phoenix_stream_scale)
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s2)
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(phoenix_stream_piece_step)
    addiu $a0, $a0, %lo(phoenix_stream_piece_step)
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(phoenix_stream_request)
    addiu $a0, $a0, %lo(phoenix_stream_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0xB18
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2A90:
    addu $a0, $s0, $zero
    lw $v0, 0x14($s0)
    lw $v1, 0x0($s4)
    addiu $s3, $s3, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x14($s0)
    lw $v0, 0x18($s0)
    lw $a1, 0x4($s4)
    lw $v1, 0x1C($s0)
    lw $a2, 0x8($s4)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x18($s0)
    jal SetTransMatrix
     sw $v1, 0x1C($s0)
    lui $a0, %hi(phoenix_stream_request)
    addiu $a0, $a0, %lo(phoenix_stream_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0xB18
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v0, $s3, 0x4
    bne $v0, $zero, .L801B2A90
     addu $a0, $s6, $zero
    lh $v0, 0x2($s1)
    addu $a1, $s2, $zero
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x4($a0)
    lh $v0, 0xC($s1)
    nop
    sw $v0, %lo(D_1F800014)($s2)
    lh $v0, 0xE($s1)
    addu $a0, $s2, $zero
    sw $v0, %lo(D_1F800018)($s2)
    lh $v0, 0x10($s1)
    lui $a1, %hi(phoenix_stream_scale)
    addiu $a1, $a1, %lo(phoenix_stream_scale)
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s2)
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(phoenix_stream_end_request)
    addiu $a0, $a0, %lo(phoenix_stream_end_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0xB18
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2BB0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2BB0:
    lhu $v1, 0x8($s1)
    nop
    addiu $v0, $v1, 0x3E8
    sh $v0, 0x8($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3A98
    bne $v0, $zero, .L801B2BD8
     addiu $v0, $v1, -0x2018
    sh $v0, 0x8($s1)
.L801B2BD8:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_phoenix 801B2C04 RunPhoenixRay
# WHAT IT DOES: Draws one ray that goes out from Phoenix, for 11 frames.
# HOW: The ray is a triangle that lies flat on the screen, so its matrix only has the angle and the place on the screen, with the
#      distance of the screen itself. Only its order comes from the real depth. It is bright at its point and nearly black at its wide end,
#      gets wide and narrow again, and turns.
# Entry: nothing; the running task has the place, the angle in step, half the width in valueC and how fast it turns in stepC. Exit: the
#        packet pointer moves on.
.section .text.RunPhoenixRay, "ax", @progbits
.globl RunPhoenixRay
RunPhoenixRay:
    addiu $sp, $sp, -0x38
    sw $fp, 0x30($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x20
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x24
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x28
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x2C
    sw $s6, 0x28($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x30
    sw $s7, 0x2C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x34
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2CBC
     lui $s3, %hi(D_1F80001C)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B2D20
     subu $v1, $v0, $v1
.L801B2CBC:
    addiu $v1, $v1, -0x5
    bgtz $v1, .L801B2CD4
     addiu $v1, $v1, -0x1
    lh $v1, 0x14($s1)
    j .L801B2D20
     nop
.L801B2CD4:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2D18
     addiu $v0, $zero, -0x1
    lh $a0, 0x14($s1)
    nop
    subu $v0, $zero, $a0
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B2D20
     addu $v1, $a0, $v0
.L801B2D18:
    j .L801B2F00
     sh $v0, 0x0($s1)
.L801B2D20:
    lui $s0, %hi(phoenix_view_matrix)
    addiu $s0, $s0, %lo(phoenix_view_matrix)
    subu $v0, $zero, $v1
    lui $at, %hi(phoenix_ray_left)
    sh $v0, %lo(phoenix_ray_left)($at)
    lui $at, %hi(phoenix_ray_right)
    sh $v1, %lo(phoenix_ray_right)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addu $a1, $s2, $zero
    addu $a2, $s4, $zero
    jal RotTransPers
     addu $a3, $s5, $zero
    addu $a0, $s6, $zero
    addu $a1, $s7, $zero
    jal ReadGeomOffset
     sw $v0, 0x0($fp)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     addu $a1, $s3, $zero
    lh $v1, 0x0($s2)
    lw $v0, 0x0($s6)
    nop
    subu $v1, $v1, $v0
    lhu $v0, 0x2($s2)
    sll $v1, $v1, 3
    sw $v1, %lo(D_1F800014)($s3)
    lw $v1, 0x0($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal ReadGeomScreen
     sw $v0, %lo(D_1F800018)($s3)
    addu $a0, $s3, $zero
    sll $v0, $v0, 3
    jal SetRotMatrix
     sw $v0, %lo(D_1F80001C)($s3)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $t0, %hi(phoenix_ray_left)
    addiu $t0, $t0, %lo(phoenix_ray_left)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addu $t4, $t0, $zero
    lui $t0, %hi(phoenix_ray_right)
    addiu $t0, $t0, %lo(phoenix_ray_right)
    addu $t5, $t0, $zero
    lui $t0, %hi(phoenix_ray_point)
    addiu $t0, $t0, %lo(phoenix_ray_point)
    addu $t6, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addu $t4, $s4, $zero
    swc2 $8, 0x0($t4)
    addu $t4, $s5, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s4, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x0($s5)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2ED0
     lui $v1, 0x3200
    ori $v1, $v1, 0x1010
    lui $a0, 0x32FF
    ori $a0, $a0, 0xFFFF
    lui $v0, 0x600
    addu $a1, $s0, $zero
    sw $v0, 0x0($s0)
    sw $v1, 0xC($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x14($s0)
    lw $a0, 0x0($fp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x1C
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2ED0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2F00
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x10($s1)
    lhu $a0, 0x16($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0x10($s1)
.L801B2F00:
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

# @routine m_phoenix 801B2F34 StartPhoenixRays
# WHAT IT DOES: Starts a ray in each of 54 frames.
# HOW: The angle goes on by between a quarter of a turn and three from ray to ray. Each ray gets a width and turns slowly one way or the other.
# Entry: nothing; the running task has the place of all rays. Exit: nothing.
.section .text.StartPhoenixRays, "ax", @progbits
.globl StartPhoenixRays
StartPhoenixRays:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B30B4
     addu $s2, $v0, $v1
    ori $s1, $zero, 0x100
    beq $s1, $zero, .L801B308C
     nop
.L801B2F78:
    lui $a0, %hi(RunPhoenixRay)
    addiu $a0, $a0, %lo(RunPhoenixRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0xC($s0)
    jal func_80042DA8
     sh $zero, 0xE($s0)
    andi $v0, $v0, 0x7FF
    lui $v1, %hi(phoenix_ray_angle)
    lw $v1, %lo(phoenix_ray_angle)($v1)
    addiu $v0, $v0, 0x400
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xFFF
    lui $at, %hi(phoenix_ray_angle)
    sw $v0, %lo(phoenix_ray_angle)($at)
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    jal func_80042DA8
     sh $v0, 0x14($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x10
    jal func_80042DA8
     sh $v0, 0x16($s0)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3080
     addiu $s1, $s1, -0x100
    lhu $v0, 0x16($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x16($s0)
.L801B3080:
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B2F78
     nop
.L801B308C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x36
    bne $v0, $zero, .L801B30B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B30B4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_phoenix 801B30D0 RunPhoenixFlyingLight
# WHAT IT DOES: Draws one light that flies along the stream of flames, for 30 frames.
# HOW: Its place is measured along the stream, so it is turned the way the stream lies before it is drawn.
# Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
.section .text.RunPhoenixFlyingLight, "ax", @progbits
.globl RunPhoenixFlyingLight
RunPhoenixFlyingLight:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(phoenix_flying_light_tilt)
    addiu $a0, $a0, %lo(phoenix_flying_light_tilt)
    lui $a1, %hi(phoenix_flying_light_work)
    lw $a1, %lo(phoenix_flying_light_work)($a1)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $a1, $a1, 0x18
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s0, $v0, $v1
    lui $v0, %hi(phoenix_flying_light_work)
    lw $v0, %lo(phoenix_flying_light_work)($v0)
    addiu $v1, $zero, -0xBB8
    addiu $a0, $v0, 0x18
    sw $zero, 0x2C($v0)
    sw $v1, 0x30($v0)
    jal SetRotMatrix
     sw $zero, 0x34($v0)
    lui $a0, %hi(phoenix_flying_light_work)
    lw $a0, %lo(phoenix_flying_light_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a2, %hi(phoenix_flying_light_work)
    lw $a2, %lo(phoenix_flying_light_work)($a2)
    addiu $a0, $s0, 0x4
    addiu $a1, $a2, 0x8
    jal RotTrans
     addiu $a2, $a2, 0x38
    lui $a0, %hi(phoenix_flying_light_work)
    lw $a0, %lo(phoenix_flying_light_work)($a0)
    nop
    lhu $v0, 0x8($a0)
    lhu $v1, 0xC($a0)
    lhu $a1, 0x10($a0)
    sh $v0, 0x0($a0)
    sh $v1, 0x2($a0)
    sh $a1, 0x4($a0)
    lh $a1, 0x14($s0)
    jal SetPhoenixSpriteMatrix
     addu $a2, $zero, $zero
    lui $a0, %hi(phoenix_flying_light_request)
    addiu $a0, $a0, %lo(phoenix_flying_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B31FC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B31E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B31E8:
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
.L801B31FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_phoenix 801B3210 StartPhoenixFlyingLights
# WHAT IT DOES: Starts two flying lights in each of 35 frames.
# HOW: They start on a circle of 1800 about the stream, each with any speed and size.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartPhoenixFlyingLights, "ax", @progbits
.globl StartPhoenixFlyingLights
StartPhoenixFlyingLights:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3364
     addu $s3, $v0, $v1
    ori $s2, $zero, 0x200
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B333C
     nop
.L801B325C:
    lui $a0, %hi(RunPhoenixFlyingLight)
    addiu $a0, $a0, %lo(RunPhoenixFlyingLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0x4($s1)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x6($s1)
    jal func_80042DA8
     sh $zero, 0x8($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    jal func_80042DA8
     sh $v0, 0x10($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B331C
     addiu $s2, $s2, -0x100
    addiu $v0, $v1, 0x1FFF
.L801B331C:
    sra $v0, $v0, 13
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s1)
    slti $v0, $s2, 0x100
    beq $v0, $zero, .L801B325C
     nop
.L801B333C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B3364
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B3364:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
