# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B5238 RunNeoBahamutGatheringLight
# WHAT IT DOES: Draws one light that flies to the summon's mouth.
# HOW: Turned to the camera. It comes out of the dark in ten frames and arrives after ten more.
# Entry: nothing; the running task holds the place, the step and the size (valueD). Exit: the packet pointer moves on.
.section .text.RunNeoBahamutGatheringLight, "ax", @progbits
.globl RunNeoBahamutGatheringLight
RunNeoBahamutGatheringLight:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B52C4
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 2
    jal SetFarColor
     subu $s0, $s0, $v0
    lui $a0, %hi(gathering_light_colour)
    addiu $a0, $a0, %lo(gathering_light_colour)
    ori $a1, $zero, 0x1000
    lui $a2, %hi(D_801EF3C4)
    addiu $a2, $a2, %lo(D_801EF3C4)
    jal DpqColor
     subu $a1, $a1, $s0
    j .L801B52F4
     addiu $a0, $s1, 0x4
.L801B52C4:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B52E8
     lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801EF3C4)
    sw $v0, %lo(D_801EF3C4)($at)
    j .L801B52F4
     addiu $a0, $s1, 0x4
.L801B52E8:
    addiu $v0, $zero, -0x1
    j .L801B5378
     sh $v0, 0x0($s1)
.L801B52F4:
    lh $a1, 0x18($s1)
    jal PlaceNeoBahamutBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(gathering_light_request)
    addiu $a0, $a0, %lo(gathering_light_request)
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B5378
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $a1, 0x10($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    sh $v1, 0x4($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s1)
    sh $v1, 0x8($s1)
.L801B5378:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B5390 StartNeoBahamutGatheringLights
# WHAT IT DOES: Lets lights gather at the summon's mouth for 22 frames.
# HOW: Three in each frame, from random sides and from 3000 to 4999 away.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutGatheringLights, "ax", @progbits
.globl StartNeoBahamutGatheringLights
StartNeoBahamutGatheringLights:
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
    bne $a0, $zero, .L801B55DC
     addu $s4, $v0, $v1
    addu $s2, $zero, $zero
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
    lui $s5, %hi(neo_bahamut_mouth)
    addiu $s5, $s5, %lo(neo_bahamut_mouth)
    lui $s1, 0x6666
    ori $s1, $s1, 0x6667
.L801B53F0:
    lui $a0, %hi(RunNeoBahamutGatheringLight)
    addiu $a0, $a0, %lo(RunNeoBahamutGatheringLight)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, %hi(neo_bahamut_gathering_light_work)
    lw $v1, %lo(neo_bahamut_gathering_light_work)($v1)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x0($v1)
    addiu $v0, $zero, -0x400
    jal func_80042DA8
     sh $v0, 0x2($v1)
    mult $v0, $s3
    lui $a0, %hi(neo_bahamut_gathering_light_work)
    lw $a0, %lo(neo_bahamut_gathering_light_work)($a0)
    sra $v1, $v0, 31
    addiu $a1, $a0, 0x8
    mfhi $a2
    sra $a2, $a2, 7
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    jal func_80042DA8
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lui $a1, %hi(neo_bahamut_gathering_light_work)
    lw $a1, %lo(neo_bahamut_gathering_light_work)($a1)
    sra $v1, $v0, 31
    addiu $a0, $a1, 0x8
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    mfhi $a2
    sra $a2, $a2, 7
    subu $a2, $a2, $v1
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xBB8
    addu $a2, $a1, $zero
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    lui $a0, %hi(neo_bahamut_gathering_light_work)
    lw $a0, %lo(neo_bahamut_gathering_light_work)($a0)
    lhu $v0, 0x0($s5)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s5)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, 0x0($a0)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x2($a0)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x4($a0)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x300
    sh $v0, 0x18($s0)
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B53F0
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B55DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B55DC:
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

# @routine m_vahamut2 801B5604 RunNeoBahamutBreathGlow
# WHAT IT DOES: Draws the glow at the summon's mouth.
# HOW: Turned to the camera, before everything else. It grows slowly for 37 frames, swells to four times that size in ten and shrinks back in 15.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutBreathGlow, "ax", @progbits
.globl RunNeoBahamutBreathGlow
RunNeoBahamutBreathGlow:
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
    slti $v0, $v1, 0x25
    beq $v0, $zero, .L801B5668
     lui $v0, 0xDD67
    ori $v0, $v0, 0xC8A7
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 11
    j .L801B5704
     sra $v0, $v0, 12
