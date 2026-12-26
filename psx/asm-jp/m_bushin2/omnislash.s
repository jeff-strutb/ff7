# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B0030 OmnislashPacketBufferTask
# WHAT IT DOES: Gives Omnislash the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer lies where the textures were, which are in
#      video memory by then. The task ends itself when fewer than two effects' tasks are left.
# Entry: nothing; the running task's frame says which buffer is next. Exit: the packet pointer.
.section .text.OmnislashPacketBufferTask, "ax", @progbits
.globl OmnislashPacketBufferTask
OmnislashPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v0, 0x2($a1)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(omnislash_packet_buffers)
    addiu $at, $at, %lo(omnislash_packet_buffers)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lhu $v0, 0x2($a1)
    slti $v1, $v1, 0x2
    xori $v0, $v0, 0x1
    sh $v0, 0x2($a1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $a0, %lo(omnislash_packet_pointer)($at)
    beq $v1, $zero, .L801B008C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B008C:
    jr $ra
     nop

# @routine m_bushin2 801B20A4 RunOmnislash
# WHAT IT DOES: Runs Omnislash frame by frame: the glow round Cloud, the run, the fifteen blows, the leap before the last one and the flash at the
#      end.
# HOW: Frame 0 starts the aura, frame 20 the first glow. From frame 69 to 71 the actor runs towards the first target. Frames 169, 171, 185 and 250
#      start the backdrop, the ring at the feet, the second glow and the white flash. The animation of the actor is held in three stretches (18 to
#      59, 185 to 234, 245 to 269). Each blow begins 42 frames after the time in a table: the actor is put in front of the next target, a trail
#      follows the sword, and after some frames, given by a second table, the blow lands. Then the battle is told of the hit, sparks fly from the
#      target, and for the first 14 blows a cut, streaks, a ring and a new colour of the stage come from tables; at the fourteenth the stage is
#      hidden. The last blow shows four crossed cuts and streaks in all directions. From the sixth blow on a wave is shown as well. Frame 280 ends
#      the effect.
# Entry: nothing; the running task has the actor's first place and the step of the run. Exit: the actor stands where the last blow left it.
.section .text.RunOmnislash, "ax", @progbits
.globl RunOmnislash
RunOmnislash:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B335C
     addu $s5, $v0, $v1
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x45
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B2194
     ori $a1, $zero, 0xC8
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addiu $a2, $zero, -0x64
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lhu $a0, 0xC($s5)
    ori $a3, $zero, 0x2
    addu $v0, $v0, $a0
    lui $a0, %hi(D_80151E48)
    addiu $a0, $a0, %lo(D_80151E48)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lhu $t0, 0x10($s5)
    nop
    addu $v0, $v0, $t0
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal StartOmnislashDust
     addu $a0, $v1, $a0
.L801B2194:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x45
    bne $v1, $v0, .L801B2208
     ori $v0, $zero, 0x12
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1A
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x12
.L801B2208:
    beq $v1, $v0, .L801B2220
     ori $v0, $zero, 0xB9
    beq $v1, $v0, .L801B2220
     ori $v0, $zero, 0xF5
    bne $v1, $v0, .L801B2268
     nop
.L801B2220:
    lui $v0, %hi(omnislash_actor)
    lh $v0, %lo(omnislash_actor)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801B2268:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x3C
    beq $v1, $v0, .L801B2288
     ori $v0, $zero, 0xEB
    beq $v1, $v0, .L801B2288
     ori $v0, $zero, 0x10E
    bne $v1, $v0, .L801B22D0
     nop
.L801B2288:
    lui $v0, %hi(omnislash_actor)
    lh $v0, %lo(omnislash_actor)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFC
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801B22D0:
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B239C
     nop
    lui $a0, %hi(DrawOmnislashAura)
    addiu $a0, $a0, %lo(DrawOmnislashAura)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x28
    sh $zero, 0x6($s2)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x28E
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B239C:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B2438
     ori $v0, $zero, 0x1E
    lui $a0, %hi(DrawOmnislashGlow)
    addiu $a0, $a0, %lo(DrawOmnislashGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x6000
    lui $at, %hi(D_80162D8C)
    addiu $at, $at, %lo(D_80162D8C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x188
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x1E
.L801B2438:
    bne $v1, $v0, .L801B2494
     ori $v0, $zero, 0x28
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B2494:
    lh $s0, 0x2($s5)
    ori $v0, $zero, 0xB9
    bne $s0, $v0, .L801B2534
     nop
    lui $a0, %hi(DrawOmnislashLeapGlow)
    addiu $a0, $a0, %lo(DrawOmnislashLeapGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x80
    lui $at, %hi(D_80162D8C)
    addiu $at, $at, %lo(D_80162D8C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x2($s5)
    nop
    bne $v0, $s0, .L801B2534
     ori $v0, $zero, 0x28
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x241
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B2534:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xDB
    bne $v1, $v0, .L801B25A8
     ori $v0, $zero, 0xAB
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x189
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xAB
.L801B25A8:
    bne $v1, $v0, .L801B266C
     nop
    lui $a0, %hi(DrawOmnislashLeapRing)
    addiu $a0, $a0, %lo(DrawOmnislashLeapRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x28
    sh $zero, 0x6($s2)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x30
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B266C:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0xAB
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B26D8
     addiu $s0, $sp, 0x40
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D16)
    addiu $at, $at, %lo(D_80151D16)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x64
    ori $a2, $zero, 0x64
    jal StartOmnislashDust
     ori $a3, $zero, 0x1
.L801B26D8:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xA9
    bne $v1, $v0, .L801B2724
     ori $v0, $zero, 0xFA
    lui $a0, %hi(DrawOmnislashBackdrop)
    addiu $a0, $a0, %lo(DrawOmnislashBackdrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $v0, $zero, -0x3E8
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x3E80
    sh $zero, 0x4($s2)
    sh $v0, 0x8($s2)
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xFA
.L801B2724:
    bne $v1, $v0, .L801B273C
     nop
    lui $a0, %hi(FlashOmnislashScreen)
    addiu $a0, $a0, %lo(FlashOmnislashScreen)
    jal StartEffectTask
     nop
.L801B273C:
    lui $a0, %hi(omnislash_blow_number)
    lh $a0, %lo(omnislash_blow_number)($a0)
    nop
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B29EC
     sll $v0, $a0, 1
    lui $at, %hi(omnislash_blow_starts)
    addiu $at, $at, %lo(omnislash_blow_starts)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lh $v1, 0x2($s5)
    addiu $v0, $v0, 0x2A
    bne $v1, $v0, .L801B29EC
     nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $a2, 0x0($at)
    lui $a1, %hi(D_80151E48)
    addiu $a1, $a1, %lo(D_80151E48)
    addu $a0, $a2, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
    nop
    lui $at, %hi(omnislash_target_place)
    sh $v1, %lo(omnislash_target_place)($at)
    lhu $v1, 0x2($v0)
    nop
    lui $at, %hi(D_801DB376)
    sh $v1, %lo(D_801DB376)($at)
    lhu $v0, 0x4($v0)
    lui $at, %hi(omnislash_target)
    sh $a2, %lo(omnislash_target)($at)
    lui $at, %hi(D_801DB378)
    sh $v0, %lo(D_801DB378)($at)
    sll $v0, $v0, 16
    lh $v1, 0x8($s5)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B280C
     ori $v0, $zero, 0x800
    lui $at, %hi(omnislash_actor_turn)
    sh $zero, %lo(omnislash_actor_turn)($at)
    j .L801B2814
     nop
.L801B280C:
    lui $at, %hi(omnislash_actor_turn)
    sh $v0, %lo(omnislash_actor_turn)($at)
.L801B2814:
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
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
    lhu $s0, 0x0($at)
    lui $a0, %hi(omnislash_actor_turn)
    lh $a0, %lo(omnislash_actor_turn)($a0)
    jal rsin
     addiu $s0, $s0, 0x5DC
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    lui $a0, %hi(omnislash_actor_turn)
    lh $a0, %lo(omnislash_actor_turn)($a0)
    lui $v1, %hi(omnislash_target_place)
    lhu $v1, %lo(omnislash_target_place)($v1)
    lui $s1, %hi(omnislash_stand_place)
    addiu $s1, $s1, %lo(omnislash_stand_place)
    lui $at, %hi(D_801DB37E)
    sh $zero, %lo(D_801DB37E)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x0($s1)
    mult $v0, $s0
    ori $a1, $zero, 0x320
    lui $a2, 0x20
    ori $a2, $a2, 0x8020
    lui $t2, %hi(D_80151E48)
    addiu $t2, $t2, %lo(D_80151E48)
    ori $a3, $zero, 0x4
    lui $a0, %hi(actorWeapons)
    addiu $a0, $a0, %lo(actorWeapons)
    lui $v1, %hi(D_801DB378)
    lhu $v1, %lo(D_801DB378)($v1)
    lui $t1, %hi(omnislash_actor)
    lh $t1, %lo(omnislash_actor)($t1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sll $v0, $t1, 1
    addu $v0, $v0, $t1
    lui $at, %hi(D_801DB380)
    sh $v1, %lo(D_801DB380)($at)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $t1
    sll $v1, $v1, 2
    addu $t0, $v1, $t2
    lhu $v0, 0x0($s1)
    sll $t1, $t1, 6
    sh $v0, 0x0($t0)
    lui $v0, %hi(D_801DB37E)
    lhu $v0, %lo(D_801DB37E)($v0)
    addu $a0, $t1, $a0
    sh $v0, 0x2($t0)
    lui $v0, %hi(D_801DB380)
    lhu $v0, %lo(D_801DB380)($v0)
    addiu $t2, $t2, -0x8
    sh $v0, 0x4($t0)
    lui $v0, %hi(omnislash_actor_turn)
    lhu $v0, %lo(omnislash_actor_turn)($v0)
    lui $t0, %hi(omnislash_blow_number)
    lh $t0, %lo(omnislash_blow_number)($t0)
    addu $v1, $v1, $t2
    sh $zero, 0x0($v1)
    sh $zero, 0x4($v1)
    sll $t0, $t0, 1
    sh $v0, 0x2($v1)
    lui $v0, %hi(omnislash_blow_starts)
    addiu $v0, $v0, %lo(omnislash_blow_starts)
    addu $t1, $t0, $v0
    addu $v0, $v0, $t0
    lui $at, %hi(omnislash_blow_lands)
    addiu $at, $at, %lo(omnislash_blow_lands)
    addu $at, $at, $t0
    lhu $v1, 0x0($at)
    lhu $t0, 0x0($t1)
    lh $v0, 0x2($v0)
    lh $t1, 0x0($t1)
    subu $v1, $v1, $t0
    subu $v0, $v0, $t1
    lui $at, %hi(omnislash_frames_to_hit)
    sh $v1, %lo(omnislash_frames_to_hit)($at)
    jal StartWeaponTrail
     sw $v0, 0x10($sp)
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addiu $s0, $sp, 0x40
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D16)
    addiu $at, $at, %lo(D_80151D16)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xC8
    addiu $a2, $zero, -0x64
    jal StartOmnislashDust
     ori $a3, $zero, 0x4
.L801B29EC:
    lui $v0, %hi(omnislash_frames_to_hit)
    lh $v0, %lo(omnislash_frames_to_hit)($v0)
    nop
    blez $v0, .L801B32F8
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(omnislash_frames_to_hit)
    sh $v0, %lo(omnislash_frames_to_hit)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B32F8
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $v1, %hi(omnislash_target)
    lhu $v1, %lo(omnislash_target)($v1)
    lui $a1, %hi(omnislash_blow_number)
    lhu $a1, %lo(omnislash_blow_number)($a1)
    lui $a0, %hi(StartOmnislashSparks)
    addiu $a0, $a0, %lo(StartOmnislashSparks)
    sh $v1, 0x0($v0)
    jal StartEffectTask
     sh $a1, 0x10($v0)
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lui $v1, %hi(omnislash_target)
    lhu $v1, %lo(omnislash_target)($v1)
    lui $a0, %hi(omnislash_blow_number)
    lh $a0, %lo(omnislash_blow_number)($a0)
    addu $s2, $v0, $s0
    sh $v1, 0x1C($s2)
    sll $v1, $a0, 1
    lui $at, %hi(omnislash_spark_sizes)
    addiu $at, $at, %lo(omnislash_spark_sizes)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x18($s2)
    lui $at, %hi(omnislash_spark_times)
    addiu $at, $at, %lo(omnislash_spark_times)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0xE
    beq $a0, $v0, .L801B2F80
     addu $s3, $zero, $zero
    lui $a0, %hi(DrawOmnislashCut)
    addiu $a0, $a0, %lo(DrawOmnislashCut)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $s0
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
     addiu $a2, $s2, 0x4
    lui $v0, %hi(omnislash_blow_number)
    lh $v0, %lo(omnislash_blow_number)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(omnislash_cut_turns)
    addiu $at, $at, %lo(omnislash_cut_turns)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    lui $at, %hi(omnislash_cut_turns)
    addiu $at, $at, %lo(omnislash_cut_turns)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B2B48
     ori $v0, $zero, 0x400
    sh $v0, 0x38($sp)
    sh $zero, 0x3A($sp)
    j .L801B2B5C
     sh $zero, 0x3C($sp)
.L801B2B48:
    lui $v0, %hi(omnislash_actor_turn)
    lhu $v0, %lo(omnislash_actor_turn)($v0)
    sh $zero, 0x38($sp)
    sh $s0, 0x3C($sp)
    sh $v0, 0x3A($sp)
.L801B2B5C:
    lhu $v0, 0x38($sp)
    lui $v1, %hi(omnislash_blow_number)
    lh $v1, %lo(omnislash_blow_number)($v1)
    sh $v0, 0xC($s2)
    lhu $v0, 0x3A($sp)
    nop
    sh $v0, 0xE($s2)
    lhu $v0, 0x3C($sp)
    sll $v1, $v1, 1
    sh $v0, 0x10($s2)
    lui $at, %hi(omnislash_cut_sizes)
    addiu $at, $at, %lo(omnislash_cut_sizes)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x4
    sh $zero, 0x1A($s2)
    sh $v0, 0x14($s2)
    sh $a0, 0x18($s2)
    lui $at, %hi(omnislash_streak_counts)
    addiu $at, $at, %lo(omnislash_streak_counts)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(omnislash_streak_counts)
    addiu $at, $at, %lo(omnislash_streak_counts)
    addu $at, $at, $v1
    lhu $s4, 0x0($at)
    blez $v0, .L801B2D94
     sll $v0, $s4, 1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2BEC
     nop
    break 7
.L801B2BEC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2C04
     lui $at, 0x8000
    bne $v1, $at, .L801B2C04
     nop
    break 6
.L801B2C04:
    mflo $a0
    blez $v0, .L801B2D94
     addu $s3, $zero, $zero
    addu $s6, $a0, $zero
.L801B2C14:
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    addu $s0, $v0, $zero
    mult $s0, $v1
    lui $a0, %hi(DrawOmnislashStreak)
    addiu $a0, $a0, %lo(DrawOmnislashStreak)
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal StartEffectTask
     addiu $s0, $s0, 0xC8
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    mult $v0, $s6
    mflo $s1
    jal rsin
     addu $a0, $s1, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    sh $zero, 0x42($sp)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x40($sp)
    mult $v0, $s0
    addiu $a0, $sp, 0x38
    addiu $a1, $sp, 0x18
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrix
     sh $v0, 0x44($sp)
    addiu $a0, $sp, 0x18
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x18
    addiu $a0, $sp, 0x40
    addiu $a1, $s2, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    jal func_80042BE0
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 13
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2000
    sh $v0, 0x18($s2)
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    slt $a1, $a1, $v0
    bne $a1, $zero, .L801B2C14
     nop
.L801B2D94:
    lui $v0, %hi(omnislash_blow_number)
    lh $v0, %lo(omnislash_blow_number)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(omnislash_ring_sizes)
    addiu $at, $at, %lo(omnislash_ring_sizes)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(omnislash_ring_sizes)
    addiu $at, $at, %lo(omnislash_ring_sizes)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    blez $v1, .L801B2E30
     nop
    lui $a0, %hi(DrawOmnislashTargetRing)
    addiu $a0, $a0, %lo(DrawOmnislashTargetRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    sh $zero, 0x6($s2)
    sh $s0, 0x18($s2)
.L801B2E30:
    lui $v1, %hi(omnislash_blow_number)
    lh $v1, %lo(omnislash_blow_number)($v1)
    nop
    slti $v0, $v1, 0xE
    beq $v0, $zero, .L801B2ED4
     nop
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L801B2E74
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B2ED4
     nop
.L801B2E74:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(omnislash_stage_colours)
    addiu $at, $at, %lo(omnislash_stage_colours)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(stage_colour_red)
    sb $v1, %lo(stage_colour_red)($at)
    lui $at, %hi(D_801DB2F6)
    addiu $at, $at, %lo(D_801DB2F6)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(stage_colour_green)
    sb $v1, %lo(stage_colour_green)($at)
    lui $at, %hi(D_801DB2F8)
    addiu $at, $at, %lo(D_801DB2F8)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
.L801B2ED4:
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0x28
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    lui $s0, %hi(D_80151E20)
    addiu $s0, $s0, %lo(D_80151E20)
    sh $v0, 0x0($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    jal GetSoundPan
     addiu $a0, $a0, 0x28
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x13C
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    jal GetSoundPan
     addiu $a0, $a0, 0x28
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L801B3250
     ori $v0, $zero, 0x1B
.L801B2F80:
    lui $a0, %hi(DrawOmnislashLastCut)
    addiu $a0, $a0, %lo(DrawOmnislashLastCut)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    sll $v0, $s3, 16
    sra $v0, $v0, 7
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x6
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $zero, 0xC($s2)
    sh $zero, 0xE($s2)
    lui $a0, %hi(D_801DB250)
    lhu $a0, %lo(D_801DB250)($a0)
    slti $v1, $v1, 0x4
    sh $zero, 0x1A($s2)
    sh $v0, 0x14($s2)
    bne $v1, $zero, .L801B2F80
     sh $a0, 0x18($s2)
    lui $v0, %hi(D_801DB2D0)
    lh $v0, %lo(D_801DB2D0)($v0)
    nop
    blez $v0, .L801B31A8
     addu $s3, $zero, $zero
.L801B3034:
    lui $a0, %hi(DrawOmnislashStreak)
    addiu $a0, $a0, %lo(DrawOmnislashStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    sh $zero, 0x40($sp)
    jal func_80042BE0
     sh $zero, 0x42($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    jal func_80042BE0
     sh $v0, 0x44($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B30F0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B30F0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3110
     addiu $a0, $sp, 0x38
    addiu $v0, $v1, 0xFFF
.L801B3110:
    addiu $a1, $sp, 0x18
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x3A($sp)
    jal RotMatrix
     sh $zero, 0x3C($sp)
    addiu $a0, $sp, 0x18
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x18
    addiu $a0, $sp, 0x40
    addiu $a1, $s2, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L801B3170
     addu $v1, $a0, $zero
    addiu $v1, $a0, 0x1FFF
.L801B3170:
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sra $v1, $v1, 13
    sll $v1, $v1, 13
    subu $v1, $a0, $v1
    addiu $v1, $v1, 0x6000
    sll $v0, $v0, 16
    sh $v1, 0x18($s2)
    lui $v1, %hi(D_801DB2D0)
    lh $v1, %lo(D_801DB2D0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3034
     nop
.L801B31A8:
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0x28
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    lui $s0, %hi(D_80151E20)
    addiu $s0, $s0, %lo(D_80151E20)
    sh $v0, 0x0($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    jal GetSoundPan
     addiu $a0, $a0, 0x28
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x285
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(omnislash_actor)
    lh $v1, %lo(omnislash_actor)($v1)
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    jal GetSoundPan
     addiu $a0, $a0, 0x28
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x22A
.L801B3250:
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(omnislash_blow_number)
    lh $v0, %lo(omnislash_blow_number)($v0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B32E0
     nop
    lui $a0, %hi(DrawOmnislashWave)
    addiu $a0, $a0, %lo(DrawOmnislashWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(omnislash_target)
    lh $a0, %lo(omnislash_target)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    ori $v0, $zero, 0x3000
    sh $v0, 0x18($s2)
    sh $zero, 0x1A($s2)
.L801B32E0:
    lui $v0, %hi(omnislash_blow_number)
    lhu $v0, %lo(omnislash_blow_number)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(omnislash_blow_number)
    sh $v0, %lo(omnislash_blow_number)($at)
.L801B32F8:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x109
    bne $v1, $v0, .L801B3324
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B3324:
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x118
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B335C
     ori $v0, $zero, 0x1
    lui $at, %hi(omnislash_over)
    sh $v0, %lo(omnislash_over)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s5)
.L801B335C:
    lw $ra, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_bushin2 801B352C StartOmnislash
# WHAT IT DOES: Starts Omnislash and gives the stage a dark red light.
# HOW: Sends the textures to video memory. Works out a place 1500 units and the body's radius in front of the first target, and a quarter of the way
#      there as the step of the run. The stage fades to red 96 in 10 frames, the effect takes the camera, and the list of the streaks is emptied.
# Entry: the mask of the targets, the actor. Exit: nothing.
.section .text.StartOmnislash, "ax", @progbits
.globl StartOmnislash
StartOmnislash:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(OmnislashPacketBufferTask)
    addiu $a0, $a0, %lo(OmnislashPacketBufferTask)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(omnislash_textures)
    addiu $a0, $a0, %lo(omnislash_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    lui $a1, %hi(omnislash_targets_center)
    addiu $a1, $a1, %lo(omnislash_targets_center)
    lui $at, %hi(omnislash_target_mask)
    sh $a0, %lo(omnislash_target_mask)($at)
    lui $at, %hi(omnislash_actor)
    sh $s0, %lo(omnislash_actor)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunOmnislash)
    addiu $a0, $a0, %lo(RunOmnislash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a2, %hi(effect_tasks)
    addiu $a2, $a2, %lo(effect_tasks)
    lui $a1, %hi(D_80151E48)
    addiu $a1, $a1, %lo(D_80151E48)
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    lhu $a0, 0x0($v1)
    addu $a3, $v0, $a2
    sh $a0, 0x4($a3)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x6($a3)
    lhu $v0, 0x4($v1)
    lui $a2, %hi(effectTargetList)
    addiu $a2, $a2, %lo(effectTargetList)
    sh $v0, 0x8($a3)
    lbu $a0, 0x0($a2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0xC($a3)
    lbu $a0, 0x0($a2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $v0, 0x2($v0)
    nop
    sh $v0, 0xE($a3)
    lbu $a0, 0x0($a2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lhu $a1, 0x4($v0)
    nop
    sh $a1, 0x10($a3)
    lbu $a0, 0x0($a2)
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
    sll $a1, $a1, 16
    addiu $v1, $v0, 0x5DC
    lh $v0, 0x8($a3)
    sra $a1, $a1, 16
    slt $v0, $a1, $v0
    beq $v0, $zero, .L801B36F0
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    j .L801B36F8
     addu $a1, $a1, $v0
.L801B36F0:
    sra $v0, $v0, 16
    subu $a1, $a1, $v0
.L801B36F8:
    lh $v1, 0xC($a3)
    lh $v0, 0x4($a3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B3714
     sh $a1, 0x10($a3)
    addiu $v0, $v0, 0x3
.L801B3714:
    lh $a0, 0x10($a3)
    lh $v1, 0x8($a3)
    sra $v0, $v0, 2
    sh $v0, 0xC($a3)
    subu $v0, $a0, $v1
    bgez $v0, .L801B3734
     ori $a0, $zero, 0x1000
    addiu $v0, $v0, 0x3
.L801B3734:
    sra $v0, $v0, 2
    sh $v0, 0x10($a3)
    ori $v0, $zero, 0x60
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    jal StartOmnislashStreaks
     nop
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
