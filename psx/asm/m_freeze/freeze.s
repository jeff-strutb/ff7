# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_freeze 801B04B8 DrawFreezeIceBlock
# WHAT IT DOES: Draws the block of ice the target is in.
# HOW: It comes out of black, half clear, in 5 frames, stands for 40 and goes back to black in 15.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeIceBlock, "ax", @progbits
.globl DrawFreezeIceBlock
DrawFreezeIceBlock:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0538
     lui $s1, 0x1F80
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801D5E38)
    sw $v0, %lo(D_801D5E38)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801D5E3E)
    sh $v0, %lo(D_801D5E3E)($at)
    j .L801B05B8
     nop
.L801B0538:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B0560
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D5E38)
    sw $v0, %lo(D_801D5E38)($at)
    lui $at, %hi(D_801D5E3E)
    sh $zero, %lo(D_801D5E3E)($at)
    j .L801B05B8
     nop
.L801B0560:
    addiu $v1, $v1, -0x28
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B05AC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D5E38)
    sw $v0, %lo(D_801D5E38)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5E3E)
    sh $v0, %lo(D_801D5E3E)($at)
    j .L801B05B8
     nop
.L801B05AC:
    addiu $v0, $zero, -0x1
    j .L801B0664
     sh $v0, 0x0($s0)
.L801B05B8:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801D5E58)
    addiu $a1, $a1, %lo(D_801D5E58)
    sw $v0, 0x0($a1)
    lh $v0, 0x6($s0)
    addu $a2, $s1, $zero
    lui $at, %hi(D_801D5E5C)
    sw $v0, %lo(D_801D5E5C)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D5E60)
    sw $v0, %lo(D_801D5E60)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_ice_block_request)
    addiu $a0, $a0, %lo(freeze_ice_block_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B0664
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0664:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B067C DrawFreezeFlash
# WHAT IT DOES: Draws the light behind the ice when it appears.
# HOW: The place is projected, and the model put as far behind it as the screen allows, so that it always faces the camera. It is drawn before all
#      else. It grows for four frames and goes to black in four more.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeFlash, "ax", @progbits
.globl DrawFreezeFlash
DrawFreezeFlash:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B06D8
     sll $v0, $v1, 4
    lui $at, %hi(D_801D5E6E)
    sh $zero, %lo(D_801D5E6E)($at)
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    j .L801B0704
     addiu $s3, $v0, 0x400
.L801B06D8:
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B06F8
     sll $v0, $v1, 10
    lui $at, %hi(D_801D5E6E)
    sh $v0, %lo(D_801D5E6E)($at)
    j .L801B0704
     ori $s3, $zero, 0x1500
.L801B06F8:
    addiu $v0, $zero, -0x1
    j .L801B0808
     sh $v0, 0x0($s2)
.L801B0704:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x18
    jal RotTransPers
     addiu $a3, $sp, 0x1C
    addiu $a0, $sp, 0x20
    jal ReadGeomOffset
     addiu $a1, $sp, 0x24
    lui $s0, %hi(D_801D5E88)
    addiu $s0, $s0, %lo(D_801D5E88)
    lh $v1, 0x10($sp)
    lw $v0, 0x20($sp)
    lw $a0, 0x24($sp)
    subu $v1, $v1, $v0
    lh $v0, 0x12($sp)
    sll $v1, $v1, 5
    sw $v1, 0x0($s0)
    subu $v0, $v0, $a0
    sll $v0, $v0, 5
    lui $at, %hi(D_801D5E8C)
    sw $v0, %lo(D_801D5E8C)($at)
    jal ReadGeomScreen
     addiu $s1, $s0, -0x14
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $at, %hi(D_801D5E90)
    sw $v0, %lo(D_801D5E90)($at)
    addu $v0, $s3, $zero
    lui $at, %hi(D_801D5E84)
    sh $v0, %lo(D_801D5E84)($at)
    lui $at, %hi(D_801D5E7C)
    sh $v0, %lo(D_801D5E7C)($at)
    jal SetRotMatrix
     sh $v0, -0x14($s0)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_flash_request)
    addiu $a0, $a0, %lo(freeze_flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B0808
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0808:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_freeze 801B0828 DrawFreezeBreeze
# WHAT IT DOES: Draws the cold breeze that comes out of the ice.
# HOW: A model that grows faster to the sides than in height. It goes to black from frame 10 on and ends at frame 15.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeBreeze, "ax", @progbits
.globl DrawFreezeBreeze
DrawFreezeBreeze:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0874
     lui $s1, 0x1F80
    lui $at, %hi(D_801D5E9E)
    sh $zero, %lo(D_801D5E9E)($at)
    j .L801B08BC
     lui $a0, 0x8888
.L801B0874:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B08B0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5E9E)
    sh $v0, %lo(D_801D5E9E)($at)
    j .L801B08BC
     lui $a0, 0x8888
