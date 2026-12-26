# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gas 801B04D8 DrawGasShellCloud
# WHAT IT DOES: Draws one cloud of gas.
# HOW: One of three animated sprites that faces the camera, one picture for each frame. The cloud of the shot is smaller than the others.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawGasShellCloud, "ax", @progbits
.globl DrawGasShellCloud
DrawGasShellCloud:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x16($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0518
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
.L801B0518:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(gas_shell_cloud_sprite)
    addiu $a0, $a0, %lo(gas_shell_cloud_sprite)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(gas_shell_cloud_animations)
    addiu $at, $at, %lo(gas_shell_cloud_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D3F98)
    sh $v0, %lo(D_801D3F98)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(gas_shell_cloud_animations)
    addiu $s1, $s1, %lo(gas_shell_cloud_animations)
    bne $v0, $zero, .L801B05C4
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05C4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gas 801B05DC DrawGasShellFragment
# WHAT IT DOES: Draws one glowing piece of the burst shell and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
#      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawGasShellFragment, "ax", @progbits
.globl DrawGasShellFragment
DrawGasShellFragment:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0610:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0610
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0660
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B0660:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    ori $v1, $zero, 0x2000
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B06B4
     addiu $s0, $sp, 0x30
    ori $v1, $zero, 0x1400
.L801B06B4:
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    sh $v1, 0x40($sp)
    sh $v1, 0x38($sp)
    jal RotMatrixYXZ
     sh $v1, 0x30($sp)
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D3FB0)
    sh $v0, %lo(D_801D3FB0)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B070C
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B070C:
    lui $at, %hi(D_801D3FAF)
    sb $v0, %lo(D_801D3FAF)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D3FAC)
    addiu $v1, $v1, %lo(D_801D3FAC)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3FAE)
    sb $v0, %lo(D_801D3FAE)($at)
    lui $at, %hi(D_801D3FAD)
    sb $v0, %lo(D_801D3FAD)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B07F0
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B07B4
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B07B4:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07F0:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_gas 801B080C DrawGasShell
# WHAT IT DOES: Draws the shell on its flight and moves it on.
# HOW: The model points the way the shell flies; eight models follow each other. A sprite lies over it. After 8 frames the shell ends and leaves a
#      cloud near its place.
# Entry: nothing; the running task holds the place and the step. Exit: both packet pointers move on.
.section .text.DrawGasShell, "ax", @progbits
.globl DrawGasShell
DrawGasShell:
    addiu $sp, $sp, -0x98
    sw $ra, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x78($sp)
    sw $v1, 0x7C($sp)
    sw $a0, 0x80($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x84($sp)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s2, 0xC
    lui $a0, %hi(gas_shell_model_turn)
    addiu $a0, $a0, %lo(gas_shell_model_turn)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x78
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s2)
    lui $a0, %hi(gas_shell_model_request)
    addiu $a0, $a0, %lo(gas_shell_model_request)
    bgez $v1, .L801B08F8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B08F8:
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(gas_shell_packets)
    lw $a3, %lo(gas_shell_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(gas_shell_models)
    addiu $at, $at, %lo(gas_shell_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x1000
    lui $at, %hi(gas_shell_packets)
    sw $v0, %lo(gas_shell_packets)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(gas_shell_glow_sprite)
    addiu $a0, $a0, %lo(gas_shell_glow_sprite)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0AD0
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s2)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B0AD0
     nop
    lui $a0, %hi(DrawGasShellCloud)
    addiu $a0, $a0, %lo(DrawGasShellCloud)
    jal StartDrawTask
     lui $s1, 0x51EB
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    ori $s1, $s1, 0x851F
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s0)
    mult $v0, $s1
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x16($s0)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x190
    addiu $v0, $zero, -0x1
    sh $a1, 0x8($s0)
    sh $v0, 0x0($s2)
.L801B0AD0:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_gas 801B0AEC RunGasShell
# WHAT IT DOES: Runs Gas Shell at one target.
# HOW: Frame 0 starts the shell and the cloud of the shot, frame 8 the twelve glowing pieces and the sound of the burst, frames 12 to 18 one cloud of
#      gas each. The target is hit in frame 15. The task ends after 45 frames. It stands still while the battle is paused.
# Entry: nothing; the running task holds the shooter's place, the target's place (step) and the target's number. Exit: nothing.
.section .text.RunGasShell, "ax", @progbits
.globl RunGasShell
RunGasShell:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E8C
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0C18
     nop
    lui $a0, %hi(DrawGasShellCloud)
    addiu $a0, $a0, %lo(DrawGasShellCloud)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    lui $a0, %hi(DrawGasShell)
    addiu $a0, $a0, %lo(DrawGasShell)
    sh $v0, 0x6($s1)
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0x2
    sh $v0, 0x16($s1)
    jal StartEffectTask
     sh $v1, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0BC8
     nop
    addiu $v0, $v0, 0x7
.L801B0BC8:
    sra $v0, $v0, 3
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0BEC
     nop
    addiu $v0, $v0, 0x7
.L801B0BEC:
    sra $v0, $v0, 3
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0C10
     nop
    addiu $v0, $v0, 0x7
.L801B0C10:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
.L801B0C18:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0D48
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B0C34:
    lui $a0, %hi(DrawGasShellFragment)
    addiu $a0, $a0, %lo(DrawGasShellFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    addiu $a0, $zero, -0xFA
    ori $a1, $zero, 0x64
    addiu $a2, $s1, 0xC
    lhu $t0, 0x10($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0xC
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0C34
     sh $v0, 0x16($s1)
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0D48:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xC
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0E4C
     nop
    lui $a0, %hi(DrawGasShellCloud)
    addiu $a0, $a0, %lo(DrawGasShellCloud)
    jal StartDrawTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x1
    lhu $a1, 0x10($s2)
    sra $a0, $v0, 31
    sh $v1, 0x16($s1)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x258
    sh $a1, 0x8($s1)
.L801B0E4C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0E68
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0E68:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0E8C:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_gas 801B0EAC StartGasShellOnTarget
# WHAT IT DOES: Starts Gas Shell at one target.
# HOW: Starts the task that runs it, with the place the shell comes from and the middle of the target, and plays the shot's sound.
# Entry: target, attacker. Exit: nothing.
.section .text.StartGasShellOnTarget, "ax", @progbits
.globl StartGasShellOnTarget
StartGasShellOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunGasShell)
    addiu $a0, $a0, %lo(RunGasShell)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0x163
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal PlayBattleSoundAtActor
     sh $s2, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
