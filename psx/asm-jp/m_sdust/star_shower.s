# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B09AC DrawStardustRayGlitter
# WHAT IT DOES: Draws the rays of one flake.
# HOW: The rays come in pairs that go opposite ways from the middle. Each way is made of three numbers of a table of random ones, 70 to 170 to either
#      side. A ray is a line that runs from the flake's colour to black. The lines are counted as faces drawn.
# Entry: the working memory with the depth set, the flake's place, the number of pairs, its brightness. Exit: the packet pointer moves on.
.section .text.DrawStardustRayGlitter, "ax", @progbits
.globl DrawStardustRayGlitter
DrawStardustRayGlitter:
    addiu $sp, $sp, -0x8
    addu $t0, $a0, $zero
    addu $t7, $a2, $zero
    lui $t8, %hi(battle_camera_matrix)
    addiu $t8, $t8, %lo(battle_camera_matrix)
    lw $t4, 0x0($t8)
    lw $t5, 0x4($t8)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t8)
    lw $t5, 0xC($t8)
    lw $t6, 0x10($t8)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t8)
    lw $t5, 0x18($t8)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t8)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0xD3($t0)
    swr $v0, 0xD0($t0)
    swl $v1, 0xD7($t0)
    swr $v1, 0xD4($t0)
    lwl $v0, 0xD3($t0)
    lwr $v0, 0xD0($t0)
    lwl $v1, 0xD7($t0)
    lwr $v1, 0xD4($t0)
    swl $v0, 0x13($t0)
    swr $v0, 0x10($t0)
    swl $v1, 0x17($t0)
    swr $v1, 0x14($t0)
    ori $t2, $zero, 0x1
    blez $t7, .L801B0CA8
     addu $t3, $zero, $zero
    lui $t5, %hi(stardust_ray_random_numbers)
    addiu $t5, $t5, %lo(stardust_ray_random_numbers)
    lui $t4, 0x51EB
    ori $t4, $t4, 0x851F
    ori $t1, $zero, 0xE0
    addiu $a1, $t0, 0x8
    ori $a2, $zero, 0x10
.L801B0A68:
    lui $v1, %hi(stardust_ray_random_index)
    lw $v1, %lo(stardust_ray_random_index)($v1)
    nop
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $t5
    lw $a0, 0x0($v0)
    nop
    mult $a0, $t4
    lui $at, %hi(stardust_ray_random_index)
    sw $v1, %lo(stardust_ray_random_index)($at)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $a0, $v0
    addiu $v1, $v0, -0x64
    blez $v1, .L801B0AD4
     nop
    j .L801B0AD8
     addiu $v0, $v0, -0x1E
.L801B0AD4:
    addiu $v0, $v0, -0xAA
.L801B0AD8:
    sh $v0, 0xD8($t0)
    lui $v1, %hi(stardust_ray_random_index)
    lw $v1, %lo(stardust_ray_random_index)($v1)
    nop
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $t5
    lw $a0, 0x0($v0)
    nop
    mult $a0, $t4
    lui $at, %hi(stardust_ray_random_index)
    sw $v1, %lo(stardust_ray_random_index)($at)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $a0, $v0
    addiu $v1, $v0, -0x64
    blez $v1, .L801B0B48
     nop
    j .L801B0B4C
     addiu $v0, $v0, -0x1E
.L801B0B48:
    addiu $v0, $v0, -0xAA
.L801B0B4C:
    sh $v0, 0xDA($t0)
    lui $v1, %hi(stardust_ray_random_index)
    lw $v1, %lo(stardust_ray_random_index)($v1)
    nop
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $t5
    lw $a0, 0x0($v0)
    nop
    mult $a0, $t4
    lui $at, %hi(stardust_ray_random_index)
    sw $v1, %lo(stardust_ray_random_index)($at)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $a0, $v0
    addiu $v1, $v0, -0x64
    blez $v1, .L801B0BBC
     nop
    j .L801B0BC0
     addiu $v0, $v0, -0x1E