.L801B08B0:
    addiu $v0, $zero, -0x1
    j .L801B09BC
     sh $v0, 0x0($s0)
.L801B08BC:
    lh $v0, 0x2($s0)
    lui $a1, %hi(freeze_breeze_matrix)
    addiu $a1, $a1, %lo(freeze_breeze_matrix)
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801D5EB4)
    sh $v0, %lo(D_801D5EB4)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801D5EAC)
    sh $v0, %lo(D_801D5EAC)($at)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801D5EB8)
    sw $v0, %lo(D_801D5EB8)($at)
    lh $v0, 0x6($s0)
    nop
    lui $at, %hi(D_801D5EBC)
    sw $v0, %lo(D_801D5EBC)($at)
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D5EC0)
    sw $v0, %lo(D_801D5EC0)($at)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_breeze_request)
    addiu $a0, $a0, %lo(freeze_breeze_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B09BC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B09BC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B09D4 StartFreezeBreeze
# WHAT IT DOES: Starts the breeze.
# HOW: It would start one in every fifth frame, but it ends after five, so it starts a single one, on the ground.
# Entry: nothing. Exit: nothing.
.section .text.StartFreezeBreeze, "ax", @progbits
.globl StartFreezeBreeze
StartFreezeBreeze:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0AA8
     addu $s0, $v0, $s1
    lui $v1, 0x6666
    lhu $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0A80
     nop
    lui $a0, %hi(DrawFreezeBreeze)
    addiu $a0, $a0, %lo(DrawFreezeBreeze)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(freeze_target_place)
    lhu $v1, %lo(freeze_target_place)($v1)
    addu $v0, $v0, $s1
    sh $zero, 0x6($v0)
    sh $v1, 0x4($v0)
    lui $v1, %hi(D_801E5F3C)
    lhu $v1, %lo(D_801E5F3C)($v1)
    nop
    sh $v1, 0x8($v0)
.L801B0A80:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B0AA8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0AA8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B0AC0 DrawFreezeIceBase
# WHAT IT DOES: Draws the ice on the ground below the block.
# HOW: It grows in 5 frames, stands for 30 and goes to black, half clear, in 15.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeIceBase, "ax", @progbits
.globl DrawFreezeIceBase
DrawFreezeIceBase:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0B2C
     lui $s1, 0x1F80
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801D5EC8)
    sw $v0, %lo(D_801D5EC8)($at)
    lui $at, %hi(D_801D5ECE)
    sh $zero, %lo(D_801D5ECE)($at)
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    j .L801B0B50
     addiu $v0, $v0, 0x80
.L801B0B2C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B0B70
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D5EC8)
    sw $v0, %lo(D_801D5EC8)($at)
    ori $v0, $zero, 0x350
    lui $at, %hi(D_801D5ECE)
    sh $zero, %lo(D_801D5ECE)($at)
.L801B0B50:
    lui $at, %hi(D_801D5EE4)
    sh $v0, %lo(D_801D5EE4)($at)
    lui $at, %hi(D_801D5EDC)
    sh $v0, %lo(D_801D5EDC)($at)
    lui $at, %hi(freeze_ice_base_matrix)
    sh $v0, %lo(freeze_ice_base_matrix)($at)
    j .L801B0BE4
     nop
.L801B0B70:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B0BD8
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D5EC8)
    sw $v0, %lo(D_801D5EC8)($at)
    ori $v0, $zero, 0x350
    lui $at, %hi(D_801D5EE4)
    sh $v0, %lo(D_801D5EE4)($at)
    lui $at, %hi(D_801D5EDC)
    sh $v0, %lo(D_801D5EDC)($at)
    lui $at, %hi(freeze_ice_base_matrix)
    sh $v0, %lo(freeze_ice_base_matrix)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5ECE)
    sh $v0, %lo(D_801D5ECE)($at)
    j .L801B0BE4
     nop
.L801B0BD8:
    addiu $v0, $zero, -0x1
    j .L801B0C90
     sh $v0, 0x0($s0)
.L801B0BE4:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801D5EE8)
    addiu $a1, $a1, %lo(D_801D5EE8)
    sw $v0, 0x0($a1)
    lh $v0, 0x6($s0)
    addu $a2, $s1, $zero
    lui $at, %hi(D_801D5EEC)
    sw $v0, %lo(D_801D5EEC)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D5EF0)
    sw $v0, %lo(D_801D5EF0)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_ice_base_request)
    addiu $a0, $a0, %lo(freeze_ice_base_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B0C90
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0C90:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B0CA8 DrawFreezeRing
# WHAT IT DOES: Draws one of the rings that fly out when the ice breaks.
# HOW: It grows to the sides, by less in each frame. It goes to black from frame 3 on and ends at frame 13.
# Entry: nothing; the running task has the place, the size and its growth. Exit: the packet pointer moves on.
.section .text.DrawFreezeRing, "ax", @progbits
.globl DrawFreezeRing
DrawFreezeRing:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B0CF4
     lui $s1, 0x1F80
    lui $at, %hi(D_801D5EFE)
    sh $zero, %lo(D_801D5EFE)($at)
    j .L801B0D3C
     nop
.L801B0CF4:
    addiu $v1, $v1, -0x3
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0D30
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5EFE)
    sh $v0, %lo(D_801D5EFE)($at)
    j .L801B0D3C
     nop
