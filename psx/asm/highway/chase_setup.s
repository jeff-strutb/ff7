# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A34A4 DrawChaseArcadeScore
# WHAT IT DOES: writes the arcade chase's score, high score and message on the screen.
# HOW: numbers by their own routine, the words as pieces of a picture.
# Entry: frame = the frame that is being made; chase_high_score, chase_score, chase_message. Exit: polygons in the frame.
.section .text.DrawChaseArcadeScore, "ax", @progbits
.globl DrawChaseArcadeScore
DrawChaseArcadeScore:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    ori $a2, $zero, 0x55
    lui $a1, %hi(chase_high_score)
    lw $a1, %lo(chase_high_score)($a1)
    ori $a3, $zero, 0x18
    sw $s0, 0x30($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x38($sp)
    jal DrawChaseSmallNumber
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x12
    ori $a3, $zero, 0x14
    ori $t0, $zero, 0x6C
    ori $v1, $zero, 0x14
    ori $v0, $zero, 0x20
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $t0, 0x20($sp)
    sw $v1, 0x24($sp)
    jal DrawChasePicture
     sw $zero, 0x28($sp)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xF8
    lui $a1, %hi(chase_score)
    lw $a1, %lo(chase_score)($a1)
    ori $a3, $zero, 0x1A
    jal DrawChaseLargeNumber
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0xC8
    ori $a3, $zero, 0x14
    ori $v1, $zero, 0x6D
    ori $v0, $zero, 0x1B
    sw $v1, 0x10($sp)
    sw $v0, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $v0, 0x24($sp)
    jal DrawChasePicture
     sw $zero, 0x28($sp)
    lui $v0, %hi(chase_message)
    lbu $v0, %lo(chase_message)($v0)
    nop
    bne $v0, $s0, .L800A35B0
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x64
    ori $a3, $zero, 0x50
    ori $t0, $zero, 0x76
    ori $v1, $zero, 0x3A
    ori $v0, $zero, 0x3C
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $t0, 0x20($sp)
    sw $v1, 0x24($sp)
    jal DrawChasePicture
     sw $zero, 0x28($sp)
.L800A35B0:
    lui $v1, %hi(chase_message)
    lbu $v1, %lo(chase_message)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A3610
     ori $v0, $zero, 0x3
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x64
    ori $a3, $zero, 0x50
    ori $t0, $zero, 0x75
    ori $v1, $zero, 0x38
    ori $v0, $zero, 0x82
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0x3C
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $v0, 0x1C($sp)
    sw $t0, 0x20($sp)
    sw $v1, 0x24($sp)
    jal DrawChasePicture
     sw $zero, 0x28($sp)
    lui $v1, %hi(chase_message)
    lbu $v1, %lo(chase_message)($v1)
    ori $v0, $zero, 0x3
.L800A3610:
    bne $v1, $v0, .L800A3650
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x64
    ori $a3, $zero, 0x50
    ori $t0, $zero, 0x73
    ori $v1, $zero, 0x3E
    ori $v0, $zero, 0x81
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $t0, 0x20($sp)
    sw $v1, 0x24($sp)
    jal DrawChasePicture
     sw $zero, 0x28($sp)
.L800A3650:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine highway 800A3668 SetUpChase
# WHAT IT DOES: sets up everything the chase needs: objects, models, riders, camera, sky and the first 80 pieces of
#               road.
# HOW: calls the parts one after another; the corners of a road edge get their heights, 0 for the road and 90 up for
#      the walls. The pieces' wall pictures repeat after eight.
# Entry: the files are in memory. Exit: the chase can begin.
.section .text.SetUpChase, "ax", @progbits
.globl SetUpChase
SetUpChase:
    addiu $sp, $sp, -0x28
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    addu $a3, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal GetTPage
     sw $s0, 0x18($sp)
    lui $a0, %hi(chase_draw_mode)
    addiu $a0, $a0, %lo(chase_draw_mode)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    jal ClearChaseObjects
     addu $s0, $zero, $zero
    jal ShareChaseFastRam
     nop
    jal OpenChaseModels
     nop
    lui $s1, %hi(chase_models)
    addiu $s1, $s1, %lo(chase_models)
.L800A36C8:
    jal MakeChaseModel
     addu $a0, $s0, $zero
    sw $v0, 0x0($s1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xB5
    bne $v0, $zero, .L800A36C8
     addiu $s1, $s1, 0x4
    jal ClearChasePad
     addu $s0, $zero, $zero
    jal StartHighwayActors
     addu $s1, $zero, $zero
    jal StartRoad
     nop
    jal MakeChaseViewPlanes
     nop
    jal SetUpChaseCamera
     nop
    jal ResetHighwayGame
     nop
    jal MakeHighwayBackdrop
     nop
    jal SetUpRiderModels
     nop
    jal ResetHighwayEffects
     nop
    lui $v0, %hi(chase_camera)
    lw $v0, %lo(chase_camera)($v0)
    addiu $v1, $zero, -0x5A
    sh $zero, 0xAA($v0)
    sh $zero, 0xAC($v0)
    sh $zero, 0xB2($v0)
    sh $zero, 0xB4($v0)
    sh $v1, 0xBA($v0)
    sh $zero, 0xBC($v0)
    sh $v1, 0xC2($v0)
    sh $zero, 0xC4($v0)
.L800A3758:
    bgez $s0, .L800A3764
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x7
.L800A3764:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $s0, $v0
    lui $at, %hi(D_800BE5A4)
    addiu $at, $at, %lo(D_800BE5A4)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal LayRoadPiece
     addiu $s1, $s1, 0x144
    lui $v0, %hi(road_pieces_passed)
    lw $v0, %lo(road_pieces_passed)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x1
    lui $at, %hi(road_pieces_passed)
    sw $v0, %lo(road_pieces_passed)($at)
    slti $v0, $s0, 0x50
    bne $v0, $zero, .L800A3758
     nop
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A37C4 SetUpChaseFrames
# WHAT IT DOES: sets up the two frames and the processors that draw.
# HOW: each frame is drawn while the other is shown, 320 by 240, one below the other in the picture memory. The view's
#      middle is the screen's, its distance 300; the light fades between 6500 and 11500.
# Entry: nothing. Exit: chase_frames, chase_frame = the first frame.
.section .text.SetUpChaseFrames, "ax", @progbits
.globl SetUpChaseFrames
SetUpChaseFrames:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(chase_frames)
    addiu $s2, $s2, %lo(chase_frames)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    sw $s0, 0x18($sp)
    ori $s0, $zero, 0xF0
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s2, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800E8FAC)
    addiu $a0, $a0, %lo(D_800E8FAC)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800E9008)
    addiu $a0, $a0, %lo(D_800E9008)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xA0
    lui $at, %hi(D_800C4C64)
    sb $zero, %lo(D_800C4C64)($at)
    lui $at, %hi(D_800E8FC4)
    sb $zero, %lo(D_800E8FC4)($at)
    lui $at, %hi(D_800C4C65)
    sb $zero, %lo(D_800C4C65)($at)
    lui $at, %hi(D_800C4C66)
    sb $zero, %lo(D_800C4C66)($at)
    lui $at, %hi(D_800C4C67)
    sb $zero, %lo(D_800C4C67)($at)
    lui $at, %hi(D_800E8FC5)
    sb $zero, %lo(D_800E8FC5)($at)
    lui $at, %hi(D_800E8FC6)
    sb $zero, %lo(D_800E8FC6)($at)
    lui $at, %hi(D_800E8FC7)
    sb $zero, %lo(D_800E8FC7)($at)
    jal SetGeomOffset
     ori $a1, $zero, 0x78
    jal SetGeomScreen
     ori $a0, $zero, 0x12C
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal SetBackColor
     ori $a2, $zero, 0x80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x1964
    ori $a1, $zero, 0x2CEC
    jal SetFogNearFar
     ori $a2, $zero, 0x12C
    addiu $s1, $s2, 0x5088
    jal SetUpChasePolygons
     addu $a0, $s1, $zero
    lui $s0, %hi(D_800EE034)
    addiu $s0, $s0, %lo(D_800EE034)
    jal SetUpChasePolygons
     addu $a0, $s0, $zero
    jal FreeChasePolygons
     addu $a0, $s1, $zero
    jal FreeChasePolygons
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x98
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lui $a0, %hi(D_800E9044)
    addiu $a0, $a0, %lo(D_800E9044)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    addiu $a0, $s2, 0x5038
    jal ClearOTagR
     ori $a1, $zero, 0x14
    lui $a0, %hi(D_800EDFE4)
    addiu $a0, $a0, %lo(D_800EDFE4)
    jal ClearOTagR
     ori $a1, $zero, 0x14
    addiu $a0, $s2, 0x70
    jal ClearOTagR
     ori $a1, $zero, 0xA
    lui $a0, %hi(D_800E901C)
    addiu $a0, $a0, %lo(D_800E901C)
    jal ClearOTagR
     ori $a1, $zero, 0xA
    lui $at, %hi(chase_frame)
    sw $s2, %lo(chase_frame)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A397C EmptyChaseFrame
