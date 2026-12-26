# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B3A78 WaitForSatanSlamHandCamera
# WHAT IT DOES: Counts its frames until the camera moved by hand is over.
# HOW: Ends itself when that bit of the effect's state is set. It does nothing else.
# Entry: nothing. Exit: nothing.
.section .text.WaitForSatanSlamHandCamera, "ax", @progbits
.globl WaitForSatanSlamHandCamera
WaitForSatanSlamHandCamera:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3ACC
     nop
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    sll $v0, $v0, 5
    andi $v1, $v1, 0x2
    beq $v1, $zero, .L801B3ABC
     addu $a0, $v0, $a0
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B3ABC:
    lhu $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a0)
.L801B3ACC:
    jr $ra
     nop

# @routine m_satan 801B3AD4 RunSatanSlamHandCamera
# WHAT IT DOES: Moves the battle's camera through the effect by steps written in the code. Nothing known reaches it.
# HOW: The steps set how the eye, the point looked at and the angle round the ground's middle move and in how many frames. After the
#      step each of the three goes on by its share. The places go out through the ground's matrix. Step 10 moves the eye along the way
#      the camera looks; no step leads there. The camera ends with the second part of the effect.
# Entry: nothing; the running drawing task holds the step and its frames. Exit: the camera's two places.
.section .text.RunSatanSlamHandCamera, "ax", @progbits
.globl RunSatanSlamHandCamera
RunSatanSlamHandCamera:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x70
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    beq $v0, $zero, .L801B3B48
     sw $s0, 0x60($sp)
    lui $s0, %hi(satan_ground_space)
    addiu $s0, $s0, %lo(satan_ground_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, %hi(D_801E1A24)
    addiu $s1, $s1, %lo(D_801E1A24)
    addu $a0, $s1, $zero
    lui $a1, %hi(camera_eye)
    addiu $a1, $a1, %lo(camera_eye)
    addiu $s0, $sp, 0x40
    jal RotTransSV
     addu $a2, $s0, $zero
    addiu $a0, $s1, 0x18
    lui $a1, %hi(camera_target)
    addiu $a1, $a1, %lo(camera_target)
    jal RotTransSV
     addu $a2, $s0, $zero
    j .L801B4334
     nop
.L801B3B48:
    lui $a0, %hi(drawTasks)
    addiu $a0, $a0, %lo(drawTasks)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    sll $v0, $v0, 5
    andi $v1, $v1, 0x80
    beq $v1, $zero, .L801B3B84
     addu $s2, $v0, $a0
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    j .L801B4334
     sh $v0, 0x0($s2)
.L801B3B84:
    lh $v1, 0x14($s2)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L801B3ED4
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0040)
    addiu $at, $at, %lo(D_801B0040)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B3BB4:
    addiu $v0, $zero, -0xBB8
    lui $at, %hi(D_801E1A24)
    sh $v0, %lo(D_801E1A24)($at)
    addiu $v0, $zero, -0x1F4
    lui $at, %hi(D_801E1A26)
    sh $v0, %lo(D_801E1A26)($at)
    addiu $v0, $zero, -0x2328
    lui $at, %hi(D_801E1A28)
    sh $v0, %lo(D_801E1A28)($at)
    lui $at, %hi(D_801E1A3C)
    sh $zero, %lo(D_801E1A3C)($at)
    lui $at, %hi(D_801E1A3E)
    sh $zero, %lo(D_801E1A3E)($at)
    lui $at, %hi(D_801E1A40)
    sh $zero, %lo(D_801E1A40)($at)
    lui $a1, %hi(D_801E1A3C)
    addiu $a1, $a1, %lo(D_801E1A3C)
    lui $a0, %hi(D_801E1A54)
    addiu $a0, $a0, %lo(D_801E1A54)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    lui $at, %hi(D_801E1A62)
    sh $zero, %lo(D_801E1A62)($at)
    lui $at, %hi(D_801E1A4A)
    sh $zero, %lo(D_801E1A4A)($at)
    lui $at, %hi(D_801E1A32)
    sh $zero, %lo(D_801E1A32)($at)
    lhu $v0, 0x14($s2)
    ori $v1, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v1, %lo(cinematicEffectActive)($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B3C50:
    lh $v0, 0x16($s2)
    nop
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B3ED4
     nop
    lhu $v0, 0x14($s2)
    sh $zero, 0x16($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B3C74:
    lh $v0, 0x16($s2)
    nop
    bne $v0, $zero, .L801B3CC0
     addiu $v0, $zero, -0xDAC
    lui $at, %hi(D_801E1A2E)
    sh $v0, %lo(D_801E1A2E)($at)
    addiu $v0, $zero, -0x18
    lui $at, %hi(D_801E1A32)
    sh $v0, %lo(D_801E1A32)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_801E1A66)
    sh $v0, %lo(D_801E1A66)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_801E1A2C)
    sh $zero, %lo(D_801E1A2C)($at)
    lui $at, %hi(D_801E1A30)
    sh $zero, %lo(D_801E1A30)($at)
    lui $at, %hi(D_801E1A62)
    sh $v0, %lo(D_801E1A62)($at)
