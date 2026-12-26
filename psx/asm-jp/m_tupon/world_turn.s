# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B45C0 DrawTyphonSky
# WHAT IT DOES: Draws the sky of the summon for 120 frames.
# HOW: One large model behind everything, which turns slowly about the upright axis.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawTyphonSky, "ax", @progbits
.globl DrawTyphonSky
DrawTyphonSky:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(typhon_scene_view_matrix)
    addiu $a0, $a0, %lo(typhon_scene_view_matrix)
    sw $s1, 0x14($sp)
    lui $s1, %hi(typhon_sky_matrix)
    addiu $s1, $s1, %lo(typhon_sky_matrix)
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(typhon_sky_view_matrix)
    lw $a2, %lo(typhon_sky_view_matrix)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(typhon_sky_view_matrix)
    lw $a0, %lo(typhon_sky_view_matrix)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(typhon_sky_view_matrix)
    lw $a0, %lo(typhon_sky_view_matrix)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(typhon_sky_request)
    addiu $a0, $a0, %lo(typhon_sky_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B469C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x78
    bne $v0, $zero, .L801B4694
     ori $a0, $zero, 0x10
    addiu $v0, $zero, -0x1
    j .L801B469C
     sh $v0, 0x0($s0)
.L801B4694:
    jal RotMatrixY
     addu $a1, $s1, $zero
.L801B469C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B46B4 TurnTyphonWorldOver
# WHAT IT DOES: Turns the whole world over, so that the ground is above, and turns it back in the end.
# HOW: It is the camera that turns, by half a turn in ten frames. For ten frames more it shakes, less and less, and then stays for 100. The two
#      points the camera goes by are turned with it. Typhon is turned the other way and put where he was before, so that he alone stands upright;
#      this is only done while his place hangs on the camera. The place he had is taken as it is: its distance from the camera's point is worked
#      out too, but then not used.
# Entry: nothing; the running task counts the frames. Exit: the camera's turn and points, Typhon's turn and place.
.section .text.TurnTyphonWorldOver, "ax", @progbits
.globl TurnTyphonWorldOver
TurnTyphonWorldOver:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4860
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B472C
     nop
    lui $a1, %hi(battle_creature_place)
    addiu $a1, $a1, %lo(battle_creature_place)
    lui $a0, %hi(typhon_kept_place)
    addiu $a0, $a0, %lo(typhon_kept_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B472C:
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B47C4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    addiu $v1, $a0, 0x1
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s1, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s0, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $s0
.L801B476C:
    bgez $a0, .L801B4778
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B4778:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B476C
     nop
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    addu $v0, $v0, $v1
    srl $v0, $v0, 4
    lui $at, %hi(D_800FAA58)
    sh $v0, %lo(D_800FAA58)($at)
    j .L801B4860
     nop
.L801B47C4:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B4830
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    lui $a1, %hi(D_800FAA58)
    addiu $a1, $a1, %lo(D_800FAA58)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    ori $v1, $zero, 0xFFB
    subu $s0, $v1, $v0
    sll $v0, $s0, 5
    sra $v1, $v0, 12
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L801B4820
     addiu $v0, $v1, 0x800
    j .L801B4860
     sh $v0, 0x0($a1)
.L801B4820:
    subu $v0, $zero, $v1
    addiu $v0, $v0, 0x800
    j .L801B4860
     sh $v0, 0x0($a1)
.L801B4830:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x64
    beq $v0, $zero, .L801B4850
     ori $v0, $zero, 0x800
    lui $at, %hi(D_800FAA58)
    sh $v0, %lo(D_800FAA58)($at)
    j .L801B4860
     nop
.L801B4850:
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_800FAA58)
    sh $zero, %lo(D_800FAA58)($at)
    sh $v0, 0x0($s2)
.L801B4860:
    lui $v0, %hi(D_80154124)
    lw $v0, %lo(D_80154124)($v0)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    bne $v0, $s1, .L801B4974
     nop
    lui $v0, %hi(D_800FAA58)
    lhu $v0, %lo(D_800FAA58)($v0)
    lui $a0, %hi(typhon_world_turn_work)
    lw $a0, %lo(typhon_world_turn_work)($a0)
    subu $v0, $zero, $v0
    addiu $a1, $a0, 0x18
    sh $v0, 0x0($a0)
    lui $at, %hi(battle_creature_turn_x)
    sh $v0, %lo(battle_creature_turn_x)($at)
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $zero, 0x2($a0)
    lui $a0, %hi(typhon_world_turn_work)
    lw $a0, %lo(typhon_world_turn_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(typhon_kept_place)
    addiu $a0, $a0, %lo(typhon_kept_place)
    lui $s0, %hi(camera_target)
    addiu $s0, $s0, %lo(camera_target)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($s0)
    lui $a2, %hi(typhon_world_turn_work)
    lw $a2, %lo(typhon_world_turn_work)($a2)
    subu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lui $v0, %hi(D_801EDDF2)
    lhu $v0, %lo(D_801EDDF2)($v0)
    lui $v1, %hi(D_801035E6)
    lhu $v1, %lo(D_801035E6)($v1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a2)
    lui $v0, %hi(D_801EDDF4)
    lhu $v0, %lo(D_801EDDF4)($v0)
    lui $v1, %hi(D_801035E8)
    lhu $v1, %lo(D_801035E8)($v1)
    addiu $a1, $a2, 0x8
    subu $v0, $v0, $v1
    jal ApplyRotMatrix
     sh $v0, 0x4($a2)
    lui $a0, %hi(typhon_world_turn_work)
    lw $a0, %lo(typhon_world_turn_work)($a0)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x8($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(battle_creature_place)
    sh $v0, %lo(battle_creature_place)($at)
    lui $v0, %hi(D_801035E6)
    lhu $v0, %lo(D_801035E6)($v0)
    lhu $v1, 0xC($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8015411E)
    sh $v0, %lo(D_8015411E)($at)
    lui $v0, %hi(D_801035E8)
    lhu $v0, %lo(D_801035E8)($v0)
    lhu $v1, 0x10($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80154120)
    sh $v0, %lo(D_80154120)($at)
.L801B4974:
    lui $a1, %hi(typhon_world_turn_work)
    lw $a1, %lo(typhon_world_turn_work)($a1)
    addiu $a0, $s1, 0x20
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $a0, %hi(typhon_world_turn_work)
    lw $a0, %lo(typhon_world_turn_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $s0, %hi(camera_target)
    addiu $s0, $s0, %lo(camera_target)
    lui $a1, %hi(typhon_world_turn_work)
    lw $a1, %lo(typhon_world_turn_work)($a1)
    addu $a0, $s0, $zero
    jal ApplyRotMatrix
     addiu $a1, $a1, 0x8
    lui $a1, %hi(typhon_world_turn_work)
    lw $a1, %lo(typhon_world_turn_work)($a1)
    nop
    lhu $v0, 0x8($a1)
    nop
    sh $v0, 0x0($s0)
    lui $s0, %hi(camera_eye)
    addiu $s0, $s0, %lo(camera_eye)
    lhu $v0, 0xC($a1)
    addu $a0, $s0, $zero
    lui $at, %hi(D_801035E6)
    sh $v0, %lo(D_801035E6)($at)
    lhu $v0, 0x10($a1)
    nop
    lui $at, %hi(D_801035E8)
    sh $v0, %lo(D_801035E8)($at)
    jal ApplyRotMatrix
     addiu $a1, $a1, 0x8
    lui $v1, %hi(typhon_world_turn_work)
    lw $v1, %lo(typhon_world_turn_work)($v1)
    nop
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x0($s0)
    lhu $v0, 0xC($v1)
    nop
    lui $at, %hi(D_801590FE)
    sh $v0, %lo(D_801590FE)($at)
    lhu $v0, 0x10($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(D_80159100)
    sh $v0, %lo(D_80159100)($at)
    bne $v1, $zero, .L801B4A50
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B4A50:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
