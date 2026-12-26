# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800AF9AC ResetWorldFadeLayers
# WHAT IT DOES: Makes the three layers for both picture buffers and sets the picture dark.
# HOW: The first is a rectangle over the whole screen that is taken from the picture. The others are the textures at
#      384,256 and 448,256 and are added to it; they are off. The most they reach is 255, 128 and 128.
# Entry: nothing. Exit: the layers are ready.
.section .text.ResetWorldFadeLayers, "ax", @progbits
.globl ResetWorldFadeLayers
ResetWorldFadeLayers:
    addiu $sp, $sp, -0x40
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    sw $fp, 0x38($sp)
    ori $fp, $zero, 0x140
    sw $s7, 0x34($sp)
    ori $s7, $zero, 0xF0
    sw $s6, 0x30($sp)
    ori $s6, $zero, 0x1
    sw $s5, 0x2C($sp)
    ori $s5, $zero, 0x2
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    lui $t0, %hi(D_8010B3A0)
    addiu $t0, $t0, %lo(D_8010B3A0)
    sw $s3, 0x24($sp)
    addiu $s3, $t0, 0x14
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_8010B3A0)
    addiu $s2, $s2, %lo(D_8010B3A0)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x3C($sp)
.L800AFA08:
    lui $v0, %hi(fade_layer_sprites)
    addiu $v0, $v0, %lo(fade_layer_sprites)
    addu $v0, $s0, $v0
    ori $v1, $zero, 0x3
    sh $zero, 0xA($v0)
    lui $at, %hi(D_8010B394)
    addiu $at, $at, %lo(D_8010B394)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    sb $v1, 0x3($v0)
    ori $v1, $zero, 0x62
    sh $fp, 0xC($v0)
    sh $s7, 0xE($v0)
    jal GetGraphType
     sb $v1, 0x7($v0)
    beq $v0, $s6, .L800AFA60
     ori $a3, $zero, 0x100
    jal GetGraphType
     nop
    bne $v0, $s5, .L800AFA60
     ori $a3, $zero, 0x40
    ori $a3, $zero, 0x100
.L800AFA60:
    lui $a0, %hi(fade_layer_modes)
    addiu $a0, $a0, %lo(fade_layer_modes)
    addu $a0, $s1, $a0
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $t0, $zero, 0x4
    ori $a0, $zero, 0x66
    sb $t0, 0x3($s2)
    lui $t0, %hi(D_8010B3A0)
    addiu $t0, $t0, %lo(D_8010B3A0)
    addiu $v1, $t0, -0x14
    addu $v1, $s0, $v1
    ori $v0, $zero, 0x780E
    sb $a0, 0x7($s2)
    sh $zero, 0x1E($v1)
    lui $at, %hi(D_8010B3A8)
    addiu $at, $at, %lo(D_8010B3A8)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    sb $zero, 0x21($v1)
    lui $at, %hi(D_8010B3AC)
    addiu $at, $at, %lo(D_8010B3AC)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8010B3AE)
    addiu $at, $at, %lo(D_8010B3AE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_8010B3B0)
    addiu $at, $at, %lo(D_8010B3B0)
    addu $at, $at, $s0
    sh $fp, 0x0($at)
    lui $at, %hi(D_8010B3B2)
    addiu $at, $at, %lo(D_8010B3B2)
    addu $at, $at, $s0
    sh $s7, 0x0($at)
    ori $t0, $zero, 0x4
    ori $v0, $zero, 0x780F
    sb $t0, 0x3($s3)
    sb $a0, 0x7($s3)
    sh $zero, 0x32($v1)
    lui $at, %hi(D_8010B3BC)
    addiu $at, $at, %lo(D_8010B3BC)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    sb $zero, 0x35($v1)
    lui $at, %hi(D_8010B3C0)
    addiu $at, $at, %lo(D_8010B3C0)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8010B3C2)
    addiu $at, $at, %lo(D_8010B3C2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_8010B3C4)
    addiu $at, $at, %lo(D_8010B3C4)
    addu $at, $at, $s0
    sh $fp, 0x0($at)
    lui $at, %hi(D_8010B3C6)
    addiu $at, $at, %lo(D_8010B3C6)
    addu $at, $at, $s0
    sh $s7, 0x0($at)
    jal GetGraphType
     nop
    beq $v0, $s6, .L800AFB84
     ori $a3, $zero, 0xA6
    jal GetGraphType
     nop
    bne $v0, $s5, .L800AFB84
     ori $a3, $zero, 0x36
    ori $a3, $zero, 0xA6
