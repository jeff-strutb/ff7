# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nadare 801B11C4 SortNadareIceFaces
# WHAT IT DOES: Finds the order in which the faces of the ice block fall.
# HOW: The lowest one goes first, by its first corner: each round looks for the lowest face that has no place yet. All faces start unmoved.
# Entry: nothing. Exit: the table of the order; the faces' shifts and marks are cleared. It is declared to return a number but sets none.
.section .text.SortNadareIceFaces, "ax", @progbits
.globl SortNadareIceFaces
SortNadareIceFaces:
    addiu $sp, $sp, -0x8
    addu $a2, $zero, $zero
    lui $a3, %hi(nadare_ice_face_falls)
    addiu $a3, $a3, %lo(nadare_ice_face_falls)
    lui $a1, %hi(nadare_ice_face_shifts)
    addiu $a1, $a1, %lo(nadare_ice_face_shifts)
    sll $v1, $a2, 16
.L801B11E0:
    addiu $a0, $a2, 0x1
    addu $a2, $a0, $zero
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $a3
    sll $v1, $v1, 3
    sh $zero, 0x0($v0)
    addu $v0, $v1, $a1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x24
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(nadare_ice_face_shifts)
    addiu $at, $at, %lo(nadare_ice_face_shifts)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    bne $a0, $zero, .L801B11E0
     sll $v1, $a2, 16
    addu $a2, $zero, $zero
    lui $t2, %hi(nadare_ice_face_falls)
    addiu $t2, $t2, %lo(nadare_ice_face_falls)
    lui $v0, %hi(nadare_ice_model)
    lw $v0, %lo(nadare_ice_model)($v0)
    lui $t3, %hi(nadare_ice_corners)
    addiu $t3, $t3, %lo(nadare_ice_corners)
    addu $t0, $v0, $t3
    addiu $t0, $t0, 0x4
.L801B1250:
    addiu $a3, $zero, -0x8000
    addu $a1, $zero, $zero
    sll $v0, $a1, 16
.L801B125C:
    sra $v1, $v0, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $t2
    lh $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B12B0
     addiu $v0, $a1, 0x1
    sll $v0, $v1, 4
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    nop
    addu $v0, $t3, $v0
    lh $v1, 0x2($v0)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B12AC
     addu $a0, $v1, $zero
    addu $a3, $a0, $zero
    addu $t1, $a1, $zero
.L801B12AC:
    addiu $v0, $a1, 0x1
.L801B12B0:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B125C
     sll $v0, $a1, 16
    sll $v0, $a2, 16
    addiu $a0, $a2, 0x1
    addu $a2, $a0, $zero
    sra $v0, $v0, 15
    lui $at, %hi(nadare_ice_face_order)
    addiu $at, $at, %lo(nadare_ice_face_order)
    addu $at, $at, $v0
    sh $t1, 0x0($at)
    sll $v0, $t1, 16
    sra $v0, $v0, 15
    addu $v0, $v0, $t2
    ori $v1, $zero, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x24
    bne $a0, $zero, .L801B1250
     sh $v1, 0x0($v0)
    addu $a2, $zero, $zero
    lui $v1, %hi(nadare_ice_face_falls)
    addiu $v1, $v1, %lo(nadare_ice_face_falls)
.L801B1318:
    sll $v0, $a2, 16
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B1318
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_nadare 801B1350 MeltNadareIce
# WHAT IT DOES: Lets the faces of the ice blocks fall.
# HOW: From frame 30 on two more faces go in each frame, in the order found before. Each falls by 40 a frame and gets darker by 16. Frame 30 plays
#      the sound. The task ends after 60 frames.
# Entry: nothing. Exit: the faces' shifts and marks, and their shades in the model.
.section .text.MeltNadareIce, "ax", @progbits
.globl MeltNadareIce
MeltNadareIce:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B14EC
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B139C
     ori $a0, $zero, 0x18A
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B139C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B14C8
     ori $v0, $zero, 0x24
    lui $v1, %hi(nadare_next_ice_face)
    lh $v1, %lo(nadare_next_ice_face)($v1)
    nop
    beq $v1, $v0, .L801B141C
     addu $a1, $zero, $zero
    lui $t0, %hi(nadare_ice_face_order)
    addiu $t0, $t0, %lo(nadare_ice_face_order)
    lui $a3, %hi(nadare_ice_face_falls)
    addiu $a3, $a3, %lo(nadare_ice_face_falls)
    ori $a2, $zero, 0x1
