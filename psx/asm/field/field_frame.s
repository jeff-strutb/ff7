# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A2314 UpdateField
# WHAT IT DOES: Runs one field, picture after picture, until it asks for something else.
# HOW: Sets up the ground, the tiles and the rain, then loops: read the buttons, let the scripts run, scroll and
#      shake the view, move the models, draw, wait for the last picture and show it. While a movie plays the whole
#      picture belongs to it, and only the bars above, between and below are cleared. Pictures of 24 bits are 480
#      wide in video memory, the others 320. The four shoulder buttons with start and select leave the game. The
#      screen is dark until the second picture is ready.
# Entry: last_game_mode, what ran before. Exit: game_mode says which program is due: 2 battle, 5 the menu, 12, 13, 16;
#      it stays as it was for another field or another game. It is declared to give a value and sets none.
.section .text.UpdateField, "ax", @progbits
.globl UpdateField
UpdateField:
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_800A0024)
    addiu $a1, $a1, %lo(D_800A0024)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lui $a1, %hi(D_800A002C)
    addiu $a1, $a1, %lo(D_800A002C)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    lui $a1, %hi(D_800A0034)
    addiu $a1, $a1, %lo(D_800A0034)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    lui $a1, %hi(D_800A003C)
    addiu $a1, $a1, %lo(D_800A003C)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x2B($sp)
    swr $v0, 0x28($sp)
    swl $v1, 0x2F($sp)
    swr $v1, 0x2C($sp)
    lui $a1, %hi(D_800A0044)
    addiu $a1, $a1, %lo(D_800A0044)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x33($sp)
    swr $v0, 0x30($sp)
    swl $v1, 0x37($sp)
    swr $v1, 0x34($sp)
    lui $a1, %hi(D_800A004C)
    addiu $a1, $a1, %lo(D_800A004C)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3B($sp)
    swr $v0, 0x38($sp)
    swl $v1, 0x3F($sp)
    swr $v1, 0x3C($sp)
    ori $v0, $zero, 0xA0
    lui $at, %hi(screenCentreX)
    sw $v0, %lo(screenCentreX)($at)
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x78
    lui $at, %hi(screenCentreY)
    sw $v1, %lo(screenCentreY)($at)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A2478
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xD
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A2478
     nop
    jal FieldModelsLoad
     nop
