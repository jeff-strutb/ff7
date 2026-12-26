# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_renbaku 801B0074 DrawChainExplosionGroup
# WHAT IT DOES: Draws four explosions and pulls them after the moving point.
# HOW: Each goes towards the point, the faster the farther it is away. One picture for each frame, up to frame 7.
# Entry: nothing; the running task holds the number of the first explosion in valueD. Exit: the places; the packet pointer moves on.
.section .text.DrawChainExplosionGroup, "ax", @progbits
.globl DrawChainExplosionGroup
DrawChainExplosionGroup:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    addu $s2, $zero, $zero
    lui $at, %hi(D_801C1168)
    sh $v0, %lo(D_801C1168)($at)
    lh $s1, 0x18($s3)
    lui $s4, %hi(chain_explosion_point)
    addiu $s4, $s4, %lo(chain_explosion_point)
    sll $s0, $s1, 3
.L801B00C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01F0
     addiu $s1, $s1, 0x1
    lh $v0, 0x0($s4)
    lui $at, %hi(chain_explosion_places)
    addiu $at, $at, %lo(chain_explosion_places)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($s4)
    lui $at, %hi(D_801D917E)
    addiu $at, $at, %lo(D_801D917E)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($s4)
    lui $at, %hi(D_801D9180)
    addiu $at, $at, %lo(D_801D9180)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lw $v1, 0x10($sp)
    sra $v0, $v0, 5
    mult $v0, $v1
    lui $at, %hi(chain_explosion_places)
    addiu $at, $at, %lo(chain_explosion_places)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(chain_explosion_places)
    addiu $at, $at, %lo(chain_explosion_places)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lw $v1, 0x14($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D917E)
    addiu $at, $at, %lo(D_801D917E)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(D_801D917E)
    addiu $at, $at, %lo(D_801D917E)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lw $v1, 0x18($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D9180)
    addiu $at, $at, %lo(D_801D9180)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D9180)
    addiu $at, $at, %lo(D_801D9180)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
