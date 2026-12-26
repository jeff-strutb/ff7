# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flea 801B0074 DrawFlareShell
# WHAT IT DOES: Draws a shell of fire round the blast.
# HOW: Place, angle and size make a matrix; the request for the model is made in the fast RAM. It fades from frame 16 on and ends after
#      frame 24.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFlareShell, "ax", @progbits
.globl DrawFlareShell
DrawFlareShell:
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
    lhu $v0, 0xE($s1)
    lhu $v1, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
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
    lh $v0, 0x14($s1)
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
    lui $v0, %hi(flare_shell_model)
    addiu $v0, $v0, %lo(flare_shell_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L801B0190
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x10
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0190:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B01C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B021C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0200
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0200:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B021C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_flea 801B0234 DrawFlareGroundFire
# WHAT IT DOES: Draws the ring of fire on the ground.
# HOW: As the shell, with another model and one angle. It fades from frame 16 on and ends after frame 24.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFlareGroundFire, "ax", @progbits
.globl DrawFlareGroundFire
DrawFlareGroundFire:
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
    lhu $v0, 0xE($s1)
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
    lh $v0, 0x14($s1)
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
    lui $v0, %hi(flare_ground_fire_model)
    addiu $v0, $v0, %lo(flare_ground_fire_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L801B0348
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x10
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0348:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0380
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0380:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B03D4
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B03B8
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B03B8:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B03D4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_flea 801B03EC DrawFlareGroundFireSlow
# WHAT IT DOES: Draws the slower ring of fire on the ground.
# HOW: The same model once more. It fades from frame 18 on and ends after frame 26.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFlareGroundFireSlow, "ax", @progbits
.globl DrawFlareGroundFireSlow
DrawFlareGroundFireSlow:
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
    lhu $v0, 0xE($s1)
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
    lh $v0, 0x14($s1)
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
    lui $v0, %hi(flare_ground_fire_model)
    addiu $v0, $v0, %lo(flare_ground_fire_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x12
    bne $v0, $zero, .L801B0500
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x12
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0500:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0x1A
    bne $v1, $zero, .L801B0538
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0538:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B058C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0570
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0570:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B058C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_flea 801B05A4 DrawFlareBall
# WHAT IT DOES: Draws the ball of fire in the middle of the blast.
# HOW: A sprite that grows. Its picture stays the first one for five frames, then steps once in each frame up to the sixteenth.
# Entry: nothing; the running task has the place, the size and its growth, the picture and how much nearer it is drawn. Exit: the packet pointer
#        moves on.
.section .text.DrawFlareBall, "ax", @progbits
.globl DrawFlareBall
DrawFlareBall:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    lh $a2, 0x12($s0)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L801B05FC
     ori $v1, $zero, 0x80
    addiu $v0, $a0, -0x10
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
.L801B05FC:
    lui $v0, %hi(D_801D34EC)
    addiu $v0, $v0, %lo(D_801D34EC)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D34EE)
    sb $v1, %lo(D_801D34EE)($at)
    lui $at, %hi(D_801D34ED)
    sb $v1, %lo(D_801D34ED)($at)
    sb $v1, 0x0($v0)
    lhu $v0, 0xC($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    lui $at, %hi(D_801D34F0)
    sh $v0, %lo(D_801D34F0)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0660
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0660:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06E4
     nop
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801B0698
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s0)
.L801B0698:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B06BC
     nop
    lhu $v0, 0xC($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s0)
.L801B06BC:
    lh $v0, 0xC($s0)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B06D4
     ori $v0, $zero, 0xF
    sh $v0, 0xC($s0)
.L801B06D4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B06E4:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_flea 801B06F8 DrawFlareRing
# WHAT IT DOES: Draws the wave of light on the ground.
# HOW: The first picture of a sprite, laid flat, that grows. It fades from frame 16 on and ends after frame 24.
# Entry: nothing; the running task has the place, the size and its growth. Exit: the packet pointer moves on.
.section .text.DrawFlareRing, "ax", @progbits
.globl DrawFlareRing
DrawFlareRing:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x18
    sw $v0, 0x20($sp)
    sw $v0, 0x1C($sp)
    jal ScaleMatrix
     sw $v0, 0x18($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L801B07C0
     ori $v1, $zero, 0x80
    addiu $v0, $a0, -0x10
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
.L801B07C0:
    lui $v0, %hi(D_801D34F8)
    addiu $v0, $v0, %lo(D_801D34F8)
    addiu $a0, $v0, -0x4
    lui $at, %hi(D_801D34FA)
    sb $v1, %lo(D_801D34FA)($at)
    lui $at, %hi(D_801D34F9)
    sb $v1, %lo(D_801D34F9)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flare_packet_pointer)
    lw $a3, %lo(flare_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D34FC)
    sh $zero, %lo(D_801D34FC)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(flare_packet_pointer)
    sw $v0, %lo(flare_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0820
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0820:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0868
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0858
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0858:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0868:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
