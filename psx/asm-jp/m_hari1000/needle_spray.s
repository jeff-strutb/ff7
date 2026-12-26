# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hari1000 801B04D8 DrawNeedleSpraySplash
# WHAT IT DOES: Draws a splash at the target where the needles hit.
# HOW: Plays the sprite frame by frame and ends after its last frame.
# Entry: nothing; in the running task valueC is the size, stepC the shift towards the camera. Exit: the packet pointer moves on.
.section .text.DrawNeedleSpraySplash, "ax", @progbits
.globl DrawNeedleSpraySplash
DrawNeedleSpraySplash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    lh $a2, 0x16($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B4514)
    addiu $v1, $v1, %lo(D_801B4514)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(needle_packet_pointer)
    lw $a3, %lo(needle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(needle_packet_pointer)
    sw $v0, %lo(needle_packet_pointer)($at)
    bne $v1, $zero, .L801B0580
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(needle_splash_frames)
    lw $v1, %lo(needle_splash_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0580
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0580:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hari1000 801B0594 SetNeedlePieceMatrix
# WHAT IT DOES: Sets the geometry processor for a sprite that faces the camera at a place, with a size and turned in the picture's plane.
# HOW: The place goes through the camera's matrix; the turn is that of an angle alone. A unit vector towards the place is worked out and not used.
# Entry: the place, the size, the angle. Exit: the matrix is set.
.section .text.SetNeedlePieceMatrix, "ax", @progbits
.globl SetNeedlePieceMatrix
SetNeedlePieceMatrix:
    addiu $sp, $sp, -0x80
    sw $s2, 0x70($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $a3, %hi(D_801B0000)
    addiu $a3, $a3, %lo(D_801B0000)
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    sw $a0, 0x38($sp)
    lw $v0, 0xC($a3)
    lw $v1, 0x10($a3)
    lw $a0, 0x14($a3)
    sw $v0, 0x3C($sp)
    sw $v1, 0x40($sp)
    sw $a0, 0x44($sp)
    lw $v0, 0x18($a3)
    lw $v1, 0x1C($a3)
    sw $v0, 0x48($sp)
    sw $v1, 0x4C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addu $s1, $a1, $zero
    jal SetRotMatrix
     addu $s3, $a2, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    addiu $s0, $sp, 0x44
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x60
    addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x50
    lui $v0, %hi(D_801B451C)
    addiu $v0, $v0, %lo(D_801B451C)
    addiu $a0, $v0, -0x4
    addiu $a1, $sp, 0x10
    sh $s1, 0x40($sp)
    sh $s1, 0x38($sp)
    sh $s1, 0x30($sp)
    jal RotMatrixYXZ
     sh $s3, 0x0($v0)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_hari1000 801B069C DrawNeedlePiece
# WHAT IT DOES: Moves and draws one piece that flies and tumbles. Nothing is known to start it.
# HOW: Turns by 128 a frame and falls, faster by 32 a frame. Shows one picture of a sprite and ends after as many frames as the sprite has.
# Entry: nothing; the running task holds the piece. Exit: the packet pointer moves on.
.section .text.DrawNeedlePiece, "ax", @progbits
.globl DrawNeedlePiece
DrawNeedlePiece:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    lh $a2, 0x1A($s0)
    jal SetNeedlePieceMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B4528)
    addiu $v1, $v1, %lo(D_801B4528)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x1C($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(needle_packet_pointer)
    lw $a3, %lo(needle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(needle_packet_pointer)
    sw $v0, %lo(needle_packet_pointer)($at)
    bne $v1, $zero, .L801B078C
     nop
    lhu $v0, 0x1A($s0)
    lhu $v1, 0xE($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v1, $v1, 0x20
    sh $v1, 0xE($s0)
    lhu $v1, 0x8($s0)
    addiu $v0, $v0, 0x80
    sh $v0, 0x1A($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    lhu $a0, 0xE($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x6($s0)
    lui $v1, %hi(D_801B4260)
    lw $v1, %lo(D_801B4260)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B078C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B078C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hari1000 801B07A0 DrawNeedleSprayNeedle
# WHAT IT DOES: Moves and draws one needle.
# HOW: Flies straight for 8 frames, then gets a random way off the target, tumbles by 128 a frame and falls, faster by 32 a frame. Of that way the
#      parts along x and z are written over by the routine that makes the whole. Gets darker from frame 18 on and ends at 26.
# Entry: nothing; in the running task stepD and valueD are the angles. Exit: the packet pointer moves on.
.section .text.DrawNeedleSprayNeedle, "ax", @progbits
.globl DrawNeedleSprayNeedle
DrawNeedleSprayNeedle:
    addiu $sp, $sp, -0x80
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lui $a2, %hi(needle_request_start)
    addiu $a2, $a2, %lo(needle_request_start)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x50($sp)
    sw $a0, 0x54($sp)
    sw $a1, 0x58($sp)
    lw $v1, 0xC($a2)
    nop
    sw $v1, 0x5C($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x1A($s2)
    addiu $a0, $sp, 0x60
    sh $v0, 0x60($sp)
    lhu $v0, 0x18($s2)
    addiu $a1, $sp, 0x10
    sh $zero, 0x64($sp)
    jal RotMatrixYXZ
     sh $v0, 0x62($sp)
    lui $a1, %hi(needle_scale)
    addiu $a1, $a1, %lo(needle_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x2($s2)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x12
    bne $v0, $zero, .L801B0898
     addiu $s0, $sp, 0x50
    ori $v0, $zero, 0x1A
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sh $v0, 0x5A($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x54($sp)
.L801B0898:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(needle_packet_pointer)
    lw $a3, %lo(needle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(needle_packet_pointer)
    sw $v0, %lo(needle_packet_pointer)($at)
    bne $v1, $zero, .L801B0A1C
     ori $v0, $zero, 0x8
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B099C
     nop
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    bgez $v0, .L801B08FC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xF
.L801B08FC:
    addu $a0, $s1, $zero
    sra $s0, $s0, 4
    sll $s0, $s0, 4
    jal rcos
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 8
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s0
    addiu $a0, $zero, -0x100
    ori $a1, $zero, 0x32
    addiu $a2, $s2, 0xC
    mflo $v0
    sra $v0, $v0, 8
    jal RandomPointOnSphere
     sh $v0, 0x10($s2)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B096C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B096C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x1A($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0990
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0990:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x18($s2)
.L801B099C:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B09C8
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0xE($s2)
    addiu $v0, $v0, 0x80
    addiu $v1, $v1, 0x20
    sh $v0, 0x1A($s2)
    sh $v1, 0xE($s2)
.L801B09C8:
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
    ori $v1, $zero, 0x1A
    bne $v0, $v1, .L801B0A1C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0A1C:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_hari1000 801B0A38 RunNeedleSpray
# WHAT IT DOES: Runs the spray of needles on one target frame by frame.
# HOW: Frame 0 starts all 30 needles on a disc that faces the target, each one further out than the last and with a random shift along z that is
#      smaller the further out it is. They need 8 frames. Frame 8 tells the battle of the hit. In frames 9 to 11 a splash shows at the target;
#      its body part and its shift are read from the one target of the action, not from this one. The task ends at 40.
# Entry: nothing; the running task has the attacker's middle as place and the target's as step. Exit: nothing.
.section .text.RunNeedleSpray, "ax", @progbits
.globl RunNeedleSpray
RunNeedleSpray:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0EDC
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0D14
     nop
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $zero, 0x10($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetRotMatrix
     sw $zero, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0xC($s3)
    lh $v0, 0x4($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0AFC
     nop
    addiu $v0, $v0, 0x7
.L801B0AFC:
    sra $v0, $v0, 3
    sh $v0, 0x20($sp)
    lh $v1, 0xE($s3)
    lh $v0, 0x6($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0B20
     nop
    addiu $v0, $v0, 0x7
.L801B0B20:
    sra $v0, $v0, 3
    sh $v0, 0x22($sp)
    lh $v1, 0x10($s3)
    lh $v0, 0x8($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0B44
     addu $s4, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B0B44:
    sra $v0, $v0, 3
    sh $v0, 0x24($sp)
    lui $s5, 0x8888
    ori $s5, $s5, 0x8889
.L801B0B54:
    lui $a0, %hi(DrawNeedleSprayNeedle)
    addiu $a0, $a0, %lo(DrawNeedleSprayNeedle)
    jal StartEffectTask
     sll $s0, $s4, 16
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    andi $s1, $v0, 0xFFF
    jal rcos
     addu $a0, $s1, $zero
    sra $s0, $s0, 16
    mult $v0, $s0
    mflo $v1
    mult $v1, $s5
    addu $a0, $s1, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 6
    jal rsin
     sh $v1, 0x18($sp)
    mult $v0, $s0
    mflo $v1
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 6
    jal func_80042BE0
     sh $v1, 0x1A($sp)
    sll $s0, $s0, 10
    mult $s0, $s5
    mfhi $a0
    addu $a0, $a0, $s0
    sra $a0, $a0, 4
    sra $s0, $s0, 31
    subu $a0, $a0, $s0
    jal rcos
     addu $s0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    mfhi $v1
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    div $zero, $s0, $v1
    bne $v1, $zero, .L801B0C40
     nop
    break 7
.L801B0C40:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0C58
     lui $at, 0x8000
    bne $s0, $at, .L801B0C58
     nop
    break 6
.L801B0C58:
    mfhi $v0
    jal func_80042BE0
     sh $v0, 0x1C($sp)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0C7C
     addiu $a0, $sp, 0x18
    lhu $v0, 0x1C($sp)
    j .L801B0C88
     nop
.L801B0C7C:
    lhu $v0, 0x1C($sp)
    nop
    subu $v0, $zero, $v0
.L801B0C88:
    addu $a1, $a0, $zero
    addiu $a2, $sp, 0x48
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x4($s3)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s3)
    lhu $v1, 0x1A($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    lhu $v1, 0x1C($sp)
    nop
    addu $v0, $v0, $v1
    addiu $v1, $s4, 0x1
    addu $s4, $v1, $zero
    sh $v0, 0x8($s2)
    lhu $v0, 0x20($sp)
    sll $v1, $v1, 16
    sh $v0, 0xC($s2)
    lhu $v0, 0x22($sp)
    sra $v1, $v1, 16
    sh $v0, 0xE($s2)
    lhu $v0, 0x24($sp)
    slti $v1, $v1, 0x1E
    sh $v0, 0x10($s2)
    lhu $a0, 0x12($sp)
    addiu $v0, $zero, -0x400
    sh $v0, 0x1A($s2)
    bne $v1, $zero, .L801B0B54
     sh $a0, 0x18($s2)
.L801B0D14:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0D30
     nop
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
.L801B0D30:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x9
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B0EB8
     nop
    lui $a0, %hi(DrawNeedleSpraySplash)
    addiu $a0, $a0, %lo(DrawNeedleSpraySplash)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $a2, $s2, 0x4
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s3)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x4DD3
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s2)
    mult $v0, $s0
    lhu $a1, 0x6($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s2)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    ori $v1, $zero, 0x3000
    sh $v1, 0x14($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    addu $a1, $a1, $v0
    sh $a1, 0x8($s2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x16($s2)
.L801B0EB8:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0EDC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0EDC:
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_hari1000 801B0FC4 StartNeedleSpray
# WHAT IT DOES: Starts the spray of needles, for every target with a pause of 4, and plays the sound.
# HOW: Starts the task that changes the packet buffer and loads the textures of needle, splash and piece first.
# Entry: the mask of the targets, the attacker. Exit: nothing.
.section .text.StartNeedleSpray, "ax", @progbits
.globl StartNeedleSpray
StartNeedleSpray:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(NeedleSprayPacketBufferTask)
    addiu $a0, $a0, %lo(NeedleSprayPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(needle_textures_1)
    addiu $a0, $a0, %lo(needle_textures_1)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(needle_textures_2)
    addiu $a0, $a0, %lo(needle_textures_2)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(needle_textures_3)
    addiu $a0, $a0, %lo(needle_textures_3)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartNeedleSprayOnTarget)
    addiu $a3, $a3, %lo(StartNeedleSprayOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x63
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