.L801B5668:
    addiu $v1, $v1, -0x25
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B56AC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    j .L801B5704
     addiu $v0, $v0, 0x800
.L801B56AC:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B56F8
     lui $v0, 0x8888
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
    sll $v0, $v0, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B5704
     addiu $v0, $v0, 0x2000
.L801B56F8:
    addiu $v0, $zero, -0x1
    j .L801B5768
     sh $v0, 0x0($s0)
.L801B5704:
    lui $a0, %hi(neo_bahamut_mouth)
    addiu $a0, $a0, %lo(neo_bahamut_mouth)
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceNeoBahamutBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(breath_glow_request)
    addiu $a0, $a0, %lo(breath_glow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5768
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5768:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B57F4 RunNeoBahamutBlueRay
# WHAT IT DOES: Draws one blue ray that turns round the glow at the summon's mouth.
# HOW: The place it begins at is projected first, then the ray is laid flat on the screen round that point. It gets longer for five frames, stays for
#      five and gets shorter for five.
# Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and how far it turns in a frame (stepD).
# Exit: the packet pointer moves on.
.section .text.RunNeoBahamutBlueRay, "ax", @progbits
.globl RunNeoBahamutBlueRay
RunNeoBahamutBlueRay:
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
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5858
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lh $a0, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    j .L801B58B4
     mult $a0, $a1
.L801B5858:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B587C
     addiu $v1, $v1, -0x5
    lui $v1, %hi(blue_ray_work)
    lw $v1, %lo(blue_ray_work)($v1)
    lh $v0, 0x18($s1)
    j .L801B58D8
     sw $v0, 0x0($v1)
.L801B587C:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B58CC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    ori $v0, $zero, 0x1000
    lh $v1, 0x18($s1)
    subu $v0, $v0, $a1
    mult $v1, $v0
.L801B58B4:
    lui $v1, %hi(blue_ray_work)
    lw $v1, %lo(blue_ray_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B58D8
     sw $v0, 0x0($v1)
.L801B58CC:
    addiu $v0, $zero, -0x1
    j .L801B5A30
     sh $v0, 0x0($s1)
.L801B58D8:
    lui $s0, %hi(neo_bahamut_view)
    addiu $s0, $s0, %lo(neo_bahamut_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a3, %hi(blue_ray_work)
    lw $a3, %lo(blue_ray_work)($a3)
    addiu $a0, $s1, 0x4
    addiu $a1, $a3, 0x30
    addiu $a2, $a3, 0x38
    jal RotTransPers
     addiu $a3, $a3, 0x3C
    lui $v1, %hi(blue_ray_work)
    lw $v1, %lo(blue_ray_work)($v1)
    addiu $a0, $s1, 0xC
    addiu $a1, $v1, 0x10
    jal RotMatrixYXZ
     sw $v0, 0x34($v1)
    lui $a1, %hi(blue_ray_work)
    lw $a1, %lo(blue_ray_work)($a1)
    nop
    addiu $a0, $a1, 0x40
    jal ReadGeomOffset
     addiu $a1, $a1, 0x44
    lui $v0, %hi(blue_ray_work)
    lw $v0, %lo(blue_ray_work)($v0)
    nop
    lh $v1, 0x30($v0)
    lw $a1, 0x40($v0)
    lh $a0, 0x32($v0)
    lw $a2, 0x44($v0)
    subu $v1, $v1, $a1
    subu $a0, $a0, $a2
    sw $v1, 0x24($v0)
    jal ReadGeomScreen
     sw $a0, 0x28($v0)
    lui $a1, %hi(blue_ray_work)
    lw $a1, %lo(blue_ray_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    sw $v0, 0x2C($a1)
    ori $v0, $zero, 0x1000
    sw $v0, 0x8($a1)
    jal ScaleMatrix
     sw $v0, 0x4($a1)
    lui $a0, %hi(blue_ray_work)
    lw $a0, %lo(blue_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(blue_ray_work)
    lw $a0, %lo(blue_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    jal ProjectNeoBahamutRay
     nop
    lui $a0, 0x3280
    ori $a0, $a0, 0x8080
    lui $v1, 0x3280
    ori $v1, $v1, 0x8040
    sw $a0, 0x4($v0)
    sw $v1, 0x14($v0)
    sw $v1, 0xC($v0)
    lui $v1, %hi(blue_ray_work)
    lw $v1, %lo(blue_ray_work)($v1)
    addu $a1, $v0, $zero
    lw $a0, 0x34($v1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, -0x10
    jal AddPrim
     addu $a0, $a0, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5A30
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x10($s1)
    lhu $a0, 0x1A($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0x10($s1)
.L801B5A30:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B5A48 StartNeoBahamutBlueRays
# WHAT IT DOES: Sends out blue rays from the glow at the summon's mouth for 27 frames.
# HOW: One in every other frame. Each starts at a random angle beyond the one before it, with a random length, and turns either way.
# Entry: nothing; the running task counts the frames. Exit: blue_ray_angle holds the last angle.
.section .text.StartNeoBahamutBlueRays, "ax", @progbits
.globl StartNeoBahamutBlueRays
StartNeoBahamutBlueRays:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5BBC
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    sll $v0, $v0, 7
    andi $v0, $v0, 0xFF
    beq $v0, $zero, .L801B5B94
     addiu $s1, $v0, 0x80
.L801B5A98:
    lui $a0, %hi(RunNeoBahamutBlueRay)
    addiu $a0, $a0, %lo(RunNeoBahamutBlueRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x2($s2)
    addu $s0, $v0, $v1
    sh $a0, 0x0($s0)
    lui $a1, %hi(neo_bahamut_mouth)
    addiu $a1, $a1, %lo(neo_bahamut_mouth)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0xE($s0)
    jal func_80042DA8
     sh $zero, 0xC($s0)
    andi $v0, $v0, 0x7FF
    lui $v1, %hi(blue_ray_angle)
    lw $v1, %lo(blue_ray_angle)($v1)
    addiu $v0, $v0, 0x400
    addu $v0, $v0, $v1
    lui $at, %hi(blue_ray_angle)
    sw $v0, %lo(blue_ray_angle)($at)
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5B2C
     sra $v0, $v0, 5
    addiu $v0, $v1, 0x1F
    sra $v0, $v0, 5
.L801B5B2C:
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x20
    jal func_80042DA8
     sh $v0, 0x1A($s0)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L801B5B5C
     nop
    lhu $v0, 0x1A($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x1A($s0)
.L801B5B5C:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B5B74
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0xFFF
.L801B5B74:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x18($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B5A98
     nop
.L801B5B94:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1B
    bne $v0, $zero, .L801B5BBC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B5BBC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B5BD8 RunNeoBahamutBreathRing
# WHAT IT DOES: Draws one ring round the beam.
# HOW: It hangs in the beam's space, turns, grows to twice its size and fades out in ten frames.
# Entry: nothing; the running task holds the place and the turn (step). Exit: the packet pointer moves on.
.section .text.RunNeoBahamutBreathRing, "ax", @progbits
.globl RunNeoBahamutBreathRing
RunNeoBahamutBreathRing:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B5C64
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    sll $v1, $v0, 10
    sra $v1, $v1, 12
    lui $a0, %hi(breath_ring_work)
    lw $a0, %lo(breath_ring_work)($a0)
    addiu $v1, $v1, 0x400
    sw $v1, 0x8($a0)
    sw $v1, 0x4($a0)
    sw $v1, 0x0($a0)
    lui $at, %hi(D_801EF40A)
    sh $v0, %lo(D_801EF40A)($at)
    j .L801B5C70
     addiu $a0, $s0, 0xC
.L801B5C64:
    addiu $v0, $zero, -0x1
    j .L801B5D6C
     sh $v0, 0x0($s0)
.L801B5C70:
    lui $a1, %hi(breath_ring_work)
    lw $a1, %lo(breath_ring_work)($a1)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(breath_ring_work)
    lw $a1, %lo(breath_ring_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(breath_ring_work)
    lw $a1, %lo(breath_ring_work)($a1)
    lui $a0, %hi(breath_space)
    addiu $a0, $a0, %lo(breath_space)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a1, %hi(breath_ring_work)
    lw $a1, %lo(breath_ring_work)($a1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(breath_ring_work)
    lw $a0, %lo(breath_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(breath_ring_work)
    lw $a0, %lo(breath_ring_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(breath_ring_request)
    addiu $a0, $a0, %lo(breath_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5D6C
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x80
    sh $v0, 0x2($s0)
    sh $v1, 0x10($s0)
.L801B5D6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B5D80 RunNeoBahamutBreath
# WHAT IT DOES: Draws the beam from the summon's mouth to the piece of ground.
# HOW: It gets longer for four frames and leaves two rings behind in each of them. It stays thin for 35 frames, then grows wide for 40 and stays wide
#      for 30; from there on it is drawn before nearly everything else.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutBreath, "ax", @progbits
.globl RunNeoBahamutBreath
RunNeoBahamutBreath:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a3, %hi(effect_tasks)
    addiu $a3, $a3, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $a3
    lh $a1, 0x2($s5)
    nop
    slti $v0, $a1, 0x4
    beq $v0, $zero, .L801B5E94
     sll $v0, $a1, 12
    bgez $v0, .L801B5DD8
     lui $a0, 0x7482
    addiu $v0, $v0, 0x3
.L801B5DD8:
    sra $v1, $v0, 2
    ori $a0, $a0, 0x296B
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $a2, $v1, 12
    sll $v1, $a2, 12
    subu $v1, $zero, $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    mfhi $v0
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF434)
    sh $v0, %lo(D_801EF434)($at)
    bne $a0, $zero, .L801B5EA4
     ori $s1, $zero, 0x200
    addiu $s2, $a2, -0x1F4
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B5EA4
     ori $s4, $zero, 0xF61
    addu $s3, $a3, $zero
.L801B5E48:
    lui $a0, %hi(RunNeoBahamutBreathRing)
    addiu $a0, $a0, %lo(RunNeoBahamutBreathRing)
    jal StartEffectTask
     addiu $s1, $s1, -0x100
    sll $s0, $v0, 5
    addu $s0, $s0, $s3
    sh $zero, 0x4($s0)
    sh $zero, 0x6($s0)
    sh $s2, 0x8($s0)
    sh $zero, 0xC($s0)
    jal func_80042DA8
     sh $zero, 0xE($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B5E48
     subu $s2, $s2, $s4
    j .L801B5EA4
     nop
.L801B5E94:
    addiu $a1, $a1, -0x4
    slti $v0, $a1, 0x23
    beq $v0, $zero, .L801B5EB8
     addiu $a1, $a1, -0x23
.L801B5EA4:
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    ori $s1, $zero, 0xC
    j .L801B5F64
     addiu $s0, $v0, 0x70
.L801B5EB8:
    slti $v0, $a1, 0x28
    beq $v0, $zero, .L801B5F38
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a1, 12
    mult $v0, $v1
    ori $a1, $zero, 0x180
    addu $s1, $zero, $zero
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    sra $v0, $v0, 12
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    addiu $v0, $v0, 0x500
    lui $at, %hi(D_801EF42C)
    sh $v0, %lo(D_801EF42C)($at)
    subu $v0, $zero, $v0
    lui $at, %hi(breath_beam_matrix)
    sh $v0, %lo(breath_beam_matrix)($at)
    j .L801B5F64
     addiu $s0, $v1, 0x78
.L801B5F38:
    addiu $a1, $a1, -0x28
    slti $v0, $a1, 0x1E
    bne $v0, $zero, .L801B5F54
     addu $s1, $zero, $zero
    addiu $v0, $zero, -0x1
    j .L801B6044
     sh $v0, 0x0($s5)
.L801B5F54:
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    nop
    addiu $s0, $v0, 0x78
.L801B5F64:
    lui $a0, %hi(breath_space)
    addiu $a0, $a0, %lo(breath_space)
    lui $a2, %hi(breath_beam_work)
    lw $a2, %lo(breath_beam_work)($a2)
    lui $a1, %hi(breath_beam_matrix)
    addiu $a1, $a1, %lo(breath_beam_matrix)
    jal CompMatrix
     nop
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    lui $a1, %hi(breath_beam_work)
    lw $a1, %lo(breath_beam_work)($a1)
    lui $v0, %hi(neo_bahamut_mouth)
    lh $v0, %lo(neo_bahamut_mouth)($v0)
    lw $v1, 0x14($a1)
    addu $a2, $a1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x14($a1)
    lw $v0, 0x18($a1)
    lui $v1, %hi(D_801EEDFA)
    lh $v1, %lo(D_801EEDFA)($v1)
    addiu $v0, $v0, 0x5DC
    addu $v0, $v0, $v1
    sw $v0, 0x18($a1)
    lw $v0, 0x1C($a1)
    lui $v1, %hi(D_801EEDFC)
    lh $v1, %lo(D_801EEDFC)($v1)
    addiu $v0, $v0, 0x1D4C
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x1C($a1)
    lui $a0, %hi(breath_beam_work)
    lw $a0, %lo(breath_beam_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(breath_beam_work)
    lw $a0, %lo(breath_beam_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(breath_beam_request)
    addiu $a0, $a0, %lo(breath_beam_request)
    addu $a1, $s0, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addu $a2, $s1, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6044
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B6044:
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
