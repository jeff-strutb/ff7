# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debucho 801B0040 StartFatChocoboSummon
# WHAT IT DOES: Calls StartFatChocoboScene, which starts the summon.
# HOW: Hands the data of the summon back to the battle.
# Entry and exit: those of what it calls.
.section .text.StartFatChocoboSummon, "ax", @progbits
.globl StartFatChocoboSummon
StartFatChocoboSummon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFatChocoboScene
     nop
    lui $v0, %hi(fat_chocobo_data)
    addiu $v0, $v0, %lo(fat_chocobo_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_debucho 801B0184 ReadFatChocoboCameraFrames
# WHAT IT DOES: Reads the next number of a script.
# HOW: A number below zero stands for a variable, whose value is given in its place.
# Entry: where the script's place is kept. Exit: the number; the place moves on.
.section .text.ReadFatChocoboCameraFrames, "ax", @progbits
.globl ReadFatChocoboCameraFrames
ReadFatChocoboCameraFrames:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v1, 0x0($v1)
    nop
    bgez $v1, .L801B01B8
     nop
    lui $v0, %hi(fat_chocobo_script_numbers)
    addiu $v0, $v0, %lo(fat_chocobo_script_numbers)
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lh $v1, 0x0($v0)
.L801B01B8:
    jr $ra
     addu $v0, $v1, $zero

# @routine m_debucho 801B01C0 RunFatChocoboCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a sine, or at a changing distance from the other point. The places
#      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
#      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunFatChocoboCamera, "ax", @progbits
.globl RunFatChocoboCamera
RunFatChocoboCamera:
    addiu $sp, $sp, -0x130
    sw $s2, 0x120($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s4, 0x128($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x11C($sp)
    sw $s0, 0x118($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(D_1F800004)
    sw $ra, 0x12C($sp)
    bne $v0, $zero, .L801B0DD8
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0AC4
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801C4254)
    sh $v0, %lo(D_801C4254)($at)
    lui $at, %hi(D_801C427C)
    sh $v0, %lo(D_801C427C)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801C424A)
    sh $zero, %lo(D_801C424A)($at)
    lui $at, %hi(D_801C4272)
    sh $zero, %lo(D_801C4272)($at)
    j .L801B0AC4
     sh $v0, 0x2($s0)
.L801B0250:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0294
     nop
    lui $v0, %hi(fat_chocobo_camera_eye)
    addiu $v0, $v0, %lo(fat_chocobo_camera_eye)
    lui $at, %hi(fat_chocobo_camera_point)
    sw $v0, %lo(fat_chocobo_camera_point)($at)
    lui $v0, %hi(fat_chocobo_camera_target)
    addiu $v0, $v0, %lo(fat_chocobo_camera_target)
    j .L801B02AC
     nop
.L801B0294:
    lui $v0, %hi(fat_chocobo_camera_target)
    addiu $v0, $v0, %lo(fat_chocobo_camera_target)
    lui $at, %hi(fat_chocobo_camera_point)
    sw $v0, %lo(fat_chocobo_camera_point)($at)
    lui $v0, %hi(fat_chocobo_camera_eye)
    addiu $v0, $v0, %lo(fat_chocobo_camera_eye)
.L801B02AC:
    lui $at, %hi(fat_chocobo_camera_other)
    sw $v0, %lo(fat_chocobo_camera_other)($at)
    lui $v0, %hi(fat_chocobo_camera_point)
    lw $v0, %lo(fat_chocobo_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801B0AB8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B02F4:
    lw $v1, 0xC($s0)
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x12($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    j .L801B0AC4
     sh $v0, 0x14($a0)
.L801B034C:
    jal ReadFatChocoboCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(fat_chocobo_camera_point)
    lw $a1, %lo(fat_chocobo_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0394
     nop
    break 7
.L801B0394:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03AC
     lui $at, 0x8000
    bne $v0, $at, .L801B03AC
     nop
    break 6
.L801B03AC:
    mflo $v0
    nop
    sh $v0, 0x20($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x12($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B03E8
     nop
    break 7
.L801B03E8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0400
     lui $at, 0x8000
    bne $v0, $at, .L801B0400
     nop
    break 6
.L801B0400:
    mflo $v0
    nop
    sh $v0, 0x22($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x14($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B043C
     nop
    break 7
.L801B043C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0454
     lui $at, 0x8000
    bne $v0, $at, .L801B0454
     nop
    break 6
.L801B0454:
    mflo $v0
    j .L801B0AC4
     sh $v0, 0x24($a1)
.L801B0460:
    lui $a0, %hi(fat_chocobo_camera_other)
    lw $a0, %lo(fat_chocobo_camera_other)($a0)
    lui $a2, %hi(fat_chocobo_camera_point)
    lw $a2, %lo(fat_chocobo_camera_point)($a2)
    lhu $v0, 0x10($a0)
    lhu $v1, 0x10($a2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lh $v0, 0x0($s1)
    nop
    mult $v0, $v0
    lhu $v1, 0x12($a2)
    lhu $v0, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x2($s1)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x14($a0)
    lhu $v0, 0x14($a2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s1)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(fat_chocobo_camera_point)
    lw $v1, %lo(fat_chocobo_camera_point)($v1)
    nop
    sw $v0, 0x4($v1)
    lwl $v0, 0x13($v1)
    lwr $v0, 0x10($v1)
    lwl $a1, 0x17($v1)
    lwr $a1, 0x14($v1)
    swl $v0, 0x1B($v1)
    swr $v0, 0x18($v1)
    swl $a1, 0x1F($v1)
    swr $a1, 0x1C($v1)
    jal ReadFatChocoboCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(fat_chocobo_camera_point)
    lw $a1, %lo(fat_chocobo_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s1)
    lh $v0, 0x0($s1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05A8
     nop
    break 7
.L801B05A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05C0
     lui $at, 0x8000
    bne $v0, $at, .L801B05C0
     nop
    break 6
.L801B05C0:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05F0
     nop
    break 7
.L801B05F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0608
     lui $at, 0x8000
    bne $v0, $at, .L801B0608
     nop
    break 6
.L801B0608:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0638
     nop
    break 7
.L801B0638:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0650
     lui $at, 0x8000
    bne $v0, $at, .L801B0650
     nop
    break 6
.L801B0650:
    mflo $v0
    lui $a0, %hi(fat_chocobo_camera_other)
    lw $a0, %lo(fat_chocobo_camera_other)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B06D0
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B06EC
     addu $v0, $v0, $v1
.L801B06D0:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B06EC:
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lh $v0, 0x0($s1)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s2)
    lhu $v0, 0x2($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x2($s1)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x4($s1)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s1)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0798
     nop
    break 7
.L801B0798:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B07B0
     lui $at, 0x8000
    bne $v0, $at, .L801B07B0
     nop
    break 6
.L801B07B0:
    mflo $v0
    j .L801B0AC4
     sw $v0, 0x8($a0)
.L801B07BC:
    jal ReadFatChocoboCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(fat_chocobo_camera_point)
    lw $a1, %lo(fat_chocobo_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lh $v1, 0x20($a1)
    lh $v0, 0x2($a1)
    nop
    mult $v1, $v0
    mflo $a0
    mult $v0, $v0
    lh $v1, 0x0($s1)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0878
     nop
    break 7
.L801B0878:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0890
     lui $at, 0x8000
    bne $v1, $at, .L801B0890
     nop
    break 6
.L801B0890:
    mflo $v1
    lh $a0, 0x22($a1)
    lh $v0, 0x2($a1)
    nop
    mult $a0, $v0
    mflo $a0
    mult $v0, $v0
    sh $v1, 0x18($a1)
    lhu $v0, 0x2($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B08D8
     nop
    break 7
.L801B08D8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08F0
     lui $at, 0x8000
    bne $v0, $at, .L801B08F0
     nop
    break 6
.L801B08F0:
    mflo $v0
    lh $a0, 0x24($a1)
    lh $v1, 0x2($a1)
    nop
    mult $a0, $v1
    mflo $a0
    mult $v1, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0938
     nop
    break 7
.L801B0938:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0950
     lui $at, 0x8000
    bne $v0, $at, .L801B0950
     nop
    break 6
.L801B0950:
    mflo $v0
    j .L801B0AC4
     sh $v0, 0x1C($a1)
.L801B095C:
    jal ReadFatChocoboCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B098C
     nop
    break 7
.L801B098C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B09A4
     lui $at, 0x8000
    bne $v1, $at, .L801B09A4
     nop
    break 6
.L801B09A4:
    mflo $v1
    lhu $a1, 0x12($a0)
    lhu $a2, 0x14($a0)
    lhu $v0, 0x10($a0)
    sw $zero, 0x4($a0)
    sh $a1, 0x1A($a0)
    sh $a2, 0x1C($a0)
    sh $v0, 0x18($a0)
    sw $v1, 0x8($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x22($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    j .L801B0AC4
     sh $v0, 0x24($a0)
.L801B0A38:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(fat_chocobo_camera_point)
    lw $v1, %lo(fat_chocobo_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0A6C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0A6C:
    lw $a0, 0xC($s0)
    lui $v1, %hi(fat_chocobo_camera_point)
    lw $v1, %lo(fat_chocobo_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B0AC4
     sh $v0, 0xE($v1)
.L801B0A8C:
    lui $v1, %hi(fat_chocobo_camera_point)
    lw $v1, %lo(fat_chocobo_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B0AC4
     sh $v0, 0xC($v1)
.L801B0AA0:
    jal ReadFatChocoboCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(fat_chocobo_camera_point)
    lw $v1, %lo(fat_chocobo_camera_point)($v1)
    j .L801B0AC4
     sh $v0, 0x2($v1)
.L801B0AB8:
    addiu $v0, $zero, -0x1
    j .L801B11B8
     sh $v0, 0x0($s0)
.L801B0AC4:
    lui $v0, %hi(D_801C424A)
    lh $v0, %lo(D_801C424A)($v0)
    nop
    beq $v0, $zero, .L801B0250
     nop
    lui $v0, %hi(D_801C4272)
    lh $v0, %lo(D_801C4272)($v0)
    nop
    beq $v0, $zero, .L801B0250
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(fat_chocobo_camera_eye)
    addiu $v0, $v0, %lo(fat_chocobo_camera_eye)
    lui $at, %hi(fat_chocobo_camera_point)
    sw $v0, %lo(fat_chocobo_camera_point)($at)
    lui $v0, %hi(fat_chocobo_camera_target)
    addiu $v0, $v0, %lo(fat_chocobo_camera_target)
    lui $at, %hi(fat_chocobo_camera_other)
    sw $v0, %lo(fat_chocobo_camera_other)($at)
.L801B0B10:
    lui $v0, %hi(fat_chocobo_camera_point)
    lw $v0, %lo(fat_chocobo_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0D98
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0B4C:
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    nop
    lhu $v0, 0x20($a0)
    lhu $v1, 0x18($a0)
    lhu $a1, 0x1A($a0)
    lhu $a2, 0x1C($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lhu $v0, 0x22($a0)
    lhu $v1, 0x24($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x22($a0)
    sh $v1, 0x24($a0)
.L801B0B88:
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    nop
    lhu $v0, 0x10($a0)
    lhu $v1, 0x20($a0)
    lhu $a1, 0x22($a0)
    lhu $a2, 0x24($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x14($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    j .L801B0D94
     sh $v0, 0x12($a0)
.L801B0BC4:
    lui $a1, %hi(fat_chocobo_camera_point)
    lw $a1, %lo(fat_chocobo_camera_point)($a1)
    nop
    lhu $v0, 0x18($a1)
    lhu $v1, 0x20($a1)
    lhu $a0, 0x22($a1)
    lhu $a2, 0x24($a1)
    addu $v0, $v0, $v1
    sh $v0, 0x18($a1)
    lhu $v0, 0x1A($a1)
    lhu $v1, 0x1C($a1)
    addu $v0, $v0, $a0
    sh $v0, 0x1A($a1)
    lw $v0, 0x4($a1)
    addu $v1, $v1, $a2
    sh $v1, 0x1C($a1)
    lw $v1, 0x8($a1)
    lui $a2, %hi(fat_chocobo_camera_other)
    lw $a2, %lo(fat_chocobo_camera_other)($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x10($a2)
    lh $v1, 0x18($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s4)
    lh $v0, 0x12($a2)
    lh $v1, 0x1A($a1)
    addu $a0, $s4, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s4)
    lh $v0, 0x14($a2)
    lh $v1, 0x1C($a1)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s4)
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(fat_chocobo_camera_other)
    lw $a1, %lo(fat_chocobo_camera_other)($a1)
    nop
    lhu $v1, 0x10($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lhu $v0, 0x2($s1)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x12($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lhu $v0, 0x4($s1)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x14($a1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B0D94
     subu $v1, $v1, $v0
.L801B0CE0:
    lui $v0, %hi(fat_chocobo_camera_point)
    lw $v0, %lo(fat_chocobo_camera_point)($v0)
    nop
    lw $v1, 0x4($v0)
    lw $a0, 0x8($v0)
    nop
    addu $v1, $v1, $a0
    addu $a2, $v1, $zero
    addu $a0, $a2, $zero
    bgez $a2, .L801B0D10
     sw $a2, 0x4($v0)
    addiu $a0, $a2, 0x3
.L801B0D10:
    jal rsin
     sra $a0, $a0, 2
    bgez $v0, .L801B0D24
     nop
    addiu $v0, $v0, 0x3
.L801B0D24:
    jal rsin
     sra $a0, $v0, 2
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    nop
    lh $v1, 0x20($a0)
    addu $a2, $v0, $zero
    mult $v1, $a2
    mflo $v1
    lh $v0, 0x22($a0)
    nop
    mult $v0, $a2
    mflo $a1
    lh $v0, 0x24($a0)
    nop
    mult $v0, $a2
    sra $v1, $v1, 12
    lhu $v0, 0x18($a0)
    sra $a1, $a1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x1A($a0)
    lhu $v1, 0x1C($a0)
    addu $v0, $v0, $a1
    sh $v0, 0x12($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
.L801B0D94:
    sh $v1, 0x14($a0)
.L801B0D98:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(fat_chocobo_camera_point)
    lw $a0, %lo(fat_chocobo_camera_point)($a0)
    lui $v0, %hi(fat_chocobo_camera_target)
    addiu $v0, $v0, %lo(fat_chocobo_camera_target)
    lui $at, %hi(fat_chocobo_camera_point)
    sw $v0, %lo(fat_chocobo_camera_point)($at)
    lui $v0, %hi(fat_chocobo_camera_eye)
    addiu $v0, $v0, %lo(fat_chocobo_camera_eye)
    lui $at, %hi(fat_chocobo_camera_other)
    sw $v0, %lo(fat_chocobo_camera_other)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0B10
     sh $v1, 0x2($a0)
.L801B0DD8:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1130
     ori $v0, $zero, 0x8
    lui $s2, %hi(fat_chocobo_camera_eye)
    addiu $s2, $s2, %lo(fat_chocobo_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B0F9C
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801C4254)
    lh $v0, %lo(D_801C4254)($v0)
    nop
    bne $v0, $s3, .L801B0E60
     addiu $a0, $s2, 0x10
    addu $a1, $s4, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_80158D02)
    sh $v1, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $a0, %lo(D_80158D04)($at)
    j .L801B0F9C
     nop
.L801B0E60:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C4256)
    lh $a1, %lo(D_801C4256)($a1)
    nop
    beq $a1, $s3, .L801B0E94
     nop
    lui $a0, %hi(D_801C4254)
    lh $a0, %lo(D_801C4254)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B0F44
     nop
.L801B0E94:
    lui $a0, %hi(D_801C4254)
    lh $a0, %lo(D_801C4254)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C4254)
    lh $a0, %lo(D_801C4254)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C4254)
    lh $a0, %lo(D_801C4254)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B0F44:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s1)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_80158D02)
    sh $v0, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $v1, %lo(D_80158D04)($at)
    lw $a0, 0x10($s0)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
.L801B0F9C:
    lui $a0, %hi(fat_chocobo_camera_target)
    addiu $a0, $a0, %lo(fat_chocobo_camera_target)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L801B11B8
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801C427C)
    lh $v0, %lo(D_801C427C)($v0)
    nop
    bne $v0, $s0, .L801B1000
     addu $a1, $s4, $zero
    addiu $a0, $a0, 0x10
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801031EA)
    sh $v1, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $a0, %lo(D_801031EC)($at)
    j .L801B11B8
     nop
.L801B1000:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C427E)
    lh $a1, %lo(D_801C427E)($a1)
    nop
    beq $a1, $s0, .L801B1038
     nop
    lui $a0, %hi(D_801C427C)
    lh $a0, %lo(D_801C427C)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B10E8
     nop
.L801B1038:
    lui $a0, %hi(D_801C427C)
    lh $a0, %lo(D_801C427C)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C427C)
    lh $a0, %lo(D_801C427C)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C427C)
    lh $a0, %lo(D_801C427C)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B10E8:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s1)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801031EA)
    sh $v0, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $v1, %lo(D_801031EC)($at)
    j .L801B11B8
     nop
.L801B1130:
    lui $v0, %hi(fat_chocobo_camera_eye)
    lh $v0, %lo(fat_chocobo_camera_eye)($v0)
    ori $a2, $zero, 0x8
    beq $v0, $a2, .L801B1174
     nop
    lui $a1, %hi(D_801C4258)
    addiu $a1, $a1, %lo(D_801C4258)
    lui $a0, %hi(camera_eye)
    addiu $a0, $a0, %lo(camera_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B1174:
    lui $v0, %hi(fat_chocobo_camera_target)
    lh $v0, %lo(fat_chocobo_camera_target)($v0)
    nop
    beq $v0, $a2, .L801B11B8
     nop
    lui $a1, %hi(D_801C4280)
    addiu $a1, $a1, %lo(D_801C4280)
    lui $a0, %hi(camera_target)
    addiu $a0, $a0, %lo(camera_target)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B11B8:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_debucho 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0AA0
    .word .L801B02F4
    .word .L801B034C
    .word .L801B0460
    .word .L801B07BC
    .word .L801B095C
    .word .L801B0A38
    .word .L801B0A8C
    .word .L801B0AA0

# @table m_debucho 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B0D98
    .word .L801B0D98
    .word .L801B0B88
    .word .L801B0BC4
    .word .L801B0B4C
    .word .L801B0CE0

# @routine m_debucho 801B11DC StartFatChocoboCamera
# WHAT IT DOES: Starts the task that runs a camera script.
# HOW: Takes a free task and gives it what the script needs.
# Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
.section .text.StartFatChocoboCamera, "ax", @progbits
.globl StartFatChocoboCamera
StartFatChocoboCamera:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunFatChocoboCamera)
    addiu $a0, $a0, %lo(RunFatChocoboCamera)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sw $s0, 0xC($v0)
    sw $s1, 0x10($v0)
    sh $s2, 0x14($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