.L800AFB84:
    sw $zero, 0x10($sp)
    lui $a0, %hi(D_8010B410)
    addiu $a0, $a0, %lo(D_8010B410)
    addu $a0, $s1, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    jal GetGraphType
     nop
    beq $v0, $s6, .L800AFBC4
     ori $a3, $zero, 0xA7
    jal GetGraphType
     nop
    bne $v0, $s5, .L800AFBC4
     ori $a3, $zero, 0x37
    ori $a3, $zero, 0xA7
.L800AFBC4:
    sw $zero, 0x10($sp)
    lui $a0, %hi(D_8010B41C)
    addiu $a0, $a0, %lo(D_8010B41C)
    addu $a0, $s1, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    addiu $s1, $s1, 0x24
    addiu $s3, $s3, 0x3C
    addiu $s2, $s2, 0x3C
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L800AFA08
     addiu $s0, $s0, 0x3C
    ori $v0, $zero, 0xFF
    lui $at, %hi(fade_layer_levels)
    sw $v0, %lo(fade_layer_levels)($at)
    lui $at, %hi(fade_layer_most)
    sw $v0, %lo(fade_layer_most)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_8010B454)
    sw $zero, %lo(D_8010B454)($at)
    lui $at, %hi(D_8010B450)
    sw $zero, %lo(D_8010B450)($at)
    lui $at, %hi(fade_layer_steps)
    sw $zero, %lo(fade_layer_steps)($at)
    lui $at, %hi(D_8010B478)
    sw $zero, %lo(D_8010B478)($at)
    lui $at, %hi(D_8010B474)
    sw $zero, %lo(D_8010B474)($at)
    lui $at, %hi(fade_layer_hold_times)
    sw $zero, %lo(fade_layer_hold_times)($at)
    lui $at, %hi(D_8010B460)
    sw $zero, %lo(D_8010B460)($at)
    lui $at, %hi(D_8010B45C)
    sw $zero, %lo(D_8010B45C)($at)
    lui $at, %hi(D_8010B46C)
    sw $v0, %lo(D_8010B46C)($at)
    lui $at, %hi(D_8010B468)
    sw $v0, %lo(D_8010B468)($at)
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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

# @routine world 800AFC98 UpdateWorldFadeLayers
# WHAT IT DOES: One frame of the layers: moves their strength on and draws those that are not at 0.
# HOW: The first one's step grows with its strength. A layer stops at 0 and at its most. When a layer's hold time
#      runs out it fades away. The two sheets of snow go to and fro sideways with the screen's clock and up with
#      their hold time.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldFadeLayers, "ax", @progbits
.globl UpdateWorldFadeLayers
UpdateWorldFadeLayers:
    addiu $sp, $sp, -0x50
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal GetWorldBufferIndex
     sw $s0, 0x28($sp)
    addu $s4, $zero, $zero
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $t1, 0xFF00
    addu $s5, $zero, $zero
    lui $t2, %hi(fade_layer_sprites)
    addiu $t2, $t2, %lo(fade_layer_sprites)
    addu $fp, $t2, $zero
    addu $s6, $v0, $zero
    sll $v0, $s6, 4
    subu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $s0, %hi(fade_layer_levels)
    addiu $s0, $s0, %lo(fade_layer_levels)
    addu $s1, $zero, $zero
    lui $t0, %hi(fade_layer_steps)
    addiu $t0, $t0, %lo(fade_layer_steps)
    addu $s7, $t0, $zero
    sw $v0, 0x10($sp)
    lw $s3, 0x10($sp)
.L800AFD18:
    lbu $v0, 0x0($s0)
    addu $v1, $s3, $t2
    sb $v0, 0x6($v1)
    sb $v0, 0x5($v1)
    lui $at, %hi(D_8010B390)
    addiu $at, $at, %lo(D_8010B390)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    lw $v0, 0x0($s7)
    nop
    beq $v0, $zero, .L800AFDBC
     nop
    lw $a0, 0x0($s0)
    bne $s4, $zero, .L800AFD74
     addu $v0, $a0, $v0
    lui $v0, %hi(fade_layer_levels)
    lw $v0, %lo(fade_layer_levels)($v0)
    lw $v1, 0x0($t0)
    addiu $v0, $v0, 0x80
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 8
    addu $v0, $a0, $v0
.L800AFD74:
    sw $v0, 0x0($s0)
    lw $v0, 0x0($s0)
    nop
    bgtz $v0, .L800AFD94
     nop
    addu $v0, $s1, $t0
    j .L800AFDB8
     sw $zero, 0x0($s0)
.L800AFD94:
    lui $at, %hi(fade_layer_most)
    addiu $at, $at, %lo(fade_layer_most)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AFDBC
     addu $v0, $s1, $t0
    sw $v1, 0x0($s0)
