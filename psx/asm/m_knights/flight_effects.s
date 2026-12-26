# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801BB548 RunKnightsInwardRay
# WHAT IT DOES: Runs a ray that flies into the middle of the picture.
# HOW: It starts at its distance, moves inwards in ten frames, and gets shorter meanwhile.
# Entry: nothing; the running task holds the distance and the angle. Exit: the packet pointer moves on.
.section .text.RunKnightsInwardRay, "ax", @progbits
.globl RunKnightsInwardRay
RunKnightsInwardRay:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(inward_ray_work)
    lw $a0, %lo(inward_ray_work)($a0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    lhu $v0, 0x10($s2)
    addiu $a1, $a0, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v1, 0x6666
    lh $v0, 0x2($s2)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x4E0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    ori $s0, $zero, 0x1000
    lh $v1, 0xC($s2)
    subu $s0, $s0, $v0
    mult $v1, $s0
    lh $a0, 0x10($s2)
    mflo $s1
    jal rsin
     sra $s1, $s1, 12
    mult $s1, $v0
    lui $v1, %hi(inward_ray_work)
    lw $v1, %lo(inward_ray_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    sw $v0, 0x2C($v1)
    lh $a0, 0x10($s2)
    jal rcos
     sll $s0, $s0, 8
    mult $s1, $v0
    ori $v0, $zero, 0x200
    lui $v1, %hi(inward_ray_work)
    lw $v1, %lo(inward_ray_work)($v1)
    sra $s0, $s0, 12
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x34($v1)
    ori $v0, $zero, 0x20
    sw $v0, 0x8($v1)
    sw $s0, 0xC($v1)
    sw $zero, 0x10($v1)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x25
    jal ScaleMatrix
     sw $v0, 0x30($v1)
    lui $a0, %hi(inward_ray_work)
    lw $a0, %lo(inward_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(inward_ray_work)
    lw $a0, %lo(inward_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(inward_ray_request)
    addiu $a0, $a0, %lo(inward_ray_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4064
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BB6D0
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801BB6D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801BB6D0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BB6EC StartKnightsInwardRays
# WHAT IT DOES: Sends rays into the middle of the picture.
# HOW: The rate grows for 30 frames to 4 rays in a frame, stays for 56, and falls to nothing in 37. What is less than one ray is
#      kept for the next frame. A ray's angle is random, and its distance is between 300 and 499.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartKnightsInwardRays, "ax", @progbits
.globl StartKnightsInwardRays
StartKnightsInwardRays:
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
    bne $a0, $zero, .L801BB8AC
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801BB760
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
    j .L801BB7C0
     sra $v1, $v0, 12
.L801BB760:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x38
    beq $v0, $zero, .L801BB778
     addiu $v1, $v1, -0x38
    j .L801BB7C0
     ori $v1, $zero, 0x400
.L801BB778:
    slti $v0, $v1, 0x25
    bne $v0, $zero, .L801BB790
     lui $v0, 0xDD67
    addiu $v0, $zero, -0x1
    j .L801BB8AC
     sh $v0, 0x0($s1)
.L801BB790:
    ori $v0, $v0, 0xC8A7
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v1, $v0, 0x400
.L801BB7C0:
    lui $v0, %hi(inward_rays_due)
    lw $v0, %lo(inward_rays_due)($v0)
    nop
    addu $v0, $v1, $v0
    lui $at, %hi(inward_rays_due)
    sw $v0, %lo(inward_rays_due)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801BB89C
     nop
.L801BB7E4:
    lui $a0, %hi(RunKnightsInwardRay)
    addiu $a0, $a0, %lo(RunKnightsInwardRay)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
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
    addiu $v0, $v0, 0x12C
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    subu $v1, $zero, $v1
    mult $v1, $a1
    sra $v1, $v1, 31
    sh $v0, 0xC($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, %hi(inward_rays_due)
    lw $v1, %lo(inward_rays_due)($v1)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
    addiu $v1, $v1, -0x100
    lui $at, %hi(inward_rays_due)
    sw $v1, %lo(inward_rays_due)($at)
    slti $v1, $v1, 0x100
    beq $v1, $zero, .L801BB7E4
     nop
.L801BB89C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BB8AC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BB8C4 RunKnightsOutwardRay
# WHAT IT DOES: Runs a ray that flies out of the middle of the picture.
# HOW: It moves outwards in ten frames and gets longer meanwhile.
# Entry: nothing; the running task holds the distance and the angle. Exit: the packet pointer moves on.
.section .text.RunKnightsOutwardRay, "ax", @progbits
.globl RunKnightsOutwardRay
RunKnightsOutwardRay:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(outward_ray_work)
    lw $a0, %lo(outward_ray_work)($a0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    lhu $v0, 0x10($s2)
    addiu $a1, $a0, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v1, 0x6666
    lh $v0, 0x2($s2)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x4E0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    lh $v1, 0xC($s2)
    addu $s0, $v0, $zero
    mult $v1, $s0
    lh $a0, 0x10($s2)
    mflo $s1
    jal rsin
     sra $s1, $s1, 12
    mult $s1, $v0
    lui $v1, %hi(outward_ray_work)
    lw $v1, %lo(outward_ray_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    sw $v0, 0x2C($v1)
    lh $a0, 0x10($s2)
    jal rcos
     sll $s0, $s0, 8
    mult $s1, $v0
    ori $v0, $zero, 0x200
    lui $v1, %hi(outward_ray_work)
    lw $v1, %lo(outward_ray_work)($v1)
    sra $s0, $s0, 12
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x34($v1)
    ori $v0, $zero, 0x20
    sw $v0, 0x8($v1)
    sw $s0, 0xC($v1)
    sw $zero, 0x10($v1)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x25
    jal ScaleMatrix
     sw $v0, 0x30($v1)
    lui $a0, %hi(outward_ray_work)
    lw $a0, %lo(outward_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(outward_ray_work)
    lw $a0, %lo(outward_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(outward_ray_request)
    addiu $a0, $a0, %lo(outward_ray_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4064
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BBA48
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801BBA48
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801BBA48:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BBA64 StartKnightsOutwardRays
# WHAT IT DOES: Sends rays out of the middle of the picture.
# HOW: The rate grows for 57 frames to 3 rays in a frame, stays for 132, and falls to nothing in 15. What is less than one ray is
#      kept for the next frame. A ray's angle is random, and its distance is between 300 and 499.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartKnightsOutwardRays, "ax", @progbits
.globl StartKnightsOutwardRays
StartKnightsOutwardRays:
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
    bne $a0, $zero, .L801BBC08
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x39
    beq $v0, $zero, .L801BBAE0
     lui $v0, 0x8FB8
    ori $v0, $v0, 0x23EF
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    j .L801BBB48
     sra $v1, $v0, 12
.L801BBAE0:
    addiu $v1, $v1, -0x39
    slti $v0, $v1, 0x84
    beq $v0, $zero, .L801BBAF8
     addiu $v1, $v1, -0x84
    j .L801BBB48
     ori $v1, $zero, 0x300
.L801BBAF8:
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801BBB10
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801BBC08
     sh $v0, 0x0($s1)
.L801BBB10:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v1, $v0, 0x300
.L801BBB48:
    lui $v0, %hi(outward_rays_due)
    lw $v0, %lo(outward_rays_due)($v0)
    nop
    addu $v0, $v1, $v0
    lui $at, %hi(outward_rays_due)
    sw $v0, %lo(outward_rays_due)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801BBBF8
     nop
.L801BBB6C:
    lui $a0, %hi(RunKnightsOutwardRay)
    addiu $a0, $a0, %lo(RunKnightsOutwardRay)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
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
    addiu $v0, $v0, 0x12C
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, %hi(outward_rays_due)
    lw $v1, %lo(outward_rays_due)($v1)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
    addiu $v1, $v1, -0x100
    lui $at, %hi(outward_rays_due)
    sw $v1, %lo(outward_rays_due)($at)
    slti $v1, $v1, 0x100
    beq $v1, $zero, .L801BBB6C
     nop
.L801BBBF8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BBC08:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BBC20 DrawKnightsBackdropPiece
# WHAT IT DOES: Puts a picture on the screen.
# HOW: Writes a sprite and the command that sets its texture page. The page is put into the list last, so it is run first.
# Entry: the picture, the order table, the place for the packets. Exit: the place behind the packets.
.section .text.DrawKnightsBackdropPiece, "ax", @progbits
.globl DrawKnightsBackdropPiece
DrawKnightsBackdropPiece:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a2, $zero
    lui $v0, 0x400
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $v0, 0x0($s0)
    lw $v0, 0xC($s1)
    nop
    sw $v0, 0x4($s0)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x8($s0)
    lbu $v0, 0x4($s1)
    nop
    sb $v0, 0xC($s0)
    lbu $v0, 0x6($s1)
    addu $s3, $a1, $zero
    sb $v0, 0xD($s0)
    lhu $v0, 0x12($s1)
    addu $a0, $s3, $zero
    sh $v0, 0xE($s0)
    lw $v0, 0x8($s1)
    addu $a1, $s0, $zero
    jal AddPrim
     sw $v0, 0x10($s0)
    addiu $s2, $s0, 0x14
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    lhu $a3, 0x10($s1)
    ori $a2, $zero, 0x1
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s3, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    addiu $v0, $s0, 0x20
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_knights 801BBCE0 RunKnightsBackdrop
# WHAT IT DOES: Runs the picture behind the rays, which moves to the right all the time.
# HOW: Puts the same picture on the screen three times, 256 dots apart, and moves all of them by four dots in each frame. The shade grows, stays and
#      falls over the task's three spans of frames.
# Entry: nothing; the running task holds the spans. Exit: the packet pointer moves on.
.section .text.RunKnightsBackdrop, "ax", @progbits
.globl RunKnightsBackdrop
RunKnightsBackdrop:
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
    lh $a0, 0x4($s1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BBD54
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BBD30
     nop
    break 7
.L801BBD30:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BBD48
     lui $at, 0x8000
    bne $v0, $at, .L801BBD48
     nop
    break 6
.L801BBD48:
    mflo $v1
    j .L801BBDBC
     srl $v0, $v1, 5
.L801BBD54:
    lh $a1, 0x6($s1)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a1
    bne $v0, $zero, .L801BBDBC
     ori $v0, $zero, 0x80
    lh $a0, 0x8($s1)
    subu $v1, $v1, $a1
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BBDDC
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BBD8C
     nop
    break 7
.L801BBD8C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BBDA4
     lui $at, 0x8000
    bne $v0, $at, .L801BBDA4
     nop
    break 6
.L801BBDA4:
    mflo $v1
    nop
    sll $v0, $v1, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
.L801BBDBC:
    lui $at, %hi(D_801ECEBA)
    sb $v0, %lo(D_801ECEBA)($at)
    lui $at, %hi(D_801ECEB9)
    sb $v0, %lo(D_801ECEB9)($at)
    lui $at, %hi(D_801ECEB8)
    sb $v0, %lo(D_801ECEB8)($at)
    j .L801BBDE8
     nop
.L801BBDDC:
    addiu $v0, $zero, -0x1
    j .L801BBEB0
     sh $v0, 0x0($s1)
.L801BBDE8:
    lui $s0, %hi(backdrop_picture)
    addiu $s0, $s0, %lo(backdrop_picture)
    addu $a0, $s0, $zero
    lui $a2, %hi(battle_packet_pointer)
    lw $a2, %lo(battle_packet_pointer)($a2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(backdrop_scroll)
    lhu $v0, %lo(backdrop_scroll)($v0)
    addiu $a1, $a1, 0x406C
    addiu $v0, $v0, -0x100
    jal DrawKnightsBackdropPiece
     sh $v0, 0x0($s0)
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x406C
    addiu $v0, $v0, 0x100
    jal DrawKnightsBackdropPiece
     sh $v0, 0x0($s0)
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x406C
    addiu $v0, $v0, 0x100
    jal DrawKnightsBackdropPiece
     sh $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BBEB0
     nop
    lhu $v1, 0x2($s1)
    lui $v0, %hi(backdrop_scroll)
    lw $v0, %lo(backdrop_scroll)($v0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x4
    andi $v0, $v0, 0xFF
    lui $at, %hi(backdrop_scroll)
    sw $v0, %lo(backdrop_scroll)($at)
    sh $v1, 0x2($s1)
.L801BBEB0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BBEC8 RunKnightsStillModel
# WHAT IT DOES: Runs a model in the middle of the picture that comes out of black, stays, and fades. Nothing in the summon starts it.
# HOW: It is turned as the summon's space is, at three sixteenths of its size.
# Entry: nothing; the running task holds the three spans of frames. Exit: the packet pointer moves on.
.section .text.RunKnightsStillModel, "ax", @progbits
.globl RunKnightsStillModel
RunKnightsStillModel:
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
    lh $a0, 0x4($s0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BBF48
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BBF14
     nop
    break 7
.L801BBF14:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BBF2C
     lui $at, 0x8000
    bne $v0, $at, .L801BBF2C
     nop
    break 6
.L801BBF2C:
    mflo $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801ECECE)
    sh $v0, %lo(D_801ECECE)($at)
    j .L801BBFCC
     nop
.L801BBF48:
    lh $a1, 0x6($s0)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801BBF6C
     subu $v1, $v1, $a1
    lui $at, %hi(D_801ECECE)
    sh $zero, %lo(D_801ECECE)($at)
    j .L801BBFCC
     nop
.L801BBF6C:
    lh $a0, 0x8($s0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BBFC0
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BBF90
     nop
    break 7
.L801BBF90:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BBFA8
     lui $at, 0x8000
    bne $v0, $at, .L801BBFA8
     nop
    break 6
.L801BBFA8:
    mflo $v1
    nop
    lui $at, %hi(D_801ECECE)
    sh $v1, %lo(D_801ECECE)($at)
    j .L801BBFCC
     nop
.L801BBFC0:
    addiu $v0, $zero, -0x1
    j .L801BC0CC
     sh $v0, 0x0($s0)
.L801BBFCC:
    lui $v0, %hi(still_model_work)
    lw $v0, %lo(still_model_work)($v0)
    lui $a2, %hi(knights_view)
    addiu $a2, $a2, %lo(knights_view)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0x1C($v0)
    sw $a0, 0x20($v0)
    sw $a1, 0x24($v0)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x28($v0)
    sw $a0, 0x2C($v0)
    lui $a1, %hi(still_model_work)
    lw $a1, %lo(still_model_work)($a1)
    ori $v0, $zero, 0x300
    addiu $a0, $a1, 0x10
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $v1, %hi(still_model_work)
    lw $v1, %lo(still_model_work)($v1)
    addiu $v0, $zero, -0x25
    addiu $a0, $v1, 0x10
    sw $v0, 0x28($v1)
    ori $v0, $zero, 0x200
    sw $zero, 0x24($v1)
    jal SetRotMatrix
     sw $v0, 0x2C($v1)
    lui $a0, %hi(still_model_work)
    lw $a0, %lo(still_model_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(still_model_request)
    addiu $a0, $a0, %lo(still_model_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BC0CC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801BC0CC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801BC0E0 RunKnightsBall
# WHAT IT DOES: Runs a shining ball in the middle of the picture.
# HOW: It comes out of black, stays, and fades back over its three spans of frames. It turns by the same step in each frame.
# Entry: nothing; the running task holds the place and the settings. Exit: the packet pointer moves on.
.section .text.RunKnightsBall, "ax", @progbits
.globl RunKnightsBall
RunKnightsBall:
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
    lw $s0, 0x14($s1)
    nop
    lh $v0, 0x16($s0)
    nop
    bne $v0, $zero, .L801BC130
     nop
    lui $v0, %hi(ball_request_a)
    addiu $v0, $v0, %lo(ball_request_a)
    j .L801BC138
     nop
.L801BC130:
    lui $v0, %hi(ball_request_b)
    addiu $v0, $v0, %lo(ball_request_b)
.L801BC138:
    lui $at, %hi(ball_request)
    sw $v0, %lo(ball_request)($at)
    lh $v1, 0x2($s1)
    lh $a0, 0x10($s0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BC19C
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BC168
     nop
    break 7
.L801BC168:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BC180
     lui $at, 0x8000
    bne $v0, $at, .L801BC180
     nop
    break 6
.L801BC180:
    mflo $a0
    ori $v0, $zero, 0x1000
    lui $v1, %hi(ball_request)
    lw $v1, %lo(ball_request)($v1)
    subu $v0, $v0, $a0
    j .L801BC21C
     sh $v0, 0xA($v1)
.L801BC19C:
    lh $a1, 0x12($s0)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801BC1C0
     subu $v1, $v1, $a1
    lui $v0, %hi(ball_request)
    lw $v0, %lo(ball_request)($v0)
    j .L801BC21C
     sh $zero, 0xA($v0)
.L801BC1C0:
    lh $a0, 0x14($s0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BC210
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801BC1E4
     nop
    break 7
.L801BC1E4:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801BC1FC
     lui $at, 0x8000
    bne $v0, $at, .L801BC1FC
     nop
    break 6
.L801BC1FC:
    mflo $a0
    lui $v0, %hi(ball_request)
    lw $v0, %lo(ball_request)($v0)
    j .L801BC21C
     sh $a0, 0xA($v0)
.L801BC210:
    addiu $v0, $zero, -0x1
    j .L801BC31C
     sh $v0, 0x0($s1)
.L801BC21C:
    lui $a1, %hi(ball_work)
    lw $a1, %lo(ball_work)($a1)
    addu $a0, $s0, $zero
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(ball_work)
    lw $a1, %lo(ball_work)($a1)
    ori $v0, $zero, 0x300
    addiu $a0, $a1, 0x10
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $v1, %hi(ball_work)
    lw $v1, %lo(ball_work)($v1)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($v1)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($v1)
    lh $v0, 0x8($s1)
    addiu $a0, $v1, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($v1)
    lui $a0, %hi(ball_work)
    lw $a0, %lo(ball_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(ball_request)
    lw $a0, %lo(ball_request)($a0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BC31C
     nop
    lhu $v0, 0x0($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0xA($s0)
    lhu $a1, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x2($s0)
    sh $v1, 0x4($s0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BC31C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC334 RunKnightsLight
# WHAT IT DOES: Runs a light in the middle of the picture that turns and beats.
# HOW: Comes out of black in 36 frames. In the next 359 it grows by a quarter and beats once in 15 frames, the more the longer it lasts; it
#      fades in the last thirty of them. The light is two models of one size: one turns about all axes, the other faces the camera.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnightsLight, "ax", @progbits
.globl RunKnightsLight
RunKnightsLight:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0x24
    beq $v0, $zero, .L801BC3B0
     lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    sll $v1, $s0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $s1
    lui $at, %hi(D_801ECF06)
    sh $v0, %lo(D_801ECF06)($at)
    j .L801BC4C8
     ori $s2, $zero, 0x40
.L801BC3B0:
    addiu $s0, $s0, -0x24
    slti $v0, $s0, 0x167
    beq $v0, $zero, .L801BC4BC
     lui $v0, 0xB68D
    ori $v0, $v0, 0x3135
    sll $a1, $s0, 12
    mult $a1, $v0
    mfhi $a0
    lui $s3, 0x8888
    ori $s3, $s3, 0x8889
    mult $s0, $s3
    sra $v1, $s0, 31
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $v1, $s0, $v1
    sll $v1, $v1, 12
    mult $v1, $s3
    addu $a0, $a0, $a1
    sra $a0, $a0, 8
    sra $a1, $a1, 31
    subu $s1, $a0, $a1
    sra $v0, $s1, 8
    addiu $s2, $v0, 0x40
    mfhi $a0
    addu $a0, $a0, $v1
    sra $a0, $a0, 3
    sra $v1, $v1, 31
    jal rsin
     subu $a0, $a0, $v1
    addiu $v0, $v0, 0x1000
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 11
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x800
    mult $v1, $s1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    mult $s2, $v0
    mflo $v0
    sra $s2, $v0, 12
    slti $v0, $s0, 0x149
    beq $v0, $zero, .L801BC490
     addiu $v0, $s0, -0x149
    lui $at, %hi(D_801ECF06)
    sh $zero, %lo(D_801ECF06)($at)
    j .L801BC4C8
     nop
.L801BC490:
    sll $v0, $v0, 12
    mult $v0, $s3
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    subu $s1, $v1, $v0
    lui $at, %hi(D_801ECF06)
    sh $s1, %lo(D_801ECF06)($at)
    j .L801BC4C8
     nop
.L801BC4BC:
    addiu $v0, $zero, -0x1
    j .L801BC638
     sh $v0, 0x0($s4)
.L801BC4C8:
    lh $v0, 0x2($s4)
    lui $a0, %hi(beating_light_work)
    lw $a0, %lo(beating_light_work)($a0)
    sll $v0, $v0, 7
    sh $v0, 0x0($a0)
    lh $v0, 0x2($s4)
    nop
    sll $v0, $v0, 6
    sh $v0, 0x2($a0)
    lh $v0, 0x2($s4)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(beating_light_work)
    lw $v0, %lo(beating_light_work)($v0)
    addiu $v1, $zero, -0x25
    addiu $a0, $v0, 0x18
    addiu $a1, $v0, 0x8
    sw $v1, 0x30($v0)
    ori $v1, $zero, 0x200
    sw $zero, 0x2C($v0)
    sw $v1, 0x34($v0)
    sw $s2, 0x10($v0)
    sw $s2, 0xC($v0)
    jal ScaleMatrix
     sw $s2, 0x8($v0)
    lui $a0, %hi(beating_light_work)
    lw $a0, %lo(beating_light_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(beating_light_work)
    lw $a0, %lo(beating_light_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(beating_light_request)
    addiu $s0, $s0, %lo(beating_light_request)
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(light_turning_model)
    addiu $v0, $v0, %lo(light_turning_model)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4064
    lui $a0, %hi(beating_light_work)
    lw $a0, %lo(beating_light_work)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $a1, $a0, 0x18
    sh $zero, 0x4($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x0($a0)
    lui $a1, %hi(beating_light_work)
    lw $a1, %lo(beating_light_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ScaleMatrix
     addiu $a1, $a1, 0x8
    lui $a0, %hi(beating_light_work)
    lw $a0, %lo(beating_light_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(light_facing_model)
    addiu $v0, $v0, %lo(light_facing_model)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4060
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BC638
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801BC638:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801BC65C StartKnightsFlight1
# WHAT IT DOES: Starts the flight before the first knights.
# HOW: Two tunnels are drawn, one in the other.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight1, "ax", @progbits
.globl StartKnightsFlight1
StartKnightsFlight1:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(flight1_tunnels)
    addiu $s1, $s1, %lo(flight1_tunnels)
    addu $a0, $s1, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $s0, $s0, 5
    jal StartKnightsTunnel
     addu $s0, $s0, $v0
    jal StartKnightsTunnel
     addiu $a0, $s1, 0x34
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC6BC StartKnightsFlight2
# WHAT IT DOES: Starts the flight before the third knight.
# HOW: Two tunnels are drawn, one in the other.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight2, "ax", @progbits
.globl StartKnightsFlight2
StartKnightsFlight2:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(flight2_tunnels)
    addiu $s1, $s1, %lo(flight2_tunnels)
    addu $a0, $s1, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $s0, $s0, 5
    jal StartKnightsTunnel
     addu $s0, $s0, $v0
    jal StartKnightsTunnel
     addiu $a0, $s1, 0x34
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC71C StartKnightsFlight3
# WHAT IT DOES: Starts the flight before the fifth knight.
# HOW: One tunnel, with rays that fly into its middle.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight3, "ax", @progbits
.globl StartKnightsFlight3
StartKnightsFlight3:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(flight3_tunnel)
    addiu $a0, $a0, %lo(flight3_tunnel)
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sll $s0, $s0, 5
    jal StartKnightsTunnel
     addu $s0, $s0, $v0
    lui $a0, %hi(StartKnightsInwardRays)
    addiu $a0, $a0, %lo(StartKnightsInwardRays)
    jal StartEffectTask
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801BC778 StartKnightsFlight4
# WHAT IT DOES: Runs the start of the flight before the seventh knight.
# HOW: The moving picture comes first, for 37, 115 and 108 frames. The tunnel follows 37 frames later, when the picture is at its full shade.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartKnightsFlight4, "ax", @progbits
.globl StartKnightsFlight4
StartKnightsFlight4:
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
    bne $v1, $zero, .L801BC820
     addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    nop
    bne $v1, $zero, .L801BC7F0
     ori $v0, $zero, 0x25
    lui $a0, %hi(RunKnightsBackdrop)
    addiu $a0, $a0, %lo(RunKnightsBackdrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    ori $v1, $zero, 0x25
    sh $v1, 0x4($v0)
    ori $v1, $zero, 0x73
    sh $v1, 0x6($v0)
    ori $v1, $zero, 0x6C
    j .L801BC810
     sh $v1, 0x8($v0)
.L801BC7F0:
    bne $v1, $v0, .L801BC810
     nop
    lui $a0, %hi(flight4_tunnel)
    addiu $a0, $a0, %lo(flight4_tunnel)
    jal StartKnightsTunnel
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801BC810:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801BC820:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC838 StartKnightsFlight5
# WHAT IT DOES: Starts the flight before the ninth knight.
# HOW: One tunnel, with the light that beats and a shining ball in its middle.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight5, "ax", @progbits
.globl StartKnightsFlight5
StartKnightsFlight5:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $a0, %hi(RunKnightsLight)
    addiu $a0, $a0, %lo(RunKnightsLight)
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $s0, $s0, 5
    jal StartEffectTask
     addu $s0, $s0, $s1
    lui $a0, %hi(flight5_tunnel)
    addiu $a0, $a0, %lo(flight5_tunnel)
    jal StartKnightsTunnel
     nop
    lui $a0, %hi(RunKnightsBall)
    addiu $a0, $a0, %lo(RunKnightsBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lui $v1, %hi(flight5_ball)
    addiu $v1, $v1, %lo(flight5_ball)
    sw $v1, 0x14($v0)
    addiu $v1, $zero, -0x25
    sh $v1, 0x6($v0)
    ori $v1, $zero, 0x200
    sh $zero, 0x4($v0)
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC8D4 StartKnightsFlight6
# WHAT IT DOES: Starts the second shining ball, before the tenth knight.
# HOW: It is put where the first one was.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight6, "ax", @progbits
.globl StartKnightsFlight6
StartKnightsFlight6:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $a0, %hi(RunKnightsBall)
    addiu $a0, $a0, %lo(RunKnightsBall)
    sw $ra, 0x18($sp)
    sll $s0, $s0, 5
    jal StartEffectTask
     addu $s0, $s0, $s1
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lui $v1, %hi(flight6_ball)
    addiu $v1, $v1, %lo(flight6_ball)
    sw $v1, 0x14($v0)
    addiu $v1, $zero, -0x25
    sh $v1, 0x6($v0)
    ori $v1, $zero, 0x200
    sh $zero, 0x4($v0)
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BC950 StartKnightsFlight7
# WHAT IT DOES: Starts the rays that fly out of the middle, before the eleventh knight.
# HOW: Starts the task that sends them.
# Entry: nothing. Exit: this task ends itself.
.section .text.StartKnightsFlight7, "ax", @progbits
.globl StartKnightsFlight7
StartKnightsFlight7:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $a0, %hi(StartKnightsOutwardRays)
    addiu $a0, $a0, %lo(StartKnightsOutwardRays)
    sw $ra, 0x14($sp)
    sll $s0, $s0, 5
    jal StartEffectTask
     addu $s0, $s0, $v0
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
