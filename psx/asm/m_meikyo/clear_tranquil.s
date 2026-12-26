# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_meikyo 801B0094 UpdateClearTranquilDrop
# WHAT IT DOES: Draws one drop and moves it.
# HOW: It goes to black over its 16 frames. While the battle is paused it is drawn but does not move.
# Entry: the drop. Exit: the packet pointer moves on; the drop is free after its last frame.
.section .text.UpdateClearTranquilDrop, "ax", @progbits
.globl UpdateClearTranquilDrop
UpdateClearTranquilDrop:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x800
    sw $ra, 0x14($sp)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801C39B8)
    addiu $t0, $t0, %lo(D_801C39B8)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x80
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(clear_tranquil_packet_pointer)
    lw $a3, %lo(clear_tranquil_packet_pointer)($a3)
    sll $v0, $v0, 3
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801C39BA)
    sb $v1, %lo(D_801C39BA)($at)
    lui $at, %hi(D_801C39B9)
    sb $v1, %lo(D_801C39B9)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(clear_tranquil_packet_pointer)
    sw $v0, %lo(clear_tranquil_packet_pointer)($at)
    bne $v1, $zero, .L801B016C
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B016C
     nop
    sh $zero, 0x0($s0)
.L801B016C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_meikyo 801B0180 UpdateClearTranquilStreak
# WHAT IT DOES: Draws one streak of light that runs to its place.
# HOW: It lies along its own turn, from 600 to 200 for every frame that is left, so it gets nearer and shorter. It is a half clear line that is black
#      at its far end. It is not drawn when that end is behind the camera. While the battle is paused it is drawn but does not go on.
# Entry: the streak. Exit: the packet pointer moves on; the streak is free after 10 frames.
.section .text.UpdateClearTranquilStreak, "ax", @progbits
.globl UpdateClearTranquilStreak
UpdateClearTranquilStreak:
    addiu $sp, $sp, -0x68
    sw $s2, 0x50($sp)
    addu $s2, $a0, $zero
    addiu $a0, $s2, 0xC
    addiu $a1, $sp, 0x10
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    jal RotMatrixYXZ
     sw $s0, 0x48($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x30
    addu $a0, $s1, $zero
    addu $a1, $s1, $zero
    addiu $s4, $sp, 0x40
    addu $a2, $s4, $zero
    lh $v0, 0x2($s2)
    ori $s6, $zero, 0xA
    sh $zero, 0x32($sp)
    sh $zero, 0x30($sp)
    subu $v0, $s6, $v0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotTransSV
     sh $v0, 0x34($sp)
    addiu $s3, $sp, 0x38
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    lh $v1, 0x2($s2)
    addu $a2, $s4, $zero
    sh $zero, 0x3A($sp)
    sh $zero, 0x38($sp)
    subu $v1, $s6, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotTransSV
     sh $v0, 0x3C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(clear_tranquil_packet_pointer)
    lw $s0, %lo(clear_tranquil_packet_pointer)($s0)
    jal SetLineG2
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0x8
    addiu $s1, $sp, 0x44
    addu $a2, $s1, $zero
    jal RotTransPers
     addu $a3, $s4, $zero
    addu $s5, $v0, $zero
    blez $s5, .L801B0314
     addiu $a1, $s0, 0x10
    addu $a0, $s3, $zero
    addu $a2, $s1, $zero
    addu $a3, $s4, $zero
    ori $v0, $zero, 0x80
    sb $zero, 0x6($s0)
    sb $zero, 0x5($s0)
    sb $zero, 0x4($s0)
    sb $zero, 0xC($s0)
    sb $v0, 0xE($s0)
    jal RotTransPers
     sb $v0, 0xD($s0)
    addu $a1, $s0, $zero
    sra $a0, $s5, 2
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(clear_tranquil_packet_pointer)
    sw $v0, %lo(clear_tranquil_packet_pointer)($at)
.L801B0314:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B034C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s6, .L801B034C
     nop
    sh $zero, 0x0($s2)
.L801B034C:
    lw $ra, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_meikyo 801B0378 DrawClearTranquilParticles
# WHAT IT DOES: Draws and moves all particles.
# HOW: Each by its kind; free ones are left out.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawClearTranquilParticles, "ax", @progbits
.globl DrawClearTranquilParticles
DrawClearTranquilParticles:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(clear_tranquil_particles)
    addiu $s0, $s0, %lo(clear_tranquil_particles)
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x2
    sw $ra, 0x20($sp)
.L801B03A4:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $s3, .L801B03C4
     nop
    beq $v0, $s2, .L801B03D4
     addiu $v0, $s1, 0x1
    j .L801B03E0
     nop
.L801B03C4:
    jal UpdateClearTranquilStreak
     addu $a0, $s0, $zero
    j .L801B03E0
     addiu $v0, $s1, 0x1
.L801B03D4:
    jal UpdateClearTranquilDrop
     addu $a0, $s0, $zero
    addiu $v0, $s1, 0x1
.L801B03E0:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B03A4
     addiu $s0, $s0, 0x14
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_meikyo 801B0418 TakeClearTranquilParticle
# WHAT IT DOES: Finds a free particle and gives it a kind.
# HOW: Goes through the table from the front.
# Entry: the kind. Exit: the particle at its first frame, or NULL when all are in use.
.section .text.TakeClearTranquilParticle, "ax", @progbits
.globl TakeClearTranquilParticle
TakeClearTranquilParticle:
    addu $a1, $zero, $zero
    lui $a2, %hi(clear_tranquil_particles)
    addiu $a2, $a2, %lo(clear_tranquil_particles)
    sll $v0, $a1, 16
.L801B0428:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(clear_tranquil_particles)
    addiu $at, $at, %lo(clear_tranquil_particles)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B047C
     addiu $v0, $a1, 0x1
    lui $at, %hi(clear_tranquil_particles)
    addiu $at, $at, %lo(clear_tranquil_particles)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lui $at, %hi(D_801DB9DE)
    addiu $at, $at, %lo(D_801DB9DE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0498
     addu $v0, $v1, $a2
.L801B047C:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0428
     sll $v0, $a1, 16
    addu $v0, $zero, $zero
.L801B0498:
    jr $ra
     nop

# @routine m_meikyo 801B04A0 UpdateClearTranquilBall
# WHAT IT DOES: Draws the disc of light under one target and starts the particles.
# HOW: Two models lie on each other on the ground. They grow by the target's size in every frame and fade. In the first 20 frames streaks start, six
#      and then fewer, each with a random turn. Frame 35 throws 32 drops outwards, evenly round, half of them tilted to one side and half to the
#      other. The task ends at 40. While the battle is paused the disc is drawn but does not go on.
# Entry: nothing; the running task holds the place and in valueD how much the disc grows. Exit: the packet pointer moves on.
.section .text.UpdateClearTranquilBall, "ax", @progbits
.globl UpdateClearTranquilBall
UpdateClearTranquilBall:
    addiu $sp, $sp, -0x98
    sw $s5, 0x8C($sp)
    lui $s5, %hi(clear_tranquil_disc_turn)
    addiu $s5, $s5, %lo(clear_tranquil_disc_turn)
    addu $a0, $s5, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s6, $v0, $v1
    lh $v1, 0x18($s6)
    lh $v0, 0x2($s6)
    nop
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $s4, $sp, 0x50
    addu $a1, $s4, $zero
    mflo $v0
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $s3, %hi(battle_camera_matrix)
    addiu $s3, $s3, %lo(battle_camera_matrix)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    lh $v0, 0x4($s6)
    addiu $s0, $sp, 0x30
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s6)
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
    lui $s1, %hi(D_801C39CA)
    addiu $s1, $s1, %lo(D_801C39CA)
    addiu $s2, $s1, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(clear_tranquil_packet_pointer)
    lw $a3, %lo(clear_tranquil_packet_pointer)($a3)
    lh $v1, 0x2($s6)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(clear_tranquil_disc_model_1)
    addiu $v0, $v0, %lo(clear_tranquil_disc_model_1)
    sw $v0, -0xA($s1)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal DrawEffectModel
     sh $v0, 0x0($s1)
    addu $a0, $s5, $zero
    lui $at, %hi(clear_tranquil_packet_pointer)
    sw $v0, %lo(clear_tranquil_packet_pointer)($at)
    jal RotMatrix
     addiu $a1, $sp, 0x10
    lh $v1, 0x18($s6)
    lh $v0, 0x2($s6)
    nop
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addu $a1, $s4, $zero
    mflo $v0
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    addu $a0, $s3, $zero
    lh $v0, 0x4($s6)
    addiu $a1, $sp, 0x10
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s6)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(clear_tranquil_packet_pointer)
    lw $a3, %lo(clear_tranquil_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(clear_tranquil_disc_model_2)
    addiu $v0, $v0, %lo(clear_tranquil_disc_model_2)
    sw $v0, -0xA($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(clear_tranquil_packet_pointer)
    sw $v0, %lo(clear_tranquil_packet_pointer)($at)
    bne $v1, $zero, .L801B0870
     nop
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0738
     addu $s3, $zero, $zero
.L801B0690:
    lh $v0, 0x2($s6)
    ori $v1, $zero, 0x14
    subu $v1, $v1, $v0
    sll $v0, $s3, 16
    bgez $v1, .L801B06AC
     sra $a0, $v0, 16
    addiu $v1, $v1, 0x3
.L801B06AC:
    sra $v0, $v1, 2
    addiu $v0, $v0, 0x1
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B0738
     nop
    jal TakeClearTranquilParticle
     ori $a0, $zero, 0x1
    lhu $v1, 0x4($s6)
    addu $s1, $v0, $zero
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s6)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s6)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0700
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0700:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0720
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0720:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0xE($s1)
    j .L801B0690
     sh $zero, 0x10($s1)
