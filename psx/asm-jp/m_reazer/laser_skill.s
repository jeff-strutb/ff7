# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reazer 801B04C0 DrawLaserSkillFlash
# WHAT IT DOES: Draws the flash where a beam has hit.
# HOW: One picture for each frame, up to frame 17.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawLaserSkillFlash, "ax", @progbits
.globl DrawLaserSkillFlash
DrawLaserSkillFlash:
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
    lui $s0, %hi(D_801BA67C)
    addiu $s0, $s0, %lo(D_801BA67C)
    sh $v0, 0x0($s0)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(laser_skill_packets)
    lw $a3, %lo(laser_skill_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(laser_skill_packets)
    sw $v0, %lo(laser_skill_packets)($at)
    slti $v1, $v1, 0x11
    bne $v1, $zero, .L801B0550
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0550:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0574
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0574:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_reazer 801B058C FlyLaserSkillBeam
# WHAT IT DOES: Flies one beam and draws its trail.
# HOW: A beam goes through states. It leaves the attacker for 8 frames, bent away from its way. Then it is turned to a random place in the target and
#      winds towards it, faster and faster. It has arrived when it is near or gets no nearer. It may fly past up to four times, by a random number.
#      An arrived beam makes a flash; every third one plays the sound. Then the trail gets shorter until nothing is left. The trail is a ring of 24
#      places, drawn from the oldest to the newest with a pointed end. While the battle is paused the beam is drawn but does not move.
# Entry: nothing; the running task holds the beam's number in place.vx. Exit: how many beams arrived and flew past; the packet pointer moves on.
.section .text.FlyLaserSkillBeam, "ax", @progbits
.globl FlyLaserSkillBeam
FlyLaserSkillBeam:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $v1, 0x4($s5)
    lui $s4, %hi(D_1F800060)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(laser_skill_beams)
    addiu $v1, $v1, %lo(laser_skill_beams)
    addu $s2, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lhu $s0, 0x2($s5)
    bne $v0, $zero, .L801B0604
     ori $v0, $zero, 0x63
    lhu $v0, 0x0($s2)
.L801B0604:
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B0D50
     addu $s1, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B063C:
    lui $v1, %hi(laser_skill_start_radius)
    lhu $v1, %lo(laser_skill_start_radius)($v1)
    ori $v0, $zero, 0x1
    sw $v0, 0x0($s2)
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    bgez $a0, .L801B0660
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x7
.L801B0660:
    sra $v0, $v0, 3
    sw $v0, 0x4($s2)
    sra $v0, $v1, 17
    addu $v0, $a0, $v0
    sw $v0, 0x8($s2)
.L801B0674:
    lw $v1, 0x4($s2)
    lw $v0, 0x4C($s2)
    nop
    mult $v1, $v0
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x10($sp)
    lw $v1, 0x4($s2)
    lw $v0, 0x50($s2)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lw $v1, 0x4($s2)
    lw $v0, 0x54($s2)
    nop
    mult $v1, $v0
    sll $s0, $s0, 16
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($sp)
    lhu $v0, 0x24($s2)
    sra $s0, $s0, 16
    addu $v0, $v0, $a0
    sh $v0, 0x24($s2)
    lhu $v0, 0x26($s2)
    lhu $v1, 0x12($sp)
    addiu $a0, $s0, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x26($s2)
    lhu $v0, 0x28($s2)
    lhu $v1, 0x14($sp)
    sll $a0, $a0, 8
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x28($s2)
    lw $v1, 0x8($s2)
    nop
    mult $v0, $v1
    lw $v0, 0x3C($s2)
    mflo $v1
    subu $v0, $zero, $v0
    sra $a3, $v1, 12
    mult $a3, $v0
    lhu $v1, 0x24($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lw $v0, 0x40($s2)
    nop
    subu $v0, $zero, $v0
    mult $a3, $v0
    lhu $v1, 0x26($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lw $v0, 0x44($s2)
    nop
    subu $v0, $zero, $v0
    mult $a3, $v0
    ori $s1, $zero, 0x1
    lhu $v1, 0x28($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x7
    bne $s0, $v0, .L801B0D50
     sh $v1, 0x24($sp)
    ori $v0, $zero, 0x2
    j .L801B0D50
     sw $v0, 0x0($s2)
.L801B079C:
    ori $v0, $zero, 0x3
    sw $v0, 0x0($s2)
    ori $v0, $zero, 0x1FB
    jal func_80042BE0
     sw $v0, 0x4($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xC
    jal func_80042BE0
     sw $v0, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B07FC
     addiu $s0, $s2, 0x5C
    addiu $v0, $v1, 0x7
.L801B07FC:
    addu $a0, $s0, $zero
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lh $v1, 0x2C($s2)
    lh $a2, 0x24($s2)
    addiu $v0, $v0, 0x8
    sw $v0, 0x10($s2)
    lh $v0, 0x2E($s2)
    lh $a3, 0x28($s2)
    subu $v1, $v1, $a2
    lh $a2, 0x26($s2)
    addu $a1, $s0, $zero
    sw $zero, 0x18($s2)
    sw $v1, 0x5C($s2)
    lh $v1, 0x30($s2)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x60($s2)
    jal func_80039EC4
     sw $v1, 0x64($s2)
    addiu $a0, $s2, 0x3C
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x30
    addu $a2, $s1, $zero
    jal AngleBetweenVectors
     sw $v0, 0x14($s2)
    addu $s3, $v0, $zero
    addu $a0, $s3, $zero
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x4C
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    addu $a1, $a0, $zero
    sll $v1, $s3, 1
    sra $v0, $s3, 1
    bgez $a0, .L801B08B4
     addu $v1, $v1, $v0
    addiu $a1, $a0, 0x3F
.L801B08B4:
    sra $v0, $a1, 6
    sll $v0, $v0, 6
    subu $v0, $a0, $v0
    addu $v0, $v1, $v0
    jal func_80042BE0
     sw $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08E0
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B08E0:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0900
     nop
    break 7
.L801B0900:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0918
     lui $at, 0x8000
    bne $v1, $at, .L801B0918
     nop
    break 6
.L801B0918:
    mflo $v1
    nop
    sw $v1, 0x58($s2)
    jal func_80042BE0
     sw $v1, 0x48($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0940
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B0940:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    sw $v0, 0x68($s2)
.L801B0950:
    lw $v1, 0x4($s2)
    lw $v0, 0x5C($s2)
    nop
    mult $v1, $v0
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x10($sp)
    lw $v1, 0x4($s2)
    lw $v0, 0x60($s2)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lw $v1, 0x4($s2)
    lw $v0, 0x64($s2)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($sp)
    lhu $v0, 0x24($s2)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x24($s2)
    lhu $v0, 0x26($s2)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x26($s2)
    lhu $v0, 0x28($s2)
    lhu $v1, 0x14($sp)
    lw $a0, 0x48($s2)
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x28($s2)
    lw $v1, 0x8($s2)
    nop
    mult $v0, $v1
    mflo $v0
    lw $v1, 0x4C($s2)
    sra $a3, $v0, 12
    mult $a3, $v1
    lhu $v1, 0x24($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lw $v0, 0x50($s2)
    nop
    mult $a3, $v0
    lhu $v1, 0x26($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lw $v0, 0x54($s2)
    nop
    mult $a3, $v0
    ori $s1, $zero, 0x1
    lhu $v1, 0x28($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x24($sp)
    lw $v0, 0x4($s2)
    lw $v1, 0xC($s2)
    lw $a0, 0x10($s2)
    lw $a1, 0x58($s2)
    addu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    lw $v0, 0x8($s2)
    lw $v1, 0x48($s2)
    addu $v0, $v0, $a0
    sw $v0, 0x8($s2)
    lw $v0, 0x58($s2)
    addu $v1, $v1, $a1
    sw $v1, 0x48($s2)
    lw $v1, 0x68($s2)
    lw $a0, 0x18($s2)
    subu $v0, $v0, $v1
    beq $a0, $zero, .L801B0AB8
     sw $v0, 0x58($s2)
    addiu $v0, $a0, 0x1
    sw $v0, 0x18($s2)
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0D50
     ori $v0, $zero, 0x4
    j .L801B0D50
     sw $v0, 0x0($s2)
.L801B0AB8:
    lh $v0, 0x2C($s2)
    lh $v1, 0x24($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x30($sp)
    lh $v0, 0x2E($s2)
    lh $v1, 0x26($s2)
    addiu $a0, $sp, 0x30
    subu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x30($s2)
    lh $v1, 0x28($s2)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x38($sp)
    lw $v1, 0x6C($s2)
    addu $s3, $v0, $zero
    slt $v1, $s3, $v1
    bne $v1, $zero, .L801B0B20
     nop
    lw $v0, 0x14($s2)
    nop
    slt $v0, $v0, $s3
    beq $v0, $zero, .L801B0C14
     nop
.L801B0B20:
    lui $v0, %hi(laser_skill_arrivals)
    lhu $v0, %lo(laser_skill_arrivals)($v0)
    lui $v1, %hi(laser_skill_extra_passes)
    lh $v1, %lo(laser_skill_extra_passes)($v1)
    addiu $v0, $v0, 0x1
    slti $v1, $v1, 0x4
    lui $at, %hi(laser_skill_arrivals)
    sh $v0, %lo(laser_skill_arrivals)($at)
    beq $v1, $zero, .L801B0BF0
     ori $v0, $zero, 0x4
    lui $v1, %hi(laser_skill_target)
    lw $v1, %lo(laser_skill_target)($v1)
    lui $v0, %hi(laser_skill_attacker)
    lw $v0, %lo(laser_skill_attacker)($v0)
    nop
    bne $v1, $v0, .L801B0B94
     nop
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L801B0B7C
     nop
    addiu $v0, $a0, 0x3
.L801B0B7C:
    sra $a3, $v0, 2
    sll $v0, $a3, 2
    lui $at, %hi(laser_skill_extra_passes)
    sh $zero, %lo(laser_skill_extra_passes)($at)
    j .L801B0BB8
     subu $a3, $a0, $v0
.L801B0B94:
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L801B0BB0
     sra $a3, $v0, 4
    addiu $v0, $a0, 0xF
    sra $a3, $v0, 4
.L801B0BB0:
    sll $v0, $a3, 4
    subu $a3, $a0, $v0
.L801B0BB8:
    ori $v0, $zero, 0x2
    bne $a3, $v0, .L801B0BF0
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x1
    sw $v0, 0x18($s2)
    lui $v0, %hi(laser_skill_extra_passes)
    lhu $v0, %lo(laser_skill_extra_passes)($v0)
    lw $v1, 0xC($s2)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 1
    lui $at, %hi(laser_skill_extra_passes)
    sh $v0, %lo(laser_skill_extra_passes)($at)
    j .L801B0D50
     sw $v1, 0xC($s2)
.L801B0BF0:
    sw $v0, 0x0($s2)
    lwl $v0, 0x23($sp)
    lwr $v0, 0x20($sp)
    lwl $v1, 0x27($sp)
    lwr $v1, 0x24($sp)
    swl $v0, 0x37($s2)
    swr $v0, 0x34($s2)
    swl $v1, 0x3B($s2)
    swr $v1, 0x38($s2)
.L801B0C14:
    j .L801B0D50
     sw $s3, 0x14($s2)
.L801B0C1C:
    ori $v0, $zero, 0x5
    sw $v0, 0x0($s2)
    sll $v0, $s0, 16
    lw $v1, 0x18($s2)
    sra $v0, $v0, 16
    bne $v1, $zero, .L801B0D04
     sw $v0, 0x4($s2)
    lui $a0, %hi(DrawLaserSkillFlash)
    addiu $a0, $a0, %lo(DrawLaserSkillFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x37($s2)
    lwr $v1, 0x34($s2)
    lwl $a0, 0x3B($s2)
    lwr $a0, 0x38($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lui $v1, 0x1B4E
    lh $a2, 0x32($s2)
    ori $v1, $v1, 0x81B5
    sll $a2, $a2, 12
    mult $a2, $v1
    lui $a3, 0x5555
    ori $a3, $a3, 0x5556
    lui $a1, %hi(laser_skill_arrivals)
    lhu $a1, %lo(laser_skill_arrivals)($a1)
    mfhi $v1
    sll $a1, $a1, 16
    sra $a0, $a1, 16
    mult $a0, $a3
    sra $a2, $a2, 31
    sra $a1, $a1, 31
    sra $v1, $v1, 5
    subu $v1, $v1, $a2
    addiu $a2, $v0, 0x4
    sh $v1, 0xC($v0)
    mfhi $v1
    subu $v1, $v1, $a1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B0D04
     nop
    jal GetSoundPan
     addu $a0, $a2, $zero
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
.L801B0D04:
    lw $a3, 0x74($s2)
    nop
    sll $v0, $a3, 3
    addiu $a3, $a3, 0x1
    addu $v0, $s2, $v0
    sh $zero, 0x7E($v0)
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0D2C
     nop
    addu $a3, $zero, $zero
.L801B0D2C:
    lw $v0, 0x70($s2)
    nop
    bne $a3, $v0, .L801B0D40
     ori $v0, $zero, 0x6
    sw $v0, 0x0($s2)
.L801B0D40:
    j .L801B0D50
     sw $a3, 0x74($s2)
.L801B0D48:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0D50:
    beq $s1, $zero, .L801B0DD4
     addu $a0, $s4, $zero
    lw $s3, 0x70($s2)
    lw $a3, 0x74($s2)
    sll $v0, $s3, 3
    addu $v0, $v0, $s2
    lwl $v1, 0x23($sp)
    lwr $v1, 0x20($sp)
    lwl $a0, 0x27($sp)
    lwr $a0, 0x24($sp)
    swl $v1, 0x7B($v0)
    swr $v1, 0x78($v0)
    swl $a0, 0x7F($v0)
    swr $a0, 0x7C($v0)
    addiu $s3, $s3, 0x1
    ori $v1, $zero, 0x1
    sh $v1, 0x7E($v0)
    slti $v0, $s3, 0x18
    bne $v0, $zero, .L801B0DA4
     nop
    addu $s3, $zero, $zero
.L801B0DA4:
    bne $s3, $a3, .L801B0DC8
     sll $v0, $s3, 3
    addu $v0, $s2, $v0
    sh $zero, 0x7E($v0)
    addiu $a3, $s3, 0x1
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0DC8
     nop
    addu $a3, $zero, $zero
.L801B0DC8:
    sw $s3, 0x70($s2)
    sw $a3, 0x74($s2)
    addu $a0, $s4, $zero
.L801B0DD4:
    ori $a1, $zero, 0xC
    addu $a2, $zero, $zero
    lw $s0, 0x74($s2)
    addu $s1, $zero, $zero
    sll $v0, $s0, 3
    addu $v0, $v0, $s2
    lwl $v1, 0x7B($v0)
    lwr $v1, 0x78($v0)
    lwl $a3, 0x7F($v0)
    lwr $a3, 0x7C($v0)
    swl $v1, %lo(D_1F80003B)($s4)
    swr $v1, %lo(D_1F800038)($s4)
    swl $a3, %lo(D_1F80003F)($s4)
    swr $a3, %lo(D_1F80003C)($s4)
    lwl $v0, %lo(D_1F80003B)($s4)
    lwr $v0, %lo(D_1F800038)($s4)
    lwl $v1, %lo(D_1F80003F)($s4)
    lwr $v1, %lo(D_1F80003C)($s4)
    swl $v0, %lo(D_1F800033)($s4)
    swr $v0, %lo(D_1F800030)($s4)
    swl $v1, %lo(D_1F800037)($s4)
    swr $v1, %lo(D_1F800034)($s4)
    addu $s3, $s0, $zero
    lhu $v0, %lo(D_1F800030)($s4)
    ori $v1, $zero, 0x10
    sw $v1, %lo(D_1F800068)($s4)
    sw $v1, %lo(D_1F800064)($s4)
    lhu $v1, %lo(D_1F800034)($s4)
    addiu $v0, $v0, -0x64
    sh $v0, %lo(D_1F800030)($s4)
    lhu $v0, %lo(D_1F800032)($s4)
    addiu $v1, $v1, -0x64
    sh $v1, %lo(D_1F800034)($s4)
    addiu $v0, $v0, -0x64
    jal PlaceLaserSkillTrailSection
     sh $v0, %lo(D_1F800032)($s4)
.L801B0E64:
    slti $v0, $s3, 0x18
    bne $v0, $zero, .L801B0E78
     addiu $a3, $s3, 0x1
    addu $s3, $zero, $zero
    addiu $a3, $s3, 0x1
.L801B0E78:
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0E8C
     sll $v0, $a3, 3
    addu $a3, $zero, $zero
    sll $v0, $a3, 3
.L801B0E8C:
    addu $v0, $s2, $v0
    lh $v0, 0x7E($v0)
    nop
    beq $v0, $zero, .L801B0EA8
     addiu $s3, $s3, 0x1
    j .L801B0E64
     addiu $s1, $s1, 0x1
.L801B0EA8:
    addu $s3, $s0, $zero
    ori $s0, $zero, 0x1
.L801B0EB0:
    slti $v0, $s3, 0x18
    bne $v0, $zero, .L801B0EC4
     addiu $a3, $s3, 0x1
    addu $s3, $zero, $zero
    addiu $a3, $s3, 0x1
.L801B0EC4:
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0ED8
     sll $v0, $a3, 3
    addu $a3, $zero, $zero
    sll $v0, $a3, 3
.L801B0ED8:
    addu $a3, $s2, $v0
    lh $v0, 0x7E($a3)
    nop
    beq $v0, $zero, .L801B0FE0
     sll $v0, $s3, 3
    addu $v0, $v0, $s2
    lwl $v1, 0x7B($v0)
    lwr $v1, 0x78($v0)
    lwl $a0, 0x7F($v0)
    lwr $a0, 0x7C($v0)
    swl $v1, %lo(D_1F800033)($s4)
    swr $v1, %lo(D_1F800030)($s4)
    swl $a0, %lo(D_1F800037)($s4)
    swr $a0, %lo(D_1F800034)($s4)
    lwl $v0, 0x7B($a3)
    lwr $v0, 0x78($a3)
    lwl $v1, 0x7F($a3)
    lwr $v1, 0x7C($a3)
    swl $v0, %lo(D_1F80003B)($s4)
    swr $v0, %lo(D_1F800038)($s4)
    swl $v1, %lo(D_1F80003F)($s4)
    swr $v1, %lo(D_1F80003C)($s4)
    addu $a0, $zero, $zero
    addu $v1, $s4, $zero
.L801B0F38:
    lw $v0, 0x40($v1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x50($v1)
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L801B0F38
     addiu $v1, $v1, 0x4
    addu $a0, $s4, $zero
    ori $a1, $zero, 0x30
    lw $v0, %lo(D_1F800008)($s4)
    lw $v1, %lo(D_1F800068)($s4)
    addu $a2, $zero, $zero
    sw $v0, %lo(D_1F800060)($s4)
    jal PlaceLaserSkillTrailSection
     sw $v1, %lo(D_1F80006C)($s4)
    addu $a0, $s4, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal DrawLaserSkillTrailPiece
     addu $a3, $zero, $zero
    bne $s0, $s1, .L801B0FD4
     addu $a0, $zero, $zero
    addu $v1, $s4, $zero
.L801B0F90:
    lw $v0, 0x40($v1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x50($v1)
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L801B0F90
     addiu $v1, $v1, 0x4
    addu $a0, $s4, $zero
    ori $a1, $zero, 0x1A
    lw $v0, %lo(D_1F800008)($s4)
    ori $a2, $zero, 0x1
    jal PlaceLaserSkillTrailSection
     sw $v0, %lo(D_1F800060)($s4)
    addu $a0, $s4, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal DrawLaserSkillTrailPiece
     ori $a3, $zero, 0x1
.L801B0FD4:
    addiu $s3, $s3, 0x1
    j .L801B0EB0
     addiu $s0, $s0, 0x1
.L801B0FE0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1004
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B1004:
    lw $ra, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @table m_reazer 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B063C
    .word .L801B0674
    .word .L801B079C
    .word .L801B0950
    .word .L801B0C1C
    .word .L801B0D04
    .word .L801B0D48

# @routine m_reazer 801B17F8 LaunchLaserSkillBeams
# WHAT IT DOES: Launches the twelve beams and waits for the end.
# HOW: A table gives each beam its frame. A beam gets a random goal inside the target, the way there, and a random direction across that way to swing
#      in; its trail is emptied. When 8 beams have arrived a count begins: the target is hit at 15 and the task ends at 20.
# Entry: nothing; the running task holds the target's place, its size in step.vx and in valueC how many beams have left. Exit: the beams.
.section .text.LaunchLaserSkillBeams, "ax", @progbits
.globl LaunchLaserSkillBeams
LaunchLaserSkillBeams:
    addiu $sp, $sp, -0xC8
    sw $ra, 0xC4($sp)
    sw $fp, 0xC0($sp)
    sw $s7, 0xBC($sp)
    sw $s6, 0xB8($sp)
    sw $s5, 0xB4($sp)
    sw $s4, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s2, 0xA8($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    lui $a2, %hi(D_801B001C)
    addiu $a2, $a2, %lo(D_801B001C)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    lwl $a1, 0xB($a2)
    lwr $a1, 0x8($a2)
    swl $v1, 0x53($sp)
    swr $v1, 0x50($sp)
    swl $a0, 0x57($sp)
    swr $a0, 0x54($sp)
    swl $a1, 0x5B($sp)
    swr $a1, 0x58($sp)
    lwl $v1, 0xF($a2)
    lwr $v1, 0xC($a2)
    lwl $a0, 0x13($a2)
    lwr $a0, 0x10($a2)
    lwl $a1, 0x17($a2)
    lwr $a1, 0x14($a2)
    swl $v1, 0x5F($sp)
    swr $v1, 0x5C($sp)
    swl $a0, 0x63($sp)
    swr $a0, 0x60($sp)
    swl $a1, 0x67($sp)
    swr $a1, 0x64($sp)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1D20
     addu $s5, $v0, $v1
    lh $v0, 0x14($s5)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B1CA0
     nop
    addiu $s6, $sp, 0x20
    lui $fp, %hi(D_801D26D0)
    addiu $fp, $fp, %lo(D_801D26D0)
    sw $zero, 0x88($sp)
    lh $s4, 0xC($s5)
    addiu $s7, $sp, 0x10
    sw $s7, 0x98($sp)
    sll $s3, $s4, 1
.L801B18E4:
    lw $t1, 0x98($sp)
    lh $v1, 0x2($s5)
    lh $v0, 0x40($t1)
    nop
    bne $v1, $v0, .L801B1C84
     addiu $t1, $t1, 0x2
    sra $s2, $s4, 1
    mult $s2, $s2
    lh $s0, 0x14($s5)
    lui $a0, %hi(FlyLaserSkillBeam)
    addiu $a0, $a0, %lo(FlyLaserSkillBeam)
    addiu $v0, $s0, 0x1
    mflo $s2
    jal StartEffectTask
     sh $v0, 0x14($s5)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    subu $v0, $v0, $s0
    sll $s1, $v0, 3
    addu $v0, $s1, $fp
    lui $at, %hi(laser_skill_beams)
    addiu $at, $at, %lo(laser_skill_beams)
    addu $at, $at, $s1
    sw $zero, 0x0($at)
    lui $a2, %hi(laser_skill_start)
    addiu $a2, $a2, %lo(laser_skill_start)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addiu $v1, $fp, -0x24
    addu $v1, $s1, $v1
    lwl $v0, 0x7($s5)
    lwr $v0, 0x4($s5)
    lwl $a0, 0xB($s5)
    lwr $a0, 0x8($s5)
    swl $v0, 0x37($v1)
    swr $v0, 0x34($v1)
    swl $a0, 0x3B($v1)
    swr $a0, 0x38($v1)
    addiu $v0, $fp, 0x8
    addu $v0, $s1, $v0
    lwl $a0, 0x37($v1)
    lwr $a0, 0x34($v1)
    lwl $a1, 0x3B($v1)
    lwr $a1, 0x38($v1)
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B19EC
     nop
    break 7
.L801B19EC:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1A04
     lui $at, 0x8000
    bne $v0, $at, .L801B1A04
     nop
    break 6
.L801B1A04:
    mfhi $v1
    lui $at, %hi(D_801D26D8)
    addiu $at, $at, %lo(D_801D26D8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D26D8)
    addiu $at, $at, %lo(D_801D26D8)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1A48
     nop
    break 7
.L801B1A48:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1A60
     lui $at, 0x8000
    bne $v0, $at, .L801B1A60
     nop
    break 6
.L801B1A60:
    mfhi $v1
    lui $at, %hi(D_801D26DA)
    addiu $at, $at, %lo(D_801D26DA)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D26DA)
    addiu $at, $at, %lo(D_801D26DA)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1AA4
     nop
    break 7
.L801B1AA4:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1ABC
     lui $at, 0x8000
    bne $v0, $at, .L801B1ABC
     nop
    break 6
.L801B1ABC:
    mfhi $v1
    lui $at, %hi(D_801D26DC)
    addiu $at, $at, %lo(D_801D26DC)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801D26DE)
    addiu $at, $at, %lo(D_801D26DE)
    addu $at, $at, $s1
    sh $s4, 0x0($at)
    lui $at, %hi(D_801D2718)
    addiu $at, $at, %lo(D_801D2718)
    addu $at, $at, $s1
    sw $s2, 0x0($at)
    lui $at, %hi(D_801D271C)
    addiu $at, $at, %lo(D_801D271C)
    addu $at, $at, $s1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801D2720)
    addiu $at, $at, %lo(D_801D2720)
    addu $at, $at, $s1
    sw $zero, 0x0($at)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D26DC)
    addiu $at, $at, %lo(D_801D26DC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B40
     addu $a0, $s7, $zero
    addiu $v0, $v1, 0xFFF
.L801B1B40:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    subu $s2, $v1, $v0
    lui $at, %hi(D_801D26D8)
    addiu $at, $at, %lo(D_801D26D8)
    addu $at, $at, $s1
    lh $a3, 0x0($at)
    lui $v0, %hi(laser_skill_start)
    lh $v0, %lo(laser_skill_start)($v0)
    addu $a1, $s7, $zero
    subu $a3, $a3, $v0
    sw $a3, 0x10($sp)
    lui $at, %hi(D_801D26DA)
    addiu $at, $at, %lo(D_801D26DA)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    lui $v0, %hi(D_801D2696)
    lh $v0, %lo(D_801D2696)($v0)
    lui $t0, %hi(D_801D2698)
    lh $t0, %lo(D_801D2698)($t0)
    subu $v1, $v1, $v0
    addu $v0, $a3, $v1
    sw $v1, 0x14($sp)
    lui $at, %hi(D_801D26DC)
    addiu $at, $at, %lo(D_801D26DC)
    addu $at, $at, $s1
    lh $a2, 0x0($at)
    subu $v1, $zero, $v1
    sw $v0, 0x28($sp)
    subu $a2, $a2, $t0
    subu $v1, $v1, $a2
    subu $a3, $a3, $a2
    sw $a2, 0x18($sp)
    sw $v1, 0x20($sp)
    jal func_80039EC4
     sw $a3, 0x24($sp)
    addu $a0, $s6, $zero
    jal func_80039EC4
     addu $a1, $s6, $zero
    addu $a0, $s2, $zero
    addiu $s0, $sp, 0x68
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s7, $zero
    addu $a0, $s0, $zero
    addu $a1, $s6, $zero
    jal ApplyMatrixLV
     addu $a2, $s6, $zero
    addiu $v0, $fp, 0x18
    addu $v0, $s1, $v0
    lw $v1, 0x10($sp)
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    lw $a2, 0x1C($sp)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lui $t1, %hi(D_801D26F8)
    addiu $t1, $t1, %lo(D_801D26F8)
    addu $v0, $s1, $t1
    lw $v1, 0x20($sp)
    lw $a0, 0x24($sp)
    lw $a1, 0x28($sp)
    lw $a2, 0x2C($sp)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    ori $s2, $zero, 0x17
    addiu $v0, $s1, 0xB8
.L801B1C5C:
    lui $at, %hi(D_801D272A)
    addiu $at, $at, %lo(D_801D272A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $s2, $s2, -0x1
    bgez $s2, .L801B1C5C
     addiu $v0, $v0, -0x8
    lw $t1, 0x98($sp)
    nop
    addiu $t1, $t1, 0x2
.L801B1C84:
    sw $t1, 0x98($sp)
    lw $t1, 0x88($sp)
    nop
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0xC
    bne $v0, $zero, .L801B18E4
     sw $t1, 0x88($sp)
.L801B1CA0:
    lui $v0, %hi(laser_skill_arrivals)
    lh $v0, %lo(laser_skill_arrivals)($v0)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B1CF4
     ori $v0, $zero, 0xF
    lui $v1, %hi(laser_skill_end_timer)
    lw $v1, %lo(laser_skill_end_timer)($v1)
    nop
    bne $v1, $v0, .L801B1CDC
     nop
    lui $a0, %hi(laser_skill_target)
    lw $a0, %lo(laser_skill_target)($a0)
    jal ShowTargetHit
     nop
.L801B1CDC:
    lui $v0, %hi(laser_skill_end_timer)
    lw $v0, %lo(laser_skill_end_timer)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(laser_skill_end_timer)
    sw $v0, %lo(laser_skill_end_timer)($at)
.L801B1CF4:
    lui $v0, %hi(laser_skill_end_timer)
    lw $v0, %lo(laser_skill_end_timer)($v0)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B1D10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1D10:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B1D20:
    lw $ra, 0xC4($sp)
    lw $fp, 0xC0($sp)
    lw $s7, 0xBC($sp)
    lw $s6, 0xB8($sp)
    lw $s5, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xC8
    jr $ra
     nop

# @routine m_reazer 801B1D54 SetUpLaserSkill
# WHAT IT DOES: Sets the enemy skill Laser up.
# HOW: Starts the task that launches the beams with the target's place and size, and keeps the attacker's place and size. Both sizes have a limit.
#      The task ends at once.
# Entry: nothing; target and attacker are in globals. Exit: the start of the beams and how far they go out there.
.section .text.SetUpLaserSkill, "ax", @progbits
.globl SetUpLaserSkill
SetUpLaserSkill:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(LaunchLaserSkillBeams)
    addiu $a0, $a0, %lo(LaunchLaserSkillBeams)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(laser_skill_target)
    lw $a0, %lo(laser_skill_target)($a0)
    addu $s0, $v0, $s0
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
    lui $a0, %hi(laser_skill_target)
    lw $a0, %lo(laser_skill_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xAA
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B1E2C
     nop
    ori $v1, $zero, 0x4F2
.L801B1E2C:
    lui $a0, %hi(laser_skill_attacker)
    lw $a0, %lo(laser_skill_attacker)($a0)
    sh $v1, 0xC($s0)
    sh $zero, 0x14($s0)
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
    lui $a2, %hi(laser_skill_start)
    addiu $a2, $a2, %lo(laser_skill_start)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(laser_skill_attacker)
    lw $a0, %lo(laser_skill_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x12C
    lui $at, %hi(laser_skill_start_radius)
    sh $v0, %lo(laser_skill_start_radius)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B1EDC
     ori $v0, $zero, 0x76C
    lui $at, %hi(laser_skill_start_radius)
    sh $v0, %lo(laser_skill_start_radius)($at)
.L801B1EDC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_reazer 801B1EF0 SwapLaserSkillPacketBuffer
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: One buffer for each of the two pictures. It ends when no other task is left. Something is left over here from looking for errors: it writes
#      how many tasks run, and the numbers of the last ones in use, where the battle counts the faces of its models.
# Entry: nothing. Exit: the packet pointer.
.section .text.SwapLaserSkillPacketBuffer, "ax", @progbits
.globl SwapLaserSkillPacketBuffer
SwapLaserSkillPacketBuffer:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(laser_skill_packet_buffer_1)
    addiu $v1, $v1, %lo(laser_skill_packet_buffer_1)
    bne $v0, $zero, .L801B1F10
     nop
    lui $v1, %hi(laser_skill_packet_buffer_0)
    addiu $v1, $v1, %lo(laser_skill_packet_buffer_0)
.L801B1F10:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(laser_skill_packets)
    sw $v1, %lo(laser_skill_packets)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B1F3C
     addiu $v0, $zero, -0x1
    lui $v1, %hi(laser_skill_packet_task)
    lw $v1, %lo(laser_skill_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B1F3C:
    addu $v1, $zero, $zero
    lui $v0, %hi(effect_task_count)
    lhu $v0, %lo(effect_task_count)($v0)
    lui $a0, %hi(effect_task_routines)
    addiu $a0, $a0, %lo(effect_task_routines)
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
.L801B1F58:
    lw $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B1F84
     addiu $a0, $a0, 0x4
    lui $v0, %hi(model_faces_drawn)
    lhu $v0, %lo(model_faces_drawn)($v0)
    nop
    sll $v0, $v0, 8
    or $v0, $v0, $v1
    lui $at, %hi(model_faces_drawn)
    sh $v0, %lo(model_faces_drawn)($at)
.L801B1F84:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B1F58
     nop
    jr $ra
     nop

# @routine m_reazer 801B1F9C BeginLaserSkill
# WHAT IT DOES: Begins the enemy skill Laser.
# HOW: Starts the task that changes the packet buffer, loads the textures, takes the first of the targets, clears the counts, starts the task that
#      sets the effect up and plays the sound.
# Entry: targets, attacker. Exit: target, attacker and the counts in globals.
.section .text.BeginLaserSkill, "ax", @progbits
.globl BeginLaserSkill
BeginLaserSkill:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SwapLaserSkillPacketBuffer)
    addiu $a0, $a0, %lo(SwapLaserSkillPacketBuffer)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(laser_skill_textures)
    addiu $a0, $a0, %lo(laser_skill_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(laser_skill_packet_task)
    sw $v0, %lo(laser_skill_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B2000:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2020
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B2020
     nop
    lui $at, %hi(laser_skill_target)
    sw $v1, %lo(laser_skill_target)($at)
.L801B2020:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2000
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpLaserSkill)
    addiu $a0, $a0, %lo(SetUpLaserSkill)
    lui $at, %hi(laser_skill_attacker)
    sw $s1, %lo(laser_skill_attacker)($at)
    lui $at, %hi(laser_skill_end_timer)
    sw $zero, %lo(laser_skill_end_timer)($at)
    lui $at, %hi(laser_skill_arrivals)
    sh $zero, %lo(laser_skill_arrivals)($at)
    lui $at, %hi(laser_skill_extra_passes)
    sh $zero, %lo(laser_skill_extra_passes)($at)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x62
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
