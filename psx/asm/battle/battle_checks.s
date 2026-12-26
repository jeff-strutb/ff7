# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BBB20 SetTestAnimRecord
# WHAT IT DOES: Fills the lists of the show with a fixed test. Nothing is known to call it.
# HOW: The kind of six steps is always set to 1. When unit 1 acts in the first, six attacks with the damages 100 to
#      500 against the units 4, 5 and 6, then 4 and 2, are written over the lists.
# Entry: nothing. Exit: nothing.
.section .text.SetTestAnimRecord, "ax", @progbits
.globl SetTestAnimRecord
SetTestAnimRecord:
    lui $a1, %hi(D_80163799)
    addiu $a1, $a1, %lo(D_80163799)
    ori $a2, $zero, 0x1
    sb $a2, 0x0($a1)
    lui $at, %hi(D_801637A5)
    sb $a2, %lo(D_801637A5)($at)
    lui $at, %hi(D_801637B1)
    sb $a2, %lo(D_801637B1)($at)
    lui $at, %hi(D_801637BD)
    sb $a2, %lo(D_801637BD)($at)
    lui $at, %hi(D_801637C9)
    sb $a2, %lo(D_801637C9)($at)
    lui $at, %hi(D_801637D5)
    sb $a2, %lo(D_801637D5)($at)
    lb $v1, -0x1($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BBDF0
     addiu $a0, $zero, -0x1
    ori $v0, $zero, 0x2
    sh $v0, 0x15($a1)
    ori $v0, $zero, 0x4
    sh $v0, 0x21($a1)
    ori $v0, $zero, 0x6
    sh $v0, 0x2D($a1)
    ori $v0, $zero, 0x8
    sh $v0, 0x39($a1)
    ori $v0, $zero, 0xA
    sh $v0, 0x45($a1)
    ori $v0, $zero, 0x3C
    sb $v0, 0x4($a1)
    ori $v0, $zero, 0x3D
    sb $v0, 0x10($a1)
    ori $v0, $zero, 0x3E
    sb $v0, 0x1C($a1)
    ori $v0, $zero, 0x3F
    sb $v0, 0x28($a1)
    ori $v0, $zero, 0x40
    sb $v0, 0x34($a1)
    ori $v0, $zero, 0x47
    sb $v0, 0x40($a1)
    ori $v0, $zero, 0x14
    sb $v0, 0x2($a1)
    sb $v0, 0xE($a1)
    sb $v0, 0x1A($a1)
    sb $v0, 0x26($a1)
    sb $v0, 0x32($a1)
    sb $v0, 0x3E($a1)
    ori $v0, $zero, 0x1E
    sb $v0, 0x1($a1)
    sb $v0, 0xD($a1)
    sb $v0, 0x19($a1)
    sb $v0, 0x25($a1)
    sb $v0, 0x31($a1)
    sb $v0, 0x3D($a1)
    addiu $v0, $zero, -0x4
    sb $a2, -0x1($a1)
    sb $a2, 0xB($a1)
    sb $a2, 0x17($a1)
    sb $a2, 0x23($a1)
    sb $a2, 0x2F($a1)
    sb $a2, 0x3B($a1)
    sb $a0, 0x47($a1)
    sh $zero, 0x9($a1)
    sh $zero, 0x7($a1)
    sh $v0, 0x13($a1)
    sh $v0, 0x1F($a1)
    sh $v0, 0x2B($a1)
    sh $v0, 0x37($a1)
    sh $v0, 0x43($a1)
    ori $v0, $zero, 0x64
    addiu $v1, $zero, -0x1
    lui $at, %hi(D_800F9F3E)
    sh $v0, %lo(D_800F9F3E)($at)
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_800F9F4C)
    sh $v0, %lo(D_800F9F4C)($at)
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_800F9F5A)
    sh $v0, %lo(D_800F9F5A)($at)
    ori $v0, $zero, 0x190
    lui $at, %hi(D_800F9F68)
    sh $v0, %lo(D_800F9F68)($at)
    ori $v0, $zero, 0x1F4
    lui $at, %hi(D_800F9F46)
    sh $v1, %lo(D_800F9F46)($at)
    lui $at, %hi(D_800F9F48)
    sh $v1, %lo(D_800F9F48)($at)
    lui $at, %hi(D_800F9F54)
    sh $v1, %lo(D_800F9F54)($at)
    lui $at, %hi(D_800F9F56)
    sh $v1, %lo(D_800F9F56)($at)
    lui $at, %hi(D_800F9F62)
    sh $v1, %lo(D_800F9F62)($at)
    lui $at, %hi(D_800F9F64)
    sh $v1, %lo(D_800F9F64)($at)
    lui $at, %hi(D_800F9F70)
    sh $v1, %lo(D_800F9F70)($at)
    lui $at, %hi(D_800F9F72)
    sh $v1, %lo(D_800F9F72)($at)
    lui $at, %hi(D_800F9F7E)
    sh $v1, %lo(D_800F9F7E)($at)
    lui $at, %hi(D_800F9F80)
    sh $v1, %lo(D_800F9F80)($at)
    ori $v1, $zero, 0x4
    lui $at, %hi(D_800F9F76)
    sh $v0, %lo(D_800F9F76)($at)
    ori $v0, $zero, 0x5
    ori $a1, $zero, 0x2
    lui $at, %hi(third_result_target)
    sb $v0, %lo(third_result_target)($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800F9F40)
    sh $zero, %lo(D_800F9F40)($at)
    lui $at, %hi(D_800F9F4E)
    sh $zero, %lo(D_800F9F4E)($at)
    lui $at, %hi(D_800F9F5C)
    sh $zero, %lo(D_800F9F5C)($at)
    lui $at, %hi(D_800F9F6A)
    sh $zero, %lo(D_800F9F6A)($at)
    lui $at, %hi(D_800F9F78)
    sh $zero, %lo(D_800F9F78)($at)
    lui $at, %hi(targetResults)
    sb $v1, %lo(targetResults)($at)
    lui $at, %hi(D_800FA9D2)
    sb $a2, %lo(D_800FA9D2)($at)
    lui $at, %hi(D_800FA9D3)
    sb $zero, %lo(D_800FA9D3)($at)
    lui $at, %hi(D_800FA9D4)
    sh $zero, %lo(D_800FA9D4)($at)
    lui $at, %hi(D_800FA9DC)
    sb $a0, %lo(D_800FA9DC)($at)
    lui $at, %hi(D_800FA9EA)
    sb $a2, %lo(D_800FA9EA)($at)
    lui $at, %hi(D_800FA9EB)
    sb $a2, %lo(D_800FA9EB)($at)
    lui $at, %hi(D_800FA9EC)
    sh $zero, %lo(D_800FA9EC)($at)
    lui $at, %hi(D_800FA9F4)
    sb $a0, %lo(D_800FA9F4)($at)
    lui $at, %hi(D_800FAA00)
    sb $v1, %lo(D_800FAA00)($at)
    lui $at, %hi(D_800FAA18)
    sb $v0, %lo(D_800FAA18)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800FAA02)
    sb $a2, %lo(D_800FAA02)($at)
    lui $at, %hi(D_800FAA03)
    sb $a1, %lo(D_800FAA03)($at)
    lui $at, %hi(D_800FAA04)
    sh $zero, %lo(D_800FAA04)($at)
    lui $at, %hi(D_800FAA0C)
    sb $a0, %lo(D_800FAA0C)($at)
    lui $at, %hi(D_800FAA1A)
    sb $a2, %lo(D_800FAA1A)($at)
    lui $at, %hi(D_800FAA1B)
    sb $v0, %lo(D_800FAA1B)($at)
    lui $at, %hi(D_800FAA1C)
    sh $zero, %lo(D_800FAA1C)($at)
    lui $at, %hi(D_800FAA24)
    sb $a0, %lo(D_800FAA24)($at)
    lui $at, %hi(D_800FAA30)
    sb $v1, %lo(D_800FAA30)($at)
    lui $at, %hi(D_800FAA32)
    sb $a2, %lo(D_800FAA32)($at)
    lui $at, %hi(D_800FAA33)
    sb $v1, %lo(D_800FAA33)($at)
    lui $at, %hi(D_800FAA34)
    sh $zero, %lo(D_800FAA34)($at)
    lui $at, %hi(D_800FAA3C)
    sb $a0, %lo(D_800FAA3C)($at)
    lui $at, %hi(D_800FAA48)
    sb $a1, %lo(D_800FAA48)($at)
    lui $at, %hi(D_800FAA4A)
    sb $zero, %lo(D_800FAA4A)($at)
    lui $at, %hi(D_800FAA4B)
    sb $zero, %lo(D_800FAA4B)($at)
    lui $at, %hi(D_800FAA4C)
    sh $zero, %lo(D_800FAA4C)($at)
    lui $at, %hi(D_800FAA54)
    sb $a0, %lo(D_800FAA54)($at)
