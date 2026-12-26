# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A6590 EventLeaveCommandLine
# WHAT IT DOES: Calls RemoveReadyActor, which takes a unit out of the line for the menu.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.EventLeaveCommandLine, "ax", @progbits
.globl EventLeaveCommandLine
EventLeaveCommandLine:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal RemoveReadyActor
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A7988 ResolveTargetsStep
# WHAT IT DOES: Calls AttackTargetsResolve, which turns the targets that were chosen into those that are hit.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.ResolveTargetsStep, "ax", @progbits
.globl ResolveTargetsStep
ResolveTargetsStep:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AttackTargetsResolve
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A8E34 LoadAttackData
# WHAT IT DOES: Calls LoadAttackRecord, which fills the work record from the attack's own record.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.LoadAttackData, "ax", @progbits
.globl LoadAttackData
LoadAttackData:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal LoadAttackRecord
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AEBF0 OnSpeedStatusChange
# WHAT IT DOES: Calls UpdateActorTimeSteps, which sets how fast a unit's gauge and timers run.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.OnSpeedStatusChange, "ax", @progbits
.globl OnSpeedStatusChange
OnSpeedStatusChange:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal UpdateActorTimeSteps
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AF63C OnReflectLost
# WHAT IT DOES: Calls QueueStatusRefresh, which queues an animation record that brings the look of an actor's statuses up to date.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.OnReflectLost, "ax", @progbits
.globl OnReflectLost
OnReflectLost:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal QueueStatusRefresh
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E0700 StartTifaReelWindow
# WHAT IT DOES: Calls StartTifaReels, which sets Tifa's reels turning, one for each limit break she has learned.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTifaReelWindow, "ax", @progbits
.globl StartTifaReelWindow
StartTifaReelWindow:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaReels
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E085C StartCaitSlotWindow
# WHAT IT DOES: Calls StartCaitSlots, which sets Cait Sith's three reels turning.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartCaitSlotWindow, "ax", @progbits
.globl StartCaitSlotWindow
StartCaitSlotWindow:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCaitSlots
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
