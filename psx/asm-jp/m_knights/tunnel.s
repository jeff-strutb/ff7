# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801BAF80 DrawKnightsTunnel
# WHAT IT DOES: Draws the tunnel as it is seen from a distance along it.
# HOW: The tunnel is one section again and again, every second one with its texture turned over. Only the distance within two sections matters. The
#      drawing routine adds the same place to each point of a section, so moving on by a section changes nothing but that list. The first two
#      sections of a frame go to the packet buffer of the summon's own, the rest to the battle's. The screen's distance is 256 meanwhile.
# Entry: the tunnel's matrix, how far along it the camera is, what is added to the distance, how many sections, which of the three models.
# Exit: the packet pointers move on.
.section .text.DrawKnightsTunnel, "ax", @progbits
.globl DrawKnightsTunnel
DrawKnightsTunnel:
    addiu $sp, $sp, -0x58
    sw $s4, 0x48($sp)
    lw $s4, 0x68($sp)
    sw $s5, 0x4C($sp)
    addu $s5, $a0, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    beq $s4, $zero, .L801BAFC8
     sw $s0, 0x38($sp)
    ori $v0, $zero, 0x1
    beq $s4, $v0, .L801BAFD8
     nop
    j .L801BAFE8
     lui $v0, 0x6A79
.L801BAFC8:
    lui $s1, %hi(tunnel_request_a)
    addiu $s1, $s1, %lo(tunnel_request_a)
    j .L801BAFF0
     lui $v0, 0x6A79
.L801BAFD8:
    lui $s1, %hi(tunnel_request_b)
    addiu $s1, $s1, %lo(tunnel_request_b)
    j .L801BAFF0
     lui $v0, 0x6A79
.L801BAFE8:
    lui $s1, %hi(tunnel_request_c)
    addiu $s1, $s1, %lo(tunnel_request_c)
.L801BAFF0:
    ori $v0, $v0, 0xDD7B
    mult $a1, $v0
    sra $v1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $a3, $v0, $v1
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 4
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $a3, $a1, $v0
    slti $v0, $a3, 0x99E
    beq $v0, $zero, .L801BB054
     addiu $v0, $zero, -0x201
    lw $v1, 0x4($s1)
    lbu $a0, 0x8($s1)
    and $v1, $v1, $v0
    sw $v1, 0x4($s1)
    j .L801BB070
     sh $a0, 0x8($s1)
.L801BB054:
    addiu $a3, $a3, -0x99E
    lw $v0, 0x4($s1)
    lbu $v1, 0x8($s1)
    ori $v0, $v0, 0x200
    ori $v1, $v1, 0x200
    sw $v0, 0x4($s1)
    sh $v1, 0x8($s1)
.L801BB070:
    lui $s0, %hi(D_801ECE30)
    addiu $s0, $s0, %lo(D_801ECE30)
    addu $v0, $a3, $a2
    lui $at, %hi(D_801ECE34)
    sw $zero, %lo(D_801ECE34)($at)
    sw $zero, 0x0($s0)
    lui $at, %hi(D_801ECE38)
    sw $v0, %lo(D_801ECE38)($at)
    jal ReadGeomScreen
     addu $s2, $zero, $zero
    ori $a0, $zero, 0x100
    jal SetGeomScreen
     addu $s6, $v0, $zero
    addu $a0, $s5, $zero
    addiu $a1, $s0, -0x14
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(tunnel_section_places)
    addiu $a0, $a0, %lo(tunnel_section_places)
    addu $v1, $zero, $zero
.L801BB0D0:
    sh $zero, 0x4($a0)
    sh $zero, 0x2($a0)
    lui $at, %hi(tunnel_section_places)
    addiu $at, $at, %lo(tunnel_section_places)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $v1, $v1, 0x8
    slti $v0, $v1, 0x900
    bne $v0, $zero, .L801BB0D0
     addiu $a0, $a0, 0x8
    blez $s3, .L801BB23C
     addu $s0, $zero, $zero
    slti $v0, $s4, 0x2
.L801BB104:
    beq $v0, $zero, .L801BB174
     nop
    lui $v0, %hi(tunnel_sections_drawn)
    lw $v0, %lo(tunnel_sections_drawn)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801BB150
     addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawScatteredModel
     addiu $a1, $a1, 0x4068
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801BB1E0
     addiu $s2, $s2, 0x99E
.L801BB150:
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tunnel_packet_pointer)
    lw $a3, %lo(tunnel_packet_pointer)($a3)
    jal DrawScatteredModel
     addiu $a1, $a1, 0x4068
    j .L801BB1D4
     nop
.L801BB174:
    lui $v0, %hi(tunnel_sections_drawn)
    lw $v0, %lo(tunnel_sections_drawn)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801BB1B8
     addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawKnightsTunnelSection
     addiu $a1, $a1, 0x4068
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801BB1E0
     addiu $s2, $s2, 0x99E
.L801BB1B8:
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tunnel_packet_pointer)
    lw $a3, %lo(tunnel_packet_pointer)($a3)
    jal DrawKnightsTunnelSection
     addiu $a1, $a1, 0x4068
.L801BB1D4:
    lui $at, %hi(tunnel_packet_pointer)
    sw $v0, %lo(tunnel_packet_pointer)($at)
    addiu $s2, $s2, 0x99E
.L801BB1E0:
    ori $a0, $zero, 0x8F8
    lw $v0, 0x4($s1)
    lhu $v1, 0x8($s1)
    xori $v0, $v0, 0x200
    xori $v1, $v1, 0x200
    sw $v0, 0x4($s1)
    sh $v1, 0x8($s1)
