# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaen2 801B04C8 DrawKaen2Flame
# WHAT IT DOES: Draws one burst of fire.
# HOW: One of three sprites, one picture for each frame. The second flies away and loses an eighth of its speed each frame; the third is smaller.
#      It ends after the last picture.
# Entry: nothing; the running drawing task holds place and step, and in stepC which sprite it is. Exit: the packet pointer moves on.
.section .text.DrawKaen2Flame, "ax", @progbits
.globl DrawKaen2Flame
DrawKaen2Flame:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x3000
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x16($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0504
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
.L801B0504:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(kaen2_flame_request)
    addiu $a0, $a0, %lo(kaen2_flame_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kaen2_flame_animations)
    addiu $at, $at, %lo(kaen2_flame_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D40D0)
    sh $v0, %lo(D_801D40D0)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0644
     ori $v0, $zero, 0x1
    lh $v1, 0x16($s0)
    nop
    bne $v1, $v0, .L801B0608
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lh $a2, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    addu $v1, $a2, $zero
    bgez $a2, .L801B05C4
     sh $v0, 0x6($s0)
    addiu $a2, $a2, 0x7
.L801B05C4:
    sra $v0, $a2, 3
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B05E0
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x7
.L801B05E0:
    sra $v0, $a0, 3
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B05FC
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x7
.L801B05FC:
    sra $v0, $v1, 3
    subu $v0, $a0, $v0
    sh $v0, 0x10($s0)
.L801B0608:
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    sh $v0, 0x2($s0)
    lui $at, %hi(kaen2_flame_animations)
    addiu $at, $at, %lo(kaen2_flame_animations)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0644
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0644:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kaen2 801B0888 DrawKaen2Ball
# WHAT IT DOES: Draws one ball of fire on its way.
# HOW: A tail that points along the way, one of eight models by turns, and a sprite in its front. In frame 8 the ball starts a burst near its place
#      and ends.
# Entry: nothing; the running task holds place and step. Exit: both packet pointers move on.
.section .text.DrawKaen2Ball, "ax", @progbits
.globl DrawKaen2Ball
DrawKaen2Ball:
    addiu $sp, $sp, -0x88
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s2, 0xC
    lui $a0, %hi(kaen2_tail_turn)
    addiu $a0, $a0, %lo(kaen2_tail_turn)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    lui $a1, %hi(kaen2_tail_scale)
    addiu $a1, $a1, %lo(kaen2_tail_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s2)
    lui $a0, %hi(kaen2_tail_request)
    addiu $a0, $a0, %lo(kaen2_tail_request)
    bgez $v1, .L801B094C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B094C:
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(kaen2_packet_pointer)
    lw $a3, %lo(kaen2_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(kaen2_tail_models)
    addiu $at, $at, %lo(kaen2_tail_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x1000
    lui $at, %hi(kaen2_packet_pointer)
    sw $v0, %lo(kaen2_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(kaen2_ball_request)
    addiu $a0, $a0, %lo(kaen2_ball_request)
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
    bne $v1, $zero, .L801B0B24
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s2)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B0B24
     nop
    lui $a0, %hi(DrawKaen2Flame)
    addiu $a0, $a0, %lo(DrawKaen2Flame)
    jal StartDrawTask
     lui $s1, 0x51EB
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    ori $s1, $s1, 0x851F
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s0)
    mult $v0, $s1
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x16($s0)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x190
    addiu $v0, $zero, -0x1
    sh $a1, 0x8($s0)
    sh $v0, 0x0($s2)
.L801B0B24:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_kaen2 801B0B40 RunKaen2
# WHAT IT DOES: Runs the attack against one target.
# HOW: The frames 0, 4 and 8 each start a burst at the attacker and a ball, which is at the target in eight frames, with a sound. Frame 14 throws
#      eight pieces up. The frames 12 to 18 start two bursts each round the target; they fly in a random direction. The hit comes in frame 15, and
#      frame 40 is the end.
# Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
.section .text.RunKaen2, "ax", @progbits
.globl RunKaen2
RunKaen2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0FCC
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0C94
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B0C94
     nop
    lui $a0, %hi(DrawKaen2Flame)
    addiu $a0, $a0, %lo(DrawKaen2Flame)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    lui $a0, %hi(DrawKaen2Ball)
    addiu $a0, $a0, %lo(DrawKaen2Ball)
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s1)
    ori $v0, $zero, 0x2
    sh $v0, 0x16($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0C38
     nop
    addiu $v0, $v0, 0x7
.L801B0C38:
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0C5C
     nop
    addiu $v0, $v0, 0x7
.L801B0C5C:
    sra $v0, $v0, 3
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0C80
     ori $a0, $zero, 0x163
    addiu $v0, $v0, 0x7
.L801B0C80:
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0C94:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B0DC4
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B0CB0:
    lui $a0, %hi(DrawKaen2Stone)
    addiu $a0, $a0, %lo(DrawKaen2Stone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s2
    addiu $a0, $zero, -0xFA
    ori $a1, $zero, 0x64
    addiu $a2, $s0, 0xC
    lhu $t0, 0x10($s1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s0)
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0CB0
     sh $v0, 0x16($s0)
    ori $a0, $zero, 0x7C
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0DC4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0xC
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0F8C
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1B4E
    ori $s2, $s2, 0x81B5
    addiu $s4, $sp, 0x20
.L801B0DEC:
    lui $a0, %hi(DrawKaen2Flame)
    addiu $a0, $a0, %lo(DrawKaen2Flame)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x8($s0)
    mult $v0, $s2
    sra $a0, $v0, 31
    sh $zero, 0x1A($sp)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x258
    jal func_80042BE0
     sh $v0, 0x18($sp)
    mult $v0, $s2
    addiu $a0, $sp, 0x18
    addu $a1, $s4, $zero
    addiu $v1, $zero, -0xA0
    sra $a2, $v0, 31
    sh $zero, 0x10($sp)
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a2
    sll $a2, $v1, 2
    addu $a2, $a2, $v1
    sll $v1, $a2, 4
    subu $v1, $v1, $a2
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x258
    jal RotMatrixYXZ
     sh $v0, 0x1C($sp)
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0DEC
     sh $v1, 0x16($s0)
.L801B0F8C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0FA8
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B0FA8:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0FCC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0FCC:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kaen2 801B0FF0 StartKaen2OnTarget
# WHAT IT DOES: Starts the three fireballs at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number, and the
#      attacker's.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKaen2OnTarget, "ax", @progbits
.globl StartKaen2OnTarget
StartKaen2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunKaen2)
    addiu $a0, $a0, %lo(RunKaen2)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    sh $s2, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