.L801B01F0:
    lui $a0, %hi(chain_explosion_places)
    addiu $a0, $a0, %lo(chain_explosion_places)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801D9182)
    addiu $at, $at, %lo(D_801D9182)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(chain_explosion_request)
    addiu $a0, $a0, %lo(chain_explosion_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(chain_explosion_packets)
    lw $a3, %lo(chain_explosion_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(chain_explosion_packets)
    sw $v0, %lo(chain_explosion_packets)($at)
    slti $v0, $s1, 0x137
    bne $v0, $zero, .L801B0264
     addiu $s2, $s2, 0x1
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B0264:
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B00C8
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0288
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0288:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02AC
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B02AC:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_renbaku 801B02D0 RunChainExplosion
# WHAT IT DOES: Runs Chain Explosion.
# HOW: In frames 2 to 34 four explosions a frame start at random places round the moving point, each with a size of its own; every fourth frame plays
#      the sound. All targets are hit in frame 37. The point goes straight through the targets and swings to both sides with a sine wave. The task
#      ends after frame 43.
# Entry: nothing; the running task holds the place, the angle of the swing in stepX and its step in stepY, half the spread in stepZ and all of it in
#        valueB, the size in valueC and the speed in valueD. Exit: the point and the explosions in globals.
.section .text.RunChainExplosion, "ax", @progbits
.globl RunChainExplosion
RunChainExplosion:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x50
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    bne $v0, $zero, .L801B0658
     sw $s0, 0x38($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x21
    beq $v0, $zero, .L801B0500
     nop
    lui $a0, %hi(DrawChainExplosionGroup)
    addiu $a0, $a0, %lo(DrawChainExplosionGroup)
    lui $s3, %hi(chain_explosion_next)
    lw $s3, %lo(chain_explosion_next)($s3)
    jal StartEffectTask
     addu $s0, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    sll $s2, $s3, 3
    sh $s3, 0x18($v0)
.L801B0350:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B036C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B036C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     addiu $s4, $v0, 0x800
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0394
     nop
    break 7
.L801B0394:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03AC
     lui $at, 0x8000
    bne $v0, $at, .L801B03AC
     nop
    break 6
.L801B03AC:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(chain_explosion_places)
    addiu $at, $at, %lo(chain_explosion_places)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B03F0
     nop
    break 7
.L801B03F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0408
     lui $at, 0x8000
    bne $v0, $at, .L801B0408
     nop
    break 6
.L801B0408:
    mfhi $a0
    lhu $v0, 0x6($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D917E)
    addiu $at, $at, %lo(D_801D917E)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B044C
     nop
    break 7
.L801B044C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0464
     lui $at, 0x8000
    bne $v0, $at, .L801B0464
     nop
    break 6
.L801B0464:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D9180)
    addiu $at, $at, %lo(D_801D9180)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9182)
    addiu $at, $at, %lo(D_801D9182)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x137
    bne $v0, $zero, .L801B04C0
     addiu $s2, $s2, 0x8
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L801B04C0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B0350
     nop
    lhu $v0, 0x2($s1)
    lui $at, %hi(chain_explosion_next)
    sw $s3, %lo(chain_explosion_next)($at)
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B0500
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x7C
.L801B0500:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x25
    bne $v1, $v0, .L801B0548
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B0518:
    lui $v1, %hi(chain_explosion_targets)
    lw $v1, %lo(chain_explosion_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0538
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0538:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0518
     nop
.L801B0548:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0560
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0560:
    lui $s0, %hi(chain_explosion_line_point)
    addiu $s0, $s0, %lo(chain_explosion_line_point)
    lui $at, %hi(D_801D9B3E)
    sh $zero, %lo(D_801D9B3E)($at)
    lhu $v0, 0x0($s0)
    lui $a0, %hi(chain_explosion_step)
    lhu $a0, %lo(chain_explosion_step)($a0)
    lui $v1, %hi(D_801D9B40)
    lhu $v1, %lo(D_801D9B40)($v1)
    lui $a1, %hi(D_801D9B6C)
    lhu $a1, %lo(D_801D9B6C)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x0($s0)
    lui $at, %hi(D_801D9B40)
    sh $v1, %lo(D_801D9B40)($at)
    lh $a0, 0xC($s1)
    jal rsin
     nop
    lh $v1, 0x18($s1)
    nop
    sll $s3, $v1, 3
    mult $s3, $v0
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    mflo $v0
    lui $v1, %hi(chain_explosion_side)
    lw $v1, %lo(chain_explosion_side)($v1)
    sra $s4, $v0, 12
    mult $s4, $v1
    lhu $v1, 0x0($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lui $v0, %hi(D_801D9B5C)
    lw $v0, %lo(D_801D9B5C)($v0)
    nop
    mult $s4, $v0
    lui $v1, %hi(D_801D9B40)
    lhu $v1, %lo(D_801D9B40)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lui $a1, %hi(chain_explosion_point)
    addiu $a1, $a1, %lo(chain_explosion_point)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0658:
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_renbaku 801B067C SetUpChainExplosion
# WHAT IT DOES: Sets Chain Explosion up.
# HOW: Starts the task that runs it. Its way is the camera's line of sight through the middle of the targets, flat on the ground: it starts 3744
#      before the middle and needs 30 frames to come as far behind it. The swing goes to the side of that way. This task ends at once.
# Entry: nothing; the targets are in a global. Exit: the way, its side, its step and the point where it starts.
.section .text.SetUpChainExplosion, "ax", @progbits
.globl SetUpChainExplosion
SetUpChainExplosion:
    addiu $sp, $sp, -0x58
    lui $a0, %hi(RunChainExplosion)
    addiu $a0, $a0, %lo(RunChainExplosion)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(chain_explosion_targets)
    lw $a0, %lo(chain_explosion_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    jal func_80042DA8
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    ori $v1, $zero, 0x360
    sh $v1, 0x10($s0)
    ori $v1, $zero, 0x6C0
    sh $v1, 0x12($s0)
    ori $v1, $zero, 0x170A
    sra $a0, $v0, 31
    lui $s1, %hi(chain_explosion_way)
    addiu $s1, $s1, %lo(chain_explosion_way)
    sh $v1, 0x14($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xC8
    sh $v0, 0xE($s0)
    sh $v0, 0xC($s0)
    lh $v0, 0x4($s0)
    lui $v1, %hi(camera_eye)
    lh $v1, %lo(camera_eye)($v1)
    addu $a1, $s1, $zero
    lui $at, %hi(D_801D9B48)
    sw $zero, %lo(D_801D9B48)($at)
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lh $v0, 0x8($s0)
    lui $v1, %hi(D_80158D04)
    lh $v1, %lo(D_80158D04)($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D9B4C)
    sw $v0, %lo(D_801D9B4C)($at)
    jal func_8003A08C
     addu $a0, $s1, $zero
    lw $v0, 0x0($s1)
    ori $a0, $zero, 0xEA0
    mult $v0, $a0
    mflo $v1
    lui $v0, %hi(D_801D9B4C)
    lw $v0, %lo(D_801D9B4C)($v0)
    nop
    mult $v0, $a0
    lhu $v0, 0x4($s0)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x12($sp)
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    ori $v1, $zero, 0xF9
    sh $v1, 0x18($s0)
    lw $a1, 0x0($s1)
    nop
    mult $a1, $v1
    mflo $a0
    lui $v0, %hi(D_801D9B4C)
    lw $v0, %lo(D_801D9B4C)($v0)
    nop
    mult $v0, $v1
    lui $v1, %hi(chain_explosion_line_point)
    addiu $v1, $v1, %lo(chain_explosion_line_point)
    lwl $a2, 0x13($sp)
    lwr $a2, 0x10($sp)
    lwl $a3, 0x17($sp)
    lwr $a3, 0x14($sp)
    swl $a2, 0x3($v1)
    swr $a2, 0x0($v1)
    swl $a3, 0x7($v1)
    swr $a3, 0x4($v1)
    subu $v0, $zero, $v0
    sra $a0, $a0, 12
    lui $at, %hi(D_801D9B58)
    sw $zero, %lo(D_801D9B58)($at)
    lui $at, %hi(D_801D9B68)
    sw $zero, %lo(D_801D9B68)($at)
    lui $at, %hi(chain_explosion_side)
    sw $v0, %lo(chain_explosion_side)($at)
    lui $at, %hi(D_801D9B5C)
    sw $a1, %lo(D_801D9B5C)($at)
    lui $at, %hi(chain_explosion_step)
    sw $a0, %lo(chain_explosion_step)($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9B6C)
    sw $v0, %lo(D_801D9B6C)($at)
    lwl $v0, 0x3($v1)
    lwr $v0, 0x0($v1)
    lwl $a0, 0x7($v1)
    lwr $a0, 0x4($v1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $a0, 0xB($s0)
    swr $a0, 0x8($s0)
    lui $a1, %hi(chain_explosion_point)
    addiu $a1, $a1, %lo(chain_explosion_point)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
