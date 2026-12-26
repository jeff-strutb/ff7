# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_korosi 801B048C DrawKorosiGlow
# WHAT IT DOES: Draws the glow in the middle of the target.
# HOW: A sprite that faces the camera and stands a quarter of its size nearer to it. Its light comes in 6 frames, stays, and goes from frame 17
#      on. A command in front of it sets how it is mixed with the picture. When the glow lies behind the camera that command is left
#      out, and the sprite is then written to an address that was never set.
# Entry: nothing; the running task has the place and, in step.vx, the size. Exit: the effect's packet pointer moves on.
.section .text.DrawKorosiGlow, "ax", @progbits
.globl DrawKorosiGlow
DrawKorosiGlow:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L801B04F8
     sll $v0, $v1, 4
    slti $v0, $v1, 0x11
    bne $v0, $zero, .L801B04F4
     addiu $v0, $v1, -0x11
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x60
    j .L801B04F8
     subu $v0, $v0, $v1
.L801B04F4:
    ori $v0, $zero, 0x60
.L801B04F8:
    lui $s3, %hi(D_801D11BC)
    addiu $s3, $s3, %lo(D_801D11BC)
    lui $at, %hi(D_801D11BE)
    sb $v0, %lo(D_801D11BE)($at)
    lui $at, %hi(D_801D11BD)
    sb $v0, %lo(D_801D11BD)($at)
    sb $v0, 0x0($s3)
    lhu $a2, 0xC($s2)
    addiu $a0, $s2, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addu $s1, $v0, $zero
    lw $v0, 0x1C($s1)
    nop
    blez $v0, .L801B05C4
     ori $a2, $zero, 0x1
    addu $a1, $zero, $zero
    lui $s0, %hi(korosi_packet_pointer)
    lw $s0, %lo(korosi_packet_pointer)($s0)
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lw $v0, 0x1C($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x1C($s1)
    and $a0, $s0, $a0
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0xC
    and $v1, $v1, $a2
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
.L801B05C4:
    addiu $a0, $s3, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $s0, $zero
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(korosi_packet_pointer)
    sw $v0, %lo(korosi_packet_pointer)($at)
    slti $v1, $v1, 0x19
    bne $v1, $zero, .L801B05FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B05FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0620
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0620:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_korosi 801B070C RunKorosi
# WHAT IT DOES: Runs the attack.
# HOW: The frames 2, 6 and 9 start a flash each, in one of three fixed directions from the target's middle and at any distance between half and
#      all of its radius. The directions lie in a plane that the first of them turns to the camera. Frame 12 starts the glow, frame 35 shows
#      the hit, and the attack ends at frame 40. The frames 2, 12 and 35 have a sound. It stands still while the battle is paused.
# Entry: nothing; the running task has the target's place and measures. Exit: nothing.
.section .text.RunKorosi, "ax", @progbits
.globl RunKorosi
RunKorosi:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x58
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    bne $v0, $zero, .L801B0A98
     sw $s0, 0x48($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B0760
     ori $v0, $zero, 0x6
    beq $v1, $v0, .L801B0760
     ori $v0, $zero, 0x9
    bne $v1, $v0, .L801B0988
     ori $v0, $zero, 0x2
.L801B0760:
    lui $v0, %hi(korosi_turn_wanted)
    lw $v0, %lo(korosi_turn_wanted)($v0)
    nop
    beq $v0, $zero, .L801B07E0
     addiu $a0, $sp, 0x10
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s1)
    addiu $s0, $sp, 0x20
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    lh $v1, 0x8($s1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lui $a0, %hi(korosi_front)
    addiu $a0, $a0, %lo(korosi_front)
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x30
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    lui $a1, %hi(korosi_camera_turn)
    addiu $a1, $a1, %lo(korosi_camera_turn)
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lui $at, %hi(korosi_turn_wanted)
    sw $zero, %lo(korosi_turn_wanted)($at)
.L801B07E0:
    lui $a0, %hi(DrawKorosiStrike)
    addiu $a0, $a0, %lo(DrawKorosiStrike)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    lhu $v1, 0xC($s1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0848
     nop
    break 7
.L801B0848:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0860
     lui $at, 0x8000
    bne $v0, $at, .L801B0860
     nop
    break 6
.L801B0860:
    mfhi $a0
    lh $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(korosi_flash_ways)
    addiu $at, $at, %lo(korosi_flash_ways)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $a0, $a0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x40($sp)
    lh $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_801D118C)
    addiu $at, $at, %lo(D_801D118C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $a0, $v0
    addiu $a1, $sp, 0x40
    addu $a2, $a1, $zero
    sh $zero, 0x44($sp)
    lui $a0, %hi(korosi_camera_turn)
    addiu $a0, $a0, %lo(korosi_camera_turn)
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x42($sp)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x42($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x44($sp)
    nop
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $a0, $v0, $zero
    bgez $a0, .L801B092C
     addu $a1, $a0, $zero
    addiu $a1, $a0, 0x7FF
.L801B092C:
    lui $v0, 0x5D9F
    lh $v1, 0xC($s1)
    ori $v0, $v0, 0x7391
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v0, $a1, 11
    sll $v0, $v0, 11
    subu $v0, $a0, $v0
    addiu $a0, $v0, 0xA00
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    mult $v0, $a0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    lhu $v0, 0x14($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s1)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2
.L801B0988:
    bne $v1, $v0, .L801B09A8
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A5
.L801B09A8:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0A40
     ori $v0, $zero, 0x23
    lui $a0, %hi(DrawKorosiGlow)
    addiu $a0, $a0, %lo(DrawKorosiGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x51EB
    lh $v1, 0xC($s1)
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a0, $s1, 0x4
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    subu $v0, $v0, $v1
    jal GetSoundPan
     sh $v0, 0xC($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A4
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x23
.L801B0A40:
    bne $v1, $v0, .L801B0A70
     nop
    lui $a0, %hi(korosi_target)
    lw $a0, %lo(korosi_target)($a0)
    jal ShowTargetHit
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A8
.L801B0A70:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B0A88
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A88:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0A98:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_korosi 801B0AB0 PlaceKorosi
# WHAT IT DOES: Sets the attack up and ends its own task.
# HOW: Starts the task that runs the attack and works out its measures from the size of the target's body, which is limited to 1266. Brings the
#      three directions of the flashes to the length 1.
# Entry: nothing; the target's number is in a global. Exit: nothing.
.section .text.PlaceKorosi, "ax", @progbits
.globl PlaceKorosi
PlaceKorosi:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunKorosi)
    addiu $a0, $a0, %lo(RunKorosi)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $a0, %hi(korosi_target)
    lw $a0, %lo(korosi_target)($a0)
    addu $s1, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $a0, %hi(korosi_target)
    lw $a0, %lo(korosi_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B0B90
     addu $s2, $zero, $zero
    ori $v1, $zero, 0x4F2
.L801B0B90:
    lhu $v0, 0x6($s1)
    lui $s0, %hi(korosi_flash_ways)
    addiu $s0, $s0, %lo(korosi_flash_ways)
    sh $v1, 0xC($s1)
    sll $v1, $v1, 1
    sh $v1, 0xE($s1)
    sh $zero, 0x14($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0x10($s1)
    sll $v0, $v0, 1
    sh $v0, 0x12($s1)
.L801B0BC4:
    addu $a0, $s0, $zero
    jal func_8003A08C
     addu $a1, $s0, $zero
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B0BC4
     addiu $s0, $s0, 0x10
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_korosi 801B0BFC StartKorosiTasks
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, takes the first of the targets and starts the task that
#      sets the attack up.
# Entry: the targets as bits. Exit: the target's number is in a global, and another says that the flashes are not turned to the camera yet.
.section .text.StartKorosiTasks, "ax", @progbits
.globl StartKorosiTasks
StartKorosiTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(KorosiPacketBufferTask)
    addiu $a0, $a0, %lo(KorosiPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(korosi_textures)
    addiu $a0, $a0, %lo(korosi_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(korosi_packet_task)
    sw $v0, %lo(korosi_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0C5C:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0C7C
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0C7C
     nop
    lui $at, %hi(korosi_target)
    sw $v1, %lo(korosi_target)($at)
.L801B0C7C:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0C5C
     srav $v0, $s0, $v1
    lui $a0, %hi(PlaceKorosi)
    addiu $a0, $a0, %lo(PlaceKorosi)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(korosi_turn_wanted)
    sw $v0, %lo(korosi_turn_wanted)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
