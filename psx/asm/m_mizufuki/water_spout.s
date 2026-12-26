# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mizufuki 801B008C DrawMizufukiSplash
# WHAT IT DOES: Draws one splash at the target.
# HOW: One of two animated sprites, three times as large as life, one picture for each frame. It ends with its last picture.
# Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
.section .text.DrawMizufukiSplash, "ax", @progbits
.globl DrawMizufukiSplash
DrawMizufukiSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D1D38)
    addiu $v1, $v1, %lo(D_801D1D38)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(mizufuki_splash_animations)
    addiu $at, $at, %lo(mizufuki_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(mizufuki_splash_animations)
    addiu $s1, $s1, %lo(mizufuki_splash_animations)
    bne $v0, $zero, .L801B0164
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0164
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0164:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mizufuki 801B0234 DrawMizufukiSpray
# WHAT IT DOES: Draws one drop of water that flies from the target and moves it on.
# HOW: One grey point of the screen. Its step gets a quarter shorter in each frame; it ends after 10 frames.
# Entry: nothing; the running drawing task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawMizufukiSpray, "ax", @progbits
.globl DrawMizufukiSpray
DrawMizufukiSpray:
    addiu $sp, $sp, -0x40
    sw $s0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    addu $a0, $v0, $zero
    blez $a0, .L801B02DC
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x4($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B02DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0398
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lh $a2, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    addu $v1, $a2, $zero
    bgez $a2, .L801B0330
     sh $v0, 0x6($s1)
    addiu $a2, $a2, 0x3
.L801B0330:
    sra $v0, $a2, 2
    lh $a0, 0xE($s1)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s1)
    bgez $a0, .L801B034C
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x3
.L801B034C:
    sra $v0, $a0, 2
    lh $v1, 0x10($s1)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s1)
    bgez $v1, .L801B0368
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x3
.L801B0368:
    sra $v0, $v1, 2
    lhu $v1, 0x2($s1)
    subu $v0, $a0, $v0
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0xA
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    bne $v1, $v0, .L801B0398
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0398:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_mizufuki 801B0498 DrawMizufukiSwirl
# WHAT IT DOES: Draws one swirl of water round the fountain and moves it on.
# HOW: The sprite goes round the task's place, 200 higher and 100 farther out in each frame. It ends after 16 frames.
# Entry: nothing; the running task holds the middle, the angle in valueC, the distance in stepC and which sprite in stepD. Exit: the packet
#        pointer moves on.
.section .text.DrawMizufukiSwirl, "ax", @progbits
.globl DrawMizufukiSwirl
DrawMizufukiSwirl:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rcos
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lhu $v0, 0x6($s0)
    addu $a2, $zero, $zero
    jal PlaceScaledBillboard
     sh $v0, 0x12($sp)
    lui $a0, %hi(mizufuki_swirl_request)
    addiu $a0, $a0, %lo(mizufuki_swirl_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(mizufuki_swirl_animations)
    addiu $at, $at, %lo(mizufuki_swirl_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B05CC
     nop
    lhu $v1, 0x14($s0)
    lhu $v0, 0x6($s0)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s0)
    lhu $v1, 0x16($s0)
    addiu $v0, $v0, -0xC8
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x16($s0)
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B05CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05CC:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mizufuki 801B05E0 DrawMizufukiDrop
# WHAT IT DOES: Draws one drop that the fountain throws out and moves it on.
# HOW: A sprite of half its size. It falls faster by 10 in each frame and gets darker from frame 12 on; it ends after 20 frames.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawMizufukiDrop, "ax", @progbits
.globl DrawMizufukiDrop
DrawMizufukiDrop:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0628
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s1, $v0, $v1
.L801B0628:
    addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x800
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    sll $v0, $s1, 4
    lui $v1, %hi(D_801D1D74)
    addiu $v1, $v1, %lo(D_801D1D74)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D1D76)
    sb $v0, %lo(D_801D1D76)($at)
    lui $at, %hi(D_801D1D75)
    sb $v0, %lo(D_801D1D75)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B06F0
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B06F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06F0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mizufuki 801B0708 DrawMizufukiFountain
# WHAT IT DOES: Draws the fountain and starts what flies out of it.
# HOW: A model that turns by 0x40 in each frame. It gets lighter in the first 16 frames and darker from frame 30 on. In the first 37 frames it
#      starts two puffs on opposite sides that go round with the frames, one swirl and two drops, each frame. It ends after 45 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on, and the fountain's light changes.
.section .text.DrawMizufukiFountain, "ax", @progbits
.globl DrawMizufukiFountain
DrawMizufukiFountain:
    addiu $sp, $sp, -0x70
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x38
    sw $ra, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0x2($s2)
    addu $a1, $s0, $zero
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lui $a1, %hi(mizufuki_fountain_scale)
    addiu $a1, $a1, %lo(mizufuki_fountain_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x18
    addiu $v0, $v0, 0x190
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D1D96)
    addiu $v1, $v1, %lo(D_801D1D96)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(mizufuki_fountain_light)
    lhu $v0, %lo(mizufuki_fountain_light)($v0)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B0AC4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x25
    beq $v0, $zero, .L801B0A48
     nop
    addu $s3, $zero, $zero
