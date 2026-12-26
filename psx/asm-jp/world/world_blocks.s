# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A7E7C GetWorldBridgeHold
# WHAT IT DOES: Gives the number SetWorldBridgeHold keeps.
# HOW: Reads world_wide_tries.
# Entry: nothing. Exit: the number.
.section .text.GetWorldBridgeHold, "ax", @progbits
.globl GetWorldBridgeHold
GetWorldBridgeHold:
    lui $v0, %hi(world_wide_tries)
    lw $v0, %lo(world_wide_tries)($v0)
    jr $ra
     nop

# @routine world 800A7E8C SetWorldBridgeHold
# WHAT IT DOES: Keeps a number for the world map's main loop.
# HOW: Writes world_wide_tries.
# Entry: the number. Exit: nothing.
.section .text.SetWorldBridgeHold, "ax", @progbits
.globl SetWorldBridgeHold
SetWorldBridgeHold:
    lui $at, %hi(world_wide_tries)
    sw $a0, %lo(world_wide_tries)($at)
    jr $ra
     nop

# @routine world 800A7E9C DrawWorldPositionText
# WHAT IT DOES: Nothing. The frame calls it when ShowsWorldPositionText says so.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.DrawWorldPositionText, "ax", @progbits
.globl DrawWorldPositionText
DrawWorldPositionText:
    jr $ra
     nop

# @routine world 800A7EA4 ResetWorldBlocks
# WHAT IT DOES: Sets the loading of the world map up.
# HOW: Prepares the lists of sections, blocks and meshes, then clears the switches. Loading is on.
# Entry: nothing. Exit: the globals of the loading are set.
.section .text.ResetWorldBlocks, "ax", @progbits
.globl ResetWorldBlocks
ResetWorldBlocks:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ResetWorldBlockSlots
     nop
    jal ResetWorldUnpackQueue
     nop
    jal ResetWorldMeshes
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(chocobo_path_is_asked)
    sw $zero, %lo(chocobo_path_is_asked)($at)
    lui $at, %hi(world_ground_is_searched)
    sw $zero, %lo(world_ground_is_searched)($at)
    lui $at, %hi(world_player_mesh)
    sw $zero, %lo(world_player_mesh)($at)
    lui $at, %hi(world_mesh_triangle)
    sw $zero, %lo(world_mesh_triangle)($at)
    lui $at, %hi(world_loading_on)
    sw $v0, %lo(world_loading_on)($at)
    lui $at, %hi(world_place_check)
    sw $zero, %lo(world_place_check)($at)
    lui $at, %hi(worldStepOutDistance)
    sw $zero, %lo(worldStepOutDistance)($at)
    lui $at, %hi(world_wide_tries)
    sw $zero, %lo(world_wide_tries)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A7F38 CancelWorldBlockLoad
