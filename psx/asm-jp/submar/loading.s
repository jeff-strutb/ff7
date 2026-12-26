# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A12EC StartSubNoises
# WHAT IT DOES: Loads the two sound files and starts the sounds that run all through the game.
# HOW: The volumes of the music and of three channels come first, then the two sounds of the engine.
# Entry: the stage, which is not used. Exit: the sound data sub_first_sound_data and sub_second_sound_data.
.section .text.StartSubNoises, "ax", @progbits
.globl StartSubNoises
StartSubNoises:
    addiu $sp, $sp, -0x20
    lui $a2, %hi(sub_first_sound_data)
    addiu $a2, $a2, %lo(sub_first_sound_data)
    lui $a0, %hi(sub_first_sound_file)
    lw $a0, %lo(sub_first_sound_file)($a0)
    lui $a1, %hi(D_800AD334)
    lw $a1, %lo(D_800AD334)($a1)
    addu $a3, $zero, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal DiscRead
     sw $s0, 0x10($sp)
.L800A1320:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1320
     nop
    lui $a2, %hi(sub_second_sound_data)
    addiu $a2, $a2, %lo(sub_second_sound_data)
    lui $a0, %hi(sub_second_sound_file)
    lw $a0, %lo(sub_second_sound_file)($a0)
    lui $a1, %hi(D_800AD33C)
    lw $a1, %lo(D_800AD33C)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800A1350:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1350
     ori $v0, $zero, 0xC0
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $s1, $zero, 0x1
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s2, $zero, 0x7E
    ori $v0, $zero, 0xA0
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA1
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA2
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s1, $zero, 0x40
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x238
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x230
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine submar 800A1444 SubPictureLoad
# WHAT IT DOES: Puts a picture file into video memory and notes where its parts went.
# HOW: Of the palettes only one row of 256 colours is sent. A part without data is passed over.
# Entry: the file, the record to fill. Exit: the record; it stays as it was when the file is no picture.
.section .text.SubPictureLoad, "ax", @progbits
.globl SubPictureLoad
SubPictureLoad:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L800A160C
     addu $s1, $a1, $zero
    lw $v0, 0x4($s0)
    nop
    andi $s2, $v0, 0x7
    sw $s2, 0x0($s1)
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A152C
     nop
    addiu $s0, $s0, 0x8
    lw $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A1520
     addiu $a0, $sp, 0x10
    lhu $v0, 0x4($s0)
    addiu $a1, $s0, 0xC
    sh $v0, 0x10($sp)
    lhu $v1, 0x6($s0)
    ori $v0, $zero, 0x100
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x16($sp)
    jal LoadImage
     sh $v1, 0x12($sp)
    lhu $v1, 0x6($s0)
    lhu $v0, 0x4($s0)
    sll $v1, $v1, 6
    srl $v0, $v0, 4
    andi $v0, $v0, 0x3F
    or $v1, $v1, $v0
    sh $v1, 0x16($s1)
    lhu $v0, 0x10($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x12($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0x16($sp)
    nop
    sh $v0, 0x12($s1)
.L800A1520:
    lw $v0, 0x0($s0)
    j .L800A1530
     addu $s0, $s0, $v0
.L800A152C:
    addiu $s0, $s0, 0x8
.L800A1530:
    lw $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L800A160C
     addiu $a0, $s0, 0x4
    jal LoadImage
     addiu $a1, $s0, 0xC
    jal GetGraphType
     addiu $s3, $s1, 0x14
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A1578
     andi $v0, $s2, 0x3
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A15A4
     andi $a0, $s2, 0x3
    andi $v0, $s2, 0x3
.L800A1578:
    sll $v0, $v0, 9
    lhu $v1, 0x6($s0)
    lhu $a0, 0x4($s0)
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A15D8
     or $v0, $v0, $a0
.L800A15A4:
    sll $a0, $a0, 7
    lhu $a1, 0x6($s0)
    lhu $v1, 0x4($s0)
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $v0, $a0, $a1
.L800A15D8:
    sh $v0, 0x0($s3)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0xA($s1)
.L800A160C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine submar 800A162C SubPanelPicturesLoad
# WHAT IT DOES: Loads the two pictures of the panel into video memory.
# HOW: Both go through the same place in main memory, one after the other.
# Entry: nothing. Exit: the records sub_message_picture and sub_panel_picture.
.section .text.SubPanelPicturesLoad, "ax", @progbits
.globl SubPanelPicturesLoad
SubPanelPicturesLoad:
    addiu $sp, $sp, -0x18
    lui $a2, 0x8010
    lui $a0, %hi(sub_message_picture_file)
    lw $a0, %lo(sub_message_picture_file)($a0)
    lui $a1, %hi(D_800AD344)
    lw $a1, %lo(D_800AD344)($a1)
    sw $ra, 0x10($sp)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A1650:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1650
     nop
    lui $a1, %hi(sub_message_picture)
    addiu $a1, $a1, %lo(sub_message_picture)
    jal SubPictureLoad
     lui $a0, 0x8010
    lui $a2, 0x8010
    lui $a0, %hi(sub_panel_picture_file)
    lw $a0, %lo(sub_panel_picture_file)($a0)
    lui $a1, %hi(D_800AD34C)
    lw $a1, %lo(D_800AD34C)($a1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A168C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A168C
     nop
    lui $a1, %hi(sub_panel_picture)
    addiu $a1, $a1, %lo(sub_panel_picture)
    jal SubPictureLoad
     lui $a0, 0x8010
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine submar 800A16BC SubStageLoad
# WHAT IT DOES: Loads a stage and brings its values into the form the game uses.
# HOW: The routes and the enemies are set up. The least depth is given in cells and is kept to 0-15, as is the
#      number added to every depth of the map. The torpedoes' lives follow from their ranges and speeds.
# Entry: the stage. Exit: sub_stage, the routes and the enemies.
.section .text.SubStageLoad, "ax", @progbits
.globl SubStageLoad
SubStageLoad:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x6
    beq $v0, $zero, .L800A170C
     sw $ra, 0x10($sp)
    lui $v0, %hi(sub_stage_files)
    addiu $v0, $v0, %lo(sub_stage_files)
    sll $a1, $a0, 3
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lui $a2, %hi(sea_map)
    addiu $a2, $a2, %lo(sea_map)
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    jal DiscRead
     addu $a3, $zero, $zero
.L800A16FC:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A16FC
     nop
.L800A170C:
    lui $a0, %hi(enemy_route_points)
    addiu $a0, $a0, %lo(enemy_route_points)
    jal LoadEnemyRoutes
     nop
    lui $a0, %hi(D_800B1EB0)
    addiu $a0, $a0, %lo(D_800B1EB0)
    jal PlaceEnemySubs
     nop
    lui $v1, %hi(D_800B1E64)
    lw $v1, %lo(D_800B1E64)($v1)
    nop
    sltiu $v0, $v1, 0x10
    bne $v0, $zero, .L800A1748
     nop
    addu $v1, $zero, $zero
.L800A1748:
    lui $a1, %hi(D_800B1E60)
    lw $a1, %lo(D_800B1E60)($a1)
    sll $v1, $v1, 18
    lui $at, %hi(D_800B1E64)
    sw $v1, %lo(D_800B1E64)($at)
    sltiu $v0, $a1, 0x10
    bne $v0, $zero, .L800A176C
     nop
    addu $a1, $zero, $zero
.L800A176C:
    lui $v1, %hi(D_800B1E70)
    lw $v1, %lo(D_800B1E70)($v1)
    lui $v0, %hi(D_800B1E74)
    lw $v0, %lo(D_800B1E74)($v0)
    sll $v1, $v1, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A1790
     nop
    break 7
.L800A1790:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A17A8
     lui $at, 0x8000
    bne $v1, $at, .L800A17A8
     nop
    break 6
.L800A17A8:
    mflo $v1
    lui $v0, %hi(D_800B1E7C)
    lw $v0, %lo(D_800B1E7C)($v0)
    lui $a0, %hi(D_800B1E80)
    lw $a0, %lo(D_800B1E80)($a0)
    sll $v0, $v0, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A17D0
     nop
    break 7
.L800A17D0:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A17E8
     lui $at, 0x8000
    bne $v0, $at, .L800A17E8
     nop
    break 6
.L800A17E8:
    mflo $v0
    lui $at, %hi(D_800B1E60)
    sw $a1, %lo(D_800B1E60)($at)
    lui $at, %hi(D_800B1E78)
    sw $v1, %lo(D_800B1E78)($at)
    lui $at, %hi(D_800B1E84)
    sw $v0, %lo(D_800B1E84)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
