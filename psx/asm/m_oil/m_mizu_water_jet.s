# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_oil 801B01FC DrawOilJet
# WHAT IT DOES: Draws the jet of oil and changes its shape.
# HOW: A model that points from the attacker to the target. In the first four frames it gets longer, a quarter of the way more in each; in the last
#      four it gets thinner until nothing is left.
# Entry: nothing; the running task holds the place, the way to the target in its step, and in valueD how long the model must be. Exit: the packet
#        pointer moves on, and the jet's size changes.
.section .text.DrawOilJet, "ax", @progbits
.globl DrawOilJet
DrawOilJet:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(oil_jet_turn)
    addiu $a0, $a0, %lo(oil_jet_turn)
    jal RotMatrix
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x18($s1)
    lui $v0, %hi(oil_jet_quarters)
    lh $v0, %lo(oil_jet_quarters)($v0)
    nop
    mult $v1, $v0
    lui $s2, %hi(D_801D4730)
    addiu $s2, $s2, %lo(D_801D4730)
    mflo $v0
    bgez $v0, .L801B0284
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0x3
.L801B0284:
    addiu $a1, $s2, -0x4
    sra $v0, $v0, 2
    jal ScaleMatrix
     sw $v0, 0x0($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(oil_jet_request)
    addiu $a0, $a0, %lo(oil_jet_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(oil_packets)
    lw $a3, %lo(oil_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(oil_packets)
    sw $v0, %lo(oil_packets)($at)
    bne $v1, $zero, .L801B0398
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0354
     nop
    lui $v0, %hi(oil_jet_quarters)
    lhu $v0, %lo(oil_jet_quarters)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(oil_jet_quarters)
    sh $v0, %lo(oil_jet_quarters)($at)
    j .L801B0374
     nop
.L801B0354:
    lw $v0, -0x4($s2)
    lui $v1, %hi(D_801D4734)
    lw $v1, %lo(D_801D4734)($v1)
    addiu $v0, $v0, -0x800
    addiu $v1, $v1, -0x800
    sw $v0, -0x4($s2)
    lui $at, %hi(D_801D4734)
    sw $v1, %lo(D_801D4734)($at)
.L801B0374:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0398
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0398:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop
