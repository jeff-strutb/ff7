# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A00BC UpdateSubmarine
# WHAT IT DOES: Plays one stage of the submarine game, from its loading to its end.
# HOW: First the files are read and everything is set up. Then each turn of the loop is one picture: the lists made
#      in the turn before are sent, the pause and the question whether to quit are seen to, the player, the ground,
#      the enemies and the torpedoes are moved and drawn, the clock runs, and the outcome is worked out: 1 won, 2
#      sunk, 3 out of time, 5 quit. After the outcome is known the loop goes on for a while: the view turns, the
#      result is shown and the picture fades. Last the sound is brought back to its usual state.
# Entry: the stage, 0 to 5; 0 is the one of the story. Exit: 1 when the stage was won.
.section .text.UpdateSubmarine, "ax", @progbits
.globl UpdateSubmarine
UpdateSubmarine:
    addiu $sp, $sp, -0x40
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    jal SetDispMask
     sw $s1, 0x1C($sp)
    andi $v0, $s0, 0xFF
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800A0110
     ori $v0, $zero, 0x5
    lui $at, %hi(sub_stage_number)
    sb $v0, %lo(sub_stage_number)($at)
    j .L800A0118
     nop
.L800A0110:
    lui $at, %hi(sub_stage_number)
    sb $s0, %lo(sub_stage_number)($at)
.L800A0118:
    lui $at, %hi(sub_stage_won)
    sh $zero, %lo(sub_stage_won)($at)
    lui $at, %hi(sub_state_flags)
    sw $zero, %lo(sub_state_flags)($at)
    jal SubPanelPicturesLoad
     nop
    lui $s0, %hi(sub_stage_number)
    addiu $s0, $s0, %lo(sub_stage_number)
    lbu $a0, 0x0($s0)
    jal StartSubNoises
     nop
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A01B8
     ori $v0, $zero, 0x10
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xC2
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x3FC
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7E
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x10
    sh $v0, 0x0($s0)
    lui $v0, %hi(sub_first_sound_data)
    addiu $v0, $v0, %lo(sub_first_sound_data)
    j .L800A01C8
     nop
.L800A01A8:
    lui $at, %hi(sub_outcome)
    sw $s1, %lo(sub_outcome)($at)
    j .L800A0F68
     nop
.L800A01B8:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $v0, %hi(sub_second_sound_data)
    addiu $v0, $v0, %lo(sub_second_sound_data)
.L800A01C8:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    jal SubDisplayInit
     nop
    lui $s2, %hi(sub_stage_number)
    addiu $s2, $s2, %lo(sub_stage_number)
    lbu $a0, 0x0($s2)
    jal SubStageLoad
     nop
    lui $a0, %hi(D_800B1E88)
    addiu $a0, $a0, %lo(D_800B1E88)
    jal PlacePlayerSub
     nop
    jal SubPanelInit
     nop
    lui $s0, %hi(sub_draw_buffer)
    addiu $s0, $s0, %lo(sub_draw_buffer)
    jal LoadSeaHeights
     sh $zero, 0x0($s0)
    lui $v0, %hi(D_800B1E68)
    lw $v0, %lo(D_800B1E68)($v0)
    nop
    slti $v0, $v0, 0x1F5
    bne $v0, $zero, .L800A023C
     ori $v0, $zero, 0x1F4
    lui $at, %hi(D_800B1E68)
    sw $v0, %lo(D_800B1E68)($at)
.L800A023C:
    lui $a0, %hi(D_800B1E68)
    lh $a0, %lo(D_800B1E68)($a0)
    jal ScatterSubMines
     nop
    jal ResetTorpedoes
     nop
    lui $a0, %hi(D_800B1E68)
    lw $a0, %lo(D_800B1E68)($a0)
    jal SeaMinesList
     nop
    lh $v0, 0x0($s0)
    lui $v1, %hi(sub_display_envs)
    addiu $v1, $v1, %lo(sub_display_envs)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDispEnv
     addu $a0, $a0, $v1
    lh $v0, 0x0($s0)
    lui $v1, %hi(sub_draw_envs)
    addiu $v1, $v1, %lo(sub_draw_envs)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $v1
    ori $a1, $zero, 0x600
    lh $v0, 0x0($s0)
    lui $s1, %hi(sub_order_tables)
    addiu $s1, $s1, %lo(sub_order_tables)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 11
    jal ClearOTagR
     addu $a0, $a0, $s1
    jal MovePlayerSub
     nop
    jal PlayerSubTouch
     nop
    jal UpdateSubCamera
     nop
    jal AimEnemySubs
     nop
    jal UpdateEnemySubs
     nop
    lui $a0, 0xFF
    lh $v1, 0x0($s0)
    ori $a0, $a0, 0xFFFF
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(enemy_frame_packets)
    addiu $at, $at, %lo(enemy_frame_packets)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    jal UpdateSubHud
     nop
    lui $at, %hi(enemies_may_shoot)
    sw $zero, %lo(enemies_may_shoot)($at)
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(sub_stage)
    lw $v1, %lo(sub_stage)($v1)
    lbu $a0, 0x0($s2)
    lui $a2, %hi(sub_clock)
    addiu $a2, $a2, %lo(sub_clock)
    sw $v0, 0x0($a2)
    lui $at, %hi(D_800AD390)
    sw $v0, %lo(D_800AD390)($at)
    lui $at, %hi(D_800AD3AC)
    sw $v1, %lo(D_800AD3AC)($at)
    beq $a0, $zero, .L800A036C
     ori $a1, $zero, 0x384
    ori $a1, $zero, 0x4B0
.L800A036C:
    lui $at, %hi(D_800AD3B0)
    sw $a1, %lo(D_800AD3B0)($at)
    addu $s5, $s0, $zero
    addu $s7, $s1, $zero
    ori $s6, $zero, 0x1
    lui $s3, %hi(sound_command)
    addiu $s3, $s3, %lo(sound_command)
    lui $s2, %hi(sub_state_flags)
    addiu $s2, $s2, %lo(sub_state_flags)
    addu $s4, $a2, $zero
.L800A0394:
    lh $v0, 0x0($s5)
    lui $a0, %hi(sub_order_last)
    lh $a0, %lo(sub_order_last)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 11
    sll $a0, $a0, 2
    addu $a0, $a0, $s7
    jal DrawOTag
     addu $a0, $v1, $a0
    lh $v0, 0x0($s5)
    lui $v1, %hi(enemy_frame_packets)
    addiu $v1, $v1, %lo(enemy_frame_packets)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 6
    jal DrawOTag
     addu $a0, $a0, $v1
    lui $a0, %hi(warning_order_table)
    addiu $a0, $a0, %lo(warning_order_table)
    jal DrawOTag
     nop
    lui $a0, %hi(panel_order_table)
    addiu $a0, $a0, %lo(panel_order_table)
    jal DrawOTag
     nop
    lhu $v0, 0x0($s5)
    ori $a1, $zero, 0x600
    xori $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 11
    addu $a0, $a0, $s7
    jal ClearOTagR
     sh $v0, 0x0($s5)
    jal SubPadsRead
     nop
    lui $v1, %hi(sub_state_flags)
    lw $v1, %lo(sub_state_flags)($v1)
    nop
    andi $v0, $v1, 0x2
    beq $v0, $zero, .L800A046C
     andi $v0, $v1, 0x1
    lui $at, %hi(sub_buttons_before)
    sh $zero, %lo(sub_buttons_before)($at)
    lui $at, %hi(sub_buttons_repeated)
    sh $zero, %lo(sub_buttons_repeated)($at)
    lui $at, %hi(sub_buttons)
    sh $zero, %lo(sub_buttons)($at)
    lui $at, %hi(sub_buttons_pressed)
    sh $zero, %lo(sub_buttons_pressed)($at)
    j .L800A0554
     nop
.L800A046C:
    bne $v0, $zero, .L800A0484
     addu $a0, $zero, $zero
    lui $v0, %hi(sonar_ring_active)
    lw $v0, %lo(sonar_ring_active)($v0)
    nop
    sltiu $a0, $v0, 0x1
