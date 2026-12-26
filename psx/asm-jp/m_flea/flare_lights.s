# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flea 801B0880 DrawFlareFlicker
# WHAT IT DOES: Draws a spark near the target.
# HOW: A sprite whose pictures go by a table of twelve.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFlareFlicker, "ax", @progbits
.globl DrawFlareFlicker
DrawFlareFlicker:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D3508)
    addiu $v1, $v1, %lo(D_801D3508)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    sll $v0, $v0, 1
    lui $at, %hi(flare_flicker_pictures)
    addiu $at, $at, %lo(flare_flicker_pictures)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0914
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0914:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0938
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0938:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flea 801B094C DrawFlareLight
# WHAT IT DOES: Draws one light and moves it on.
# HOW: One that comes to the target gets smaller and goes through eight pictures. One that leaves it keeps its size, goes through them backwards at
#      half the speed and fades from frame 8 on.
# Entry: nothing; the running task has the place, the step, the size and which of the two it is. Exit: the packet pointer moves on.
.section .text.DrawFlareLight, "ax", @progbits
.globl DrawFlareLight
DrawFlareLight:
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
    lh $v0, 0x18($s0)
    nop
    beq $v0, $zero, .L801B09F4
     ori $s1, $zero, 0xE
    ori $v1, $zero, 0x7
    lhu $v0, 0x2($s0)
    lhu $a1, 0x16($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D3514)
    sh $v1, %lo(D_801D3514)($at)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B09D0
     ori $a0, $zero, 0x80
    addiu $v1, $v1, -0x8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
.L801B09D0:
    addu $v0, $a0, $zero
    lui $at, %hi(D_801D3512)
    sb $v0, %lo(D_801D3512)($at)
    lui $at, %hi(D_801D3511)
    sb $v0, %lo(D_801D3511)($at)
    lui $at, %hi(D_801D3510)
    sb $v0, %lo(D_801D3510)($at)
    j .L801B0A14
     addiu $a0, $s0, 0x4
.L801B09F4:
    ori $s1, $zero, 0x7
    lh $a0, 0x2($s0)
    ori $v0, $zero, 0x2000
    sll $v1, $a0, 9
    subu $a1, $v0, $v1
    lui $at, %hi(D_801D3514)
    sh $a0, %lo(D_801D3514)($at)
    addiu $a0, $s0, 0x4
