# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cho_kyu 801B04C8 RunUltimaBeamScreenFlash
# WHAT IT DOES: Lets the whole screen glow blue while the beam fires.
# HOW: The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from frame 35 on and ends at 50.
# Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
.section .text.RunUltimaBeamScreenFlash, "ax", @progbits
.globl RunUltimaBeamScreenFlash
RunUltimaBeamScreenFlash:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(ultima_beam_screen_glow)
    lh $a2, %lo(ultima_beam_screen_glow)($a2)
    addu $a1, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0594
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0544
     nop
    lui $v0, %hi(ultima_beam_screen_glow)
    lhu $v0, %lo(ultima_beam_screen_glow)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(ultima_beam_screen_glow)
    sh $v0, %lo(ultima_beam_screen_glow)($at)
.L801B0544:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B0570
     ori $v1, $zero, 0x32
    lui $v0, %hi(ultima_beam_screen_glow)
    lhu $v0, %lo(ultima_beam_screen_glow)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(ultima_beam_screen_glow)
    sh $v0, %lo(ultima_beam_screen_glow)($at)
.L801B0570:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0594
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0594:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cho_kyu 801B05A8 DrawUltimaBeamBurst
# WHAT IT DOES: Draws a burst that stays in its place.
# HOW: Runs as a draw task and ends after the last picture of the sprite. Nothing in this program starts it.
# Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawUltimaBeamBurst, "ax", @progbits
.globl DrawUltimaBeamBurst
DrawUltimaBeamBurst:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2800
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
    lui $v1, %hi(D_801D732C)
    addiu $v1, $v1, %lo(D_801D732C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0650
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801D6F2C)
    lw $v1, %lo(D_801D6F2C)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0650
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0650:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cho_kyu 801B0664 DrawUltimaBeamMuzzleGlow
# WHAT IT DOES: Draws the flash that opens at the muzzle.
# HOW: A model that faces the camera. It grows by 800 a frame and fades, and ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawUltimaBeamMuzzleGlow, "ax", @progbits
.globl DrawUltimaBeamMuzzleGlow
DrawUltimaBeamMuzzleGlow:
    addiu $sp, $sp, -0x68
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0694:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B0694
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(ultima_beam_flash_turn)
    addiu $a0, $a0, %lo(ultima_beam_flash_turn)
    addiu $s0, $sp, 0x30
    lh $v1, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x1000
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D733A)
    addiu $v1, $v1, %lo(D_801D733A)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B07C4
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07C4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_cho_kyu 801B07DC DrawUltimaBeamFragment
# WHAT IT DOES: Draws one glowing piece that the ball throws up from the ground and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the battle's packet pointer
#        moves on.
.section .text.DrawUltimaBeamFragment, "ax", @progbits
.globl DrawUltimaBeamFragment
DrawUltimaBeamFragment:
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
.L801B0810:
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
    bne $v1, $zero, .L801B0810
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0860
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B0860:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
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
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D7350)
    sh $v0, %lo(D_801D7350)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08F8
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B08F8:
    lui $at, %hi(D_801D734F)
    sb $v0, %lo(D_801D734F)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D734C)
    addiu $v1, $v1, %lo(D_801D734C)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D734E)
    sb $v0, %lo(D_801D734E)($at)
    lui $at, %hi(D_801D734D)
    sb $v0, %lo(D_801D734D)($at)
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
    bne $v1, $zero, .L801B09DC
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
    blez $a0, .L801B09A0
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B09A0:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09DC:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_cho_kyu 801B09F8 DrawUltimaBeamRock
# WHAT IT DOES: Draws one rock that the ball tears out of the ground.
# HOW: One of four models. It rises by 200 a frame and turns, and ends at 20.
# Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
.section .text.DrawUltimaBeamRock, "ax", @progbits
.globl DrawUltimaBeamRock
DrawUltimaBeamRock:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrix
     sh $v0, 0x54($sp)
    lui $a1, %hi(ultima_beam_rock_scale)
    addiu $a1, $a1, %lo(ultima_beam_rock_scale)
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
    lui $t0, %hi(D_801D736E)
    addiu $t0, $t0, %lo(D_801D736E)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ultima_beam_rock_models)
    addiu $at, $at, %lo(ultima_beam_rock_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0B40
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0xC8
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B40
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B40:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_cho_kyu 801B0CB4 DrawUltimaBeamTrailRing
# WHAT IT DOES: Draws a ring that the ball leaves behind.
# HOW: Shows from frame 3 on, turned the way the beam points. Shrinks by 400 a frame and fades. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawUltimaBeamTrailRing, "ax", @progbits
.globl DrawUltimaBeamTrailRing
DrawUltimaBeamTrailRing:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0DE8
     nop
    lui $a0, %hi(ultima_beam_ring_turn)
    addiu $a0, $a0, %lo(ultima_beam_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $a0, %hi(ultima_beam_aim_matrix)
    addiu $a0, $a0, %lo(ultima_beam_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x4000
    subu $v1, $v1, $v0
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    jal ScaleMatrix
     sw $v1, 0x50($sp)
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
    addu $a2, $zero, $zero
    lh $v1, 0x2($s1)
    lui $s0, %hi(D_801D73AE)
    addiu $s0, $s0, %lo(D_801D73AE)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal SetFarColor
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
.L801B0DE8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E20
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E20:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cho_kyu 801B0E38 DrawUltimaBeamExplosion
# WHAT IT DOES: Moves and draws an explosion of the beam at a target.
# HOW: Runs as a draw task and ends after the last picture of the sprite.
# Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawUltimaBeamExplosion, "ax", @progbits
.globl DrawUltimaBeamExplosion
DrawUltimaBeamExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x6000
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
    lui $v1, %hi(D_801D73BC)
    addiu $v1, $v1, %lo(D_801D73BC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0F10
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
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D7164)
    lw $v1, %lo(D_801D7164)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0F10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0F10:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cho_kyu 801B0F24 DrawUltimaBeamMuzzleLight
# WHAT IT DOES: Draws the light at the muzzle where the power gathers.
# HOW: A sprite that flickers between two pictures and two models that turn against each other. All swell and sink with half a sine wave. Ends
#      at 40.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawUltimaBeamMuzzleLight, "ax", @progbits
.globl DrawUltimaBeamMuzzleLight
DrawUltimaBeamMuzzleLight:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s7, $v0, $v1
    lh $v0, 0x2($s7)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    addiu $a0, $s7, 0x4
    sll $s0, $v0, 11
    sra $s0, $s0, 16
    sll $s0, $s0, 7
    addiu $s0, $s0, 0x1000
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D73C8)
    addiu $t0, $t0, %lo(D_801D73C8)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s7)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $s2, %hi(D_801D73E0)
    addiu $s2, $s2, %lo(D_801D73E0)
    addiu $s6, $s2, -0x4
    addu $a0, $s6, $zero
    lui $s3, %hi(ultima_beam_muzzle_scale)
    addiu $s3, $s3, %lo(ultima_beam_muzzle_scale)
    lui $at, %hi(D_801D7460)
    sw $s0, %lo(D_801D7460)($at)
    lui $at, %hi(D_801D745C)
    sw $s0, %lo(D_801D745C)($at)
    sw $s0, 0x0($s3)
    lh $v1, 0x2($s7)
    addiu $a1, $sp, 0x10
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    sll $v1, $v1, 8
    jal RotMatrixYXZ
     sh $v1, 0x0($s2)
    lui $s4, %hi(ultima_beam_aim_matrix)
    addiu $s4, $s4, %lo(ultima_beam_aim_matrix)
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addu $a1, $s3, $zero
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    lh $v0, 0x4($s7)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s7)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s7)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(ultima_beam_muzzle_model_request)
    addiu $s1, $s1, %lo(ultima_beam_muzzle_model_request)
    lui $v0, %hi(ultima_beam_muzzle_model_1)
    addiu $v0, $v0, %lo(ultima_beam_muzzle_model_1)
    jal SetFarColor
     sw $v0, 0x0($s1)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s6, $zero
    lh $v1, 0x2($s7)
    addiu $a1, $sp, 0x10
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    subu $v1, $zero, $v1
    sll $v1, $v1, 8
    jal RotMatrixYXZ
     sh $v1, 0x0($s2)
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addu $a1, $s3, $zero
    lh $v0, 0x4($s7)
    addu $a0, $s5, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s7)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s7)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ultima_beam_muzzle_model_2)
    addiu $v0, $v0, %lo(ultima_beam_muzzle_model_2)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B11C4
     ori $v1, $zero, 0x28
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B11C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B11C4:
    lw $ra, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_cho_kyu 801B11F4 DrawUltimaBeamWave
