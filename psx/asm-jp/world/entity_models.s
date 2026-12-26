# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B664C ResetWorldModels
# WHAT IT DOES: Clears the table of loaded models.
# HOW: No model number has a model, and nothing is being loaded. The large airship is without its jets.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldModels, "ax", @progbits
.globl ResetWorldModels
ResetWorldModels:
    addu $v1, $zero, $zero
    addiu $a0, $zero, -0x1
.L800B6654:
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    lui $at, %hi(extra_model_ready)
    addiu $at, $at, %lo(extra_model_ready)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x2B
    bne $v0, $zero, .L800B6654
     nop
    lui $v0, %hi(cut_point_room)
    addiu $v0, $v0, %lo(cut_point_room)
    lui $at, %hi(extra_model_file)
    sw $zero, %lo(extra_model_file)($at)
    lui $at, %hi(extra_model_packets)
    sw $zero, %lo(extra_model_packets)($at)
    lui $at, %hi(extra_models_loaded)
    sw $zero, %lo(extra_models_loaded)($at)
    lui $at, %hi(model_set_loaded)
    sw $zero, %lo(model_set_loaded)($at)
    lui $at, %hi(leader_model_loaded)
    sw $zero, %lo(leader_model_loaded)($at)
    lui $at, %hi(clearedModelValue)
    sw $zero, %lo(clearedModelValue)($at)
    lui $at, %hi(section_load_delay)
    sw $zero, %lo(section_load_delay)($at)
    lui $at, %hi(leader_model)
    sw $zero, %lo(leader_model)($at)
    lui $at, %hi(world_model_loading)
    sw $zero, %lo(world_model_loading)($at)
    lui $at, %hi(world_model_set)
    sw $zero, %lo(world_model_set)($at)
    lui $at, %hi(highwind_upgraded)
    sw $zero, %lo(highwind_upgraded)($at)
    lui $at, %hi(cut_points)
    sw $v0, %lo(cut_points)($at)
    jr $ra
     nop