.L801B0BBC:
    addiu $v0, $v0, -0xAA
.L801B0BC0:
    sh $v0, 0xDC($t0)
    addu $v0, $t0, $a2
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0xD0($t0)
    lhu $v1, 0xD8($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0xD2($t0)
    lhu $v1, 0xDA($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0xD4($t0)
    lhu $v1, 0xDC($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($a1)
    addu $v0, $t0, $t1
    swc2 $14, 0x0($v0)
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x8
    addiu $a2, $a2, 0x8
    addiu $t2, $t2, 0x1
    addu $v0, $t0, $a2
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0xD0($t0)
    lhu $v1, 0xD8($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0xD2($t0)
    lhu $v1, 0xDA($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0xD4($t0)
    lhu $v1, 0xDC($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a1)
    addu $v0, $t0, $t1
    swc2 $14, 0x0($v0)
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x8
    addiu $a2, $a2, 0x8
    addiu $t3, $t3, 0x1
    slt $v0, $t3, $t7
    bne $v0, $zero, .L801B0A68
     addiu $t2, $t2, 0x1
.L801B0CA8:
    sll $v0, $t2, 3
    addiu $v0, $v0, 0x8
    addu $v0, $t0, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    sll $v0, $t2, 2
    addiu $v0, $v0, 0xDC
    addu $v0, $t0, $v0
    swc2 $14, 0x0($v0)
    lui $t1, %hi(stardust_ray_packet_pointer)
    lw $t1, %lo(stardust_ray_packet_pointer)($t1)
    ori $t2, $zero, 0x1
    andi $v1, $a3, 0xFF
    sll $v0, $v1, 16
    sll $a0, $v1, 8
    or $v0, $v0, $a0
    or $v0, $v0, $v1
    lui $v1, 0x5200
    sll $a2, $t7, 1
    blez $a2, .L801B0DB8
     or $t5, $v0, $v1
    ori $t6, $zero, 0x4
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t4, 0xFF00
    addiu $a3, $t0, 0x4
    addiu $a1, $t1, 0x3
.L801B0D20:
    lw $v0, 0xE0($t0)
    addiu $t2, $t2, 0x1
    sw $v0, 0x5($a1)
    lw $v0, 0xE0($a3)
    addiu $a3, $a3, 0x4
    sw $t5, 0x1($a1)
    sw $zero, 0x9($a1)
    sb $t6, 0x0($a1)
    sw $v0, 0xD($a1)
    lw $v0, 0x8($t0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $t4
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    lui $v0, %hi(model_faces_drawn)
    lhu $v0, %lo(model_faces_drawn)($v0)
    addiu $a1, $a1, 0x14
    sw $v1, 0x0($t1)
    lw $v1, 0x8($t0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    and $a0, $t1, $t3
    lui $at, %hi(model_faces_drawn)
    sh $v0, %lo(model_faces_drawn)($at)
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slt $v0, $a2, $t2
    beq $v0, $zero, .L801B0D20
     addiu $t1, $t1, 0x14
.L801B0DB8:
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $t1, %lo(stardust_ray_packet_pointer)($at)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_sdust 801B0DCC StardustRayFlakesTask
# WHAT IT DOES: Lets the flakes fall.
# HOW: Each flake is a sprite with rays, both darker with its age. It falls, slower and slower, and ends at the ground or after 31 frames. For 25
#      frames new ones come, 8 in a frame at first and 4 later, on a circle of random size, and drift outwards.
# Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
.section .text.StardustRayFlakesTask, "ax", @progbits
.globl StardustRayFlakesTask
StardustRayFlakesTask:
    addiu $sp, $sp, -0x40
    sw $s5, 0x2C($sp)
    lui $s5, %hi(D_1F800008)
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_801B95C0)
    addiu $s3, $s3, %lo(D_801B95C0)
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_801E1606)
    addiu $s2, $s2, %lo(D_801E1606)
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B0E24:
    lui $at, %hi(stardust_ray_flakes)
    addiu $at, $at, %lo(stardust_ray_flakes)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B1078
     addiu $v0, $zero, -0x80
    lui $s0, %hi(D_801E1608)
    addiu $s0, $s0, %lo(D_801E1608)
    lbu $v1, 0x0($s2)
    addu $s0, $s1, $s0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sb $v0, 0x2($s3)
    sb $v0, 0x1($s3)
    sb $v0, 0x0($s3)
    lui $at, %hi(D_801E161A)
    addiu $at, $at, %lo(D_801E161A)
    addu $at, $at, $s1
    lhu $a2, 0x0($at)
    addu $a0, $s0, $zero
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s3, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x1C($v0)
    addiu $a1, $a1, 0x70
    sra $v0, $v0, 4
    jal DrawEffectSpriteFrame
     sw $v0, %lo(D_1F800008)($s5)
    addu $a0, $s5, $zero
    lui $at, %hi(D_801E1618)
    addiu $at, $at, %lo(D_801E1618)
    addu $at, $at, $s1
    lh $a2, 0x0($at)
    lbu $a3, 0x0($s3)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    jal DrawStardustRayGlitter
     addu $a1, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1078
     nop
    lui $at, %hi(D_801E1608)
    addiu $at, $at, %lo(D_801E1608)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1610)
    addiu $at, $at, %lo(D_801E1610)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E160A)
    addiu $at, $at, %lo(D_801E160A)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E1612)
    addiu $at, $at, %lo(D_801E1612)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E160A)
    addiu $at, $at, %lo(D_801E160A)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E160C)
    addiu $at, $at, %lo(D_801E160C)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E1614)
    addiu $at, $at, %lo(D_801E1614)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E1608)
    addiu $at, $at, %lo(D_801E1608)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1612)
    addiu $at, $at, %lo(D_801E1612)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1616)
    addiu $at, $at, %lo(D_801E1616)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    lui $at, %hi(D_801E1612)
    addiu $at, $at, %lo(D_801E1612)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lui $at, %hi(D_801E160C)
    addiu $at, $at, %lo(D_801E160C)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    bgez $v0, .L801B0FE8
     nop
    lui $at, %hi(D_801E1612)
    addiu $at, $at, %lo(D_801E1612)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    j .L801B1010
     nop