# WHAT IT DOES: Draws the wave that shoots out of the muzzle when the beam fires.
# HOW: Two models, turned the way the beam points. They get longer by 900 a frame and thinner by 300. They fade from frame 13 on and end at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawUltimaBeamWave, "ax", @progbits
.globl DrawUltimaBeamWave
DrawUltimaBeamWave:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(ultima_beam_wave_turn)
    addiu $a0, $a0, %lo(ultima_beam_wave_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a0, %hi(ultima_beam_aim_matrix)
    addiu $a0, $a0, %lo(ultima_beam_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    addiu $a0, $sp, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x4000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v1, 0x2($s2)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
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
    lui $s0, %hi(D_801D73F2)
    addiu $s0, $s0, %lo(D_801D73F2)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(ultima_beam_wave_model_1)
    addiu $v0, $v0, %lo(ultima_beam_wave_model_1)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(ultima_beam_wave_brightness)
    lh $v1, %lo(ultima_beam_wave_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ultima_beam_wave_model_2)
    addiu $v0, $v0, %lo(ultima_beam_wave_model_2)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $a3, %lo(ultima_beam_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B13CC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B13A8
     ori $v1, $zero, 0x14
    lui $v0, %hi(ultima_beam_wave_brightness)
    lhu $v0, %lo(ultima_beam_wave_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(ultima_beam_wave_brightness)
    sh $v0, %lo(ultima_beam_wave_brightness)($at)
.L801B13A8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B13CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B13CC:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cho_kyu 801B13E8 RunUltimaBeamBall
# WHAT IT DOES: Moves and draws the ball of the beam and tears up the ground on its way.
# HOW: Three models and a light that flickers. In every frame it sets a mark at a random point round it, every other frame it leaves a ring
#      behind. As long as it is over the ground it throws up a piece each frame and a rock every third. Fades from frame 13 on and ends at 20.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on; the aim matrix has the ball's place.
.section .text.RunUltimaBeamBall, "ax", @progbits
.globl RunUltimaBeamBall
RunUltimaBeamBall:
    addiu $sp, $sp, -0x78
    lui $a0, %hi(ultima_beam_ball_turn)
    addiu $a0, $a0, %lo(ultima_beam_ball_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s4, 0x70($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $s4
    lui $s3, %hi(ultima_beam_aim_matrix)
    addiu $s3, $s3, %lo(ultima_beam_aim_matrix)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(ultima_beam_ball_scale)
    addiu $a1, $a1, %lo(ultima_beam_ball_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801D741E)
    addiu $s0, $s0, %lo(D_801D741E)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ultima_beam_ball_model_1)
    addiu $v0, $v0, %lo(ultima_beam_ball_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(ultima_beam_ball_brightness)
    lhu $v0, %lo(ultima_beam_ball_brightness)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ultima_beam_ball_model_2)
    addiu $v0, $v0, %lo(ultima_beam_ball_model_2)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $a3, %lo(ultima_beam_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(ultima_beam_ball_model_3)
    addiu $v0, $v0, %lo(ultima_beam_ball_model_3)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $a3, %lo(ultima_beam_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x4000
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D7428)
    addiu $a1, $a1, %lo(D_801D7428)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(ultima_beam_ball_brightness)
    lh $v1, %lo(ultima_beam_ball_brightness)($v1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D742A)
    sb $v0, %lo(D_801D742A)($at)
    lui $at, %hi(D_801D7429)
    sb $v0, %lo(D_801D7429)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D742C)
    sh $v1, %lo(D_801D742C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B19A0
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x10($s2)
    lh $a0, 0x4($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lui $at, %hi(D_801D7480)
    sw $a0, %lo(D_801D7480)($at)
    lh $v0, 0x6($s2)
    nop
    lui $at, %hi(D_801D7484)
    sw $v0, %lo(D_801D7484)($at)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801D7488)
    sw $v0, %lo(D_801D7488)($at)
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1670
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1670:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(ultima_beam_random_angle)
    sh $v0, %lo(ultima_beam_random_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lui $a0, %hi(ultima_beam_random_angle)
    lh $a0, %lo(ultima_beam_random_angle)($a0)
    srl $v0, $v0, 8
    jal rsin
     sh $v0, 0x50($sp)
    addiu $s0, $sp, 0x50
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x58
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 8
    sh $v0, 0x52($sp)
    jal RotTransSV
     sh $zero, 0x54($sp)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x44
    jal StartHitMarkAt
     addu $a2, $zero, $zero
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B173C
     nop
    lui $a0, %hi(DrawUltimaBeamTrailRing)
    addiu $a0, $a0, %lo(DrawUltimaBeamTrailRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s4
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
.L801B173C:
    lh $v0, 0x6($s2)
    nop
    bgez $v0, .L801B1950
     nop
    lui $a0, %hi(DrawUltimaBeamFragment)
    addiu $a0, $a0, %lo(DrawUltimaBeamFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s4
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0x6($s1)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1790
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1790:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(ultima_beam_random_angle)
    sh $v0, %lo(ultima_beam_random_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $a0, %hi(ultima_beam_random_angle)
    lh $a0, %lo(ultima_beam_random_angle)($a0)
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal func_80042DA8
     sh $v0, 0xE($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    lui $a1, 0x5555
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x16($s1)
    lhu $v0, 0x2($s2)
    ori $a1, $a1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1950
     nop
    lui $a0, %hi(DrawUltimaBeamRock)
    addiu $a0, $a0, %lo(DrawUltimaBeamRock)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s1, $v0, $s4
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x7D0
    jal func_80042DA8
     sh $a0, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x7D0
    jal func_80042DA8
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1944
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B1944:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s1)
.L801B1950:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B197C
     ori $v1, $zero, 0x14
    lui $v0, %hi(ultima_beam_ball_brightness)
    lhu $v0, %lo(ultima_beam_ball_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(ultima_beam_ball_brightness)
    sh $v0, %lo(ultima_beam_ball_brightness)($at)
.L801B197C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B19A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B19A0:
    lw $ra, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_cho_kyu 801B19C4 DrawUltimaBeamSpark
# WHAT IT DOES: Draws one spark that is drawn into the muzzle and moves it on.
# HOW: The way of the task is its place as seen from the muzzle. It comes in from the side by a quarter of the rest in each frame and falls back
#      by 200 along the beam. Ends at 10.
# Entry: nothing; the running task holds the muzzle's place, and the spark's own in step. Exit: the packet pointer moves on; the aim matrix has
#        the muzzle's place.
.section .text.DrawUltimaBeamSpark, "ax", @progbits
.globl DrawUltimaBeamSpark
DrawUltimaBeamSpark:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x4($s1)
    lui $s0, %hi(D_801D7480)
    addiu $s0, $s0, %lo(D_801D7480)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s1)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801D7484)
    sw $v0, %lo(D_801D7484)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801D7488)
    sw $v0, %lo(D_801D7488)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    jal RotTransSV
     addiu $a2, $sp, 0x18
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D7440)
    addiu $t0, $t0, %lo(D_801D7440)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    lui $a3, %hi(ultima_beam_packet_pointer)
    lw $a3, %lo(ultima_beam_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_beam_packet_pointer)
    sw $v0, %lo(ultima_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B1B24
     nop
    lh $v0, 0xC($s1)
    nop
    subu $v1, $zero, $v0
    bgez $v1, .L801B1AC8
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L801B1AC8:
    sra $v0, $v1, 2
    lh $v1, 0xE($s1)
    addu $v0, $a0, $v0
    sh $v0, 0xC($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B1AE8
     nop
    addiu $v0, $v0, 0x3
.L801B1AE8:
    sra $v0, $v0, 2
    addu $v0, $v1, $v0
    lhu $v1, 0x10($s1)
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, -0xC8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x10($s1)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B1B24
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1B24:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_cho_kyu 801B1B3C RunUltimaBeam
# WHAT IT DOES: Runs Ultima Beam frame by frame.
# HOW: Frame 0 starts three lights at the muzzle, and each of the first 16 frames four sparks that fly into it. Frame 20 fires: wave, ball and a
#      glow over the screen; from then on the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction
#      at every target. Frame 40 tells the battle of the hits. The stage gets light from frame 54 on; the task ends at 70.
# Entry: nothing; the running task holds place and step of the ball. Exit: nothing.
.section .text.RunUltimaBeam, "ax", @progbits
.globl RunUltimaBeam
RunUltimaBeam:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B2004
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B1C3C
     slti $v0, $v0, 0x10
    lui $a0, %hi(DrawUltimaBeamMuzzleFlash)
    addiu $a0, $a0, %lo(DrawUltimaBeamMuzzleFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawUltimaBeamMuzzleLight)
    addiu $a0, $a0, %lo(DrawUltimaBeamMuzzleLight)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawUltimaBeamMuzzleGlow)
    addiu $a0, $a0, %lo(DrawUltimaBeamMuzzleGlow)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    ori $a0, $zero, 0x18B
    sh $v0, 0x8($s1)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x10
.L801B1C3C:
    beq $v0, $zero, .L801B1D04
     addu $s3, $zero, $zero
.L801B1C44:
    lui $a0, %hi(DrawUltimaBeamSpark)
    addiu $a0, $a0, %lo(DrawUltimaBeamSpark)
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
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B1C90
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1C90:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal rsin
     sh $v1, 0xC($s1)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    ori $v0, $zero, 0x7D0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x4
    sh $v1, 0xE($s1)
    bne $a0, $zero, .L801B1C44
     sh $v0, 0x10($s1)
.L801B1D04:
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $s3, $v0, .L801B1DD4
     nop
    lui $a0, %hi(DrawUltimaBeamWave)
    addiu $a0, $a0, %lo(DrawUltimaBeamWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(RunUltimaBeamBall)
    addiu $a0, $a0, %lo(RunUltimaBeamBall)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x10($s2)
    ori $a0, $zero, 0x176
    sh $v0, 0x10($s1)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s3, .L801B1DD4
     nop
    lui $a0, %hi(RunUltimaBeamScreenFlash)
    addiu $a0, $a0, %lo(RunUltimaBeamScreenFlash)
    jal StartEffectTask
     nop
.L801B1DD4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B1DEC
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B1DEC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1F30
     nop
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x20
.L801B1E0C:
    lui $v1, %hi(ultima_beam_targets)
    lh $v1, %lo(ultima_beam_targets)($v1)
    sll $v0, $s3, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1F18
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawUltimaBeamExplosion)
    addiu $a0, $a0, %lo(DrawUltimaBeamExplosion)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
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
    ori $v0, $zero, 0x64
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal func_80042DA8
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1EAC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1EAC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1ECC
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1ECC:
    addu $a1, $s4, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1C($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1A($sp)
    addu $a0, $s4, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s3, 0x1
.L801B1F18:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1E0C
     nop
.L801B1F30:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1F94
     nop
    addu $s3, $zero, $zero
.L801B1F44:
    lui $v1, %hi(ultima_beam_targets)
    lh $v1, %lo(ultima_beam_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1F70
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B1F70:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1F44
     ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1F94:
    lhu $v0, 0x2($s2)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x15
    bne $v0, $zero, .L801B1FE0
     srl $v0, $a2, 31
    lui $a0, %hi(D_801031EA)
    addiu $a0, $a0, %lo(D_801031EA)
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 11
    addiu $v1, $v1, 0x10
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B1FE0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2004
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2004:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_cho_kyu 801B2028 AimUltimaBeam
# WHAT IT DOES: Starts Ultima Beam.
# HOW: Aims from the attacker's muzzle at the middle of the targets: the way there gives the matrix the models are turned with and the ball's
#      step of 600 a frame. Loads the textures and lets the stage get dark.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.AimUltimaBeam, "ax", @progbits
.globl AimUltimaBeam
AimUltimaBeam:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(UltimaBeamPacketBufferTask)
    addiu $a0, $a0, %lo(UltimaBeamPacketBufferTask)
    sw $ra, 0x34($sp)
    jal StartEffectTask
     sw $s1, 0x2C($sp)
    lui $a0, %hi(RunUltimaBeam)
    addiu $a0, $a0, %lo(RunUltimaBeam)
    lui $at, %hi(ultima_beam_targets)
    sh $s0, %lo(ultima_beam_targets)($at)
    jal StartEffectTask
     sll $s0, $s0, 16
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lui $at, %hi(D_8015191E)
    addiu $at, $at, %lo(D_8015191E)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sra $a0, $s0, 16
    lui $s0, %hi(ultima_beam_target_center)
    addiu $s0, $s0, %lo(ultima_beam_target_center)
    jal GetTargetsAimCentre
     addu $a1, $s0, $zero
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801D7492)
    lhu $v0, %lo(D_801D7492)($v0)
    lhu $v1, 0x6($s1)
    addiu $a0, $sp, 0x20
    subu $v0, $v0, $v1
    sh $v0, 0x22($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    lui $v0, %hi(D_801D7494)
    lhu $v0, %lo(D_801D7494)($v0)
    lhu $v1, 0x8($s1)
    lui $a1, %hi(ultima_beam_aim_matrix)
    addiu $a1, $a1, %lo(ultima_beam_aim_matrix)
    subu $v0, $v0, $v1
    sh $v0, 0x24($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal BuildDirectionMatrix
     sw $v0, 0x18($sp)
    addiu $a0, $sp, 0x10
    jal func_8003A08C
     addu $a1, $a0, $zero
    lui $a0, %hi(ultima_beam_textures)
    addiu $a0, $a0, %lo(ultima_beam_textures)
    lw $v0, 0x10($sp)
    addu $a1, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xC($s1)
    lw $v0, 0x14($sp)
    addu $a2, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0xE($s1)
    lw $v0, 0x18($sp)
    addu $a3, $zero, $zero
    sh $s2, 0x1E($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    jal EffectTexturesLoad
     sh $v0, 0x10($s1)
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