.L800A2478:
    lui $v0, %hi(walkmeshSection)
    lw $v0, %lo(walkmeshSection)($v0)
    nop
    lw $a0, 0x0($v0)
    nop
    addiu $a0, $a0, 0x4
    lui $at, %hi(ground_corners)
    sw $a0, %lo(ground_corners)($at)
    lw $v0, 0x0($v0)
    nop
    lhu $v1, 0x0($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(last_game_mode)
    lhu $v1, %lo(last_game_mode)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(ground_neighbours)
    sw $v0, %lo(ground_neighbours)($at)
    ori $v0, $zero, 0x5
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    beq $v1, $v0, .L800A251C
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A251C
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xD
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A251C
     nop
    jal PlacePlayerOnWalkmesh
     nop
.L800A251C:
    lui $s0, %hi(D_800E9704)
    addiu $s0, $s0, %lo(D_800E9704)
    lui $a1, %hi(D_800F3344)
    addiu $a1, $a1, %lo(D_800F3344)
    lui $a2, %hi(D_800F5B44)
    addiu $a2, $a2, %lo(D_800F5B44)
    lui $a3, %hi(D_800F72CC)
    addiu $a3, $a3, %lo(D_800F72CC)
    jal BackgroundTilesMake
     addu $a0, $s0, $zero
    lui $a0, %hi(D_80100FA0)
    addiu $a0, $a0, %lo(D_80100FA0)
    lui $a1, %hi(D_8010ABE0)
    addiu $a1, $a1, %lo(D_8010ABE0)
    lui $a2, %hi(D_8010D3E0)
    addiu $a2, $a2, %lo(D_8010D3E0)
    lui $a3, %hi(D_8010EB68)
    addiu $a3, $a3, %lo(D_8010EB68)
    jal BackgroundTilesMake
     ori $s3, $zero, 0x1
    jal RainInit
     addiu $a0, $s0, -0x4914
    lui $a0, %hi(D_800FC68C)
    addiu $a0, $a0, %lo(D_800FC68C)
    jal RainInit
     nop
    lui $s2, %hi(field_state)
    addiu $s2, $s2, %lo(field_state)
    addiu $s4, $s2, 0x1
    lui $at, %hi(moviePlaying)
    sh $zero, %lo(moviePlaying)($at)
    lui $at, %hi(movieJustEnded)
    sh $zero, %lo(movieJustEnded)($at)
    lui $at, %hi(movieInUse)
    sh $zero, %lo(movieInUse)($at)
    lui $at, %hi(playerSlideOff)
    sb $zero, %lo(playerSlideOff)($at)
    lui $at, %hi(preloadState)
    sh $zero, %lo(preloadState)($at)
    sll $v0, $s3, 16
.L800A25BC:
    bne $v0, $zero, .L800A25E4
     nop
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
.L800A25E4:
    nop
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    andi $v0, $v0, 0x1
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    lui $a2, %hi(screen_buffer)
    lhu $a2, %lo(screen_buffer)($a2)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    ori $a1, $zero, 0x1000
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(field_buffers)
    addiu $v1, $v1, %lo(field_buffers)
    addu $s1, $v0, $v1
    addu $a0, $s1, $zero
    jal ClearOTagR
     sb $a2, 0x0($s2)
    lui $s0, 0x1
    ori $s0, $s0, 0x748C
    addu $s0, $s1, $s0
    addu $a0, $s0, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    jal ModelViewSelect
     nop
    lui $a0, %hi(fieldScrollX)
    addiu $a0, $a0, %lo(fieldScrollX)
    lui $a1, %hi(fieldScrollY)
    addiu $a1, $a1, %lo(fieldScrollY)
    jal FieldButtonsRead
     nop
    lui $v1, %hi(movie_frame_head)
    lw $v1, %lo(movie_frame_head)($v1)
    nop
    lhu $v1, 0x8($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(buttons_held)
    sw $v0, %lo(buttons_held)($at)
    jal RunFieldEvents
     sh $v1, 0x88($s2)
    lhu $v0, 0x2A($s2)
    nop
    lui $at, %hi(player_model)
    sh $v0, %lo(player_model)($at)
    jal StartFieldScroll
     nop
    jal UpdateFieldScroll
     nop
    jal UpdateFieldShake
     addiu $a0, $s2, 0x8A
    jal UpdateFieldShake
     addiu $a0, $s2, 0x98
    jal PlaceFieldLayers
     addu $a0, $s1, $zero
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(field_models)
    addiu $v0, $v0, %lo(field_models)
    addu $a0, $a0, $v0
    jal NextFieldRead
     addiu $a1, $a1, 0x38
    lw $v0, 0x68($s2)
    ori $v1, $zero, 0x90F
    andi $v0, $v0, 0x90F
    bne $v0, $v1, .L800A2754
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0xA
    jal MovieStop
     sb $v0, 0x1($s2)
.L800A2744:
    jal NextFieldDrop
     nop
    j .L800A2D38
     nop
.L800A2754:
    lbu $v1, 0x1($s2)
    nop
    beq $v1, $v0, .L800A2D38
     nop
    ori $v0, $zero, 0xC
    beq $v1, $v0, .L800A2744
     ori $v0, $zero, 0xD
    bne $v1, $v0, .L800A2794
     ori $v0, $zero, 0x19
    jal NextFieldDrop
     nop
    ori $v0, $zero, 0xC
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A2D38
     nop
.L800A2794:
    beq $v1, $v0, .L800A281C
     ori $v0, $zero, 0x10
    lbu $a0, 0x1($s2)
    nop
    addiu $v0, $a0, -0xF
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A281C
     ori $v0, $zero, 0xD
    ori $v0, $zero, 0x11
    beq $v1, $v0, .L800A27DC
     addiu $v0, $a0, -0x15
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A281C
     ori $v0, $zero, 0xD
    addiu $v0, $a0, -0x17
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A27E4
     addiu $v0, $a0, -0x6
.L800A27DC:
    j .L800A281C
     ori $v0, $zero, 0xD
.L800A27E4:
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A281C
     ori $v0, $zero, 0x5
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L800A2818
     ori $v0, $zero, 0xE
    beq $v1, $v0, .L800A2818
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L800A2818
     addiu $v0, $a0, -0x12
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A282C
     nop
.L800A2818:
    ori $v0, $zero, 0x5
.L800A281C:
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A2744
     nop
.L800A282C:
    lui $v0, %hi(buttons_held)
    lw $v0, %lo(buttons_held)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800A2894
     nop
    lbu $v0, 0x34($s2)
    nop
    bne $v0, $zero, .L800A2894
     nop
    lui $v0, %hi(movieInUse)
    lhu $v0, %lo(movieInUse)($v0)
    nop
    bne $v0, $zero, .L800A2894
     nop
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    bne $v0, $zero, .L800A2894
     ori $v0, $zero, 0x5
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    ori $v0, $zero, 0x9
    sb $v0, 0x1($s2)
    j .L800A2744
     sh $zero, 0x2($s2)
.L800A2894:
    lbu $v1, 0x0($s4)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800A2744
     ori $v0, $zero, 0x1A
    beq $v1, $v0, .L800A2744
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A2940
     nop
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v1, $v0, 2
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    bgez $v0, .L800A28EC
     nop
    addiu $v0, $v0, 0xFFF
.L800A28EC:
    sra $v0, $v0, 12
    sh $v0, 0x3($s4)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    bgez $v0, .L800A2914
     nop
    addiu $v0, $v0, 0xFFF
.L800A2914:
    sra $v0, $v0, 12
    sh $v0, 0x5($s4)
    lui $at, %hi(D_80074F16)
    addiu $at, $at, %lo(D_80074F16)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A2744
     sh $v1, 0x21($s4)
.L800A2940:
    lui $a0, %hi(buttons_held)
    lw $a0, %lo(buttons_held)($a0)
    jal UpdateFieldModels
     nop
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lui $a1, %hi(watch_lines)
    addiu $a1, $a1, %lo(watch_lines)
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(field_models)
    addiu $v0, $v0, %lo(field_models)
    jal UpdateFieldLines
     addu $a0, $a0, $v0
    jal CheckTalkToModel
     nop
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    beq $v0, $zero, .L800A29AC
     ori $v0, $zero, 0x1
    lui $v1, %hi(movie_from_memory_too)
    lw $v1, %lo(movie_from_memory_too)($v1)
    nop
    bne $v1, $v0, .L800A29B4
     nop
.L800A29AC:
    jal BackgroundTilesList
     addu $a0, $s1, $zero
.L800A29B4:
    jal FieldModelsDraw
     addu $a0, $s1, $zero
    jal RainMove
     nop
    lui $a1, 0x1
    ori $a1, $a1, 0x749C
    lui $a3, 0x1
    ori $a3, $a3, 0x7490
    addu $a0, $s1, $zero
    addu $a1, $s1, $a1
    lui $a2, %hi(model_view)
    lw $a2, %lo(model_view)($a2)
    jal RainDraw
     addu $a3, $s1, $a3
    addu $a0, $s1, $zero
    lui $a2, %hi(field_lines)
    lw $a2, %lo(field_lines)($a2)
    lui $a1, %hi(model_view)
    lw $a1, %lo(model_view)($a1)
    jal ArrowsDraw
     addiu $a2, $a2, 0x38
    jal UpdateFieldFade
     nop
    jal VSync
     ori $a0, $zero, 0x1
    lui $at, %hi(drawing_wait_start)
    sw $v0, %lo(drawing_wait_start)($at)
.L800A2A20:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A2A20
     nop
    jal VSync
     ori $a0, $zero, 0x1
    lui $v1, %hi(moviePlaying)
    lhu $v1, %lo(moviePlaying)($v1)
    lui $at, %hi(drawing_wait_end)
    sw $v0, %lo(drawing_wait_end)($at)
    beq $v1, $zero, .L800A2A68
     ori $a0, $zero, 0x2
    lui $v1, %hi(movie_from_memory)
    lw $v1, %lo(movie_from_memory)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A2A68
     nop
    ori $a0, $zero, 0x3
.L800A2A68:
    jal VSync
     nop
    sll $v0, $s3, 16
    beq $v0, $zero, .L800A2A94
     addiu $v0, $s3, -0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A2A94
     nop
    jal SetDispMask
     ori $a0, $zero, 0x1
.L800A2A94:
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    bne $v0, $zero, .L800A2B04
     nop
    lui $v0, %hi(movieJustEnded)
    lh $v0, %lo(movieJustEnded)($v0)
    nop
    bne $v0, $zero, .L800A2AFC
     nop
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8007EB79)
    addiu $at, $at, %lo(D_8007EB79)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800A2B04
     nop
.L800A2AFC:
    lui $at, %hi(movieJustEnded)
    sh $zero, %lo(movieJustEnded)($at)
.L800A2B04:
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(display_settings)
    addiu $v0, $v0, %lo(display_settings)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $s0, %hi(draw_settings)
    addiu $s0, $s0, %lo(draw_settings)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    bne $v0, $zero, .L800A2BB0
     addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    addu $a3, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    j .L800A2C48
     addu $a0, $a0, $s0
.L800A2BB0:
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8007EB79)
    addiu $at, $at, %lo(D_8007EB79)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A2C18
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x28
    addu $a1, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x30
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    j .L800A2C3C
     addiu $a0, $sp, 0x38