# @routine world 800B66F4 LightWorldModel
# WHAT IT DOES: Gives a model that was just loaded its light.
# HOW: Works out the pose at rest, then hands ModelLightForGood the colour from all sides, those of three lights and
#      their directions. Then ModelTint gets no change of colour, once for each picture buffer.
# Entry: the model. Exit: nothing.
.section .text.LightWorldModel, "ax", @progbits
.globl LightWorldModel
LightWorldModel:
    addiu $sp, $sp, -0x40
    sw $s0, 0x30($sp)
    addu $s0, $a0, $zero
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x1000
    sw $s2, 0x38($sp)
    lui $s2, %hi(D_1F800000)
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x24($sp)
    sh $zero, 0x1E($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x1A($sp)
    sh $zero, 0x16($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    jal ModelPose
     sw $v0, %lo(D_1F800000)($s2)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x40
    sb $v0, %lo(D_1F800000)($s2)
    lui $at, %hi(D_1F800001)
    sb $v0, %lo(D_1F800001)($at)
    lui $at, %hi(D_1F800002)
    sb $v0, %lo(D_1F800002)($at)
    ori $v0, $zero, 0x6E
    lui $at, %hi(D_1F800003)
    sb $v0, %lo(D_1F800003)($at)
    lui $at, %hi(D_1F800004)
    sb $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800005)
    sb $v0, %lo(D_1F800005)($at)
    ori $v0, $zero, 0xAA
    lui $at, %hi(D_1F800006)
    sb $v0, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800007)
    sb $v0, %lo(D_1F800007)($at)
    lui $at, %hi(D_1F800008)
    sb $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0x3C
    lui $at, %hi(D_1F800009)
    sb $v0, %lo(D_1F800009)($at)
    lui $at, %hi(D_1F80000A)
    sb $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000B)
    sb $v0, %lo(D_1F80000B)($at)
    ori $v0, $zero, 0x6D
    lui $at, %hi(D_1F80000C)
    sb $v0, %lo(D_1F80000C)($at)
    ori $v0, $zero, 0xFD
    lui $at, %hi(D_1F80000D)
    sb $v0, %lo(D_1F80000D)($at)
    ori $v0, $zero, 0x9B
    ori $s1, $zero, 0x1
    lui $at, %hi(D_1F80000E)
    sb $v0, %lo(D_1F80000E)($at)
    ori $v0, $zero, 0xC2
    lui $at, %hi(D_1F800010)
    sb $v0, %lo(D_1F800010)($at)
    ori $v0, $zero, 0xF
    lui $at, %hi(D_1F800011)
    sb $v0, %lo(D_1F800011)($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_1F800013)
    sb $v0, %lo(D_1F800013)($at)
    ori $v0, $zero, 0xEB
    lui $at, %hi(D_1F800014)
    sb $v0, %lo(D_1F800014)($at)
    ori $v0, $zero, 0xF2
    lui $at, %hi(D_1F800015)
    sb $v0, %lo(D_1F800015)($at)
    ori $v0, $zero, 0xD1
    lui $at, %hi(D_1F800016)
    sb $v0, %lo(D_1F800016)($at)
    ori $v0, $zero, 0xF8
    lui $at, %hi(D_1F800017)
    sb $v0, %lo(D_1F800017)($at)
    ori $v0, $zero, 0x98
    lui $at, %hi(D_1F800018)
    sb $v0, %lo(D_1F800018)($at)
    ori $v0, $zero, 0xF4
    lui $at, %hi(D_1F800019)
    sb $v0, %lo(D_1F800019)($at)
    ori $v0, $zero, 0x3E
    lui $at, %hi(D_1F80001A)
    sb $v0, %lo(D_1F80001A)($at)
    ori $v0, $zero, 0xFA
    lui $at, %hi(D_1F80001B)
    sb $v0, %lo(D_1F80001B)($at)
    ori $v0, $zero, 0x4C
    lui $at, %hi(D_1F80001C)
    sb $v0, %lo(D_1F80001C)($at)
    ori $v0, $zero, 0xF6
    lui $at, %hi(D_1F80000F)
    sb $s1, %lo(D_1F80000F)($at)
    lui $at, %hi(D_1F800012)
    sb $zero, %lo(D_1F800012)($at)
    lui $at, %hi(D_1F80001D)
    sb $v0, %lo(D_1F80001D)($at)
    lui $at, %hi(D_1F80001E)
    sb $zero, %lo(D_1F80001E)($at)
    jal ModelLightForGood
     lui $a1, 0x1F80
    addu $a0, $s0, $zero
    sb $zero, %lo(D_1F800000)($s2)
    lui $at, %hi(D_1F800001)
    sb $zero, %lo(D_1F800001)($at)
    lui $at, %hi(D_1F800002)
    sb $zero, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800003)
    sb $zero, %lo(D_1F800003)($at)
    lui $at, %hi(D_1F800004)
    sb $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800005)
    sb $zero, %lo(D_1F800005)($at)
    lui $at, %hi(D_1F800006)
    sb $s1, %lo(D_1F800006)($at)
    jal ModelTint
     lui $a1, 0x1F80
    addu $a0, $s0, $zero
    lui $s0, %hi(world_model_ordering)
    addiu $s0, $s0, %lo(world_model_ordering)
    lbu $v0, 0x0($s0)
    lui $a1, 0x1F80
    sb $zero, %lo(D_1F800000)($s2)
    lui $at, %hi(D_1F800001)
    sb $zero, %lo(D_1F800001)($at)
    lui $at, %hi(D_1F800002)
    sb $zero, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800003)
    sb $zero, %lo(D_1F800003)($at)
    lui $at, %hi(D_1F800004)
    sb $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800005)
    sb $zero, %lo(D_1F800005)($at)
    lui $at, %hi(D_1F800006)
    sb $s1, %lo(D_1F800006)($at)
    xori $v0, $v0, 0x1
    jal ModelTint
     sb $v0, 0x0($s0)
    lbu $v0, 0x0($s0)
    nop
    xori $v0, $v0, 0x1
    jal SetUsualWorldLight
     sb $v0, 0x0($s0)
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800B6974 RequestWorldFigure
# WHAT IT DOES: Starts loading the model of the party's leader.
# HOW: Only when nothing is being loaded and the disc drive is free. FinishWorldLeaderModel goes on when the file is there.
# Entry: the model's number, 0 to 2. Exit: leader_model is the number.
.section .text.RequestWorldFigure, "ax", @progbits
.globl RequestWorldFigure
RequestWorldFigure:
    lui $v0, %hi(world_model_loading)
    lw $v0, %lo(world_model_loading)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $s0, $zero
    bne $v0, $zero, .L800B69F4
     sw $ra, 0x18($sp)
    jal ClaimWorldLoader
     ori $a0, $zero, 0x2
    beq $v0, $zero, .L800B69F4
     lui $a2, 0x8014
    sll $v1, $s0, 16
    lui $a1, %hi(world_model_files)
    addiu $a1, $a1, %lo(world_model_files)
    sra $v1, $v1, 13
    addu $v0, $v1, $a1
    addu $a1, $a1, $v1
    lw $a0, 0x0($v0)
    lw $a1, 0x4($a1)
    lui $a3, %hi(FinishWorldLeaderModel)
    addiu $a3, $a3, %lo(FinishWorldLeaderModel)
    lui $at, %hi(leader_model_loaded)
    sw $zero, %lo(leader_model_loaded)($at)
    jal DiscReadPacked
     ori $a2, $a2, 0xA600
    jal DiscStep
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(world_model_loading)
    sw $v0, %lo(world_model_loading)($at)