.L801B3CC0:
    lui $v0, %hi(D_801E1A32)
    lh $v0, %lo(D_801E1A32)($v0)
    nop
    bne $v0, $zero, .L801B3EE8
     nop
    lhu $v0, 0x14($s2)
    sh $zero, 0x16($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B3CE4:
    lh $v0, 0x16($s2)
    nop
    bne $v0, $zero, .L801B3D08
     ori $v0, $zero, 0x10
    lui $at, %hi(D_801E1A66)
    sh $v0, %lo(D_801E1A66)($at)
    ori $v0, $zero, 0x50
    lui $at, %hi(D_801E1A62)
    sh $v0, %lo(D_801E1A62)($at)
.L801B3D08:
    lui $v0, %hi(D_801E1A32)
    lh $v0, %lo(D_801E1A32)($v0)
    nop
    bne $v0, $zero, .L801B3EE8
     nop
    lhu $v0, 0x14($s2)
    sh $zero, 0x16($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B3D2C:
    lh $v0, 0x16($s2)
    nop
    bne $v0, $zero, .L801B3ED4
     addiu $v0, $zero, -0xDAC
    lui $at, %hi(D_801E1A2E)
    sh $v0, %lo(D_801E1A2E)($at)
    addiu $v0, $zero, -0x20
    lui $at, %hi(D_801E1A32)
    sh $v0, %lo(D_801E1A32)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_801E1A66)
    sh $v0, %lo(D_801E1A66)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_801E1A2C)
    sh $zero, %lo(D_801E1A2C)($at)
    lui $at, %hi(D_801E1A30)
    sh $zero, %lo(D_801E1A30)($at)
    lui $at, %hi(D_801E1A62)
    sh $v0, %lo(D_801E1A62)($at)
    j .L801B3ED4
     nop
.L801B3D80:
    lh $v0, 0x16($s2)
    nop
    bne $v0, $zero, .L801B3DC0
     ori $v0, $zero, 0xBB8
    lui $a0, %hi(WaitForSatanSlamHandCamera)
    addiu $a0, $a0, %lo(WaitForSatanSlamHandCamera)
    lui $at, %hi(D_801E1A24)
    sh $v0, %lo(D_801E1A24)($at)
    addiu $v0, $zero, -0xAF0
    lui $at, %hi(D_801E1A26)
    sh $v0, %lo(D_801E1A26)($at)
    addiu $v0, $zero, -0x2710
    lui $at, %hi(D_801E1A28)
    sh $v0, %lo(D_801E1A28)($at)
    jal StartEffectTask
     nop
