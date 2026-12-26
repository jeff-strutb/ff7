# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dragonn 801B0074 DrawDragonForceFlatLight
# WHAT IT DOES: Draws the turning light in the target's middle as a flat sprite.
# HOW: Turned about the line of sight and laid a quarter of its size nearer to the camera. It grows for 12 frames, keeps its full size and
#      shrinks from frame 40 on; it ends at 52. The model drawn by the next routine took its place: nothing is known to start this one.
# Entry: nothing; the running task holds the place, the turn in stepX, the full size in stepZ and the size in valueC.
# Exit: the packet pointer moves on.
.section .text.DrawDragonForceFlatLight, "ax", @progbits
.globl DrawDragonForceFlatLight
DrawDragonForceFlatLight:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addiu $a0, $s1, 0x4
    lhu $a1, 0x14($s1)
    addu $a2, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 18
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(dragon_force_light_request)
    addiu $a0, $a0, %lo(dragon_force_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_force_packets)
    lw $a3, %lo(dragon_force_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(dragon_force_packets)
    sw $v0, %lo(dragon_force_packets)($at)
    slti $v1, $v1, 0x34
    bne $v1, $zero, .L801B0144
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0144:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01C0
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    lh $a0, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L801B0188
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x12($s1)
    j .L801B01A8
     addu $v0, $v0, $v1
.L801B0188:
    slti $v0, $a0, 0x28
    bne $v0, $zero, .L801B01A4
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    j .L801B01A8
     subu $v0, $v0, $v1
.L801B01A4:
    lhu $v0, 0x10($s1)
.L801B01A8:
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B01C0:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_dragonn 801B01D8 DrawDragonForceLight
# WHAT IT DOES: Draws the turning light in the target's middle.
# HOW: A half clear model, turned about the line of sight and laid a quarter of its size nearer to the camera. It grows for 12 frames, keeps its
#      full size and shrinks from frame 40 on; it ends at 52.
# Entry: nothing; the running task holds the place, the turn in stepX, the full size in stepZ and the size in valueC.
# Exit: the packet pointer moves on.
.section .text.DrawDragonForceLight, "ax", @progbits
.globl DrawDragonForceLight
DrawDragonForceLight:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addiu $a0, $s1, 0x4
    lhu $a1, 0x14($s1)
    addu $a2, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 18
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_force_packets)
    lw $a3, %lo(dragon_force_packets)($a3)
    lui $v0, %hi(dragon_force_light_model)
    addiu $v0, $v0, %lo(dragon_force_light_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(dragon_force_packets)
    sw $v0, %lo(dragon_force_packets)($at)
    slti $v1, $v1, 0x34
    bne $v1, $zero, .L801B02E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0364
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    lh $a0, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L801B032C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x12($s1)
    j .L801B034C
     addu $v0, $v0, $v1
.L801B032C:
    slti $v0, $a0, 0x28
    bne $v0, $zero, .L801B0348
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    j .L801B034C
     subu $v0, $v0, $v1
.L801B0348:
    lhu $v0, 0x10($s1)
.L801B034C:
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0364:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_dragonn 801B037C DrawDragonForceShrinking
# WHAT IT DOES: Draws a ring of light that closes in on the target.
# HOW: The ring turns about its axis and gets smaller. It comes out of the dark in the first 8 frames and ends at 12.
# Entry: nothing; the running task holds the place, the turn in stepX, the size in stepZ and the model's number in valueD.
# Exit: the packet pointer moves on.
.section .text.DrawDragonForceShrinking, "ax", @progbits
.globl DrawDragonForceShrinking
DrawDragonForceShrinking:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x18($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(dragon_force_closing_models)
    addiu $at, $at, %lo(dragon_force_closing_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B049C
     addu $a0, $zero, $zero
    sll $v1, $v1, 9
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B049C:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_force_packets)
    lw $a3, %lo(dragon_force_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(dragon_force_packets)
    sw $v0, %lo(dragon_force_packets)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B04E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0534
     nop
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v0, 0x10($s1)
    lhu $a1, 0x12($s1)
    addu $v1, $v1, $a0
    subu $v0, $v0, $a1
    sh $v0, 0x10($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0524
     sh $v1, 0xC($s1)
    sh $zero, 0x10($s1)
.L801B0524:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0534:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_dragonn 801B054C DrawDragonForceGrowing
# WHAT IT DOES: Draws a ring of light that opens round the target.
# HOW: The ring turns about its axis and gets larger. It goes dark from frame 4 on and ends at 12.
# Entry: nothing; the running task holds the place, the turn in stepX, the size in stepZ and the model's number in valueD.
# Exit: the packet pointer moves on.
.section .text.DrawDragonForceGrowing, "ax", @progbits
.globl DrawDragonForceGrowing
DrawDragonForceGrowing:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x18($s1)
    lui $s0, %hi(D_1F800000)
    sll $v0, $v0, 2
    lui $at, %hi(dragon_force_opening_models)
    addiu $at, $at, %lo(dragon_force_opening_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    sw $v1, %lo(D_1F800000)($s0)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B0680
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v1, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    sll $v0, $v0, 25
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B0680
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0680:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_force_packets)
    lw $a3, %lo(dragon_force_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(dragon_force_packets)
    sw $v0, %lo(dragon_force_packets)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B06C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0708
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $a1, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a2, 0x12($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
    sh $a0, 0x2($s1)
.L801B0708:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_dragonn 801B0720 RunDragonForce
# WHAT IT DOES: Runs Dragon Force frame by frame.
# HOW: A table holds the frame each of the 8 rings starts at: four that close in, then four that open. Frame 55 tells the battle of the hit. It
#      ends at 60.
# Entry: nothing; the running task holds the place, the rings' values and how many have started in valueD. Exit: nothing.
.section .text.RunDragonForce, "ax", @progbits
.globl RunDragonForce
RunDragonForce:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B08C8
     addu $s0, $v0, $s1
    lh $a0, 0x18($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 1
    lui $at, %hi(dragon_force_ring_starts)
    addiu $at, $at, %lo(dragon_force_ring_starts)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B0888
     ori $v0, $zero, 0x37
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B0884
     slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B07FC
     nop
    lui $a0, %hi(DrawDragonForceShrinking)
    addiu $a0, $a0, %lo(DrawDragonForceShrinking)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $zero, 0xC($a2)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0xE($a2)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x10($a2)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x12($a2)
    lhu $v0, 0x18($s0)
    j .L801B0870
     sh $v0, 0x18($a2)
.L801B07FC:
    lui $a0, %hi(DrawDragonForceGrowing)
    addiu $a0, $a0, %lo(DrawDragonForceGrowing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0xC($a2)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0xE($a2)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x10($a2)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x12($a2)
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, -0x4
    sh $v0, 0x18($a2)
.L801B0870:
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x18($s0)
    lh $v1, 0x2($s0)
.L801B0884:
    ori $v0, $zero, 0x37
.L801B0888:
    bne $v1, $v0, .L801B08A0
     nop
    lui $a0, %hi(dragon_force_target)
    lw $a0, %lo(dragon_force_target)($a0)
    jal ShowTargetHit
     nop
.L801B08A0:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B08B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B08B8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B08C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dragonn 801B08E0 SetUpDragonForce
# WHAT IT DOES: Sets up the rings and the light of Dragon Force.
# HOW: One frame after the textures were loaded. Starts the task of the rings at the target's middle and the turning light at the same place.
# Entry: nothing. Exit: two tasks more; the running one ends.
.section .text.SetUpDragonForce, "ax", @progbits
.globl SetUpDragonForce
SetUpDragonForce:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunDragonForce)
    addiu $a0, $a0, %lo(RunDragonForce)
    sw $s2, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     lui $s2, 0x2AAA
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $s0, $v0, 5
    lui $a0, %hi(dragon_force_target)
    lw $a0, %lo(dragon_force_target)($a0)
    addu $s0, $s0, $s1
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
    ori $v0, $zero, 0x1000
    sh $v0, 0x10($s0)
    lhu $v1, 0x10($s0)
    ori $s2, $s2, 0xAAAB
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s2
    lui $a0, %hi(DrawDragonForceLight)
    addiu $a0, $a0, %lo(DrawDragonForceLight)
    sh $zero, 0xC($s0)
    sh $zero, 0x14($s0)
    sh $zero, 0x18($s0)
    addiu $v0, $zero, -0x120
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x155
    sra $v1, $v1, 31
    sh $v0, 0x12($s0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($s0)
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
    ori $v1, $zero, 0x1333
    sh $v1, 0x10($v0)
    lhu $a0, 0x10($v0)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    mult $v1, $s2
    sh $zero, 0xC($v0)
    sh $zero, 0x14($v0)
    ori $v1, $zero, 0x20
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x199
    sra $a0, $a0, 31
    sh $v1, 0x12($v0)
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $a0
    sh $v1, 0x16($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dragonn 801B0A54 BeginDragonForce
# WHAT IT DOES: Starts Dragon Force.
# HOW: Starts the task that changes the packet buffers, loads the textures and keeps the first of the targets.
# Entry: targets, a bit for each actor. Exit: the tasks run and the sound plays.
.section .text.BeginDragonForce, "ax", @progbits
.globl BeginDragonForce
BeginDragonForce:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(DragonForcePacketBufferTask)
    addiu $a0, $a0, %lo(DragonForcePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(dragon_force_textures)
    addiu $a0, $a0, %lo(dragon_force_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(dragon_force_buffer_task)
    sw $v0, %lo(dragon_force_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0AB4:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0AD4
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0AD4
     nop
    lui $at, %hi(dragon_force_target)
    sw $v1, %lo(dragon_force_target)($at)
.L801B0AD4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0AB4
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpDragonForce)
    addiu $a0, $a0, %lo(SetUpDragonForce)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x130
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