.L800B69F4:
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    lui $at, %hi(leader_model)
    sw $v0, %lo(leader_model)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B6A1C SetUpWorldLeaderModel
# WHAT IT DOES: Makes the leader's model ready to be drawn when its file is in memory.
# HOW: Sends the pictures to video memory, makes the packets, sets the light, and marks the leader's number, alone of
#      0 to 2, as loaded.
# Entry: nothing. Exit: nothing.
.section .text.SetUpWorldLeaderModel, "ax", @progbits
.globl SetUpWorldLeaderModel
SetUpWorldLeaderModel:
    addiu $sp, $sp, -0x18
    lui $v0, 0x8014
    lui $a0, %hi(leader_textures_at)
    lw $a0, %lo(leader_textures_at)($a0)
    ori $v0, $v0, 0xA604
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    srl $a0, $a0, 2
    sll $a0, $a0, 2
    jal ModelTexturesSend
     addu $a0, $a0, $v0
    lui $a1, 0x8014
    ori $a1, $a1, 0xFC00
    lui $s0, %hi(leader_model_slot)
    lw $s0, %lo(leader_model_slot)($s0)
    addu $a2, $zero, $zero
    jal ModelMemoryGive
     addu $a0, $s0, $zero
    jal LightWorldModel
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    addiu $v1, $zero, -0x1
    lui $at, %hi(leader_model_loaded)
    sw $v0, %lo(leader_model_loaded)($at)
    lui $v0, %hi(leader_model)
    lw $v0, %lo(leader_model)($v0)
    lui $a0, %hi(world_model_slots)
    addiu $a0, $a0, %lo(world_model_slots)
    lui $at, %hi(D_801159BA)
    sb $v1, %lo(D_801159BA)($at)
    lui $at, %hi(D_801159B9)
    sb $v1, %lo(D_801159B9)($at)
    sb $v1, 0x0($a0)
    addu $v0, $v0, $a0
    sb $zero, 0x0($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6ABC FinishWorldLeaderModel
# WHAT IT DOES: Goes on when the file of the leader's model is in memory.
# HOW: Gives the disc drive back and makes the model ready, unless loading was stopped.
# Entry: nothing. Exit: nothing.
.section .text.FinishWorldLeaderModel, "ax", @progbits
.globl FinishWorldLeaderModel
FinishWorldLeaderModel:
    lui $v0, %hi(world_model_loading)
    lw $v0, %lo(world_model_loading)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800B6AE8
     sw $ra, 0x10($sp)
    lui $at, %hi(world_model_loading)
    sw $zero, %lo(world_model_loading)($at)
    jal ReleaseWorldLoader
     ori $a0, $zero, 0x2
    jal SetUpWorldLeaderModel
     nop
.L800B6AE8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6AF8 SetUpWorldModelSet
# WHAT IT DOES: Makes the map's own set of models ready to be drawn.
# HOW: Makes the packets of all of them, then takes from a table which model each number from 3 to 31 has in this
#      set. The parts of model 24 are made see-through.
# Entry: nothing. Exit: model_set_loaded is 1.
.section .text.SetUpWorldModelSet, "ax", @progbits
.globl SetUpWorldModelSet
SetUpWorldModelSet:
    addiu $sp, $sp, -0x38
    lui $a1, 0x8011
    lui $v0, %hi(model_set_count)
    lbu $v0, %lo(model_set_count)($v0)
    ori $a1, $a1, 0x7000
    sw $s3, 0x2C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    blez $v0, .L800B6B64
     sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
.L800B6B30:
    addu $a2, $s3, $zero
    lui $a0, %hi(model_set_models)
    lw $a0, %lo(model_set_models)($a0)
    addiu $s3, $s3, 0x1
    jal ModelMemoryGive
     addu $a0, $s0, $a0
    addu $a1, $v0, $zero
    lui $v0, %hi(model_set_count)
    lbu $v0, %lo(model_set_count)($v0)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800B6B30
     addiu $s0, $s0, 0x24
.L800B6B64:
    ori $s3, $zero, 0x3
    lui $s4, %hi(world_model_sets)
    addiu $s4, $s4, %lo(world_model_sets)
.L800B6B70:
    lui $v0, %hi(world_model_set)
    lw $v0, %lo(world_model_set)($v0)
    nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    addu $v0, $v0, $s3
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    sll $v0, $v0, 24
    bltz $v0, .L800B6C18
     ori $v0, $zero, 0x18
    bne $s3, $v0, .L800B6C18
     nop
    lui $v1, %hi(D_801159D0)
    lb $v1, %lo(D_801159D0)($v1)
    addu $s2, $zero, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(model_set_models)
    lw $v1, %lo(model_set_models)($v1)
    addiu $v0, $v0, -0x24
    addu $s1, $v0, $v1
    lhu $a0, 0x18($s1)
    lw $v0, 0x1C($s1)
    lbu $v1, 0x3($s1)
    nop
    blez $v1, .L800B6C18
     addu $a0, $a0, $v0
    addu $s0, $a0, $zero
.L800B6BF8:
    addu $a0, $s0, $zero
    jal SetModelPartBlend
     ori $a1, $zero, 0x1
    lbu $v0, 0x3($s1)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800B6BF8
     addiu $s0, $s0, 0x20
.L800B6C18:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x20
    bne $v0, $zero, .L800B6B70
     ori $v0, $zero, 0x1
    lui $at, %hi(model_set_loaded)
    sw $v0, %lo(model_set_loaded)($at)
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B6C54 LoadWorldExtraModels
# WHAT IT DOES: Starts loading the extra models, numbers 32 to 42. Nothing is known to call it.
# HOW: Only when nothing is being loaded. The memory is that of the last map sections, whose loading it stops.
#      FinishWorldExtraModels goes on when the file is there.
# Entry: nothing. Exit: nothing.
.section .text.LoadWorldExtraModels, "ax", @progbits
.globl LoadWorldExtraModels
LoadWorldExtraModels:
    lui $v0, %hi(world_model_loading)
    lw $v0, %lo(world_model_loading)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800B6CD0
     sw $ra, 0x10($sp)
    jal CancelWorldBlockLoad
     nop
    jal FreeWorldBlockSlotsFrom
     ori $a0, $zero, 0x2
    lui $at, %hi(extra_model_file)
    sw $v0, %lo(extra_model_file)($at)
    jal ClaimWorldLoader
     ori $a0, $zero, 0x2
    beq $v0, $zero, .L800B6CD0
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800C74AC)
    lw $a0, %lo(D_800C74AC)($a0)
    lui $a1, %hi(D_800C74B0)
    lw $a1, %lo(D_800C74B0)($a1)
    lui $a2, %hi(extra_model_file)
    lw $a2, %lo(extra_model_file)($a2)
    lui $a3, %hi(FinishWorldExtraModels)
    addiu $a3, $a3, %lo(FinishWorldExtraModels)
    lui $at, %hi(world_model_loading)
    sw $v0, %lo(world_model_loading)($at)
    lui $at, %hi(extra_models_loaded)
    sw $zero, %lo(extra_models_loaded)($at)
    jal DiscReadPacked
     nop
    jal DiscStep
     nop
