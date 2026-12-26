# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundg2 801B002C DrawBolt3AllBolt
# WHAT IT DOES: Draws one stroke of lightning and lets dust rise round it.
# HOW: A sprite that faces the camera, 500 nearer than its place. It has its full width at once and fades in four frames. Each frame
#      starts three puffs of dust up to 800 away.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3AllBolt, "ax", @progbits
.globl DrawBolt3AllBolt
DrawBolt3AllBolt:
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($sp)
    sw $a0, 0x14($sp)
    sw $a1, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bgez $v1, .L801B0098
     addiu $a0, $s1, 0x8
    lui $at, %hi(bolt_3_all_stroke_matrix)
    sh $zero, %lo(bolt_3_all_stroke_matrix)($at)
    j .L801B00F0
     nop
.L801B0098:
    bgtz $v1, .L801B00B4
     addiu $v1, $v1, -0x1
    ori $v0, $zero, 0x2500
    lui $at, %hi(bolt_3_all_stroke_matrix)
    sh $v0, %lo(bolt_3_all_stroke_matrix)($at)
    j .L801B00F0
     addiu $a0, $s1, 0x8
.L801B00B4:
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B00CC
     sll $v0, $v1, 5
    addiu $v0, $zero, -0x1
    j .L801B0208
     sh $v0, 0x0($s1)
.L801B00CC:
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x2500
    lui $at, %hi(bolt_3_all_stroke_matrix)
    sh $v0, %lo(bolt_3_all_stroke_matrix)($at)
    sb $v1, 0x16($sp)
    sb $v1, 0x15($sp)
    sb $v1, 0x14($sp)
    addiu $a0, $s1, 0x8
.L801B00F0:
    addiu $a1, $zero, -0x1F4
    lui $s0, %hi(bolt_3_all_stroke_matrix)
    addiu $s0, $s0, %lo(bolt_3_all_stroke_matrix)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B0208
     addu $s0, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B0154:
    jal func_80042BE0
     addiu $s0, $s0, 0x1
    mult $v0, $s2
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    sh $zero, 0x22($sp)
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x320
    jal func_80042BE0
     sh $a1, 0x20($sp)
    mult $v0, $s2
    addiu $a0, $sp, 0x20
    ori $a1, $zero, 0x3000
    ori $a2, $zero, 0x3000
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 9
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 6
    lhu $a3, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a3, $a3, $v0
    addiu $a3, $a3, -0x320
    jal StartDustPuff
     sh $a3, 0x24($sp)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B0154
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0208:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_thundg2 801B0224 DrawBolt3AllStone
# WHAT IT DOES: Draws one stone with its shadow and moves it on.
# HOW: It falls, turning. When it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved. From then
#      on it fades and ends after four frames.
# Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
.section .text.DrawBolt3AllStone, "ax", @progbits
.globl DrawBolt3AllStone
DrawBolt3AllStone:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x0($s1)
    nop
    bgtz $v0, .L801B0278
     ori $v0, $zero, 0x88
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801D1DDC)
    sw $v0, %lo(D_801D1DDC)($at)
    lui $at, %hi(D_801D1DE2)
    sh $zero, %lo(D_801D1DE2)($at)
    j .L801B0294
     nop
.L801B0278:
    lui $at, %hi(D_801D1DDC)
    sw $v0, %lo(D_801D1DDC)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 10
    lui $at, %hi(D_801D1DE2)
    sh $v0, %lo(D_801D1DE2)($at)
