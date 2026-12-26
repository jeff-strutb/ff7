# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801BD718 LoadKnightsFile
# WHAT IT DOES: Asks the battle to load one of the summon's files.
# HOW: Sends a message with the file's number and where it goes.
# Entry: the number, the place. Exit: nothing.
.section .text.LoadKnightsFile, "ax", @progbits
.globl LoadKnightsFile
LoadKnightsFile:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    sh $s0, 0x10($v0)
    sw $s1, 0xC($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BD758 PlayKnightSounds
# WHAT IT DOES: Plays a knight's sounds after a wait.
# HOW: The first two are played always, the third one only when it is given.
# Entry: nothing; the running task holds the wait and the sounds. Exit: nothing.
.section .text.PlayKnightSounds, "ax", @progbits
.globl PlayKnightSounds
PlayKnightSounds:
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
    bne $a0, $zero, .L801BD7E8
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $v0, 0x0($s0)
    nop
    bne $v1, $v0, .L801BD7D8
     ori $a0, $zero, 0x28
    lh $a2, 0x4($s0)
    jal PlayEffectSound
     ori $a1, $zero, 0x40
    ori $a0, $zero, 0x29
    lh $a2, 0x6($s0)
    jal PlayEffectSound
     ori $a1, $zero, 0x40
    lh $a2, 0x8($s0)
    nop
    beq $a2, $zero, .L801BD7D0
     ori $a0, $zero, 0x2A
    jal PlayEffectSound
     ori $a1, $zero, 0x40
.L801BD7D0:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801BD7D8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801BD7E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801BD7FC StartKnightSounds
# WHAT IT DOES: Has two or three sounds played after a wait.
# HOW: Takes a free task and gives it the wait and the sounds.
# Entry: the frames to wait, the sounds; the last can be 0. Exit: nothing.
.section .text.StartKnightSounds, "ax", @progbits
.globl StartKnightSounds
StartKnightSounds:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    lui $a0, %hi(PlayKnightSounds)
    addiu $a0, $a0, %lo(PlayKnightSounds)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s3, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x0($v0)
    sh $s1, 0x4($v0)
    sh $s2, 0x6($v0)
    sh $s3, 0x8($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801BD870 RunKnightsScene
# WHAT IT DOES: Runs the whole summon: starts each part in its frame.
# HOW: First gives this frame its buffer for the tunnel and works out the summon's matrix. Then finds the part the frame is in, by taking off the
#      length of one part after the other. Each knight's file is loaded while an earlier part is seen. At the end the battle's own
#      camera is started again.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnightsScene, "ax", @progbits
.globl RunKnightsScene
RunKnightsScene:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(knights_space)
    addiu $a1, $a1, %lo(knights_space)
    lui $a3, %hi(tunnel_buffer_side)
    lw $a3, %lo(tunnel_buffer_side)($a3)
    lui $a2, %hi(knights_view)
    addiu $a2, $a2, %lo(knights_view)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(tunnel_sections_drawn)
    sw $zero, %lo(tunnel_sections_drawn)($at)
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 9
    lui $v1, %hi(tunnel_buffers)
    addiu $v1, $v1, %lo(tunnel_buffers)
    addu $v0, $v0, $v1
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    xori $a3, $a3, 0x1
    lui $at, %hi(tunnel_packet_pointer)
    sw $v0, %lo(tunnel_packet_pointer)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $at, %hi(tunnel_buffer_side)
    sw $a3, %lo(tunnel_buffer_side)($at)
    sll $v1, $v1, 5
    jal CompMatrix
     addu $s1, $v1, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BE864
     nop
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801BD9EC
     ori $v0, $zero, 0xA
    bne $s0, $v0, .L801BE854
     nop
    lui $a0, %hi(RunKnightsCrater)
    addiu $a0, $a0, %lo(RunKnightsCrater)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartKnightsGroundBits)
    addiu $a0, $a0, %lo(StartKnightsGroundBits)
    jal StartEffectTask
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s0, %hi(StartKnightsTargetTask)
    addiu $s0, $s0, %lo(StartKnightsTargetTask)
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    jal ForEachTarget
     addu $a3, $s0, $zero
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    lui $v1, %hi(knights_moved_targets)
    lh $v1, %lo(knights_moved_targets)($v1)
    nor $v0, $zero, $v0
    and $a0, $v1, $v0
    beq $a0, $zero, .L801BD9A0
     addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ForEachTarget
     addu $a3, $s0, $zero
.L801BD9A0:
    ori $a0, $zero, 0x32
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xA
    jal StartKnightsShake
     ori $a3, $zero, 0x1E
    ori $a0, $zero, 0x28
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2B1
    ori $a0, $zero, 0x29
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2B2
    ori $a0, $zero, 0x2A
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2B3
    j .L801BE854
     nop
.L801BD9EC:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BDA1C
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $a0, %hi(RunKnightsTube)
    addiu $a0, $a0, %lo(RunKnightsTube)
    jal StartEffectTask
     nop
    j .L801BE854
     nop
.L801BDA1C:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BDADC
     nop
    bne $s0, $zero, .L801BDA5C
     ori $v0, $zero, 0x1D
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x1E
    ori $v0, $zero, 0x1D
.L801BDA5C:
    bne $s0, $v0, .L801BDABC
     nop
    ori $a0, $zero, 0x4
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $v1, %hi(D_80154779)
    addiu $v1, $v1, %lo(D_80154779)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801BDA84:
    lui $v0, %hi(knights_moved_targets)
    lh $v0, %lo(knights_moved_targets)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BDAB0
     addiu $a0, $a0, 0x1
    lbu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x4
    sb $v0, 0x0($v1)
.L801BDAB0:
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801BDA84
     addiu $v1, $v1, 0xB9C
.L801BDABC:
    bne $s0, $zero, .L801BE804
     ori $v0, $zero, 0x1C
    lui $a1, %hi(knights_textures)
    addiu $a1, $a1, %lo(knights_textures)
    jal LoadKnightsFile
     ori $a0, $zero, 0xB
    j .L801BE804
     ori $v0, $zero, 0x1C
.L801BDADC:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801BDB54
     nop
    bne $s0, $zero, .L801BDB1C
     ori $v0, $zero, 0x1
    lui $a0, %hi(StartKnightsFlight1)
    addiu $a0, $a0, %lo(StartKnightsFlight1)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x2B4
    ori $a2, $zero, 0x2B5
    jal StartKnightSounds
     ori $a3, $zero, 0x2D2
    ori $v0, $zero, 0x1
.L801BDB1C:
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0xC
    j .L801BE854
     nop
.L801BDB54:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801BDBE8
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight1)
    addiu $a2, $a2, %lo(RunKnight1)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(next_knight_slot)
    sw $v0, %lo(next_knight_slot)($at)
    j .L801BE854
     nop