.L801B13D8:
    addiu $v1, $a1, 0x1
    addu $a1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $a0, %hi(nadare_next_ice_face)
    lh $a0, %lo(nadare_next_ice_face)($a0)
    slti $v1, $v1, 0x2
    sll $v0, $a0, 1
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    addiu $a0, $a0, 0x1
    lui $at, %hi(nadare_next_ice_face)
    sh $a0, %lo(nadare_next_ice_face)($at)
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    bne $v1, $zero, .L801B13D8
     sh $a2, 0x0($v0)
.L801B141C:
    lui $a2, %hi(nadare_ice_faces_start)
    addiu $a2, $a2, %lo(nadare_ice_faces_start)
    addu $a1, $zero, $zero
    lui $t0, %hi(nadare_ice_face_falls)
    addiu $t0, $t0, %lo(nadare_ice_face_falls)
    lui $v0, %hi(nadare_ice_model)
    lw $v0, %lo(nadare_ice_model)($v0)
    ori $a3, $zero, 0x1
    addu $a2, $v0, $a2
    sll $v0, $a1, 16
.L801B1444:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    nop
    bne $v0, $a3, .L801B14B0
     addiu $v0, $a1, 0x1
    sll $v1, $a0, 3
    lui $at, %hi(D_801ED57E)
    addiu $at, $at, %lo(D_801ED57E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(D_801ED57E)
    addiu $at, $at, %lo(D_801ED57E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 4
    addu $a0, $v0, $a2
    lh $v0, 0x6($a0)
    nop
    beq $v0, $zero, .L801B14AC
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x10
    sh $v0, 0x6($a0)
.L801B14AC:
    addiu $v0, $a1, 0x1
.L801B14B0:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B1444
     sll $v0, $a1, 16
.L801B14C8:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B14EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B14EC:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_nadare 801B1500 DrawNadareMist
# WHAT IT DOES: Draws one wisp of mist that sinks from the ice and moves it on.
# HOW: An animated sprite that faces the camera, one picture for each frame. It sinks by 80 a frame and ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawNadareMist, "ax", @progbits
.globl DrawNadareMist
DrawNadareMist:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D5314)
    addiu $v1, $v1, %lo(D_801D5314)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nadare_packet_pointer)
    lw $a3, %lo(nadare_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(nadare_packet_pointer)
    sw $v0, %lo(nadare_packet_pointer)($at)
    bne $v1, $zero, .L801B15B4
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, 0x50
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sh $v0, 0x6($s0)
    lui $v0, %hi(nadare_mist_frames)
    lw $v0, %lo(nadare_mist_frames)($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B15B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B15B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_nadare 801B15C8 DrawNadareIce
# WHAT IT DOES: Draws the block of ice round one target.
# HOW: The model is drawn by a routine of its own, as each face has a shift. In frames 30 to 47 a wisp of mist starts at a random place on a circle,
#      higher with each frame. The task ends after 60 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawNadareIce, "ax", @progbits
.globl DrawNadareIce
DrawNadareIce:
    addiu $sp, $sp, -0x78
    sw $s0, 0x60($sp)
    lui $s0, %hi(nadare_ice_turn)
    addiu $s0, $s0, %lo(nadare_ice_turn)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x20
    sw $s2, 0x68($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $s2
    lui $a1, %hi(nadare_ice_scale)
    addiu $a1, $a1, %lo(nadare_ice_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x20
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x40
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(nadare_ice_request)
    addiu $a0, $a0, %lo(nadare_ice_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nadare_packet_pointer)
    lw $a3, %lo(nadare_packet_pointer)($a3)
    lui $v0, %hi(nadare_ice_face_shifts)
    addiu $v0, $v0, %lo(nadare_ice_face_shifts)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x20
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawNadareIceFaces
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(nadare_packet_pointer)
    sw $v0, %lo(nadare_packet_pointer)($at)
    bne $v1, $zero, .L801B1800
     nop
    lhu $v1, 0x2($s1)
    nop
    addiu $v0, $v1, -0x1E
    sltiu $v0, $v0, 0x12
    beq $v0, $zero, .L801B17DC
     nop
    lui $a0, %hi(DrawNadareMist)
    addiu $a0, $a0, %lo(DrawNadareMist)
    jal StartEffectTask
     addiu $s3, $v1, -0x1E
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s2, $v0, $s2
    bgez $v0, .L801B16FC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B16FC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x4($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x4($s2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sll $v1, $s3, 16
    sra $v1, $v1, 16
    subu $v1, $zero, $v1
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a1, $a0, 4
    subu $a1, $a1, $a0
    sll $a1, $a1, 1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    sh $a1, 0x6($s2)
.L801B17DC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1800
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1800:
    lw $ra, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_nadare 801B1820 DrawNadareCloud
# WHAT IT DOES: Draws one cloud of snow before the wave and moves it on.
# HOW: An animated sprite, three times as large as life, one picture for each frame. It rises by 100 and goes 900 the avalanche's way in each
#      frame. It ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawNadareCloud, "ax", @progbits
.globl DrawNadareCloud
DrawNadareCloud:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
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
    lui $v1, %hi(D_801D5348)
    addiu $v1, $v1, %lo(D_801D5348)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nadare_packet_pointer)
    lw $a3, %lo(nadare_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(nadare_packet_pointer)
    sw $v0, %lo(nadare_packet_pointer)($at)
    bne $v1, $zero, .L801B18FC
     nop
    lhu $v0, 0x6($s0)
    lui $v1, %hi(nadare_direction)
    lh $v1, %lo(nadare_direction)($v1)
    lhu $a0, 0x8($s0)
    addiu $v0, $v0, -0x64
    sh $v0, 0x6($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lhu $v1, 0x2($s0)
    lui $v0, %hi(nadare_cloud_frames)
    lw $v0, %lo(nadare_cloud_frames)($v0)
    sh $a0, 0x8($s0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B18FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B18FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_nadare 801B19CC DrawNadareWave
# WHAT IT DOES: Draws the wave of snow and moves it on.
# HOW: The model gets wider and higher in each frame and goes forward a little slower. In the first 15 frames it starts six clouds each before it.
#      The camera shakes up and down. It gets clear in its last eight frames and ends after 50.
# Entry: nothing; the running task holds the place and the step in z. Exit: the packet pointer moves on; the wave's size and the camera's target
#        change.
.section .text.DrawNadareWave, "ax", @progbits
.globl DrawNadareWave
DrawNadareWave:
    addiu $sp, $sp, -0x80
    addiu $a0, $sp, 0x58
    lui $v0, %hi(nadare_direction)
    lh $v0, %lo(nadare_direction)($v0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $a1, $sp, 0x10
    sw $ra, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x5C($sp)
    sh $zero, 0x58($sp)
    sll $v0, $v0, 10
    subu $v0, $zero, $v0
    sll $v1, $v1, 5
    sh $v0, 0x5A($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal RotMatrixYXZ
     addu $s1, $v1, $v0
    lui $a1, %hi(nadare_wave_scale)
    addiu $a1, $a1, %lo(nadare_wave_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x2A
    bne $v0, $zero, .L801B1A94
     ori $v0, $zero, 0x32
    subu $v0, $v0, $v1
    j .L801B1A98
     sll $v0, $v0, 4
.L801B1A94:
    ori $v0, $zero, 0x80
.L801B1A98:
    lui $v1, %hi(D_801D536C)
    addiu $v1, $v1, %lo(D_801D536C)
    addiu $a0, $v1, -0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D5372)
    sh $v0, %lo(D_801D5372)($at)
    lui $v0, %hi(D_801D5372)
    lh $v0, %lo(D_801D5372)($v0)
    lui $a3, %hi(nadare_packet_pointer)
    lw $a3, %lo(nadare_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    xori $v0, $v0, 0x80
    sltu $v0, $zero, $v0
    sll $v0, $v0, 3
    jal DrawEffectModel
     sw $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(nadare_packet_pointer)
    sw $v0, %lo(nadare_packet_pointer)($at)
    bne $v1, $zero, .L801B1C34
     nop
    lui $a0, %hi(nadare_wave_scale)
    addiu $a0, $a0, %lo(nadare_wave_scale)
    lw $v0, 0x0($a0)
    lui $v1, %hi(D_801D535C)
    lw $v1, %lo(D_801D535C)($v1)
    addiu $v0, $v0, 0x12C
    addiu $v1, $v1, 0x190
    sw $v0, 0x0($a0)
    lui $at, %hi(D_801D535C)
    sw $v1, %lo(D_801D535C)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B1BA4
     nop
    addu $s2, $zero, $zero
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
.L801B1B40:
    lui $a0, %hi(DrawNadareCloud)
    addiu $a0, $a0, %lo(DrawNadareCloud)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s0, $v0, $s3
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B70
     sra $v0, $v0, 14
    addiu $v0, $v1, 0x3FFF
    sra $v0, $v0, 14
.L801B1B70:
    sll $v0, $v0, 14
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x2000
    sh $v0, 0x4($s0)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x8($s1)
    slti $v0, $v0, 0x6
    sh $zero, 0x6($s0)
    bne $v0, $zero, .L801B1B40
     sh $v1, 0x8($s0)
.L801B1BA4:
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lui $a0, %hi(nadare_direction)
    lh $a0, %lo(nadare_direction)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 4
    lhu $v1, 0x10($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $v0
    sh $v1, 0x10($s1)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, 0x40
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 9
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1C34
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1C34:
    lw $ra, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_nadare 801B1C54 RunNadare
# WHAT IT DOES: Runs the avalanche.
# HOW: Frame 0 starts the wave 0x2000 before the middle of the scene. Frame 40 puts a block of ice round each target and plays the sound. Frames 87
#      to 93 start one burst at each target, and frame 90 tells the battle of the hits. The task ends after 100 frames and the stage gets light
#      again. It stands still while the battle is paused.
# Entry: nothing; the targets are in the program's global. Exit: nothing.
.section .text.RunNadare, "ax", @progbits
.globl RunNadare
RunNadare:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x50($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1FB8
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B1CF0
     nop
    lui $a0, %hi(DrawNadareWave)
    addiu $a0, $a0, %lo(DrawNadareWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(nadare_direction)
    lh $v1, %lo(nadare_direction)($v1)
    addu $s1, $v0, $s0
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sll $v0, $v1, 13
    subu $v0, $zero, $v0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sh $v0, 0x10($s1)
.L801B1CF0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x57
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1E6C
     nop
    addu $s2, $zero, $zero
    lui $s3, 0x1B4E
    ori $s3, $s3, 0x81B5
.L801B1D14:
    lui $v1, %hi(nadare_targets)
    lh $v1, %lo(nadare_targets)($v1)
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1E54
     addiu $v0, $s2, 0x1
    lui $a0, %hi(DrawNadareSpark)
    addiu $a0, $a0, %lo(DrawNadareSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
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
    jal func_80042DA8
     nop
    mult $v0, $s3
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s3
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    addiu $v0, $s2, 0x1
.L801B1E54:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1D14
     nop
.L801B1E6C:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1F38
     ori $v0, $zero, 0x5A
    addu $s2, $zero, $zero
.L801B1E80:
    lui $v1, %hi(nadare_targets)
    lh $v1, %lo(nadare_targets)($v1)
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1EF8
     addiu $v0, $s2, 0x1
    lui $a0, %hi(DrawNadareIce)
    addiu $a0, $a0, %lo(DrawNadareIce)
    jal StartEffectTask
     nop
    lui $s1, %hi(D_8016297C)
    addiu $s1, $s1, %lo(D_8016297C)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $a2, $v0, $s1
    addiu $v0, $s2, 0x1
.L801B1EF8:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1E80
     nop
    lui $a0, %hi(MeltNadareIce)
    addiu $a0, $a0, %lo(MeltNadareIce)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x189
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x5A
.L801B1F38:
    bne $v1, $v0, .L801B1F88
     nop
    addu $s2, $zero, $zero
.L801B1F44:
    lui $v1, %hi(nadare_targets)
    lh $v1, %lo(nadare_targets)($v1)
    sll $v0, $s2, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1F70
     addiu $v0, $s2, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s2, 0x1
.L801B1F70:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1F44
     nop
.L801B1F88:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1FB8
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1FB8:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_nadare 801B1FDC StartNadareTask
# WHAT IT DOES: Starts the avalanche.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that runs it. The avalanche goes the other way when
#      the attacker stands on that side of the targets. The stage gets dark blue over 30 frames.
# Entry: the targets as bits, the attacker's number. Exit: the targets and the way in the program's globals.
.section .text.StartNadareTask, "ax", @progbits
.globl StartNadareTask
StartNadareTask:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(NadarePacketBufferTask)
    addiu $a0, $a0, %lo(NadarePacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(nadare_textures)
    addiu $a0, $a0, %lo(nadare_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunNadare)
    addiu $a0, $a0, %lo(RunNadare)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    sh $s1, 0x1C($s0)
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lh $v1, 0x8($s0)
    lh $v0, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B20B4
     nop
    lui $v0, %hi(nadare_direction)
    lh $v0, %lo(nadare_direction)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(nadare_direction)
    sh $v0, %lo(nadare_direction)($at)
.L801B20B4:
    lui $at, %hi(nadare_targets)
    sh $s2, %lo(nadare_targets)($at)
    jal SortNadareIceFaces
     nop
    ori $a0, $zero, 0x18B
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0xE00
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x1E
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