.L801B3DC0:
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B3ED4
     nop
    lhu $v0, 0x14($s2)
    sh $zero, 0x16($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B3DE8:
    lh $v0, 0x16($s2)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B3ED4
     addiu $v1, $zero, -0x1
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v1, 0x0($s2)
    ori $v0, $v0, 0x2
    lui $at, %hi(satan_state)
    sw $v0, %lo(satan_state)($at)
    j .L801B3ED4
     nop
.L801B3E24:
    lh $v0, 0x16($s2)
    nop
    bne $v0, $zero, .L801B3EB4
     ori $a2, $zero, 0x640
    lui $v0, %hi(satan_hand_camera)
    lw $v0, %lo(satan_hand_camera)($v0)
    nop
    mult $v0, $a2
    mflo $v1
    lui $v0, %hi(D_801E1A1C)
    lw $v0, %lo(D_801E1A1C)($v0)
    nop
    mult $v0, $a2
    lui $a0, %hi(WaitForSatanSlamHandCamera)
    addiu $a0, $a0, %lo(WaitForSatanSlamHandCamera)
    ori $v0, $zero, 0x7D0
    lui $at, %hi(D_801E1A2E)
    sh $v0, %lo(D_801E1A2E)($at)
    addiu $v0, $zero, -0x28
    lui $at, %hi(D_801E1A32)
    sh $v0, %lo(D_801E1A32)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_801E1A66)
    sh $v0, %lo(D_801E1A66)($at)
    ori $v0, $zero, 0x50
    sra $v1, $v1, 12
    lui $at, %hi(D_801E1A62)
    sh $v0, %lo(D_801E1A62)($at)
    lui $at, %hi(D_801E1A2C)
    sh $v1, %lo(D_801E1A2C)($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E1A30)
    sh $v0, %lo(D_801E1A30)($at)
    jal StartEffectTask
     nop
.L801B3EB4:
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B3ED4
     ori $v0, $zero, 0x6
    sh $v0, 0x14($s2)
    sh $zero, 0x16($s2)
.L801B3ED4:
    lui $v0, %hi(D_801E1A32)
    lh $v0, %lo(D_801E1A32)($v0)
    nop
    beq $v0, $zero, .L801B4028
     nop
.L801B3EE8:
    lui $a3, %hi(D_801E1A32)
    addiu $a3, $a3, %lo(D_801E1A32)
    lh $v0, 0x0($a3)
    nop
    bgez $v0, .L801B3FCC
     addu $a1, $v0, $zero
    lui $a0, %hi(D_801E1A2C)
    lh $a0, %lo(D_801E1A2C)($a0)
    subu $a2, $zero, $v0
    div $zero, $a0, $a2
    bne $a2, $zero, .L801B3F1C
     nop
    break 7
.L801B3F1C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B3F34
     lui $at, 0x8000
    bne $a0, $at, .L801B3F34
     nop
    break 6
.L801B3F34:
    mflo $a0
    lui $v1, %hi(D_801E1A2E)
    lh $v1, %lo(D_801E1A2E)($v1)
    nop
    div $zero, $v1, $a2
    bne $a2, $zero, .L801B3F54
     nop
    break 7
.L801B3F54:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B3F6C
     lui $at, 0x8000
    bne $v1, $at, .L801B3F6C
     nop
    break 6
.L801B3F6C:
    mflo $v1
    lui $v0, %hi(D_801E1A30)
    lh $v0, %lo(D_801E1A30)($v0)
    nop
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B3F8C
     nop
    break 7
.L801B3F8C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B3FA4
     lui $at, 0x8000
    bne $v0, $at, .L801B3FA4
     nop
    break 6
.L801B3FA4:
    mflo $v0
    sh $a2, 0x0($a3)
    lui $at, %hi(D_801E1A34)
    sh $a0, %lo(D_801E1A34)($at)
    lui $at, %hi(D_801E1A36)
    sh $v1, %lo(D_801E1A36)($at)
    lui $at, %hi(D_801E1A38)
    sh $v0, %lo(D_801E1A38)($at)
    j .L801B4028
     nop