.L801B0738:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B084C
     nop
    addu $s3, $zero, $zero
.L801B074C:
    addu $s2, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 6
    addiu $s4, $v0, -0x200
.L801B075C:
    jal TakeClearTranquilParticle
     ori $a0, $zero, 0x2
    addu $s1, $v0, $zero
    beq $s1, $zero, .L801B081C
     addiu $v0, $s2, 0x1
    lhu $v0, 0x4($s6)
    sll $s0, $s2, 16
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s6)
    sra $s0, $s0, 8
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s6)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x60($sp)
    jal rcos
     sh $zero, 0x62($sp)
    addiu $a0, $sp, 0x68
    addiu $a1, $sp, 0x10
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x64($sp)
    sh $zero, 0x6A($sp)
    sh $zero, 0x68($sp)
    jal RotMatrixZYX
     sh $s4, 0x6C($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x60
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x70
    addiu $v0, $s2, 0x1
.L801B081C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B075C
     addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B074C
     nop
.L801B084C:
    lhu $v0, 0x2($s6)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0870
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0870:
    lw $ra, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_meikyo 801B089C RunClearTranquil
# WHAT IT DOES: The timetable of Clear Tranquil.
# HOW: Every frame draws the particles. Frame 60 starts a disc for every target, with half the target's size up to 800, and plays the sound. Frame
#      100 hits the targets with another sound, and the task ends at 110. While the battle is paused only the drawing goes on.
# Entry: nothing; the targets are in a global. Exit: the packet pointer moves on.
.section .text.RunClearTranquil, "ax", @progbits
.globl RunClearTranquil
RunClearTranquil:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    jal DrawClearTranquilParticles
     addu $s3, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A60
     ori $v0, $zero, 0x3C
    lh $v1, 0x2($s3)
    nop
    bne $v1, $v0, .L801B09E0
     ori $v0, $zero, 0x64
    addu $s2, $zero, $zero
.L801B08F8:
    lui $v1, %hi(clear_tranquil_targets)
    lh $v1, %lo(clear_tranquil_targets)($v1)
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B09B4
     addiu $v0, $s2, 0x1
    lui $a0, %hi(UpdateClearTranquilBall)
    addiu $a0, $a0, %lo(UpdateClearTranquilBall)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x18($s1)
    slti $v0, $v0, 0x321
    bne $v0, $zero, .L801B09B4
     addiu $v0, $s2, 0x1
    ori $v0, $zero, 0x320
    sh $v0, 0x18($s1)
    addiu $v0, $s2, 0x1
.L801B09B4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B08F8
     ori $a0, $zero, 0x130
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x64
.L801B09E0:
    bne $v1, $v0, .L801B0A3C
     nop
    addu $s2, $zero, $zero
.L801B09EC:
    lui $v1, %hi(clear_tranquil_targets)
    lh $v1, %lo(clear_tranquil_targets)($v1)
    sll $v0, $s2, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0A18
     addiu $v0, $s2, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s2, 0x1
.L801B0A18:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B09EC
     ori $a0, $zero, 0x6C
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0A3C:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x6E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0A60:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_meikyo 801B0A80 StartClearTranquilTask
# WHAT IT DOES: Begins Clear Tranquil.
# HOW: Starts the task for the drawing memory, loads the textures, starts the timetable and frees all particles.
# Entry: the targets as bits. Exit: the targets in a global.
.section .text.StartClearTranquilTask, "ax", @progbits
.globl StartClearTranquilTask
StartClearTranquilTask:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ClearTranquilPacketBufferTask)
    addiu $a0, $a0, %lo(ClearTranquilPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(clear_tranquil_textures)
    addiu $a0, $a0, %lo(clear_tranquil_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(clear_tranquil_targets)
    sh $s0, %lo(clear_tranquil_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunClearTranquil)
    addiu $a0, $a0, %lo(RunClearTranquil)
    jal StartEffectTask
     nop
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B0AD8:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(clear_tranquil_particles)
    addiu $at, $at, %lo(clear_tranquil_particles)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0AD8
     sll $v1, $a0, 16
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
