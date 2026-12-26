# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B4614 GetAlexanderRayColour
# WHAT IT DOES: Gives the colour of a ray for its age.
# HOW: In three equal parts: from grey to blue, then darker, then to black. Past the end it is black.
# Entry: the age, 0 to 0xFFF. Exit: the colour, red in the lowest byte.
.section .text.GetAlexanderRayColour, "ax", @progbits
.globl GetAlexanderRayColour
GetAlexanderRayColour:
    slti $v0, $a0, 0x555
    beq $v0, $zero, .L801B464C
     sll $v0, $a0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $a1, $v0, -0x80
    sll $v0, $a0, 6
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v1, $v0, -0x80
    j .L801B46BC
     ori $a0, $zero, 0x80
.L801B464C:
    addiu $a0, $a0, -0x555
    slti $v0, $a0, 0x555
    beq $v0, $zero, .L801B467C
     sll $v0, $a0, 1
    addu $a0, $a0, $v0
    srl $a1, $a0, 7
    sll $v0, $a0, 6
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v1, $v0, 0x40
    j .L801B46BC
     addiu $a0, $v0, -0x80
.L801B467C:
    addiu $a0, $a0, -0x555
    slti $v0, $a0, 0x555
    bne $v0, $zero, .L801B4694
     sll $v0, $a0, 1
    j .L801B46D8
     addu $v0, $zero, $zero
.L801B4694:
    addu $a0, $a0, $v0
    sll $v0, $a0, 5
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $a1, $v0, 0x20
    addu $v1, $zero, $zero
    sll $v0, $a0, 6
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $a0, $v0, 0x40
.L801B46BC:
    andi $v0, $a1, 0xFF
    andi $v1, $v1, 0xFF
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $v1, $a0, 0xFF
    sll $v1, $v1, 16
    or $v0, $v0, $v1
.L801B46D8:
    jr $ra
     nop

