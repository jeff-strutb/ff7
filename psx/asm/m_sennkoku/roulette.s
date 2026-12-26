# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sennkoku 801B01C8 RunRouletteMarker
# WHAT IT DOES: Moves the marker of Roulette from fighter to fighter and draws it.
# HOW: Each step has its wait in a table, with a sound at the fighter's side. After 48 steps it goes on with the last wait until it is at the chosen
#      target. It is a rectangle beside the fighter's middle: to the left of the party, with the picture the other way round, to
#      the right of the others. Ten frames after it stopped the creature starts, and at 45 it ends. The battle's two counts of model faces
#      are overwritten with the targets and the fighters that can be chosen; nothing is known to need that.
# Entry: nothing; the running task holds the place and turn for the creature. Exit: the packet pointer moves on.
.section .text.RunRouletteMarker, "ax", @progbits
.globl RunRouletteMarker
RunRouletteMarker:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lui $v0, %hi(roulette_stopped_frames)
    lw $v0, %lo(roulette_stopped_frames)($v0)
    lui $s3, %hi(D_1F8000BC)
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0368
     sw $s0, 0x10($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B036C
     addiu $s1, $s3, %lo(D_1F800030)
    lui $v0, %hi(roulette_wait)
    lw $v0, %lo(roulette_wait)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(roulette_wait)
    sw $v0, %lo(roulette_wait)($at)
    bgtz $v0, .L801B036C
     nop
    lui $v0, %hi(roulette_position)
    lw $v0, %lo(roulette_position)($v0)
    lui $v1, %hi(roulette_fighter_count)
    lw $v1, %lo(roulette_fighter_count)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(roulette_position)
    sw $v0, %lo(roulette_position)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0270
     nop
    lui $at, %hi(roulette_position)
    sw $zero, %lo(roulette_position)($at)
.L801B0270:
    lui $v0, %hi(roulette_steps)
    lw $v0, %lo(roulette_steps)($v0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v1, 0x30
    lui $at, %hi(roulette_steps)
    sw $v1, %lo(roulette_steps)($at)
    bne $v0, $zero, .L801B02DC
     sll $v0, $v1, 2
    lui $v0, %hi(roulette_position)
    lw $v0, %lo(roulette_position)($v0)
    lui $v1, %hi(roulette_target)
    lw $v1, %lo(roulette_target)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(roulette_fighters)
    addiu $at, $at, %lo(roulette_fighters)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B02CC
     ori $v0, $zero, 0x1
    lui $at, %hi(roulette_stopped_frames)
    sw $v0, %lo(roulette_stopped_frames)($at)
.L801B02CC:
    lui $v0, %hi(D_801B5598)
    lw $v0, %lo(D_801B5598)($v0)
    j .L801B02EC
     nop
.L801B02DC:
    lui $at, %hi(roulette_waits)
    addiu $at, $at, %lo(roulette_waits)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
.L801B02EC:
    nop
    lui $at, %hi(roulette_wait)
    sw $v0, %lo(roulette_wait)($at)
    lui $v0, %hi(roulette_position)
    lw $v0, %lo(roulette_position)($v0)
    addiu $s0, $s3, %lo(D_1F800030)
    sll $v0, $v0, 2
    lui $at, %hi(roulette_fighters)
    addiu $at, $at, %lo(roulette_fighters)
    addu $at, $at, $v0
    lw $s2, 0x0($at)
    addu $a2, $s0, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a0, $s2, $zero
    jal GetSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1E3
.L801B0368:
    addiu $s1, $s3, %lo(D_1F800030)
.L801B036C:
    lui $v0, %hi(roulette_position)
    lw $v0, %lo(roulette_position)($v0)
    lui $v1, %hi(roulette_choosable)
    lhu $v1, %lo(roulette_choosable)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(roulette_fighters)
    addiu $at, $at, %lo(roulette_fighters)
    addu $at, $at, $v0
    lw $s2, 0x0($at)
    lui $v0, %hi(roulette_targets)
    lhu $v0, %lo(roulette_targets)($v0)
    addu $a2, $s1, $zero
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a0, $s2, $zero
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    ori $a1, $s3, 0xB0
    ori $a2, $s3, 0x4
    jal RotTransPers
     ori $a3, $s3, 0xC
    lwl $v0, %lo(D_1F8000B3)($s3)
    lwr $v0, %lo(D_1F8000B0)($s3)
    nop
    swl $v0, %lo(D_1F8000BF)($s3)
    swr $v0, %lo(D_1F8000BC)($s3)
    lwl $v0, %lo(D_1F8000BF)($s3)
    lwr $v0, %lo(D_1F8000BC)($s3)
    nop
    swl $v0, %lo(D_1F8000BB)($s3)
    swr $v0, %lo(D_1F8000B8)($s3)
    lwl $v0, %lo(D_1F8000BB)($s3)
    lwr $v0, %lo(D_1F8000B8)($s3)
    nop
    swl $v0, %lo(D_1F8000B7)($s3)
    swr $v0, %lo(D_1F8000B4)($s3)
    slti $v0, $s2, 0x4
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    beq $v0, $zero, .L801B0494
     lui $a0, 0x7848
    ori $a0, $a0, 0x18
    lhu $v0, %lo(D_1F8000B0)($s3)
    lhu $v1, %lo(D_1F8000B8)($s3)
    addiu $v0, $v0, -0x18
    addiu $v1, $v1, -0x18
    sh $v0, %lo(D_1F8000B0)($s3)
    lui $v0, 0x4D
    sh $v1, %lo(D_1F8000B8)($s3)
    sw $v0, 0x14($a3)
    ori $v0, $zero, 0x1018
    sw $v0, 0x1C($a3)
    ori $v0, $zero, 0x1000
    j .L801B04CC
     sw $a0, 0xC($a3)
.L801B0494:
    lui $a0, 0x4D
    ori $a0, $a0, 0x18
    lhu $v0, %lo(D_1F8000B4)($s3)
    lhu $v1, %lo(D_1F8000BC)($s3)
    addiu $v0, $v0, 0x18
    addiu $v1, $v1, 0x18
    sh $v0, %lo(D_1F8000B4)($s3)
    lui $v0, 0x7848
    sh $v1, %lo(D_1F8000BC)($s3)
    sw $v0, 0xC($a3)
    ori $v0, $zero, 0x1000
    sw $v0, 0x1C($a3)
    ori $v0, $zero, 0x1018
    sw $a0, 0x14($a3)
.L801B04CC:
    sw $v0, 0x24($a3)
    lui $a0, 0x80
    ori $a0, $a0, 0x8080
    lhu $v0, %lo(D_1F8000BA)($s3)
    lui $a1, 0xFF
    addiu $v0, $v0, 0x10
    sh $v0, %lo(D_1F8000BA)($s3)
    lhu $v0, %lo(D_1F8000BE)($s3)
    lw $v1, %lo(D_1F8000B0)($s3)
    addiu $v0, $v0, 0x10
    sh $v0, %lo(D_1F8000BE)($s3)
    sw $v1, 0x8($a3)
    lw $v0, %lo(D_1F8000B4)($s3)
    ori $a1, $a1, 0xFFFF
    sw $v0, 0x10($a3)
    lw $v0, %lo(D_1F8000B8)($s3)
    lui $a2, 0xFF00
    sw $v0, 0x18($a3)
    lw $v1, %lo(D_1F8000BC)($s3)
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a3)
    ori $v0, $zero, 0x2E
    sw $a0, 0x4($a3)
    sb $v0, 0x7($a3)
    sw $v1, 0x20($a3)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x7C($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $a3, $a1
    sw $v1, 0x0($a3)
    lw $v0, 0x7C($a0)
    lui $v1, %hi(roulette_stopped_frames)
    lw $v1, %lo(roulette_stopped_frames)($v1)
    addiu $a3, $a3, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    beq $v1, $zero, .L801B0608
     sw $v0, 0x7C($a0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B05D4
     nop
    lui $a0, %hi(RunDeathSentence)
    addiu $a0, $a0, %lo(RunDeathSentence)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    lwl $a0, 0xB($s4)
    lwr $a0, 0x8($s4)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s4)
    nop
    sh $v1, 0xC($v0)
.L801B05D4:
    lui $v0, %hi(roulette_stopped_frames)
    lw $v0, %lo(roulette_stopped_frames)($v0)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B05F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B05F0:
    lui $v0, %hi(roulette_stopped_frames)
    lw $v0, %lo(roulette_stopped_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(roulette_stopped_frames)
    sw $v0, %lo(roulette_stopped_frames)($at)
.L801B0608:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B062C
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B062C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sennkoku 801B0650 SetUpRoulette
# WHAT IT DOES: Sets the skill up.
# HOW: Ends the task it runs in. For Roulette it lists the fighters that can be chosen and are alive, and starts the marker at a random one. For
#      Death Sentence the creature starts at once. Either task gets the place and the turn of the target.
# Entry: nothing; the target and which of the skills it is are in globals. Exit: nothing.
.section .text.SetUpRoulette, "ax", @progbits
.globl SetUpRoulette
SetUpRoulette:
    addiu $sp, $sp, -0x20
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
    lui $v0, %hi(roulette_with_marker)
    lw $v0, %lo(roulette_with_marker)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    beq $v0, $zero, .L801B07F0
     nop
    lui $a0, %hi(RunRouletteMarker)
    addiu $a0, $a0, %lo(RunRouletteMarker)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a0, %hi(roulette_target)
    lw $a0, %lo(roulette_target)($a0)
    addiu $a2, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $zero, $zero
    addu $a1, $zero, $zero
    lui $a0, %hi(roulette_target)
    lw $a0, %lo(roulette_target)($a0)
    ori $a2, $zero, 0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(roulette_fighters)
    addiu $a0, $a0, %lo(roulette_fighters)
    sh $v0, 0xC($s1)
    lui $v0, %hi(dead_actors)
    lhu $v0, %lo(dead_actors)($v0)
    lui $v1, %hi(targetable_actors)
    lhu $v1, %lo(targetable_actors)($v1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    lui $at, %hi(roulette_choosable)
    sw $v1, %lo(roulette_choosable)($at)
    sllv $v0, $a2, $a1
.L801B075C:
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B0774
     nop
    sw $a1, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $s0, $s0, 0x1
.L801B0774:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B075C
     sllv $v0, $a2, $a1
    lui $at, %hi(roulette_fighter_count)
    sw $s0, %lo(roulette_fighter_count)($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B07A4
     nop
    break 7
.L801B07A4:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B07BC
     lui $at, 0x8000
    bne $v0, $at, .L801B07BC
     nop
    break 6
.L801B07BC:
    mfhi $v1
    lui $v0, %hi(roulette_waits)
    lw $v0, %lo(roulette_waits)($v0)
    lui $at, %hi(roulette_steps)
    sw $zero, %lo(roulette_steps)($at)
    lui $at, %hi(roulette_stopped_frames)
    sw $zero, %lo(roulette_stopped_frames)($at)
    lui $at, %hi(roulette_wait)
    sw $v0, %lo(roulette_wait)($at)
    lui $at, %hi(roulette_position)
    sw $v1, %lo(roulette_position)($at)
    j .L801B0884
     nop
.L801B07F0:
    lui $a0, %hi(RunDeathSentence)
    addiu $a0, $a0, %lo(RunDeathSentence)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(roulette_target)
    lw $a0, %lo(roulette_target)($a0)
    addu $s1, $v0, $s0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $a0, %hi(roulette_target)
    lw $a0, %lo(roulette_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($s1)
.L801B0884:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sennkoku 801B089C BeginRoulette
# WHAT IT DOES: Starts the skill.
# HOW: Sends the textures, takes the first of the targets and starts the scene.
# Entry: the targets as bits. Exit: the targets and the first of them in globals.
.section .text.BeginRoulette, "ax", @progbits
.globl BeginRoulette
BeginRoulette:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(roulette_textures)
    addiu $a0, $a0, %lo(roulette_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(roulette_targets)
    sw $s0, %lo(roulette_targets)($at)
    srav $v0, $s0, $v1
.L801B08DC:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B08FC
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B08FC
     nop
    lui $at, %hi(roulette_target)
    sw $v1, %lo(roulette_target)($at)
.L801B08FC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B08DC
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpRoulette)
    addiu $a0, $a0, %lo(SetUpRoulette)
    jal StartEffectTask
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
