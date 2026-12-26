# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_angermax 801B06B8 DrawAngermaxWeaponGlow
# WHAT IT DOES: Draws a glow beside the attacker's weapon, for one frame. Nothing in the program starts it.
# HOW: Puts a place into the space of the weapon, relative to the camera, and turns a square at random there. It is lighter when the task's state is
#      0.
# Entry: nothing; the running task's state gives the light. Exit: the packet pointer moves on when the square can be seen.
.section .text.DrawAngermaxWeaponGlow, "ax", @progbits
.globl DrawAngermaxWeaponGlow
DrawAngermaxWeaponGlow:
    addiu $sp, $sp, -0x60
    sw $s1, 0x54($sp)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    lui $a1, %hi(angermax_attacker)
    lw $a1, %lo(angermax_attacker)($a1)
    lui $a2, %hi(angermax_glow_work)
    lw $a2, %lo(angermax_glow_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sll $a1, $a1, 6
    addu $a1, $a1, $v0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a2, $a2, 0x8
    sll $v0, $v0, 5
    jal MakeMatrixRelative
     addu $s2, $v0, $v1
    lui $a2, %hi(angermax_glow_work)
    lw $a2, %lo(angermax_glow_work)($a2)
    lui $a1, %hi(angermax_glow_place)
    addiu $a1, $a1, %lo(angermax_glow_place)
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x8
    jal func_80042DA8
     nop
    lui $v1, %hi(D_801BDE2E)
    addiu $v1, $v1, %lo(D_801BDE2E)
    addiu $a0, $v1, -0x2
    lui $s0, %hi(angermax_glow_matrix)
    addiu $s0, $s0, %lo(angermax_glow_matrix)
    addu $a1, $s0, $zero
    andi $v0, $v0, 0x3FF
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $v1, %hi(angermax_glow_work)
    lw $v1, %lo(angermax_glow_work)($v1)
    addu $a0, $s1, $zero
    lh $v0, 0x0($v1)
    lw $a2, 0x1C($v1)
    addu $a1, $s0, $zero
    addu $v0, $v0, $a2
    lui $at, %hi(D_801BDE20)
    sw $v0, %lo(D_801BDE20)($at)
    lh $v0, 0x4($v1)
    lw $v1, 0x24($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801BDE28)
    sw $v0, %lo(D_801BDE28)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x28
    jal SetRotMatrix
     addiu $a0, $sp, 0x28
    jal SetTransMatrix
     addiu $a0, $sp, 0x28
    lui $a0, %hi(angermax_glow_corner_0)
    addiu $a0, $a0, %lo(angermax_glow_corner_0)
    lui $a1, %hi(angermax_glow_corner_1)
    addiu $a1, $a1, %lo(angermax_glow_corner_1)
    lui $a2, %hi(angermax_glow_corner_2)
    addiu $a2, $a2, %lo(angermax_glow_corner_2)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    lui $a3, %hi(angermax_glow_corner_3)
    addiu $a3, $a3, %lo(angermax_glow_corner_3)
    sw $v0, 0x24($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B089C
     lui $v0, 0x900
    sw $v0, 0x0($s0)
    lh $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B0834
     lui $v0, 0x2E80
    j .L801B083C
     ori $v0, $v0, 0x8080
.L801B0834:
    lui $v0, 0x2E20
    ori $v0, $v0, 0x2020
.L801B083C:
    sw $v0, 0x4($s0)
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x78C7
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x3A
    sh $v0, 0x16($s0)
    addiu $v0, $zero, -0x4000
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0x3FC1
    sh $v0, 0x14($s0)
    addiu $v0, $zero, -0x100
    sh $v0, 0x1C($s0)
    addiu $v0, $zero, -0xC1
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sh $v0, 0x24($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B089C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_angermax 801B08C0 DrawAngermaxMuzzleFlash
# WHAT IT DOES: Draws the fire at the weapon for one frame.
# HOW: Two models, each with a matrix of its own that is put into the space of the weapon.
# Entry: nothing. Exit: the packet pointer moves on; the task ends.
.section .text.DrawAngermaxMuzzleFlash, "ax", @progbits
.globl DrawAngermaxMuzzleFlash
DrawAngermaxMuzzleFlash:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(angermax_attacker)
    lw $a0, %lo(angermax_attacker)($a0)
    lui $a2, %hi(angermax_muzzle_work)
    lw $a2, %lo(angermax_muzzle_work)($a2)
    lui $a1, %hi(angermax_muzzle_matrix_a)
    addiu $a1, $a1, %lo(angermax_muzzle_matrix_a)
    sw $s1, 0x14($sp)
    lui $s1, %hi(actorWeapons)
    addiu $s1, $s1, %lo(actorWeapons)
    sw $s0, 0x10($sp)
    lui $s0, %hi(current_effect_task)
    lh $s0, %lo(current_effect_task)($s0)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $a0, $a0, 6
    addu $a0, $a0, $s1
    sll $s0, $s0, 5
    jal CompMatrix
     addu $s0, $s0, $v0
    lui $a0, %hi(angermax_muzzle_work)
    lw $a0, %lo(angermax_muzzle_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(angermax_muzzle_work)
    lw $a0, %lo(angermax_muzzle_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(angermax_muzzle_request_a)
    addiu $a0, $a0, %lo(angermax_muzzle_request_a)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(angermax_packet)
    lw $a3, %lo(angermax_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a2, %hi(angermax_muzzle_work)
    lw $a2, %lo(angermax_muzzle_work)($a2)
    lui $a0, %hi(angermax_attacker)
    lw $a0, %lo(angermax_attacker)($a0)
    lui $a1, %hi(angermax_muzzle_matrix_b)
    addiu $a1, $a1, %lo(angermax_muzzle_matrix_b)
    lui $at, %hi(angermax_packet)
    sw $v0, %lo(angermax_packet)($at)
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $s1
    lui $a0, %hi(angermax_muzzle_work)
    lw $a0, %lo(angermax_muzzle_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(angermax_muzzle_work)
    lw $a0, %lo(angermax_muzzle_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(angermax_muzzle_request_b)
    addiu $a0, $a0, %lo(angermax_muzzle_request_b)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(angermax_packet)
    lw $a3, %lo(angermax_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(angermax_packet)
    sw $v0, %lo(angermax_packet)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_angermax 801B09F0 RunAngermax
# WHAT IT DOES: Runs the attack: one shot after the other at the targets of a list.
# HOW: A table gives the frame of each shot. A shot plays its sound from the target's side, lights the weapon, starts the
#      hit and sends the battle the message that it hit. The value 255 in the list ends the attack.
# Entry: nothing; the running task counts frames and shots. Exit: nothing.
.section .text.RunAngermax, "ax", @progbits
.globl RunAngermax
RunAngermax:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0B78
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0A78
     nop
    lui $v1, %hi(angermax_attacker)
    lw $v1, %lo(angermax_attacker)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x111
.L801B0A78:
    lh $a0, 0x0($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 1
    lui $at, %hi(angermax_shot_frames)
    addiu $at, $at, %lo(angermax_shot_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B0B68
     ori $v0, $zero, 0xFF
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(angermax_shot_target)
    sw $v1, %lo(angermax_shot_target)($at)
    beq $v1, $v0, .L801B0B54
     ori $a0, $zero, 0x28
    lui $a0, %hi(DrawAngermaxMuzzleFlash)
    addiu $a0, $a0, %lo(DrawAngermaxMuzzleFlash)
    jal StartEffectTask
     nop
    lui $a0, %hi(angermax_shot_target)
    lw $a0, %lo(angermax_shot_target)($a0)
    jal StartAngermaxBurst
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $v1, %hi(angermax_shot_target)
    lhu $v1, %lo(angermax_shot_target)($v1)
    lui $a1, %hi(angermax_shot_target)
    lw $a1, %lo(angermax_shot_target)($a1)
    sh $v1, 0x0($v0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $v1, %hi(D_80151A4C)
    addiu $v1, $v1, %lo(D_80151A4C)
    lhu $a1, 0x0($s0)
    addu $a0, $a0, $v1
    addiu $v1, $a1, 0x1
    sh $v1, 0x0($s0)
    jal GetSoundPan
     sh $a1, 0x10($v0)
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xF
    j .L801B0B68
     nop
.L801B0B54:
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     addu $a2, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0B68:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0B78:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_angermax 801B0BEC StartAngermax
# WHAT IT DOES: Starts the limit break Angermax.
# HOW: Sends the pictures to the texture memory and starts the task for the drawing memory and the one for the course.
# Entry: the targets as bits, the attacker's number. Exit: both are kept.
.section .text.StartAngermax, "ax", @progbits
.globl StartAngermax
StartAngermax:
    addiu $sp, $sp, -0x18
    lui $at, %hi(angermax_targets)
    sw $a0, %lo(angermax_targets)($at)
    lui $a0, %hi(angermax_textures)
    addiu $a0, $a0, %lo(angermax_textures)
    lui $at, %hi(angermax_attacker)
    sw $a1, %lo(angermax_attacker)($at)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x10($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(AngermaxPacketBufferTask)
    addiu $a0, $a0, %lo(AngermaxPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunAngermax)
    addiu $a0, $a0, %lo(RunAngermax)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