.L801B0294:
    lbu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x40($sp)
    lbu $v0, 0x15($s1)
    addiu $a0, $sp, 0x40
    sll $v0, $v0, 4
    sh $v0, 0x42($sp)
    lbu $v0, 0x16($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x44($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x2C($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(bolt_3_all_stone_request)
    addiu $a0, $a0, %lo(bolt_3_all_stone_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D1E0C)
    addiu $v1, $v1, %lo(D_801D1E0C)
    lh $a2, 0x4($s1)
    addiu $a1, $v1, -0x14
    lui $at, %hi(D_801D1E10)
    sw $zero, %lo(D_801D1E10)($at)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    sw $a2, 0x0($v1)
    lh $v1, 0x8($s1)
    nop
    lui $at, %hi(D_801D1E14)
    sw $v1, %lo(D_801D1E14)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D1DF2)
    addiu $v1, $v1, %lo(D_801D1DF2)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0x1
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(D_801D1DE2)
    lhu $v0, %lo(D_801D1DE2)($v0)
    addiu $a1, $a1, 0x4078
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B0528
     nop
    lh $v0, 0x0($s1)
    nop
    blez $v0, .L801B043C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B043C
     nop
    addiu $v0, $zero, -0x1
    j .L801B0528
     sh $v0, 0x0($s1)
.L801B043C:
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lh $v1, 0x6($s1)
    addiu $v0, $v0, 0x1E
    sh $v0, 0xE($s1)
    blez $v1, .L801B04F8
     addu $v0, $v1, $zero
    lh $v1, 0xE($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x6($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B04A0
     nop
    addiu $v0, $v0, 0x3
.L801B04A0:
    lhu $a0, 0x0($s1)
    sra $v0, $v0, 2
    sh $v0, 0xE($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v1, $v1, 16
    sh $v0, 0xC($s1)
    lbu $v0, 0x18($s1)
    sra $v1, $v1, 17
    sh $v1, 0x10($s1)
    lbu $v1, 0x1A($s1)
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($s1)
    srl $v0, $v0, 1
    sb $v0, 0x18($s1)
    lbu $v0, 0x19($s1)
    srl $v1, $v1, 1
    sb $v1, 0x1A($s1)
    srl $v0, $v0, 1
    sb $v0, 0x19($s1)
.L801B04F8:
    lbu $v0, 0x14($s1)
    lbu $v1, 0x18($s1)
    lbu $a0, 0x19($s1)
    lbu $a1, 0x1A($s1)
    addu $v0, $v0, $v1
    sb $v0, 0x14($s1)
    lbu $v0, 0x15($s1)
    lbu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s1)
    sb $v1, 0x16($s1)
.L801B0528:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_thundg2 801B0540 DrawBolt3AllScreenSparks
# WHAT IT DOES: Draws the sparks that cover the whole screen.
# HOW: A sprite that stands still on the screen, in a layer behind all that has a depth, at eight times the distance of the screen from the eye. Two
#      animations of two pictures follow each other; every four frames the picture is mirrored. The sparks come in four frames, stay for 15 and go in
#      four.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawBolt3AllScreenSparks, "ax", @progbits
.globl DrawBolt3AllScreenSparks
DrawBolt3AllScreenSparks:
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
    lhu $v0, 0x2($s1)
    nop
    andi $v1, $v0, 0x7
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B0588
     ori $v0, $zero, 0x1800
    addiu $v1, $v1, -0x4
    addiu $v0, $zero, -0x1800
.L801B0588:
    lui $at, %hi(bolt_3_all_screen_sparks_matrix)
    sh $v0, %lo(bolt_3_all_screen_sparks_matrix)($at)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B05AC
     nop
    lui $v0, %hi(bolt_3_all_screen_sparks_animation_1)
    addiu $v0, $v0, %lo(bolt_3_all_screen_sparks_animation_1)
    j .L801B05B4
     nop
.L801B05AC:
    lui $v0, %hi(bolt_3_all_screen_sparks_animation_2)
    addiu $v0, $v0, %lo(bolt_3_all_screen_sparks_animation_2)
.L801B05B4:
    lui $at, %hi(bolt_3_all_screen_sparks_request)
    sw $v0, %lo(bolt_3_all_screen_sparks_request)($at)
    andi $v0, $v1, 0x1
    lui $at, %hi(D_801D1E20)
    sh $v0, %lo(D_801D1E20)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B0614
     sll $v0, $v1, 5
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B0614
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B0634
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B060C
     nop
    addiu $v0, $v0, 0x3
.L801B060C:
    sra $v0, $v0, 2
    addiu $v0, $v0, -0x80
.L801B0614:
    lui $at, %hi(D_801D1E1E)
    sb $v0, %lo(D_801D1E1E)($at)
    lui $at, %hi(D_801D1E1D)
    sb $v0, %lo(D_801D1E1D)($at)
    lui $at, %hi(D_801D1E1C)
    sb $v0, %lo(D_801D1E1C)($at)
    j .L801B0640
     nop
.L801B0634:
    addiu $v0, $zero, -0x1
    j .L801B06B8
     sh $v0, 0x0($s1)
.L801B0640:
    jal ReadGeomScreen
     nop
    lui $v1, %hi(D_801D1E40)
    addiu $v1, $v1, %lo(D_801D1E40)
    addiu $s0, $v1, -0x1C
    addu $a0, $s0, $zero
    sll $v0, $v0, 3
    jal SetRotMatrix
     sw $v0, 0x0($v1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(bolt_3_all_screen_sparks_request)
    addiu $a0, $a0, %lo(bolt_3_all_screen_sparks_request)
    ori $a2, $zero, 0x3
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B06B8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B06B8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thundg2 801B06D0 DrawBolt3AllSpark
# WHAT IT DOES: Draws one spark until its animation ends.
# HOW: Its frame counts in steps of 1/256; a whole picture is added in each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3AllSpark, "ax", @progbits
.globl DrawBolt3AllSpark
DrawBolt3AllSpark:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801D1E4C)
    addiu $s0, $s0, %lo(D_801D1E4C)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B0784
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(D_801D1738)
    lw $v1, %lo(D_801D1738)($v1)
    addiu $v0, $v0, 0x100
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0784
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0784:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thundg2 801B079C DrawBolt3AllRing
# WHAT IT DOES: Draws the ring of light on the ground under one stroke.
# HOW: A model that lies flat and grows from nothing to almost 4.5 times its size. It stays for eight frames and fades in eight more.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3AllRing, "ax", @progbits
.globl DrawBolt3AllRing
DrawBolt3AllRing:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B07E4
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D1E5A)
    sh $v0, %lo(D_801D1E5A)($at)
    j .L801B0828
     nop
.L801B07E4:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B081C
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B0804
     nop
    addiu $v0, $v0, 0x7
.L801B0804:
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801D1E5A)
    sh $v0, %lo(D_801D1E5A)($at)
    j .L801B0828
     nop
.L801B081C:
    addiu $v0, $zero, -0x1
    j .L801B08F4
     sh $v0, 0x0($s0)
.L801B0828:
    lh $v1, 0x2($s0)
    lui $a1, %hi(bolt_3_all_ring_matrix)
    addiu $a1, $a1, %lo(bolt_3_all_ring_matrix)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    addu $v1, $v0, $zero
    subu $v0, $zero, $v0
    lui $at, %hi(D_801D1E6E)
    sh $v1, %lo(D_801D1E6E)($at)
    sh $v1, 0x0($a1)
    lui $at, %hi(D_801D1E6A)
    sh $v0, %lo(D_801D1E6A)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D1E74)
    sw $v0, %lo(D_801D1E74)($at)
    lh $v0, 0xA($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D1E78)
    sw $v0, %lo(D_801D1E78)($at)
    lh $v0, 0xC($s0)
    nop
    lui $at, %hi(D_801D1E7C)
    sw $v0, %lo(D_801D1E7C)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(bolt_3_all_ring_request)
    addiu $a0, $a0, %lo(bolt_3_all_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_all_packet_pointer)
    lw $a3, %lo(bolt_3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_all_packet_pointer)
    sw $v0, %lo(bolt_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B08F4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B08F4:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_thundg2 801B0908 RunBolt3All
# WHAT IT DOES: Runs Bolt 3 on all targets frame by frame.
# HOW: Frame 0 makes the stage dark. Every fourth frame from 6 to 22 starts a stroke somewhere round the middle of the targets, with three stones and
#      a ring at its foot. Frames 24 to 27 start a spark at each target, up to 1200 from its middle, frame 36 the sparks over the whole screen. Frame
#      40 tells the battle of the hits. Frame 68 gives the stage its light back and ends the task.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.RunBolt3All, "ax", @progbits
.globl RunBolt3All
RunBolt3All:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E88
     addu $s5, $v0, $s0
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B0980
     ori $a0, $zero, 0x800
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
.L801B0980:
    lhu $v1, 0x2($s5)
    nop
    addiu $v0, $v1, -0x6
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B0C80
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, -0x6
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B0C80
     nop
    lui $a0, %hi(DrawBolt3AllBolt)
    addiu $a0, $a0, %lo(DrawBolt3AllBolt)
    jal StartEffectTask
     addu $s3, $zero, $zero
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s0
    lui $s0, 0x576
    ori $s0, $s0, 0x19F1
    mult $v0, $s0
    lui $a1, %hi(bolt_3_all_middle)
    lhu $a1, %lo(bolt_3_all_middle)($a1)
    sra $v1, $v0, 31
    sh $zero, 0xA($s1)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xBB8
    jal func_80042BE0
     sh $a1, 0x8($s1)
    mult $v0, $s0
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
    lui $s2, 0x6666
    ori $s2, $s2, 0x6667
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(D_801D1E88)
    lhu $v1, %lo(D_801D1E88)($v1)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x5DC
    sh $v1, 0xC($s1)
.L801B0A80:
    lui $a0, %hi(DrawBolt3AllStone)
    addiu $a0, $a0, %lo(DrawBolt3AllStone)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $s6, %hi(effect_tasks)
    addiu $s6, $s6, %lo(effect_tasks)
    addu $s0, $s0, $s6
    lwl $v0, 0xB($s1)
    lwr $v0, 0x8($s1)
    lwl $v1, 0xF($s1)
    lwr $v1, 0xC($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    mult $v0, $s4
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
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0xC($s0)
    mult $v0, $s4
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
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s0)
    mult $v0, $s4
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
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0x10($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x5
    jal func_80042BE0
     sb $v0, 0x18($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA
    jal func_80042BE0
     sb $v0, 0x19($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x14
    jal func_80042BE0
     sb $v0, 0x1A($s0)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x0($s0)
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x1C($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B0A80
     nop
    lui $a0, %hi(DrawBolt3AllRing)
    addiu $a0, $a0, %lo(DrawBolt3AllRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s6
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    lwl $a0, 0xF($s1)
    lwr $a0, 0xC($s1)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
.L801B0C80:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0CC8
     nop
    addu $s3, $zero, $zero
.L801B0C94:
    lui $v0, %hi(bolt_3_all_targets)
    lw $v0, %lo(bolt_3_all_targets)($v0)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0CB8
     nop
    jal ShowTargetHit
     addu $a0, $s3, $zero
.L801B0CB8:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B0C94
     nop
.L801B0CC8:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0E2C
     nop
    addu $s3, $zero, $zero
    lui $s4, 0x1B4E
    ori $s4, $s4, 0x81B5
.L801B0CEC:
    addu $s0, $zero, $zero
    addu $s2, $zero, $zero
.L801B0CF4:
    lui $v0, %hi(bolt_3_all_targets)
    lw $v0, %lo(bolt_3_all_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0E10
     nop
    lui $a0, %hi(DrawBolt3AllSpark)
    addiu $a0, $a0, %lo(DrawBolt3AllSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x8
    jal func_80042BE0
     nop
    mult $v0, $s4
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x4B0
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    mult $v0, $s4
    lhu $a1, 0xA($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x4B0
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0xA($s1)
    mult $v0, $s4
    lhu $a1, 0xC($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x4B0
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0xC($s1)
.L801B0E10:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0CF4
     addiu $s2, $s2, 0xB9C
    addiu $s3, $s3, 0x1
    blez $s3, .L801B0CEC
     nop
.L801B0E2C:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L801B0E4C
     nop
    lui $a0, %hi(DrawBolt3AllScreenSparks)
    addiu $a0, $a0, %lo(DrawBolt3AllScreenSparks)
    jal StartEffectTask
     nop
.L801B0E4C:
    lh $s0, 0x2($s5)
    ori $v0, $zero, 0x44
    bne $s0, $v0, .L801B0E78
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lh $v0, 0x2($s5)
    nop
    bne $v0, $s0, .L801B0E78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0E78:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B0E88:
    lw $ra, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_thundg2 801B0F1C StartBolt3AllTasks
# WHAT IT DOES: Starts the spell Bolt 3 on all targets.
# HOW: Loads the textures, but not while the effect of an action waits to be started. Starts the task that changes the packet buffers, keeps the
#      targets and their middle, starts the one that runs the show, and plays the sound in the middle.
# Entry: the targets as bits, the number of the action. Exit: the tasks run.
.section .text.StartBolt3AllTasks, "ax", @progbits
.globl StartBolt3AllTasks
StartBolt3AllTasks:
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    bne $v0, $zero, .L801B0F58
     sw $ra, 0x18($sp)
    lui $a0, %hi(bolt_3_all_textures)
    addiu $a0, $a0, %lo(bolt_3_all_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B0F58:
    lui $a0, %hi(Bolt3AllPacketBufferTask)
    addiu $a0, $a0, %lo(Bolt3AllPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $a1, %hi(bolt_3_all_middle)
    addiu $a1, $a1, %lo(bolt_3_all_middle)
    lui $at, %hi(bolt_3_all_targets)
    sw $a0, %lo(bolt_3_all_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunBolt3All)
    addiu $a0, $a0, %lo(RunBolt3All)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x56
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a3, %hi(singleTargetActor)
    lbu $a3, %lo(singleTargetActor)($a3)
    addu $v0, $v0, $v1
    sh $s1, 0x6($v0)
    jal PlayEffectSound
     sh $a3, 0x4($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