.L800B6CD0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6CE0 SetUpWorldExtraModels
# WHAT IT DOES: Marks the extra models as loaded.
# HOW: Their packets will go where the pictures stand in the file. Numbers 32 to 42 have models 13 to 23. Numbers
#      41 and 42 get their colour.
# Entry: nothing. Exit: extra_models_loaded is 1.
.section .text.SetUpWorldExtraModels, "ax", @progbits
.globl SetUpWorldExtraModels
SetUpWorldExtraModels:
    lui $v0, %hi(extra_model_file)
    lw $v0, %lo(extra_model_file)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x20
    sw $s1, 0x14($sp)
    addiu $s1, $zero, -0x9
    sw $s2, 0x18($sp)
    lui $s2, 0xD00
    sw $ra, 0x1C($sp)
    lw $v1, 0x8($v0)
    ori $a0, $zero, 0x1
    lui $at, %hi(extra_models_loaded)
    sw $a0, %lo(extra_models_loaded)($at)
    srl $v1, $v1, 2
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    addu $v1, $v1, $v0
    lui $at, %hi(extra_model_packets)
    sw $v1, %lo(extra_model_packets)($at)
.L800B6D30:
    addiu $v0, $s0, -0x13
    lui $at, %hi(D_801159E1)
    addiu $at, $at, %lo(D_801159E1)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    bltz $s2, .L800B6D6C
     lui $v0, 0x100
    sltiu $v0, $s1, 0x2
    beq $v0, $zero, .L800B6D6C
     lui $v0, 0x100
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    jal SetWorldModelColour
     addu $a1, $zero, $zero
    lui $v0, 0x100
