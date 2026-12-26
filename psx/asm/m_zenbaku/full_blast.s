# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_zenbaku 801B0074 DrawFullBlastExplosion
# WHAT IT DOES: Draws one explosion.
# HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a sixteenth of the size. The loop over the places runs
#      once. It ends after 16 frames. The picture stands still while the battle is paused.
# Entry: nothing; the running task has the number of the place in valueD. Exit: the packet pointer moves on.
.section .text.DrawFullBlastExplosion, "ax", @progbits
.globl DrawFullBlastExplosion
DrawFullBlastExplosion:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801C1100)
    sh $v0, %lo(D_801C1100)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B00BC:
    lui $a0, %hi(full_blast_places)
    addiu $a0, $a0, %lo(full_blast_places)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801D9126)
    addiu $at, $at, %lo(D_801D9126)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(full_blast_explosion_request)
    addiu $a0, $a0, %lo(full_blast_explosion_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_blast_packet_pointer)
    lw $a3, %lo(full_blast_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(full_blast_packet_pointer)
    sw $v0, %lo(full_blast_packet_pointer)($at)
    slti $v0, $s0, 0xDE0
    bne $v0, $zero, .L801B012C
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B012C:
    blez $s1, .L801B00BC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B014C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B014C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0170
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0170:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_zenbaku 801B018C DrawFullBlastSmoke
# WHAT IT DOES: Draws one cloud of smoke.
# HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a sixteenth of the size. The loop over the places runs
#      once. It ends after 8 frames. The picture stands still while the battle is paused.
# Entry: nothing; the running task has the number of the place in valueD. Exit: the packet pointer moves on.
.section .text.DrawFullBlastSmoke, "ax", @progbits
.globl DrawFullBlastSmoke
DrawFullBlastSmoke:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801C110C)
    sh $v0, %lo(D_801C110C)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B01D4:
    lui $a0, %hi(full_blast_places)
    addiu $a0, $a0, %lo(full_blast_places)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801D9126)
    addiu $at, $at, %lo(D_801D9126)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(full_blast_smoke_request)
    addiu $a0, $a0, %lo(full_blast_smoke_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_blast_packet_pointer)
    lw $a3, %lo(full_blast_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(full_blast_packet_pointer)
    sw $v0, %lo(full_blast_packet_pointer)($at)
    slti $v0, $s0, 0xDE0
    bne $v0, $zero, .L801B0244
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B0244:
    blez $s1, .L801B01D4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0264
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0264:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0288
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0288:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_zenbaku 801B02A4 RunFullBlast
# WHAT IT DOES: Runs the explosions, their sounds and the hits.
# HOW: From frame 2 to 36 it starts one task for an explosion and one for smoke in each frame, and sets one or two random places with random sizes
#      behind the number each task gets. As a task draws only one place, the second one is left out. The places are 444 and are used in a ring. The
#      sound plays in every second frame. On frame 44 all targets show their hit. Ends on frame 52. Halts while the battle is paused.
# Entry: nothing; the running task has the middle of the field in place, half its width in stepX, its width in stepY, how far its middle is moved
#      down in stepZ, its height in valueB and the size of the pictures in valueC. Exit: the next free place is kept.
.section .text.RunFullBlast, "ax", @progbits
.globl RunFullBlast
RunFullBlast:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B0778
     sw $s0, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x23
    beq $v0, $zero, .L801B0708
     nop
    lui $a0, %hi(DrawFullBlastExplosion)
    addiu $a0, $a0, %lo(DrawFullBlastExplosion)
    lui $s3, %hi(full_blast_next_place)
    lw $s3, %lo(full_blast_next_place)($s3)
    jal StartEffectTask
     addu $s2, $zero, $zero
    lui $a0, 0xB60B
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    sh $s3, 0x18($v0)
    lh $v1, 0x14($s0)
    ori $a0, $a0, 0x60B7
    sll $v1, $v1, 12
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 7
    sra $v1, $v1, 31
    jal func_80042DA8
     subu $s6, $v0, $v1
    andi $v0, $v0, 0x1
    addiu $s5, $v0, 0x1
    beq $s5, $zero, .L801B04F0
     nop
    sll $s1, $s3, 3
.L801B0368:
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    jal func_80042DA8
     addiu $s4, $v0, 0x800
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B03BC
     nop
    break 7
.L801B03BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03D4
     lui $at, 0x8000
    bne $v0, $at, .L801B03D4
     nop
    break 6
.L801B03D4:
    mfhi $a0
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(full_blast_places)
    addiu $at, $at, %lo(full_blast_places)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0x12($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0418
     nop
    break 7
.L801B0418:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0430
     lui $at, 0x8000
    bne $v0, $at, .L801B0430
     nop
    break 6
.L801B0430:
    mfhi $a0
    lhu $v0, 0x6($s0)
    lhu $v1, 0x10($s0)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D9122)
    addiu $at, $at, %lo(D_801D9122)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0474
     nop
    break 7
.L801B0474:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B048C
     lui $at, 0x8000
    bne $v0, $at, .L801B048C
     nop
    break 6
.L801B048C:
    mfhi $a1
    mult $s6, $s4
    lhu $a0, 0xC($s0)
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9126)
    addiu $at, $at, %lo(D_801D9126)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x1BC
    addu $v1, $v1, $a1
    subu $v1, $v1, $a0
    lui $at, %hi(D_801D9124)
    addiu $at, $at, %lo(D_801D9124)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    bne $v0, $zero, .L801B04E0
     addiu $s1, $s1, 0x8
    addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L801B04E0:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B0368
     nop