.L801B0FE8:
    lui $at, %hi(D_801E1616)
    addiu $at, $at, %lo(D_801E1616)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801E1616)
    addiu $at, $at, %lo(D_801E1616)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
.L801B1010:
    lui $at, %hi(D_801E160A)
    addiu $at, $at, %lo(D_801E160A)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L801B104C
     nop
    lui $at, %hi(D_801E1606)
    addiu $at, $at, %lo(D_801E1606)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B105C
     nop
.L801B104C:
    lui $at, %hi(stardust_ray_flakes)
    addiu $at, $at, %lo(stardust_ray_flakes)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
.L801B105C:
    lhu $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801E1606)
    addiu $at, $at, %lo(D_801E1606)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
.L801B1078:
    addiu $s2, $s2, 0x18
    lui $v0, %hi(D_801E26E6)
    addiu $v0, $v0, %lo(D_801E26E6)
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B0E24
     addiu $s1, $s1, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B13F4
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B10BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B10BC:
    lhu $v0, 0x2($s4)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B13E4
     sra $v0, $v1, 17
    ori $v1, $zero, 0x8
    subu $s5, $v1, $v0
    slti $v0, $s5, 0x4
    beq $v0, $zero, .L801B10F0
     addu $s3, $zero, $zero
    ori $s5, $zero, 0x4
.L801B10F0:
    blez $s5, .L801B13E4
     ori $s7, $zero, 0xF33
    lui $s6, 0x6666
    ori $s6, $s6, 0x6667
    addu $v1, $zero, $zero
