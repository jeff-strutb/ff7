# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_trainn 801B0074 RunTrineLargeModel
# WHAT IT DOES: Draws Trine's large shape, darkens the stage and tells the battle of the hits.
# HOW: The shape turns about two axes, grows for 18 frames and gets darker from frame 44 on. The stage fades to dark yellow in the first
#      eight frames and back in the last eight. In frame 49 every target is hit. The task ends in frame 60.
# Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, each followed by how fast it grows, and
#        the size in valueD. Exit: the packet pointer moves on; the stage's colour and level.
.section .text.RunTrineLargeModel, "ax", @progbits
.globl RunTrineLargeModel
RunTrineLargeModel:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(trine_model)
    addiu $v0, $v0, %lo(trine_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    ori $a1, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2C
    bne $v0, $zero, .L801B01B0
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x2C
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    sll $v0, $v0, 16
    bgez $v0, .L801B01B0
     nop
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B01B0:
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(trine_packet_pointer)
    lw $a3, %lo(trine_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(trine_packet_pointer)
    sw $v0, %lo(trine_packet_pointer)($at)
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0210
     ori $v0, $zero, 0x30
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B024C
     sll $v1, $v0, 7
.L801B0210:
    slti $v0, $v1, 0x34
    bne $v0, $zero, .L801B0248
     addiu $v0, $v1, -0x34
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    ori $v0, $zero, 0xC00
    subu $v0, $v0, $v1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B024C
     nop
    j .L801B024C
     addu $v1, $zero, $zero
.L801B0248:
    ori $v1, $zero, 0xC00
.L801B024C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B0278
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($s1)
.L801B0278:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    bne $v0, $zero, .L801B0338
     ori $v0, $zero, 0x31
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B02D8
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B02A8:
    lui $v1, %hi(trine_targets)
    lw $v1, %lo(trine_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B02C8
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B02C8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B02A8
     nop
.L801B02D8:
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x10($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x12
    beq $v1, $zero, .L801B0328
     sh $v0, 0x14($s1)
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
.L801B0328:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0338:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_trainn 801B0354 DrawTrineSmallModel
# WHAT IT DOES: Draws Trine's small shape.
# HOW: The same model as the large one, which turns the other way. It grows for 18 frames, gets darker from frame 44 on and ends in frame 60.
# Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, each followed by how fast it grows, and
#        the size in valueD. Exit: the packet pointer moves on.
.section .text.DrawTrineSmallModel, "ax", @progbits
.globl DrawTrineSmallModel
DrawTrineSmallModel:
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
    lhu $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(trine_model)
    addiu $v0, $v0, %lo(trine_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    ori $a1, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2C
    bne $v0, $zero, .L801B048C
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x2C
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    sll $v0, $v0, 16
    bgez $v0, .L801B048C
     nop
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B048C:
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(trine_packet_pointer)
    lw $a3, %lo(trine_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(trine_packet_pointer)
    sw $v0, %lo(trine_packet_pointer)($at)
    slti $v1, $v1, 0x3C
    bne $v1, $zero, .L801B04C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04C0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0534
     nop
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x10($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x12
    beq $v1, $zero, .L801B0524
     sh $v0, 0x14($s1)
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
.L801B0524:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0534:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_trainn 801B054C SetUpTrine
# WHAT IT DOES: Puts Trine's two shapes over the targets.
# HOW: A task that ends at once. Both shapes stand 896 above the middle of the targets and turn opposite ways; one grows to more than
#      twice the size of the other.
# Entry: nothing. Exit: nothing.
.section .text.SetUpTrine, "ax", @progbits
.globl SetUpTrine
SetUpTrine:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunTrineLargeModel)
    addiu $a0, $a0, %lo(RunTrineLargeModel)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $s1
    lui $a0, %hi(trine_targets)
    lw $a0, %lo(trine_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a0, %hi(DrawTrineSmallModel)
    addiu $a0, $a0, %lo(DrawTrineSmallModel)
    addiu $v0, $zero, -0x380
    addiu $v1, $zero, -0x28
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x8
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x20C
    sh $zero, 0xC($s0)
    sh $v1, 0xE($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0x14($s0)
    sh $v1, 0x16($s0)
    sh $zero, 0x18($s0)
    jal StartEffectTask
     sh $v0, 0x1A($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    ori $a0, $zero, 0x28
    addiu $v1, $zero, -0x8
    sh $v1, 0x12($v0)
    ori $v1, $zero, 0xDA
    sh $zero, 0xC($v0)
    sh $a0, 0xE($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0x14($v0)
    sh $a0, 0x16($v0)
    sh $zero, 0x18($v0)
    sh $v1, 0x1A($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_trainn 801B0658 BeginTrine
# WHAT IT DOES: Begins Trine.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that places the shapes and plays the sound.
# Entry: the targets as bits. Exit: they are kept in a global.
.section .text.BeginTrine, "ax", @progbits
.globl BeginTrine
BeginTrine:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(TrinePacketBufferTask)
    addiu $a0, $a0, %lo(TrinePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(trine_textures)
    addiu $a0, $a0, %lo(trine_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(trine_packet_buffer_task)
    sw $v0, %lo(trine_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpTrine)
    addiu $a0, $a0, %lo(SetUpTrine)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(trine_targets)
    sw $a0, %lo(trine_targets)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA0
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