.L801B081C:
    lui $a0, %hi(DrawMizufukiPuff)
    addiu $a0, $a0, %lo(DrawMizufukiPuff)
    jal StartEffectTask
     sll $s0, $s3, 16
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s4
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    sra $s0, $s0, 5
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    jal rsin
     addu $a0, $a0, $s0
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    srl $v1, $v1, 11
    sh $v1, 0xC($s1)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    jal rcos
     addu $a0, $a0, $s0
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    srl $v1, $v1, 11
    addiu $v0, $zero, -0xB4
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x2
    sh $v1, 0x10($s1)
    bne $a0, $zero, .L801B081C
     sh $v0, 0xE($s1)
    lui $a0, %hi(DrawMizufukiSwirl)
    addiu $a0, $a0, %lo(DrawMizufukiSwirl)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s4
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B092C
     addu $s3, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B092C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
    jal func_80042DA8
     sh $zero, 0x16($s1)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s1)
.L801B095C:
    lui $a0, %hi(DrawMizufukiDrop)
    addiu $a0, $a0, %lo(DrawMizufukiDrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B09A8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B09A8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0xC($s1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x64
    subu $v1, $v1, $v0
    bne $a1, $zero, .L801B095C
     sh $v1, 0xE($s1)
.L801B0A48:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0A74
     nop
    lui $v0, %hi(mizufuki_fountain_light)
    lhu $v0, %lo(mizufuki_fountain_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(mizufuki_fountain_light)
    sh $v0, %lo(mizufuki_fountain_light)($at)
.L801B0A74:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0AA0
     ori $v1, $zero, 0x2D
    lui $v0, %hi(mizufuki_fountain_light)
    lhu $v0, %lo(mizufuki_fountain_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(mizufuki_fountain_light)
    sh $v0, %lo(mizufuki_fountain_light)($at)
.L801B0AA0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0AC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0AC4:
    lw $ra, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_mizufuki 801B0AE8 DrawMizufukiWater
# WHAT IT DOES: Draws one lump of the stream of water and moves it on.
# HOW: A sprite that is larger the earlier it was started. In the frame it reaches the target it ends; the first one of its group then starts a
#      splash near the target's middle and ten drops that fly off in random directions. It ends after 20 frames at the latest.
# Entry: nothing; the running task holds place and step, its number in the group in target, and its size in stepD. Exit: the packet pointer moves on.
.section .text.DrawMizufukiWater, "ax", @progbits
.globl DrawMizufukiWater
DrawMizufukiWater:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a2, $zero, $zero
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $v0, 0x1A($s1)
    addiu $a0, $s1, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x1000
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $a0, %hi(mizufuki_water_request)
    addiu $a0, $a0, %lo(mizufuki_water_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B0E20
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($s1)
    lh $a0, 0x2($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lui $v1, %hi(mizufuki_arrival_frame)
    lh $v1, %lo(mizufuki_arrival_frame)($v1)
    addiu $v0, $v0, 0x80
    bne $a0, $v1, .L801B0DFC
     sh $v0, 0x14($s1)
    lh $v0, 0x1C($s1)
    nop
    bne $v0, $zero, .L801B0DF8
     addiu $v0, $zero, -0x1
    lui $a0, %hi(DrawMizufukiSplash)
    addiu $a0, $a0, %lo(DrawMizufukiSplash)
    jal StartEffectTask
     addu $s3, $zero, $zero
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    addiu $a2, $s2, 0x4
    lui $a0, %hi(mizufuki_target)
    lh $a0, %lo(mizufuki_target)($a0)
    lui $s0, 0x51EB
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x851F
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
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
    jal func_80042DA8
     sh $a1, 0x4($s2)
    mult $v0, $s0
    lhu $a1, 0x6($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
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
    jal func_80042DA8
     sh $a1, 0x6($s2)
    mult $v0, $s0
    addiu $s0, $sp, 0x20
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x1A($s2)
    addiu $a1, $a1, -0x190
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
    sh $a1, 0x8($s2)
.L801B0D08:
    lui $a0, %hi(DrawMizufukiSpray)
    addiu $a0, $a0, %lo(DrawMizufukiSpray)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lui $a0, %hi(mizufuki_target)
    lh $a0, %lo(mizufuki_target)($a0)
    addu $s2, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    sh $zero, 0x18($sp)
    jal func_80042DA8
     sh $zero, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA
    jal func_80042DA8
     sh $v0, 0x1C($sp)
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s2, 0xC
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0D08
     addiu $v0, $zero, -0x1
.L801B0DF8:
    sh $v0, 0x0($s1)
.L801B0DFC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E20:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mizufuki 801B0E40 RunMizufuki
# WHAT IT DOES: Runs the attack at one target.
# HOW: Frame 0 starts a burst at the attacker, frames 0 to 4 eight lumps of the stream each. Frames 10 to 18 start one splash each, once round
#      the target. Frame 15 starts the fountain with its sound, frame 55 tells the battle of the hit. The task ends after 70 frames
#      and the stage gets light again. It stands still while the battle is paused.
# Entry: nothing; the running task holds the attacker's place, the stream's step and the target's number. Exit: nothing.
.section .text.RunMizufuki, "ax", @progbits
.globl RunMizufuki
RunMizufuki:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1230
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0ECC
     slti $v0, $v0, 0x5
    lui $a0, %hi(DrawMizufukiBurst)
    addiu $a0, $a0, %lo(DrawMizufukiBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x5
.L801B0ECC:
    beq $v0, $zero, .L801B108C
     nop
    addu $s0, $zero, $zero
.L801B0ED8:
    lui $a0, %hi(DrawMizufukiWater)
    addiu $a0, $a0, %lo(DrawMizufukiWater)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    ori $v1, $zero, 0x7
    sh $v0, 0x8($s1)
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    lh $a0, 0xC($s2)
    subu $a1, $v1, $v0
    mult $a0, $a1
    mflo $v1
    bgez $v1, .L801B0F3C
     nop
    addiu $v1, $v1, 0x7
.L801B0F3C:
    lhu $v0, 0x4($s1)
    sra $v1, $v1, 3
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lh $v0, 0xE($s2)
    nop
    mult $v0, $a1
    mflo $v1
    bgez $v1, .L801B0F68
     nop
    addiu $v1, $v1, 0x7
.L801B0F68:
    lhu $v0, 0x6($s1)
    sra $v1, $v1, 3
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lh $v0, 0x10($s2)
    nop
    mult $v0, $a1
    mflo $v1
    bgez $v1, .L801B0F94
     nop
    addiu $v1, $v1, 0x7
.L801B0F94:
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 3
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x10($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0FF8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0FF8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x14($s1)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x18($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a2, $s0, 0x1
    sh $s0, 0x1C($s1)
    addu $s0, $a2, $zero
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lh $v1, 0x1A($s1)
    slti $a2, $a2, 0x8
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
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
    addu $a1, $a1, $v0
    bne $a2, $zero, .L801B0ED8
     sh $a1, 0x16($s1)
.L801B108C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B10A8
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B10A8:
    lhu $s0, 0x2($s2)
    nop
    addiu $v0, $s0, -0xA
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B1184
     sll $s0, $s0, 16
    lui $a0, %hi(DrawMizufukiSplash)
    addiu $a0, $a0, %lo(DrawMizufukiSplash)
    sra $s0, $s0, 7
    jal StartEffectTask
     addiu $s0, $s0, -0x1800
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x4($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s1)
    ori $v1, $zero, 0x1
    sh $v1, 0x1A($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x6($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s1)
.L801B1184:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B1200
     nop
    lui $a0, %hi(DrawMizufukiFountain)
    addiu $a0, $a0, %lo(DrawMizufukiFountain)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    ori $a0, $zero, 0x1BE
    sh $zero, 0x6($s1)
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B1200:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1230
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1230:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_mizufuki 801B124C StartMizufukiOnTarget
# WHAT IT DOES: Starts the attack at one target.
# HOW: The task gets the attacker's place and a step of 1000 towards the target. From the way in z it works out in which frame the stream
#      reaches the target.
# Entry: the target's number, the attacker's number. Exit: that frame and the target in the program's globals.
.section .text.StartMizufukiOnTarget, "ax", @progbits
.globl StartMizufukiOnTarget
StartMizufukiOnTarget:
    addiu $sp, $sp, -0x48
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x38($sp)
    lui $a0, %hi(RunMizufuki)
    addiu $a0, $a0, %lo(RunMizufuki)
    sw $ra, 0x40($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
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
     addiu $a2, $sp, 0x30
    lh $v0, 0x30($sp)
    lh $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x32($sp)
    lh $v1, 0x6($s0)
    addiu $a0, $sp, 0x20
    subu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lh $v0, 0x34($sp)
    lh $v1, 0x8($s0)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x28($sp)
    lw $v1, 0x10($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xC($s0)
    lw $v1, 0x14($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xE($s0)
    lw $v1, 0x18($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    beq $v1, $zero, .L801B13D8
     ori $v0, $zero, 0x1
    lw $v0, 0x28($sp)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B13BC
     nop
    break 7
.L801B13BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B13D4
     lui $at, 0x8000
    bne $v0, $at, .L801B13D4
     nop
    break 6
.L801B13D4:
    mflo $v0
.L801B13D8:
    nop
    lui $at, %hi(mizufuki_arrival_frame)
    sh $v0, %lo(mizufuki_arrival_frame)($at)
    addu $v0, $s1, $zero
    lui $at, %hi(mizufuki_target)
    sh $v0, %lo(mizufuki_target)($at)
    sh $v0, 0x1C($s0)
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_mizufuki 801B140C StartMizufukiTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and makes the stage
#      darker over ten frames.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartMizufukiTargets, "ax", @progbits
.globl StartMizufukiTargets
StartMizufukiTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MizufukiPacketBufferTask)
    addiu $a0, $a0, %lo(MizufukiPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(mizufuki_textures)
    addiu $a0, $a0, %lo(mizufuki_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMizufukiOnTarget)
    addiu $a3, $a3, %lo(StartMizufukiOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xC00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