.L801B1104:
    addu $a0, $zero, $zero
.L801B1108:
    lui $at, %hi(stardust_ray_flakes)
    addiu $at, $at, %lo(stardust_ray_flakes)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B1138
     slti $v0, $v1, 0xB4
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xB4
    bne $v0, $zero, .L801B1108
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0xB4
.L801B1138:
    beq $v0, $zero, .L801B13E4
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_flakes)
    addiu $at, $at, %lo(stardust_ray_flakes)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1606)
    addiu $at, $at, %lo(D_801E1606)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    addu $a1, $v0, $zero
    bgez $a1, .L801B1184
     nop
    addiu $v0, $a1, 0xFFF
.L801B1184:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042BE0
     subu $s0, $a1, $v0
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x50
    mult $v0, $s1
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E1608)
    addiu $at, $at, %lo(D_801E1608)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s4)
    nop
    lui $at, %hi(D_801E160A)
    addiu $at, $at, %lo(D_801E160A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    lhu $v1, 0x8($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E160C)
    addiu $at, $at, %lo(D_801E160C)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s6
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x32
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E1610)
    addiu $at, $at, %lo(D_801E1610)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xDC
    lui $at, %hi(D_801E1612)
    addiu $at, $at, %lo(D_801E1612)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E1614)
    addiu $at, $at, %lo(D_801E1614)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1324
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B1324:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E1616)
    addiu $at, $at, %lo(D_801E1616)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s6
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3
    lui $at, %hi(D_801E1618)
    addiu $at, $at, %lo(D_801E1618)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    bgez $v0, .L801B1394
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0xFFF
.L801B1394:
    sra $v1, $v1, 12
    sll $v1, $v1, 12
    lh $a0, 0x2($s4)
    subu $v1, $v0, $v1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $v0, $v0, -0xA00
    subu $s0, $v1, $v0
    mult $s7, $s0
    addiu $s3, $s3, 0x1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E161A)
    addiu $at, $at, %lo(D_801E161A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B1104
     addu $v1, $zero, $zero
.L801B13E4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B13F4:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_sdust 801B1ADC StardustRaySpinningStarsTask
# WHAT IT DOES: Lets the stars fall that spin.
# HOW: Each star is a sprite turned about the line to the camera. It is bright for 16 frames and then darkens, falls slower and slower, and ends at
#      the ground or after 31 frames. For 25 frames new ones come, 6 in a frame at first and 3 later. Every second one spins the other way.
# Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
.section .text.StardustRaySpinningStarsTask, "ax", @progbits
.globl StardustRaySpinningStarsTask
StardustRaySpinningStarsTask:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    lui $s4, %hi(D_1F800180)
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_801B95D8)
    addiu $s3, $s3, %lo(D_801B95D8)
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x160
    sw $s1, 0x1C($sp)
    lui $s1, %hi(D_801E26E6)
    addiu $s1, $s1, %lo(D_801E26E6)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    lui $at, %hi(D_1F8000D0)
    sh $zero, %lo(D_1F8000D0)($at)
    lui $at, %hi(D_1F8000D2)
    sh $zero, %lo(D_1F8000D2)($at)
    lui $at, %hi(D_1F8000D4)
    sh $zero, %lo(D_1F8000D4)($at)
    sll $v1, $v1, 5
    addu $s5, $v1, $v0
.L801B1B50:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B1E38
     nop
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B1BA4
     ori $v0, $zero, 0x80
    lbu $v0, 0x0($s1)
    addiu $v1, $zero, -0x80
    addiu $v0, $v0, -0x10
    sll $v0, $v0, 3
    subu $v1, $v1, $v0
    sb $v1, 0x2($s3)
    sb $v1, 0x1($s3)
    j .L801B1BB0
     sb $v1, 0x0($s3)
.L801B1BA4:
    sb $v0, 0x2($s3)
    sb $v0, 0x1($s3)
    sb $v0, 0x0($s3)