.L800AFDB8:
    sw $zero, 0x0($v0)
.L800AFDBC:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800AFE54
     addu $a0, $s3, $t2
    lui $a2, %hi(fade_layer_modes)
    addiu $a2, $a2, %lo(fade_layer_modes)
    lui $a3, %hi(world_ordering_table)
    lw $a3, %lo(world_ordering_table)($a3)
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a3)
    and $v1, $v1, $t1
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    sll $v1, $s6, 3
    addu $v1, $v1, $s6
    sll $v1, $v1, 2
    addu $a0, $v1, $s5
    addu $a0, $a0, $a2
    addu $a2, $s5, $a2
    addu $v1, $v1, $a2
    lw $a1, 0x0($a3)
    lw $t3, 0x10($sp)
    and $a1, $a1, $t1
    addu $v0, $t3, $fp
    and $v0, $v0, $s2
    or $a1, $a1, $v0
    sw $a1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $a1, $a1, $s2
    and $v0, $v0, $t1
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a3)
    and $v1, $v1, $s2
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
.L800AFE54:
    lui $v0, %hi(fade_layer_hold_times)
    addiu $v0, $v0, %lo(fade_layer_hold_times)
    addu $v1, $s1, $v0
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800AFE9C
     addiu $s5, $s5, 0xC
    addiu $v0, $v0, -0x1
    bne $v0, $zero, .L800AFE9C
     sw $v0, 0x0($v1)
    addu $a0, $s4, $zero
    sw $t0, 0x18($sp)
    sw $t1, 0x1C($sp)
    jal StartFadeLayerOut
     sw $t2, 0x20($sp)
    lw $t2, 0x20($sp)
    lw $t1, 0x1C($sp)
    lw $t0, 0x18($sp)
.L800AFE9C:
    addiu $fp, $fp, 0x14
    addiu $s3, $s3, 0x14
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x4
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L800AFD18
     addiu $s7, $s7, 0x4
    jal VSync
     addiu $a0, $zero, -0x1
    sll $v0, $v0, 4
    jal rsin
     andi $a0, $v0, 0xFF0
    sll $s0, $s6, 4
    subu $s0, $s0, $s6
    sll $s0, $s0, 2
    sra $v0, $v0, 3
    lui $at, %hi(D_8010B3AC)
    addiu $at, $at, %lo(D_8010B3AC)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8010B474)
    lbu $v0, %lo(D_8010B474)($v0)
    nop
    sll $v0, $v0, 3
    lui $at, %hi(D_8010B3AD)
    addiu $at, $at, %lo(D_8010B3AD)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal VSync
     addiu $a0, $zero, -0x1
    sll $v0, $v0, 4
    jal rcos
     andi $a0, $v0, 0xFF0
    sra $v0, $v0, 4
    lui $at, %hi(D_8010B3C0)
    addiu $at, $at, %lo(D_8010B3C0)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8010B478)
    lbu $v0, %lo(D_8010B478)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_8010B3C1)
    addiu $at, $at, %lo(D_8010B3C1)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine world 800AFF8C StartWorldFadeIn
# WHAT IT DOES: Starts to brighten the picture.
# HOW: Sets a falling step for the first layer, unless it is at 0 already, and how the layer is mixed.
# Entry: the step, and the kind: 1 takes the layer from the picture, which goes to black, any other adds it, which
#        goes to white. Exit: nothing.
.section .text.StartWorldFadeIn, "ax", @progbits
.globl StartWorldFadeIn
StartWorldFadeIn:
    lui $v0, %hi(fade_layer_levels)
    lw $v0, %lo(fade_layer_levels)($v0)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    blez $v0, .L800B0040
     sw $s0, 0x18($sp)
    subu $v0, $zero, $a0
    lui $at, %hi(fade_layer_steps)
    sw $v0, %lo(fade_layer_steps)($at)
    addu $s1, $zero, $zero
    ori $s3, $zero, 0x1
    addu $s0, $zero, $zero
.L800AFFCC:
    jal GetGraphType
     nop
    beq $v0, $s3, .L800AFFF0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B0000
     nop
.L800AFFF0:
    bne $s2, $s3, .L800B000C
     ori $a3, $zero, 0xA6
    j .L800B000C
     ori $a3, $zero, 0x126
.L800B0000:
    bne $s2, $s3, .L800B000C
     ori $a3, $zero, 0x36
    ori $a3, $zero, 0x56
.L800B000C:
    sw $zero, 0x10($sp)
    lui $a0, %hi(fade_layer_modes)
    addiu $a0, $a0, %lo(fade_layer_modes)
    addu $a0, $s0, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800AFFCC
     addiu $s0, $s0, 0x24
    j .L800B0048
     nop
