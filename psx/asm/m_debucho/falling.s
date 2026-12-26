# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debucho 801B1240 RunFatChocoboShadow
# WHAT IT DOES: Draws the shadow of the falling chocobo on the ground.
# HOW: It grows from its size to seven times as large in 45 frames and comes out of the dark, stays at six times for 30, and fades out in 15.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunFatChocoboShadow, "ax", @progbits
.globl RunFatChocoboShadow
RunFatChocoboShadow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2D
    beq $v0, $zero, .L801B12D4
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801C4190)
    sh $v0, %lo(D_801C4190)($at)
    lui $at, %hi(fat_chocobo_shadow_matrix)
    sh $v0, %lo(fat_chocobo_shadow_matrix)($at)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C417A)
    sh $v0, %lo(D_801C417A)($at)
    j .L801B1364
     nop
.L801B12D4:
    addiu $v1, $v1, -0x2D
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B1304
     ori $v0, $zero, 0x6000
    lui $at, %hi(D_801C4190)
    sh $v0, %lo(D_801C4190)($at)
    lui $at, %hi(fat_chocobo_shadow_matrix)
    sh $v0, %lo(fat_chocobo_shadow_matrix)($at)
    lui $at, %hi(D_801C417A)
    sh $zero, %lo(D_801C417A)($at)
    j .L801B1364
     nop
.L801B1304:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B1358
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x6000
    lui $at, %hi(D_801C4190)
    sh $v0, %lo(D_801C4190)($at)
    lui $at, %hi(fat_chocobo_shadow_matrix)
    sh $v0, %lo(fat_chocobo_shadow_matrix)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    lui $at, %hi(D_801C417A)
    sh $v1, %lo(D_801C417A)($at)
    j .L801B1364
     nop
.L801B1358:
    addiu $v0, $zero, -0x1
    j .L801B1400
     sh $v0, 0x0($s0)