.L801BDBE8:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x31
    beq $v0, $zero, .L801BDC30
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0xD
    j .L801BE854
     nop
.L801BDC30:
    addiu $s0, $s0, -0x31
    bltz $s0, .L801BE854
     slti $v0, $s0, 0x20
    beq $v0, $zero, .L801BDCB8
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight2)
    addiu $a2, $a2, %lo(RunKnight2)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x2B6
    ori $a2, $zero, 0x2B7
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BDCB8:
    addiu $s0, $s0, -0x20
    slti $v0, $s0, 0x1B
    beq $v0, $zero, .L801BDD1C
     nop
    bne $s0, $zero, .L801BDCE4
     ori $v0, $zero, 0x1
    lui $a0, %hi(StartKnightsFlight2)
    addiu $a0, $a0, %lo(StartKnightsFlight2)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801BDCE4:
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0xE
    j .L801BE854
     nop
.L801BDD1C:
    addiu $s0, $s0, -0x1B
    slti $v0, $s0, 0x21
    beq $v0, $zero, .L801BDDA0
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight3)
    addiu $a2, $a2, %lo(RunKnight3)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x2B8
    ori $a2, $zero, 0x2B9
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     ori $a3, $zero, 0x2D3
.L801BDDA0:
    addiu $s0, $s0, -0x21
    slti $v0, $s0, 0xB
    beq $v0, $zero, .L801BDDE8
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0xF
    j .L801BE854
     nop
.L801BDDE8:
    addiu $s0, $s0, -0xB
    slti $v0, $s0, 0x22
    beq $v0, $zero, .L801BDE6C
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight4)
    addiu $a2, $a2, %lo(RunKnight4)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x23
    ori $a1, $zero, 0x2BA
    ori $a2, $zero, 0x2BB
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BDE6C:
    addiu $s0, $s0, -0x22
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BDED0
     nop
    bne $s0, $zero, .L801BDE98
     ori $v0, $zero, 0x1
    lui $a0, %hi(StartKnightsFlight3)
    addiu $a0, $a0, %lo(StartKnightsFlight3)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801BDE98:
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x10
    j .L801BE854
     nop
.L801BDED0:
    addiu $s0, $s0, -0x1E
    bltz $s0, .L801BE854
     slti $v0, $s0, 0x23
    beq $v0, $zero, .L801BDF58
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight5)
    addiu $a2, $a2, %lo(RunKnight5)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2BC
    ori $a2, $zero, 0x2BD
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BDF58:
    addiu $s0, $s0, -0x23
    slti $v0, $s0, 0x10
    beq $v0, $zero, .L801BDFA0
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x11
    j .L801BE854
     nop
.L801BDFA0:
    addiu $s0, $s0, -0x10
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801BE024
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight6)
    addiu $a2, $a2, %lo(RunKnight6)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2BE
    ori $a2, $zero, 0x2BF
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE024:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x25
    beq $v0, $zero, .L801BE088
     nop
    bne $s0, $zero, .L801BE050
     ori $v0, $zero, 0x1
    lui $a0, %hi(StartKnightsFlight4)
    addiu $a0, $a0, %lo(StartKnightsFlight4)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801BE050:
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x12
    j .L801BE854
     nop
.L801BE088:
    addiu $s0, $s0, -0x25
    slti $v0, $s0, 0x6
    beq $v0, $zero, .L801BE10C
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight7)
    addiu $a2, $a2, %lo(RunKnight7)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2C0
    ori $a2, $zero, 0x2C1
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     ori $a3, $zero, 0x2D4
.L801BE10C:
    addiu $s0, $s0, -0x6
    slti $v0, $s0, 0x3A
    beq $v0, $zero, .L801BE154
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x13
    j .L801BE854
     nop
.L801BE154:
    addiu $s0, $s0, -0x3A
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L801BE1D8
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight8)
    addiu $a2, $a2, %lo(RunKnight8)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x2C2
    ori $a2, $zero, 0x2C3
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE1D8:
    addiu $s0, $s0, -0x7
    slti $v0, $s0, 0x24
    beq $v0, $zero, .L801BE23C
     nop
    bne $s0, $zero, .L801BE204
     ori $v0, $zero, 0x1
    lui $a0, %hi(StartKnightsFlight5)
    addiu $a0, $a0, %lo(StartKnightsFlight5)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
.L801BE204:
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x14
    j .L801BE854
     nop
.L801BE23C:
    addiu $s0, $s0, -0x24
    slti $v0, $s0, 0x8
    beq $v0, $zero, .L801BE2C0
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight9)
    addiu $a2, $a2, %lo(RunKnight9)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2C4
    ori $a2, $zero, 0x2C5
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE2C0:
    addiu $s0, $s0, -0x8
    slti $v0, $s0, 0x6C
    beq $v0, $zero, .L801BE320
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE300
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x15
.L801BE300:
    bne $s0, $zero, .L801BE854
     nop
    lui $a0, %hi(StartKnightsFlight6)
    addiu $a0, $a0, %lo(StartKnightsFlight6)
    jal StartEffectTask
     nop
    j .L801BE854
     nop
.L801BE320:
    addiu $s0, $s0, -0x6C
    bltz $s0, .L801BE854
     slti $v0, $s0, 0x9
    beq $v0, $zero, .L801BE3A8
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight10)
    addiu $a2, $a2, %lo(RunKnight10)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0xF
    ori $a1, $zero, 0x2C6
    ori $a2, $zero, 0x2C7
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE3A8:
    addiu $s0, $s0, -0x9
    slti $v0, $s0, 0x39
    beq $v0, $zero, .L801BE408
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE3E8
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x16
.L801BE3E8:
    bne $s0, $zero, .L801BE854
     nop
    lui $a0, %hi(StartKnightsFlight7)
    addiu $a0, $a0, %lo(StartKnightsFlight7)
    jal StartEffectTask
     nop
    j .L801BE854
     nop
.L801BE408:
    addiu $s0, $s0, -0x39
    bltz $s0, .L801BE854
     slti $v0, $s0, 0xA
    beq $v0, $zero, .L801BE490
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight11)
    addiu $a2, $a2, %lo(RunKnight11)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x2C8
    ori $a2, $zero, 0x2C9
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE490:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x33
    beq $v0, $zero, .L801BE4D8
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x17
    j .L801BE854
     nop
.L801BE4D8:
    addiu $s0, $s0, -0x33
    bltz $s0, .L801BE854
     slti $v0, $s0, 0xB
    beq $v0, $zero, .L801BE560
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight12)
    addiu $a2, $a2, %lo(RunKnight12)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x1E
    ori $a1, $zero, 0x2CA
    ori $a2, $zero, 0x2CB
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    j .L801BE68C
     addu $a3, $zero, $zero
.L801BE560:
    addiu $s0, $s0, -0xB
    slti $v0, $s0, 0x3C
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x3C
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801BE5B8
     nop
    bne $s0, $zero, .L801BE854
     ori $a0, $zero, 0x28
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2CC
    ori $a0, $zero, 0x29
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2CD
    ori $a0, $zero, 0x2A
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2CE
    j .L801BE854
     nop
.L801BE5B8:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801BE60C
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE854
     nop
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal LoadKnightsFile
     ori $a0, $zero, 0x18
    j .L801BE854
     nop
.L801BE60C:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x30
    beq $v0, $zero, .L801BE6A8
     nop
    bne $s0, $zero, .L801BE854
     nop
    lui $v1, %hi(next_knight_slot)
    lw $v1, %lo(next_knight_slot)($v1)
    lui $a2, %hi(RunKnight13)
    addiu $a2, $a2, %lo(RunKnight13)
    sll $v0, $v1, 2
    lui $at, %hi(knight_file_places)
    addiu $at, $at, %lo(knight_file_places)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 6
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(knights)
    addiu $v0, $v0, %lo(knights)
    jal StartKnight
     addu $a1, $a1, $v0
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x2CF
    ori $a2, $zero, 0x2D0
    lui $v0, %hi(next_knight_slot)
    lw $v0, %lo(next_knight_slot)($v0)
    ori $a3, $zero, 0x2D1
.L801BE68C:
    xori $v0, $v0, 0x1
    lui $at, %hi(next_knight_slot)
    sw $v0, %lo(next_knight_slot)($at)
    jal StartKnightSounds
     nop
    j .L801BE854
     nop
.L801BE6A8:
    addiu $s0, $s0, -0x30
    slti $v0, $s0, 0x12
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x12
    slti $v0, $s0, 0x36
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x36
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801BE794
     nop
    bne $s0, $zero, .L801BE854
     ori $a0, $zero, 0x4
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $a1, %hi(D_80154779)
    addiu $a1, $a1, %lo(D_80154779)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801BE72C:
    lui $v0, %hi(knights_moved_targets)
    lh $v0, %lo(knights_moved_targets)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BE76C
     nop
    lbu $v1, 0x0($a1)
    lui $at, %hi(knights_actor_flags)
    addiu $at, $at, %lo(knights_actor_flags)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    andi $v1, $v1, 0xFB
    andi $v0, $v0, 0x4
    or $v1, $v1, $v0
    sb $v1, 0x0($a1)
.L801BE76C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801BE72C
     addiu $a1, $a1, 0xB9C
    lui $a0, %hi(RunKnightsShell)
    addiu $a0, $a0, %lo(RunKnightsShell)
    jal StartEffectTask
     nop
    j .L801BE854
     nop
.L801BE794:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BE854
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801BE7D8
     ori $v0, $zero, 0xA
    bne $s0, $v0, .L801BE854
     ori $a0, $zero, 0x28
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x2D8
    j .L801BE854
     nop
.L801BE7D8:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801BE834
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L801BE804
     ori $v0, $zero, 0xD
    lui $a1, %hi(knights_textures)
    addiu $a1, $a1, %lo(knights_textures)
    jal LoadKnightsFile
     ori $a0, $zero, 0x19
    ori $v0, $zero, 0xD