.L801B3FCC:
    lui $v1, %hi(D_801E1A24)
    lhu $v1, %lo(D_801E1A24)($v1)
    lui $a0, %hi(D_801E1A34)
    lhu $a0, %lo(D_801E1A34)($a0)
    addiu $v0, $a1, -0x1
    sh $v0, 0x0($a3)
    lui $v0, %hi(D_801E1A26)
    lhu $v0, %lo(D_801E1A26)($v0)
    lui $a1, %hi(D_801E1A38)
    lhu $a1, %lo(D_801E1A38)($a1)
    addu $v1, $v1, $a0
    lui $a0, %hi(D_801E1A36)
    lhu $a0, %lo(D_801E1A36)($a0)
    lui $at, %hi(D_801E1A24)
    sh $v1, %lo(D_801E1A24)($at)
    lui $v1, %hi(D_801E1A28)
    lhu $v1, %lo(D_801E1A28)($v1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E1A26)
    sh $v0, %lo(D_801E1A26)($at)
    lui $at, %hi(D_801E1A28)
    sh $v1, %lo(D_801E1A28)($at)
.L801B4028:
    lui $a3, %hi(D_801E1A4A)
    addiu $a3, $a3, %lo(D_801E1A4A)
    lh $v1, 0x0($a3)
    nop
    beq $v1, $zero, .L801B4170
     addu $v0, $v1, $zero
    bgez $v1, .L801B4114
     subu $a2, $zero, $v1
    lui $a0, %hi(D_801E1A44)
    lh $a0, %lo(D_801E1A44)($a0)
    nop
    div $zero, $a0, $a2
    bne $a2, $zero, .L801B4064
     nop
    break 7
.L801B4064:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B407C
     lui $at, 0x8000
    bne $a0, $at, .L801B407C
     nop
    break 6
.L801B407C:
    mflo $a0
    lui $v1, %hi(D_801E1A46)
    lh $v1, %lo(D_801E1A46)($v1)
    nop
    div $zero, $v1, $a2
    bne $a2, $zero, .L801B409C
     nop
    break 7
.L801B409C:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B40B4
     lui $at, 0x8000
    bne $v1, $at, .L801B40B4
     nop
    break 6
.L801B40B4:
    mflo $v1
    lui $v0, %hi(D_801E1A48)
    lh $v0, %lo(D_801E1A48)($v0)
    nop
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B40D4
     nop
    break 7
.L801B40D4:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B40EC
     lui $at, 0x8000
    bne $v0, $at, .L801B40EC
     nop
    break 6
.L801B40EC:
    mflo $v0
    sh $a2, 0x0($a3)
    lui $at, %hi(D_801E1A4C)
    sh $a0, %lo(D_801E1A4C)($at)
    lui $at, %hi(D_801E1A4E)
    sh $v1, %lo(D_801E1A4E)($at)
    lui $at, %hi(D_801E1A50)
    sh $v0, %lo(D_801E1A50)($at)
    j .L801B4170
     nop
.L801B4114:
    lui $v1, %hi(D_801E1A3C)
    lhu $v1, %lo(D_801E1A3C)($v1)
    lui $a0, %hi(D_801E1A4C)
    lhu $a0, %lo(D_801E1A4C)($a0)
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($a3)
    lui $v0, %hi(D_801E1A3E)
    lhu $v0, %lo(D_801E1A3E)($v0)
    lui $a1, %hi(D_801E1A50)
    lhu $a1, %lo(D_801E1A50)($a1)
    addu $v1, $v1, $a0
    lui $a0, %hi(D_801E1A4E)
    lhu $a0, %lo(D_801E1A4E)($a0)
    lui $at, %hi(D_801E1A3C)
    sh $v1, %lo(D_801E1A3C)($at)
    lui $v1, %hi(D_801E1A40)
    lhu $v1, %lo(D_801E1A40)($v1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E1A3E)
    sh $v0, %lo(D_801E1A3E)($at)
    lui $at, %hi(D_801E1A40)
    sh $v1, %lo(D_801E1A40)($at)
.L801B4170:
    lui $a3, %hi(D_801E1A62)
    addiu $a3, $a3, %lo(D_801E1A62)
    lh $v1, 0x0($a3)
    nop
    beq $v1, $zero, .L801B4278
     addu $v0, $v1, $zero
    bgez $v1, .L801B41DC
     addiu $v0, $v0, -0x1
    lui $v0, %hi(D_801E1A5E)
    lh $v0, %lo(D_801E1A5E)($v0)
    subu $a2, $zero, $v1
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B41AC
     nop
    break 7