# WHAT IT DOES: empties the frame that is being made.
# HOW: clears its three drawing orders and frees all its polygons.
# Entry: chase_frame = the frame. Exit: the frame is empty.
.section .text.EmptyChaseFrame, "ax", @progbits
.globl EmptyChaseFrame
EmptyChaseFrame:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    ori $a1, $zero, 0x1000
    sw $ra, 0x10($sp)
    jal ClearOTagR
     addiu $a0, $a0, 0x98
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    ori $a1, $zero, 0x14
    jal ClearOTagR
     addiu $a0, $a0, 0x5038
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    ori $a1, $zero, 0xA
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal FreeChasePolygons
     addiu $a0, $a0, 0x5088
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A39E0 SetUpChasePolygons
# WHAT IT DOES: makes the polygons of a frame ready once, each of its kind.
# HOW: one loop for each kind.
# Entry: packets = the frame's polygons. Exit: their lengths and codes are set.
.section .text.SetUpChasePolygons, "ax", @progbits
.globl SetUpChasePolygons
SetUpChasePolygons:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x20
.L800A3A00:
    jal SetPolyG3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9C4
    bne $v0, $zero, .L800A3A00
     addiu $s1, $s1, 0x1C
    addu $s0, $zero, $zero
    lui $s1, 0x1
    ori $s1, $s1, 0x1190
