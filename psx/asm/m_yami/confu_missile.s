# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_yami 801B0144 DrawConfuMissileExplosion
# WHAT IT DOES: Draws one explosion that flies off the target.
# HOW: A sprite that faces the camera at four times its size, drawn only while it is in front of the camera. The change of the texture page is given
#      what stands in the order list at that depth, not the entry's address. It moves by its speed and ends after its last picture. Nothing moves
#      while the battle is paused.
# Entry: nothing; the running task is the explosion. Exit: the packet pointer moves on.
.section .text.DrawConfuMissileExplosion, "ax", @progbits
.globl DrawConfuMissileExplosion
DrawConfuMissileExplosion:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x4000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lhu $v1, 0x2($s0)
    lui $s1, %hi(D_801D5D6C)
    addiu $s1, $s1, %lo(D_801D5D6C)
    sh $v1, 0x0($s1)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B01E0
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confu_missile_packet_pointer)
    lw $a3, %lo(confu_missile_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(confu_missile_packet_pointer)
    sw $v0, %lo(confu_missile_packet_pointer)($at)
.L801B01E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B024C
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
    lui $v1, %hi(confu_missile_explosion_frames)
    lw $v1, %lo(confu_missile_explosion_frames)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B024C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B024C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_yami 801B0264 RunFlyingConfuMissile
# WHAT IT DOES: Moves and draws the missile with its jet, its smoke and its sparks.
# HOW: For 20 frames it drifts at an eighth of its speed while it sinks, ever more slowly. From frame 10 on it takes a new form in each frame until
#      the last of ten. Then it flies at full speed, 10 units a frame higher, and ends on frame 33. The jet is drawn 100 units behind it. In the
#      fast flight twelve puffs of smoke stand in a row behind it, twice as far apart in every other frame. Ten dots a frame are strewn around the
#      jet. Nothing moves while the battle is paused, and the dots are left out.
# Entry: nothing; the running task is the missile, valueC is its turn and stepD how fast it sinks. Exit: the packet pointer moves on.
.section .text.RunFlyingConfuMissile, "ax", @progbits
.globl RunFlyingConfuMissile
RunFlyingConfuMissile:
    addiu $sp, $sp, -0x98
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x50($sp)
    sh $v0, 0x52($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sh $zero, 0x54($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $a0, 0x14($s1)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $a1, %hi(confu_missile_scale)
    addiu $a1, $a1, %lo(confu_missile_scale)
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0328
     addu $a0, $v1, $zero
    j .L801B0338
     addu $v0, $zero, $zero
.L801B0328:
    slti $v0, $v1, 0x13
    bne $v0, $zero, .L801B0338
     addiu $v0, $a0, -0xA
    ori $v0, $zero, 0x9
.L801B0338:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(confu_missile_models)
    addiu $at, $at, %lo(confu_missile_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $s0, %hi(confu_missile_model_request)
    addiu $s0, $s0, %lo(confu_missile_model_request)
    jal SetFarColor
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confu_missile_packet_pointer)
    lw $a3, %lo(confu_missile_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x50
    lhu $v1, 0x14($s1)
    addiu $a1, $sp, 0x10
    lui $at, %hi(confu_missile_packet_pointer)
    sw $v0, %lo(confu_missile_packet_pointer)($at)
    addiu $v0, $zero, -0x64
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x5A($sp)
    sh $zero, 0x58($sp)
    sh $v0, 0x5C($sp)
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x58
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s1)
    lui $v1, %hi(confu_missile_jet_frames)
    lw $v1, %lo(confu_missile_jet_frames)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0434
     nop
    break 7
.L801B0434:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B044C
     lui $at, 0x8000
    bne $v0, $at, .L801B044C
     nop
    break 6
.L801B044C:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confu_missile_packet_pointer)
    lw $a3, %lo(confu_missile_packet_pointer)($a3)
    lui $v0, %hi(D_801D5D98)
    addiu $v0, $v0, %lo(D_801D5D98)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lh $v1, 0x2($s1)
    lui $at, %hi(confu_missile_packet_pointer)
    sw $v0, %lo(confu_missile_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B05F0
     nop
    lhu $v0, 0x58($sp)
    lhu $v1, 0x5A($sp)
    lhu $a0, 0x5C($sp)
    sh $v0, 0x60($sp)
    sh $v1, 0x62($sp)
    sh $a0, 0x64($sp)
    lh $a0, 0x14($s1)
    jal rsin
     addu $s2, $zero, $zero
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
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x64
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x68($sp)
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
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x64
    mult $v0, $v1
    lui $s0, %hi(D_801D5DA4)
    addiu $s0, $s0, %lo(D_801D5DA4)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x6C($sp)
.L801B0574:
    addiu $a0, $sp, 0x60
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    sll $v0, $s2, 16
    lui $a3, %hi(confu_missile_packet_pointer)
    lw $a3, %lo(confu_missile_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 17
    sh $v0, 0x0($s0)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0xC
    lui $at, %hi(confu_missile_packet_pointer)
    sw $v0, %lo(confu_missile_packet_pointer)($at)
    lhu $v0, 0x60($sp)
    lhu $a1, 0x68($sp)
    lhu $a0, 0x64($sp)
    lhu $a2, 0x6C($sp)
    addu $v0, $v0, $a1
    addu $a0, $a0, $a2
    sh $v0, 0x60($sp)
    bne $v1, $zero, .L801B0574
     sh $a0, 0x64($sp)
.L801B05F0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0858
     nop
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B0628:
    jal func_80042DA8
     nop
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x58($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x60($sp)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x5A($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x62($sp)
    mult $v0, $s3
    lui $s0, %hi(confu_missile_packet_pointer)
    lw $s0, %lo(confu_missile_packet_pointer)($s0)
    sra $v1, $v0, 31
    addu $a0, $s0, $zero
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lhu $a1, 0x5C($sp)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    jal SetTile1
     sh $a1, 0x64($sp)
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x74
    addiu $a3, $sp, 0x70
    ori $v0, $zero, 0x6A
    jal RotTransPers
     sb $v0, 0x7($s0)
    addu $a0, $v0, $zero
    blez $a0, .L801B076C
     addiu $v0, $s2, 0x1
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    ori $v0, $zero, 0x40
    sb $v0, 0x5($s0)
    ori $v0, $zero, 0x20
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(confu_missile_packet_pointer)
    sw $v0, %lo(confu_missile_packet_pointer)($at)
    addiu $v0, $s2, 0x1
.L801B076C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0628
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0800
     nop
    lhu $a1, 0x1A($s1)
    lhu $a0, 0xC($s1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xE($s1)
    addiu $a1, $a1, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 19
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sh $v0, 0x4($s1)
    lhu $v0, 0x1A($s1)
    lhu $a0, 0x10($s1)
    sra $v1, $v1, 19
    sh $a1, 0x1A($s1)
    addu $v1, $v1, $v0
    sll $a0, $a0, 16
    lhu $v0, 0x6($s1)
    sra $a0, $a0, 19
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0834
     sh $v0, 0x8($s1)
.L801B0800:
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $a0
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, -0xA
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v1, 0x6($s1)
    sh $v0, 0x8($s1)
.L801B0834:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x21
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0858
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0858:
    lw $ra, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_yami 801B0878 RunConfuMissile
# WHAT IT DOES: Runs the attack on one target: the missile, the explosions and the hit.
# HOW: On the first frame the missile starts. It points at the target and is given a fifteenth of the way for a frame. On frame 33 three hit marks
#      appear within 500 units of the target. On frame 35 sixteen explosions fly off it all around, 60 units a frame, and the target shows its hit
#      with its sound. Ends on frame 45. Halts while the battle is paused.
# Entry: nothing; the running task has the start in place, the middle of the target in step and its number in target. Exit: nothing.
.section .text.RunConfuMissile, "ax", @progbits
.globl RunConfuMissile
RunConfuMissile:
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
    bne $v1, $zero, .L801B0C78
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B09B0
     nop
    lui $a0, %hi(RunFlyingConfuMissile)
    addiu $a0, $a0, %lo(RunFlyingConfuMissile)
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
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, 0x8888
    sh $v0, 0x14($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $v0, $zero, 0x14
    sh $v0, 0x1A($s1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B09B0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0B0C
     ori $v0, $zero, 0x21
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x28
.L801B09C8:
    lui $a0, %hi(DrawConfuMissileExplosion)
    addiu $a0, $a0, %lo(DrawConfuMissileExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B0A14
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A14:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x18($sp)
    addiu $a0, $sp, 0x20
    addu $a1, $s4, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sll $v0, $s3, 8
    sh $v1, 0x1A($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x20($sp)
    jal RotMatrixYXZ
     sh $v0, 0x22($sp)
    addu $a0, $s4, $zero
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetRotMatrix
     sw $zero, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AC0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0AC0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x18($s1)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B09C8
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x21
.L801B0B0C:
    bne $v1, $v0, .L801B0C54
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
.L801B0B20:
    lui $a0, %hi(DrawConfuMissileHitMark)
    addiu $a0, $a0, %lo(DrawConfuMissileHitMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $v1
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
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x3
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0B20
     sh $a2, 0x8($s1)
.L801B0C54:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0C78:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_yami 801B0C9C FireConfuMissileAtTarget
# WHAT IT DOES: Starts the missile at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.FireConfuMissileAtTarget, "ax", @progbits
.globl FireConfuMissileAtTarget
FireConfuMissileAtTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunConfuMissile)
    addiu $a0, $a0, %lo(RunConfuMissile)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
