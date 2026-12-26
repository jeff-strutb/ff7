# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hatena 801B0A90 DropQuestionMarks
# WHAT IT DOES: Drops the model of the skill ???? on the target, draws it and shows the hit.
# HOW: The model falls for 6 frames and then the sound of the blow plays. The hit is shown at frame 18 and the task ends at 24.
# Entry: nothing; the running task holds the model. Exit: the packet pointer moves on.
.section .text.DropQuestionMarks, "ax", @progbits
.globl DropQuestionMarks
DropQuestionMarks:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0xABE
    sh $v0, 0x12($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    lh $v1, 0x10($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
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
    lui $v0, %hi(question_marks_model)
    addiu $v0, $v0, %lo(question_marks_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(question_marks_packet_pointer)
    lw $v1, %lo(question_marks_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    jal DrawQuestionMarksModel
     lui $a0, 0x1F80
    lh $v1, 0x2($s1)
    lui $at, %hi(question_marks_packet_pointer)
    sw $v0, %lo(question_marks_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0BA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0BA4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C38
     ori $v0, $zero, 0x12
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0BD8
     nop
    lui $a0, %hi(question_marks_target)
    lw $a0, %lo(question_marks_target)($a0)
    jal ShowTargetHit
     nop
.L801B0BD8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0C00
     nop
    lhu $v0, 0x10($s1)
    lhu $v1, 0x12($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B0C00:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B0C28
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA6
.L801B0C28:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0C38:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hatena 801B0C50 DrawQuestionMarksDust
# WHAT IT DOES: Draws one cloud of dust of the skill ???? and moves it.
# HOW: Shows one picture of the sprite each frame and ends at frame 11.
# Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
.section .text.DrawQuestionMarksDust, "ax", @progbits
.globl DrawQuestionMarksDust
DrawQuestionMarksDust:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801BB200)
    addiu $s0, $s0, %lo(D_801BB200)
    sh $v0, 0x0($s0)
    lh $a1, 0xC($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(question_marks_packet_pointer)
    lw $a3, %lo(question_marks_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(question_marks_packet_pointer)
    sw $v0, %lo(question_marks_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0CD4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CD4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0D14
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a1, 0x10($s1)
    lhu $v1, 0x8($s1)
    lhu $a2, 0x12($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
    sh $a0, 0x2($s1)
.L801B0D14:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hatena 801B0D2C StartQuestionMarksDust
# WHAT IT DOES: Throws up dust when the model of the skill ???? lands.
# HOW: Frames 6 to 9 each start 20 clouds in random level directions, 600 to 999 from the middle, that drift outwards. The task ends at frame 24.
# Entry: nothing; the running task holds the place and the size of a cloud. Exit: nothing.
.section .text.StartQuestionMarksDust, "ax", @progbits
.globl StartQuestionMarksDust
StartQuestionMarksDust:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0F40
     addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0F18
     nop
    addu $s2, $zero, $zero
    lui $s3, 0x91A2
    ori $s3, $s3, 0xB3C5
.L801B0D8C:
    lui $a0, %hi(DrawQuestionMarksDust)
    addiu $a0, $a0, %lo(DrawQuestionMarksDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    sw $zero, 0x14($sp)
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x384
    jal func_80042DA8
     sw $v0, 0x10($sp)
    mult $v0, $s3
    addiu $a0, $sp, 0x10
    sra $v1, $v0, 31
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 10
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 5
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x384
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lw $v1, 0x10($sp)
    addiu $v0, $v0, 0x258
    mult $v0, $v1
    lhu $a0, 0x4($s1)
    sh $zero, 0x6($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x4($s0)
    lw $v1, 0x18($sp)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lhu $v0, 0xC($s1)
    jal func_80042DA8
     sh $v0, 0xC($s0)
    bgez $v0, .L801B0ECC
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1F
.L801B0ECC:
    sra $v1, $v1, 5
    sll $v1, $v1, 5
    subu $v1, $v0, $v1
    lw $v0, 0x10($sp)
    addiu $v1, $v1, 0x64
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s0)
    lw $v0, 0x18($sp)
    nop
    mult $v1, $v0
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($s0)
    slti $v0, $s2, 0x14
    bne $v0, $zero, .L801B0D8C
     nop
.L801B0F18:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x18
    bne $v0, $zero, .L801B0F30
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F30:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F40:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hatena 801B0F60 SetUpQuestionMarks
# WHAT IT DOES: Sets up the two tasks of the skill ????: the model that falls on the target and the dust.
# HOW: Ends itself at once. Both stand on the ground under the target; the model begins 3500 above it and falls by 583 a frame.
# Entry: nothing; the target is kept in a global. Exit: nothing.
.section .text.SetUpQuestionMarks, "ax", @progbits
.globl SetUpQuestionMarks
SetUpQuestionMarks:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(DropQuestionMarks)
    addiu $a0, $a0, %lo(DropQuestionMarks)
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
    lui $a0, %hi(question_marks_target)
    lw $a0, %lo(question_marks_target)($a0)
    addu $s0, $s0, $s1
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
     addiu $a2, $s0, 0x4
    lui $a0, %hi(StartQuestionMarksDust)
    addiu $a0, $a0, %lo(StartQuestionMarksDust)
    ori $v0, $zero, 0xDB6
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0xDAC
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x247
    sh $zero, 0x6($s0)
    jal StartEffectTask
     sh $v0, 0x12($s0)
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
    ori $v1, $zero, 0x1B6D
    sh $v1, 0xC($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hatena 801B105C BeginQuestionMarks
# WHAT IT DOES: Starts the tasks of the skill ????, takes its target and plays its sound.
# HOW: The first task changes the packet buffer each frame. The first actor of the mask is the target.
# Entry: the mask of the targets. Exit: the task of the packet buffer, the target.
.section .text.BeginQuestionMarks, "ax", @progbits
.globl BeginQuestionMarks
BeginQuestionMarks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(QuestionMarksPacketBufferTask)
    addiu $a0, $a0, %lo(QuestionMarksPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(question_marks_textures)
    addiu $a0, $a0, %lo(question_marks_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(question_marks_packet_task)
    sw $v0, %lo(question_marks_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B10BC:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B10DC
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B10DC
     nop
    lui $at, %hi(question_marks_target)
    sw $v1, %lo(question_marks_target)($at)
.L801B10DC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B10BC
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpQuestionMarks)
    addiu $a0, $a0, %lo(SetUpQuestionMarks)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x85
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
