# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_konoha 801B008C DrawKonohaLeaf
# WHAT IT DOES: Draws one leaf and moves it.
# HOW: The leaf goes round a middle point and tumbles as it does. The point moves to the targets in the frames 10 to 24. In the frames 25 to 34 it
#      rises towards a height of 1600 and the circle gets narrower. At frame 35 the leaf takes any direction at all and flies off with 400 a
#      frame, its circle wider by 200 each time. It is half clear unless the light is full, and ends after 45 frames.
# Entry: nothing; the running task has the middle point, its step, the leaf's model in valueC, the circle's radius in stepC, the angle on it in
#      valueD and the leaf's own turn in stepD. Exit: the effect's packet pointer moves on.
.section .text.DrawKonohaLeaf, "ax", @progbits
.globl DrawKonohaLeaf
DrawKonohaLeaf:
    addiu $sp, $sp, -0x88
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x18($s1)
    jal rsin
     nop
    lh $v1, 0x16($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x50($sp)
    lh $a0, 0x18($s1)
    jal rcos
     nop
    lh $v1, 0x16($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x54($sp)
    lhu $v0, 0x1A($s1)
    addiu $a0, $sp, 0x58
    sh $v0, 0x58($sp)
    lhu $v0, 0x1A($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x5C($sp)
    sll $v0, $v0, 1
    jal RotMatrixYXZ
     sh $v0, 0x5A($sp)
    lui $a1, %hi(konoha_leaf_scale)
    addiu $a1, $a1, %lo(konoha_leaf_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    lh $v1, 0x50($sp)
    addiu $a1, $sp, 0x10
    addu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    lh $v1, 0x54($sp)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801BDA90)
    addiu $t0, $t0, %lo(D_801BDA90)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(konoha_light)
    lh $v1, %lo(konoha_light)($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    xori $v0, $v1, 0x8
    sltu $v0, $zero, $v0
    sll $v0, $v0, 3
    sll $v1, $v1, 4
    sw $v0, 0x0($t0)
    lui $at, %hi(D_801BDA96)
    sh $v1, %lo(D_801BDA96)($at)
    lh $v0, 0x14($s1)
    lui $a3, %hi(konoha_packet_pointer)
    lw $a3, %lo(konoha_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(konoha_leaf_models)
    addiu $at, $at, %lo(konoha_leaf_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0x4($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(konoha_packet_pointer)
    sw $v0, %lo(konoha_packet_pointer)($at)
    bne $v1, $zero, .L801B03C8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0238
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x8($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
.L801B0238:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x19
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B02A0
     addiu $v0, $zero, -0x640
    lh $v1, 0x6($s1)
    nop
    subu $a2, $v0, $v1
    bgez $a2, .L801B0268
     addu $a3, $v1, $zero
    addiu $a2, $a2, 0x7
.L801B0268:
    lui $a1, 0x2AAA
    lhu $a0, 0x16($s1)
    ori $a1, $a1, 0xAAAB
    sll $v1, $a0, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sra $v0, $a2, 3
    addu $v0, $a3, $v0
    sra $v1, $v1, 31
    sh $v0, 0x6($s1)
    mfhi $v0
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sh $a0, 0x16($s1)
.L801B02A0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B033C
     ori $v0, $zero, 0x190
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    jal func_80042BE0
     sh $v0, 0x54($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B02D4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B02D4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x58($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B02F4
     addiu $a0, $sp, 0x58
    addiu $v0, $v1, 0xFFF
.L801B02F4:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x5A($sp)
    jal RotMatrix
     sh $zero, 0x5C($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x50
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x60
.L801B033C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B038C
     nop
    lhu $v0, 0x16($s1)
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $a1, 0xE($s1)
    addiu $v0, $v0, 0xC8
    addu $v1, $v1, $a0
    sh $v0, 0x16($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v1, 0x4($s1)
    lhu $v1, 0x6($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s1)
    sh $v1, 0x6($s1)
.L801B038C:
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    addiu $v0, $v0, 0x100
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x80
    sh $v1, 0x1A($s1)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03C8:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_konoha 801B03E0 RunKonoha
# WHAT IT DOES: Runs the attack with the leaves.
# HOW: Frame 0 starts the 60 leaves, one above the other from the ground up to 2360, each at any distance up to a limit that is smallest a third of
#      the way up; they reach the targets in 15 steps. The step's height is never set, but the leaves take a new step before they use it. The
#      light comes in the first 8 frames and goes from frame 43 on. Frame 40 shows the hit and a mark on every target.
# Entry: nothing; the running task has the attacker's middle in place and the middle of the targets in step. Exit: nothing.
.section .text.RunKonoha, "ax", @progbits
.globl RunKonoha
RunKonoha:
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
    bne $a0, $zero, .L801B06E0
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B05FC
     lui $a0, 0x8888
    lh $v1, 0xC($s3)
    lh $v0, 0x4($s3)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    lh $v1, 0x10($s3)
    lh $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    addu $s4, $zero, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x24($sp)
.L801B048C:
    lui $a0, %hi(DrawKonohaLeaf)
    addiu $a0, $a0, %lo(DrawKonohaLeaf)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B04C4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B04C4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x18($s2)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x14($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0510
     sll $s0, $s4, 16
    addiu $v0, $v1, 0xFFF
.L801B0510:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x1A($s2)
    sra $s0, $s0, 16
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $a0, $a0, 3
    addu $a0, $a0, $s0
    addiu $a0, $a0, 0x1F4
    jal rsin
     addu $s1, $v0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    ori $v0, $zero, 0xBB8
    subu $v0, $v0, $v1
    div $zero, $s1, $v0
    bne $v0, $zero, .L801B057C
     nop
    break 7
.L801B057C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0594
     lui $at, 0x8000
    bne $s1, $at, .L801B0594
     nop
    break 6
.L801B0594:
    mfhi $v0
    subu $s0, $zero, $s0
    sh $v0, 0x16($s2)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    lhu $v1, 0x4($s3)
    sll $v0, $v0, 3
    sh $v0, 0x6($s2)
    sh $v1, 0x4($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($s2)
    addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x24($sp)
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B048C
     sh $v1, 0x10($s2)
.L801B05FC:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0664
     nop
    addu $s4, $zero, $zero
    sll $v1, $s4, 16
.L801B0614:
    lui $v0, %hi(konoha_targets)
    lw $v0, %lo(konoha_targets)($v0)
    sra $s0, $v1, 16
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B064C
     addiu $v0, $s4, 0x1
    jal ShowTargetHit
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x27
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1800
    addiu $v0, $s4, 0x1
.L801B064C:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0614
     sll $v1, $s4, 16
.L801B0664:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0690
     nop
    lui $v0, %hi(konoha_light)
    lhu $v0, %lo(konoha_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(konoha_light)
    sh $v0, %lo(konoha_light)($at)
.L801B0690:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B06BC
     ori $v1, $zero, 0x32
    lui $v0, %hi(konoha_light)
    lhu $v0, %lo(konoha_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(konoha_light)
    sh $v0, %lo(konoha_light)($at)
.L801B06BC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B06E0:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_konoha 801B0704 StartKonohaTask
# WHAT IT DOES: Starts the attack with the leaves.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the one task that runs the attack against all
#      targets at once, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: the targets are in a global.
.section .text.StartKonohaTask, "ax", @progbits
.globl StartKonohaTask
StartKonohaTask:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(KonohaPacketBufferTask)
    addiu $a0, $a0, %lo(KonohaPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(konoha_textures)
    addiu $a0, $a0, %lo(konoha_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(konoha_targets)
    sw $s2, %lo(konoha_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunKonoha)
    addiu $a0, $a0, %lo(RunKonoha)
    jal StartEffectTask
     nop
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x68
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
