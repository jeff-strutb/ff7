# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shield 801B00E0 RunArmShotFlash
# WHAT IT DOES: Flashes the screen and shakes the camera as the shot hits.
# HOW: The colour goes down in each frame, and the camera moves up and down by less each time. The task ends after 4 frames.
# Entry: the running task. Exit: nothing.
.section .text.RunArmShotFlash, "ax", @progbits
.globl RunArmShotFlash
RunArmShotFlash:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(arm_shot_flash_level)
    lh $a1, %lo(arm_shot_flash_level)($a1)
    addu $a0, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sll $a1, $a1, 4
    jal AddScreenColour
     addu $a2, $a1, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B01C4
     ori $a2, $zero, 0x4
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    subu $a1, $a2, $a0
    srl $v0, $v0, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    subu $v1, $v1, $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    mult $a1, $v0
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    lhu $v0, 0x0($a0)
    mflo $v1
    addu $v0, $v0, $v1
    lui $v1, %hi(arm_shot_flash_level)
    lhu $v1, %lo(arm_shot_flash_level)($v1)
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x2
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(arm_shot_flash_level)
    sh $v1, %lo(arm_shot_flash_level)($at)
    bne $v0, $a2, .L801B01C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shield 801B0490 RunArmShot
# WHAT IT DOES: Runs one attack: the shots leave the arms and hit the target.
# HOW: Each shot flies from its arm to the target's place in as many frames as arm_shot_flight_frames says. The hit is shown as they arrive.
# Entry: the running task: in step the target's place, the target and the attacker. Exit: nothing.
.section .text.RunArmShot, "ax", @progbits
.globl RunArmShot
RunArmShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s3, 0x44($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B07C8
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0750
     nop
    lui $s4, %hi(MoveArmShot)
    addiu $s4, $s4, %lo(MoveArmShot)
    jal StartEffectTask
     addu $a0, $s4, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $a0, 0x1E($s2)
    addiu $s0, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $v0, 0xC($s2)
    lh $v1, 0x4($s1)
    lui $a0, %hi(arm_shot_flight_frames)
    lh $a0, %lo(arm_shot_flight_frames)($a0)
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0558
     nop
    break 7
.L801B0558:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0570
     lui $at, 0x8000
    bne $v0, $at, .L801B0570
     nop
    break 6
.L801B0570:
    mflo $v0
    lh $v1, 0x6($s1)
    sh $v0, 0xC($s1)
    lh $v0, 0xE($s2)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0598
     nop
    break 7
.L801B0598:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B05B0
     lui $at, 0x8000
    bne $v0, $at, .L801B05B0
     nop
    break 6
.L801B05B0:
    mflo $v0
    nop
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a0
    bne $a0, $zero, .L801B05DC
     nop
    break 7
.L801B05DC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B05F4
     lui $at, 0x8000
    bne $v1, $at, .L801B05F4
     nop
    break 6
.L801B05F4:
    mflo $v1
    ori $a1, $zero, 0x27
    addu $a2, $zero, $zero
    sh $zero, 0x16($s1)
    addu $a0, $s0, $zero
    jal StartHitMarkAt
     sh $v1, 0x10($s1)
    lui $v1, %hi(arm_shot_double)
    lh $v1, %lo(arm_shot_double)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0750
     nop
    jal StartEffectTask
     addu $a0, $s4, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $a0, 0x1E($s2)
    addiu $s0, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D12)
    addiu $at, $at, %lo(D_80151D12)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $v0, 0xC($s2)
    lh $v1, 0x4($s1)
    lui $a0, %hi(arm_shot_flight_frames)
    lh $a0, %lo(arm_shot_flight_frames)($a0)
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0694
     nop
    break 7
.L801B0694:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B06AC
     lui $at, 0x8000
    bne $v0, $at, .L801B06AC
     nop
    break 6
.L801B06AC:
    mflo $v0
    lh $v1, 0x6($s1)
    sh $v0, 0xC($s1)
    lh $v0, 0xE($s2)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B06D4
     nop
    break 7
.L801B06D4:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B06EC
     lui $at, 0x8000
    bne $v0, $at, .L801B06EC
     nop
    break 6
.L801B06EC:
    mflo $v0
    nop
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a0
    bne $a0, $zero, .L801B0718
     nop
    break 7
.L801B0718:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0730
     lui $at, 0x8000
    bne $v1, $at, .L801B0730
     nop
    break 6
.L801B0730:
    mflo $v1
    ori $a1, $zero, 0x27
    addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    sh $v0, 0x16($s1)
    jal StartHitMarkAt
     sh $v1, 0x10($s1)
.L801B0750:
    lh $v1, 0x2($s2)
    lui $v0, %hi(arm_shot_flight_frames)
    lh $v0, %lo(arm_shot_flight_frames)($v0)
    nop
    bne $v1, $v0, .L801B07A4
     nop
    lui $a0, %hi(RunArmShotFlash)
    addiu $a0, $a0, %lo(RunArmShotFlash)
    jal StartEffectTask
     nop
    ori $a1, $zero, 0x46
    lh $a0, 0x1C($s2)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x14
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B07A4:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07C8:
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_shield 801B0880 StartArmShotOnTargets
# WHAT IT DOES: Starts the attack on every target.
# HOW: Starts the task that changes the packet buffers, then one attack for each target, 4 frames apart, and the sound.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartArmShotOnTargets, "ax", @progbits
.globl StartArmShotOnTargets
StartArmShotOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ArmShotPacketBufferTask)
    addiu $a0, $a0, %lo(ArmShotPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartArmShotOnTarget)
    addiu $a3, $a3, %lo(StartArmShotOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x142
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
