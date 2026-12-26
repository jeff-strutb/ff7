# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_napalm 801B04C8 DrawNapalmSmokePuff
# WHAT IT DOES: Draws one puff of light smoke and moves it on.
# HOW: An animated sprite that faces the camera, one of two kinds with a size of its own. Only the first kind moves. It ends with its last picture.
# Entry: nothing; the running task holds place and step, and the kind in stepD. Exit: the packet pointer moves on.
.section .text.DrawNapalmSmokePuff, "ax", @progbits
.globl DrawNapalmSmokePuff
DrawNapalmSmokePuff:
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
    lh $v0, 0x1A($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(napalm_smoke_sizes)
    addiu $at, $at, %lo(napalm_smoke_sizes)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D87F8)
    addiu $v1, $v1, %lo(D_801D87F8)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(napalm_smoke_animations)
    addiu $at, $at, %lo(napalm_smoke_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(napalm_smoke_animations)
    addiu $s1, $s1, %lo(napalm_smoke_animations)
    bne $v0, $zero, .L801B05F4
     nop
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B05C0
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B05C0:
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05F4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_napalm 801B060C DrawNapalmBlackSmoke
# WHAT IT DOES: Draws one cloud of the black smoke round the dome of fire.
# HOW: An animated sprite that faces the camera and gets darker in every frame. It ends with its last picture.
# Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawNapalmBlackSmoke, "ax", @progbits
.globl DrawNapalmBlackSmoke
DrawNapalmBlackSmoke:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D8810)
    addiu $v1, $v1, %lo(D_801D8810)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x40
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D880E)
    sb $v0, %lo(D_801D880E)($at)
    lui $at, %hi(D_801D880D)
    sb $v0, %lo(D_801D880D)($at)
    lui $at, %hi(D_801D880C)
    sb $v0, %lo(D_801D880C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B06DC
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(napalm_black_smoke_picture_count)
    lw $v1, %lo(napalm_black_smoke_picture_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B06DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_napalm 801B06F0 RunNapalmSideSmoke
# WHAT IT DOES: Lets a trail of smoke puffs go out to one side of the launcher.
# HOW: Moves an unseen point that falls faster and faster and leaves a puff of the second kind there in each of 10 frames.
# Entry: nothing; the running task holds place and step. Exit: a task more.
.section .text.RunNapalmSideSmoke, "ax", @progbits
.globl RunNapalmSideSmoke
RunNapalmSideSmoke:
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
    bne $v1, $zero, .L801B07BC
     addu $s0, $v0, $s1
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0xA
    lui $a0, %hi(DrawNapalmSmokePuff)
    addiu $a0, $a0, %lo(DrawNapalmSmokePuff)
    sh $v0, 0x8($s0)
    jal StartEffectTask
     sh $v1, 0xE($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $a0, 0x8($s0)
    ori $v1, $zero, 0x1
    sh $v1, 0x1A($v0)
    sh $a0, 0x8($v0)
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07BC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_napalm 801B07D4 DrawNapalmMissile
# WHAT IT DOES: Draws the missile with its flame and its trail, and moves it on.
# HOW: The model is tilted and turned the way it flies. The flame at its place changes between three pictures. The trail is 12 sprites in a row
#      behind the missile; the space between them is 80 in one frame and 160 in the next. It ends after 10 frames.
# Entry: nothing; the running task holds place, step and its turn in valueC. Exit: the packet pointer moves on.
.section .text.DrawNapalmMissile, "ax", @progbits
.globl DrawNapalmMissile
DrawNapalmMissile:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(napalm_missile_turn)
    addiu $a0, $a0, %lo(napalm_missile_turn)
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sh $v0, 0x0($a0)
    lui $at, %hi(D_801D8836)
    sh $v0, %lo(D_801D8836)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $at, %hi(D_801D8838)
    sh $zero, %lo(D_801D8838)($at)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $a0, 0x14($s1)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $a1, %hi(napalm_missile_scale)
    addiu $a1, $a1, %lo(napalm_missile_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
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
    lui $a0, %hi(napalm_missile_request)
    addiu $a0, $a0, %lo(napalm_missile_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, 0x5555
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $t0, $v0, 16
    mult $t0, $v1
    lui $t1, %hi(D_801D8844)
    addiu $t1, $t1, %lo(D_801D8844)
    addiu $a0, $t1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $t0, $t0, $v0
    jal DrawEffectSpriteFrame
     sh $t0, 0x0($t1)
    lhu $v1, 0x4($s1)
    nop
    sh $v1, 0x50($sp)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x52($sp)
    lhu $v1, 0x8($s1)
    nop
    sh $v1, 0x54($sp)
    lh $a0, 0x14($s1)
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    jal rsin
     addu $s0, $zero, $zero
    lhu $v1, 0x2($s1)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x58($sp)
    lh $a0, 0x14($s1)
    jal rcos
     nop
    lhu $v1, 0x2($s1)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    lui $s2, %hi(D_801D8850)
    addiu $s2, $s2, %lo(D_801D8850)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x5C($sp)
.L801B0A10:
    addiu $a0, $sp, 0x50
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    sll $v0, $s0, 16
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 17
    sh $v0, 0x0($s2)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $v1, $s0, 0x1
    addu $s0, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0xC
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    lhu $v0, 0x50($sp)
    lhu $a1, 0x58($sp)
    lhu $a0, 0x54($sp)
    lhu $a2, 0x5C($sp)
    addu $v0, $v0, $a1
    addu $a0, $a0, $a2
    sh $v0, 0x50($sp)
    bne $v1, $zero, .L801B0A10
     sh $a0, 0x54($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AF4
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B0AF4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AF4:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_napalm 801B0B10 DrawNapalmFragment
# WHAT IT DOES: Draws one glowing fragment thrown up at the target and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
# Entry: nothing; the running task holds place, step, the turn in stepC and the picture in stepD. Exit: the battle's packet pointer moves on.
.section .text.DrawNapalmFragment, "ax", @progbits
.globl DrawNapalmFragment
DrawNapalmFragment:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0B44:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0B44
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B0B94
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B0B94:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x16($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x2000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x1A($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D885C)
    sh $v0, %lo(D_801D885C)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C2C
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0C2C:
    lui $at, %hi(D_801D885B)
    sb $v0, %lo(D_801D885B)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D8858)
    addiu $v1, $v1, %lo(D_801D8858)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D885A)
    sb $v0, %lo(D_801D885A)($at)
    lui $at, %hi(D_801D8859)
    sb $v0, %lo(D_801D8859)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0D10
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0CD4
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0CD4:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x16($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x16($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D10:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_napalm 801B0E74 DrawNapalmExplosion
# WHAT IT DOES: Draws the dome of fire at the target and changes its shape.
# HOW: Three models lie in each other, turn and grow; the last has its own shade and shows more as the light goes down. Each corner of the first
#      one goes on a straight line from its place in one model to its place in another. For 22 frames 4 clouds of black smoke start on a growing
#      circle. The point the camera looks at shakes up and down. The light goes down after frame 22; the dome ends after 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
.section .text.DrawNapalmExplosion, "ax", @progbits
.globl DrawNapalmExplosion
DrawNapalmExplosion:
    addiu $sp, $sp, -0xB0
    addiu $a0, $sp, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xAC($sp)
    sw $s4, 0xA8($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    sw $s0, 0x98($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s3)
    addiu $a1, $sp, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x1000
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s3)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s3)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s3)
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
    lui $s0, %hi(D_801D8880)
    addiu $s0, $s0, %lo(D_801D8880)
    addiu $s1, $s0, -0x4
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    ori $s2, $zero, 0x28
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(napalm_dome_light)
    lhu $v0, %lo(napalm_dome_light)($v0)
    lui $s4, %hi(napalm_dome_model)
    addiu $s4, $s4, %lo(napalm_dome_model)
    sw $s2, 0x0($s0)
    sw $s4, -0x4($s0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D8886)
    sh $v0, %lo(D_801D8886)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(napalm_dome_inner_model)
    addiu $v0, $v0, %lo(napalm_dome_inner_model)
    lui $at, %hi(napalm_packet_pointer)
    sw $a3, %lo(napalm_packet_pointer)($at)
    sw $s2, 0x0($s0)
    sw $v0, -0x4($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(napalm_dome_light)
    lh $v1, %lo(napalm_dome_light)($v1)
    ori $v0, $zero, 0xA8
    sw $v0, 0x0($s0)
    lui $v0, %hi(napalm_dome_shade_model)
    addiu $v0, $v0, %lo(napalm_dome_shade_model)
    sw $v0, -0x4($s0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(napalm_packet_pointer)
    sw $a3, %lo(napalm_packet_pointer)($at)
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D8886)
    sh $v0, %lo(D_801D8886)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L801B12B4
     nop
    lh $a0, 0x0($s4)
    lui $t4, %hi(napalm_dome_first_corners)
    addiu $t4, $t4, %lo(napalm_dome_first_corners)
    lui $t3, %hi(napalm_dome_last_corners)
    addiu $t3, $t3, %lo(napalm_dome_last_corners)
    bgez $a0, .L801B1064
     addiu $t2, $s4, 0x4
    addiu $a0, $a0, 0x7
.L801B1064:
    sra $a0, $a0, 3
    slt $v0, $v0, $a0
    beq $v0, $zero, .L801B1154
     addu $s2, $zero, $zero
    lui $t0, 0x8888
    ori $t0, $t0, 0x8889
    addu $t1, $a0, $zero
.L801B1080:
    sll $a2, $s2, 16
    sra $a2, $a2, 13
    addu $a3, $t4, $a2
    addu $a1, $t3, $a2
    lh $v0, 0x0($a1)
    lh $a0, 0x0($a3)
    lh $v1, 0x2($s3)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v1
    mult $v1, $t0
    addu $a2, $t2, $a2
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x0($a2)
    lh $v0, 0x2($a1)
    lh $a0, 0x2($a3)
    lh $v1, 0x2($s3)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v1
    mult $v1, $t0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($a2)
    lh $v0, 0x4($a1)
    lh $a1, 0x4($a3)
    lh $v1, 0x2($s3)
    subu $v0, $v0, $a1
    mult $v0, $v1
    mflo $a0
    mult $a0, $t0
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v1, $v1, $t1
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B1080
     sh $a1, 0x4($a2)
.L801B1154:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x16
    beq $v0, $zero, .L801B1224
     sll $v0, $v1, 2
    addu $s2, $zero, $zero
    addu $v0, $v0, $v1
    sll $v0, $v0, 20
    sra $s4, $v0, 16
.L801B1178:
    jal func_80042BE0
     nop
    bgez $v0, .L801B118C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B118C:
    lui $a0, %hi(DrawNapalmBlackSmoke)
    addiu $a0, $a0, %lo(DrawNapalmBlackSmoke)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartDrawTask
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal rcos
     addu $s1, $s1, $v0
    mult $v0, $s4
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s1)
    mult $v0, $s4
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    lhu $a0, 0x8($s3)
    addiu $v0, $zero, -0x96
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x2
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0x1A($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    bne $v1, $zero, .L801B1178
     sh $a0, 0x8($s1)
.L801B1224:
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s3)
    addiu $a0, $a0, -0x8
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B1290
     ori $v1, $zero, 0x1E
    lui $v0, %hi(napalm_dome_light)
    lhu $v0, %lo(napalm_dome_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(napalm_dome_light)
    sh $v0, %lo(napalm_dome_light)($at)
.L801B1290:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B12B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B12B4:
    lw $ra, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop

# @routine m_napalm 801B12D8 RunNapalmEffect
# WHAT IT DOES: Runs Napalm on one target frame by frame.
# HOW: Smoke goes out from the launcher in all directions for 10 frames, 4 puffs a frame, and in frame 5 a trail to each side. The missile leaves
#      in frame 10. Frame 20 opens the dome with a ring and throws up 20 fragments with a sound. Frame 40 tells the battle of the hit. The task
#      ends at 55.
# Entry: nothing; the running task has the launcher's place, and the target's middle where others have their step. Exit: nothing.
.section .text.RunNapalmEffect, "ax", @progbits
.globl RunNapalmEffect
RunNapalmEffect:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1788
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B1414
     nop
    addu $s3, $zero, $zero
.L801B1330:
    lui $a0, %hi(DrawNapalmSmokePuff)
    addiu $a0, $a0, %lo(DrawNapalmSmokePuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    bgez $v0, .L801B137C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B137C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal func_80042BE0
     sh $v1, 0x10($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x4
    sh $zero, 0x1A($s1)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B1330
     sh $v0, 0xE($s1)
.L801B1414:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B1550
     ori $v0, $zero, 0xA
    addu $s3, $zero, $zero
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sll $v0, $v0, 16
    sra $s4, $v0, 16
.L801B144C:
    lui $a0, %hi(RunNapalmSideSmoke)
    addiu $a0, $a0, %lo(RunNapalmSideSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s0, $v1, 4
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    addiu $s0, $s0, -0x12C
    addu $s0, $s4, $s0
    lhu $v0, 0x8($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal rcos
     sh $v0, 0xC($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal func_80042BE0
     sh $v0, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    bne $a1, $zero, .L801B144C
     sh $v0, 0xE($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
.L801B1550:
    bne $v1, $v0, .L801B1630
     nop
    lui $a0, %hi(DrawNapalmMissile)
    addiu $a0, $a0, %lo(DrawNapalmMissile)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, 0x6666
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s1)
.L801B1630:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1654
     ori $v0, $zero, 0x14
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
.L801B1654:
    bne $v1, $v0, .L801B1764
     nop
    lui $a0, %hi(DrawNapalmExplosion)
    addiu $a0, $a0, %lo(DrawNapalmExplosion)
    jal StartEffectTask
     addu $s3, $zero, $zero
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $zero, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    lui $a0, %hi(DrawNapalmRing)
    addiu $a0, $a0, %lo(DrawNapalmRing)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v1, 0xC($s2)
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
.L801B16C0:
    lui $a0, %hi(DrawNapalmFragment)
    addiu $a0, $a0, %lo(DrawNapalmFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a0, $zero, -0xFA
    lhu $v0, 0xC($s2)
    ori $a1, $zero, 0x64
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($s2)
    addiu $a2, $s1, 0xC
    sh $zero, 0x6($s1)
    jal RandomPointOnSphere
     sh $v0, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B16C0
     sh $v0, 0x1A($s1)
    ori $a0, $zero, 0x176
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1764:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x37
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1788
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1788:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_napalm 801B17AC StartNapalmOnTarget
# WHAT IT DOES: Starts Napalm on one target.
# HOW: Keeps the place of the attacker's launcher and the target's middle. The attacker gives a sound.
# Entry: target, attacker. Exit: one task more.
.section .text.StartNapalmOnTarget, "ax", @progbits
.globl StartNapalmOnTarget
StartNapalmOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunNapalmEffect)
    addiu $a0, $a0, %lo(RunNapalmEffect)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0x82
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x40
    jal PlayBattleSoundAtActor
     sh $s2, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
