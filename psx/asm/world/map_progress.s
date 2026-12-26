# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A38C8 RefreshWorldPartyStats
# WHAT IT DOES: Brings the party's values up to date when its members have changed.
# HOW: Tests the mark for it, calls the two kernel routines and clears the mark.
# Entry: nothing. Exit: nothing.
.section .text.RefreshWorldPartyStats, "ax", @progbits
.globl RefreshWorldPartyStats
RefreshWorldPartyStats:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(party_has_changed)
    lbu $v1, %lo(party_has_changed)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A38F8
     sw $ra, 0x10($sp)
    jal ComputePartyStats
     nop
    jal UpdatePartyLimits
     nop
    lui $at, %hi(party_has_changed)
    sb $zero, %lo(party_has_changed)($at)
.L800A38F8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3964 UpdateWorldMapState
# WHAT IT DOES: Takes what the map is doing one step on.
# HOW: While it opens, distance and slope grow to the usual ones, and the sky is drawn from half the distance
#      on. On the way to the menu it waits until the picture is dark, opens the menu and sets the map up
#      again after it. A dive or a rise gets faster until the picture is dark. A number below 0 counts up to
#      the moment the picture opens.
# Entry: nothing. Exit: world_progress has the state.
.section .text.UpdateWorldMapState, "ax", @progbits
.globl UpdateWorldMapState
UpdateWorldMapState:
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    addiu $sp, $sp, -0x28
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800A3C04
     sw $ra, 0x20($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_800A01C0)
    addiu $at, $at, %lo(D_800A01C0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A399C:
    lui $a0, %hi(world_fixed_distance)
    lw $a0, %lo(world_fixed_distance)($a0)
    nop
    beq $a0, $zero, .L800A3A5C
     nop
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(view_mode_distances)
    addiu $at, $at, %lo(view_mode_distances)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addiu $v0, $a0, 0x50
    lui $at, %hi(world_fixed_distance)
    sw $v0, %lo(world_fixed_distance)($at)
    sra $v1, $v1, 1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A3A08
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    nop
    beq $v1, $v0, .L800A3A08
     ori $v0, $zero, 0x1
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
.L800A3A08:
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    lui $v1, %hi(world_fixed_distance)
    lw $v1, %lo(world_fixed_distance)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(view_mode_distances)
    addiu $at, $at, %lo(view_mode_distances)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A3A5C
     nop
    lui $v0, %hi(world_fixed_slope)
    lw $v0, %lo(world_fixed_slope)($v0)
    lui $at, %hi(world_fixed_distance)
    sw $zero, %lo(world_fixed_distance)($at)
    bne $v0, $zero, .L800A3A70
     ori $v0, $zero, 0x1
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A3A5C:
    lui $v0, %hi(world_fixed_slope)
    lw $v0, %lo(world_fixed_slope)($v0)
    nop
    beq $v0, $zero, .L800A3C64
     nop
.L800A3A70:
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    lui $v1, %hi(world_fixed_slope)
    lw $v1, %lo(world_fixed_slope)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(view_mode_slopes)
    addiu $at, $at, %lo(view_mode_slopes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $v1, $v1, 0x3
    lui $at, %hi(world_fixed_slope)
    sw $v1, %lo(world_fixed_slope)($at)
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A3C64
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    beq $v1, $v0, .L800A3ACC
     ori $v0, $zero, 0x1
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
.L800A3ACC:
    lui $v0, %hi(world_fixed_distance)
    lw $v0, %lo(world_fixed_distance)($v0)
    nop
    bne $v0, $zero, .L800A3C64
     ori $v0, $zero, 0x1
    j .L800A3B70
     nop
.L800A3AE8:
    jal IsWorldFadeDone
     nop
    beq $v0, $zero, .L800A3C64
     nop
    jal GetPlayerRegion
     nop
    sll $v0, $v0, 16
    jal SaveWorldPlaceName
     sra $a0, $v0, 16
    jal SaveWorldState
     nop
    jal ClaimWorldLoader
     ori $a0, $zero, 0x3
    jal RefreshWorldPartyStats
     nop
    jal DrawingStop
     nop
    jal RunMainMenu
     addu $a0, $zero, $zero
    jal ReleaseWorldLoader
     ori $a0, $zero, 0x3
    ori $a0, $zero, 0x1
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x1
    jal UpdateWorldPartyAfterMenu
     nop
    jal ResetWorldPrims
     nop
    jal SetWorldScreenOffset
     nop
    ori $a0, $zero, 0x10
    jal StartWorldFadeIn
     ori $a1, $zero, 0x1
    ori $v0, $zero, 0x1
.L800A3B70:
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    j .L800A3C64
     nop
.L800A3B80:
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    lw $v0, 0x14($sp)
    lui $a0, %hi(world_dive_step)
    lw $a0, %lo(world_dive_step)($a0)
    jal SetPlayerEntityHeight
     addu $a0, $v0, $a0
    lui $v1, %hi(world_dive_step)
    lw $v1, %lo(world_dive_step)($v1)
    nop
    sra $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(world_dive_step)
    sw $v0, %lo(world_dive_step)($at)
    jal IsWorldFadeDone
     nop
    beq $v0, $zero, .L800A3C64
     ori $v0, $zero, 0x4
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    nop
    bne $v1, $v0, .L800A3BE0
     ori $a0, $zero, 0x7
    ori $a0, $zero, 0x6
.L800A3BE0:
    lui $at, %hi(world_progress)
    sw $a0, %lo(world_progress)($at)
    j .L800A3C64
     nop
.L800A3BF0:
    ori $v0, $zero, 0x9
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    j .L800A3C64
     nop
.L800A3C04:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    bgez $v0, .L800A3C64
     addiu $v0, $v0, 0x1
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    bne $v0, $zero, .L800A3C64
     nop
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A3C50
     ori $a0, $zero, 0x10
    ori $v0, $zero, 0x1
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
.L800A3C50:
    ori $v0, $zero, 0x1
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    jal StartWorldFadeIn
     ori $a1, $zero, 0x1
.L800A3C64:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table world 800A01C0 D_800A01C0
.section .rodata.D_800A01C0, "a", @progbits
.globl D_800A01C0
D_800A01C0:
    .word .L800A399C
    .word .L800A3C04
    .word .L800A3AE8
    .word .L800A3BF0
    .word .L800A3B80
    .word .L800A3B80

# @routine world 800A3C74 LiftBlockedWorldView
# WHAT IT DOES: Raises the camera when ground close to it hides the player, and lowers it again.
# HOW: Softens the mark worldViewBlocked over the frames. When it changes, 15 frames must pass in which the player
#      moves or the ground hides him before the slope is changed, by 5 a frame and at most 350.
# Entry: nothing. Exit: what is added to the slope is in world_view_lift.
.section .text.LiftBlockedWorldView, "ax", @progbits
.globl LiftBlockedWorldView
LiftBlockedWorldView:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3DEC
     sw $ra, 0x10($sp)
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A3DEC
     nop
    lui $v0, %hi(world_view_hidden_mean)
    lw $v0, %lo(world_view_hidden_mean)($v0)
    lui $a0, %hi(worldViewBlocked)
    lw $a0, %lo(worldViewBlocked)($a0)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $a0, $a0, 8
    addu $v1, $v1, $a0
    sra $v1, $v1, 3
    lui $at, %hi(world_view_hidden_mean)
    sw $v1, %lo(world_view_hidden_mean)($at)
    slti $v1, $v1, 0x81
    xori $v1, $v1, 0x1
    lui $at, %hi(world_view_is_hidden)
    sw $v1, %lo(world_view_is_hidden)($at)
    beq $v1, $zero, .L800A3CF4
     addu $a0, $zero, $zero
    lui $v0, %hi(world_view_hidden_frames)
    lw $v0, %lo(world_view_hidden_frames)($v0)
    nop
    addiu $a0, $v0, 0x1
.L800A3CF4:
    lui $v1, %hi(world_view_was_hidden)
    lw $v1, %lo(world_view_was_hidden)($v1)
    lui $v0, %hi(world_view_is_hidden)
    lw $v0, %lo(world_view_is_hidden)($v0)
    lui $at, %hi(world_view_hidden_frames)
    sw $a0, %lo(world_view_hidden_frames)($at)
    beq $v1, $v0, .L800A3D24
     ori $v0, $zero, 0xF
    lui $at, %hi(world_view_may_lift)
    sw $zero, %lo(world_view_may_lift)($at)
    lui $at, %hi(world_view_lift_wait)
    sw $v0, %lo(world_view_lift_wait)($at)
.L800A3D24:
    jal IsPlayerEntityMoving
     nop
    bne $v0, $zero, .L800A3D4C
     nop
    lui $v0, %hi(world_view_hidden_frames)
    lw $v0, %lo(world_view_hidden_frames)($v0)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L800A3D74
     nop
.L800A3D4C:
    lui $v1, %hi(world_view_lift_wait)
    lw $v1, %lo(world_view_lift_wait)($v1)
    nop
    addiu $v0, $v1, -0x1
    lui $at, %hi(world_view_lift_wait)
    sw $v0, %lo(world_view_lift_wait)($at)
    bgez $v1, .L800A3D74
     ori $v0, $zero, 0x1
    lui $at, %hi(world_view_may_lift)
    sw $v0, %lo(world_view_may_lift)($at)
.L800A3D74:
    lui $v0, %hi(world_view_may_lift)
    lw $v0, %lo(world_view_may_lift)($v0)
    nop
    beq $v0, $zero, .L800A3DD8
     nop
    lui $v0, %hi(world_view_is_hidden)
    lw $v0, %lo(world_view_is_hidden)($v0)
    nop
    beq $v0, $zero, .L800A3DBC
     nop
    lui $v1, %hi(world_view_lift)
    lw $v1, %lo(world_view_lift)($v1)
    nop
    slti $v0, $v1, -0x15D
    bne $v0, $zero, .L800A3DD8
     addiu $v0, $v1, -0x5
    j .L800A3DD0
     nop
.L800A3DBC:
    lui $v0, %hi(world_view_lift)
    lw $v0, %lo(world_view_lift)($v0)
    nop
    bgez $v0, .L800A3DD8
     addiu $v0, $v0, 0x5
.L800A3DD0:
    lui $at, %hi(world_view_lift)
    sw $v0, %lo(world_view_lift)($at)
.L800A3DD8:
    lui $v0, %hi(world_view_is_hidden)
    lw $v0, %lo(world_view_is_hidden)($v0)
    nop
    lui $at, %hi(world_view_was_hidden)
    sw $v0, %lo(world_view_was_hidden)($at)
.L800A3DEC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3DFC StartSubmarineRise
# WHAT IT DOES: Starts the submarine's way from under water up to the overworld.
# HOW: Sets the state and the first step in height, forgets the field to go to, takes the player's control and
#      darkens the picture.
# Entry: nothing. Exit: nothing.
.section .text.StartSubmarineRise, "ax", @progbits
.globl StartSubmarineRise
StartSubmarineRise:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x5
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    ori $v0, $zero, 0x14
    sw $ra, 0x10($sp)
    lui $at, %hi(world_dive_step)
    sw $v0, %lo(world_dive_step)($at)
    jal SetWorldFieldEntry
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x10
    jal StartWorldFadeOut
     ori $a1, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3E4C StartSubmarineDive
# WHAT IT DOES: Starts the submarine's way down under water.
# HOW: As for the way up, with a step down.
# Entry: nothing. Exit: nothing.
.section .text.StartSubmarineDive, "ax", @progbits
.globl StartSubmarineDive
StartSubmarineDive:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x4
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    addiu $v0, $zero, -0x14
    sw $ra, 0x10($sp)
    lui $at, %hi(world_dive_step)
    sw $v0, %lo(world_dive_step)($at)
    jal SetWorldFieldEntry
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x10
    jal StartWorldFadeOut
     ori $a1, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3E9C LeaveWorldForField
# WHAT IT DOES: Leaves the map for a field at once.
# HOW: Keeps the number of the place in the field and sets the state that ends the main loop.
# Entry: the number. Exit: nothing.
.section .text.LeaveWorldForField, "ax", @progbits
.globl LeaveWorldForField
LeaveWorldForField:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetWorldFieldEntry
     nop
    ori $v0, $zero, 0x8
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3EC8 EnterFieldFromWorld
# WHAT IT DOES: Leaves the map for a field.
# HOW: A map that still opens is taken as open. When it runs, the state changes, the player loses control and
#      the number of the place in the field is kept.
# Entry: the number. Exit: nothing.
.section .text.EnterFieldFromWorld, "ax", @progbits
.globl EnterFieldFromWorld
EnterFieldFromWorld:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bgtz $v0, .L800A3F08
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    lui $at, %hi(world_fixed_distance)
    sw $zero, %lo(world_fixed_distance)($at)
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A3F08:
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3F38
     ori $v0, $zero, 0x3
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     addu $a1, $zero, $zero
    jal SetWorldFieldEntry
     addu $a0, $s0, $zero
.L800A3F38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A3F4C StartWorldBattle
# WHAT IT DOES: Leaves the map for a battle.
# HOW: Also when the menu was asked for. While battles are locked the player's model grows for 30 frames
#      instead, and the count of steps to a battle starts again.
# Entry: the number of the battle. Exit: nothing.
.section .text.StartWorldBattle, "ax", @progbits
.globl StartWorldBattle
StartWorldBattle:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bgtz $v0, .L800A3F8C
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    lui $at, %hi(world_fixed_distance)
    sw $zero, %lo(world_fixed_distance)($at)
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A3F8C:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A3FF4
     nop
    lui $v0, %hi(battles_are_off)
    lbu $v0, %lo(battles_are_off)($v0)
    nop
    bne $v0, $zero, .L800A3FE4
     ori $v0, $zero, 0x1E
    ori $v0, $zero, 0x3
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     addu $a1, $zero, $zero
    jal SetWorldBattle
     addu $a0, $s0, $zero
    j .L800A3FF4
     nop
.L800A3FE4:
    lui $at, %hi(world_small_frames)
    sw $v0, %lo(world_small_frames)($at)
    jal DelayWorldEncounters
     nop
.L800A3FF4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A4008 LeaveWorldForEnding
# WHAT IT DOES: Leaves the map when select, start and all four shoulder buttons are held.
# HOW: The main loop tests the buttons. The state changes as for a battle, and the kind of leaving becomes 2.
# Entry: nothing. Exit: nothing.
.section .text.LeaveWorldForEnding, "ax", @progbits
.globl LeaveWorldForEnding
LeaveWorldForEnding:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    addiu $sp, $sp, -0x18
    bgtz $v0, .L800A4040
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    lui $at, %hi(world_fixed_distance)
    sw $zero, %lo(world_fixed_distance)($at)
    lui $at, %hi(world_sky_is_on)
    sw $v0, %lo(world_sky_is_on)($at)
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A4040:
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A4070
     ori $v0, $zero, 0x3
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     addu $a1, $zero, $zero
    jal SetWorldExitKindTwo
     nop
.L800A4070:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A4080 GetWorldMapOptions
# WHAT IT DOES: Gives the options that are saved with the map.
# HOW: Bits 0 and 1 are the way of looking, bits 2 and 3 that of the small map.
# Entry: nothing. Exit: the bits.
.section .text.GetWorldMapOptions, "ax", @progbits
.globl GetWorldMapOptions
GetWorldMapOptions:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetWorldRadarMode
     nop
    sll $v0, $v0, 2
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    andi $v0, $v0, 0xC
    andi $v1, $v1, 0x3
    or $v0, $v1, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A40B8 SetWorldMapOptions
# WHAT IT DOES: Sets the options that are saved with the map.
# HOW: Bits 0 and 1 choose the way of looking, bits 2 and 3 that of the small map.
# Entry: the bits. Exit: nothing.
.section .text.SetWorldMapOptions, "ax", @progbits
.globl SetWorldMapOptions
SetWorldMapOptions:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal SetWorldViewMode
     andi $a0, $s0, 0x3
    sra $s0, $s0, 2
    jal SetWorldRadarMode
     andi $a0, $s0, 0x3
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A40F0 GetWorldMessageText
# WHAT IT DOES: Gives the text of a message.
# HOW: The table of the map's file has the place of each text, counted from its own start.
# Entry: the number. Exit: the text, or NULL for a number that is not in the table.
.section .text.GetWorldMessageText, "ax", @progbits
.globl GetWorldMessageText
GetWorldMessageText:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bltz $a0, .L800A4130
     addu $v0, $zero, $zero
    lui $v1, %hi(world_message_table)
    addiu $v1, $v1, %lo(world_message_table)
    lh $v0, 0x0($v1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A412C
     sll $v0, $a0, 1
    addu $v0, $v1, $v0
    lh $v0, 0x2($v0)
    j .L800A4130
     addu $v0, $v0, $v1
.L800A412C:
    addu $v0, $zero, $zero
.L800A4130:
    jr $ra
     nop

# @routine world 800A4138 ResetWorldLoadWait
# WHAT IT DOES: Makes the small picture ready that is shown while the disc is waited for.
# HOW: One sprite and one draw mode for each picture buffer. The texture page is the one at 576, 256.
# Entry: nothing. Exit: no wait is on.
.section .text.ResetWorldLoadWait, "ax", @progbits
.globl ResetWorldLoadWait
ResetWorldLoadWait:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(world_wait_sprites)
    addiu $s0, $s0, %lo(world_wait_sprites)
    sw $ra, 0x24($sp)
    lui $at, %hi(world_wait_state)
    sw $zero, %lo(world_wait_state)($at)
.L800A4164:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x64
    jal GetGraphType
     sb $v0, 0x7($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A419C
     ori $a3, $zero, 0x29
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A419C
     ori $a3, $zero, 0x19
    ori $a3, $zero, 0x29
.L800A419C:
    sw $zero, 0x10($sp)
    lui $a0, %hi(world_wait_draw_modes)
    addiu $a0, $a0, %lo(world_wait_draw_modes)
    addu $a0, $s1, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     addu $a2, $zero, $zero
    addiu $s1, $s1, 0xC
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800A4164
     addiu $s0, $s0, 0x14
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800A41E8 SetWorldLoadWait
# WHAT IT DOES: Darkens the picture and stops the player while blocks load too slowly, or ends that.
# HOW: Keeps the state of the wait. The start takes the player's control, the end gives it back and
#      brings the picture back.
# Entry: 1 to start, 4 to end. Exit: nothing.
.section .text.SetWorldLoadWait, "ax", @progbits
.globl SetWorldLoadWait
SetWorldLoadWait:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L800A4214
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x4
    beq $s0, $v0, .L800A4234
     ori $a0, $zero, 0x1
    j .L800A424C
     nop
.L800A4214:
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x4
    jal StartWorldFadeOut
     ori $a1, $zero, 0x1
    j .L800A424C
     nop
.L800A4234:
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x4
    ori $a0, $zero, 0x10
    jal StartWorldFadeIn
     ori $a1, $zero, 0x1
    addu $s0, $zero, $zero
.L800A424C:
    lui $at, %hi(world_wait_state)
    sw $s0, %lo(world_wait_state)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A4268 UpdateWorldLoadWait
# WHAT IT DOES: Draws the picture for the wait.
# HOW: Once the picture is dark, the sprite goes into the front of the ordering table. Its texture changes
#      between two rows with the time. When 4 or 5 ticks lie between two frames it stays with a third row.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldLoadWait, "ax", @progbits
.globl UpdateWorldLoadWait
UpdateWorldLoadWait:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal GetWorldBufferIndex
     sw $s0, 0x10($sp)
    lui $v1, %hi(world_wait_state)
    lw $v1, %lo(world_wait_state)($v1)
    ori $s1, $zero, 0x2
    beq $v1, $s1, .L800A42E0
     addu $s0, $v0, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A42AC
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A42C0
     nop
    j .L800A447C
     nop
.L800A42AC:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A43D4
     lui $t0, 0xFF
    j .L800A447C
     nop
.L800A42C0:
    jal IsWorldFadeDone
     nop
    beq $v0, $zero, .L800A447C
     nop
    lui $at, %hi(world_wait_state)
    sw $s1, %lo(world_wait_state)($at)
    j .L800A447C
     nop
.L800A42E0:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    addu $t1, $v0, $zero
    sll $a1, $s0, 2
    addu $a1, $a1, $s0
    sll $a1, $a1, 2
    sra $v0, $t1, 2
    andi $v0, $v0, 0x10
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_800C6655)
    addiu $at, $at, %lo(D_800C6655)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lui $v0, %hi(world_wait_sprites)
    addiu $v0, $v0, %lo(world_wait_sprites)
    addu $a1, $a1, $v0
    lui $a3, 0xFF00
    lui $a2, %hi(world_ordering_table)
    lw $a2, %lo(world_ordering_table)($a2)
    lw $v1, 0x0($a1)
    lw $v0, 0x0($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    and $a1, $a1, $t0
    lui $v0, %hi(world_wait_draw_modes)
    addiu $v0, $v0, %lo(world_wait_draw_modes)
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    lw $a0, 0x0($a2)
    addu $v1, $v1, $v0
    and $a0, $a0, $a3
    or $a0, $a0, $a1
    sw $a0, 0x0($a2)
    lw $v0, 0x0($v1)
    and $a0, $a0, $t0
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    and $v1, $v1, $t0
    lw $a0, 0x0($a2)
    lui $v0, %hi(world_wait_last_time)
    lw $v0, %lo(world_wait_last_time)($v0)
    and $a0, $a0, $a3
    or $a0, $a0, $v1
    subu $v0, $t1, $v0
    addiu $v0, $v0, -0x4
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A43C4
     sw $a0, 0x0($a2)
    ori $v0, $zero, 0x3
    lui $at, %hi(world_wait_state)
    sw $v0, %lo(world_wait_state)($at)
.L800A43C4:
    lui $at, %hi(world_wait_last_time)
    sw $t1, %lo(world_wait_last_time)($at)
    j .L800A447C
     nop
.L800A43D4:
    ori $t0, $t0, 0xFFFF
    sll $a0, $s0, 2
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_800C6655)
    addiu $at, $at, %lo(D_800C6655)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v0, %hi(world_wait_sprites)
    addiu $v0, $v0, %lo(world_wait_sprites)
    addu $a0, $a0, $v0
    lui $a3, 0xFF00
    lui $a2, %hi(world_ordering_table)
    lw $a2, %lo(world_ordering_table)($a2)
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $a0, $a0, $t0
    lui $v1, %hi(world_wait_draw_modes)
    addiu $v1, $v1, %lo(world_wait_draw_modes)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $a1, 0x0($a2)
    addu $v0, $v0, $v1
    and $a1, $a1, $a3
    or $a1, $a1, $a0
    sw $a1, 0x0($a2)
    lw $v1, 0x0($v0)
    and $a1, $a1, $t0
    and $v1, $v1, $a3
    or $v1, $v1, $a1
    sw $v1, 0x0($v0)
    lw $v1, 0x0($a2)
    and $v0, $v0, $t0
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800A447C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A4494 SetWorldViewTurnSpeed
# WHAT IT DOES: Sets how fast the view turns by itself.
# HOW: Keeps the step for each frame.
# Entry: the step. Exit: nothing.
.section .text.SetWorldViewTurnSpeed, "ax", @progbits
.globl SetWorldViewTurnSpeed
SetWorldViewTurnSpeed:
    lui $at, %hi(world_turn_step)
    sw $a0, %lo(world_turn_step)($at)
    jr $ra
     nop

# @routine world 800A44A4 SetWorldViewPitchSpeed
# WHAT IT DOES: Sets how fast the view tilts while the scripts lead the camera.
# HOW: Keeps the step for each frame.
# Entry: the step. Exit: nothing.
.section .text.SetWorldViewPitchSpeed, "ax", @progbits
.globl SetWorldViewPitchSpeed
SetWorldViewPitchSpeed:
    lui $at, %hi(world_pitch_step)
    sw $a0, %lo(world_pitch_step)($at)
    jr $ra
     nop

# @routine world 800A44B4 SetWorldViewZoomSpeed
# WHAT IT DOES: Sets how fast the view goes away or comes nearer while the scripts lead the camera.
# HOW: Keeps the step for each frame.
# Entry: the step. Exit: nothing.
.section .text.SetWorldViewZoomSpeed, "ax", @progbits
.globl SetWorldViewZoomSpeed
SetWorldViewZoomSpeed:
    lui $at, %hi(world_zoom_step)
    sw $a0, %lo(world_zoom_step)($at)
    jr $ra
     nop

# @routine world 800A44C4 UpdateWorldCameraMode
# WHAT IT DOES: Moves the camera by the scripts' steps for one frame.
# HOW: When the game leads it, only the turn counts and the fixed slope and distance are taken off. When the
#      scripts do, the distance stays between 1000 and 15000 and the slope between 0x480 and 0x780.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldCameraMode, "ax", @progbits
.globl UpdateWorldCameraMode
UpdateWorldCameraMode:
    lui $v1, %hi(world_camera_mode)
    lw $v1, %lo(world_camera_mode)($v1)
    nop
    beq $v1, $zero, .L800A44E8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A451C
     nop
    j .L800A45BC
     nop
.L800A44E8:
    lui $v0, %hi(world_view_angle_target)
    lw $v0, %lo(world_view_angle_target)($v0)
    lui $v1, %hi(world_turn_step)
    lw $v1, %lo(world_turn_step)($v1)
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    lui $at, %hi(world_fixed_distance)
    sw $zero, %lo(world_fixed_distance)($at)
    addu $v0, $v0, $v1
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
    j .L800A45BC
     nop
.L800A451C:
    lui $v0, %hi(world_view_angle_target)
    lw $v0, %lo(world_view_angle_target)($v0)
    lui $v1, %hi(world_turn_step)
    lw $v1, %lo(world_turn_step)($v1)
    lui $a1, %hi(world_fixed_distance)
    lw $a1, %lo(world_fixed_distance)($a1)
    lui $a0, %hi(world_zoom_step)
    lw $a0, %lo(world_zoom_step)($a0)
    addu $v0, $v0, $v1
    addu $a1, $a1, $a0
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
    slti $v0, $a1, 0x3A99
    lui $at, %hi(world_fixed_distance)
    sw $a1, %lo(world_fixed_distance)($at)
    bne $v0, $zero, .L800A4568
     slti $v0, $a1, 0x3E8
    j .L800A4570
     ori $v0, $zero, 0x3A98
.L800A4568:
    beq $v0, $zero, .L800A4578
     ori $v0, $zero, 0x3E8
.L800A4570:
    lui $at, %hi(world_fixed_distance)
    sw $v0, %lo(world_fixed_distance)($at)
.L800A4578:
    lui $v0, %hi(world_fixed_slope)
    lw $v0, %lo(world_fixed_slope)($v0)
    lui $v1, %hi(world_pitch_step)
    lw $v1, %lo(world_pitch_step)($v1)
    nop
    addu $v1, $v0, $v1
    slti $v0, $v1, 0x781
    lui $at, %hi(world_fixed_slope)
    sw $v1, %lo(world_fixed_slope)($at)
    bne $v0, $zero, .L800A45AC
     slti $v0, $v1, 0x480
    j .L800A45B4
     ori $v0, $zero, 0x780
.L800A45AC:
    beq $v0, $zero, .L800A45BC
     ori $v0, $zero, 0x480
.L800A45B4:
    lui $at, %hi(world_fixed_slope)
    sw $v0, %lo(world_fixed_slope)($at)
.L800A45BC:
    jr $ra
     nop

# @routine world 800A45C4 SetForcedViewDistance
# WHAT IT DOES: Sets a fixed distance for the view.
# HOW: Writes the global. 0 brings the usual distance back.
# Entry: the distance. Exit: nothing.
.section .text.SetForcedViewDistance, "ax", @progbits
.globl SetForcedViewDistance
SetForcedViewDistance:
    lui $at, %hi(world_fixed_distance)
    sw $a0, %lo(world_fixed_distance)($at)
    jr $ra
     nop

# @routine world 800A45D4 SetForcedViewPitch
# WHAT IT DOES: Sets a fixed slope for the view.
# HOW: Writes the global. 0 brings the usual slope back.
# Entry: the slope. Exit: nothing.
.section .text.SetForcedViewPitch, "ax", @progbits
.globl SetForcedViewPitch
SetForcedViewPitch:
    lui $at, %hi(world_fixed_slope)
    sw $a0, %lo(world_fixed_slope)($at)
    jr $ra
     nop

# @routine world 800A45E4 SetWorldChocoboColour
# WHAT IT DOES: Sets the colour of the chocobo that is ridden.
# HOW: Writes the global. The colour says over which ground it can go.
# Entry: the colour's number. Exit: nothing.
.section .text.SetWorldChocoboColour, "ax", @progbits
.globl SetWorldChocoboColour
SetWorldChocoboColour:
    lui $at, %hi(world_chocobo_colour)
    sw $a0, %lo(world_chocobo_colour)($at)
    jr $ra
     nop

# @routine world 800A45F4 GetWorldChocoboColour
# WHAT IT DOES: Gives the colour of the chocobo that is ridden.
# HOW: Reads the global.
# Entry: nothing. Exit: the colour's number.
.section .text.GetWorldChocoboColour, "ax", @progbits
.globl GetWorldChocoboColour
GetWorldChocoboColour:
    lui $v0, %hi(world_chocobo_colour)
    lw $v0, %lo(world_chocobo_colour)($v0)
    jr $ra
     nop

# @routine world 800A4604 WorldFrameIdle
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.WorldFrameIdle, "ax", @progbits
.globl WorldFrameIdle
WorldFrameIdle:
    jr $ra
     nop
