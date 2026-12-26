# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shinra 801B0088 DrawAllCreationRingTask
# WHAT IT DOES: Draws one ring of the light that gathers.
# HOW: A model that shrinks from six times its size to nothing in 20 frames while it comes out of the dark.
# Entry: the running task: the place. Exit: nothing.
.section .text.DrawAllCreationRingTask, "ax", @progbits
.globl DrawAllCreationRingTask
DrawAllCreationRingTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(all_creation_ring_turn)
    addiu $a0, $a0, %lo(all_creation_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    ori $v0, $zero, 0x6000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801BC88A)
    addiu $t0, $t0, %lo(D_801BC88A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(all_creation_packets)
    lw $a3, %lo(all_creation_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    jal DrawEffectModel
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(all_creation_packets)
    sw $v0, %lo(all_creation_packets)($at)
    bne $v1, $zero, .L801B01D0
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01D0:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_shinra 801B01E8 DrawAllCreationBeamTask
# WHAT IT DOES: Draws the ball of light and the beam that comes out of it.
# HOW: One model. It swells for 40 frames, changes its shape in frames 45 to 48, point by point between two tables, grows long up to frame 69,
#      and then gets thinner until it ends in frame 90.
# Entry: the running task: the place, and in valueC the angle to the targets. Exit: nothing.
.section .text.DrawAllCreationBeamTask, "ax", @progbits
.globl DrawAllCreationBeamTask
DrawAllCreationBeamTask:
    addiu $sp, $sp, -0x78
    lui $a2, %hi(D_801BC8A6)
    addiu $a2, $a2, %lo(D_801BC8A6)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 6
    jal RotMatrix
     sh $v0, 0x0($a2)
    lh $a0, 0x14($s1)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x10
    lui $s2, %hi(all_creation_beam_scale)
    addiu $s2, $s2, %lo(all_creation_beam_scale)
    jal ScaleMatrix
     addu $a1, $s2, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801BC8B6)
    addiu $v1, $v1, %lo(D_801BC8B6)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $v0, %hi(all_creation_beam_fade)
    lhu $v0, %lo(all_creation_beam_fade)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(all_creation_packets)
    lw $a3, %lo(all_creation_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(all_creation_packets)
    sw $v0, %lo(all_creation_packets)($at)
    bne $v1, $zero, .L801B04E8
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B0344
     nop
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    jal rsin
     addu $a0, $a0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    lui $at, %hi(D_801BC89C)
    sw $v1, %lo(D_801BC89C)($at)
    lui $at, %hi(D_801BC898)
    sw $v1, %lo(D_801BC898)($at)
    sw $v1, 0x0($s2)
.L801B0344:
    lhu $v1, 0x2($s1)
    nop
    addiu $v0, $v1, -0x2D
    sltiu $v0, $v0, 0x19
    beq $v0, $zero, .L801B0468
     addiu $v0, $v1, -0x2D
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B0450
     addu $t1, $zero, $zero
    lui $t4, %hi(all_creation_beam_first_shape)
    addiu $t4, $t4, %lo(all_creation_beam_first_shape)
    lui $t3, %hi(all_creation_beam_last_shape)
    addiu $t3, $t3, %lo(all_creation_beam_last_shape)
    lui $t2, %hi(all_creation_beam_points)
    addiu $t2, $t2, %lo(all_creation_beam_points)
    addu $t0, $v1, $zero
    sll $v0, $t1, 16
.L801B0390:
    sra $v0, $v0, 13
    addu $a2, $t4, $v0
    addu $a1, $t3, $v0
    lh $v1, 0x0($a1)
    lh $a0, 0x0($a2)
    nop
    subu $v1, $v1, $a0
    mult $v1, $t0
    mflo $v1
    bgez $v1, .L801B03C0
     addu $a3, $t2, $v0
    addiu $v1, $v1, 0x3
.L801B03C0:
    sra $v0, $v1, 2
    addu $v0, $a0, $v0
    sh $v0, 0x0($a3)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t0
    mflo $v0
    bgez $v0, .L801B03F0
     nop
    addiu $v0, $v0, 0x3
.L801B03F0:
    sra $v0, $v0, 2
    addu $v0, $v1, $v0
    sh $v0, 0x2($a3)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t0
    mflo $v0
    bgez $v0, .L801B0420
     nop
    addiu $v0, $v0, 0x3
.L801B0420:
    sra $v0, $v0, 2
    addu $v0, $v1, $v0
    sh $v0, 0x4($a3)
    addiu $v0, $t1, 0x1
    addu $t1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7A
    bne $v0, $zero, .L801B0390
     sll $v0, $t1, 16
    j .L801B0468
     nop
.L801B0450:
    lui $v0, %hi(D_801BC898)
    lw $v0, %lo(D_801BC898)($v0)
    nop
    addiu $v0, $v0, 0x320
    lui $at, %hi(D_801BC898)
    sw $v0, %lo(D_801BC898)($at)
.L801B0468:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B049C
     nop
    lui $v0, %hi(D_801BC89C)
    lw $v0, %lo(D_801BC89C)($v0)
    nop
    addiu $v0, $v0, -0xB4
    lui $at, %hi(D_801BC89C)
    sw $v0, %lo(D_801BC89C)($at)
    lui $at, %hi(all_creation_beam_scale)
    sw $v0, %lo(all_creation_beam_scale)($at)
.L801B049C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L801B04C4
     nop
    lui $v1, %hi(D_801BC8B0)
    addiu $v1, $v1, %lo(D_801BC8B0)
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    sw $v0, 0x0($v1)
.L801B04C4:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x5A
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04E8:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_shinra 801B0504 FlashAllCreationScreenTask
# WHAT IT DOES: Makes the screen white as the beam starts, and takes the white back.
# HOW: The green and blue part goes down, up again in frames 30 to 39, and down from frame 55 on. The red part has an extra that goes down to 0.
#      The task ends after 86 frames.
# Entry: the running task. Exit: nothing.
.section .text.FlashAllCreationScreenTask, "ax", @progbits
.globl FlashAllCreationScreenTask
FlashAllCreationScreenTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(all_creation_flash_red)
    lhu $v0, %lo(all_creation_flash_red)($v0)
    lui $a1, %hi(all_creation_flash_white)
    lhu $a1, %lo(all_creation_flash_white)($a1)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    addu $v0, $v0, $a1
    addu $a2, $v0, $zero
    sll $v1, $v1, 5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF1
    bne $v0, $zero, .L801B0554
     addu $s0, $v1, $a0
    ori $a2, $zero, 0xF0
.L801B0554:
    sll $a0, $a2, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sra $a0, $a0, 16
    jal AddScreenColour
     addu $a2, $a1, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0650
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B05B0
     nop
    lui $v0, %hi(all_creation_flash_white)
    lhu $v0, %lo(all_creation_flash_white)($v0)
    nop
    addiu $v0, $v0, -0x8
    lui $at, %hi(all_creation_flash_white)
    sh $v0, %lo(all_creation_flash_white)($at)
.L801B05B0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x1E
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B05E0
     nop
    lui $v0, %hi(all_creation_flash_white)
    lhu $v0, %lo(all_creation_flash_white)($v0)
    nop
    addiu $v0, $v0, 0x18
    lui $at, %hi(all_creation_flash_white)
    sh $v0, %lo(all_creation_flash_white)($at)
.L801B05E0:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B060C
     nop
    lui $v0, %hi(all_creation_flash_white)
    lhu $v0, %lo(all_creation_flash_white)($v0)
    nop
    addiu $v0, $v0, -0x8
    lui $at, %hi(all_creation_flash_white)
    sh $v0, %lo(all_creation_flash_white)($at)
.L801B060C:
    lui $v0, %hi(all_creation_flash_red)
    lh $v0, %lo(all_creation_flash_red)($v0)
    nop
    blez $v0, .L801B062C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x6
    lui $at, %hi(all_creation_flash_red)
    sh $v0, %lo(all_creation_flash_red)($at)
.L801B062C:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x56
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0650
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0650:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_shinra 801B0664 DirectAllCreationTask
# WHAT IT DOES: Runs All Creation from the first ring to the hit.
# HOW: A timetable. Frame 40 finds the angle to the targets, starts the ball of light before the attacker and darkens the stage. A ring starts
#      every tenth frame up to 69, the flash in frame 85, and the hits are shown in frame 155. Frame 185 brings the stage back.
# Entry: the running task: the attacker. Exit: nothing.
.section .text.DirectAllCreationTask, "ax", @progbits
.globl DirectAllCreationTask
DirectAllCreationTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0934
     addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B07F0
     nop
    lh $a0, 0x1E($s1)
    nop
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
    lhu $v0, 0x6($s1)
    lh $a0, 0x4($s1)
    lh $a1, 0x8($s1)
    addiu $v0, $v0, -0xC8
    sh $v0, 0x6($s1)
    lui $v1, %hi(all_creation_center)
    lh $v1, %lo(all_creation_center)($v1)
    lui $v0, %hi(D_801CC8CC)
    lh $v0, %lo(D_801CC8CC)($v0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(DrawAllCreationBeamTask)
    addiu $a0, $a0, %lo(DrawAllCreationBeamTask)
    jal StartEffectTask
     sh $v0, 0x14($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x14($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x14($s0)
    lh $a0, 0x14($s1)
    jal rsin
     nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0xC($s0)
    lh $a0, 0x14($s1)
    jal rcos
     nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x10($s0)
    lhu $v0, 0x4($s1)
    lh $a2, 0x10($s0)
    ori $a0, $zero, 0x1000
    sh $v0, 0x4($s0)
    lhu $v1, 0x6($s1)
    lh $v0, 0xC($s0)
    sh $v1, 0x6($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x4($s0)
    lhu $a3, 0x8($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    sll $v0, $a2, 1
    sh $a3, 0x8($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x18
    sh $v1, 0x8($s0)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x28
    ori $a0, $zero, 0x136
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B07F0:
    lhu $a0, 0x2($s1)
    nop
    addiu $v0, $a0, -0x28
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0874
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0874
     nop
    lui $a0, %hi(DrawAllCreationRingTask)
    addiu $a0, $a0, %lo(DrawAllCreationRingTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $zero, 0x6($s0)
    sh $v1, 0x4($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
.L801B0874:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x55
    bne $v1, $v0, .L801B08AC
     ori $v0, $zero, 0x9B
    lui $a0, %hi(FlashAllCreationScreenTask)
    addiu $a0, $a0, %lo(FlashAllCreationScreenTask)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x176
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x9B
.L801B08AC:
    bne $v1, $v0, .L801B08FC
     nop
    addu $s0, $zero, $zero
.L801B08B8:
    lui $v1, %hi(all_creation_targets)
    lh $v1, %lo(all_creation_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B08E4
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B08E4:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B08B8
     nop
.L801B08FC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xB9
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0934
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s1)
.L801B0934:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_shinra 801B0950 StartAllCreation
# WHAT IT DOES: Starts All Creation.
# HOW: Starts the task that changes the packet buffers, loads the textures, finds the middle of the targets and starts the timetable.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartAllCreation, "ax", @progbits
.globl StartAllCreation
StartAllCreation:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AllCreationPacketBufferTask)
    addiu $a0, $a0, %lo(AllCreationPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(all_creation_textures)
    addiu $a0, $a0, %lo(all_creation_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(all_creation_center)
    addiu $a1, $a1, %lo(all_creation_center)
    lui $at, %hi(all_creation_targets)
    sh $a0, %lo(all_creation_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(DirectAllCreationTask)
    addiu $a0, $a0, %lo(DirectAllCreationTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D92)
    addiu $at, $at, %lo(D_80162D92)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