# @routine m_alex 801B46E0 DrawAlexanderRayPiece
# WHAT IT DOES: Draws one slice of a ray: a triangle from the ray's source to two neighbouring points on the ground.
# HOW: The slice carries an age for each of the two points, and in its three frames both go on to the end. Each age gives a colour; the
#      source takes that of the first point. The triangle is half clear.
# Entry: nothing; the running task is the slice: its state is the ray. Exit: the packet pointer moves on.
.section .text.DrawAlexanderRayPiece, "ax", @progbits
.globl DrawAlexanderRayPiece
DrawAlexanderRayPiece:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    addu $a0, $s0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v1, $v1, 5
    lui $at, %hi(light_ray_packet)
    sw $v0, %lo(light_ray_packet)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal SetRotMatrix
     addu $s1, $v1, $v0
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x0($s1)
    lui $v1, %hi(light_ray_sources)
    addiu $v1, $v1, %lo(light_ray_sources)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0x4
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0xC
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v0, %hi(light_ray_packet)
    lw $v0, %lo(light_ray_packet)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t4, $v0, $zero
    lui $v0, %hi(light_ray_packet)
    lw $v0, %lo(light_ray_packet)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t5, $v0, $zero
    lui $v0, %hi(light_ray_packet)
    lw $v0, %lo(light_ray_packet)($v0)
    nop
    addiu $v0, $v0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $v0, %hi(light_ray_work)
    lw $v0, %lo(light_ray_work)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    lui $v0, %hi(light_ray_work)
    lw $v0, %lo(light_ray_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $t1, %hi(light_ray_work)
    lw $t1, %lo(light_ray_work)($t1)
    nop
    addu $t4, $t1, $zero
    swc2 $7, 0x0($t4)
    lui $v0, %hi(light_ray_work)
    lw $v0, %lo(light_ray_work)($v0)
    nop
    lw $v0, 0x8($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B491C
     lui $a2, 0x2AAA
    lh $a1, 0x2($s1)
    ori $a2, $a2, 0xAAAB
    sll $v0, $a1, 12
    mult $v0, $a2
    lh $a3, 0x1C($s1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $t0, $v1, $v0
    ori $v1, $zero, 0x1000
    subu $v0, $v1, $a3
    mult $v0, $t0
    mflo $a0
    addiu $a1, $a1, 0x1
    sll $a1, $a1, 12
    mult $a1, $a2
    lh $s0, 0x1E($s1)
    nop
    subu $v1, $v1, $s0
    mfhi $v0
    sra $a1, $a1, 31
    subu $t0, $v0, $a1
    mult $v1, $t0
    sra $a0, $a0, 12
    addu $a0, $a3, $a0
    mflo $v0
    sra $v0, $v0, 12
    jal GetAlexanderRayColour
     addu $s0, $s0, $v0
    addu $a0, $s0, $zero
    jal GetAlexanderRayColour
     addu $s0, $v0, $zero
    lui $v1, 0x3200
    lui $a1, %hi(light_ray_packet)
    lw $a1, %lo(light_ray_packet)($a1)
    or $v1, $s0, $v1
    sw $v1, 0x4($a1)
    sw $s0, 0xC($a1)
    sw $v0, 0x14($a1)
    lui $v1, %hi(light_ray_work)
    lw $v1, %lo(light_ray_work)($v1)
    lui $v0, 0x600
    sw $v0, 0x0($a1)
    lw $a0, 0x0($v1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    lui $v0, %hi(light_ray_packet)
    lw $v0, %lo(light_ray_packet)($v0)
    nop
    addiu $v0, $v0, 0x1C
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B491C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4958
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B4958
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4958:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B4970 DrawAlexanderBurningLine
# WHAT IT DOES: Draws one piece of the glowing line a ray leaves on the ground.
# HOW: Two quads side by side, bright where they meet and black at the outer edges. Until frame 15 the line is 100 wide to each side and
#      grey; then it grows to 1000 and turns red. The frame it was made in counts too, so all pieces end together.
# Entry: nothing; the running task is the piece: its state is the frame it was made in. Exit: the packet pointer moves on.
.section .text.DrawAlexanderBurningLine, "ax", @progbits
.globl DrawAlexanderBurningLine
DrawAlexanderBurningLine:
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    addu $a0, $s0, $zero
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sll $v1, $v1, 5
    lui $at, %hi(light_line_packet)
    sw $v0, %lo(light_line_packet)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal SetRotMatrix
     addu $s1, $v1, $v0
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    lh $v0, 0x0($s1)
    nop
    addu $a0, $v1, $v0
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B49F0
     ori $s0, $zero, 0x64
    lui $s2, 0x80
    j .L801B4A68
     ori $s2, $s2, 0x8080
.L801B49F0:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B4A60
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sra $v0, $v0, 12
    addiu $s0, $v0, 0x64
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x80
    sll $v0, $v1, 8
    sll $v1, $v1, 16
    ori $v1, $v1, 0x80
    j .L801B4A68
     or $s2, $v0, $v1
.L801B4A60:
    ori $s0, $zero, 0x3E8
    ori $s2, $zero, 0x80
.L801B4A68:
    lui $a0, %hi(light_line_work)
    lw $a0, %lo(light_line_work)($a0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x10($a0)
    sh $v0, 0x0($a0)
    lhu $v0, 0x8($s1)
    lui $v1, %hi(light_line_packet)
    lw $v1, %lo(light_line_packet)($v1)
    subu $v0, $v0, $s0
    sh $v0, 0x4($a0)
    lhu $v0, 0x8($s1)
    sh $zero, 0x12($a0)
    sh $zero, 0x2($a0)
    sh $v0, 0x14($a0)
    lhu $v0, 0xC($s1)
    addiu $a1, $a0, 0x8
    sh $v0, 0x18($a0)
    sh $v0, 0x8($a0)
    lhu $v0, 0x10($s1)
    addiu $a2, $a0, 0x10
    subu $v0, $v0, $s0
    sh $v0, 0xC($a0)
    lhu $v0, 0x10($s1)
    addiu $a3, $a0, 0x18
    sh $zero, 0x1A($a0)
    sh $zero, 0xA($a0)
    sh $v0, 0x1C($a0)
    addiu $v0, $v1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $v1, 0x18
    addiu $v1, $v1, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $a0, 0x20
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x24
    sw $v1, 0x1C($sp)
    jal RotTransPers4
     sw $v0, 0x24($sp)
    lui $v0, %hi(light_line_work)
    lw $v0, %lo(light_line_work)($v0)
    nop
    lw $v0, 0x24($v0)
    lui $s3, 0x6
    and $v0, $v0, $s3
    bne $v0, $zero, .L801B4B78
     lui $v0, 0x3A00
    lui $a1, %hi(light_line_packet)
    lw $a1, %lo(light_line_packet)($a1)
    nop
    sw $v0, 0xC($a1)
    sw $v0, 0x4($a1)
    sw $s2, 0x1C($a1)
    sw $s2, 0x14($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, 0x800
    sw $v0, 0x0($a1)
    jal AddPrim
     addiu $a0, $a0, 0x406C
    lui $v0, %hi(light_line_packet)
    lw $v0, %lo(light_line_packet)($v0)
    nop
    addiu $v0, $v0, 0x24
    lui $at, %hi(light_line_packet)
    sw $v0, %lo(light_line_packet)($at)
.L801B4B78:
    lui $a0, %hi(light_line_work)
    lw $a0, %lo(light_line_work)($a0)
    nop
    addiu $a1, $a0, 0x8
    addiu $a2, $a0, 0x10
    addiu $a3, $a0, 0x18
    lhu $v0, 0x4($a0)
    lhu $v1, 0xC($a0)
    addu $v0, $v0, $s0
    sh $v0, 0x4($a0)
    lhu $v0, 0x14($a0)
    addu $v1, $v1, $s0
    sh $v1, 0xC($a0)
    addu $v0, $v0, $s0
    sh $v0, 0x14($a0)
    lhu $v0, 0x1C($a0)
    lui $v1, %hi(light_line_packet)
    lw $v1, %lo(light_line_packet)($v1)
    addu $v0, $v0, $s0
    sh $v0, 0x1C($a0)
    addiu $v0, $v1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $v1, 0x18
    addiu $v1, $v1, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $a0, 0x20
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x24
    sw $v1, 0x1C($sp)
    jal RotTransPers4
     sw $v0, 0x24($sp)
    lui $v0, %hi(light_line_work)
    lw $v0, %lo(light_line_work)($v0)
    nop
    lw $v0, 0x24($v0)
    nop
    and $v0, $v0, $s3
    bne $v0, $zero, .L801B4C68
     lui $v0, 0x3A00
    lui $a1, %hi(light_line_packet)
    lw $a1, %lo(light_line_packet)($a1)
    or $v1, $s2, $v0
    sw $v1, 0xC($a1)
    sw $v1, 0x4($a1)
    sw $v0, 0x1C($a1)
    sw $v0, 0x14($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, 0x800
    sw $v0, 0x0($a1)
    jal AddPrim
     addiu $a0, $a0, 0x406C
    lui $v0, %hi(light_line_packet)
    lw $v0, %lo(light_line_packet)($v0)
    nop
    addiu $v0, $v0, 0x24
    lui $at, %hi(light_line_packet)
    sw $v0, %lo(light_line_packet)($at)
.L801B4C68:
    lui $v0, %hi(light_line_packet)
    lw $v0, %lo(light_line_packet)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4CB4
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B4CB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4CB4:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_alex 801B4CD4 RunAlexanderRay
# WHAT IT DOES: Sweeps one ray over the ground for 15 frames.
# HOW: The point it hits runs along an oval with a second swing on top, turned as a whole and 5000 away. Each frame makes two steps, and
#      each step a slice of the ray and a piece of the line between the old and the new point. From frame 10 on the slices are
#      born older, so the ray dies away.
# Entry: nothing; the running task holds the two angles, their speeds, the turn (place.vz) and the swing (valueD). Exit:
#        nothing.
.section .text.RunAlexanderRay, "ax", @progbits
.globl RunAlexanderRay
RunAlexanderRay:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5064
     addu $s1, $v0, $v1
    addu $s2, $zero, $zero
    lui $s3, 0x6666
    lui $a0, %hi(light_sweep_work)
    lw $a0, %lo(light_sweep_work)($a0)
    ori $s3, $s3, 0x6667
    sh $zero, 0x0($a0)
    lhu $v0, 0x8($s1)
    addiu $a1, $a0, 0x10
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
.L801B4D3C:
    lh $a0, 0x4($s1)
    jal rcos
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(light_sweep_work)
    lw $v0, %lo(light_sweep_work)($v0)
    srl $v1, $v1, 9
    sh $v1, 0x8($v0)
    sh $zero, 0xA($v0)
    lh $a0, 0x4($s1)
    jal rsin
     nop
    lh $a0, 0x6($s1)
    jal rsin
     addu $s0, $v0, $zero
    lh $v1, 0x18($s1)
    nop
    mult $v1, $v0
    lui $a3, %hi(light_sweep_work)
    lw $a3, %lo(light_sweep_work)($a3)
    nop
    addiu $a0, $a3, 0x10
    addiu $a1, $a3, 0x8
    addu $a2, $a1, $zero
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0xC($a3)
    lui $v1, %hi(light_sweep_work)
    lw $v1, %lo(light_sweep_work)($v1)
    nop
    lhu $v0, 0xC($v1)
    nop
    addiu $v0, $v0, 0x1388
    sh $v0, 0xC($v1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    lh $a0, 0x4($s1)
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x6($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(light_sweep_work)
    lw $v0, %lo(light_sweep_work)($v0)
    srl $v1, $v1, 9
    sh $v1, 0x0($v0)
    sh $zero, 0x2($v0)
    lh $a0, 0x4($s1)
    jal rsin
     nop
    lh $a0, 0x6($s1)
    jal rsin
     addu $s0, $v0, $zero
    lh $v1, 0x18($s1)
    nop
    mult $v1, $v0
    lui $a1, %hi(light_sweep_work)
    lw $a1, %lo(light_sweep_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    addu $a2, $a1, $zero
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $v1, %hi(light_sweep_work)
    lw $v1, %lo(light_sweep_work)($v1)
    nop
    lhu $v0, 0x4($v1)
    lui $a0, %hi(DrawAlexanderRayPiece)
    addiu $a0, $a0, %lo(DrawAlexanderRayPiece)
    addiu $v0, $v0, 0x1388
    jal StartEffectTask
     sh $v0, 0x4($v1)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $t0, $v0, $v1
    ori $v0, $zero, 0x1
    lhu $v1, 0x0($s1)
    subu $v0, $v0, $s2
    sh $v0, 0x2($t0)
    sh $v1, 0x0($t0)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B4F1C
     addiu $v1, $v1, -0xA
    sh $zero, 0x1C($t0)
    j .L801B4F60
     sh $zero, 0x1E($t0)
.L801B4F1C:
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    sll $a0, $v1, 12
    mult $a0, $s3
    mfhi $v0
    addiu $v1, $v1, 0x1
    sll $v1, $v1, 12
    mult $v1, $s3
    sra $a0, $a0, 31
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sra $v1, $v1, 31
    sh $v0, 0x1E($t0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x1C($t0)
.L801B4F60:
    lui $v0, %hi(light_sweep_work)
    lw $v0, %lo(light_sweep_work)($v0)
    nop
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
    swl $a0, 0xB($t0)
    swr $a0, 0x8($t0)
    lui $v0, %hi(light_sweep_work)
    lw $v0, %lo(light_sweep_work)($v0)
    lui $a0, %hi(DrawAlexanderBurningLine)
    addiu $a0, $a0, %lo(DrawAlexanderBurningLine)
    lwl $v1, 0xB($v0)
    lwr $v1, 0x8($v0)
    lwl $a1, 0xF($v0)
    lwr $a1, 0xC($v0)
    swl $v1, 0xF($t0)
    swr $v1, 0xC($t0)
    swl $a1, 0x13($t0)
    swr $a1, 0x10($t0)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x2($s1)
    lui $a1, %hi(light_sweep_work)
    lw $a1, %lo(light_sweep_work)($a1)
    addu $t0, $v0, $v1
    sh $a0, 0x0($t0)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($t0)
    swr $v0, 0x4($t0)
    swl $v1, 0xB($t0)
    swr $v1, 0x8($t0)
    lui $v0, %hi(light_sweep_work)
    lw $v0, %lo(light_sweep_work)($v0)
    nop
    lwl $v1, 0xB($v0)
    lwr $v1, 0x8($v0)
    lwl $a0, 0xF($v0)
    lwr $a0, 0xC($v0)
    swl $v1, 0xF($t0)
    swr $v1, 0xC($t0)
    swl $a0, 0x13($t0)
    swr $a0, 0x10($t0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B4D3C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B5064
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B5064:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
