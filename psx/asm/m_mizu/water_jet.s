# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mizu 801B008C DrawMizuSplash
# WHAT IT DOES: Draws one splash of water at the target.
# HOW: One of two animated sprites, a little darker than its pictures, one picture for each frame. It ends with its last picture.
# Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
.section .text.DrawMizuSplash, "ax", @progbits
.globl DrawMizuSplash
DrawMizuSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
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
    nop
    bne $v0, $zero, .L801B00CC
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x1800
.L801B00CC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C286C)
    addiu $v1, $v1, %lo(D_801C286C)
    addiu $a0, $v1, -0x8
    ori $v0, $zero, 0x60
    lhu $a1, 0x2($s0)
    lui $a3, %hi(mizu_packet_pointer)
    lw $a3, %lo(mizu_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C286A)
    sb $v0, %lo(D_801C286A)($at)
    lui $at, %hi(D_801C2869)
    sb $v0, %lo(D_801C2869)($at)
    lui $at, %hi(D_801C2868)
    sb $v0, %lo(D_801C2868)($at)
    sh $a1, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(mizu_splash_animations)
    addiu $at, $at, %lo(mizu_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(mizu_packet_pointer)
    sw $v0, %lo(mizu_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(mizu_splash_animations)
    addiu $s1, $s1, %lo(mizu_splash_animations)
    bne $v0, $zero, .L801B0190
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
    bne $v0, $v1, .L801B0190
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0190:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mizu 801B01A8 DrawMizuSpray
# WHAT IT DOES: Draws one drop of water that flies from the target and moves it on.
# HOW: One grey point of the screen. Its step gets a quarter shorter in each frame; it ends after 10 frames.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawMizuSpray, "ax", @progbits
.globl DrawMizuSpray
DrawMizuSpray:
    addiu $sp, $sp, -0x40
    sw $s0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(mizu_packet_pointer)
    lw $s0, %lo(mizu_packet_pointer)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $s0, 0x8
    ori $v0, $zero, 0x6A
    addiu $a2, $sp, 0x10
    addiu $a3, $sp, 0x14
    jal RotTransPers
     sb $v0, 0x7($s0)
    addu $a0, $v0, $zero
    blez $a0, .L801B0258
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x4($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(mizu_packet_pointer)
    sw $v0, %lo(mizu_packet_pointer)($at)
.L801B0258:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0314
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lh $a2, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    addu $v1, $a2, $zero
    bgez $a2, .L801B02AC
     sh $v0, 0x6($s1)
    addiu $a2, $a2, 0x3
.L801B02AC:
    sra $v0, $a2, 2
    lh $a0, 0xE($s1)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s1)
    bgez $a0, .L801B02C8
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x3
.L801B02C8:
    sra $v0, $a0, 2
    lh $v1, 0x10($s1)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s1)
    bgez $v1, .L801B02E4
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x3
.L801B02E4:
    sra $v0, $v1, 2
    lhu $v1, 0x2($s1)
    subu $v0, $a0, $v0
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0xA
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    bne $v1, $v0, .L801B0314
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0314:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_mizu 801B032C DrawMizuJet
# WHAT IT DOES: Draws the jet of water and changes its shape.
# HOW: A model that points from the attacker to the target. In the first four frames it gets longer, a quarter of the way more in each; in the last
#      four it gets thinner until nothing is left.
# Entry: nothing; the running task holds the place, the way to the target in its step, and in valueD how long the model must be. Exit: the packet
#        pointer moves on, and the jet's size changes.
.section .text.DrawMizuJet, "ax", @progbits
.globl DrawMizuJet
DrawMizuJet:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(mizu_jet_turn)
    addiu $a0, $a0, %lo(mizu_jet_turn)
    jal RotMatrix
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x18($s1)
    lui $v0, %hi(mizu_jet_quarters)
    lh $v0, %lo(mizu_jet_quarters)($v0)
    nop
    mult $v1, $v0
    lui $s2, %hi(D_801C288C)
    addiu $s2, $s2, %lo(D_801C288C)
    mflo $v0
    bgez $v0, .L801B03B4
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0x3
.L801B03B4:
    addiu $a1, $s2, -0x4
    sra $v0, $v0, 2
    jal ScaleMatrix
     sw $v0, 0x0($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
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
    lui $a0, %hi(mizu_jet_request)
    addiu $a0, $a0, %lo(mizu_jet_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizu_packet_pointer)
    lw $a3, %lo(mizu_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizu_packet_pointer)
    sw $v0, %lo(mizu_packet_pointer)($at)
    bne $v1, $zero, .L801B04C8
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0484
     nop
    lui $v0, %hi(mizu_jet_quarters)
    lhu $v0, %lo(mizu_jet_quarters)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(mizu_jet_quarters)
    sh $v0, %lo(mizu_jet_quarters)($at)
    j .L801B04A4
     nop
.L801B0484:
    lw $v0, -0x4($s2)
    lui $v1, %hi(D_801C2890)
    lw $v1, %lo(D_801C2890)($v1)
    addiu $v0, $v0, -0x800
    addiu $v1, $v1, -0x800
    sw $v0, -0x4($s2)
    lui $at, %hi(D_801C2890)
    sw $v1, %lo(D_801C2890)($at)
.L801B04A4:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04C8:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_mizu 801B04E4 RunMizu
# WHAT IT DOES: Runs the attack at one target.
# HOW: Frame 0 starts the jet. Frames 6 to 9 each start two small splashes, a large one nearer to the target's middle, and ten drops that fly off
#      in random directions. Frame 10 tells the battle of the hit; the task ends after 20 frames.
# Entry: nothing; the running task holds the attacker's place, the target's place (step) and the target's number. Exit: nothing.
.section .text.RunMizu, "ax", @progbits
.globl RunMizu
RunMizu:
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
    bne $v1, $zero, .L801B09F4
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0640
     nop
    lui $a0, %hi(DrawMizuJet)
    addiu $a0, $a0, %lo(DrawMizuJet)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s1)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0xC($s2)
    lhu $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    sh $v0, 0x20($sp)
    lhu $v0, 0xE($s2)
    lhu $v1, 0x6($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    sh $v0, 0x22($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    addu $a0, $v1, $zero
    sh $a0, 0x10($s1)
    lh $v0, 0x20($sp)
    nop
    mult $v0, $v0
    mflo $a1
    lh $v0, 0x22($sp)
    nop
    mult $v0, $v0
    mflo $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sh $a0, 0x24($sp)
    addu $a1, $a1, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    sll $v0, $v0, 16
    sra $v0, $v0, 4
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sh $v1, 0x18($s1)
.L801B0640:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B065C
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B065C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B09D0
     nop
    addu $s0, $zero, $zero
    lui $s3, 0x1B4E
    ori $s3, $s3, 0x81B5
.L801B0680:
    lui $a0, %hi(DrawMizuSplash)
    addiu $a0, $a0, %lo(DrawMizuSplash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $s4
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
    mult $v0, $s3
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s3
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x2
    sh $zero, 0x1A($s1)
    addiu $a2, $a2, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0680
     sh $a2, 0x8($s1)
    lui $a0, %hi(DrawMizuSplash)
    addiu $a0, $a0, %lo(DrawMizuSplash)
    jal StartEffectTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    addiu $a2, $s1, 0x4
    lh $a0, 0x1C($s2)
    nop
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
     ori $s0, $s0, 0x81B5
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    addu $s0, $zero, $zero
    addiu $s3, $sp, 0x28
    ori $v1, $zero, 0x1
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    sh $v1, 0x1A($s1)
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
.L801B08E4:
    lui $a0, %hi(DrawMizuSpray)
    addiu $a0, $a0, %lo(DrawMizuSpray)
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
    sh $zero, 0x18($sp)
    jal func_80042DA8
     sh $zero, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA
    jal func_80042DA8
     sh $v0, 0x1C($sp)
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s1, 0xC
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B08E4
     nop
.L801B09D0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09F4:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_mizu 801B0A18 StartMizuOnTarget
# WHAT IT DOES: Starts the jet of water at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartMizuOnTarget, "ax", @progbits
.globl StartMizuOnTarget
StartMizuOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunMizu)
    addiu $a0, $a0, %lo(RunMizu)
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
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mizu 801B0AD8 StartMizuTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the sound of
#      the water.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartMizuTargets, "ax", @progbits
.globl StartMizuTargets
StartMizuTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MizuPacketBufferTask)
    addiu $a0, $a0, %lo(MizuPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(mizu_textures)
    addiu $a0, $a0, %lo(mizu_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMizuOnTarget)
    addiu $a3, $a3, %lo(StartMizuOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xEB
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