.L800BBDF0:
    jr $ra
     nop

# @routine battle 800BBDF8 PacketSpaceCheck
# WHAT IT DOES: Stops the game when the packets of a picture do not fit in their memory. Nothing is known to call it.
# HOW: Each of the two buffers has an end of its own; error b says which one ran over.
# Entry: nothing. Exit: nothing; how far the buffer was used is noted.
.section .text.PacketSpaceCheck, "ax", @progbits
.globl PacketSpaceCheck
PacketSpaceCheck:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800BBE54
     sw $ra, 0x10($sp)
    lui $v0, 0x8018
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    ori $v0, $v0, 0x4000
    sltu $v0, $v0, $v1
    lui $at, %hi(packet_end_first)
    sw $v1, %lo(packet_end_first)($at)
    beq $v0, $zero, .L800BBE9C
     nop
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x62
    j .L800BBE94
     addu $a1, $zero, $zero
.L800BBE54:
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, 0x801A
    sltu $v0, $v0, $v1
    lui $at, %hi(packet_end_second)
    sw $v1, %lo(packet_end_second)($at)
    beq $v0, $zero, .L800BBE9C
     nop
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x62
    ori $a1, $zero, 0x1
.L800BBE94:
    jal func_800429E0
     nop
.L800BBE9C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