.L801B1BB0:
    addiu $a0, $s4, %lo(D_1F8000D0)
    lui $at, %hi(D_801E26EE)
    addiu $at, $at, %lo(D_801E26EE)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a1, $s2, $zero
    jal RotMatrix
     sh $v0, %lo(D_1F8000D4)($s4)
    addu $a0, $s2, $zero
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addiu $a1, $s4, %lo(D_1F800180)
    sw $v0, %lo(D_1F800188)($s4)
    sw $v0, %lo(D_1F800184)($s4)
    jal ScaleMatrix
     sw $v0, %lo(D_1F800180)($s4)
    lui $a0, %hi(D_801E26E8)
    addiu $a0, $a0, %lo(D_801E26E8)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $a2, $s2, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(stardust_ray_spinning_star_request)
    addiu $a0, $a0, %lo(stardust_ray_spinning_star_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B1E38
     nop
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E26F0)
    addiu $at, $at, %lo(D_801E26F0)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E26F4)
    addiu $at, $at, %lo(D_801E26F4)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26EE)
    addiu $at, $at, %lo(D_801E26EE)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E26EE)
    addiu $at, $at, %lo(D_801E26EE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bgez $a0, .L801B1DA8
     nop
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    j .L801B1DD0
     nop
.L801B1DA8:
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B1DD0:
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L801B1E0C
     nop
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B1E1C
     nop
.L801B1E0C:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
.L801B1E1C:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B1E38:
    addiu $s1, $s1, 0x18
    lui $v0, %hi(D_801E3226)
    addiu $v0, $v0, %lo(D_801E3226)
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B1B50
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2224
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B1E7C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1E7C:
    lhu $v0, 0x2($s5)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B2214
     sra $v0, $v1, 17
    ori $v1, $zero, 0x6
    subu $s4, $v1, $v0
    slti $v0, $s4, 0x3
    beq $v0, $zero, .L801B1EB0
     addu $s3, $zero, $zero
    ori $s4, $zero, 0x3
.L801B1EB0:
    blez $s4, .L801B2214
     ori $s6, $zero, 0x10E0
    addu $v1, $zero, $zero
.L801B1EBC:
    addu $a0, $zero, $zero
.L801B1EC0:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B1EF0
     slti $v0, $v1, 0x78
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x78
    bne $v0, $zero, .L801B1EC0
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x78
.L801B1EF0:
    beq $v0, $zero, .L801B2214
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F3C
     nop
    addiu $v0, $v1, 0xFFF
.L801B1F3C:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042BE0
     subu $s1, $v1, $v0
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x50
    mult $v0, $s0
    lhu $v1, 0x4($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s5)
    nop
    addu $v0, $v0, $s0
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    lui $v0, %hi(stardust_ray_random_index)
    lw $v0, %lo(stardust_ray_random_index)($v0)
    lhu $v1, 0x8($s5)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xFF
    lui $at, %hi(stardust_ray_random_index)
    sw $v0, %lo(stardust_ray_random_index)($at)
    lui $at, %hi(D_801E26EE)
    addiu $at, $at, %lo(D_801E26EE)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x6060
    ori $v1, $v1, 0x6061
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $a1, $v1, 4
    addu $v1, $v1, $a1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x32
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26F0)
    addiu $at, $at, %lo(D_801E26F0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 6
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26F4)
    addiu $at, $at, %lo(D_801E26F4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B210C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B210C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801E26EE)
    addiu $at, $at, %lo(D_801E26EE)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x96
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B21A8
     subu $v0, $zero, $v0
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
.L801B21A8:
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    lh $a0, 0x2($s5)
    subu $v0, $v0, $v1
    sll $a0, $a0, 2
    addiu $a0, $a0, -0x800
    subu $s1, $v0, $a0
    mult $s6, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slt $v0, $s3, $s4
    bne $v0, $zero, .L801B1EBC
     addu $v1, $zero, $zero