.L801B41AC:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B41C4
     lui $at, 0x8000
    bne $v0, $at, .L801B41C4
     nop
    break 6
.L801B41C4:
    mflo $v0
    sh $a2, 0x0($a3)
    lui $at, %hi(D_801E1A66)
    sh $v0, %lo(D_801E1A66)($at)
    j .L801B4278
     nop
.L801B41DC:
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x20
    lui $v1, %hi(D_801E1A66)
    lhu $v1, %lo(D_801E1A66)($v1)
    addu $a1, $s0, $zero
    sh $v0, 0x0($a3)
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v1, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    lui $v0, %hi(D_801E1A24)
    lhu $v0, %lo(D_801E1A24)($v0)
    lui $a3, %hi(D_801E1A54)
    lhu $a3, %lo(D_801E1A54)($a3)
    lui $v1, %hi(D_801E1A28)
    lhu $v1, %lo(D_801E1A28)($v1)
    lui $t0, %hi(D_801E1A58)
    lhu $t0, %lo(D_801E1A58)($t0)
    addu $a2, $a1, $zero
    sh $zero, 0x1A($sp)
    subu $v0, $v0, $a3
    subu $v1, $v1, $t0
    sh $v0, 0x18($sp)
    jal ApplyMatrixSV
     sh $v1, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lui $a0, %hi(D_801E1A54)
    lhu $a0, %lo(D_801E1A54)($a0)
    lhu $v1, 0x1C($sp)
    lui $a1, %hi(D_801E1A58)
    lhu $a1, %lo(D_801E1A58)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E1A24)
    sh $v0, %lo(D_801E1A24)($at)
    lui $at, %hi(D_801E1A28)
    sh $v1, %lo(D_801E1A28)($at)
.L801B4278:
    lui $s0, %hi(satan_ground_space)
    addiu $s0, $s0, %lo(satan_ground_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801E1A24)
    addiu $s0, $s0, %lo(D_801E1A24)
    addu $a0, $s0, $zero
    lui $a1, %hi(camera_eye)
    addiu $a1, $a1, %lo(camera_eye)
    addiu $s1, $sp, 0x40
    jal RotTransSV
     addu $a2, $s1, $zero
    addiu $a0, $s0, 0x18
    lui $a1, %hi(camera_target)
    addiu $a1, $a1, %lo(camera_target)
    jal RotTransSV
     addu $a2, $s1, $zero
    addiu $a0, $s0, -0x10
    lh $v0, 0x18($s0)
    lh $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, -0x10($s0)
    lui $v0, %hi(D_801E1A3E)
    lh $v0, %lo(D_801E1A3E)($v0)
    lui $a2, %hi(D_801E1A26)
    lh $a2, %lo(D_801E1A26)($a2)
    lui $v1, %hi(D_801E1A40)
    lh $v1, %lo(D_801E1A40)($v1)
    lui $a3, %hi(D_801E1A28)
    lh $a3, %lo(D_801E1A28)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801E1A18)
    sw $v0, %lo(D_801E1A18)($at)
    lui $at, %hi(D_801E1A1C)
    sw $v1, %lo(D_801E1A1C)($at)
    jal func_80039EC4
     addu $a1, $a0, $zero
    lhu $v0, 0x2($s2)
    lhu $v1, 0x16($s2)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sh $v0, 0x2($s2)
    sh $v1, 0x16($s2)
.L801B4334:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @table m_satan 801B0040 D_801B0040
.section .rodata.D_801B0040, "a", @progbits
.globl D_801B0040
D_801B0040:
    .word .L801B3BB4
    .word .L801B3C50
    .word .L801B3C74
    .word .L801B3CE4
    .word .L801B3D2C
    .word .L801B3D80
    .word .L801B3DE8
    .word .L801B3ED4
    .word .L801B3ED4
    .word .L801B3ED4
    .word .L801B3E24