.L800B6D6C:
    addu $s2, $s2, $v0
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2B
    bne $v0, $zero, .L800B6D30
     addiu $s1, $s1, 0x1
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B6D9C FinishWorldExtraModels
# WHAT IT DOES: Goes on when the file of the extra models is in memory.
# HOW: Gives the disc drive back and marks the models as loaded, unless loading was stopped.
# Entry: nothing. Exit: nothing.
.section .text.FinishWorldExtraModels, "ax", @progbits
.globl FinishWorldExtraModels
FinishWorldExtraModels:
    lui $v0, %hi(world_model_loading)
    lw $v0, %lo(world_model_loading)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800B6DC8
     sw $ra, 0x10($sp)
    lui $at, %hi(world_model_loading)
    sw $zero, %lo(world_model_loading)($at)
    jal ReleaseWorldLoader
     ori $a0, $zero, 0x2
    jal SetUpWorldExtraModels
     nop
.L800B6DC8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6DD8 DropExtraWorldModels
# WHAT IT DOES: Gives up the extra models.
# HOW: Numbers 32 to 42 have no model any more. Three frames later the loading of map sections goes on.
# Entry: nothing. Exit: nothing.
.section .text.DropExtraWorldModels, "ax", @progbits
.globl DropExtraWorldModels
DropExtraWorldModels:
    lui $v0, %hi(extra_models_loaded)
    lw $v0, %lo(extra_models_loaded)($v0)
    nop
    beq $v0, $zero, .L800B6E40
     ori $v0, $zero, 0x3
    ori $v1, $zero, 0x2A
    lui $a0, %hi(D_80115A0E)
    addiu $a0, $a0, %lo(D_80115A0E)
    lui $at, %hi(extra_models_loaded)
    sw $zero, %lo(extra_models_loaded)($at)
    lui $at, %hi(section_load_delay)
    sw $v0, %lo(section_load_delay)($at)
