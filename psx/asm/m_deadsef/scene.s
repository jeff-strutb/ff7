# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B361C LeadDeadSephirothScene
# WHAT IT DOES: Runs the scene by its timetable.
# HOW: At first the stage goes darker and the flashes start. In 200 frames the body goes halfway to white and back three times; from frame 60 on rays
#      and glints come out of it. In frame 199 the body is taken apart, and in frame 200 its faces begin to fly away. In frame 650 the screen starts
#      to go white, and in frame 710 the party and Sephiroth are hidden and the scene is over.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.LeadDeadSephirothScene, "ax", @progbits
.globl LeadDeadSephirothScene
LeadDeadSephirothScene:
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
    bne $a0, $zero, .L801B3834
     addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0xC8
    beq $v0, $zero, .L801B378C
     nop
    bne $s0, $zero, .L801B36D8
     ori $v0, $zero, 0x3C
    ori $a0, $zero, 0x400
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lui $v0, %hi(first_enemy_look_flags)
    addiu $v0, $v0, %lo(first_enemy_look_flags)
    lhu $v1, 0x0($v0)
    lui $a0, %hi(FlashDeadSephirothTask)
    addiu $a0, $a0, %lo(FlashDeadSephirothTask)
    ori $v1, $v1, 0x2
    jal StartEffectTask
     sh $v1, 0x0($v0)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_8015477C)
    sb $v0, %lo(D_8015477C)($at)
    lui $at, %hi(D_8015477D)
    sb $v0, %lo(D_8015477D)($at)
    lui $at, %hi(D_8015477E)
    sb $v0, %lo(D_8015477E)($at)
    lui $at, %hi(D_80154768)
    sh $zero, %lo(D_80154768)($at)
    ori $v0, $zero, 0x3C
.L801B36D8:
    bne $s0, $v0, .L801B3704
     ori $v0, $zero, 0xC7
    lui $a0, %hi(StartDeadSephirothRaysTask)
    addiu $a0, $a0, %lo(StartDeadSephirothRaysTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartDeadSephirothGlintsTask)
    addiu $a0, $a0, %lo(StartDeadSephirothGlintsTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0xC7
.L801B3704:
    bne $s0, $v0, .L801B373C
     nop
    jal CutDeadSephiroth
     nop
    lui $a0, %hi(D_80154779)
    addiu $a0, $a0, %lo(D_80154779)
    lui $a1, %hi(first_enemy_look_flags)
    addiu $a1, $a1, %lo(first_enemy_look_flags)
    lbu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    ori $v0, $v0, 0x2
    andi $v1, $v1, 0xFFFD
    sb $v0, 0x0($a0)
    sh $v1, 0x0($a1)
.L801B373C:
    lui $a0, 0x51EB
    ori $a0, $a0, 0x851F
    sll $v1, $s0, 12
    sll $v0, $s0, 13
    addu $v0, $v0, $v1
    mult $v0, $a0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v0
    jal rsin
     addiu $a0, $a0, 0xC00
    addiu $v0, $v0, 0x1000
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    srl $v0, $v0, 2
    lui $at, %hi(D_80154768)
    sh $v0, %lo(D_80154768)($at)
    j .L801B3824
     nop
.L801B378C:
    addiu $s0, $s0, -0xC8
    slti $v0, $s0, 0x1FE
    beq $v0, $zero, .L801B37D8
     addu $a1, $zero, $zero
    bne $s0, $zero, .L801B37B8
     ori $v0, $zero, 0x1C2
    lui $a0, %hi(DissolveDeadSephirothTask)
    addiu $a0, $a0, %lo(DissolveDeadSephirothTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1C2
.L801B37B8:
    bne $s0, $v0, .L801B3824
     nop
    lui $a0, %hi(WhitenDeadSephirothScreenTask)
    addiu $a0, $a0, %lo(WhitenDeadSephirothScreenTask)
    jal StartDrawTask
     nop
    j .L801B3824
     nop
.L801B37D8:
    lui $v1, %hi(D_80154779)
    addiu $v1, $v1, %lo(D_80154779)
    lbu $v0, 0x0($v1)
    addiu $a0, $v1, -0x2E70
    andi $v0, $v0, 0xFD
    ori $v0, $v0, 0x4
    sb $v0, 0x0($v1)
.L801B37F4:
    lbu $v0, 0x0($a0)
    addiu $a1, $a1, 0x1
    andi $v0, $v0, 0xFD
    ori $v0, $v0, 0x4
    sb $v0, 0x0($a0)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801B37F4
     addiu $a0, $a0, 0xB9C
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s1)
.L801B3824:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3834:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_deadsef 801B384C StageDeadSephirothScene
# WHAT IT DOES: Starts the scene of Sephiroth's end.
# HOW: Takes the middle of his body as the middle of all that follows, starts the timetable and the camera script, and halts the party.
# Entry: nothing. Exit: nothing.
.section .text.StageDeadSephirothScene, "ax", @progbits
.globl StageDeadSephirothScene
StageDeadSephirothScene:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x4
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_8015477F)
    addiu $s1, $s1, %lo(D_8015477F)
    sw $s0, 0x10($sp)
    lui $s0, %hi(dead_sephiroth_middle)
    addiu $s0, $s0, %lo(dead_sephiroth_middle)
    sw $ra, 0x18($sp)
    lbu $a1, 0x0($s1)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801B4446)
    lhu $v1, %lo(D_801B4446)($v1)
    lui $a0, %hi(LeadDeadSephirothScene)
    addiu $a0, $a0, %lo(LeadDeadSephirothScene)
    lui $at, %hi(dead_sephiroth_light_place)
    sh $v0, %lo(dead_sephiroth_light_place)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_801B444E)
    sh $v1, %lo(D_801B444E)($at)
    sll $v1, $v1, 16
    lui $at, %hi(D_801B42CC)
    sw $v0, %lo(D_801B42CC)($at)
    lui $v0, %hi(D_801B4448)
    lhu $v0, %lo(D_801B4448)($v0)
    sra $v1, $v1, 16
    lui $at, %hi(D_801B42D0)
    sw $v1, %lo(D_801B42D0)($at)
    lui $at, %hi(D_801B4450)
    sh $v0, %lo(D_801B4450)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_801B42D4)
    sw $v0, %lo(D_801B42D4)($at)
    jal StartEffectTask
     addiu $s1, $s1, -0x2E76
    addu $v1, $zero, $zero
.L801B38EC:
    lbu $v0, 0x0($s1)
    addiu $v1, $v1, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($s1)
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801B38EC
     addiu $s1, $s1, 0xB9C
    lui $a0, %hi(dead_sephiroth_camera_script)
    addiu $a0, $a0, %lo(dead_sephiroth_camera_script)
    lui $a1, %hi(dead_sephiroth_scene_matrix)
    addiu $a1, $a1, %lo(dead_sephiroth_scene_matrix)
    jal StartDeadSephirothCameraScript
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    ori $a0, $zero, 0x21
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x2DA
    jal PlayEffectSound
     ori $a3, $zero, 0x2DB
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
