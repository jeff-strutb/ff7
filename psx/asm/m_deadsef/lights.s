# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B2DFC FlashDeadSephirothTask
# WHAT IT DOES: Lets the screen flash at the frames a table names.
# HOW: The screen goes white in two frames and comes back in six. The task's state counts the flashes; the table ends with -1.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.FlashDeadSephirothTask, "ax", @progbits
.globl FlashDeadSephirothTask
FlashDeadSephirothTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2EE4
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B2E44
     nop
    sh $zero, 0x0($s0)
.L801B2E44:
    lh $v0, 0x0($s0)
    lh $v1, 0x2($s0)
    sll $v0, $v0, 1
    lui $at, %hi(dead_sephiroth_flash_frames)
    addiu $at, $at, %lo(dead_sephiroth_flash_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $s1, %hi(dead_sephiroth_flash_frames)
    addiu $s1, $s1, %lo(dead_sephiroth_flash_frames)
    bne $v1, $v0, .L801B2E78
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x2
.L801B2E78:
    lh $v0, 0x0($s0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s1
    lh $v0, 0x0($v0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x2
    bne $v1, $v0, .L801B2ED4
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x6
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    addu $v0, $v0, $s1
    lh $v1, 0x0($v0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B2ED4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2ED4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2EE4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_deadsef 801B2EFC DrawDeadSephirothRay
# WHAT IT DOES: Draws one ray of light at the matrix that is set.
# HOW: The fade takes it towards black.
# Entry: the fade, 0x1000 for black. Exit: the packet pointer moves on.
.section .text.DrawDeadSephirothRay, "ax", @progbits
.globl DrawDeadSephirothRay
DrawDeadSephirothRay:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    sw $ra, 0x14($sp)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B437E)
    addiu $v0, $v0, %lo(D_801B437E)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addu $a2, $zero, $zero
    sh $s0, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x78
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_deadsef 801B2F64 DrawDeadSephirothRayTask
# WHAT IT DOES: Runs one ray of light.
# HOW: It comes out of the dark in 20 frames, stays for five and goes back in 20. It stands at the body's middle, faces the camera, and is
#      turned by its angle; the task holds its width and how far from the middle it begins.
# Entry: nothing; the running task is the ray. Exit: the packet pointer moves on.
.section .text.DrawDeadSephirothRayTask, "ax", @progbits
.globl DrawDeadSephirothRayTask
DrawDeadSephirothRayTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B2FCC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    j .L801B3018
     subu $s2, $v1, $v0
.L801B2FCC:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B3018
     addu $s2, $zero, $zero
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B300C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B3018
     subu $s2, $v0, $v1
.L801B300C:
    addiu $v0, $zero, -0x1
    j .L801B30EC
     sh $v0, 0x0($s1)
.L801B3018:
    lui $a0, %hi(dead_sephiroth_light_place)
    addiu $a0, $a0, %lo(dead_sephiroth_light_place)
    addu $a1, $zero, $zero
    lui $s0, %hi(dead_sephiroth_ray_view)
    addiu $s0, $s0, %lo(dead_sephiroth_ray_view)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    lui $a1, %hi(dead_sephiroth_ray_work)
    lw $a1, %lo(dead_sephiroth_ray_work)($a1)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $v0, %hi(dead_sephiroth_ray_work)
    lw $v0, %lo(dead_sephiroth_ray_work)($v0)
    addu $a0, $s0, $zero
    addiu $a1, $v0, 0x10
    addu $a2, $a1, $zero
    sw $zero, 0x2C($v0)
    sw $zero, 0x28($v0)
    jal CompMatrix
     sw $zero, 0x24($v0)
    lui $a1, %hi(dead_sephiroth_ray_shape)
    addiu $a1, $a1, %lo(dead_sephiroth_ray_shape)
    lui $a0, %hi(dead_sephiroth_ray_work)
    lw $a0, %lo(dead_sephiroth_ray_work)($a0)
    lhu $v0, 0x14($s1)
    addiu $a0, $a0, 0x10
    sh $v0, 0x0($a1)
    lh $v0, 0x16($s1)
    nop
    lui $at, %hi(D_801B43BC)
    sw $v0, %lo(D_801B43BC)($at)
    jal CompMatrix
     addu $a2, $a0, $zero
    lui $a0, %hi(dead_sephiroth_ray_work)
    lw $a0, %lo(dead_sephiroth_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(dead_sephiroth_ray_work)
    lw $a0, %lo(dead_sephiroth_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    jal DrawDeadSephirothRay
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B30EC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B30EC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_deadsef 801B3108 StartDeadSephirothRaysTask
# WHAT IT DOES: Sends rays of light out of the body for 140 frames.
# HOW: Five rays in eight frames. Each is turned on from the last one by at least a quarter turn, with a random width and a random distance.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartDeadSephirothRaysTask, "ax", @progbits
.globl StartDeadSephirothRaysTask
StartDeadSephirothRaysTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B325C
     addu $s1, $v0, $v1
    lui $v0, %hi(dead_sephiroth_ray_count)
    lw $v0, %lo(dead_sephiroth_ray_count)($v0)
    nop
    addiu $v0, $v0, 0xA0
    lui $at, %hi(dead_sephiroth_ray_count)
    sw $v0, %lo(dead_sephiroth_ray_count)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B3234
     nop
.L801B3160:
    lui $a0, %hi(DrawDeadSephirothRayTask)
    addiu $a0, $a0, %lo(DrawDeadSephirothRayTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $zero, 0xC($s0)
    jal func_80042DA8
     sh $zero, 0xE($s0)
    lui $v1, %hi(dead_sephiroth_ray_angle)
    lw $v1, %lo(dead_sephiroth_ray_angle)($v1)
    andi $v0, $v0, 0x7FF
    addiu $v1, $v1, 0x400
    addu $v1, $v1, $v0
    lui $at, %hi(dead_sephiroth_ray_angle)
    sw $v1, %lo(dead_sephiroth_ray_angle)($at)
    jal func_80042DA8
     sh $v1, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B31C4
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B31C4:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    jal func_80042DA8
     sh $v0, 0x14($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a1, %hi(dead_sephiroth_ray_count)
    lw $a1, %lo(dead_sephiroth_ray_count)($a1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x100
    lui $at, %hi(dead_sephiroth_ray_count)
    sw $a1, %lo(dead_sephiroth_ray_count)($at)
    slti $a1, $a1, 0x100
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    subu $v0, $zero, $v0
    beq $a1, $zero, .L801B3160
     sh $v0, 0x16($s0)
.L801B3234:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8C
    bne $v0, $zero, .L801B325C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B325C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_deadsef 801B3274 DrawDeadSephirothGlintTask
# WHAT IT DOES: Draws one glint on the body.
# HOW: It grows to its size in two frames and shrinks again in two, both along a curve.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.DrawDeadSephirothGlintTask, "ax", @progbits
.globl DrawDeadSephirothGlintTask
DrawDeadSephirothGlintTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801B32D0
     nop
    sll $a0, $a0, 11
    jal EaseDeadSephirothProgress
     ori $a1, $zero, 0x1FF
    lh $v1, 0x14($s0)
    nop
    mult $v1, $v0
    mflo $v0
    j .L801B3318
     sra $v0, $v0, 12
.L801B32D0:
    addiu $a0, $a0, -0x2
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801B330C
     sll $a0, $a0, 12
    sra $a0, $a0, 1
    jal EaseDeadSephirothProgress
     addiu $a1, $zero, -0x1FF
    lh $a0, 0x14($s0)
    nop
    subu $v1, $zero, $a0
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    j .L801B3318
     addu $v0, $a0, $v0
.L801B330C:
    addiu $v0, $zero, -0x1
    j .L801B3378
     sh $v0, 0x0($s0)
.L801B3318:
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(dead_sephiroth_glint_request)
    addiu $a0, $a0, %lo(dead_sephiroth_glint_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x74
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3378
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3378:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_deadsef 801B338C StartDeadSephirothGlintsTask
# WHAT IT DOES: Lets glints show on the body for 140 frames.
# HOW: One in every second frame, within 800 of the body's middle in each direction, with a random size.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartDeadSephirothGlintsTask, "ax", @progbits
.globl StartDeadSephirothGlintsTask
StartDeadSephirothGlintsTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3548
     addu $s3, $v0, $v1
    lui $v0, %hi(dead_sephiroth_glint_count)
    lw $v0, %lo(dead_sephiroth_glint_count)($v0)
    nop
    addiu $v0, $v0, 0x80
    lui $at, %hi(dead_sephiroth_glint_count)
    sw $v0, %lo(dead_sephiroth_glint_count)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B3520
     nop
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
    lui $s2, %hi(dead_sephiroth_middle)
    addiu $s2, $s2, %lo(dead_sephiroth_middle)
.L801B33FC:
    lui $a0, %hi(DrawDeadSephirothGlintTask)
    addiu $a0, $a0, %lo(DrawDeadSephirothGlintTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x0($s2)
    subu $v0, $v0, $v1
    addiu $a0, $a0, -0x320
    addu $v0, $v0, $a0
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x2($s2)
    subu $v0, $v0, $v1
    addiu $a0, $a0, -0x320
    addu $v0, $v0, $a0
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addiu $a0, $a0, -0x320
    addu $v0, $v0, $a0
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $a0, $v0, $zero
    bgez $a0, .L801B34F4
     sra $v0, $v0, 11
    addiu $v0, $a0, 0x7FF
    sra $v0, $v0, 11
.L801B34F4:
    sll $v0, $v0, 11
    lui $v1, %hi(dead_sephiroth_glint_count)
    lw $v1, %lo(dead_sephiroth_glint_count)($v1)
    subu $v0, $a0, $v0
    sh $v0, 0x14($s0)
    addiu $v1, $v1, -0x100
    lui $at, %hi(dead_sephiroth_glint_count)
    sw $v1, %lo(dead_sephiroth_glint_count)($at)
    slti $v1, $v1, 0x100
    beq $v1, $zero, .L801B33FC
     nop
.L801B3520:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8C
    bne $v0, $zero, .L801B3548
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B3548:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_deadsef 801B3568 WhitenDeadSephirothScreenTask
# WHAT IT DOES: Takes the whole screen to white.
# HOW: Adds a grey that grows to full white in 60 frames, and goes on with that. It never ends its task.
# Entry: nothing; the running draw task holds the frame. Exit: the packet pointer moves on.
.section .text.WhitenDeadSephirothScreenTask, "ax", @progbits
.globl WhitenDeadSephirothScreenTask
WhitenDeadSephirothScreenTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x3C
    beq $v0, $zero, .L801B35D0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v1, $v0, 8
    subu $v1, $v1, $v0
    j .L801B35D4
     sra $a0, $v1, 12
.L801B35D0:
    ori $a0, $zero, 0xFF
.L801B35D4:
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3608
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3608:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