# WHAT IT DOES: Stops the loading of map sections and gives up the one that is being read.
# HOW: Only when a read has lasted five ticks a frame: ends it, takes its section out of the list of
#      sections that are read and puts it back with the free ones. Error 13 when it is not in the list.
# Entry: nothing. Exit: loading is off; no section is being read.
.section .text.CancelWorldBlockLoad, "ax", @progbits
.globl CancelWorldBlockLoad
CancelWorldBlockLoad:
    lui $v0, %hi(section_being_read)
    lw $v0, %lo(section_being_read)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(world_loading_on)
    sw $zero, %lo(world_loading_on)($at)
    bltz $v0, .L800A8030
     nop
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    lui $a0, %hi(section_read_ticks)
    lw $a0, %lo(section_read_ticks)($a0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    slt $a0, $a0, $v1
    bne $a0, $zero, .L800A8030
     nop
    jal DiscStop
     addu $s1, $zero, $zero
    lui $s0, %hi(unread_sections)
    lw $s0, %lo(unread_sections)($s0)
    nop
    beq $s0, $zero, .L800A7FDC
     nop
    lui $v0, %hi(section_being_read)
    lw $v0, %lo(section_being_read)($v0)
    lui $v1, %hi(world_section_places)
    addiu $v1, $v1, %lo(world_section_places)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
.L800A7FB8:
    beq $s0, $v0, .L800A7FD4
     nop
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A7FB8
     nop
.L800A7FD4:
    bne $s0, $zero, .L800A7FE4
     nop
.L800A7FDC:
    jal ReportWorldError
     ori $a0, $zero, 0xD
.L800A7FE4:
    beq $s1, $zero, .L800A7FF8
     nop
    lw $v0, 0x0($s0)
    j .L800A8008
     sw $v0, 0x0($s1)
.L800A7FF8:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(unread_sections)
    sw $v0, %lo(unread_sections)($at)
.L800A8008:
    lui $v1, %hi(free_sections)
    lw $v1, %lo(free_sections)($v1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(free_sections)
    sw $s0, %lo(free_sections)($at)
    lui $at, %hi(section_read_ticks)
    sw $zero, %lo(section_read_ticks)($at)
    lui $at, %hi(section_being_read)
    sw $v0, %lo(section_being_read)($at)
    sw $v1, 0x0($s0)
.L800A8030:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A8048 AllowWorldBlockLoad
# WHAT IT DOES: Lets the loading of map sections go on.
# HOW: Sets the switch world_loading_on.
# Entry: nothing. Exit: nothing.
.section .text.AllowWorldBlockLoad, "ax", @progbits
.globl AllowWorldBlockLoad
AllowWorldBlockLoad:
    ori $v0, $zero, 0x1
    lui $at, %hi(world_loading_on)
    sw $v0, %lo(world_loading_on)($at)
    jr $ra
     nop

# @routine world 800A805C IsWorldBlockLoadAllowed
# WHAT IT DOES: Says whether map sections may be loaded. Nothing is known to call it.
# HOW: Reads the switch world_loading_on.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsWorldBlockLoadAllowed, "ax", @progbits
.globl IsWorldBlockLoadAllowed
IsWorldBlockLoadAllowed:
    lui $v0, %hi(world_loading_on)
    lw $v0, %lo(world_loading_on)($v0)
    jr $ra
     nop

# @routine world 800A806C UpdateWorldBlocks
# WHAT IT DOES: Does one frame of the world map's ground: loads what is ahead, then draws.
# HOW: Takes a point 0x2000 ahead of the player, in the map's ring, and has the sections and blocks round it
#      loaded. When more than two sections wait for 300 frames it calls SetWorldLoadWait with 1, and with 4 when
#      that is over. Then it sets the light's mode and draws. The Japanese release only counts the frames.
# Entry: the view's turn, and whether to draw. Exit: nothing.
.section .text.UpdateWorldBlocks, "ax", @progbits
.globl UpdateWorldBlocks
UpdateWorldBlocks:
    addiu $sp, $sp, -0x70
    sw $s0, 0x60($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x68($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x6C($sp)
    jal SelectPlayerEntity
     sw $s1, 0x64($sp)
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    jal GetPlayerEntityLastPosition
     addiu $a0, $sp, 0x30
    lui $v0, %hi(world_loading_on)
    lw $v0, %lo(world_loading_on)($v0)
    nop
    beq $v0, $zero, .L800A81E4
     addu $s1, $s0, $zero
    addiu $a0, $sp, 0x40
    subu $a1, $zero, $s0
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addiu $v0, $zero, -0x2000
    sh $zero, 0x42($sp)
    sh $zero, 0x40($sp)
    jal RotateWorldOffset
     sh $v0, 0x44($sp)
    lh $a1, 0x40($sp)
    lw $v1, 0x10($sp)
    lw $a2, 0x14($sp)
    lh $v0, 0x44($sp)
    lw $a0, 0x18($sp)
    addu $a1, $a1, $v1
    addu $v0, $v0, $a0
    sw $a1, 0x48($sp)
    sw $a2, 0x4C($sp)
    bgez $a1, .L800A8108
     sw $v0, 0x50($sp)
    j .L800A811C
     lui $v0, 0x4
.L800A8108:
    lui $v0, 0x4
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800A8128
     lui $v0, 0xFFFB
.L800A811C:
    ori $v0, $v0, 0x8000
    addu $v0, $a1, $v0
    sw $v0, 0x48($sp)
.L800A8128:
    lw $v1, 0x50($sp)
    nop
    bgez $v1, .L800A8140
     lui $v0, 0x3
    j .L800A8154
     ori $v0, $v0, 0x8000
.L800A8140:
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A815C
     lui $v0, 0xFFFC
    ori $v0, $v0, 0x8000
.L800A8154:
    addu $v0, $v1, $v0
    sw $v0, 0x50($sp)
.L800A815C:
    addiu $s0, $sp, 0x48
    jal RequestWorldBlocksAround
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    sll $a1, $s1, 16
    jal RequestWorldMeshesAround
     sra $a1, $a1, 16
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x58
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x5A
    lh $a0, 0x58($sp)
    lh $a1, 0x5A($sp)
    jal ReadNearestWorldBlock
     nop
    jal FinishReadWorldBlock
     nop
    jal UnpackWorldMeshes
     nop
    jal CountPendingWorldBlocks
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A81D8
     nop
    lui $v0, %hi(section_wait_frames)
    lw $v0, %lo(section_wait_frames)($v0)
    j .L800A81DC
     addiu $v0, $v0, 0x1
.L800A81D8:
    addu $v0, $zero, $zero
.L800A81DC:
    lui $at, %hi(section_wait_frames)
    sw $v0, %lo(section_wait_frames)($at)
.L800A81E4:
    jal GetWorldDismountStep
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A8200
     ori $v0, $zero, 0x1
    j .L800A821C
     addu $a0, $zero, $zero
.L800A8200:
    lui $v1, %hi(world_place_check)
    lw $v1, %lo(world_place_check)($v1)
    nop
    bne $v1, $v0, .L800A8228
     addiu $s0, $sp, 0x20
    lui $a0, %hi(worldStepOutDistance)
    lw $a0, %lo(worldStepOutDistance)($a0)
.L800A821C:
    jal StepOffVehicle
     nop
    addiu $s0, $sp, 0x20
.L800A8228:
    jal GetPlayerEntityPosition
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x157C
    lui $at, %hi(world_near_depth)
    sw $v0, %lo(world_near_depth)($at)
    jal GetWorldMapKind
     nop
    xori $v0, $v0, 0x2
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x3E80
    lui $at, %hi(world_fog_start)
    sw $v0, %lo(world_fog_start)($at)
    beq $s2, $zero, .L800A8278
     addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x10
    addu $a2, $s0, $zero
    sll $a3, $s1, 16
    jal DrawWorldGround
     sra $a3, $a3, 16
.L800A8278:
    jal ShowsWorldPositionText
     nop
    beq $v0, $zero, .L800A8290
     nop
    jal DrawWorldPositionText
     nop
.L800A8290:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine world 800A82AC RequestChocoboPath
# WHAT IT DOES: Sets a switch of the world map's loading.
# HOW: Writes 1 to chocobo_path_is_asked. A script and the change of the model the player has use it.
# Entry: nothing. Exit: nothing.
.section .text.RequestChocoboPath, "ax", @progbits
.globl RequestChocoboPath
RequestChocoboPath:
    ori $v0, $zero, 0x1
    lui $at, %hi(chocobo_path_is_asked)
    sw $v0, %lo(chocobo_path_is_asked)($at)
    jr $ra
     nop

# @routine world 800A82C0 IsWorldGroundFound
# WHAT IT DOES: Gives a switch of the world map's loading.
# HOW: Reads world_ground_is_searched.
# Entry: nothing. Exit: the switch.
.section .text.IsWorldGroundFound, "ax", @progbits
.globl IsWorldGroundFound
IsWorldGroundFound:
    lui $v0, %hi(world_ground_is_searched)
    lw $v0, %lo(world_ground_is_searched)($v0)
    jr $ra
     nop

# @routine world 800A82D0 IsWorldMeshLoaded
# WHAT IT DOES: Says whether a block of the map is in view.
# HOW: Looks for it in the list at ready_meshes.
# Entry: the block's column and row. Exit: 1 or 0.
.section .text.IsWorldMeshLoaded, "ax", @progbits
.globl IsWorldMeshLoaded
IsWorldMeshLoaded:
    lui $v1, %hi(ready_meshes)
    lw $v1, %lo(ready_meshes)($v1)
    nop
    beq $v1, $zero, .L800A8324
     nop
    sll $v0, $a0, 16
    sra $a2, $v0, 16
    sll $v0, $a1, 16
    sra $a0, $v0, 16
.L800A82F4:
    lh $v0, 0x10($v1)
    nop
    bne $v0, $a2, .L800A8314
     nop
    lh $v0, 0x12($v1)
    nop
    beq $v0, $a0, .L800A8324
     nop
.L800A8314:
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A82F4
     nop
.L800A8324:
    jr $ra
     sltu $v0, $zero, $v1

# @routine world 800A832C LoadFirstWorldBlocks
# WHAT IT DOES: Loads the four map sections round the player before the map appears.
# HOW: Finds the section up and to the left. The part of the main map the story has changed stands in the file
#      behind the 63 others and replaces them. Reads four sections at once and waits for the end. The
#      sections follow each other in the file so that any two by two neighbours are given their numbers here.
# Entry: nothing. Exit: the four sections are in memory and in the list of those that are ready.
.section .text.LoadFirstWorldBlocks, "ax", @progbits
.globl LoadFirstWorldBlocks
LoadFirstWorldBlocks:
    addiu $sp, $sp, -0x30
    addiu $a0, $sp, 0x10
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    jal GetPlayerEntityPosition
     sw $s0, 0x20($sp)
    lw $v0, 0x10($sp)
    lw $v1, 0x18($sp)
    addiu $v0, $v0, -0x4000
    sra $s0, $v0, 15
    addiu $v1, $v1, -0x4000
    jal GetWorldMapKind
     sra $s1, $v1, 15
    addu $s2, $v0, $zero
    ori $v0, $zero, 0x2
    bne $s2, $v0, .L800A837C
     nop
    addiu $s0, $s0, -0x3
    addiu $s1, $s1, -0x2
.L800A837C:
    bgez $s0, .L800A839C
     nop
    lui $at, %hi(world_sections_across)
    addiu $at, $at, %lo(world_sections_across)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    addu $s0, $s0, $v0
.L800A839C:
    bgez $s1, .L800A83BC
     nop
    lui $at, %hi(world_sections_down)
    addiu $at, $at, %lo(world_sections_down)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    addu $s1, $s1, $v0
.L800A83BC:
    lui $at, %hi(world_sections_across)
    addiu $at, $at, %lo(world_sections_across)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    mult $v0, $s1
    mflo $v0
    bne $s2, $zero, .L800A84C4
     addu $a2, $v0, $s0
    lui $v0, %hi(world_story_step)
    lw $v0, %lo(world_story_step)($v0)
    nop
    blez $v0, .L800A8414
     addiu $v0, $s0, -0x4
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A8414
     addiu $v1, $s1, -0x4
    sltiu $v0, $v1, 0x2
    beq $v0, $zero, .L800A8414
     sll $v0, $v1, 1
    addu $v0, $v0, $s0
    addiu $a2, $v0, 0x3B
.L800A8414:
    lui $v0, %hi(world_story_step)
    lw $v0, %lo(world_story_step)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800A8450
     addiu $v0, $s0, -0x4
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800A8450
     addiu $v1, $s1, -0x3
    sltiu $v0, $v1, 0x2
    beq $v0, $zero, .L800A8450
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $s0
    addiu $a2, $v0, 0x3F
.L800A8450:
    lui $v0, %hi(world_story_step)
    lw $v0, %lo(world_story_step)($v0)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A8484
     addiu $v0, $s0, -0x5
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A8484
     slti $v0, $s1, 0x5
    bne $v0, $zero, .L800A8484
     sll $v0, $s1, 1
    addu $v0, $v0, $s0
    addiu $a2, $v0, 0x3A
.L800A8484:
    lui $v0, %hi(world_story_step)
    lw $v0, %lo(world_story_step)($v0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800A84C8
     lui $a1, 0x2
    addiu $v0, $s0, -0x1
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800A84C8
     addiu $v1, $s1, -0x4
    sltiu $v0, $v1, 0x2
    beq $v0, $zero, .L800A84C8
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $s0
    addiu $a2, $v0, 0x4C
.L800A84C4:
    lui $a1, 0x2
.L800A84C8:
    ori $a1, $a1, 0xE000
    sll $v0, $s2, 3
    sll $a0, $a2, 1
    addu $a0, $a0, $a2
    sll $a0, $a0, 3
    subu $a0, $a0, $a2
    sll $a0, $a0, 2
    addu $a3, $zero, $zero
    lui $at, %hi(world_first_section_files)
    addiu $at, $at, %lo(world_first_section_files)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $a2, %hi(worldBlockBuffer)
    lw $a2, %lo(worldBlockBuffer)($a2)
    jal DiscRead
     addu $a0, $a0, $v0
.L800A8508:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A8508
     addu $t1, $zero, $zero
    lui $t4, 0x9249
    ori $t4, $t4, 0x2493
    lui $v0, %hi(D_800E5708)
    addiu $v0, $v0, %lo(D_800E5708)
    lui $at, %hi(free_sections)
    sw $v0, %lo(free_sections)($at)
    addiu $v0, $v0, -0x20
    lui $at, %hi(ready_sections)
    sw $v0, %lo(ready_sections)($at)
    lui $at, %hi(D_800E5700)
    sw $zero, %lo(D_800E5700)($at)
    addu $a2, $s1, $t1
.L800A8548:
    mult $a2, $t4
    addu $t0, $zero, $zero
    andi $v1, $a2, 0x1
    sll $v0, $v1, 3
    addu $t3, $v0, $v1
    addu $a1, $s0, $zero
    sra $v1, $a2, 31
    mfhi $v0
    addu $v0, $v0, $a2
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $v1, $a2, $v1
    sll $v0, $v1, 3
    addu $t2, $v0, $v1
.L800A8588:
    sll $v0, $t1, 1
    addu $v0, $v0, $t0
    sll $a3, $v0, 3
    ori $v0, $zero, 0x2
    bne $s2, $v0, .L800A8608
     nop
    bgez $a2, .L800A85AC
     addu $v1, $a2, $zero
    addiu $v1, $a2, 0x3
.L800A85AC:
    lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $a1, $v0
    sra $v0, $v1, 2
    sll $v0, $v0, 2
    subu $v0, $a2, $v0
    addiu $v0, $v0, 0x2
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sra $v0, $a1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a1, $v0
    addu $a0, $a0, $v0
    addiu $a0, $a0, 0x3
    lui $at, %hi(D_800E56EC)
    addiu $at, $at, %lo(D_800E56EC)
    addu $at, $at, $a3
    sh $a0, 0x0($at)
    j .L800A865C
     addiu $t0, $t0, 0x1
.L800A8608:
    ori $v0, $zero, 0x3
    bne $s2, $v0, .L800A861C
     andi $v0, $a1, 0x1
    j .L800A8648
     addu $v0, $t3, $v0
.L800A861C:
    lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    mult $a1, $v0
    sra $v0, $a1, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $v0, $a1, $v0
    addu $v0, $t2, $v0
.L800A8648:
    lui $at, %hi(D_800E56EC)
    addiu $at, $at, %lo(D_800E56EC)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    addiu $t0, $t0, 0x1
.L800A865C:
    slti $v0, $t0, 0x2
    bne $v0, $zero, .L800A8588
     addiu $a1, $a1, 0x1
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x2
    bne $v0, $zero, .L800A8548
     addu $a2, $s1, $t1
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800A8694 FreeWorldBlockSlotsFrom
# WHAT IT DOES: Gives the memory of the last map sections to something else.
# HOW: Loading must be off, or it is error 14. Empties the lists of what is wanted and of what is read, and
#      takes every section from the given one on out of the list of those that are ready.
# Entry: the first section that is given up. Exit: the address of its memory.
.section .text.FreeWorldBlockSlotsFrom, "ax", @progbits
.globl FreeWorldBlockSlotsFrom
FreeWorldBlockSlotsFrom:
    lui $v0, %hi(world_loading_on)
    lw $v0, %lo(world_loading_on)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $v0, $zero, .L800A86B8
     sw $ra, 0x14($sp)
    jal ReportWorldError
     ori $a0, $zero, 0xE
.L800A86B8:
    lui $v0, %hi(wanted_sections)
    lw $v0, %lo(wanted_sections)($v0)
    nop
    beq $v0, $zero, .L800A86E0
     addu $a0, $zero, $zero
.L800A86CC:
    addu $a0, $v0, $zero
    lw $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800A86CC
     nop
.L800A86E0:
    beq $a0, $zero, .L800A870C
     addu $a1, $zero, $zero
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    lui $v1, %hi(wanted_sections)
    lw $v1, %lo(wanted_sections)($v1)
    lui $at, %hi(wanted_sections)
    sw $zero, %lo(wanted_sections)($at)
    sw $v0, 0x0($a0)
    lui $at, %hi(free_wanted_sections)
    sw $v1, %lo(free_wanted_sections)($at)
.L800A870C:
    lui $a0, %hi(unread_sections)
    lw $a0, %lo(unread_sections)($a0)
    nop
    beq $a0, $zero, .L800A8734
     nop
.L800A8720:
    addu $a1, $a0, $zero
    lw $a0, 0x0($a0)
    nop
    bne $a0, $zero, .L800A8720
     nop
.L800A8734:
    beq $a1, $zero, .L800A8760
     nop
    lui $v0, %hi(free_sections)
    lw $v0, %lo(free_sections)($v0)
    lui $v1, %hi(unread_sections)
    lw $v1, %lo(unread_sections)($v1)
    lui $at, %hi(unread_sections)
    sw $zero, %lo(unread_sections)($at)
    sw $v0, 0x0($a1)
    lui $at, %hi(free_sections)
    sw $v1, %lo(free_sections)($at)
.L800A8760:
    lui $a0, %hi(ready_sections)
    lw $a0, %lo(ready_sections)($a0)
    nop
    beq $a0, $zero, .L800A8800
     addu $a1, $zero, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 13
    lui $v1, %hi(world_section_places)
    addiu $v1, $v1, %lo(world_section_places)
    addu $v1, $v0, $v1
    sltu $v0, $a0, $v1
.L800A878C:
    bne $v0, $zero, .L800A87EC
     nop
    beq $a1, $zero, .L800A87A8
     nop
    lw $v0, 0x0($a0)
    j .L800A87B8
     sw $v0, 0x0($a1)
.L800A87A8:
    lw $v0, 0x0($a0)
    nop
    lui $at, %hi(ready_sections)
    sw $v0, %lo(ready_sections)($at)
.L800A87B8:
    lui $v0, %hi(free_sections)
    lw $v0, %lo(free_sections)($v0)
    lui $at, %hi(free_sections)
    sw $a0, %lo(free_sections)($at)
    beq $a1, $zero, .L800A87DC
     sw $v0, 0x0($a0)
    lw $a0, 0x0($a1)
    j .L800A87F4
     nop
.L800A87DC:
    lui $a0, %hi(ready_sections)
    lw $a0, %lo(ready_sections)($a0)
    j .L800A87F4
     nop
.L800A87EC:
    addu $a1, $a0, $zero
    lw $a0, 0x0($a0)
.L800A87F4:
    nop
    bne $a0, $zero, .L800A878C
     sltu $v0, $a0, $v1
.L800A8800:
    sll $v1, $s0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $v1, %hi(worldBlockBuffer)
    lw $v1, %lo(worldBlockBuffer)($v1)
    sll $v0, $v0, 11
    addu $v0, $v0, $v1
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A883C SetWorldStepOut
# WHAT IT DOES: Sets the state world_place_check to 2 and keeps a number with it.
# HOW: The frame uses the number only while the state is 1.
# Entry: the number. Exit: nothing.
.section .text.SetWorldStepOut, "ax", @progbits
.globl SetWorldStepOut
SetWorldStepOut:
    ori $v0, $zero, 0x2
    lui $at, %hi(world_place_check)
    sw $v0, %lo(world_place_check)($at)
    lui $at, %hi(worldStepOutDistance)
    sw $a0, %lo(worldStepOutDistance)($at)
    jr $ra
     nop

# @routine world 800A8858 SetWorldChangeStage
# WHAT IT DOES: Says how far the story has changed the main map.
# HOW: Writes world_story_step. Each step of 1 to 4 replaces some sections by others.
# Entry: the step. Exit: nothing.
.section .text.SetWorldChangeStage, "ax", @progbits
.globl SetWorldChangeStage
SetWorldChangeStage:
    lui $at, %hi(world_story_step)
    sw $a0, %lo(world_story_step)($at)
    jr $ra
     nop

# @routine world 800A8868 GetPlayerGroundNormal
# WHAT IT DOES: Gives the slope of the ground below the player.
# HOW: Adds the three vectors the found triangle names. world_player_mesh is its mesh.
# Entry: where to put the sum. Exit: nothing.
.section .text.GetPlayerGroundNormal, "ax", @progbits
.globl GetPlayerGroundNormal
GetPlayerGroundNormal:
    lui $v1, %hi(world_mesh_triangle)
    lw $v1, %lo(world_mesh_triangle)($v1)
    lui $v0, %hi(world_player_mesh)
    lw $v0, %lo(world_player_mesh)($v0)
    lbu $a2, 0x0($v1)
    lw $v0, 0xC($v0)
    lbu $a1, 0x1($v1)
    lbu $v1, 0x2($v1)
    sll $a2, $a2, 3
    addu $a2, $a2, $v0
    sll $a1, $a1, 3
    addu $a1, $a1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lh $v0, 0x0($a2)
    lh $a3, 0x0($a1)
    lh $t0, 0x0($v1)
    addu $v0, $v0, $a3
    addu $v0, $v0, $t0
    sw $v0, 0x0($a0)
    lh $v0, 0x2($a2)
    lh $a3, 0x2($a1)
    lh $t0, 0x2($v1)
    addu $v0, $v0, $a3
    addu $v0, $v0, $t0
    sw $v0, 0x4($a0)
    lh $v0, 0x4($a2)
    lh $a1, 0x4($a1)
    lh $v1, 0x4($v1)
    addu $v0, $v0, $a1
    addu $v0, $v0, $v1
    jr $ra
     sw $v0, 0x8($a0)
