# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kien 801B006C PlaceKiengiriPicture
# WHAT IT DOES: Sets the matrix for a picture that has a place, a turn and a size of its own.
# HOW: The place goes through the camera's matrix. The size, the camera's turn and the picture's turn are multiplied one after the other.
# Entry: the place, the turn, the size. Exit: the matrix, which the geometry processor holds too.
.section .text.PlaceKiengiriPicture, "ax", @progbits
.globl PlaceKiengiriPicture
PlaceKiengiriPicture:
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x30($sp)
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x38($sp)
    sw $s1, 0x2C($sp)
    sw $a1, 0x44($sp)
    jal SetRotMatrix
     sw $a2, 0x48($sp)
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addu $a0, $s0, $zero
    lui $s0, %hi(D_801C20A4)
    addiu $s0, $s0, %lo(D_801C20A4)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    addiu $s1, $s0, -0x14
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    lui $at, %hi(D_801C20A0)
    sh $s3, %lo(D_801C20A0)($at)
    lui $at, %hi(D_801C2098)
    sh $s3, %lo(D_801C2098)($at)
    jal MulMatrix
     sh $s3, -0x14($s0)
    addiu $a0, $sp, 0x44
    lui $s0, %hi(kiengiri_picture_own_matrix)
    addiu $s0, $s0, %lo(kiengiri_picture_own_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $v0, $s1, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_kien 801B013C DrawKiengiriFlash
# WHAT IT DOES: Draws the flash at the attacker.
# HOW: A sprite with a turn of its own, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
.section .text.DrawKiengiriFlash, "ax", @progbits
.globl DrawKiengiriFlash
DrawKiengiriFlash:
    addiu $sp, $sp, -0x20
    ori $a3, $zero, 0x1600
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    lhu $v0, 0xC($s0)
    lhu $a1, 0xE($s0)
    lhu $v1, 0x10($s0)
    lhu $a2, 0x12($s0)
    sll $a1, $a1, 16
    or $a1, $v0, $a1
    sll $a2, $a2, 16
    jal PlaceKiengiriPicture
     or $a2, $v1, $a2
    lui $v1, %hi(D_801C20B8)
    addiu $v1, $v1, %lo(D_801C20B8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(kiengiri_packet_pointer)
    lw $a3, %lo(kiengiri_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kiengiri_packet_pointer)
    sw $v0, %lo(kiengiri_packet_pointer)($at)
    bne $v1, $zero, .L801B0200
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(kiengiri_flash_animation)
    lw $v1, %lo(kiengiri_flash_animation)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0200
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0200:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kien 801B0308 DrawKiengiriBlade
# WHAT IT DOES: Draws the blade on its way.
# HOW: In twelve frames it tips over by a quarter of a circle and grows to a size that follows the attacker's body, turning all the time. After
#      that it fades out, and it ends in frame 18.
# Entry: nothing; the running task holds place and step, the direction in stepD and the attacker's number in stepC. Exit: the packet pointer moves
#        on. It is declared to give a value back, but gives none.
.section .text.DrawKiengiriBlade, "ax", @progbits
.globl DrawKiengiriBlade
DrawKiengiriBlade:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0xD
    bne $v0, $zero, .L801B0348
     addiu $a0, $sp, 0x30
    ori $s0, $zero, 0xC
.L801B0348:
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    sll $v1, $s0, 10
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x30($sp)
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0x32($sp)
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    subu $v0, $zero, $v0
    sll $v0, $v0, 9
    jal RotMatrixYXZ
     sh $v0, 0x34($sp)
    lh $a0, 0x16($s1)
    sll $s0, $s0, 8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $s0, $s0, 0x800
    mult $s0, $v0
    mflo $v1
    lui $v0, 0x1B4E
    ori $v0, $v0, 0x81B5
    mult $v1, $v0
    addiu $a1, $sp, 0x38
    addiu $a0, $sp, 0x10
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    ori $a1, $zero, 0x80
    lui $a0, %hi(kiengiri_blade_fade)
    lh $a0, %lo(kiengiri_blade_fade)($a0)
    lui $a2, %hi(D_801C20EE)
    addiu $a2, $a2, %lo(D_801C20EE)
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    beq $a0, $zero, .L801B0488
     sh $v0, 0x0($a2)
    ori $a1, $zero, 0x88
.L801B0488:
    addiu $a0, $a2, -0xA
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C20E8)
    sw $a1, %lo(D_801C20E8)($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kiengiri_packet_pointer)
    lw $a3, %lo(kiengiri_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kiengiri_packet_pointer)
    sw $v0, %lo(kiengiri_packet_pointer)($at)
    bne $v1, $zero, .L801B0544
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0xD
    bne $v1, $zero, .L801B051C
     sh $v0, 0x8($s1)
    lui $v0, %hi(kiengiri_blade_fade)
    lhu $v0, %lo(kiengiri_blade_fade)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(kiengiri_blade_fade)
    sh $v0, %lo(kiengiri_blade_fade)($at)
.L801B051C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x12
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0544
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0544:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kien 801B055C RunKiengiri
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts the flash 200 in front of the attacker, turned to the target. Frame 2 starts the blade, which is at the target in twelve
#      frames. The frames 11 to 15 start two sprites each at the target. The hit comes in frame 16, and frame 40 is the end.
# Entry: nothing; the running task holds the start in place, the target's middle in step, the target's number in valueC and the attacker's in
#        stepC. Exit: nothing.
.section .text.RunKiengiri, "ax", @progbits
.globl RunKiengiri
RunKiengiri:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0860
     addu $s0, $v0, $s2
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0664
     nop
    lui $a0, %hi(DrawKiengiriFlash)
    addiu $a0, $a0, %lo(DrawKiengiriFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    sh $zero, 0xC($s1)
    lh $v1, 0xC($s0)
    lh $a0, 0x4($s0)
    lh $v0, 0x10($s0)
    lh $a1, 0x8($s0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0xC8
    sh $zero, 0x32($sp)
    sh $zero, 0x30($sp)
    jal RotMatrixYXZ
     sh $v0, 0x34($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x30
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lhu $v0, 0x4($s0)
    lhu $v1, 0x30($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x32($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
.L801B0664:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B075C
     ori $v0, $zero, 0x10
    lui $a0, %hi(DrawKiengiriBlade)
    addiu $a0, $a0, %lo(DrawKiengiriBlade)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $s1, $v0, $s2
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s0)
    lui $a0, 0x2AAA
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s0)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0xAAAB
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s0)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s0)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lh $v1, 0xC($s0)
    lh $a0, 0x4($s0)
    lh $v0, 0x10($s0)
    lh $a1, 0x8($s0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $v0, $v0, 0x400
    sh $v0, 0x1A($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x16($s1)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x10
.L801B075C:
    bne $v1, $v0, .L801B077C
     ori $a1, $zero, 0x9
    lh $a0, 0x14($s0)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    lh $a0, 0x14($s0)
    jal ShowTargetHit
     nop
.L801B077C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0xB
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B083C
     nop
    addu $s2, $zero, $zero
.L801B0798:
    lui $a0, %hi(DrawKiengiriSpark)
    addiu $a0, $a0, %lo(DrawKiengiriSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x14($s0)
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
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0798
     sh $v0, 0x18($s1)
.L801B083C:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0860
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0860:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kien 801B087C StartKiengiriOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The blade comes from the ninth part in the attacker's list and goes to the middle of the target's body.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKiengiriOnTarget, "ax", @progbits
.globl StartKiengiriOnTarget
StartKiengiriOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunKiengiri)
    addiu $a0, $a0, %lo(RunKiengiri)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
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
    sh $s1, 0x14($s0)
    sh $s2, 0x16($s0)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kien 801B0948 StartKiengiriEffect
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound. Nothing is known to call it directly.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKiengiriEffect, "ax", @progbits
.globl StartKiengiriEffect
StartKiengiriEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KiengiriPacketBufferTask)
    addiu $a0, $a0, %lo(KiengiriPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kiengiri_textures)
    addiu $a0, $a0, %lo(kiengiri_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKiengiriOnTarget)
    addiu $a3, $a3, %lo(StartKiengiriOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x67
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