.L801B04F0:
    lui $a0, %hi(DrawFullBlastSmoke)
    addiu $a0, $a0, %lo(DrawFullBlastSmoke)
    jal StartEffectTask
     addu $s2, $zero, $zero
    lui $a0, 0x51EB
    sll $v0, $v0, 5
    lui $at, %hi(D_80162990)
    addiu $at, $at, %lo(D_80162990)
    addu $at, $at, $v0
    sh $s3, 0x0($at)
    lh $v1, 0x14($s0)
    ori $a0, $a0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    jal func_80042DA8
     subu $s6, $v0, $v1
    andi $v0, $v0, 0x1
    addiu $s5, $v0, 0x1
    beq $s5, $zero, .L801B06D8
     nop
    sll $s1, $s3, 3
.L801B0550:
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal func_80042DA8
     addiu $s4, $v0, 0x700
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05A4
     nop
    break 7
.L801B05A4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05BC
     lui $at, 0x8000
    bne $v0, $at, .L801B05BC
     nop
    break 6
.L801B05BC:
    mfhi $a0
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(full_blast_places)
    addiu $at, $at, %lo(full_blast_places)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0x12($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0600
     nop
    break 7
.L801B0600:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0618
     lui $at, 0x8000
    bne $v0, $at, .L801B0618
     nop
    break 6
.L801B0618:
    mfhi $a0
    lhu $v0, 0x6($s0)
    lhu $v1, 0x10($s0)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D9122)
    addiu $at, $at, %lo(D_801D9122)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B065C
     nop
    break 7
.L801B065C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0674
     lui $at, 0x8000
    bne $v0, $at, .L801B0674
     nop
    break 6
.L801B0674:
    mfhi $a1
    mult $s6, $s4
    lhu $a0, 0xC($s0)
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9126)
    addiu $at, $at, %lo(D_801D9126)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x1BC
    addu $v1, $v1, $a1
    subu $v1, $v1, $a0
    lui $at, %hi(D_801D9124)
    addiu $at, $at, %lo(D_801D9124)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    bne $v0, $zero, .L801B06C8
     addiu $s1, $s1, 0x8
    addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L801B06C8:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B0550
     nop
.L801B06D8:
    lhu $v0, 0x2($s0)
    lui $at, %hi(full_blast_next_place)
    sw $s3, %lo(full_blast_next_place)($at)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0708
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x7C
.L801B0708:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2C
    bne $v1, $v0, .L801B0750
     nop
    addu $s2, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0720:
    lui $v1, %hi(full_blast_targets)
    lw $v1, %lo(full_blast_targets)($v1)
    sllv $v0, $s1, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0740
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B0740:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B0720
     nop
.L801B0750:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x34
    bne $v0, $zero, .L801B0768
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0768:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0778:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_zenbaku 801B07A4 PrepareFullBlast
# WHAT IT DOES: Works out the field of the explosions and starts the task that runs them.
# HOW: The field is 4928 units wide and deep, with the middle of the targets in its middle, and 2016 units high from the ground up. Ends at once.
# Entry: nothing; the targets are kept. Exit: the new task holds the middle of the field, its half and full width, its height and the size of the
#      pictures.
.section .text.PrepareFullBlast, "ax", @progbits
.globl PrepareFullBlast
PrepareFullBlast:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunFullBlast)
    addiu $a0, $a0, %lo(RunFullBlast)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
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
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(full_blast_targets)
    lw $a0, %lo(full_blast_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x540
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x9A0
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1340
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0x380
    sh $v1, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    sh $v0, 0x10($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x12($s0)
    sll $a0, $a0, 1
    sh $a0, 0x10($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