.L801B0A14:
    sll $a1, $a1, 16
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $a0, %hi(flare_light_request)
    addiu $a0, $a0, %lo(flare_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slt $v1, $v1, $s1
    bne $v1, $zero, .L801B0A64
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A64:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AB4
     nop
    lhu $v0, 0x4($s0)
    lhu $a2, 0x2($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0AB4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_flea 801B0ACC RunFlareBlast
# WHAT IT DOES: Starts all parts of the blast after 44 frames.
# HOW: Each grows so that it has the size of the target, by the width of its model, after 16 or 24 frames. The shells and the ball stand half that
#      size above the ground.
# Entry: nothing; the running task has the place and the size, and ends. Exit: nothing.
.section .text.RunFlareBlast, "ax", @progbits
.globl RunFlareBlast
RunFlareBlast:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0E0C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $s5
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2C
    bne $v1, $v0, .L801B0DFC
     nop
    lui $a0, %hi(DrawFlareRing)
    addiu $a0, $a0, %lo(DrawFlareRing)
    jal StartEffectTask
     addiu $s2, $zero, -0x80
    sll $s0, $v0, 5
    addu $s0, $s0, $s5
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x4BDA
    sh $zero, 0x6($s0)
    sh $zero, 0x14($s0)
    lh $v1, 0x14($s4)
    ori $v0, $v0, 0x12F7
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(DrawFlareGroundFire)
    addiu $a0, $a0, %lo(DrawFlareGroundFire)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s5
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x79ED
    sh $zero, 0xE($a2)
    sh $zero, 0x10($a2)
    sh $s2, 0x12($a2)
    sh $zero, 0x14($a2)
    lh $v1, 0x14($s4)
    ori $v0, $v0, 0x6CD5
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(DrawFlareGroundFireSlow)
    addiu $a0, $a0, %lo(DrawFlareGroundFireSlow)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 13
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s5
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0xB1B9
    addiu $s3, $zero, -0x40
    sh $zero, 0xE($a2)
    sh $zero, 0x10($a2)
    sh $s3, 0x12($a2)
    sh $zero, 0x14($a2)
    lh $v1, 0x14($s4)
    ori $v0, $v0, 0x88F1
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $s1, %hi(DrawFlareShell)
    addiu $s1, $s1, %lo(DrawFlareShell)
    addu $a0, $s1, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 14
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s5
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x14($s4)
    lui $a0, 0x7482
    sh $zero, 0xE($a2)
    sh $zero, 0x10($a2)
    sh $s2, 0x12($a2)
    sh $zero, 0x14($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0x6($a2)
    lh $v1, 0x14($s4)
    ori $a0, $a0, 0x296B
    sll $v1, $v1, 12
    mult $v1, $a0
    addu $a0, $s1, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 13
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s5
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x1B4E
    lhu $v0, 0x14($s4)
    ori $v1, $zero, 0x200
    sh $zero, 0xE($a2)
    sh $v1, 0x10($a2)
    sh $s3, 0x12($a2)
    sh $zero, 0x14($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0x6($a2)
    lh $v1, 0x14($s4)
    ori $a0, $a0, 0x81B5
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a0, %hi(DrawFlareBall)
    addiu $a0, $a0, %lo(DrawFlareBall)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s5
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x14($s4)
    sh $zero, 0xC($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0x6($a2)
    lhu $v0, 0x14($s4)
    lui $a0, 0x38E3
    sh $zero, 0x14($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 19
    sh $v0, 0x12($a2)
    lh $v1, 0x14($s4)
    ori $a0, $a0, 0x8E39
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    sh $v0, 0x16($a2)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0DFC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0E0C:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_flea 801B0E34 RunFlareLights
# WHAT IT DOES: Runs the lights of Flare, its sounds, the dark stage and the hit.
# HOW: One light in each of the first 18 frames flies to the target, by a table of angles. Sparks appear round the target in frames 25 to 36. From
#      frame 46 on four lights in each frame fly off, by the rest of the table. The stage fades to a dark red over the first 10 frames and comes back
#      from frame 64 on. The target is hit in frame 58; frame 70 ends it.
# Entry: nothing; the running task has the target's place, its size and the next line of the table. Exit: the stage's colour and fade are set.
.section .text.RunFlareLights, "ax", @progbits
.globl RunFlareLights
RunFlareLights:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x60
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    bne $v0, $zero, .L801B1454
     sw $s0, 0x40($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $v0, 0xC($s2)
    nop
    slti $v0, $v0, 0x12
    beq $v0, $zero, .L801B1000
     nop
    lui $a0, %hi(DrawFlareLight)
    addiu $a0, $a0, %lo(DrawFlareLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $v1, 0xC($s2)
    addu $s3, $v0, $s0
    sll $v1, $v1, 1
    lui $at, %hi(flare_light_pitches)
    addiu $at, $at, %lo(flare_light_pitches)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addiu $a0, $sp, 0x10
    sh $v1, 0x10($sp)
    lh $v0, 0xC($s2)
    addiu $s0, $sp, 0x20
    sll $v0, $v0, 1
    lui $at, %hi(flare_light_directions)
    addiu $at, $at, %lo(flare_light_directions)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1450
    sh $v0, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $zero, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lwl $v0, 0x1B($sp)
    lwr $v0, 0x18($sp)
    lwl $v1, 0x1F($sp)
    lwr $v1, 0x1C($sp)
    swl $v0, 0x7($s3)
    swr $v0, 0x4($s3)
    swl $v1, 0xB($s3)
    swr $v1, 0x8($s3)
    lh $v1, 0x4($s2)
    lh $v0, 0x18($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0F88
     nop
    addiu $v0, $v0, 0x7
.L801B0F88:
    sra $v0, $v0, 3
    sh $v0, 0xC($s3)
    lh $v1, 0x6($s2)
    lh $v0, 0x1A($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0FAC
     nop
    addiu $v0, $v0, 0x7
.L801B0FAC:
    sra $v0, $v0, 3
    sh $v0, 0xE($s3)
    lh $v1, 0x8($s2)
    lh $v0, 0x1C($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0FD0
     nop
    addiu $v0, $v0, 0x7
.L801B0FD0:
    sra $v0, $v0, 3
    sh $v0, 0x10($s3)
    lhu $v0, 0x14($s2)
    sh $zero, 0x18($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $zero, $v0
    sh $v0, 0x14($s3)
    lhu $v0, 0xC($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s2)
.L801B1000:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x19
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B111C
     nop
    ori $s3, $zero, 0xA28
    ori $s1, $zero, 0x514
    addu $s4, $zero, $zero
.L801B1024:
    lui $a0, %hi(DrawFlareFlicker)
    addiu $a0, $a0, %lo(DrawFlareFlicker)
    jal StartEffectTask
     addiu $s4, $s4, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1058
     nop
    break 7
.L801B1058:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1070
     lui $at, 0x8000
    bne $v0, $at, .L801B1070
     nop
    break 6
.L801B1070:
    mfhi $v1
    lhu $v0, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B109C
     nop
    break 7
.L801B109C:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B10B4
     lui $at, 0x8000
    bne $v0, $at, .L801B10B4
     nop
    break 6
.L801B10B4:
    mfhi $v1
    lhu $v0, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B10E0
     nop
    break 7
.L801B10E0:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B10F8
     lui $at, 0x8000
    bne $v0, $at, .L801B10F8
     nop
    break 6
.L801B10F8:
    mfhi $v1
    lhu $v0, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    sh $v0, 0x8($s0)
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L801B1024
     nop
.L801B111C:
    lh $v0, 0xC($s2)
    nop
    slti $v0, $v0, 0x3E
    beq $v0, $zero, .L801B130C
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B130C
     nop
    addu $s4, $zero, $zero
    addiu $s5, $sp, 0x20
    lui $s0, 0x30C3
    ori $s0, $s0, 0xC31
.L801B1154:
    lh $v0, 0xC($s2)
    lui $a0, %hi(DrawFlareLight)
    addiu $a0, $a0, %lo(DrawFlareLight)
    jal StartEffectTask
     addiu $s1, $v0, -0x12
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    sll $v1, $s1, 1
    lui $at, %hi(flare_light_pitches)
    addiu $at, $at, %lo(flare_light_pitches)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lui $at, %hi(flare_light_directions)
    addiu $at, $at, %lo(flare_light_directions)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addu $a1, $s5, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s5, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1450
    sh $v0, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ApplyMatrixSV
     sh $zero, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s3)
    swr $v0, 0x4($s3)
    swl $v1, 0xB($s3)
    swr $v1, 0x8($s3)
    lh $v1, 0x18($sp)
    lh $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s3)
    lh $v1, 0x1A($sp)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s3)
    lh $v1, 0x1C($sp)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s0
    sh $zero, 0x14($s3)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($s3)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    ori $v1, $zero, 0x1
    sra $a0, $v0, 31
    sh $v1, 0x18($s3)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 10
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x400
    sh $v0, 0x16($s3)
    lhu $v0, 0xC($s2)
    addiu $s4, $s4, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s2)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B1154
     nop
.L801B130C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B1334
     ori $v0, $zero, 0x2D
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    j .L801B1350
     ori $a2, $zero, 0x175
.L801B1334:
    bne $v1, $v0, .L801B1358
     nop
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x176
.L801B1350:
    jal PlayEffectSound
     nop
.L801B1358:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B13AC
     ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lh $a0, 0x2($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    j .L801B13F8
     sll $s0, $v0, 1
.L801B13AC:
    slti $v0, $v1, 0x40
    bne $v0, $zero, .L801B13F8
     ori $s0, $zero, 0xE00
    addiu $v0, $v1, -0x40
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xE00
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B13F8
     nop
    addu $s0, $zero, $zero
.L801B13F8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3A
    bne $v1, $v0, .L801B1418
     nop
    lui $a0, %hi(flare_target)
    lw $a0, %lo(flare_target)($a0)
    jal ShowTargetHit
     nop
.L801B1418:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B143C
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($s2)
.L801B143C:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1454:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_flea 801B147C PlaceFlare
# WHAT IT DOES: Starts the lights and the blast at the target, one frame after the spell itself.
# HOW: The size is the target's radius and 512, at most 1900, and the place that far above the ground. The blast gets twice the size.
# Entry: nothing; the running task ends. Exit: nothing.
.section .text.PlaceFlare, "ax", @progbits
.globl PlaceFlare
PlaceFlare:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunFlareLights)
    addiu $a0, $a0, %lo(RunFlareLights)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $a0, %hi(flare_target)
    lw $a0, %lo(flare_target)($a0)
    addu $s0, $v0, $s1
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
     addiu $a2, $s0, 0x4
    lui $a0, %hi(flare_target)
    lw $a0, %lo(flare_target)($a0)
    sh $zero, 0xC($s0)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x200
    sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B1564
     ori $v0, $zero, 0x76C
    sh $v0, 0x14($s0)
.L801B1564:
    lhu $v0, 0x14($s0)
    lui $a0, %hi(RunFlareBlast)
    addiu $a0, $a0, %lo(RunFlareBlast)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x6($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0x14($s0)
    nop
    sll $v1, $v1, 1
    sh $v1, 0x14($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flea 801B15CC StartFlareOnTarget
# WHAT IT DOES: Starts the spell Flare on the first of the targets.
# HOW: Starts the task that changes the packet buffers, loads the textures, finds the lowest target, starts the task that sets everything up and
#      plays the sound.
# Entry: a bit for each target. Exit: the target is kept for the hit.
.section .text.StartFlareOnTarget, "ax", @progbits
.globl StartFlareOnTarget
StartFlareOnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(FlarePacketBufferTask)
    addiu $a0, $a0, %lo(FlarePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(flare_textures)
    addiu $a0, $a0, %lo(flare_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(flare_packet_task)
    sw $v0, %lo(flare_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B162C:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B164C
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B164C
     nop
    lui $at, %hi(flare_target)
    sw $v1, %lo(flare_target)($at)
.L801B164C:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B162C
     srav $v0, $s0, $v1
    lui $a0, %hi(PlaceFlare)
    addiu $a0, $a0, %lo(PlaceFlare)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x174
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