.L801B2214:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B2224:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_sdust 801B276C StardustRayPlainStarsTask
# WHAT IT DOES: Lets the stars fall that do not spin.
# HOW: As the spinning ones, but they face the camera, darken from the start and have sizes that do not depend on the time.
# Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
.section .text.StardustRayPlainStarsTask, "ax", @progbits
.globl StardustRayPlainStarsTask
StardustRayPlainStarsTask:
    addiu $sp, $sp, -0x40
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_801B95F0)
    addiu $s2, $s2, %lo(D_801B95F0)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(D_801E3226)
    addiu $s1, $s1, %lo(D_801E3226)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B27C0:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B29E0
     addiu $v0, $zero, -0x80
    lbu $v1, 0x0($s1)
    lui $a0, %hi(D_801E3228)
    addiu $a0, $a0, %lo(D_801E3228)
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sb $v0, 0x2($s2)
    sb $v0, 0x1($s2)
    sb $v0, 0x0($s2)
    lui $at, %hi(D_801E323A)
    addiu $at, $at, %lo(D_801E323A)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addu $a0, $s0, $a0
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s2, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B29E0
     nop
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E3230)
    addiu $at, $at, %lo(D_801E3230)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E3234)
    addiu $at, $at, %lo(D_801E3234)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E3236)
    addiu $at, $at, %lo(D_801E3236)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    bgez $v0, .L801B2950
     nop
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    j .L801B2978
     nop
.L801B2950:
    lui $at, %hi(D_801E3236)
    addiu $at, $at, %lo(D_801E3236)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801E3236)
    addiu $at, $at, %lo(D_801E3236)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B2978:
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L801B29B4
     nop
    lui $at, %hi(D_801E3226)
    addiu $at, $at, %lo(D_801E3226)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B29C4
     nop
.L801B29B4:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
.L801B29C4:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801E3226)
    addiu $at, $at, %lo(D_801E3226)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B29E0:
    addiu $s1, $s1, 0x18
    lui $v0, %hi(D_801E3D66)
    addiu $v0, $v0, %lo(D_801E3D66)
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B27C0
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2D0C
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B2A24
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2A24:
    lhu $v0, 0x2($s4)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B2CFC
     sra $v0, $v1, 17
    ori $v1, $zero, 0x6
    subu $s5, $v1, $v0
    slti $v0, $s5, 0x3
    beq $v0, $zero, .L801B2A58
     addu $s3, $zero, $zero
    ori $s5, $zero, 0x3
.L801B2A58:
    blez $s5, .L801B2CFC
     ori $s7, $zero, 0x1400
    lui $s6, 0xB60B
    ori $s6, $s6, 0x60B7
    addu $v1, $zero, $zero
.L801B2A6C:
    addu $a0, $zero, $zero
.L801B2A70:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B2AA0
     slti $v0, $v1, 0x78
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x78
    bne $v0, $zero, .L801B2A70
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x78
.L801B2AA0:
    beq $v0, $zero, .L801B2CFC
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E3226)
    addiu $at, $at, %lo(D_801E3226)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2AEC
     nop
    addiu $v0, $v1, 0xFFF
.L801B2AEC:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042BE0
     subu $s1, $v1, $v0
    mult $v0, $s6
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x50
    mult $v0, $s0
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s4)
    nop
    addu $v0, $v0, $s0
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    lhu $v1, 0x8($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s6
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x32
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E3230)
    addiu $at, $at, %lo(D_801E3230)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 6
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E3234)
    addiu $at, $at, %lo(D_801E3234)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2C8C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B2C8C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E3236)
    addiu $at, $at, %lo(D_801E3236)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2CC4
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B2CC4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $s1, $v0, 0x800
    mult $s7, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E323A)
    addiu $at, $at, %lo(D_801E323A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B2A6C
     addu $v1, $zero, $zero
.L801B2CFC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B2D0C:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
