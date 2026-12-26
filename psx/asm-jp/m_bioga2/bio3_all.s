# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga2 801B0020 RunBio3AllMass
# WHAT IT DOES: Draws the mass of slime on the ground.
# HOW: Its points come from a list of 15 shapes, a new one in every frame. It spreads all the time, and its light goes up and down every 5 frames.
#      From frame 20 on it gets dark, and it ends after frame 30. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.RunBio3AllMass, "ax", @progbits
.globl RunBio3AllMass
RunBio3AllMass:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    ori $s1, $s1, 0x6667
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $s1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 4
    mult $a1, $s1
    sra $a1, $a1, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal rsin
     subu $a0, $a0, $a1
    lui $a0, 0x8888
    lui $a2, %hi(D_801E37AA)
    addiu $a2, $a2, %lo(D_801E37AA)
    addiu $v0, $v0, 0x1000
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    subu $v1, $v1, $v0
    sra $v1, $v1, 13
    addiu $a1, $v1, 0x60
    sh $a1, 0x0($a2)
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    lui $at, %hi(bio3_all_mass_matrix)
    sh $v0, %lo(bio3_all_mass_matrix)($at)
    lh $v0, 0x2($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    lui $at, %hi(D_801E37B8)
    sh $v0, %lo(D_801E37B8)($at)
    lh $v0, 0x2($s0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    lui $at, %hi(D_801E37C0)
    sh $v0, %lo(D_801E37C0)($at)
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x14
    bne $v0, $zero, .L801B01E8
     lui $s2, 0x1F80
    addiu $a0, $a0, -0x14
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B01BC
     sll $v1, $a1, 16
    addiu $v0, $zero, -0x1
    j .L801B030C
     sh $v0, 0x0($s0)
.L801B01BC:
    sra $v1, $v1, 16
    ori $v0, $zero, 0xA
    subu $v0, $v0, $a0
    mult $v1, $v0
    mflo $v1
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x0($a2)
.L801B01E8:
    lui $v0, 0x8888
    lhu $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $v0
    lui $t0, %hi(bio3_all_mass_points)
    addiu $t0, $t0, %lo(bio3_all_mass_points)
    addu $a3, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    lui $at, %hi(bio3_all_mass_shapes)
    addiu $at, $at, %lo(bio3_all_mass_shapes)
    addu $at, $at, $a0
    lw $a2, 0x0($at)
.L801B0244:
    nop
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
    addiu $a2, $a2, 0x8
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x2EA
    bne $v0, $zero, .L801B0244
     addiu $t0, $t0, 0x8
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(D_801E37C4)
    addiu $v0, $v0, %lo(D_801E37C4)
    lh $v1, 0x8($s0)
    addiu $a1, $v0, -0x14
    sw $v1, 0x0($v0)
    lh $v0, 0xC($s0)
    nop
    lui $at, %hi(D_801E37CC)
    sw $v0, %lo(D_801E37CC)($at)
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(bio3_all_mass_request)
    addiu $a0, $a0, %lo(bio3_all_mass_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio3_all_packet_pointer)
    lw $a3, %lo(bio3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio3_all_packet_pointer)
    sw $v0, %lo(bio3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B030C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B030C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga2 801B0328 RunBio3AllFume
# WHAT IT DOES: Draws one cloud of fumes and lets it rise.
# HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 15 more and ends. While the battle is paused it is drawn
#      but does not move.
# Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
.section .text.RunBio3AllFume, "ax", @progbits
.globl RunBio3AllFume
RunBio3AllFume:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0378
     lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801E37D4)
    sw $v0, %lo(D_801E37D4)($at)
    j .L801B03E8
     lui $v0, 0x9249
.L801B0378:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B03DC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    lui $at, %hi(D_801E37D7)
    sb $v0, %lo(D_801E37D7)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801E37D6)
    sb $v0, %lo(D_801E37D6)($at)
    lui $at, %hi(D_801E37D5)
    sb $v0, %lo(D_801E37D5)($at)
    lui $at, %hi(D_801E37D4)
    sb $v0, %lo(D_801E37D4)($at)
    j .L801B03E8
     lui $v0, 0x9249
.L801B03DC:
    addiu $v0, $zero, -0x1
    j .L801B048C
     sh $v0, 0x0($s1)
.L801B03E8:
    lhu $v1, 0x2($s1)
    ori $v0, $v0, 0x2493
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $v0
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801E37D8)
    addiu $s0, $s0, %lo(D_801E37D8)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sh $a1, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio3_all_packet_pointer)
    lw $a3, %lo(bio3_all_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio3_all_packet_pointer)
    sw $v0, %lo(bio3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B048C
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0xA($s1)
    lhu $a0, 0x12($s1)
    addiu $v0, $v0, 0x1
    subu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0xA($s1)
.L801B048C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga2 801B0564 RunBio3AllBubbleSource
# WHAT IT DOES: Lets the bubbles burst at one target.
# HOW: Every second one of 25 frames starts a bubble, up to 500 from where the target's middle is in that frame. Nothing happens while the battle is
#      paused.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunBio3AllBubbleSource, "ax", @progbits
.globl RunBio3AllBubbleSource
RunBio3AllBubbleSource:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0718
     addu $s2, $v0, $s1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B06FC
     andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B0708
     nop
    lui $a0, %hi(RunBio3AllBubble)
    addiu $a0, $a0, %lo(RunBio3AllBubble)
    jal StartEffectTask
     lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    sll $v0, $v0, 5
    lh $a0, 0x4($s2)
    addu $s1, $v0, $s1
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
     addiu $a2, $s1, 0x8
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    mult $v0, $s0
    lhu $a1, 0xA($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0xA($s1)
    mult $v0, $s0
    lhu $a1, 0xC($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B06E8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B06E8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    j .L801B0708
     sh $v0, 0x10($s1)
.L801B06FC:
    addiu $v0, $zero, -0x1
    j .L801B0718
     sh $v0, 0x0($s2)
.L801B0708:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0718:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga2 801B0734 RunBio3AllEffect
# WHAT IT DOES: Runs Bio3 on all targets frame by frame.
# HOW: The stage goes to a dark green in 5 frames. Then the sound, the mass and the bubbles at each target begin, and every second one of 15 frames
#      starts a cloud of fumes. 20 frames later the battle is told of the hits; 10 more and the stage gets its light back and the task ends. Nothing
#      happens while the battle is paused.
# Entry: nothing; the targets and their middle are set. Exit: nothing.
.section .text.RunBio3AllEffect, "ax", @progbits
.globl RunBio3AllEffect
RunBio3AllEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0A2C
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B07B8
     addiu $s2, $v0, -0x5
    ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    ori $v0, $zero, 0x50
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lh $v0, 0x2($s4)
    nop
    addiu $s2, $v0, -0x5
.L801B07B8:
    bne $s2, $zero, .L801B082C
     sltiu $v0, $s2, 0xF
    lui $a0, %hi(bio3_all_targets)
    lw $a0, %lo(bio3_all_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x52
    bne $s2, $zero, .L801B082C
     sltiu $v0, $s2, 0xF
    lui $a0, %hi(RunBio3AllMass)
    addiu $a0, $a0, %lo(RunBio3AllMass)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a1, %hi(bio3_all_center)
    addiu $a1, $a1, %lo(bio3_all_center)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    sltiu $v0, $s2, 0xF
.L801B082C:
    beq $v0, $zero, .L801B0968
     andi $v0, $s2, 0x1
    bne $v0, $zero, .L801B0968
     nop
    lui $a0, %hi(RunBio3AllFume)
    addiu $a0, $a0, %lo(RunBio3AllFume)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s0
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    lui $a1, %hi(bio3_all_center)
    lhu $a1, %lo(bio3_all_center)($a1)
    sra $v1, $v0, 31
    sh $zero, 0xA($s1)
    addiu $a1, $a1, -0x7D0
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    mult $v0, $s0
    lui $a1, %hi(D_801E37EC)
    lhu $a1, %lo(D_801E37EC)($a1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x7D0
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0xC($s1)
    lui $v1, 0x4BDA
    ori $v1, $v1, 0x12F7
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1500
    jal func_80042BE0
     sh $v0, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    sh $v0, 0x12($s1)
.L801B0968:
    bne $s2, $zero, .L801B09C4
     ori $v0, $zero, 0x14
    addu $s0, $zero, $zero
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
.L801B097C:
    lui $v0, %hi(bio3_all_targets)
    lw $v0, %lo(bio3_all_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B09B4
     nop
    lui $a0, %hi(RunBio3AllBubbleSource)
    addiu $a0, $a0, %lo(RunBio3AllBubbleSource)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    sh $s0, 0x4($s1)
.L801B09B4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B097C
     ori $v0, $zero, 0x14
.L801B09C4:
    bne $s2, $v0, .L801B0A04
     ori $v0, $zero, 0x1E
    addu $s0, $zero, $zero
.L801B09D0:
    lui $v0, %hi(bio3_all_targets)
    lw $v0, %lo(bio3_all_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B09F4
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B09F4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B09D0
     ori $v0, $zero, 0x1E
.L801B0A04:
    bne $s2, $v0, .L801B0A1C
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0A1C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0A2C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bioga2 801B0AB8 StartBio3AllEffect
# WHAT IT DOES: Starts Bio3 on all targets.
# HOW: When the effect does not wait for its data any more, it loads the two sets of textures. Then it starts the task for the drawing memory, takes
#      the middle of the targets and starts the timetable.
# Entry: the targets as bits. Exit: the targets and their middle in the effect's globals.
.section .text.StartBio3AllEffect, "ax", @progbits
.globl StartBio3AllEffect
StartBio3AllEffect:
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L801B0B04
     sw $ra, 0x14($sp)
    lui $a0, %hi(bio3_all_textures)
    addiu $a0, $a0, %lo(bio3_all_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(bio3_all_more_textures)
    addiu $a0, $a0, %lo(bio3_all_more_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B0B04:
    lui $a0, %hi(Bio3AllPacketBufferTask)
    addiu $a0, $a0, %lo(Bio3AllPacketBufferTask)
    jal StartEffectTask
     nop
    lui $at, %hi(bio3_all_targets)
    sw $s0, %lo(bio3_all_targets)($at)
    lui $a1, %hi(bio3_all_center)
    addiu $a1, $a1, %lo(bio3_all_center)
    jal GetTargetsCentre
     addu $a0, $s0, $zero
    lui $a0, %hi(RunBio3AllEffect)
    addiu $a0, $a0, %lo(RunBio3AllEffect)
    jal StartEffectTask
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
