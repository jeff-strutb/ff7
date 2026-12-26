# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seija 801B0088 DrawDoomOfTheLivingRisingLight
# WHAT IT DOES: Draws a picture that rises and goes out. Nothing known reaches it.
# HOW: One of several pictures. It rises by 400 and gets darker in each frame, and ends after 10.
# Entry: nothing; the running task holds the place and, in stepD, which picture. Exit: the packet pointer moves on.
.section .text.DrawDoomOfTheLivingRisingLight, "ax", @progbits
.globl DrawDoomOfTheLivingRisingLight
DrawDoomOfTheLivingRisingLight:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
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
    lui $a0, %hi(doom_of_the_living_rising_light_request)
    addiu $a0, $a0, %lo(doom_of_the_living_rising_light_request)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(doom_of_the_living_rising_light_animations)
    addiu $at, $at, %lo(doom_of_the_living_rising_light_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    lui $at, %hi(D_801C747A)
    sb $v1, %lo(D_801C747A)($at)
    lui $at, %hi(D_801C7479)
    sb $v1, %lo(D_801C7479)($at)
    lui $at, %hi(D_801C7478)
    sb $v1, %lo(D_801C7478)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0178
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x190
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0178
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0178:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_seija 801B018C UpdateDoomOfTheLivingBurst
# WHAT IT DOES: Draws the burst of a hit.
# HOW: One of three animations, at three times its size; it ends after its last picture.
# Entry: nothing; the running task holds the place and, in stepD, which animation. Exit: the packet pointer moves on.
.section .text.UpdateDoomOfTheLivingBurst, "ax", @progbits
.globl UpdateDoomOfTheLivingBurst
UpdateDoomOfTheLivingBurst:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(doom_of_the_living_burst_request)
    addiu $a0, $a0, %lo(doom_of_the_living_burst_request)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(doom_of_the_living_burst_animations)
    addiu $at, $at, %lo(doom_of_the_living_burst_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801C7498)
    sh $v0, %lo(D_801C7498)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(doom_of_the_living_burst_animations)
    addiu $s1, $s1, %lo(doom_of_the_living_burst_animations)
    bne $v0, $zero, .L801B0268
     nop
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
    bne $v0, $v1, .L801B0268
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0268:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_seija 801B0280 UpdateDoomOfTheLivingDrop
# WHAT IT DOES: Draws one of the drops that fly from the target.
# HOW: Always the same picture, darker in each frame. It goes straight on and ends after 8 frames.
# Entry: nothing; the running task holds the place, the step and, in stepD, which picture. Exit: the packet pointer moves on.
.section .text.UpdateDoomOfTheLivingDrop, "ax", @progbits
.globl UpdateDoomOfTheLivingDrop
UpdateDoomOfTheLivingDrop:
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
    lui $v1, %hi(D_801C74B0)
    addiu $v1, $v1, %lo(D_801C74B0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C74AE)
    sb $v0, %lo(D_801C74AE)($at)
    lui $at, %hi(D_801C74AD)
    sb $v0, %lo(D_801C74AD)($at)
    lui $at, %hi(D_801C74AC)
    sb $v0, %lo(D_801C74AC)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0378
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
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B0378
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0378:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_seija 801B038C UpdateDoomOfTheLivingRing
# WHAT IT DOES: Draws the ring of light on the ground under a hit.
# HOW: Two models with the same matrix. While they turn, they spread as the sine rises and sink from one and a half times their height; their light
#      goes out. It ends after 10 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.UpdateDoomOfTheLivingRing, "ax", @progbits
.globl UpdateDoomOfTheLivingRing
UpdateDoomOfTheLivingRing:
    addiu $sp, $sp, -0x70
    lui $a2, %hi(D_801C74C6)
    addiu $a2, $a2, %lo(D_801C74C6)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 9
    jal RotMatrix
     sh $v0, 0x0($a2)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    sll $v1, $v0, 7
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    sra $v1, $v1, 12
    sw $v1, 0x58($sp)
    sw $v1, 0x50($sp)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    ori $v1, $zero, 0x1800
    subu $v1, $v1, $v0
    jal ScaleMatrix
     sw $v1, 0x54($sp)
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
    lui $s0, %hi(D_801C74BE)
    addiu $s0, $s0, %lo(D_801C74BE)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(doom_of_the_living_packet_pointer)
    lw $a3, %lo(doom_of_the_living_packet_pointer)($a3)
    lh $t0, 0x2($s2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(doom_of_the_living_ring_model_first)
    addiu $v0, $v0, %lo(doom_of_the_living_ring_model_first)
    sw $v0, -0xA($s0)
    addiu $a1, $a1, 0x70
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(doom_of_the_living_ring_model_second)
    addiu $v0, $v0, %lo(doom_of_the_living_ring_model_second)
    lui $at, %hi(doom_of_the_living_packet_pointer)
    sw $a3, %lo(doom_of_the_living_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(doom_of_the_living_packet_pointer)
    sw $v0, %lo(doom_of_the_living_packet_pointer)($at)
    bne $v1, $zero, .L801B0564
     ori $v1, $zero, 0xA
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0564
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0564:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_seija 801B0580 RunDoomOfTheLivingRing
# WHAT IT DOES: Starts the ring of light under a hit.
# HOW: In its first frame, at its own place. It ends after 12 frames.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.RunDoomOfTheLivingRing, "ax", @progbits
.globl RunDoomOfTheLivingRing
RunDoomOfTheLivingRing:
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
    bne $v1, $zero, .L801B0620
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B05FC
     nop
    lui $a0, %hi(UpdateDoomOfTheLivingRing)
    addiu $a0, $a0, %lo(UpdateDoomOfTheLivingRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s0)
    nop
    sh $v1, 0x8($v0)
.L801B05FC:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0xC
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0620
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0620:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_seija 801B0638 RunDoomOfTheLiving
# WHAT IT DOES: Runs the fifteen blows.
# HOW: When a blow begins, by a table of frames, the attacker is put on a circle round the next target of the list, at a random angle and
#      turned to it, and its weapon part starts a trail that lasts until the next blow. A second table gives the frame of
#      the hit: then the battle is told and the hit's mark, burst, drops, ring, sound and white flash start. The drops go random ways: the same place
#      record now holds the way before it is turned. Frame 170 gives the stage its light back.
# Entry: nothing; the running task holds the attacker. Exit: nothing.
.section .text.RunDoomOfTheLiving, "ax", @progbits
.globl RunDoomOfTheLiving
RunDoomOfTheLiving:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D00
     addu $s4, $v0, $v1
    lui $a0, %hi(doom_of_the_living_blow)
    lh $a0, %lo(doom_of_the_living_blow)($a0)
    nop
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B09B0
     sll $v0, $a0, 1
    lh $v1, 0x2($s4)
    lui $at, %hi(doom_of_the_living_blow_frames)
    addiu $at, $at, %lo(doom_of_the_living_blow_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $s5, %hi(doom_of_the_living_blow_frames)
    addiu $s5, $s5, %lo(doom_of_the_living_blow_frames)
    bne $v1, $v0, .L801B09B0
     nop
    lhu $v0, 0x1E($s4)
    nop
    lui $at, %hi(doom_of_the_living_attacker)
    sh $v0, %lo(doom_of_the_living_attacker)($at)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    lui $s6, %hi(D_80151E48)
    addiu $s6, $s6, %lo(D_80151E48)
    addu $a0, $a1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    lhu $v1, 0x0($v0)
    lui $s3, %hi(doom_of_the_living_work_place)
    addiu $s3, $s3, %lo(doom_of_the_living_work_place)
    sh $v1, 0x0($s3)
    lhu $v1, 0x2($v0)
    nop
    lui $at, %hi(D_801C7512)
    sh $v1, %lo(D_801C7512)($at)
    lhu $v0, 0x4($v0)
    lui $at, %hi(doom_of_the_living_target)
    sh $a1, %lo(doom_of_the_living_target)($at)
    jal func_80042BE0
     sh $v0, 0x4($s3)
    bgez $v0, .L801B0748
     addu $s2, $v0, $zero
    addiu $s2, $v0, 0xFFF
.L801B0748:
    sra $s2, $s2, 12
    sll $s2, $s2, 12
    subu $s2, $v0, $s2
    sll $s1, $s2, 16
    sra $s1, $s1, 16
    lui $a1, %hi(doom_of_the_living_target)
    lh $a1, %lo(doom_of_the_living_target)($a1)
    addu $a0, $s1, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    jal rsin
     addiu $s0, $s0, 0x5DC
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    lui $s1, %hi(doom_of_the_living_strike_place)
    addiu $s1, $s1, %lo(doom_of_the_living_strike_place)
    lui $at, %hi(D_801C751A)
    sh $zero, %lo(D_801C751A)($at)
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x0($s1)
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801C751C)
    sh $v1, %lo(D_801C751C)($at)
    lh $a0, 0x1E($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x0($s1)
    addu $v0, $v0, $s6
    sh $v1, 0x0($v0)
    lh $a0, 0x1E($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801C751A)
    lhu $v1, %lo(D_801C751A)($v1)
    addu $v0, $v0, $s6
    sh $v1, 0x2($v0)
    lh $a0, 0x1E($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801C751C)
    lhu $v1, %lo(D_801C751C)($v1)
    addu $v0, $v0, $s6
    sh $v1, 0x4($v0)
    lh $a0, 0x1E($s4)
    addiu $a3, $s6, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $zero, 0x0($v0)
    lh $a0, 0x1E($s4)
    ori $a1, $zero, 0xC8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $s2, 0x2($v0)
    lh $a0, 0x1E($s4)
    lui $a2, 0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lui $a0, %hi(doom_of_the_living_blow)
    lh $a0, %lo(doom_of_the_living_blow)($a0)
    lui $a3, %hi(doom_of_the_living_attacker)
    lh $a3, %lo(doom_of_the_living_attacker)($a3)
    ori $a2, $a2, 0x8020
    sh $zero, 0x4($v0)
    sll $a0, $a0, 1
    addu $t0, $a0, $s5
    lui $at, %hi(doom_of_the_living_hit_frames)
    addiu $at, $at, %lo(doom_of_the_living_hit_frames)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lhu $v1, 0x0($t0)
    addu $a0, $s5, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(doom_of_the_living_hit_countdown)
    sh $v0, %lo(doom_of_the_living_hit_countdown)($at)
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    lh $v0, 0x2($a0)
    lh $a0, 0x0($t0)
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    subu $v0, $v0, $a0
    sw $v0, 0x10($sp)
    addiu $v0, $s6, 0xC
    addu $v1, $v1, $v0
    sll $a0, $a3, 1
    addu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $v1, $a0
    jal StartWeaponTrail
     ori $a3, $zero, 0x4
.L801B09B0:
    lui $v0, %hi(doom_of_the_living_hit_countdown)
    lh $v0, %lo(doom_of_the_living_hit_countdown)($v0)
    nop
    blez $v0, .L801B0CD0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(doom_of_the_living_hit_countdown)
    sh $v0, %lo(doom_of_the_living_hit_countdown)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B0CD0
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    ori $a1, $zero, 0x23
    ori $a2, $zero, 0xC00
    lui $a3, %hi(doom_of_the_living_target)
    lhu $a3, %lo(doom_of_the_living_target)($a3)
    lui $v1, %hi(doom_of_the_living_blow)
    lhu $v1, %lo(doom_of_the_living_blow)($v1)
    sll $a0, $a3, 16
    sra $a0, $a0, 16
    sh $a3, 0x0($v0)
    jal StartHitMarkScaled
     sh $v1, 0x10($v0)
    lui $a0, %hi(UpdateDoomOfTheLivingBurst)
    addiu $a0, $a0, %lo(UpdateDoomOfTheLivingBurst)
    jal StartEffectTask
     addu $s2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(doom_of_the_living_target)
    lh $a0, %lo(doom_of_the_living_target)($a0)
    addu $s0, $v0, $v1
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
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    lui $s1, %hi(doom_of_the_living_work_place)
    addiu $s1, $s1, %lo(doom_of_the_living_work_place)
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s0)
.L801B0AA4:
    lui $a0, %hi(UpdateDoomOfTheLivingDrop)
    addiu $a0, $a0, %lo(UpdateDoomOfTheLivingDrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    lui $a0, %hi(doom_of_the_living_target)
    lh $a0, %lo(doom_of_the_living_target)($a0)
    addu $s0, $v0, $s3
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
     addiu $a2, $s0, 0x4
    sh $zero, 0x0($s1)
    jal func_80042BE0
     sh $zero, 0x2($s1)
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
    addiu $v0, $v0, 0xC8
    jal func_80042BE0
     sh $v0, 0x4($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B60
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0B60:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B80
     addiu $a0, $sp, 0x38
    addiu $v0, $v1, 0xFFF
.L801B0B80:
    addiu $a1, $sp, 0x18
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x3A($sp)
    jal RotMatrixZYX
     sh $zero, 0x3C($sp)
    addiu $a0, $sp, 0x18
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x18
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x1E
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0AA4
     sh $v0, 0x1A($s0)
    lui $a0, %hi(RunDoomOfTheLivingRing)
    addiu $a0, $a0, %lo(RunDoomOfTheLivingRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(doom_of_the_living_target)
    lh $a0, %lo(doom_of_the_living_target)($a0)
    addu $s0, $v0, $s3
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
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x21
    sh $zero, 0x6($s0)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addu $a0, $s1, $zero
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x155
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x142
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal AddScreenColour
     ori $a2, $zero, 0x80
    lui $v1, %hi(doom_of_the_living_blow)
    lhu $v1, %lo(doom_of_the_living_blow)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(doom_of_the_living_blow)
    sh $v1, %lo(doom_of_the_living_blow)($at)
.L801B0CD0:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0xAA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D00
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0D00:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