.L801B0D30:
    addiu $v0, $zero, -0x1
    j .L801B0E2C
     sh $v0, 0x0($s0)
.L801B0D3C:
    lhu $v0, 0x14($s0)
    lui $a1, %hi(freeze_ring_matrix)
    addiu $a1, $a1, %lo(freeze_ring_matrix)
    lui $at, %hi(D_801D5F14)
    sh $v0, %lo(D_801D5F14)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801D5F18)
    sw $v0, %lo(D_801D5F18)($at)
    lh $v0, 0x6($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D5F1C)
    sw $v0, %lo(D_801D5F1C)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D5F20)
    sw $v0, %lo(D_801D5F20)($at)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_ring_request)
    addiu $a0, $a0, %lo(freeze_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B0E2C
     nop
    lhu $a1, 0x2($s0)
    lhu $v0, 0x14($s0)
    lhu $a0, 0x16($s0)
    lh $v1, 0x16($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x14($s0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
    sh $v0, 0x16($s0)
    sh $a1, 0x2($s0)
.L801B0E2C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B0E44 StartFreezeRings
# WHAT IT DOES: Starts the rings when the ice breaks.
# HOW: One in every third of nine frames, at a random height, with a random size and growth.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.StartFreezeRings, "ax", @progbits
.globl StartFreezeRings
StartFreezeRings:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0FAC
     addu $s1, $v0, $s0
    lui $v1, 0x5555
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0F84
     nop
    lui $a0, %hi(DrawFreezeRing)
    addiu $a0, $a0, %lo(DrawFreezeRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s0
    jal func_80042DA8
     sh $v1, 0x4($s0)
    lui $v1, 0xF07F
    ori $v1, $v1, 0xC3E1
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x140
    subu $v0, $zero, $v0
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    jal func_80042DA8
     sh $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0F74
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B0F74:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x300
    sh $v0, 0x16($s0)
.L801B0F84:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B0FAC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0FAC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_freeze 801B0FC4 DrawFreezeMistPuff
# WHAT IT DOES: Draws one puff of mist and moves it on.
# HOW: An animated sprite, one picture in each frame, that ends after its last one.
# Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
.section .text.DrawFreezeMistPuff, "ax", @progbits
.globl DrawFreezeMistPuff
DrawFreezeMistPuff:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D5F2C)
    addiu $v1, $v1, %lo(D_801D5F2C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B109C
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lh $v0, 0x2($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D5114)
    lbu $v1, %lo(D_801D5114)($v1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B109C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B109C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_freeze 801B10B0 StartFreezeMist
# WHAT IT DOES: Starts the mist round the ice.
# HOW: For 40 frames, six puffs in each, 1000 to 1499 from the middle. Three begin above the ground and sink; three begin on it and go outwards.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.StartFreezeMist, "ax", @progbits
.globl StartFreezeMist
StartFreezeMist:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1384
     addu $s4, $v0, $v1
    addu $s3, $zero, $zero
.L801B10F4:
    lui $a0, %hi(DrawFreezeMistPuff)
    addiu $a0, $a0, %lo(DrawFreezeMistPuff)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rsin
     addiu $s2, $v0, 0x3E8
    mult $v0, $s2
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s0)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 10
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0x6($s0)
    mult $v0, $s2
    lhu $v1, 0x8($s4)
    ori $v0, $zero, 0x32
    sh $zero, 0xC($s0)
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B10F4
     nop
    addu $s3, $zero, $zero
.L801B123C:
    lui $a0, %hi(DrawFreezeMistPuff)
    addiu $a0, $a0, %lo(DrawFreezeMistPuff)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rsin
     addiu $s2, $v0, 0x3E8
    mult $v0, $s2
    lhu $v1, 0x4($s4)
    addu $a0, $s1, $zero
    sh $zero, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s0)
    mult $v0, $s2
    addu $a0, $s1, $zero
    lhu $v1, 0x8($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s0)
    addu $a0, $s1, $zero
    sll $v1, $v0, 6
    addu $v1, $v1, $v0
    srl $v1, $v1, 11
    sh $v1, 0xC($s0)
    jal rcos
     sh $zero, 0xE($s0)
    sll $v1, $v0, 6
    addu $v1, $v1, $v0
    srl $v1, $v1, 11
    jal func_80042DA8
     sh $v1, 0x10($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B123C
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B1384
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1384:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_freeze 801B13A8 RunFreeze
# WHAT IT DOES: Runs the whole spell.
# HOW: The stage goes to a dark blue at the start and back at the end. Frame 4 starts the snow and the sounds, 34 the block of ice with its light, 39
#      the mist, 44 the ice on the ground, 54 the breeze, and 79 the rings and the hit. Frame 94 ends it.
# Entry: nothing; the running task has the place of the target. Exit: nothing.
.section .text.RunFreeze, "ax", @progbits
.globl RunFreeze
RunFreeze:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1698
     addu $s0, $v0, $s4
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B141C
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    ori $v0, $zero, 0x80
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
.L801B141C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B1460
     nop
    lui $a0, %hi(freeze_target_place)
    addiu $a0, $a0, %lo(freeze_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x1C4
    jal PlayEffectSound
     ori $a3, $zero, 0x1C5
    lui $a0, %hi(StartFreezeSnow)
    addiu $a0, $a0, %lo(StartFreezeSnow)
    jal StartEffectTask
     nop
.L801B1460:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0x22
    bne $s1, $v0, .L801B14F0
     nop
    lui $a0, %hi(DrawFreezeIceBlock)
    addiu $a0, $a0, %lo(DrawFreezeIceBlock)
    jal StartEffectTask
     addiu $s3, $zero, -0x578
    sll $v0, $v0, 5
    addu $a1, $v0, $s4
    lui $s2, %hi(freeze_target_place)
    addiu $s2, $s2, %lo(freeze_target_place)
    lhu $v0, 0x0($s2)
    sh $s3, 0x6($a1)
    sh $v0, 0x4($a1)
    lui $v0, %hi(D_801E5F3C)
    lhu $v0, %lo(D_801E5F3C)($v0)
    nop
    sh $v0, 0x8($a1)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B14F0
     nop
    lui $a0, %hi(DrawFreezeFlash)
    addiu $a0, $a0, %lo(DrawFreezeFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x0($s2)
    addu $a1, $v0, $s4
    sh $s3, 0x6($a1)
    sh $v1, 0x4($a1)
    lui $v0, %hi(D_801E5F3C)
    lhu $v0, %lo(D_801E5F3C)($v0)
    nop
    sh $v0, 0x8($a1)
.L801B14F0:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B1518
     ori $v0, $zero, 0x2C
    lui $a0, %hi(StartFreezeBreeze)
    addiu $a0, $a0, %lo(StartFreezeBreeze)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2C
.L801B1518:
    bne $v1, $v0, .L801B1560
     ori $s1, $zero, 0x4F
    lui $a0, %hi(DrawFreezeIceBase)
    addiu $a0, $a0, %lo(DrawFreezeIceBase)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(freeze_target_place)
    lhu $a0, %lo(freeze_target_place)($a0)
    addu $a1, $v0, $v1
    sh $zero, 0x6($a1)
    sh $a0, 0x4($a1)
    lui $v0, %hi(D_801E5F3C)
    lhu $v0, %lo(D_801E5F3C)($v0)
    nop
    sh $v0, 0x8($a1)
.L801B1560:
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B15D4
     nop
    lui $a0, %hi(StartFreezeRings)
    addiu $a0, $a0, %lo(StartFreezeRings)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    lui $at, %hi(D_8016297F)
    addiu $at, $at, %lo(D_8016297F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
.L801B15D4:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x27
    bne $v1, $v0, .L801B1648
     nop
    lui $a0, %hi(StartFreezeMist)
    addiu $a0, $a0, %lo(StartFreezeMist)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    lui $at, %hi(D_8016297F)
    addiu $at, $at, %lo(D_8016297F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
.L801B1648:
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B1668
     nop
    lui $a0, %hi(freeze_target)
    lw $a0, %lo(freeze_target)($a0)
    jal ShowTargetHit
     nop
.L801B1668:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5E
    bne $v1, $v0, .L801B1688
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1688:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1698:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_freeze 801B16BC StartFreezeOnTarget
# WHAT IT DOES: Starts the spell Freeze on one target.
# HOW: The place of the target's middle part is kept for all the parts of the spell.
# Entry: the target. Exit: the target and its place in the effect's globals.
.section .text.StartFreezeOnTarget, "ax", @progbits
.globl StartFreezeOnTarget
StartFreezeOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunFreeze)
    addiu $a0, $a0, %lo(RunFreeze)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(freeze_target)
    sw $s0, %lo(freeze_target)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $s0, %hi(freeze_target_place)
    addiu $s0, $s0, %lo(freeze_target_place)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