.L800A0484:
    lui $v0, %hi(D_800B1E6C)
    lw $v0, %lo(D_800B1E6C)($v0)
    nop
    bne $v0, $zero, .L800A04B4
     nop
    lui $v0, %hi(sub_buttons)
    lhu $v0, %lo(sub_buttons)($v0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800A04B4
     nop
    addu $a0, $zero, $zero
.L800A04B4:
    beq $a0, $zero, .L800A04E8
     ori $v0, $zero, 0x28
    sh $v0, 0x0($s3)
    ori $v0, $zero, 0x40
    sw $v0, 0x4($s3)
    ori $v0, $zero, 0x195
    lui $at, %hi(sonar_ring_active)
    sw $s6, %lo(sonar_ring_active)($at)
    jal RunSoundCommand
     sw $v0, 0x8($s3)
    ori $v0, $zero, 0x10
    lui $at, %hi(panel_sonar_step)
    sw $v0, %lo(panel_sonar_step)($at)
.L800A04E8:
    lui $v0, %hi(sub_buttons_pressed)
    lhu $v0, %lo(sub_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A0554
     ori $s1, $zero, 0x99
    ori $s0, $zero, 0x4
    lw $v0, 0x0($s2)
    nop
    xori $v0, $v0, 0x1
    andi $a1, $v0, 0x1
    bne $a1, $zero, .L800A0524
     sw $v0, 0x0($s2)
    ori $s1, $zero, 0x98
    addu $s0, $zero, $zero
.L800A0524:
    jal SubPanelPartShow
     ori $a0, $zero, 0xF
    jal SubMessageShow
     addu $a0, $s0, $zero
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    lw $v0, 0x0($s2)
    addiu $v1, $zero, -0xD
    and $v0, $v0, $v1
    sw $v0, 0x0($s2)
.L800A0554:
    lui $v0, %hi(sub_stage_number)
    lbu $v0, %lo(sub_stage_number)($v0)
    nop
    beq $v0, $zero, .L800A05DC
     nop
    lw $v1, 0x0($s2)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800A05DC
     nop
    lui $v0, %hi(sub_buttons_pressed)
    lhu $v0, %lo(sub_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800A05DC
     addu $s1, $zero, $zero
    addu $a0, $zero, $zero
    xori $v0, $v1, 0x4
    addiu $v1, $zero, -0x9
    and $v0, $v0, $v1
    jal SubQuitAnswerShow
     sw $v0, 0x0($s2)
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800A05C8
     ori $s0, $zero, 0x5
    ori $s1, $zero, 0x1
    ori $s0, $zero, 0x4
.L800A05C8:
    ori $a0, $zero, 0xF
    jal SubPanelPartShow
     addu $a1, $s1, $zero
    jal SubMessageShow
     addu $a0, $s0, $zero
.L800A05DC:
    lw $v0, 0x0($s2)
    nop
    andi $s1, $v0, 0x5
    ori $v0, $zero, 0x5
    bne $s1, $v0, .L800A06A8
     nop
    lui $s0, %hi(sub_buttons_pressed)
    addiu $s0, $s0, %lo(sub_buttons_pressed)
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0xA020
    beq $v0, $zero, .L800A06A8
     ori $v0, $zero, 0x30
    sh $v0, 0x0($s3)
    jal RunSoundCommand
     sw $s6, 0x4($s3)
    lhu $v1, 0x0($s0)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A0644
     andi $v0, $v1, 0x2000
    lw $v0, 0x0($s2)
    nop
    ori $v0, $v0, 0x8
    j .L800A0698
     sw $v0, 0x0($s2)
.L800A0644:
    beq $v0, $zero, .L800A0660
     andi $v0, $v1, 0x20
    lw $v0, 0x0($s2)
    addiu $v1, $zero, -0x9
    and $v0, $v0, $v1
    j .L800A0698
     sw $v0, 0x0($s2)
.L800A0660:
    beq $v0, $zero, .L800A0698
     nop
    lw $v1, 0x0($s2)
    nop
    andi $v0, $v1, 0x8
    bne $v0, $zero, .L800A01A8
     addiu $v0, $zero, -0xD
    and $v0, $v1, $v0
    sw $v0, 0x0($s2)
    ori $a0, $zero, 0xF
    jal SubPanelPartShow
     ori $a1, $zero, 0x1
    jal SubMessageShow
     ori $a0, $zero, 0x4
.L800A0698:
    lui $a0, %hi(sub_state_flags)
    lw $a0, %lo(sub_state_flags)($a0)
    jal SubQuitAnswerShow
     andi $a0, $a0, 0x8
.L800A06A8:
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A06C4
     nop
    jal SteerPlayerSub
     nop
.L800A06C4:
    jal UpdateSubCamera
     nop
    lui $t1, %hi(sub_view_length)
    lw $t1, %lo(sub_view_length)($t1)
    nop
    .word 0x48C9D000         # ctc2 $t1, $26
    jal DrawPlayerDepthLine
     nop
    lui $v1, %hi(player_model_packets)
    addiu $v1, $v1, %lo(player_model_packets)
    lui $a1, %hi(D_800AE980)
    lw $a1, %lo(D_800AE980)($a1)
    lh $v0, 0x0($s5)
    lui $a2, %hi(D_800AE8E6)
    lhu $a2, %lo(D_800AE8E6)($a2)
    lui $a3, %hi(D_800AE8E8)
    lhu $a3, %lo(D_800AE8E8)($a3)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 5
    addu $a0, $a0, $v1
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    lui $v1, %hi(D_800AE8D4)
    lw $v1, %lo(D_800AE8D4)($v1)
    lui $at, %hi(D_800AEA9A)
    sh $a2, %lo(D_800AEA9A)($at)
    lui $at, %hi(D_800AEA9C)
    sh $a3, %lo(D_800AEA9C)($at)
    sra $v0, $v0, 12
    lui $at, %hi(sub_model_place)
    sh $v0, %lo(sub_model_place)($at)
    lui $v0, %hi(D_800AE8D8)
    lw $v0, %lo(D_800AE8D8)($v0)
    sra $v1, $v1, 12
    lui $at, %hi(D_800AEA92)
    sh $v1, %lo(D_800AEA92)($at)
    lui $v1, %hi(D_800AE8E4)
    lhu $v1, %lo(D_800AE8E4)($v1)
    sra $v0, $v0, 12
    lui $at, %hi(D_800AEA94)
    sh $v0, %lo(D_800AEA94)($at)
    lui $at, %hi(sub_model_turn)
    sh $v1, %lo(sub_model_turn)($at)
    jal SubModelDraw
     nop
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L800A07B0
     nop
    jal MovePlayerSub
     nop
    jal PlayerSubTouch
     nop
.L800A07B0:
    lui $s0, %hi(sub_camera_matrix)
    addiu $s0, $s0, %lo(sub_camera_matrix)
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A0814
     nop
    jal UpdateSeaCells
     nop
.L800A0814:
    jal SeaGroundDraw
     nop
    jal SeaMinesDraw
     nop
    jal AimEnemySubs
     nop
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L800A0888
     nop
    jal UpdateEnemySubs
     nop
.L800A0888:
    jal LockEnemySub
     nop
    jal DrawEnemyDepthLines
     nop
    jal DrawEnemySubs
     nop
    lui $a0, 0xFF
    lh $v1, 0x0($s5)
    ori $a0, $a0, 0xFFFF
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(enemy_frame_packets)
    addiu $at, $at, %lo(enemy_frame_packets)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800A08E4
     nop
    jal DrawEnemyFrames
     nop
.L800A08E4:
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L800A0900
     nop
    jal UpdateTorpedoes
     nop
.L800A0900:
    jal DrawTorpedoes
     nop
    jal SeaBedDraw
     nop
    jal SubOrderTableTrim
     nop
    lw $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A0934
     nop
    jal ShakeSubPicture
     nop
.L800A0934:
    lui $a2, %hi(sub_shake_x)
    lhu $a2, %lo(sub_shake_x)($a2)
    lui $v0, %hi(sub_shake_y)
    lhu $v0, %lo(sub_shake_y)($v0)
    lui $at, %hi(sub_shake_now)
    sh $a2, %lo(sub_shake_now)($at)
    lui $at, %hi(sub_shake_now_y)
    sh $v0, %lo(sub_shake_now_y)($at)
    lh $v1, 0x0($s5)
    lui $a1, %hi(sub_draw_envs)
    addiu $a1, $a1, %lo(sub_draw_envs)
    sll $a0, $v1, 1
    addu $v0, $a0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(sub_screen_centre_x)
    addiu $at, $at, %lo(sub_screen_centre_x)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v1, 0x8($v0)
    lui $at, %hi(sub_screen_centre_y)
    addiu $at, $at, %lo(sub_screen_centre_y)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $a0, %hi(sub_shake_now_y)
    lhu $a0, %lo(sub_shake_now_y)($a0)
    nop
    addu $v1, $v1, $a0
    sh $v1, 0xA($v0)
    lw $v1, 0x0($s2)
    nop
    andi $v0, $v1, 0x1
    bne $v0, $zero, .L800A09E8
     andi $v0, $v1, 0x2
    bne $v0, $zero, .L800A09E0
     nop
    jal PlayTorpedoNoise
     nop
    jal PlayEnemySubNoise
     nop
.L800A09E0:
    jal UpdateSubHud
     nop
.L800A09E8:
    lui $a0, %hi(warning_order_table)
    addiu $a0, $a0, %lo(warning_order_table)
    jal ClearOTag
     ori $a1, $zero, 0x8
    lui $v0, %hi(sub_state_flags)
    lw $v0, %lo(sub_state_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800A0A18
     nop
    jal SubWarningsShow
     nop
.L800A0A18:
    lui $v0, %hi(sub_stage_number)
    lbu $v0, %lo(sub_stage_number)($v0)
    nop
    bne $v0, $zero, .L800A0A80
     ori $v0, $zero, 0x10
    lui $s0, %hi(D_800AD39C)
    addiu $s0, $s0, %lo(D_800AD39C)
    lw $v1, 0x0($s0)
    nop
    bne $v1, $v0, .L800A0A64
     ori $v0, $zero, 0x11
    ori $v0, $zero, 0xC1
    sh $v0, 0x0($s3)
    ori $v0, $zero, 0x1E
    sw $v0, 0x4($s3)
    jal RunSoundCommand
     sw $s6, 0x8($s3)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x11
.L800A0A64:
    bne $v1, $v0, .L800A0A80
     ori $v0, $zero, 0x10
    sh $v0, 0x0($s3)
    lui $v0, %hi(sub_second_sound_data)
    addiu $v0, $v0, %lo(sub_second_sound_data)
    jal RunSoundCommand
     sw $v0, 0x4($s3)
.L800A0A80:
    lui $v0, %hi(sub_state_flags)
    lw $v0, %lo(sub_state_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800A0ACC
     nop
    lui $v0, %hi(D_800AD39C)
    lw $v0, %lo(D_800AD39C)($v0)
    nop
    slti $v0, $v0, 0x12
    bne $v0, $zero, .L800A0ACC
     ori $v0, $zero, 0xC1
    lui $v1, %hi(sub_warning_volume)
    lw $v1, %lo(sub_warning_volume)($v1)
    sh $v0, 0x0($s3)
    ori $v0, $zero, 0x8
    sw $v0, 0x4($s3)
    jal RunSoundCommand
     sw $v1, 0x8($s3)
.L800A0ACC:
    lui $v1, %hi(D_800AD39C)
    lw $v1, %lo(D_800AD39C)($v1)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L800A0AE8
     nop
    lui $at, %hi(enemies_may_shoot)
    sw $s6, %lo(enemies_may_shoot)($at)
.L800A0AE8:
    lui $v1, %hi(D_800AD3A4)
    lw $v1, %lo(D_800AD3A4)($v1)
    nop
    sltiu $v0, $v1, 0xF0
    beq $v0, $zero, .L800A0B24
     addu $v0, $v1, $zero
    bgez $v0, .L800A0B10
     sra $a0, $v0, 4
    addiu $v0, $v0, 0xF
    sra $a0, $v0, 4
.L800A0B10:
    sltiu $v0, $a0, 0xE
    beq $v0, $zero, .L800A0B24
     nop
    jal SubPanelPartShow
     ori $a1, $zero, 0x1
.L800A0B24:
    jal DrawSync
     ori $a0, $zero, 0x1
    beq $v0, $zero, .L800A0B3C
     nop
    jal DrawSync
     addu $a0, $zero, $zero
.L800A0B3C:
    jal VSync
     ori $a0, $zero, 0x2
    lh $v0, 0x0($s5)
    lui $v1, %hi(sub_display_envs)
    addiu $v1, $v1, %lo(sub_display_envs)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDispEnv
     addu $a0, $a0, $v1
    lh $v0, 0x0($s5)
    lui $v1, %hi(sub_draw_envs)
    addiu $v1, $v1, %lo(sub_draw_envs)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDrawEnv
     addu $a0, $a0, $v1
    jal SetDispMask
     ori $a0, $zero, 0x1
    jal VSync
     addiu $a0, $zero, -0x1
    addu $a1, $v0, $zero
    lw $v0, 0x4($s4)
    lui $v1, %hi(sub_state_flags)
    lw $v1, %lo(sub_state_flags)($v1)
    addu $t0, $a1, $zero
    sw $a1, 0x8($s4)
    subu $a1, $a1, $v0
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800A0BC8
     nop
    addu $a1, $zero, $zero
.L800A0BC8:
    lw $v0, 0x18($s4)
    andi $a3, $v1, 0x2
    sw $a1, 0xC($s4)
    addu $a0, $v0, $a1
    bne $a3, $zero, .L800A0BF0
     sw $a0, 0x18($s4)
    lw $v0, 0x20($s4)
    nop
    subu $v0, $v0, $a0
    sw $v0, 0x1C($s4)
.L800A0BF0:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $a0, $v0
    mfhi $v1
    lui $v0, 0x91A2
    ori $v0, $v0, 0xB3C5
    mult $a0, $v0
    sw $t0, 0x4($s4)
    addu $v0, $v1, $a0
    sra $v0, $v0, 5
    sra $v1, $a0, 31
    subu $v0, $v0, $v1
    sw $v0, 0x10($s4)
    mfhi $a2
    addu $v0, $a2, $a0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    bne $a3, $zero, .L800A0E1C
     sw $v0, 0x14($s4)
    lui $v0, %hi(sub_stage_number)
    lbu $v0, %lo(sub_stage_number)($v0)
    nop
    bne $v0, $zero, .L800A0CBC
     addu $s0, $zero, $zero
    lui $v0, %hi(D_800AE8E0)
    lw $v0, %lo(D_800AE8E0)($v0)
    lw $v1, 0x20($s4)
    slti $v0, $v0, 0x1
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800A0C70
     sll $s0, $v0, 1
    ori $s0, $zero, 0x3
.L800A0C70:
    lui $v0, %hi(D_800B0920)
    lw $v0, %lo(D_800B0920)($v0)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L800A0C8C
     nop
    ori $s0, $zero, 0x1
.L800A0C8C:
    lui $a0, %hi(enemy_subs_sunk)
    lw $a0, %lo(enemy_subs_sunk)($a0)
    lui $v0, %hi(enemy_subs_sinking)
    lw $v0, %lo(enemy_subs_sinking)($v0)
    lui $v1, %hi(enemy_sub_total)
    lw $v1, %lo(enemy_sub_total)($v1)
    addu $v0, $a0, $v0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A0D0C
     slt $v0, $a0, $v1
    j .L800A0D0C
     ori $s0, $zero, 0x1
.L800A0CBC:
    lui $v0, %hi(D_800AE8E0)
    lw $v0, %lo(D_800AE8E0)($v0)
    nop
    bgtz $v0, .L800A0CD4
     nop
    ori $s0, $zero, 0x2
.L800A0CD4:
    lw $v0, 0x20($s4)
    nop
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A0CEC
     nop
    ori $s0, $zero, 0x3
.L800A0CEC:
    lui $v0, %hi(enemy_subs_sunk)
    lw $v0, %lo(enemy_subs_sunk)($v0)
    lui $v1, %hi(enemy_subs_sinking)
    lw $v1, %lo(enemy_subs_sinking)($v1)
    lui $a0, %hi(enemy_sub_total)
    lw $a0, %lo(enemy_sub_total)($a0)
    addu $v0, $v0, $v1
    slt $v0, $v0, $a0
.L800A0D0C:
    bne $v0, $zero, .L800A0D18
     nop
    ori $s0, $zero, 0x1
.L800A0D18:
    lui $at, %hi(sub_outcome)
    sw $s0, %lo(sub_outcome)($at)
    bne $s0, $s6, .L800A0D44
     ori $v0, $zero, 0x2
    lui $v0, %hi(D_800AD3A8)
    lw $v0, %lo(D_800AD3A8)($v0)
    nop
    lui $at, %hi(sub_time_bonus)
    sw $v0, %lo(sub_time_bonus)($at)
    j .L800A0D4C
     ori $v0, $zero, 0x2
.L800A0D44:
    lui $at, %hi(sub_time_bonus)
    sw $zero, %lo(sub_time_bonus)($at)
.L800A0D4C:
    beq $s0, $v0, .L800A0D80
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L800A0D6C
     nop
    beq $s0, $s6, .L800A0DC0
     nop
    j .L800A0394
     nop
.L800A0D6C:
    ori $v0, $zero, 0x3
    beq $s0, $v0, .L800A0DAC
     nop
    j .L800A0394
     nop
.L800A0D80:
    addiu $v0, $zero, -0x10
    lui $at, %hi(sub_shake_change)
    sw $v0, %lo(sub_shake_change)($at)
    lui $v0, %hi(sub_shake_step)
    lw $v0, %lo(sub_shake_step)($v0)
    lui $v1, %hi(sub_shake)
    lw $v1, %lo(sub_shake)($v1)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(sub_shake)
    sw $v1, %lo(sub_shake)($at)
.L800A0DAC:
    lui $at, %hi(D_800ADF44)
    sb $zero, %lo(D_800ADF44)($at)
    ori $a0, $zero, 0x13
    jal SubPanelPartShow
     ori $a1, $zero, 0x1
.L800A0DC0:
    jal SubMessageShow
     addu $a0, $s0, $zero
    jal StartSubEndView
     ori $s0, $zero, 0x12C
    ori $v0, $zero, 0xB9
    lui $at, %hi(enemies_may_shoot)
    sw $zero, %lo(enemies_may_shoot)($at)
    lui $at, %hi(sub_sea_see_through)
    sw $s6, %lo(sub_sea_see_through)($at)
    sh $v0, 0x0($s3)
    sw $s0, 0x4($s3)
    jal RunSoundCommand
     sw $zero, 0x8($s3)
    ori $v0, $zero, 0xC1
    sh $v0, 0x0($s3)
    sw $s0, 0x4($s3)
    jal RunSoundCommand
     sw $zero, 0x8($s3)
    lw $v0, 0x0($s2)
    nop
    ori $v0, $v0, 0x2
    j .L800A0394
     sw $v0, 0x0($s2)
.L800A0E1C:
    lw $v0, 0x24($s4)
    lui $v1, %hi(sub_stage_number)
    lbu $v1, %lo(sub_stage_number)($v1)
    subu $a0, $v0, $a1
    bne $v1, $zero, .L800A0E60
     sw $a0, 0x24($s4)
    lui $v1, %hi(sub_outcome)
    lw $v1, %lo(sub_outcome)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A0EA0
     slti $v0, $a0, 0x1C3
    beq $v0, $zero, .L800A0EA0
     nop
    jal SubMessageShow
     ori $a0, $zero, 0x2
    j .L800A0EA0
     nop
.L800A0E60:
    slti $v0, $a0, 0x259
    beq $v0, $zero, .L800A0E7C
     nop
    jal SetSubTargetDigits
     nop
    jal SubMessageShow
     ori $a0, $zero, 0x7
.L800A0E7C:
    lw $v0, 0x24($s4)
    nop
    slti $v0, $v0, 0x1C3
    beq $v0, $zero, .L800A0EA0
     nop
    jal SetSubScoreDigits
     nop
    jal SubSecondMessageShow
     ori $a0, $zero, 0x6
.L800A0EA0:
    lui $v0, %hi(sub_stage_number)
    lbu $v0, %lo(sub_stage_number)($v0)
    nop
    beq $v0, $zero, .L800A0EE4
     lui $a0, 0x8888
    ori $a0, $a0, 0x8889
    lui $v1, %hi(D_800AD3B0)
    lw $v1, %lo(D_800AD3B0)($v1)
    ori $v0, $zero, 0x4B0
    subu $v1, $v0, $v1
    mult $v1, $a0
    mfhi $t1
    addu $v0, $t1, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    j .L800A0F20
     subu $v1, $v0, $v1
.L800A0EE4:
    lui $a0, 0x91A2
    ori $a0, $a0, 0xB3C5
    lui $v1, %hi(D_800AD3B0)
    lw $v1, %lo(D_800AD3B0)($v1)
    ori $v0, $zero, 0x384
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mult $v0, $a0
    mfhi $t1
    addu $v1, $t1, $v0
    sra $v1, $v1, 9
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
.L800A0F20:
    addiu $v0, $zero, -0xA0
    lui $at, %hi(D_800ADF44)
    sb $v1, %lo(D_800ADF44)($at)
    lui $v1, %hi(sub_shake_now)
    lhu $v1, %lo(sub_shake_now)($v1)
    lui $a0, %hi(D_800AD3B0)
    lw $a0, %lo(D_800AD3B0)($a0)
    subu $v0, $v0, $v1
    lui $v1, %hi(sub_shake_now_y)
    lhu $v1, %lo(sub_shake_now_y)($v1)
    lui $at, %hi(D_800ADF48)
    sh $v0, %lo(D_800ADF48)($at)
    addiu $v0, $zero, -0x96
    subu $v0, $v0, $v1
    lui $at, %hi(D_800ADF4A)
    sh $v0, %lo(D_800ADF4A)($at)
    bgtz $a0, .L800A0394
     nop
.L800A0F68:
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $s2, %hi(sub_outcome)
    addiu $s2, $s2, %lo(sub_outcome)
    lw $v1, 0x0($s2)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A0FDC
     nop
    jal VSync
     ori $a0, $zero, 0x1E
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xB8
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC0
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x98
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    jal VSync
     ori $a0, $zero, 0x1E
.L800A0FDC:
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xF1
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0xF0
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0xB8
    ori $s1, $zero, 0x7F
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xBA
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xC0
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    jal VSync
     ori $a0, $zero, 0xF
    lui $v0, %hi(sub_stage_number)
    lbu $v0, %lo(sub_stage_number)($v0)
    nop
    bne $v0, $zero, .L800A1080
     ori $v0, $zero, 0x1
    lw $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L800A1090
     ori $v0, $zero, 0x1
    j .L800A10A0
     nop
.L800A1080:
    lw $v1, 0x0($s2)
    nop
    bne $v1, $v0, .L800A10A0
     ori $v0, $zero, 0x1
.L800A1090:
    lui $at, %hi(sub_stage_won)
    sh $v0, %lo(sub_stage_won)($at)
    j .L800A10A8
     nop
.L800A10A0:
    lui $at, %hi(sub_stage_won)
    sh $zero, %lo(sub_stage_won)($at)
.L800A10A8:
    lui $v0, %hi(sub_stage_won)
    lhu $v0, %lo(sub_stage_won)($v0)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine submar 800A10E0 StartSubEndView
# WHAT IT DOES: Starts the turn of the view that ends a stage.
# HOW: The view goes once around the submarine while its pitch goes to an eighth of a turn, draws back and narrows.
#      For each value the start, the end and the way between them are kept.
# Entry: the player's view. Exit: sub_view_change, seen to in the player's half of the program.
.section .text.StartSubEndView, "ax", @progbits
.globl StartSubEndView
StartSubEndView:
    ori $a1, $zero, 0x2800
    lui $a0, %hi(D_800AE914)
    lh $a0, %lo(D_800AE914)($a0)
    addiu $v1, $zero, -0x200
    lui $at, %hi(D_801BA314)
    sh $v1, %lo(D_801BA314)($at)
    subu $v1, $v1, $a0
    lui $at, %hi(sub_view_change)
    sh $a0, %lo(sub_view_change)($at)
    lui $a0, %hi(D_800AE916)
    lh $a0, %lo(D_800AE916)($a0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801BA31E)
    sh $v0, %lo(D_801BA31E)($at)
    lui $at, %hi(D_801BA30E)
    sh $a0, %lo(D_801BA30E)($at)
    lui $at, %hi(D_801BA316)
    sh $a0, %lo(D_801BA316)($at)
    lui $a0, %hi(D_800AE918)
    lh $a0, %lo(D_800AE918)($a0)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_801BA340)
    sw $v0, %lo(D_801BA340)($at)
    lui $at, %hi(D_801BA310)
    sh $a0, %lo(D_801BA310)($at)
    lui $at, %hi(D_801BA318)
    sh $a0, %lo(D_801BA318)($at)
    lui $a0, %hi(D_800AE944)
    lw $a0, %lo(D_800AE944)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801BA320)
    sh $zero, %lo(D_801BA320)($at)
    lui $at, %hi(D_801BA328)
    sw $a1, %lo(D_801BA328)($at)
    lui $at, %hi(D_801BA33C)
    sw $zero, %lo(D_801BA33C)($at)
    lui $at, %hi(D_801BA344)
    sw $v0, %lo(D_801BA344)($at)
    lui $at, %hi(D_801BA31C)
    sh $v1, %lo(D_801BA31C)($at)
    subu $v0, $a1, $a0
    lui $at, %hi(D_801BA324)
    sw $a0, %lo(D_801BA324)($at)
    lui $a0, %hi(sub_view_length)
    lw $a0, %lo(sub_view_length)($a0)
    ori $a1, $zero, 0x200
    lui $at, %hi(D_801BA32C)
    sw $v0, %lo(D_801BA32C)($at)
    lui $at, %hi(D_801BA334)
    sw $a1, %lo(D_801BA334)($at)
    subu $v0, $a1, $a0
    lui $at, %hi(D_801BA330)
    sw $a0, %lo(D_801BA330)($at)
    lui $at, %hi(D_801BA338)
    sw $v0, %lo(D_801BA338)($at)
    jr $ra
     nop

# @routine submar 800A11C4 SubOrderTableTrim
# WHAT IT DOES: Takes the empty ends off the order table, so that drawing starts at its first full entry.
# HOW: An empty entry points to the one before it. From the far end the first entry that does not is looked for.
#      From the near end the same, and the entry before the one found is tied to the table's end.
# Entry: the order table of the picture. Exit: sub_order_last, where drawing starts, and sub_order_first.
.section .text.SubOrderTableTrim, "ax", @progbits
.globl SubOrderTableTrim
SubOrderTableTrim:
    addu $t2, $zero, $zero
    lui $v0, %hi(sub_draw_buffer)
    lh $v0, %lo(sub_draw_buffer)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 11
    lui $v0, %hi(D_801B8B08)
    addiu $v0, $v0, %lo(D_801B8B08)
    addu $a0, $v1, $v0
    addiu $v0, $v0, -0x17FC
    addu $a2, $v1, $v0
    sltu $v0, $a2, $a0
    beq $v0, $zero, .L800A122C
     ori $a1, $zero, 0x5FF
.L800A1200:
    sll $v0, $a0, 8
    srl $v0, $v0, 8
    lw $v1, 0x0($a0)
    addiu $v0, $v0, -0x4
    beq $v1, $v0, .L800A1220
     addiu $a0, $a0, -0x4
    j .L800A122C
     addu $t2, $a1, $zero
.L800A1220:
    sltu $v0, $a2, $a0
    bne $v0, $zero, .L800A1200
     addiu $a1, $a1, -0x1
.L800A122C:
    lui $t3, %hi(sub_draw_buffer)
    addiu $t3, $t3, %lo(sub_draw_buffer)
    lh $v1, 0x0($t3)
    lui $a3, %hi(D_801B7310)
    addiu $a3, $a3, %lo(D_801B7310)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $t0, $v0, 11
    addu $a0, $t0, $a3
    sll $v0, $a2, 8
    lw $v1, 0x0($a0)
    srl $v0, $v0, 8
    bne $v1, $v0, .L800A12D4
     addu $t1, $zero, $zero
    addiu $v0, $a3, 0x17F8
    addu $a2, $t0, $v0
    addiu $a0, $a0, 0x4
    sltu $v0, $a0, $a2
    beq $v0, $zero, .L800A12D4
     ori $a1, $zero, 0x2
    addiu $t0, $a3, -0x4
    addu $a3, $t3, $zero
.L800A1284:
    sll $v0, $a0, 8
    srl $v0, $v0, 8
    lw $v1, 0x0($a0)
    addiu $v0, $v0, -0x4
    beq $v1, $v0, .L800A12C4
     nop
    lh $v1, 0x0($a3)
    addu $t1, $a1, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    addu $v0, $v0, $t0
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    j .L800A12D4
     sw $v0, -0x4($a0)
.L800A12C4:
    addiu $a0, $a0, 0x4
    sltu $v0, $a0, $a2
    bne $v0, $zero, .L800A1284
     addiu $a1, $a1, 0x1
.L800A12D4:
    lui $at, %hi(sub_order_first)
    sh $t1, %lo(sub_order_first)($at)
    lui $at, %hi(sub_order_last)
    sh $t2, %lo(sub_order_last)($at)
    jr $ra
     nop