.L801BB1FC:
    lui $at, %hi(D_801F9E34)
    addiu $at, $at, %lo(D_801F9E34)
    addu $at, $at, $a0
    sh $s2, 0x0($at)
    addiu $a0, $a0, -0x8
    bgez $a0, .L801BB1FC
     nop
    lui $v0, %hi(tunnel_sections_drawn)
    lw $v0, %lo(tunnel_sections_drawn)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x1
    lui $at, %hi(tunnel_sections_drawn)
    sw $v0, %lo(tunnel_sections_drawn)($at)
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801BB104
     slti $v0, $s4, 0x2
.L801BB23C:
    jal SetGeomScreen
     addu $a0, $s6, $zero
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_knights 801BB270 RunKnightsTunnel
# WHAT IT DOES: Runs a flight through the tunnel.
# HOW: The colour the distance fades to grows out of black, stays, and falls back to black. The tunnel turns by the same step in each frame, and
#      the way along it is the frame times the speed. The middle of the picture lies at 160, 83 while it is drawn.
# Entry: nothing; the running task holds the tunnel. Exit: the packet pointers move on.
.section .text.RunKnightsTunnel, "ax", @progbits
.globl RunKnightsTunnel
RunKnightsTunnel:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(tunnel_frame_work)
    lw $a1, %lo(tunnel_frame_work)($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lw $s0, 0x4($s2)
    addiu $a1, $a1, 0xC
    jal RotMatrixYXZ
     addiu $a0, $s0, 0x4
    lui $a0, %hi(tunnel_frame_work)
    lw $a0, %lo(tunnel_frame_work)($a0)
    addiu $a1, $s0, 0x14
    jal ScaleMatrix
     addiu $a0, $a0, 0xC
    lh $v1, 0x2($s2)
    lh $a1, 0x24($s0)
    nop
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801BB33C
     sll $v0, $v1, 12
    div $zero, $v0, $a1
    bne $a1, $zero, .L801BB2F0
     nop
    break 7
.L801BB2F0:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L801BB308
     lui $at, 0x8000
    bne $v0, $at, .L801BB308
     nop
    break 6
.L801BB308:
    mflo $s1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(tunnel_frame_work)
    lw $a2, %lo(tunnel_frame_work)($a2)
    ori $a1, $zero, 0x1000
    jal DpqColor
     subu $a1, $a1, $s1
    j .L801BB3E8
     nop
.L801BB33C:
    lh $a0, 0x26($s0)
    subu $v1, $v1, $a1
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801BB370
     subu $v1, $v1, $a0
    lui $v0, %hi(tunnel_frame_work)
    lw $v0, %lo(tunnel_frame_work)($v0)
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    nop
    swl $v1, 0x3($v0)
    j .L801BB3E8
     swr $v1, 0x0($v0)
.L801BB370:
    lh $a1, 0x28($s0)
    nop
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801BB3DC
     sll $v0, $v1, 12
    div $zero, $v0, $a1
    bne $a1, $zero, .L801BB394
     nop
    break 7
.L801BB394:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L801BB3AC
     lui $at, 0x8000
    bne $v0, $at, .L801BB3AC
     nop
    break 6
.L801BB3AC:
    mflo $s1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(tunnel_frame_work)
    lw $a2, %lo(tunnel_frame_work)($a2)
    jal DpqColor
     addu $a1, $s1, $zero
    j .L801BB3E8
     nop
.L801BB3DC:
    addiu $v0, $zero, -0x1
    j .L801BB4E4
     sh $v0, 0x0($s2)
.L801BB3E8:
    lui $v0, %hi(tunnel_frame_work)
    lw $v0, %lo(tunnel_frame_work)($v0)
    nop
    lbu $a0, 0x0($v0)
    lbu $a1, 0x1($v0)
    lbu $a2, 0x2($v0)
    ori $v1, $zero, 0x100
    sw $zero, 0x20($v0)
    sw $zero, 0x24($v0)
    jal SetFarColor
     sw $v1, 0x28($v0)
    lui $a1, %hi(tunnel_frame_work)
    lw $a1, %lo(tunnel_frame_work)($a1)
    nop
    addiu $a0, $a1, 0x2C
    jal ReadGeomOffset
     addiu $a1, $a1, 0x30
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x53
    lh $v1, 0x2($s2)
    lh $v0, 0x2A($s0)
    nop
    mult $v1, $v0
    lui $a0, %hi(tunnel_frame_work)
    lw $a0, %lo(tunnel_frame_work)($a0)
    lh $a2, 0x2C($s0)
    lh $a3, 0x2E($s0)
    lh $v1, 0x32($s0)
    lh $v0, 0x30($s0)
    addiu $a0, $a0, 0xC
    sw $v0, 0x10($sp)
    mflo $a1
    jal DrawKnightsTunnel
     addu $a1, $a1, $v1
    lui $v0, %hi(tunnel_frame_work)
    lw $v0, %lo(tunnel_frame_work)($v0)
    nop
    lw $a0, 0x2C($v0)
    lw $a1, 0x30($v0)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BB4E4
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801BB4E4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801BB500 StartKnightsTunnel
# WHAT IT DOES: Starts a flight through the tunnel.
# HOW: Takes a free task and gives it the tunnel, whose turn the task then changes in place.
# Entry: the tunnel. Exit: nothing.
.section .text.StartKnightsTunnel, "ax", @progbits
.globl StartKnightsTunnel
StartKnightsTunnel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunKnightsTunnel)
    addiu $a0, $a0, %lo(RunKnightsTunnel)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    sw $s0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
