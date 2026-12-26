# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_choco0 801B1614 MoveChocoboMog
# WHAT IT DOES: Moves the chocobo with the moogle.
# HOW: For sixty frames it runs from far away to the middle of the targets. Nineteen frames later it stands to one side, a quarter
#      turned. The task ends after 130 frames.
# Entry: nothing; the running task holds the frame. Exit: the summon's place and turn among the actors.
.section .text.MoveChocoboMog, "ax", @progbits
.globl MoveChocoboMog
MoveChocoboMog:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1748
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x3C
    beq $v0, $zero, .L801B1680
     sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x3A98
    lui $at, %hi(D_801E5760)
    sh $v0, %lo(D_801E5760)($at)
    j .L801B16D8
     nop
.L801B1680:
    addiu $v1, $v1, -0x3C
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B16A8
     ori $v0, $zero, 0x13
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x32
    bne $v0, $zero, .L801B16D8
     addiu $v0, $zero, -0x1
    j .L801B1748
     sh $v0, 0x0($s1)
.L801B16A8:
    bne $v1, $v0, .L801B16D8
     addiu $v0, $zero, -0x1388
    lui $a0, %hi(D_80153D1A)
    addiu $a0, $a0, %lo(D_80153D1A)
    lui $at, %hi(D_801E5760)
    sh $v0, %lo(D_801E5760)($at)
    lhu $v0, 0x0($a0)
    addiu $v1, $zero, -0x2EE
    lui $at, %hi(chocobo_mog_place)
    sh $v1, %lo(chocobo_mog_place)($at)
    addiu $v0, $v0, 0x400
    sh $v0, 0x0($a0)
.L801B16D8:
    lui $s0, %hi(chocobo_mog_space)
    addiu $s0, $s0, %lo(chocobo_mog_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(chocobo_work)
    lw $a1, %lo(chocobo_work)($a1)
    lui $a0, %hi(chocobo_mog_place)
    addiu $a0, $a0, %lo(chocobo_mog_place)
    jal RotTrans
     addiu $a2, $a1, 0x10
    lui $v1, %hi(chocobo_work)
    lw $v1, %lo(chocobo_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    lui $at, %hi(battle_creature_place)
    sh $v0, %lo(battle_creature_place)($at)
    lhu $v0, 0x4($v1)
    lui $at, %hi(D_80153D22)
    sh $v0, %lo(D_80153D22)($at)
    lhu $v0, 0x8($v1)
    lui $at, %hi(D_80153D24)
    sh $v0, %lo(D_80153D24)($at)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1748:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_choco0 801B1760 DrawChocoboMogStars
# WHAT IT DOES: Draws the four stars that turn above the chocobo after the crash.
# HOW: They stand a quarter turn apart on a circle round the task's place. The circle turns a little in every frame, for 35 frames.
# Entry: nothing; the running task holds the middle and the angle. Exit: the packet pointer moves on.
.section .text.DrawChocoboMogStars, "ax", @progbits
.globl DrawChocoboMogStars
DrawChocoboMogStars:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $s1, 0xE($s0)
.L801B1794:
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addiu $s1, $s1, 0x400
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    lhu $v1, 0x4($s0)
    lui $a1, %hi(chocobo_star_place)
    lw $a1, %lo(chocobo_star_place)($a1)
    addu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lhu $v0, 0x6($s0)
    addiu $s2, $s2, 0x1
    jal rcos
     sh $v0, 0x2($a1)
    ori $a1, $zero, 0x500
    addu $a2, $zero, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    lhu $v1, 0x8($s0)
    lui $a0, %hi(chocobo_star_place)
    lw $a0, %lo(chocobo_star_place)($a0)
    addu $v1, $v1, $v0
    jal SetChocoboMogSpriteMatrix
     sh $v1, 0x4($a0)
    lui $a0, %hi(chocobo_star_request)
    addiu $a0, $a0, %lo(chocobo_star_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B1794
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B18A0
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B1890
     addiu $v0, $zero, -0x1
    j .L801B18A0
     sh $v0, 0x0($s0)
.L801B1890:
    lhu $v0, 0xE($s0)
    nop
    addiu $v0, $v0, 0x40
    sh $v0, 0xE($s0)
.L801B18A0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_choco0 801B1B40 DrawChocoboMogEyes
# WHAT IT DOES: Draws the dizzy eyes of the chocobo.
# HOW: Two sprites with eight pictures each at fixed places on the chocobo's head. They are drawn behind all else, for fifty frames.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.DrawChocoboMogEyes, "ax", @progbits
.globl DrawChocoboMogEyes
DrawChocoboMogEyes:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_80153FD0)
    addiu $s0, $s0, %lo(D_80153FD0)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s3, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(chocobo_eye_place_a)
    addiu $a0, $a0, %lo(chocobo_eye_place_a)
    lui $s0, %hi(D_801E5938)
    addiu $s0, $s0, %lo(D_801E5938)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    lui $a0, %hi(chocobo_eye_place_b)
    addiu $a0, $a0, %lo(chocobo_eye_place_b)
    lui $s2, %hi(D_801E5958)
    addiu $s2, $s2, %lo(D_801E5958)
    addu $a1, $s2, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    addiu $s0, $s0, -0x14
    addu $a0, $s0, $zero
    lhu $v0, 0x2($s3)
    lui $s1, %hi(D_801E596C)
    addiu $s1, $s1, %lo(D_801E596C)
    andi $v0, $v0, 0x7
    jal SetRotMatrix
     sh $v0, 0x0($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s1, $s1, -0x8
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    addiu $s2, $s2, -0x14
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1C88
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B1C88
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1C88:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_choco0 801B1CA8 RunChocoboMogScene
# WHAT IT DOES: Runs the timetable of the summon.
# HOW: The battle is told to bring the summon in; then come the run with its smoke, the crash with its picture and smoke, the stars and
#      the eyes. At last the battle is told to take the summon away, and the targets show the hit.
# Entry: nothing; the running task holds the frame. Exit: the summon's space as the camera sees it.
.section .text.RunChocoboMogScene, "ax", @progbits
.globl RunChocoboMogScene
RunChocoboMogScene:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(chocobo_mog_space)
    addiu $a1, $a1, %lo(chocobo_mog_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(chocobo_mog_view)
    addiu $a2, $a2, %lo(chocobo_mog_view)
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1F4C
     nop
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801B1D5C
     ori $v0, $zero, 0x4
    bne $s0, $v0, .L801B1F3C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    sh $zero, 0x4($v0)
    sh $zero, 0x6($v0)
    lui $v1, %hi(D_801E59EC)
    lhu $v1, %lo(D_801E59EC)($v1)
    nop
    addiu $v1, $v1, -0x3A98
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801E5756)
    lhu $v1, %lo(D_801E5756)($v1)
    nop
    addiu $v1, $v1, 0x800
    j .L801B1F3C
     sh $v1, 0x10($v0)
.L801B1D5C:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B1DB8
     nop
    bne $s0, $zero, .L801B1F3C
     nop
    lui $a0, %hi(StartChocoboMogRunSmoke)
    addiu $a0, $a0, %lo(StartChocoboMogRunSmoke)
    jal StartEffectTask
     nop
    lui $a0, %hi(MoveChocoboMog)
    addiu $a0, $a0, %lo(MoveChocoboMog)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x24F
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x24D
    jal PlayEffectSound
     ori $a3, $zero, 0x24E
    j .L801B1F3C
     nop
.L801B1DB8:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B1F3C
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B1F3C
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B1E50
     nop
    bne $s0, $zero, .L801B1E0C
     ori $v0, $zero, 0x13
    lui $a0, %hi(RunChocoboMogCrashPicture)
    addiu $a0, $a0, %lo(RunChocoboMogCrashPicture)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartChocoboMogCrashSmoke)
    addiu $a0, $a0, %lo(StartChocoboMogCrashSmoke)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x13
.L801B1E0C:
    bne $s0, $v0, .L801B1E28
     addu $a1, $zero, $zero
    lui $a0, %hi(chocobo_cleared_area)
    addiu $a0, $a0, %lo(chocobo_cleared_area)
    addu $a2, $zero, $zero
    jal ImageQueueClear
     addu $a3, $zero, $zero
.L801B1E28:
    bne $s0, $zero, .L801B1F3C
     ori $v0, $zero, 0x252
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x250
    jal PlayEffectSound
     ori $a3, $zero, 0x251
    j .L801B1F3C
     nop
.L801B1E50:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B1EAC
     nop
    bne $s0, $zero, .L801B1F3C
     nop
    lui $a0, %hi(DrawChocoboMogStars)
    addiu $a0, $a0, %lo(DrawChocoboMogStars)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawChocoboMogEyes)
    addiu $a0, $a0, %lo(DrawChocoboMogEyes)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $v1, $zero, 0x32
    sh $v1, 0x4($v0)
    addiu $v1, $zero, -0x1F4
    sh $v1, 0x6($v0)
    addiu $v1, $zero, -0x1388
    jal StartEffectTask
     sh $v1, 0x8($v0)
    j .L801B1F3C
     nop
.L801B1EAC:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B1F3C
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B1EE0
     ori $v0, $zero, 0x12
    bne $s0, $v0, .L801B1F3C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B1F3C
     nop
.L801B1EE0:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B1F34
     nop
    bne $s0, $zero, .L801B1F3C
     addu $s0, $zero, $zero
.L801B1EF8:
    lui $v0, %hi(chocobo_mog_targets)
    lw $v0, %lo(chocobo_mog_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1F1C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1F1C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B1F3C
     nop
    j .L801B1EF8
     nop
.L801B1F34:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1F3C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1F4C:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_choco0 801B1F68 StartChocoboMogScene
# WHAT IT DOES: Starts the summon Choco/Mog.
# HOW: Sends the pictures to the texture memory and makes the summon's space: at the depth of the targets' middle, turned to the side the
#      targets are on. Then it starts the timetable and one of two camera scripts.
# Entry: the targets as bits, the actor's number. Exit: nothing.
.section .text.StartChocoboMogScene, "ax", @progbits
.globl StartChocoboMogScene
StartChocoboMogScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(chocobo_mog_textures)
    addiu $a0, $a0, %lo(chocobo_mog_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(chocobo_mog_targets)
    sw $a0, %lo(chocobo_mog_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $a1, %hi(D_801E59E4)
    addiu $a1, $a1, %lo(D_801E59E4)
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    lh $a0, 0x14($sp)
    sll $v0, $v0, 2
    lui $at, %hi(D_801E59E8)
    sw $zero, %lo(D_801E59E8)($at)
    sw $zero, 0x0($a1)
    lui $at, %hi(D_801E59EC)
    sw $a0, %lo(D_801E59EC)($at)
    lui $at, %hi(D_80151A50)
    addu $at, $at, $v0
    lh $v0, %lo(D_80151A50)($at)
    nop
    slt $a0, $a0, $v0
    beq $a0, $zero, .L801B2010
     addiu $s0, $a1, -0x14
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801E5756)
    sh $v0, %lo(D_801E5756)($at)
.L801B2010:
    lui $a0, %hi(chocobo_mog_turn)
    addiu $a0, $a0, %lo(chocobo_mog_turn)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(RunChocoboMogScene)
    addiu $a0, $a0, %lo(RunChocoboMogScene)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(chocobo_mog_camera_script_b)
    addiu $a0, $a0, %lo(chocobo_mog_camera_script_b)
    beq $v0, $zero, .L801B2054
     addu $a1, $s0, $zero
    lui $a0, %hi(chocobo_mog_camera_script_a)
    addiu $a0, $a0, %lo(chocobo_mog_camera_script_a)
.L801B2054:
    jal StartChocoboMogCamera
     addu $a2, $s1, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
