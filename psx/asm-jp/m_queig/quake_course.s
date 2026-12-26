# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queig 801B2818 DrawQuake3GroundFlash
# WHAT IT DOES: Lights up a square of the ground for one frame.
# HOW: One half clear textured face that lies flat, 5120 wide. The task ends at once.
# Entry: nothing; the running task holds the middle. Exit: the packet pointer moves on.
.section .text.DrawQuake3GroundFlash, "ax", @progbits
.globl DrawQuake3GroundFlash
DrawQuake3GroundFlash:
    addiu $sp, $sp, -0x98
    addiu $a0, $sp, 0x28
    sw $s0, 0x88($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    sw $s1, 0x8C($sp)
    lui $s1, %hi(current_effect_task)
    lh $s1, %lo(current_effect_task)($s1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x2C($sp)
    sll $s1, $s1, 5
    jal RotMatrix
     addu $s1, $s1, $v0
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x60
    addiu $a1, $sp, 0x68
    addiu $a2, $sp, 0x70
    addiu $v1, $zero, -0xA00
    ori $v0, $zero, 0xA00
    sh $v0, 0x64($sp)
    sh $v0, 0x68($sp)
    sh $v0, 0x6C($sp)
    sh $v0, 0x78($sp)
    addiu $v0, $sp, 0x80
    sh $v1, 0x60($sp)
    sh $zero, 0x62($sp)
    sh $zero, 0x6A($sp)
    sh $v1, 0x70($sp)
    sh $zero, 0x72($sp)
    sh $v1, 0x74($sp)
    sh $zero, 0x7A($sp)
    sh $v1, 0x7C($sp)
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x84
    lui $s0, %hi(quake3_packet)
    lw $s0, %lo(quake3_packet)($s0)
    addiu $a3, $sp, 0x78
    sw $v0, 0x24($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    lui $a0, 0x2E80
    ori $a0, $a0, 0x8080
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $v1, $zero, 0x9
    sb $v1, 0x3($s0)
    ori $v1, $zero, 0x2C
    sb $v1, 0x7($s0)
    ori $v1, $zero, 0x2D
    sh $v1, 0x16($s0)
    ori $v1, $zero, 0x7A88
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x8000
    sh $v1, 0xC($s0)
    ori $v1, $zero, 0x8080
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0xFF00
    sh $v1, 0x1C($s0)
    ori $v1, $zero, 0xFF80
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    lui $a2, 0xFF00
    sw $a0, 0x4($s0)
    sh $v1, 0x24($s0)
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    lw $a0, 0x0($s0)
    addu $v0, $v0, $v1
    lw $v1, 0x70($v0)
    and $a0, $a0, $a2
    and $v1, $v1, $a1
    or $a0, $a0, $v1
    and $a1, $s0, $a1
    sw $a0, 0x0($s0)
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0x28
    lui $at, %hi(quake3_packet)
    sw $s0, %lo(quake3_packet)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a1
    sw $v1, 0x70($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_queig 801B29E0 DrawQuake3Light
# WHAT IT DOES: Draws one streak of light that turns on the ground.
# HOW: One of four half clear models. In its first seven frames it opens from nothing to its full width, keeps it for two, and closes again.
#      It turns by 64 a frame and ends at frame 16.
# Entry: nothing; the running task holds place, turns, radius, model and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake3Light, "ax", @progbits
.globl DrawQuake3Light
DrawQuake3Light:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    lhu $v1, 0x10($s1)
    addiu $a1, $sp, 0x20
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x7
    beq $v0, $zero, .L801B2A70
     ori $v0, $zero, 0x7
    lh $v1, 0x18($s1)
    j .L801B2A8C
     subu $v0, $v0, $a0
.L801B2A70:
    slti $v0, $a0, 0x9
    beq $v0, $zero, .L801B2A88
     addiu $v0, $a0, -0x9
    lh $v1, 0x12($s1)
    j .L801B2AA4
     addiu $s0, $sp, 0x20
.L801B2A88:
    lh $v1, 0x18($s1)
.L801B2A8C:
    nop
    mult $v1, $v0
    lh $v1, 0x12($s1)
    mflo $v0
    subu $v1, $v1, $v0
    addiu $s0, $sp, 0x20
.L801B2AA4:
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1000
    sw $v1, 0x40($sp)
    sw $v0, 0x44($sp)
    lh $v0, 0x12($s1)
    addiu $a1, $sp, 0x40
    jal ScaleMatrix
     sw $v0, 0x48($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x14($s1)
    lui $a3, %hi(quake3_packet)
    lw $a3, %lo(quake3_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(quake3_light_models)
    addiu $at, $at, %lo(quake3_light_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(quake3_packet)
    sw $v0, %lo(quake3_packet)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B2B78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2B78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2BA4
     nop
    lhu $v1, 0x2($s1)
    lhu $v0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, -0x40
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B2BA4:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_queig 801B2BBC RunQuake3OnMany
# WHAT IT DOES: Starts the parts of the spell on several targets, each at its frame.
# HOW: Twelve streaks of light, whose frames, turns and sizes stand in tables, and seven flashes of the ground beside the middle. The large rock and
#      its dust start at frame 12, before the last lights. The task ends when all the lights have started.
# Entry: nothing; the running task holds the middle of the targets and the radius. Exit: nothing.
.section .text.RunQuake3OnMany, "ax", @progbits
.globl RunQuake3OnMany
RunQuake3OnMany:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B2F18
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $v1, 0xC($s2)
    nop
    slti $v0, $v1, 0xC
    beq $v0, $zero, .L801B2D3C
     nop
    bltz $v1, .L801B2D3C
     sll $v0, $v1, 1
    lh $v1, 0x2($s2)
    lui $at, %hi(quake3_light_frames_many)
    addiu $at, $at, %lo(quake3_light_frames_many)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B2D44
     nop
    lui $a0, %hi(DrawQuake3Light)
    addiu $a0, $a0, %lo(DrawQuake3Light)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0xC($s1)
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    sh $zero, 0xE($s1)
    lh $v0, 0xC($s2)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(quake3_light_turns_many)
    addiu $at, $at, %lo(quake3_light_turns_many)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($s1)
    lh $v0, 0xC($s2)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 1
    lui $at, %hi(quake3_light_sizes_many)
    addiu $at, $at, %lo(quake3_light_sizes_many)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mflo $v0
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $a1, 0x9249
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sh $v1, 0x12($s1)
    lhu $v1, 0x12($s1)
    ori $a1, $a1, 0x2493
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a1
    lhu $v0, 0xC($s2)
    nop
    andi $v0, $v0, 0x3
    sra $v1, $v1, 31
    sh $v0, 0x14($s1)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    lhu $v0, 0xC($s2)
    nop
    addiu $v0, $v0, 0x1
    j .L801B2D44
     sh $v0, 0xC($s2)
.L801B2D3C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2D44:
    lh $v1, 0x1C($s2)
    nop
    slti $v0, $v1, 0x7
    beq $v0, $zero, .L801B2E04
     nop
    bltz $v1, .L801B2E04
     sll $v0, $v1, 1
    lh $v1, 0x2($s2)
    lui $at, %hi(quake3_flash_frames)
    addiu $at, $at, %lo(quake3_flash_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B2E04
     nop
    lui $a0, %hi(DrawQuake3GroundFlash)
    addiu $a0, $a0, %lo(DrawQuake3GroundFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    lh $v1, 0x1C($s2)
    lhu $a0, 0x4($s2)
    sll $v1, $v1, 1
    lui $at, %hi(quake3_flash_x)
    addiu $at, $at, %lo(quake3_flash_x)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $s1, $v0, $a1
    sh $zero, 0x6($s1)
    addu $a0, $a0, $v1
    sh $a0, 0x4($s1)
    lh $v0, 0x1C($s2)
    lhu $v1, 0x8($s2)
    sll $v0, $v0, 1
    lui $at, %hi(quake3_flash_z)
    addiu $at, $at, %lo(quake3_flash_z)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lhu $v0, 0x1C($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1C($s2)
.L801B2E04:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B2F08
     nop
    lui $a0, %hi(DrawQuake3LargeRock)
    addiu $a0, $a0, %lo(DrawQuake3LargeRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $s1, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lui $a0, 0x2AAA
    sh $zero, 0x12($s1)
    lhu $v1, 0x12($s2)
    ori $a0, $a0, 0xAAAB
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    lui $a1, %hi(quake3_rock_second_shape)
    addiu $a1, $a1, %lo(quake3_rock_second_shape)
    lui $a2, %hi(quake3_rock_shape_steps)
    addiu $a2, $a2, %lo(quake3_rock_shape_steps)
    sh $zero, 0x16($s1)
    lui $a0, %hi(quake3_rock_first_shape)
    addiu $a0, $a0, %lo(quake3_rock_first_shape)
    ori $v0, $zero, 0x400
    sra $v1, $v1, 31
    sh $v0, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    jal MakeQuake3ShapeSteps
     sh $v0, 0x14($s1)
    lui $a0, %hi(DrawQuake3Dust)
    addiu $a0, $a0, %lo(DrawQuake3Dust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0x14($s1)
    nop
    sh $v1, 0x12($v0)
    lhu $a0, 0x14($s1)
    nop
    sll $v1, $a0, 16
    sra $v1, $v1, 17
    addu $a0, $a0, $v1
    sh $a0, 0x14($v0)
.L801B2F08:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2F18:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_queig 801B2F34 RunQuake3OnOne
# WHAT IT DOES: Starts the parts of the spell on a single target, each at its frame.
# HOW: Eight streaks of light from tables of their own, and the rock at frame 8. There are no flashes and no dust.
# Entry: nothing; the running task holds the target's place and the radius. Exit: nothing.
.section .text.RunQuake3OnOne, "ax", @progbits
.globl RunQuake3OnOne
RunQuake3OnOne:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B3174
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $v1, 0xC($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B30B0
     nop
    bltz $v1, .L801B30B0
     sll $v0, $v1, 1
    lh $v1, 0x2($s0)
    lui $at, %hi(quake3_light_frames_one)
    addiu $at, $at, %lo(quake3_light_frames_one)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B30B8
     nop
    lui $a0, %hi(DrawQuake3Light)
    addiu $a0, $a0, %lo(DrawQuake3Light)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    sh $zero, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $zero, 0xE($a2)
    lh $v0, 0xC($s0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(quake3_light_turns_one)
    addiu $at, $at, %lo(quake3_light_turns_one)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($a2)
    lh $v0, 0xC($s0)
    lh $v1, 0x12($s0)
    sll $v0, $v0, 1
    lui $at, %hi(quake3_light_sizes_one)
    addiu $at, $at, %lo(quake3_light_sizes_one)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mflo $v0
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $a1, 0x9249
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sh $v1, 0x12($a2)
    lhu $v1, 0x12($a2)
    ori $a1, $a1, 0x2493
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a1
    lhu $v0, 0xC($s0)
    nop
    andi $v0, $v0, 0x3
    sra $v1, $v1, 31
    sh $v0, 0x14($a2)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x18($a2)
    lhu $v0, 0xC($s0)
    nop
    addiu $v0, $v0, 0x1
    j .L801B30B8
     sh $v0, 0xC($s0)
.L801B30B0:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B30B8:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B3164
     nop
    lui $a0, %hi(DrawQuake3SmallRock)
    addiu $a0, $a0, %lo(DrawQuake3SmallRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x2AAA
    sh $zero, 0x12($a2)
    lhu $v1, 0x12($s0)
    ori $a0, $a0, 0xAAAB
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    lui $a1, %hi(quake3_rock_second_shape)
    addiu $a1, $a1, %lo(quake3_rock_second_shape)
    sh $zero, 0x16($a2)
    lui $a0, %hi(quake3_rock_first_shape)
    addiu $a0, $a0, %lo(quake3_rock_first_shape)
    ori $v0, $zero, 0x400
    sra $v1, $v1, 31
    sh $v0, 0x18($a2)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($a2)
    lui $a2, %hi(quake3_rock_shape_steps)
    addiu $a2, $a2, %lo(quake3_rock_shape_steps)
    jal MakeQuake3ShapeSteps
     nop
.L801B3164:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3174:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_queig 801B318C SetUpQuake3
# WHAT IT DOES: Sets the spell up for its targets.
# HOW: Counts them. A single one gets the smaller rock at its feet, with a radius from the size of its body, at most 1900. Several get the large
#      one in their middle. Then the pieces of the rock are made from its second shape, and the model gets its first shape. It runs once.
# Entry: nothing; the targets are in the spell's global. Exit: nothing.
.section .text.SetUpQuake3, "ax", @progbits
.globl SetUpQuake3
SetUpQuake3:
    addiu $sp, $sp, -0x28
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(quake3_targets)
    lw $a2, %lo(quake3_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sllv $v0, $a1, $v1
.L801B31BC:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B31D8
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B31D8
     nop
    addu $s2, $v1, $zero
.L801B31D8:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B31BC
     sllv $v0, $a1, $v1
    addiu $v1, $zero, -0x1
    lui $s3, %hi(D_1F800000)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $v0, %hi(quake3_rock_model)
    addiu $v0, $v0, %lo(quake3_rock_model)
    sw $v0, %lo(D_1F800000)($s3)
    lui $v0, %hi(quake3_rock_second_shape)
    addiu $v0, $v0, %lo(quake3_rock_second_shape)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B3308
     nop
    lui $a0, %hi(RunQuake3OnOne)
    addiu $a0, $a0, %lo(RunQuake3OnOne)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sh $zero, 0xC($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sh $zero, 0x6($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x200
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B32C8
     ori $v0, $zero, 0x76C
    sh $v0, 0x12($s1)
.L801B32C8:
    lui $a0, %hi(quake3_targets)
    lw $a0, %lo(quake3_targets)($a0)
    ori $v0, $zero, 0xB
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x58
    j .L801B337C
     nop
.L801B3308:
    lui $a0, %hi(RunQuake3OnMany)
    addiu $a0, $a0, %lo(RunQuake3OnMany)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a0, %hi(quake3_targets)
    lw $a0, %lo(quake3_targets)($a0)
    addiu $a1, $s1, 0x4
    sh $zero, 0x1C($s1)
    jal GetTargetsCentre
     sh $zero, 0xC($s1)
    lui $a0, %hi(quake3_targets)
    lw $a0, %lo(quake3_targets)($a0)
    ori $v0, $zero, 0x800
    sh $v0, 0x12($s1)
    ori $v0, $zero, 0xB
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x58
    jal PlayEffectSound
     ori $a3, $zero, 0x59
.L801B337C:
    jal PrepareQuake3Pieces
     addu $a0, $s3, $zero
    lui $a0, %hi(quake3_rock_first_shape)
    addiu $a0, $a0, %lo(quake3_rock_first_shape)
    jal SetQuake3RockPoints
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