.L801B1364:
    lui $a0, %hi(fat_chocobo_view)
    addiu $a0, $a0, %lo(fat_chocobo_view)
    lui $a2, %hi(fat_chocobo_shadow_view)
    lw $a2, %lo(fat_chocobo_shadow_view)($a2)
    lui $a1, %hi(fat_chocobo_shadow_matrix)
    addiu $a1, $a1, %lo(fat_chocobo_shadow_matrix)
    jal CompMatrix
     nop
    lui $a0, %hi(fat_chocobo_shadow_view)
    lw $a0, %lo(fat_chocobo_shadow_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(fat_chocobo_shadow_view)
    lw $a0, %lo(fat_chocobo_shadow_view)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(fat_chocobo_shadow_request)
    addiu $a0, $a0, %lo(fat_chocobo_shadow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1400
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1400:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_debucho 801B1414 RunFatChocoboRing
# WHAT IT DOES: Draws the ring that runs out over the ground where the chocobo lands.
# HOW: It grows evenly from its size to six times as large in 15 frames and fades out in the last five.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunFatChocoboRing, "ax", @progbits
.globl RunFatChocoboRing
RunFatChocoboRing:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B145C
     addiu $v1, $v1, -0xA
    lui $at, %hi(D_801C41AE)
    sh $zero, %lo(D_801C41AE)($at)
    j .L801B149C
     lui $v0, 0x8888
.L801B145C:
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B1474
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B1570
     sh $v0, 0x0($s0)
.L801B1474:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C41AE)
    sh $v0, %lo(D_801C41AE)($at)
    lui $v0, 0x8888
.L801B149C:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    lui $a0, %hi(fat_chocobo_view)
    addiu $a0, $a0, %lo(fat_chocobo_view)
    lui $a2, %hi(fat_chocobo_ring_view)
    lw $a2, %lo(fat_chocobo_ring_view)($a2)
    lui $a1, %hi(fat_chocobo_ring_matrix)
    addiu $a1, $a1, %lo(fat_chocobo_ring_matrix)
    lui $at, %hi(D_801C41C4)
    sh $v0, %lo(D_801C41C4)($at)
    lui $at, %hi(D_801C41BC)
    sh $v0, %lo(D_801C41BC)($at)
    jal CompMatrix
     sh $v0, 0x0($a1)
    lui $a0, %hi(fat_chocobo_ring_view)
    lw $a0, %lo(fat_chocobo_ring_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(fat_chocobo_ring_view)
    lw $a0, %lo(fat_chocobo_ring_view)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(fat_chocobo_ring_request)
    addiu $a0, $a0, %lo(fat_chocobo_ring_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1570
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1570:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_debucho 801B1584 RunFatChocoboSmoke
# WHAT IT DOES: Draws and moves one puff of the smoke round the chocobo.
# HOW: Shows one picture in each of sixteen frames. To the sides it loses a sixteenth of its speed in every frame, upwards it gains one.
# Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
.section .text.RunFatChocoboSmoke, "ax", @progbits
.globl RunFatChocoboSmoke
RunFatChocoboSmoke:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal SetFatChocoboSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $a0, %hi(fat_chocobo_smoke_request)
    addiu $a0, $a0, %lo(fat_chocobo_smoke_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(fat_chocobo_smoke_pictures)
    addiu $at, $at, %lo(fat_chocobo_smoke_pictures)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B16A8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B163C
     addiu $v0, $zero, -0x1
    j .L801B16A8
     sh $v0, 0x0($s0)
.L801B163C:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    lh $v1, 0x10($s0)
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
.L801B16A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_debucho 801B16BC StartFatChocoboSmoke
# WHAT IT DOES: Starts the smoke round the chocobo as it lands.
# HOW: Fifteen puffs in each of six frames, on a circle of 3500 round the middle. They fly outwards and up at random speeds and have random
#      sizes.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartFatChocoboSmoke, "ax", @progbits
.globl StartFatChocoboSmoke
StartFatChocoboSmoke:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1888
     addu $s5, $v0, $v1
    addu $s3, $zero, $zero
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
.L801B170C:
    lui $a0, %hi(RunFatChocoboSmoke)
    addiu $a0, $a0, %lo(RunFatChocoboSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    addu $s0, $v0, $zero
    mult $s0, $s4
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x64
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    sh $v0, 0x4($s2)
    jal rcos
     sh $zero, 0x6($s2)
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    jal rsin
     sh $v0, 0x8($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s2)
    mult $v0, $s4
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xE($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1840
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3FFF
.L801B1840:
    sra $v0, $v0, 14
    sll $v0, $v0, 14
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4000
    sh $v0, 0x14($s2)
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B170C
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B1888
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1888:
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

# @routine m_debucho 801B18B0 ShakeFatChocoboCamera
# WHAT IT DOES: Shakes the camera after the chocobo has landed.
# HOW: In every second frame the camera and the point it looks at go up by an amount that shrinks from 500 to nothing over 30 frames. The camera
#      script sets both again in between.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.ShakeFatChocoboCamera, "ax", @progbits
.globl ShakeFatChocoboCamera
ShakeFatChocoboCamera:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1978
     addu $a3, $v0, $v1
    lhu $v1, 0x2($a3)
    nop
    andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B1950
     lui $a0, 0x8888
    ori $a0, $a0, 0x8889
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
    mult $v0, $a0
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lui $a2, %hi(D_80158D02)
    addiu $a2, $a2, %lo(D_80158D02)
    lhu $a0, 0x0($a2)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    addiu $v1, $v1, 0x1F4
    lhu $v0, 0x0($a1)
    subu $a0, $a0, $v1
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    sh $a0, 0x0($a2)
.L801B1950:
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1978
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B1978:
    jr $ra
     nop

# @routine m_debucho 801B1980 DropFatChocobo
# WHAT IT DOES: Lets the chocobo fall.
# HOW: By 666 in each of 15 frames, which is the height it was put at.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.DropFatChocobo, "ax", @progbits
.globl DropFatChocobo
DropFatChocobo:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B19E4
     addu $a1, $v0, $v1
    lui $v1, %hi(D_80153D22)
    addiu $v1, $v1, %lo(D_80153D22)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x29A
    sh $v0, 0x0($v1)
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B19E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B19E4:
    jr $ra
     nop

# @routine m_debucho 801B19EC DrawFatChocoboSky
# WHAT IT DOES: Draws a tile of one colour behind the battle while the chocobo falls.
# HOW: Two packets lie ready, one for each drawing buffer, and take turns. It lasts twelve frames.
# Entry: nothing; the running task holds the frame. Exit: the packet is added.
.section .text.DrawFatChocoboSky, "ax", @progbits
.globl DrawFatChocoboSky
DrawFatChocoboSky:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(fat_chocobo_sky_side)
    lw $a1, %lo(fat_chocobo_sky_side)($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sll $a1, $a1, 4
    lui $v0, %hi(fat_chocobo_sky_tiles)
    addiu $v0, $v0, %lo(fat_chocobo_sky_tiles)
    addiu $a0, $a0, 0x406C
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(fat_chocobo_sky_side)
    lw $v0, %lo(fat_chocobo_sky_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(fat_chocobo_sky_side)
    sw $v0, %lo(fat_chocobo_sky_side)($at)
    bne $v1, $zero, .L801B1A84
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B1A84
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1A84:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