.L801BE804:
    bne $s0, $v0, .L801BE854
     nop
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(knights_textures)
    addiu $a0, $a0, %lo(knights_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    j .L801BE854
     nop
.L801BE834:
    lui $a0, %hi(EndSpecialActionTask)
    addiu $a0, $a0, %lo(EndSpecialActionTask)
    jal StartDrawTask
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s1)
.L801BE854:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BE864:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BE87C StartKnightsScene
# WHAT IT DOES: Starts the summon Knights of the Round.
# HOW: Sends its textures to the texture memory. The summon's space has its middle at the depth of the targets and is turned to face them. Every
#      enemy's flags are kept. An enemy that stands on the same spot as a target is taken along with it. Then the tasks that run the summon and its
#      camera start.
# Entry: the targets, one bit for each; the actor that calls the summon. Exit: nothing.
.section .text.StartKnightsScene, "ax", @progbits
.globl StartKnightsScene
StartKnightsScene:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    addu $a1, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_801CBB28)
    addiu $s0, $s0, %lo(D_801CBB28)
    addu $a2, $zero, $zero
    sw $s1, 0x1C($sp)
    addiu $s1, $s0, -0x4
    sw $ra, 0x28($sp)
    lw $a0, 0x0($s0)
    addu $a3, $zero, $zero
    sll $a0, $a0, 2
    jal EffectTexturesLoad
     addu $a0, $a0, $s1
    lw $a1, 0x4($s0)
    addiu $s0, $s0, 0x4
    sll $a1, $a1, 2
    addu $a0, $a1, $s1
    jal ImageQueueLoad
     addu $a1, $a1, $s0
    lui $a1, %hi(D_801CBB30)
    lw $a1, %lo(D_801CBB30)($a1)
    nop
    sll $a1, $a1, 2
    addu $a0, $a1, $s1
    jal ImageQueueLoad
     addu $a1, $a1, $s0
    lui $a1, %hi(D_801CBB34)
    lw $a1, %lo(D_801CBB34)($a1)
    nop
    sll $a1, $a1, 2
    addu $a0, $a1, $s1
    jal ImageQueueLoad
     addu $a1, $a1, $s0
    sll $a0, $s2, 16
    sra $a0, $a0, 16
    lui $at, %hi(knights_targets)
    sh $s2, %lo(knights_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s3
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801BE974
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801EC32E)
    sh $v0, %lo(D_801EC32E)($at)
.L801BE974:
    lui $a0, %hi(knights_space_turn)
    addiu $a0, $a0, %lo(knights_space_turn)
    lui $a1, %hi(knights_space)
    addiu $a1, $a1, %lo(knights_space)
    jal RotMatrixYXZ
     nop
    ori $a3, $zero, 0x4
    lh $v0, 0x14($sp)
    lui $v1, %hi(knights_targets)
    lhu $v1, %lo(knights_targets)($v1)
    ori $t1, $zero, 0x2E70
    lui $at, %hi(knights_sharing_targets)
    sh $zero, %lo(knights_sharing_targets)($at)
    lui $at, %hi(D_801EC350)
    sw $v0, %lo(D_801EC350)($at)
    lui $at, %hi(knights_moved_targets)
    sh $v1, %lo(knights_moved_targets)($at)
.L801BE9B8:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $t1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(knights_actor_flags)
    addiu $at, $at, %lo(knights_actor_flags)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    nop
    srav $v0, $v0, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801BEACC
     nop
    lui $v0, %hi(knights_sharing_targets)
    lh $v0, %lo(knights_sharing_targets)($v0)
    nop
    srav $v0, $v0, $a3
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801BEACC
     nop
    ori $a1, $zero, 0x4
    addu $t0, $t1, $zero
    ori $a2, $zero, 0x2E70
.L801BEA20:
    beq $a3, $a1, .L801BEABC
     nop
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801BEABC
     nop
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801BEABC
     ori $v0, $zero, 0x1
    sllv $v0, $v0, $a1
    lui $at, %hi(knights_shared_with)
    addiu $at, $at, %lo(knights_shared_with)
    addu $at, $at, $a1
    sb $a3, 0x0($at)
    lui $v1, %hi(knights_moved_targets)
    lhu $v1, %lo(knights_moved_targets)($v1)
    lui $a0, %hi(knights_sharing_targets)
    lhu $a0, %lo(knights_sharing_targets)($a0)
    or $v1, $v1, $v0
    or $a0, $a0, $v0
    lui $at, %hi(knights_moved_targets)
    sh $v1, %lo(knights_moved_targets)($at)
    lui $at, %hi(knights_sharing_targets)
    sh $a0, %lo(knights_sharing_targets)($at)
.L801BEABC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801BEA20
     addiu $a2, $a2, 0xB9C
.L801BEACC:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L801BE9B8
     addiu $t1, $t1, 0xB9C
    lui $a0, %hi(RunKnightsScene)
    addiu $a0, $a0, %lo(RunKnightsScene)
    jal StartEffectTask
     nop
    lui $a0, %hi(knights_camera_script)
    addiu $a0, $a0, %lo(knights_camera_script)
    lui $a1, %hi(knights_space)
    addiu $a1, $a1, %lo(knights_space)
    jal StartKnightsCamera
     addu $a2, $s3, $zero
    lui $a0, %hi(D_801548BC)
    addiu $a0, $a0, %lo(D_801548BC)
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal MagicNothing
     addiu $a1, $a0, 0xB9C
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