.L800B6E08:
    sb $zero, 0x0($a0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800B6E08
     addiu $a0, $a0, -0x1
    ori $v1, $zero, 0x20
    addiu $a0, $zero, -0x1
.L800B6E20:
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x2B
    bne $v0, $zero, .L800B6E20
     nop
.L800B6E40:
    jr $ra
     nop

# @routine world 800B6E48 UpdateWorldModelLoad
# WHAT IT DOES: Goes on loading models, once in each frame.
# HOW: Has the disc reader work. When no entity uses the extra models they are given up, and after the wait the loading
#      of map sections starts again.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldModelLoad, "ax", @progbits
.globl UpdateWorldModelLoad
UpdateWorldModelLoad:
    lui $v0, %hi(world_model_loading)
    lw $v0, %lo(world_model_loading)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800B6E64
     sw $ra, 0x10($sp)
    jal DiscStep
     nop
.L800B6E64:
    lui $v0, %hi(extra_models_loaded)
    lw $v0, %lo(extra_models_loaded)($v0)
    nop
    beq $v0, $zero, .L800B6E90
     nop
    jal HasExtraModelEntity
     nop
    bne $v0, $zero, .L800B6E90
     nop
    jal DropExtraWorldModels
     nop
.L800B6E90:
    lui $v0, %hi(section_load_delay)
    lw $v0, %lo(section_load_delay)($v0)
    nop
    beq $v0, $zero, .L800B6EBC
     addiu $v0, $v0, -0x1
    lui $at, %hi(section_load_delay)
    sw $v0, %lo(section_load_delay)($at)
    bne $v0, $zero, .L800B6EBC
     nop
    jal AllowWorldBlockLoad
     nop
.L800B6EBC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B6ECC GetWorldModel
# WHAT IT DOES: Gives the loaded model of a model number.
# HOW: A number out of range counts as 0. Numbers 0 to 2 are the leader's model, whose loading starts when it is
#      another; 3 to 31 are of the map's own set; from 32 on they are the extra models, whose packets and light are
#      made at the first call. Error 8 when their memory runs out.
# Entry: the number. Exit: the model, NULL when it is not there.
.section .text.GetWorldModel, "ax", @progbits
.globl GetWorldModel
GetWorldModel:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    andi $v0, $s0, 0xFFFF
    sltiu $v0, $v0, 0x2B
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    bne $v0, $zero, .L800B6EF4
     sw $s1, 0x14($sp)
    addu $s0, $zero, $zero
.L800B6EF4:
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $a0
    lb $v0, 0x0($at)
    nop
    bgez $v0, .L800B6F40
     sll $v0, $s0, 16
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800B6F34
     slti $v0, $a0, 0x20
    beq $v0, $zero, .L800B6F40
     sll $v0, $s0, 16
    j .L800B70B8
     addu $v0, $zero, $zero
.L800B6F34:
    jal RequestWorldFigure
     nop
    sll $v0, $s0, 16
.L800B6F40:
    sra $s0, $v0, 16
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L800B6F74
     slti $v0, $s0, 0x20
    lui $v0, %hi(leader_model_loaded)
    lw $v0, %lo(leader_model_loaded)($v0)
    nop
    beq $v0, $zero, .L800B6F6C
     addu $v1, $zero, $zero
    lui $v1, %hi(leader_model_slot)
    lw $v1, %lo(leader_model_slot)($v1)
.L800B6F6C:
    j .L800B70B8
     addu $v0, $v1, $zero
.L800B6F74:
    beq $v0, $zero, .L800B6FC4
     nop
    lui $v0, %hi(model_set_loaded)
    lw $v0, %lo(model_set_loaded)($v0)
    nop
    beq $v0, $zero, .L800B70B4
     nop
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $s0
    lb $v0, 0x0($at)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(model_set_models)
    lw $v0, %lo(model_set_models)($v0)
    addiu $v1, $v1, -0x24
    j .L800B70B8
     addu $v0, $v1, $v0
.L800B6FC4:
    lui $v0, %hi(extra_models_loaded)
    lw $v0, %lo(extra_models_loaded)($v0)
    nop
    beq $v0, $zero, .L800B70B8
     addu $v0, $zero, $zero
    lui $at, %hi(world_model_slots)
    addiu $at, $at, %lo(world_model_slots)
    addu $at, $at, $s0
    lb $v0, 0x0($at)
    lui $at, %hi(extra_model_ready)
    addiu $at, $at, %lo(extra_model_ready)
    addu $at, $at, $s0
    lb $v1, 0x0($at)
    nop
    bne $v1, $zero, .L800B7094
     addiu $s2, $v0, -0xD
    sll $v0, $s2, 3
    lui $v1, %hi(extra_model_file)
    lw $v1, %lo(extra_model_file)($v1)
    addu $v0, $v0, $s2
    lw $v1, 0x10($v1)
    sll $v0, $v0, 2
    addu $s1, $v0, $v1
    jal GetWorldModelSize
     addu $a0, $s1, $zero
    lui $v1, 0x801B
    lui $a0, %hi(extra_model_packets)
    lw $a0, %lo(extra_model_packets)($a0)
    ori $v1, $v1, 0xD7FF
    addu $v0, $v0, $a0
    sltu $v1, $v1, $v0
    beq $v1, $zero, .L800B7054
     addu $a0, $s1, $zero
    jal ReportWorldError
     ori $a0, $zero, 0x8
    addu $a0, $s1, $zero
.L800B7054:
    lui $a1, %hi(extra_model_packets)
    lw $a1, %lo(extra_model_packets)($a1)
    jal ModelMemoryGive
     addu $a2, $s2, $zero
    lui $at, %hi(extra_model_packets)
    sw $v0, %lo(extra_model_packets)($at)
    slti $v0, $s0, 0x29
    beq $v0, $zero, .L800B7080
     nop
    jal LightWorldModel
     addu $a0, $s1, $zero
.L800B7080:
    ori $v0, $zero, 0x1
    lui $at, %hi(extra_model_ready)
    addiu $at, $at, %lo(extra_model_ready)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800B7094:
    sll $v0, $s2, 3
    lui $v1, %hi(extra_model_file)
    lw $v1, %lo(extra_model_file)($v1)
    addu $v0, $v0, $s2
    lw $v1, 0x10($v1)
    sll $v0, $v0, 2
    j .L800B70B8
     addu $v0, $v0, $v1
.L800B70B4:
    addu $v0, $zero, $zero
.L800B70B8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B70D4 SetWorldModelSet
# WHAT IT DOES: Chooses the map's own set of models.
# HOW: Keeps its number and makes the set ready.
# Entry: the set, 0 to 2. Exit: nothing.
.section .text.SetWorldModelSet, "ax", @progbits
.globl SetWorldModelSet
SetWorldModelSet:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(world_model_set)
    sw $a0, %lo(world_model_set)($at)
    jal SetUpWorldModelSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B7104 CancelWorldModelLoad
# WHAT IT DOES: Stops loading models.
# HOW: Stops the disc reader; what it had is not used.
# Entry: nothing. Exit: nothing.
.section .text.CancelWorldModelLoad, "ax", @progbits
.globl CancelWorldModelLoad
CancelWorldModelLoad:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscStop
     nop
    lui $at, %hi(world_model_loading)
    sw $zero, %lo(world_model_loading)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B712C SetHighwindUpgraded
# WHAT IT DOES: Sets whether the airship flies with its jets.
# HOW: Keeps the switch.
# Entry: 1 or 0. Exit: nothing.
.section .text.SetHighwindUpgraded, "ax", @progbits
.globl SetHighwindUpgraded
SetHighwindUpgraded:
    lui $at, %hi(highwind_upgraded)
    sw $a0, %lo(highwind_upgraded)($at)
    jr $ra
     nop

# @routine world 800B713C IsHighwindUpgraded
# WHAT IT DOES: Tells whether the airship flies with its jets.
# HOW: Reads highwind_upgraded.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsHighwindUpgraded, "ax", @progbits
.globl IsHighwindUpgraded
IsHighwindUpgraded:
    lui $v0, %hi(highwind_upgraded)
    lw $v0, %lo(highwind_upgraded)($v0)
    jr $ra
     nop