.L800A3A24:
    jal SetPolyG4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L800A3A24
     addiu $s1, $s1, 0x24
    addu $s0, $zero, $zero
    lui $s1, 0x1
    ori $s1, $s1, 0x11D8
.L800A3A48:
    jal SetPolyFT3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x320
    bne $v0, $zero, .L800A3A48
     addiu $s1, $s1, 0x20
    addu $s0, $zero, $zero
    lui $s1, 0x1
    ori $s1, $s1, 0x75D8
.L800A3A6C:
    jal SetPolyFT4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x320
    bne $v0, $zero, .L800A3A6C
     addiu $s1, $s1, 0x28
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A3AA0 FreeChasePolygons
# WHAT IT DOES: frees all polygons of a frame.
# HOW: sets the pointer to the next free one of each kind to the first. Three kinds share the first room, two have none.
# Entry: packets = the frame's polygons. Exit: its eight pointers.
.section .text.FreeChasePolygons, "ax", @progbits
.globl FreeChasePolygons
FreeChasePolygons:
    lui $a1, 0x1
    ori $a1, $a1, 0x1190
    lui $a2, 0x1
    ori $a2, $a2, 0x11D8
    lui $a3, 0x1
    ori $a3, $a3, 0x75D8
    lui $v1, 0x1
    ori $v1, $v1, 0xF2D8
    addiu $v0, $a0, 0x20
    addu $a1, $a0, $a1
    addu $a2, $a0, $a2
    addu $a3, $a0, $a3
    addu $v1, $a0, $v1
    sw $v0, 0x0($a0)
    sw $v0, 0x4($a0)
    sw $v0, 0x8($a0)
    sw $a1, 0xC($a0)
    sw $a2, 0x10($a0)
    sw $a3, 0x14($a0)
    sw $v1, 0x18($a0)
    jr $ra
     sw $v1, 0x1C($a0)