.L800B0040:
    lui $at, %hi(fade_layer_steps)
    sw $zero, %lo(fade_layer_steps)($at)
.L800B0048:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800B0068 StartWorldFadeOut
# WHAT IT DOES: Starts to darken the picture.
# HOW: Sets a rising step for the first layer, unless it is at its most already, and how the layer is mixed.
# Entry: the step, and the kind as for StartWorldFadeIn. Exit: nothing.
.section .text.StartWorldFadeOut, "ax", @progbits
.globl StartWorldFadeOut
StartWorldFadeOut:
    lui $v0, %hi(fade_layer_levels)
    lw $v0, %lo(fade_layer_levels)($v0)
    lui $v1, %hi(fade_layer_most)
    lw $v1, %lo(fade_layer_most)($v1)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B0124
     sw $s0, 0x18($sp)
    lui $at, %hi(fade_layer_steps)
    sw $a0, %lo(fade_layer_steps)($at)
    addu $s1, $zero, $zero
    ori $s3, $zero, 0x1
    addu $s0, $zero, $zero
.L800B00B0:
    jal GetGraphType
     nop
    beq $v0, $s3, .L800B00D4
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B00E4
     nop
.L800B00D4:
    bne $s2, $s3, .L800B00F0
     ori $a3, $zero, 0xA6
    j .L800B00F0
     ori $a3, $zero, 0x126
.L800B00E4:
    bne $s2, $s3, .L800B00F0
     ori $a3, $zero, 0x36
    ori $a3, $zero, 0x56
.L800B00F0:
    sw $zero, 0x10($sp)
    lui $a0, %hi(fade_layer_modes)
    addiu $a0, $a0, %lo(fade_layer_modes)
    addu $a0, $s0, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800B00B0
     addiu $s0, $s0, 0x24
    j .L800B012C
     nop
.L800B0124:
    lui $at, %hi(fade_layer_steps)
    sw $zero, %lo(fade_layer_steps)($at)
.L800B012C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800B014C StartFadeLayerIn
# WHAT IT DOES: Has a layer come up.
# HOW: Its step is 16, or 0 when it is at its most.
# Entry: the layer. Exit: nothing.
.section .text.StartFadeLayerIn, "ax", @progbits
.globl StartFadeLayerIn
StartFadeLayerIn:
    sll $a0, $a0, 2
    lui $at, %hi(fade_layer_levels)
    addiu $at, $at, %lo(fade_layer_levels)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    lui $at, %hi(fade_layer_most)
    addiu $at, $at, %lo(fade_layer_most)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    nop
    slt $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(fade_layer_steps)
    addiu $at, $at, %lo(fade_layer_steps)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    jr $ra
     nop

# @routine world 800B0194 StartFadeLayerOut
# WHAT IT DOES: Has a layer go away.
# HOW: Its step is -16, or 0 when it is at 0.
# Entry: the layer. Exit: nothing.
.section .text.StartFadeLayerOut, "ax", @progbits
.globl StartFadeLayerOut
StartFadeLayerOut:
    sll $a0, $a0, 2
    lui $at, %hi(fade_layer_levels)
    addiu $at, $at, %lo(fade_layer_levels)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    addiu $v1, $zero, -0x10
    slt $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v0, $v0, $v1
    lui $at, %hi(fade_layer_steps)
    addiu $at, $at, %lo(fade_layer_steps)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    jr $ra
     nop

# @routine world 800B01D0 ShowSnowLayer
# WHAT IT DOES: Shows a layer for some time.
# HOW: Has it come up and sets its hold time to 100 frames; UpdateWorldFadeLayers lets it go after that.
# Entry: the layer. Exit: nothing.
.section .text.ShowSnowLayer, "ax", @progbits
.globl ShowSnowLayer
ShowSnowLayer:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal StartFadeLayerIn
     addu $s0, $a0, $zero
    sll $s0, $s0, 2
    ori $v0, $zero, 0x64
    lui $at, %hi(fade_layer_hold_times)
    addiu $at, $at, %lo(fade_layer_hold_times)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B0210 IsWorldFadeDone
# WHAT IT DOES: Says whether the fade of the picture has ended.
# HOW: The first layer's step is 0 then.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsWorldFadeDone, "ax", @progbits
.globl IsWorldFadeDone
IsWorldFadeDone:
    lui $v0, %hi(fade_layer_steps)
    lw $v0, %lo(fade_layer_steps)($v0)
    jr $ra
     sltiu $v0, $v0, 0x1