.L800A2C18:
    addiu $a0, $sp, 0x10
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x20
.L800A2C3C:
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
.L800A2C48:
    jal ClearImage
     nop
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $a0, %hi(display_settings)
    addiu $a0, $a0, %lo(display_settings)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(shown_display)
    sw $v0, %lo(shown_display)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(scene_areas)
    addiu $v1, $v1, %lo(scene_areas)
    addu $v0, $v0, $v1
    lui $at, %hi(shown_scene_area)
    sw $v0, %lo(shown_scene_area)($at)
    jal NextFieldPreload
     nop
    lui $v0, %hi(field_map_hidden)
    lbu $v0, %lo(field_map_hidden)($v0)
    nop
    bne $v0, $zero, .L800A2D24
     lui $a0, 0x1
    jal DrawOTag
     addiu $a0, $s1, 0x4190
    jal DrawOTag
     addiu $a0, $s1, 0x3FFC
    jal DrawOTag
     addiu $a0, $s1, 0x418C
    lui $v0, %hi(field_fade_mode)
    lhu $v0, %lo(field_fade_mode)($v0)
    nop
    beq $v0, $zero, .L800A2D24
     lui $a0, 0x1
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lui $v0, %hi(fade_lists)
    addiu $v0, $v0, %lo(fade_lists)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    jal DrawOTag
     addu $a0, $a0, $v0
    lui $a0, 0x1
