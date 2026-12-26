# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B447C MoveOdinSwordRider
# WHAT IT DOES: Moves the summon through his whole appearance and draws the glow of his sword.
# HOW: The frames are counted in sections, each taking its length from the count. He is called up unseen after 84 frames and shown 60 later. He
#      comes down from the sky with smoke round him; then he is shown three times close to the enemies, going forward, and each time his sword
#      leaves copies and a trail. While the targets are cut he stands still. At last he rides on, takes off, is less and less seen, and a model
#      lies on the ground under him. His place is counted in the summon's space and brought into the battle's.
# Entry: nothing; the running task counts the frames and has his speed upwards in the step. Exit: the summon's place and look.
.section .text.MoveOdinSwordRider, "ax", @progbits
.globl MoveOdinSwordRider
MoveOdinSwordRider:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(odin_sword_glow_shown)
    lw $a0, %lo(odin_sword_glow_shown)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    beq $a0, $zero, .L801B4568
     addu $s2, $v0, $v1
    lui $a1, 0x6666
    lui $a0, %hi(odin_sword_glow_count)
    lw $a0, %lo(odin_sword_glow_count)($a0)
    ori $a1, $a1, 0x6667
    mult $a0, $a1
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $s0, $v0, $v1
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    subu $s0, $a0, $v0
    sll $v0, $s0, 12
    mult $v0, $a1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal rsin
     subu $a0, $a0, $v0
    lui $s0, %hi(D_801544D0)
    addiu $s0, $s0, %lo(D_801544D0)
    addu $a0, $s0, $zero
    lui $s1, %hi(D_801F1D92)
    addiu $s1, $s1, %lo(D_801F1D92)
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    jal SetRotMatrix
     sh $v0, 0x0($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawOdinSwordGlow
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B4568:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4B7C
     nop
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0x54
    bne $v0, $zero, .L801B4AF8
     addiu $s0, $s0, -0x54
    slti $v0, $s0, 0x3C
    beq $v0, $zero, .L801B4620
     nop
    bne $s0, $zero, .L801B4AF8
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addiu $v1, $zero, -0x7530
    sh $zero, 0x4($v0)
    sh $v1, 0x6($v0)
    sh $zero, 0x8($v0)
    lui $v1, %hi(D_801DCCCA)
    lhu $v1, %lo(D_801DCCCA)($v1)
    lui $a0, %hi(odin_sword_summon_actor)
    lw $a0, %lo(odin_sword_summon_actor)($a0)
    addiu $v1, $v1, 0x800
    sh $v1, 0x10($v0)
    sb $zero, 0x28($a0)
    lui $v0, %hi(odin_sword_summon_actor)
    lw $v0, %lo(odin_sword_summon_actor)($v0)
    nop
    sb $zero, 0x29($v0)
    lui $v0, %hi(odin_sword_summon_actor)
    lw $v0, %lo(odin_sword_summon_actor)($v0)
    nop
    sb $zero, 0x2A($v0)
    lui $v1, %hi(odin_sword_summon_actor)
    lw $v1, %lo(odin_sword_summon_actor)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(odin_sword_glow_shown)
    sw $v0, %lo(odin_sword_glow_shown)($at)
    ori $v0, $zero, 0x1000
    sh $v0, 0x14($v1)
    ori $v0, $zero, 0x200
    j .L801B4AF8
     sh $v0, 0x6($v1)
.L801B4620:
    addiu $s0, $s0, -0x3C
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B466C
     nop
    bne $s0, $zero, .L801B4AD0
     ori $v0, $zero, 0x1000
    lui $v1, %hi(odin_sword_summon_actor)
    lw $v1, %lo(odin_sword_summon_actor)($v1)
    nop
    sh $v0, 0x6($v1)
    addiu $v0, $zero, -0x1388
    sh $zero, 0x14($v1)
    lui $at, %hi(D_801F1D4E)
    sh $v0, %lo(D_801F1D4E)($at)
    addiu $v0, $zero, -0x1194
    lui $at, %hi(D_801F1D50)
    sh $v0, %lo(D_801F1D50)($at)
    j .L801B4AD0
     nop
.L801B466C:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x23
    beq $v0, $zero, .L801B46F0
     nop
    bne $s0, $zero, .L801B4690
     slti $v0, $s0, 0xF
    addiu $v0, $zero, -0x96
    sh $v0, 0xE($s2)
    slti $v0, $s0, 0xF
.L801B4690:
    beq $v0, $zero, .L801B46A0
     nop
    jal StartOdinSwordSmoke
     ori $a0, $zero, 0x3
.L801B46A0:
    lui $a1, %hi(D_801F1D4E)
    addiu $a1, $a1, %lo(D_801F1D4E)
    lhu $v0, 0x0($a1)
    lhu $a0, 0xE($s2)
    lui $v1, %hi(D_801F1D50)
    lhu $v1, %lo(D_801F1D50)($v1)
    addu $v0, $v0, $a0
    sh $v0, 0x0($a1)
    lui $v0, %hi(odin_sword_glow_count)
    lw $v0, %lo(odin_sword_glow_count)($v0)
    addiu $v1, $v1, 0x64
    lui $at, %hi(D_801F1D50)
    sh $v1, %lo(D_801F1D50)($at)
    lhu $v1, 0xE($s2)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x5
    lui $at, %hi(odin_sword_glow_count)
    sw $v0, %lo(odin_sword_glow_count)($at)
    j .L801B4AF8
     sh $v1, 0xE($s2)
.L801B46F0:
    addiu $s0, $s0, -0x23
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B478C
     nop
    bne $s0, $zero, .L801B4724
     slti $v0, $s0, 0x13
    addiu $v0, $zero, -0x12C
    lui $at, %hi(D_801F1D4E)
    sh $v0, %lo(D_801F1D4E)($at)
    addiu $v0, $zero, -0xBB8
    lui $at, %hi(D_801F1D50)
    sh $v0, %lo(D_801F1D50)($at)
    slti $v0, $s0, 0x13
.L801B4724:
    beq $v0, $zero, .L801B477C
     ori $v0, $zero, 0xA
    lui $a0, %hi(D_801F1D4E)
    addiu $a0, $a0, %lo(D_801F1D4E)
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L801B4760
     addu $v1, $v0, $zero
    lui $v0, %hi(D_801F1D50)
    lhu $v0, %lo(D_801F1D50)($v0)
    addiu $v1, $v1, 0xF
    sh $v1, 0x0($a0)
    addiu $v0, $v0, 0x12C
    lui $at, %hi(D_801F1D50)
    sh $v0, %lo(D_801F1D50)($at)
.L801B4760:
    lui $v0, %hi(odin_sword_glow_count)
    lw $v0, %lo(odin_sword_glow_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(odin_sword_glow_count)
    sw $v0, %lo(odin_sword_glow_count)($at)
    ori $v0, $zero, 0xA
.L801B477C:
    beq $s0, $v0, .L801B4828
     nop
    j .L801B4AF8
     nop
.L801B478C:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801B47AC
     nop
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B4864
     nop
.L801B47AC:
    bne $s0, $zero, .L801B47CC
     slti $v0, $s0, 0x9
    addiu $v0, $zero, -0x96
    lui $at, %hi(D_801F1D4E)
    sh $v0, %lo(D_801F1D4E)($at)
    lui $at, %hi(D_801F1D50)
    sh $zero, %lo(D_801F1D50)($at)
    slti $v0, $s0, 0x9
.L801B47CC:
    beq $v0, $zero, .L801B4820
     nop
    lui $a0, %hi(D_801F1D4E)
    addiu $a0, $a0, %lo(D_801F1D4E)
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L801B4808
     addu $v1, $v0, $zero
    lui $v0, %hi(D_801F1D50)
    lhu $v0, %lo(D_801F1D50)($v0)
    addiu $v1, $v1, 0xF
    sh $v1, 0x0($a0)
    addiu $v0, $v0, 0x12C
    lui $at, %hi(D_801F1D50)
    sh $v0, %lo(D_801F1D50)($at)
.L801B4808:
    lui $v0, %hi(odin_sword_glow_count)
    lw $v0, %lo(odin_sword_glow_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(odin_sword_glow_count)
    sw $v0, %lo(odin_sword_glow_count)($at)
.L801B4820:
    bne $s0, $zero, .L801B4AF8
     nop
.L801B4828:
    lui $a0, %hi(StartOdinSwordAfterimages)
    addiu $a0, $a0, %lo(StartOdinSwordAfterimages)
    jal StartEffectTask
     nop
    lui $a0, %hi(BuildOdinSwordTrail)
    addiu $a0, $a0, %lo(BuildOdinSwordTrail)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L801B4AF8
     nop
.L801B4864:
    lui $v1, %hi(odin_sword_cut_frames)
    lh $v1, %lo(odin_sword_cut_frames)($v1)
    addiu $s0, $s0, -0xF
    slt $v0, $s0, $v1
    beq $v0, $zero, .L801B48B0
     nop
    bne $s0, $zero, .L801B4B6C
     nop
    lui $v1, %hi(odin_sword_summon_actor)
    lw $v1, %lo(odin_sword_summon_actor)($v1)
    nop
    lbu $v0, 0x25($v1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x25($v1)
    lui $at, %hi(odin_sword_glow_shown)
    sw $zero, %lo(odin_sword_glow_shown)($at)
    j .L801B4B6C
     nop
.L801B48B0:
    subu $s0, $s0, $v1
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B4AF0
     nop
    bne $s0, $zero, .L801B4908
     slti $v0, $s0, 0x8
    lui $v1, %hi(odin_sword_summon_actor)
    lw $v1, %lo(odin_sword_summon_actor)($v1)
    nop
    lbu $v0, 0x25($v1)
    nop
    andi $v0, $v0, 0xFC
    sb $v0, 0x25($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(odin_sword_glow_shown)
    sw $v0, %lo(odin_sword_glow_shown)($at)
    addiu $v0, $zero, -0x640
    lui $at, %hi(D_801F1D4E)
    sh $v0, %lo(D_801F1D4E)($at)
    lui $at, %hi(D_801F1D50)
    sh $zero, %lo(D_801F1D50)($at)
    slti $v0, $s0, 0x8
.L801B4908:
    beq $v0, $zero, .L801B492C
     ori $v0, $zero, 0x8
    lui $v1, %hi(D_801F1D4E)
    addiu $v1, $v1, %lo(D_801F1D4E)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xC8
    j .L801B4A08
     sh $v0, 0x0($v1)
.L801B492C:
    bne $s0, $v0, .L801B49AC
     lui $v0, 0x9249
    lui $v1, %hi(odin_sword_summon_actor)
    lw $v1, %lo(odin_sword_summon_actor)($v1)
    addiu $v0, $zero, -0x1F4
    sh $v0, 0xE($s2)
    sb $zero, 0x2A($v1)
    sb $zero, 0x29($v1)
    sb $zero, 0x28($v1)
    lui $v0, %hi(odin_sword_summon_actor)
    lw $v0, %lo(odin_sword_summon_actor)($v0)
    nop
    lh $v1, 0x10($v0)
    addu $a0, $zero, $zero
    blez $v1, .L801B4A08
     sh $zero, 0x14($v0)
    ori $v1, $zero, 0x8
.L801B4970:
    lui $v0, %hi(odin_sword_summon_actor)
    lw $v0, %lo(odin_sword_summon_actor)($v0)
    nop
    addu $v0, $v0, $a0
    sb $v1, 0x3F($v0)
    lui $v0, %hi(odin_sword_summon_actor)
    lw $v0, %lo(odin_sword_summon_actor)($v0)
    nop
    lh $v0, 0x10($v0)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B4A08
     nop
    j .L801B4970
     nop
.L801B49AC:
    ori $v0, $v0, 0x2493
    addiu $v1, $s0, -0x8
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(odin_sword_summon_actor)
    lw $a0, %lo(odin_sword_summon_actor)($a0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    lui $a0, %hi(D_801F1D4E)
    addiu $a0, $a0, %lo(D_801F1D4E)
    lhu $v0, 0x0($a0)
    lhu $v1, 0xE($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0xE($s2)
    nop
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s2)
.L801B4A08:
    lui $v1, %hi(D_801F1D50)
    addiu $v1, $v1, %lo(D_801F1D50)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1F4
    beq $s0, $zero, .L801B4ABC
     sh $v0, 0x0($v1)
    lui $a0, %hi(odin_sword_view_matrix)
    addiu $a0, $a0, %lo(odin_sword_view_matrix)
    lui $v1, %hi(D_801F1D6C)
    addiu $v1, $v1, %lo(D_801F1D6C)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $a2, %hi(odin_sword_rider_work)
    lw $a2, %lo(odin_sword_rider_work)($a2)
    addiu $v0, $v0, -0x3E8
    lui $at, %hi(D_801F1D74)
    sw $v0, %lo(D_801F1D74)($at)
    lui $v0, %hi(odin_sword_rider_place)
    lh $v0, %lo(odin_sword_rider_place)($v0)
    addiu $a1, $v1, -0x14
    lui $at, %hi(D_801F1D70)
    sw $zero, %lo(D_801F1D70)($at)
    addiu $a2, $a2, 0x18
    jal CompMatrix
     sw $v0, 0x0($v1)
    lui $a0, %hi(odin_sword_rider_work)
    lw $a0, %lo(odin_sword_rider_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(odin_sword_rider_work)
    lw $a0, %lo(odin_sword_rider_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(odin_sword_shade_request)
    addiu $a0, $a0, %lo(odin_sword_shade_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B4ABC:
    ori $v0, $zero, 0xE
    bne $s0, $v0, .L801B4AD0
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B4AD0:
    lui $v0, %hi(odin_sword_glow_count)
    lw $v0, %lo(odin_sword_glow_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(odin_sword_glow_count)
    sw $v0, %lo(odin_sword_glow_count)($at)
    j .L801B4AF8
     nop
.L801B4AF0:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B4AF8:
    lui $a0, %hi(odin_sword_summon_matrix)
    addiu $a0, $a0, %lo(odin_sword_summon_matrix)
    lui $a2, %hi(odin_sword_rider_work)
    lw $a2, %lo(odin_sword_rider_work)($a2)
    lui $a1, %hi(odin_sword_rider_place)
    addiu $a1, $a1, %lo(odin_sword_rider_place)
    jal ApplyMatrixSV
     nop
    lui $a1, %hi(odin_sword_rider_work)
    lw $a1, %lo(odin_sword_rider_work)($a1)
    lui $v0, %hi(D_801DCCBC)
    lhu $v0, %lo(D_801DCCBC)($v0)
    lhu $v1, 0x0($a1)
    lui $a0, %hi(odin_sword_summon_actor)
    lw $a0, %lo(odin_sword_summon_actor)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x168($a0)
    lui $v0, %hi(D_801DCCC0)
    lhu $v0, %lo(D_801DCCC0)($v0)
    lhu $v1, 0x2($a1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($a0)
    lui $v0, %hi(D_801DCCC4)
    lhu $v0, %lo(D_801DCCC4)($v0)
    lhu $v1, 0x4($a1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($a0)
.L801B4B6C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B4B7C:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