.L800A2D24:
    ori $a0, $a0, 0x748C
    jal DrawOTag
     addu $a0, $s1, $a0
    j .L800A25BC
     sll $v0, $s3, 16
.L800A2D38:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine field 800A2D5C FieldPicturesSend
# WHAT IT DOES: Puts the palettes and the two pictures of a field's background into video memory.
# HOW: Three blocks follow one another, each with a head: size, place, width and height. The palettes go to the fixed
#      place 0, 480. Pictures have 8 bits a point, so their width in the file counts twice. The second may be missing.
# Entry: a number that is not used, the unpacked file. Exit: the three heads in palette_block, first_picture_block and second_picture_block,
#        and the two pictures' texture pages.
.section .text.FieldPicturesSend, "ax", @progbits
.globl FieldPicturesSend
FieldPicturesSend:
    addiu $sp, $sp, -0x58
    sw $ra, 0x50($sp)
    lw $v1, 0x0($a1)
    nop
    lui $at, %hi(D_800E4D94)
    sw $v1, %lo(D_800E4D94)($at)
    lhu $v0, 0x4($a1)
    srl $v1, $v1, 2
    lui $at, %hi(D_800E4D98)
    sh $v0, %lo(D_800E4D98)($at)
    lhu $v0, 0x6($a1)
    sll $v1, $v1, 2
    lui $at, %hi(D_800E4D9A)
    sh $v0, %lo(D_800E4D9A)($at)
    lhu $v0, 0x8($a1)
    addiu $v1, $v1, -0xC
    lui $at, %hi(D_800E4D9C)
    sh $v0, %lo(D_800E4D9C)($at)
    lhu $v0, 0xA($a1)
    addiu $a1, $a1, 0xC
    lui $at, %hi(palette_block)
    sw $a1, %lo(palette_block)($at)
    addu $a1, $a1, $v1
    lui $at, %hi(D_800E4D9E)
    sh $v0, %lo(D_800E4D9E)($at)
    lw $v1, 0x0($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(D_800E4DA8)
    sw $v1, %lo(D_800E4DA8)($at)
    srl $v1, $v1, 2
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 2
    lui $at, %hi(D_800E4DAC)
    sh $v0, %lo(D_800E4DAC)($at)
    lhu $v0, 0x2($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(D_800E4DAE)
    sh $v0, %lo(D_800E4DAE)($at)
    lhu $v0, 0x0($a1)
    addiu $v1, $v1, -0xC
    sll $v0, $v0, 1
    lui $at, %hi(D_800E4DB0)
    sh $v0, %lo(D_800E4DB0)($at)
    lhu $v0, 0x2($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(first_picture_block)
    sw $a1, %lo(first_picture_block)($at)
    addu $a1, $a1, $v1
    lui $at, %hi(D_800E4DB2)
    sh $v0, %lo(D_800E4DB2)($at)
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(second_picture_size)
    sw $v0, %lo(second_picture_size)($at)
    lhu $v0, 0x0($a1)
    nop
    lui $at, %hi(D_800E4DDC)
    sh $v0, %lo(D_800E4DDC)($at)
    lhu $v0, 0x2($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(D_800E4DDE)
    sh $v0, %lo(D_800E4DDE)($at)
    lhu $v0, 0x0($a1)
    addu $a0, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(D_800E4DE0)
    sh $v0, %lo(D_800E4DE0)($at)
    lhu $v0, 0x2($a1)
    addiu $a1, $a1, 0x4
    lui $at, %hi(second_picture_block)
    sw $a1, %lo(second_picture_block)($at)
    lui $at, %hi(D_800E4DE2)
    sh $v0, %lo(D_800E4DE2)($at)
    ori $v0, $zero, 0x1E0
    sh $zero, 0x20($sp)
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0x10
    jal DrawSync
     sh $v0, 0x26($sp)
    lui $a1, %hi(palette_block)
    lw $a1, %lo(palette_block)($a1)
    jal LoadImage
     addiu $a0, $sp, 0x20
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $a0, %hi(first_picture_block)
    lw $a0, %lo(first_picture_block)($a0)
    lui $a3, %hi(D_800E4DAC)
    lh $a3, %lo(D_800E4DAC)($a3)
    lui $v0, %hi(D_800E4DAE)
    lh $v0, %lo(D_800E4DAE)($v0)
    lui $v1, %hi(D_800E4DB0)
    lhu $v1, %lo(D_800E4DB0)($v1)
    lui $t0, %hi(D_800E4DB2)
    lhu $t0, %lo(D_800E4DB2)($t0)
    addu $a2, $zero, $zero
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    jal LoadTPage
     sw $t0, 0x18($sp)
    lui $v1, %hi(second_picture_size)
    lw $v1, %lo(second_picture_size)($v1)
    lui $at, %hi(first_picture_page)
    sh $v0, %lo(first_picture_page)($at)
    beq $v1, $zero, .L800A2F60
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $a0, %hi(second_picture_block)
    lw $a0, %lo(second_picture_block)($a0)
    lui $a3, %hi(D_800E4DDC)
    lh $a3, %lo(D_800E4DDC)($a3)
    lui $v0, %hi(D_800E4DDE)
    lh $v0, %lo(D_800E4DDE)($v0)
    lui $v1, %hi(D_800E4DE0)
    lhu $v1, %lo(D_800E4DE0)($v1)
    lui $t0, %hi(D_800E4DE2)
    lhu $t0, %lo(D_800E4DE2)($t0)
    addu $a2, $zero, $zero
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    jal LoadTPage
     sw $t0, 0x18($sp)
    lui $at, %hi(second_picture_page)
    sh $v0, %lo(second_picture_page)($at)
.L800A2F60:
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x50($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine field 800A2F78 FieldButtonsRead
# WHAT IT DOES: Reads the buttons for one picture.
# HOW: Twice: as they are, and after the player's own settings. Each time it works out which ones were just pressed
#      and which were just let go.
# Entry: two places that are not used. Exit: the buttons that are down, after the player's settings, also in
#      buttons_held; the state's eight words.
.section .text.FieldButtonsRead, "ax", @progbits
.globl FieldButtonsRead
FieldButtonsRead:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PadReadBoth
     nop
    lui $v1, %hi(D_8009AC5C)
    lw $v1, %lo(D_8009AC5C)($v1)
    lui $at, %hi(buttons_held)
    sw $v0, %lo(buttons_held)($at)
    lui $at, %hi(D_8009AC5C)
    sw $v0, %lo(D_8009AC5C)($at)
    lui $at, %hi(D_8009AC60)
    sw $v1, %lo(D_8009AC60)($at)
    xor $v1, $v0, $v1
    and $a0, $v1, $v0
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    lui $at, %hi(D_8009AC64)
    sw $a0, %lo(D_8009AC64)($at)
    lui $at, %hi(D_8009AC68)
    sw $v1, %lo(D_8009AC68)($at)
    jal PadReadInOwnOrder
     nop
    lui $v1, %hi(D_8009AC6C)
    lw $v1, %lo(D_8009AC6C)($v1)
    lui $at, %hi(buttons_held)
    sw $v0, %lo(buttons_held)($at)
    lui $at, %hi(D_8009AC6C)
    sw $v0, %lo(D_8009AC6C)($at)
    lui $at, %hi(D_8009AC70)
    sw $v1, %lo(D_8009AC70)($at)
    xor $v1, $v0, $v1
    and $a0, $v1, $v0
    lui $at, %hi(D_8009AC74)
    sw $a0, %lo(D_8009AC74)($at)
    nor $a0, $zero, $v0
    and $v1, $v1, $a0
    lui $at, %hi(D_8009AC78)
    sw $v1, %lo(D_8009AC78)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
